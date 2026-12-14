#!/usr/bin/env python3
"""Standalone C++ / Qt4 / DWARF ELF metadata importer for Rebrew decompilation labs.

Extracts structural metadata from unstripped (or partially DWARF-annotated) ELF
binaries (such as FlashForge's ``firmwareExe``) that Rebrew does not yet import
automatically:

  1. ``tus``      — ``STT_FILE`` translation unit grouping + Rebrew coverage map
                    + optional per-TU ``.cpp`` skeleton scaffolding.
  2. ``classes``  — Itanium C++ ABI RTTI (``_ZTI*`` inheritance & base offsets),
                    vtables (``_ZTV*`` slot layouts), demangled method inventory,
                    and optional C++ ``.h`` class header scaffolding.
  3. ``qt-meta``  — Qt 4 ``QMetaObject`` (``staticMetaObject``) parser extracting
                    superclass, signals, slots, properties, enums, and classinfo.
  4. ``dwarf``    — DWARF ``.debug_info`` struct/typedef/prototype extractor.
  5. ``summary``  — Combined high-level inventory of all four metadata sources.

Zero third-party dependencies beyond ``pyelftools`` and ``c++filt`` (or
``arm-none-eabi-c++filt``).
"""

from __future__ import annotations

import argparse
import bisect
import hashlib
import json
import re
import shutil
import struct
import subprocess
import sys
import tomllib
from collections import defaultdict
from dataclasses import asdict, dataclass, field
from pathlib import Path
from typing import Any

from elftools.elf.elffile import ELFFile


# ---------------------------------------------------------------------------
# Low-level ELF memory & demangling helpers
# ---------------------------------------------------------------------------


class ELFImage:
    """Fast VA-to-bytes reader and symbol/relocation index over an ELF file."""

    def __init__(self, path: Path) -> None:
        self.path = path
        self._fp = path.open("rb")
        self.elf = ELFFile(self._fp)
        self.little_endian = self.elf.little_endian
        self.is_64 = self.elf.elfclass == 64
        self.ptr_size = 8 if self.is_64 else 4
        self.ptr_fmt = ("<" if self.little_endian else ">") + ("Q" if self.is_64 else "I")
        self.u32_fmt = ("<" if self.little_endian else ">") + "I"
        self.i32_fmt = ("<" if self.little_endian else ">") + "i"
        self.is_arm = self.elf["e_machine"] == "EM_ARM"

        # Cache PT_LOAD segments for O(1) VA -> bytes reads
        self._segments: list[tuple[int, int, bytes]] = []
        for seg in self.elf.iter_segments():
            if seg["p_type"] == "PT_LOAD":
                vaddr = int(seg["p_vaddr"])
                data = seg.data()
                self._segments.append((vaddr, vaddr + len(data), data))

        # Index symbols by VA (and Thumb-cleared VA) and by name
        self.syms_by_name: dict[str, tuple[int, int, str]] = {}
        self.syms_by_va: dict[int, list[str]] = defaultdict(list)
        self.relocs_by_va: dict[int, str] = {}
        self._index_symbols()

    def close(self) -> None:
        self._fp.close()

    def __enter__(self) -> ELFImage:
        return self

    def __exit__(self, *_: Any) -> None:
        self.close()

    def _index_symbols(self) -> None:
        for sec_name in (".symtab", ".dynsym"):
            sec = self.elf.get_section_by_name(sec_name)
            if sec is None:
                continue
            for sym in sec.iter_symbols():
                name = sym.name
                if not name:
                    continue
                # .symtab carries "@@VERSION" suffixes (e.g.
                # ``_ZTVN10__cxxabi...E@@CXXABI_1.3``) while .dynsym carries
                # the bare name for the same storage. Indexing both verbatim
                # duplicated 23 classes in classes-rtti.json (identical VA,
                # slots, RTTI) and would do the same for any versioned
                # vtable/typeinfo/global. Normalise to the bare symbol name;
                # a defined entry always beats a reference (VA 0) from the
                # other table regardless of iteration order.
                bare = name.split("@", 1)[0]
                va = int(sym["st_value"])
                sz = int(sym["st_size"])
                st_type = sym["st_info"]["type"]
                cur = self.syms_by_name.get(bare)
                if cur is None or (cur[0] == 0 and va != 0):
                    self.syms_by_name[bare] = (va, sz, st_type)
                if va != 0:
                    clean_va = va & ~1 if (self.is_arm and st_type == "STT_FUNC") else va
                    if bare not in self.syms_by_va[clean_va]:
                        self.syms_by_va[clean_va].append(bare)

        # Index dynamic relocations (.rel.dyn / .rela.dyn) for external pointers
        for rel_name in (".rel.dyn", ".rela.dyn"):
            rel_sec = self.elf.get_section_by_name(rel_name)
            if rel_sec is None:
                continue
            dynsym = self.elf.get_section(rel_sec["sh_link"])
            if dynsym is None:
                continue
            for rel in rel_sec.iter_relocations():
                sym_idx = rel["r_info_sym"]
                if sym_idx == 0:
                    continue
                sym = dynsym.get_symbol(sym_idx)
                if sym and sym.name:
                    self.relocs_by_va[int(rel["r_offset"])] = sym.name

    def read_bytes(self, va: int, size: int) -> bytes | None:
        if va == 0 or size <= 0:
            return None
        for start, end, data in self._segments:
            if start <= va and va + size <= end:
                off = va - start
                return data[off : off + size]
        return None

    def read_ptr(self, va: int) -> int | None:
        raw = self.read_bytes(va, self.ptr_size)
        if raw is None:
            return None
        return struct.unpack(self.ptr_fmt, raw)[0]

    def read_u32(self, va: int) -> int | None:
        raw = self.read_bytes(va, 4)
        if raw is None:
            return None
        return struct.unpack(self.u32_fmt, raw)[0]

    def read_i32(self, va: int) -> int | None:
        raw = self.read_bytes(va, 4)
        if raw is None:
            return None
        return struct.unpack(self.i32_fmt, raw)[0]

    def read_cstring(self, va: int, max_len: int = 4096) -> str | None:
        if va == 0:
            return None
        for start, end, data in self._segments:
            if start <= va < end:
                off = va - start
                nul = data.find(b"\x00", off, min(end - start, off + max_len))
                if nul == -1:
                    return data[off : off + max_len].decode("utf-8", errors="replace")
                return data[off:nul].decode("utf-8", errors="replace")
        return None

    def resolve_ptr_symbol(self, ptr_slot_va: int) -> tuple[int, str | None]:
        """Resolve a pointer stored at ``ptr_slot_va`` via reloc or direct VA."""
        if ptr_slot_va in self.relocs_by_va:
            return 0, self.relocs_by_va[ptr_slot_va]
        target = self.read_ptr(ptr_slot_va)
        if target is None or target == 0:
            return 0, None
        clean = target & ~1 if self.is_arm else target
        names = self.syms_by_va.get(clean) or self.syms_by_va.get(target)
        if names:
            # Prefer non-local / mangled names when multiple aliases share a VA
            for n in names:
                if n.startswith("_Z"):
                    return clean, n
            return clean, names[0]
        return clean, None


def demangle_batch(names: list[str]) -> dict[str, str]:
    """Batch-demangle C++ symbol names using ``c++filt``."""
    if not names:
        return {}
    tool = shutil.which("arm-none-eabi-c++filt") or shutil.which("c++filt")
    if not tool:
        return {n: n for n in names}
    unique = list(dict.fromkeys(names))
    # Strip GCC clone suffixes (.isra.N, .part.N, .constprop.N) for c++filt?
    # c++filt handles them directly in modern binutils, so pass raw names.
    res = subprocess.run(
        [tool],
        input="\n".join(unique) + "\n",
        capture_output=True,
        text=True,
        check=False,
    )
    if res.returncode != 0:
        return {n: n for n in unique}
    lines = res.stdout.splitlines()
    if len(lines) != len(unique):
        return {n: n for n in unique}
    return dict(zip(unique, lines))


def load_rebrew_statuses(toml_path: Path | None) -> dict[int, tuple[str, str]]:
    """Return ``{va: (status, kind)}`` from a ``rebrew-functions.toml`` file."""
    if toml_path is None or not toml_path.is_file():
        return {}
    data = tomllib.loads(toml_path.read_text(encoding="utf-8"))
    out: dict[int, tuple[str, str]] = {}
    for key, val in data.items():
        if not isinstance(val, dict) or "." not in key:
            continue
        try:
            va = int(key.split(".", 1)[1], 16)
        except ValueError:
            continue
        st = str(val.get("status", "UNKNOWN"))
        kind = "LIBRARY" if (val.get("kind") == "LIBRARY" or val.get("note")) else "FUNCTION"
        out[va] = (st, kind)
    return out


# ---------------------------------------------------------------------------
# 1. STT_FILE Translation Unit (TU) Grouping
# ---------------------------------------------------------------------------


@dataclass
class TUFunction:
    va: int
    size: int
    symbol: str
    demangled: str = ""
    bind: str = ""
    status: str = "UNMATCHED"


@dataclass
class TranslationUnit:
    file: str
    functions: list[TUFunction] = field(default_factory=list)

    @property
    def total_bytes(self) -> int:
        return sum(f.size for f in self.functions)

    @property
    def matched_count(self) -> int:
        return sum(1 for f in self.functions if f.status in ("EXACT", "RELOC"))

    @property
    def matched_bytes(self) -> int:
        return sum(f.size for f in self.functions if f.status in ("EXACT", "RELOC"))


def _build_dwarf_func_tu_map(img: ELFImage) -> dict[int, str]:
    """Map DWARF subprogram low_pc -> compile-unit basename when .debug_info exists."""
    if not img.elf.has_dwarf_info():
        return {}
    result: dict[int, str] = {}
    try:
        di = img.elf.get_dwarf_info()
        for cu in di.iter_CUs():
            top = cu.get_top_DIE()
            name_attr = top.attributes.get("DW_AT_name")
            if not name_attr:
                continue
            cu_name = (
                name_attr.value.decode("utf-8", errors="replace")
                if isinstance(name_attr.value, bytes)
                else str(name_attr.value)
            )
            for die in cu.iter_DIEs():
                if die.tag != "DW_TAG_subprogram":
                    continue
                low_attr = die.attributes.get("DW_AT_low_pc")
                if low_attr is None:
                    continue
                va = int(low_attr.value)
                if img.is_arm:
                    va &= ~1
                if va:
                    result.setdefault(va, cu_name)
    except Exception:
        return {}
    return result


def extract_tus(
    img: ELFImage,
    rebrew_statuses: dict[int, tuple[str, str]] | None = None,
    file_filter: str | None = None,
    demangle: bool = True,
) -> list[TranslationUnit]:
    """Group non-zero ``STT_FUNC`` symbols by owning translation unit.

    In GNU ``ld`` ELF ``.symtab``, ``STB_LOCAL`` symbols appear first grouped
    under their ``STT_FILE`` markers, followed by a blank ``STT_FILE ""`` and
    all ``STB_GLOBAL``/``STB_WEAK`` symbols.  On ARM/AArch64 binaries, each
    object's ``STT_FILE`` block also carries ``$t``/``$a``/``$x`` mapping
    symbols at the start of every ``.text`` contribution, allowing exact VA-span
    attribution of global/weak functions back to their originating ``.cpp``/``.c``
    file.  When DWARF ``.debug_info`` is present, subprogram ``low_pc`` entries
    provide exact attribution on any architecture.
    """
    symtab = img.elf.get_section_by_name(".symtab")
    if symtab is None:
        return []
    rebrew_statuses = rebrew_statuses or {}
    text_sec = img.elf.get_section_by_name(".text")
    text_lo = int(text_sec["sh_addr"]) if text_sec is not None else 0
    text_hi = text_lo + int(text_sec["sh_size"]) if text_sec is not None else 0

    # Pass 1: collect local functions, mapping-symbol .text anchors, and global/weak funcs.
    mapping_anchors: dict[int, str] = {}
    local_funcs: list[tuple[str, int, int, str, str]] = []
    global_funcs: list[tuple[int, int, str, str]] = []

    current_file = ""
    for sym in symtab.iter_symbols():
        st_type = sym["st_info"]["type"]
        if st_type == "STT_FILE":
            current_file = sym.name or ""
            continue
        va = int(sym["st_value"])
        sz = int(sym["st_size"])
        bind = sym["st_info"]["bind"]
        if img.is_arm:
            va &= ~1

        if current_file:
            sname = sym.name or ""
            if (
                text_lo <= va < text_hi
                and (
                    sname in ("$t", "$a", "$x")
                    or sname.startswith(("$t.", "$a.", "$x."))
                )
            ):
                mapping_anchors.setdefault(va, current_file)
            if st_type == "STT_FUNC" and va != 0 and sz != 0:
                if text_lo <= va < text_hi and mapping_anchors:
                    mapping_anchors.setdefault(va, current_file)
                local_funcs.append((current_file, va, sz, sname, bind))
        else:
            if st_type == "STT_FUNC" and va != 0 and sz != 0:
                global_funcs.append((va, sz, sym.name, bind))

    sorted_anchor_vas = sorted(mapping_anchors)
    dwarf_tu_map = _build_dwarf_func_tu_map(img)

    tus_map: dict[str, TranslationUnit] = {}
    seen_va: set[tuple[str, int]] = set()
    rx = re.compile(file_filter, re.IGNORECASE) if file_filter else None

    def _add_fn(tu_name: str, va: int, sz: int, sym_name: str, bind: str) -> None:
        if rx and not rx.search(tu_name):
            return
        if (tu_name, va) in seen_va:
            return
        seen_va.add((tu_name, va))
        st = rebrew_statuses.get(va, ("UNMATCHED", "FUNCTION"))[0]
        tu = tus_map.setdefault(tu_name, TranslationUnit(file=tu_name))
        tu.functions.append(
            TUFunction(va=va, size=sz, symbol=sym_name, bind=bind, status=st)
        )

    for tu_name, va, sz, sym_name, bind in local_funcs:
        _add_fn(tu_name, va, sz, sym_name, bind)

    for va, sz, sym_name, bind in global_funcs:
        tu_name = dwarf_tu_map.get(va)
        if tu_name is None and sorted_anchor_vas and text_lo <= va < text_hi:
            idx = bisect.bisect_right(sorted_anchor_vas, va) - 1
            if idx >= 0:
                tu_name = mapping_anchors[sorted_anchor_vas[idx]]
        if not tu_name:
            tu_name = "<global/weak>"
        _add_fn(tu_name, va, sz, sym_name, bind)

    tus = list(tus_map.values())
    if demangle:
        all_names = [fn.symbol for tu in tus for fn in tu.functions]
        dm = demangle_batch(all_names)
        for tu in tus:
            for fn in tu.functions:
                fn.demangled = dm.get(fn.symbol, fn.symbol)
            tu.functions.sort(key=lambda x: x.va)
    else:
        for tu in tus:
            tu.functions.sort(key=lambda x: x.va)
    return tus


def emit_tu_skeletons(tus: list[TranslationUnit], out_dir: Path, module: str) -> int:
    """Write per-TU ``.cpp`` skeleton files for unmatched functions."""
    out_dir.mkdir(parents=True, exist_ok=True)
    written = 0
    for tu in tus:
        unmatched = [f for f in tu.functions if f.status not in ("EXACT", "RELOC")]
        if not unmatched:
            continue
        safe = re.sub(r"[^A-Za-z0-9._-]+", "_", Path(tu.file).name)
        if not safe.endswith((".c", ".cpp", ".cc")):
            safe += ".cpp"
        out_path = out_dir / safe
        lines = [
            f"/* Auto-scaffolded TU skeleton from STT_FILE '{tu.file}'",
            f" * Total: {len(tu.functions)} funcs ({tu.total_bytes:,} B), "
            f"unmatched: {len(unmatched)} funcs */",
            "",
        ]
        for fn in unmatched:
            lines.append(f"// ADDRESS: 0x{fn.va:08x}")
            lines.append(f"// SYMBOL: {fn.symbol}")
            lines.append(f"// DEMANGLED: {fn.demangled}  ({fn.size} B)")
            lines.append("")
        out_path.write_text("\n".join(lines), encoding="utf-8")
        written += 1
    return written


# ---------------------------------------------------------------------------
# 2. Itanium C++ ABI RTTI (_ZTI*), Vtables (_ZTV*), and Class Header Scaffolder
# ---------------------------------------------------------------------------


@dataclass
class BaseClassInfo:
    name: str
    offset: int
    is_virtual: bool = False
    is_public: bool = True


@dataclass
class VtableSlot:
    index: int
    slot_va: int
    target_va: int
    symbol: str
    demangled: str = ""


@dataclass
class CppClassInfo:
    name: str
    rtti_va: int = 0
    rtti_kind: str = ""
    bases: list[BaseClassInfo] = field(default_factory=list)
    vtable_va: int = 0
    vtable_size: int = 0
    vtable_slots: list[VtableSlot] = field(default_factory=list)
    methods: list[tuple[int, int, str, str]] = field(default_factory=list)


def _rtti_type_name(img: ELFImage, zti_va: int, zti_sym: str | None) -> str:
    """Resolve human-readable class name for an Itanium ``_ZTI*`` address."""
    if zti_sym and zti_sym.startswith("_ZTI"):
        dm = demangle_batch([zti_sym]).get(zti_sym, zti_sym)
        return dm.removeprefix("typeinfo for ").strip()
    # Fallback: read __type_name pointer at offset +ptr_size
    if zti_va != 0:
        zts_ptr = img.read_ptr(zti_va + img.ptr_size)
        if zts_ptr:
            zts = img.read_cstring(zts_ptr)
            if zts:
                dm = demangle_batch([f"_ZTS{zts}"]).get(f"_ZTS{zts}", zts)
                return dm.removeprefix("typeinfo name for ").strip()
    return zti_sym or f"0x{zti_va:08x}"


def _demangled_owner(dm: str) -> str | None:
    """Owning class of a demangled member name, at template-angle depth 0.

    Naive ``find('(')``/``rsplit('::')`` truncates inside template arguments
    such as ``std::_Sp_counted_base<(__gnu_cxx::_Lock_policy)2>::~...()``
    (owner became ``std``) and drops every method of template classes.
    The method's ``(`` and its preceding ``::`` must both sit at depth 0;
    a leading return type (template methods) is stripped at depth 0 too.
    Thunk demanglings (``non-virtual thunk to MainWindow::~MainWindow()``)
    delegate to the underlying member, skipping the ``thunk to `` prefix.
    """
    for prefix in ("non-virtual thunk to ", "virtual thunk to ", "thunk to "):
        if dm.startswith(prefix):
            return _demangled_owner(dm[len(prefix) :])
    depth = 0
    paren = len(dm)
    for i, ch in enumerate(dm):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == "(" and depth == 0:
            paren = i
            break
    head = dm[:paren]
    depth = 0
    last = -1
    i = 0
    while i < len(head):
        ch = head[i]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == ":" and depth == 0 and head[i : i + 2] == "::":
            last = i
            i += 1
        i += 1
    if last == -1:
        return None
    owner = head[:last]
    depth = 0
    for i, ch in enumerate(owner):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == " " and depth == 0:
            owner = owner[i + 1 :]
            break
    return owner


def extract_classes(img: ELFImage, class_filter: str | None = None) -> list[CppClassInfo]:
    """Extract Itanium C++ ABI RTTI inheritance, vtables, and class methods."""
    rx = re.compile(class_filter, re.IGNORECASE) if class_filter else None

    # Collect all _ZTI* and _ZTV* symbols
    zti_syms = [(n, va, sz) for n, (va, sz, _) in img.syms_by_name.items() if n.startswith("_ZTI") and va != 0]
    ztv_syms = [(n, va, sz) for n, (va, sz, _) in img.syms_by_name.items() if n.startswith("_ZTV") and va != 0]

    # Batch-demangle all _ZTI and _ZTV names up front
    dm_map = demangle_batch([n for n, _, _ in zti_syms] + [n for n, _, _ in ztv_syms])

    classes: dict[str, CppClassInfo] = {}

    # 1. Parse _ZTI* (Itanium ABI __class_type_info / __si_class_type_info / __vmi_class_type_info)
    for sym, va, sz in zti_syms:
        cname = dm_map.get(sym, sym).removeprefix("typeinfo for ").strip()
        if rx and not rx.search(cname):
            continue
        info = classes.setdefault(cname, CppClassInfo(name=cname))
        info.rtti_va = va

        # Word 0: vtable pointer of the type_info subclass itself
        ti_vptr_va, ti_vptr_sym = img.resolve_ptr_symbol(va)
        if ti_vptr_sym is None and ti_vptr_va:
            # Often points 2 words into _ZTVN10__cxxabiv120__si_class_type_infoE
            _, prev_sym = img.resolve_ptr_symbol(va)
            for back in (2 * img.ptr_size, 0):
                names = img.syms_by_va.get(ti_vptr_va - back)
                if names:
                    ti_vptr_sym = names[0]
                    break
        ti_vptr_str = ti_vptr_sym or ""
        if "__si_class_type_info" in ti_vptr_str or sz == 3 * img.ptr_size:
            info.rtti_kind = "single_inheritance"
            base_va, base_sym = img.resolve_ptr_symbol(va + 2 * img.ptr_size)
            if base_va or base_sym:
                bname = _rtti_type_name(img, base_va, base_sym)
                info.bases.append(BaseClassInfo(name=bname, offset=0))
        elif "__vmi_class_type_info" in ti_vptr_str or sz > 3 * img.ptr_size:
            info.rtti_kind = "multiple_inheritance"
            base_count = img.read_u32(va + 2 * img.ptr_size + 4) or 0
            if 0 < base_count <= 32:
                cursor = va + 2 * img.ptr_size + 8
                for _ in range(base_count):
                    b_va, b_sym = img.resolve_ptr_symbol(cursor)
                    off_flags = img.read_i32(cursor + img.ptr_size) or 0
                    is_virt = bool(off_flags & 0x1)
                    is_pub = bool(off_flags & 0x2)
                    offset = off_flags >> 8
                    bname = _rtti_type_name(img, b_va, b_sym)
                    info.bases.append(
                        BaseClassInfo(name=bname, offset=offset, is_virtual=is_virt, is_public=is_pub)
                    )
                    cursor += 2 * img.ptr_size
        else:
            info.rtti_kind = "leaf_or_root"

    # 2. Parse _ZTV* (Itanium ABI vtable: [0]=offset_to_top, [1]=rtti_ptr, [2..]=virtual slots)
    slot_syms_to_demangle: list[str] = []
    for sym, va, sz in ztv_syms:
        cname = dm_map.get(sym, sym).removeprefix("vtable for ").strip()
        if rx and not rx.search(cname):
            continue
        info = classes.setdefault(cname, CppClassInfo(name=cname))
        info.vtable_va = va
        info.vtable_size = sz
        n_words = sz // img.ptr_size
        # Primary vtable entries start at word index 2
        for idx in range(2, n_words):
            slot_va = va + idx * img.ptr_size
            # Unreadable word (.bss COPY-relocated vtable, e.g. imported
            # libstdc++ _ZTVSo): contents are filled by the dynamic linker,
            # so no primary slots can be recovered from the file. Stop here
            # instead of conflating it with a mapped zero word below.
            if img.read_bytes(slot_va, img.ptr_size) is None and slot_va not in img.relocs_by_va:
                break
            t_va, t_sym = img.resolve_ptr_symbol(slot_va)
            # Stop if we hit a secondary vtable header (rtti pointer or negative offset_to_top)
            if t_sym and t_sym.startswith("_ZTI"):
                break
            raw_word = img.read_i32(slot_va)
            if raw_word is not None and raw_word < 0 and t_sym is None:
                break
            if t_va == 0 and t_sym is None:
                # Mapped zero word: a real primary slot holding null (the
                # D1/D2 pair of abstract classes such as AlibabaCloud OSS
                # Client, whose vtable words 2-3 are 0x00000000 in
                # .data.rel.ro while the destructor body exists). Emit it
                # so later slot indexes stay aligned with the ABI slot
                # numbers; skipping it shifted every following slot.
                info.vtable_slots.append(
                    VtableSlot(index=idx - 2, slot_va=slot_va, target_va=0, symbol="")
                )
                continue
            label = t_sym or f"sub_{t_va:08x}"
            slot_syms_to_demangle.append(label)
            info.vtable_slots.append(
                VtableSlot(index=idx - 2, slot_va=slot_va, target_va=t_va, symbol=label)
            )

    slot_dm = demangle_batch(slot_syms_to_demangle)
    for info in classes.values():
        for sl in info.vtable_slots:
            sl.demangled = slot_dm.get(sl.symbol, sl.symbol)

    # 3. Attach member functions from .symtab for matched classes
    symtab = img.elf.get_section_by_name(".symtab")
    if symtab is not None and classes:
        cand_funcs: list[tuple[int, int, str]] = []
        for s in symtab.iter_symbols():
            if s["st_info"]["type"] == "STT_FUNC" and s["st_size"] > 0 and s.name.startswith("_Z"):
                va = int(s["st_value"]) & (~1 if img.is_arm else ~0)
                cand_funcs.append((va, int(s["st_size"]), s.name))
        func_dm = demangle_batch([n for _, _, n in cand_funcs])
        for va, sz, sym in cand_funcs:
            dm = func_dm.get(sym, sym)
            owner = _demangled_owner(dm)
            if owner is not None and owner in classes:
                classes[owner].methods.append((va, sz, sym, dm))
        for info in classes.values():
            info.methods.sort(key=lambda x: x[0])

    return sorted(classes.values(), key=lambda c: c.name)


def emit_class_headers(
    classes: list[CppClassInfo],
    out_dir: Path,
    qt_metas: dict[str, Any] | None = None,
) -> int:
    """Scaffold C++ ``.h`` class headers with inheritance, Qt4 meta, vtables, and methods."""
    out_dir.mkdir(parents=True, exist_ok=True)
    qt_metas = qt_metas or {}
    written = 0
    for cls in classes:
        # Lambda closures demangle to e.g. ``Foo::bar()::{lambda(...)#1}``:
        # not a declarable class name, and the Makefile header filter's
        # ``[^<]+$`` (via re.search) still admits them. Skip emitting
        # invalid C++; the RTTI/vtable evidence stays in the JSON catalog.
        # ``(``/``{`` test alone misses closures reachable when the ctor
        # demangles without parens in this splitter's view and names
        # containing ``#`` (pre-split OrcaServer closures #6/#10 emitted
        # ``class OrcaServer::doOrcaServer()::{lambda(...)#10} {``).
        if "{" in cls.name or "(" in cls.name or "#" in cls.name:
            continue
        # A qualified-id class-head (``class WIFINAMESPACE::Wifi``) is
        # ill-formed; template instantiations as class-heads
        # (``class Foo<int>``) likewise need a primary-template
        # declaration this scaffold cannot spell. Emit namespace form
        # for plain qualified names; skip template instantiations.
        if "<" in cls.name or ">" in cls.name:
            continue
        namespaces, _, leaf = cls.name.rpartition("::")
        if not leaf.isidentifier():
            continue
        safe = re.sub(r"[^A-Za-z0-9_]+", "_", cls.name).strip("_")
        if not safe:
            continue
        # Long template/lambda names exceed NAME_MAX (255) once ``.h`` is
        # appended, crashing the whole emit. Truncate with a hash suffix of
        # the full name so distinct long classes never collide.
        if len(safe) > 200:
            safe = safe[:191] + "_" + hashlib.sha256(cls.name.encode()).hexdigest()[:8]
        guard = f"REBREW_SCAFFOLD_{safe.upper()}_H"
        base_clause = ""
        # Initialised unconditionally: a baseless (leaf_or_root /
        # vtable-only) class previously left base_comments unbound and
        # crashed the whole emit with UnboundLocalError.
        base_comments: list[str] = []
        if cls.bases:
            parts = []
            for b in cls.bases:
                # Template-instantiation / lambda bases cannot be
                # spelled without their (often undeclared) primary
                # template + args; keep them as a comment so the
                # header still parses (evidence stays in JSON).
                b_is_foreign_qualified = "::" in b.name and not b.name.startswith((cls.name.rpartition("::")[0] + "::") if "::" in cls.name else "\0")
                if "<" in b.name or "(" in b.name or "{" in b.name or b_is_foreign_qualified:
                    base_comments.append(f"// base {b.name} at +0x{b.offset:x} ({'virtual ' if b.is_virtual else ''}{'public' if b.is_public else 'private'})")
                    continue
                vis = "public" if b.is_public else "private"
                virt = "virtual " if b.is_virtual else ""
                parts.append(f"{virt}{vis} {b.name} /* +0x{b.offset:x} */")
            base_clause = (" : " + ", ".join(parts)) if parts else ""

        # Indent body one level per enclosing namespace so closing
        # braces line up; unqualified names get no preamble (byte-
        # identical to the pre-fix scaffold for global classes).
        ns_parts = namespaces.split("::") if namespaces else []
        indent = "    " * len(ns_parts)
        # Real Qt 4.8.6 headers (not hand-rolled stubs) for evidenced
        # Qt bases / Q_OBJECT classes: <QtCore/QObject> for QObject
        # ancestry + QMetaObject, <QtGui/<Base>> for QWidget-derived
        # bases. Verified against build/upstream-libs/qt-4.8.6/include.
        qt_includes: list[str] = []
        qm_pre = qt_metas.get(cls.name)
        base_names = [b.name for b in cls.bases if "<" not in b.name and "(" not in b.name and "{" not in b.name and "::" not in b.name]
        if qm_pre is not None or any(n == "QObject" or n.startswith("Q") for n in base_names):
            qt_includes.append("#include <QtCore/QObject>")
            qt_includes.append("#include <QtCore/QMetaObject>")
        for n in base_names:
            if n.startswith("Q") and n not in ("QObject",):
                qt_includes.append(f"#include <QtGui/{n}>")
        lines = [
            f"#ifndef {guard}",
            f"#define {guard}",
            "",
        ]
        lines.extend(qt_includes)
        if qt_includes:
            lines.append("")
        lines.append(
            f"// Auto-scaffolded from ELF RTTI (_ZTI @ 0x{cls.rtti_va:08x}) & vtable (_ZTV @ 0x{cls.vtable_va:08x})"
        )
        lines.extend(f"{'    ' * i}namespace {ns} {{" for i, ns in enumerate(ns_parts))
        lines.append(f"{indent}class {leaf}{base_clause} {{")
        lines.extend(f"{indent}{c}" for c in base_comments)
        qm = qt_metas.get(cls.name)
        if qm is not None:
            lines.append(
                f"    // Q_OBJECT (Qt4 QMetaObject rev={qm.revision} @ 0x{qm.va:08x}, super={qm.super_class or '<root>'})"
            )
            if qm.properties:
                for prop in qm.properties:
                    lines.append(f"    // Q_PROPERTY({prop.type_name} {prop.name})  /* flags=0x{prop.flags:x} */")
            if qm.enums:
                for en in qm.enums:
                    vals = ", ".join(f"{k} = {v}" for k, v in en.values)
                    lines.append(f"    // enum {en.name} {{ {vals} }};")
        lines.append("public:")
        if qm is not None:
            lines.append(f"    static const QMetaObject staticMetaObject; // @0x{qm.va:08x} 16B")
            sigs = [m for m in qm.methods if m.kind == "signal"]
            slots = [m for m in qm.methods if m.kind == "slot"]
            if sigs:
                lines.append("    // --- Qt4 signals (staticMetaObject) ---")
                for s in sigs:
                    lines.append(f"    //   signal: {s.signature}")
                lines.append("")
            if slots:
                lines.append("    // --- Qt4 slots (staticMetaObject) ---")
                for s in slots:
                    lines.append(f"    //   slot:   {s.signature}")
                lines.append("")
        if cls.vtable_slots:
            lines.append("    // --- Virtual table slots ---")
            for sl in cls.vtable_slots:
                lines.append(f"    // slot[{sl.index:2d}] @ 0x{sl.target_va:08x}: {sl.demangled}")
            lines.append("")
        if cls.methods:
            lines.append("    // --- Discovered methods (.symtab) ---")
            for va, sz, sym, dm in cls.methods:
                lines.append(f"    // 0x{va:08x} ({sz} B) {sym}")
                lines.append(f"    //   {dm};")
        lines.append(f"{indent}}};")
        lines.extend(f"{'    ' * i}}} // namespace {ns}" for i, ns in enumerate(reversed(ns_parts), start=len(ns_parts) - 1))
        lines.extend(["", f"#endif // {guard}", ""])
        (out_dir / f"{safe}.h").write_text("\n".join(lines), encoding="utf-8")
        written += 1
    return written


# ---------------------------------------------------------------------------
# 3. Qt 4 QMetaObject (staticMetaObject) Parser
# ---------------------------------------------------------------------------


@dataclass
class QtMethodMeta:
    kind: str  # "signal", "slot", "method"
    signature: str
    parameters: str
    return_type: str
    tag: str
    flags: int


@dataclass
class QtPropertyMeta:
    name: str
    type_name: str
    flags: int


@dataclass
class QtEnumMeta:
    name: str
    flags: int
    values: list[tuple[str, int]] = field(default_factory=list)


@dataclass
class QtMetaObjectInfo:
    symbol: str
    va: int
    class_name: str
    super_class: str
    revision: int
    classinfo: list[tuple[str, str]] = field(default_factory=list)
    methods: list[QtMethodMeta] = field(default_factory=list)
    properties: list[QtPropertyMeta] = field(default_factory=list)
    enums: list[QtEnumMeta] = field(default_factory=list)


def _qt4_str(img: ELFImage, stringdata_va: int, offset: int) -> str:
    return img.read_cstring(stringdata_va + offset) or ""


def extract_qt4_metaobjects(img: ELFImage, class_filter: str | None = None) -> list[QtMetaObjectInfo]:
    """Parse all Qt 4 ``staticMetaObject`` structs from an ELF binary."""
    rx = re.compile(class_filter, re.IGNORECASE) if class_filter else None
    qmo_syms = [
        (n, va, sz)
        for n, (va, sz, _) in img.syms_by_name.items()
        if "16staticMetaObjectE" in n and va != 0
    ]

    results: list[QtMetaObjectInfo] = []
    for sym, va, _ in sorted(qmo_syms, key=lambda x: x[1]):
        # Qt 4 QMetaObject: { superdata, stringdata, data, extradata }
        super_va, super_sym = img.resolve_ptr_symbol(va)
        stringdata_va = img.read_ptr(va + img.ptr_size) or 0
        data_va = img.read_ptr(va + 2 * img.ptr_size) or 0
        if stringdata_va == 0 or data_va == 0:
            continue

        # Qt 4 meta-object data header (uint32 array, revision 1..6)
        hdr = [img.read_u32(data_va + 4 * i) for i in range(14)]
        if any(x is None for x in hdr[:10]):
            continue
        revision = hdr[0] or 0
        if revision < 1 or revision > 6:
            continue

        class_name = _qt4_str(img, stringdata_va, hdr[1] or 0)
        if rx and not rx.search(class_name):
            continue

        if super_sym:
            super_dm = demangle_batch([super_sym]).get(super_sym, super_sym)
            super_class = super_dm.removesuffix("::staticMetaObject").strip()
        elif super_va:
            super_class = f"0x{super_va:08x}"
        else:
            super_class = ""

        info = QtMetaObjectInfo(
            symbol=sym,
            va=va,
            class_name=class_name,
            super_class=super_class,
            revision=revision,
        )

        # ClassInfo: count @ hdr[2], data_idx @ hdr[3] (2 uints per entry)
        ci_cnt, ci_idx = hdr[2] or 0, hdr[3] or 0
        for i in range(min(ci_cnt, 64)):
            k_off = img.read_u32(data_va + 4 * (ci_idx + 2 * i)) or 0
            v_off = img.read_u32(data_va + 4 * (ci_idx + 2 * i + 1)) or 0
            info.classinfo.append((_qt4_str(img, stringdata_va, k_off), _qt4_str(img, stringdata_va, v_off)))

        # Methods (signals / slots / invokables): count @ hdr[4], data_idx @ hdr[5] (5 uints each)
        m_cnt, m_idx = hdr[4] or 0, hdr[5] or 0
        for i in range(min(m_cnt, 512)):
            base = data_va + 4 * (m_idx + 5 * i)
            sig_off = img.read_u32(base) or 0
            prm_off = img.read_u32(base + 4) or 0
            ret_off = img.read_u32(base + 8) or 0
            tag_off = img.read_u32(base + 12) or 0
            flags = img.read_u32(base + 16) or 0
            # Qt 4 MethodType bits (bits 2..3): 0x00=Method, 0x04=Signal, 0x08=Slot, 0x0c=Constructor
            mtype = flags & 0x0C
            kind = {0x04: "signal", 0x08: "slot", 0x0C: "constructor"}.get(mtype, "method")
            info.methods.append(
                QtMethodMeta(
                    kind=kind,
                    signature=_qt4_str(img, stringdata_va, sig_off),
                    parameters=_qt4_str(img, stringdata_va, prm_off),
                    return_type=_qt4_str(img, stringdata_va, ret_off),
                    tag=_qt4_str(img, stringdata_va, tag_off),
                    flags=flags,
                )
            )

        # Properties: count @ hdr[6], data_idx @ hdr[7] (3 uints each)
        p_cnt, p_idx = hdr[6] or 0, hdr[7] or 0
        for i in range(min(p_cnt, 256)):
            base = data_va + 4 * (p_idx + 3 * i)
            name_off = img.read_u32(base) or 0
            type_off = img.read_u32(base + 4) or 0
            flags = img.read_u32(base + 8) or 0
            info.properties.append(
                QtPropertyMeta(
                    name=_qt4_str(img, stringdata_va, name_off),
                    type_name=_qt4_str(img, stringdata_va, type_off),
                    flags=flags,
                )
            )

        # Enums: count @ hdr[8], data_idx @ hdr[9] (4 uints each)
        e_cnt, e_idx = hdr[8] or 0, hdr[9] or 0
        for i in range(min(e_cnt, 128)):
            base = data_va + 4 * (e_idx + 4 * i)
            name_off = img.read_u32(base) or 0
            flags = img.read_u32(base + 4) or 0
            val_cnt = img.read_u32(base + 8) or 0
            val_idx = img.read_u32(base + 12) or 0
            em = QtEnumMeta(name=_qt4_str(img, stringdata_va, name_off), flags=flags)
            for j in range(min(val_cnt, 256)):
                k_off = img.read_u32(data_va + 4 * (val_idx + 2 * j)) or 0
                val = img.read_i32(data_va + 4 * (val_idx + 2 * j + 1)) or 0
                em.values.append((_qt4_str(img, stringdata_va, k_off), val))
            info.enums.append(em)

        results.append(info)

    return sorted(results, key=lambda r: r.class_name)


# ---------------------------------------------------------------------------
# 4. DWARF .debug_info Extractor
# ---------------------------------------------------------------------------


@dataclass
class DwarfField:
    name: str
    offset: int
    type_name: str


@dataclass
class DwarfStruct:
    name: str
    byte_size: int
    fields: list[DwarfField] = field(default_factory=list)


@dataclass
class DwarfFunc:
    name: str
    low_pc: int
    high_pc: int
    cu_file: str


def _die_str(die: Any, attr: str) -> str:
    a = die.attributes.get(attr)
    if a is None:
        return ""
    val = a.value
    return val.decode("utf-8", errors="replace") if isinstance(val, bytes) else str(val)


def _resolve_dwarf_type(die: Any, cu_dies: dict[int, Any], depth: int = 0) -> str:
    if depth > 8 or "DW_AT_type" not in die.attributes:
        return "void"
    ref_attr = die.attributes["DW_AT_type"]
    target_off = die.cu.cu_offset + ref_attr.value if ref_attr.form.startswith("DW_FORM_ref") and ref_attr.form != "DW_FORM_ref_addr" else ref_attr.value
    t_die = cu_dies.get(target_off)
    if t_die is None:
        return "uint32_t"
    tag = t_die.tag
    name = _die_str(t_die, "DW_AT_name")
    if tag == "DW_TAG_pointer_type":
        return f"{_resolve_dwarf_type(t_die, cu_dies, depth + 1)} *"
    if tag == "DW_TAG_const_type":
        return f"const {_resolve_dwarf_type(t_die, cu_dies, depth + 1)}"
    if tag == "DW_TAG_array_type":
        return f"{_resolve_dwarf_type(t_die, cu_dies, depth + 1)}[]"
    if tag in ("DW_TAG_base_type", "DW_TAG_typedef"):
        return name or "int"
    if tag == "DW_TAG_structure_type":
        return f"struct {name}" if name else "struct <anon>"
    if tag == "DW_TAG_union_type":
        return f"union {name}" if name else "union <anon>"
    if tag == "DW_TAG_enumeration_type":
        return f"enum {name}" if name else "enum <anon>"
    return name or "void"


def extract_dwarf(img: ELFImage) -> dict[str, Any]:
    """Extract CUs, struct layouts, and function ranges from DWARF ``.debug_info``."""
    if not img.elf.has_dwarf_info():
        return {"has_dwarf": False, "cus": [], "structs": [], "functions": []}

    dwarf = img.elf.get_dwarf_info()
    cus: list[str] = []
    structs: dict[str, DwarfStruct] = {}
    funcs: list[DwarfFunc] = []

    for cu in dwarf.iter_CUs():
        top = cu.get_top_DIE()
        cu_name = _die_str(top, "DW_AT_name") or "<unknown>"
        cus.append(cu_name)
        cu_dies = {d.offset: d for d in cu.iter_DIEs()}

        for die in cu.iter_DIEs():
            if die.tag == "DW_TAG_structure_type":
                sname = _die_str(die, "DW_AT_name")
                bsize = die.attributes.get("DW_AT_byte_size")
                if not sname or bsize is None or sname in structs:
                    continue
                ds = DwarfStruct(name=sname, byte_size=int(bsize.value))
                for child in die.iter_children():
                    if child.tag != "DW_TAG_member":
                        continue
                    fname = _die_str(child, "DW_AT_name") or "<anon>"
                    loc = child.attributes.get("DW_AT_data_member_location")
                    off = int(loc.value) if (loc is not None and isinstance(loc.value, int)) else 0
                    tname = _resolve_dwarf_type(child, cu_dies)
                    ds.fields.append(DwarfField(name=fname, offset=off, type_name=tname))
                structs[sname] = ds
            elif die.tag == "DW_TAG_subprogram":
                fname = _die_str(die, "DW_AT_name")
                low = die.attributes.get("DW_AT_low_pc")
                high = die.attributes.get("DW_AT_high_pc")
                if not fname or low is None:
                    continue
                low_pc = int(low.value)
                high_pc = int(high.value) if high is not None else 0
                if high is not None and high.form != "DW_FORM_addr":
                    high_pc = low_pc + high_pc
                funcs.append(DwarfFunc(name=fname, low_pc=low_pc, high_pc=high_pc, cu_file=cu_name))

    return {
        "has_dwarf": True,
        "cus": cus,
        "structs": sorted(structs.values(), key=lambda s: s.name),
        "functions": sorted(funcs, key=lambda f: f.low_pc),
    }


def emit_dwarf_header(dwarf_data: dict[str, Any], out_path: Path) -> None:
    lines = [
        "/* Auto-extracted DWARF struct definitions */",
        "#ifndef REBREW_DWARF_TYPES_H",
        "#define REBREW_DWARF_TYPES_H",
        "#include <stdint.h>",
        "",
    ]
    for st in dwarf_data["structs"]:
        lines.append(f"/* sizeof(struct {st.name}) == {st.byte_size} (0x{st.byte_size:x}) */")
        lines.append(f"struct {st.name} {{")
        for fld in st.fields:
            lines.append(f"    /* +0x{fld.offset:02x} */ {fld.type_name} {fld.name};")
        lines.append("};")
        lines.append("")
    lines.append("#endif /* REBREW_DWARF_TYPES_H */")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(lines) + "\n", encoding="utf-8")


# ---------------------------------------------------------------------------
# CLI Entrypoint
# ---------------------------------------------------------------------------


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Import STT_FILE TUs, C++ RTTI/vtables, Qt4 QMetaObject, and DWARF types from ELF binaries."
    )
    sub = ap.add_subparsers(dest="cmd", required=True)

    p_sum = sub.add_parser("summary", help="Print combined inventory of TUs, C++ classes, Qt4 meta, and DWARF")
    p_sum.add_argument("elf", type=Path)
    p_sum.add_argument("--rebrew-toml", type=Path, default=None)
    p_sum.add_argument("--json", action="store_true")

    p_tus = sub.add_parser("tus", help="Group .symtab functions by STT_FILE translation unit")
    p_tus.add_argument("elf", type=Path)
    p_tus.add_argument("--rebrew-toml", type=Path, default=None)
    p_tus.add_argument("--filter", default=None, help="Regex filter on STT_FILE path")
    p_tus.add_argument("--top", type=int, default=30, help="Show top N TUs by remaining bytes (0 = all)")
    p_tus.add_argument("--emit-skeletons", type=Path, default=None, help="Write per-TU .cpp skeletons to directory")
    p_tus.add_argument("--module", default="FIRMWAREEXE", help="Rebrew module tag for skeletons")
    p_tus.add_argument("--json", action="store_true")

    p_cls = sub.add_parser("classes", help="Extract Itanium C++ ABI RTTI (_ZTI*), vtables (_ZTV*), and methods")
    p_cls.add_argument("elf", type=Path)
    p_cls.add_argument("--class", dest="class_filter", default=None, help="Regex filter on class name")
    p_cls.add_argument("--emit-headers", type=Path, default=None, help="Scaffold C++ .h headers into directory")
    p_cls.add_argument("--top", type=int, default=25)
    p_cls.add_argument("--json", action="store_true")

    p_qt = sub.add_parser("qt-meta", help="Extract Qt 4 QMetaObject (signals, slots, properties, enums)")
    p_qt.add_argument("elf", type=Path)
    p_qt.add_argument("--class", dest="class_filter", default=None, help="Regex filter on QObject class name")
    p_qt.add_argument("--json", action="store_true")

    p_dw = sub.add_parser("dwarf", help="Extract DWARF .debug_info CUs, structs, and function ranges")
    p_dw.add_argument("elf", type=Path)
    p_dw.add_argument("--emit-header", type=Path, default=None, help="Write extracted DWARF structs to C header")
    p_dw.add_argument("--json", action="store_true")

    args = ap.parse_args()
    if not args.elf.is_file():
        print(f"error: ELF file not found: {args.elf}", file=sys.stderr)
        return 2

    with ELFImage(args.elf) as img:
        if args.cmd == "summary":
            statuses = load_rebrew_statuses(args.rebrew_toml)
            tus = extract_tus(img, statuses, demangle=False)
            classes = extract_classes(img)
            qt_metas = extract_qt4_metaobjects(img)
            dw = extract_dwarf(img)
            total_funcs = sum(len(t.functions) for t in tus)
            matched_funcs = sum(t.matched_count for t in tus)
            out = {
                "elf": str(args.elf),
                "tus": len(tus),
                "functions": total_funcs,
                "matched_functions": matched_funcs,
                "classes": len(classes),
                "vtables": sum(1 for c in classes if c.vtable_va),
                "rtti": sum(1 for c in classes if c.rtti_va),
                "qt4_metaobjects": len(qt_metas),
                "qt4_signals": sum(sum(1 for m in q.methods if m.kind == "signal") for q in qt_metas),
                "qt4_slots": sum(sum(1 for m in q.methods if m.kind == "slot") for q in qt_metas),
                "dwarf_cus": len(dw["cus"]),
                "dwarf_structs": len(dw["structs"]),
                "dwarf_functions": len(dw["functions"]),
            }
            if args.json:
                print(json.dumps(out, indent=2))
            else:
                print(f"=== C++ ELF Metadata Summary: {args.elf.name} ===")
                print(f"  STT_FILE TUs     : {out['tus']:,} ({out['functions']:,} funcs, {out['matched_functions']:,} matched)")
                print(f"  C++ Classes      : {out['classes']:,} ({out['rtti']:,} RTTI _ZTI*, {out['vtables']:,} vtables _ZTV*)")
                print(f"  Qt4 QMetaObjects : {out['qt4_metaobjects']:,} ({out['qt4_signals']:,} signals, {out['qt4_slots']:,} slots)")
                print(f"  DWARF .debug_info: {out['dwarf_cus']:,} CUs, {out['dwarf_structs']:,} structs, {out['dwarf_functions']:,} funcs")
            return 0

        if args.cmd == "tus":
            statuses = load_rebrew_statuses(args.rebrew_toml)
            tus = extract_tus(img, statuses, file_filter=args.filter, demangle=bool(args.emit_skeletons or args.json))
            tus.sort(key=lambda t: -(t.total_bytes - t.matched_bytes))
            if args.emit_skeletons:
                n = emit_tu_skeletons(tus, args.emit_skeletons, args.module)
                print(
                    f"Wrote {n} TU skeleton file(s) to {args.emit_skeletons}",
                    file=sys.stderr if args.json else sys.stdout,
                )
            if args.json:
                print(
                    json.dumps(
                        [
                            {
                                "file": t.file,
                                "total_funcs": len(t.functions),
                                "matched_funcs": t.matched_count,
                                "total_bytes": t.total_bytes,
                                "matched_bytes": t.matched_bytes,
                                "functions": [asdict(f) for f in t.functions],
                            }
                            for t in (tus[: args.top] if args.top > 0 else tus)
                        ],
                        indent=2,
                    )
                )
            else:
                show = tus[: args.top] if args.top > 0 else tus
                print(f"{'Matched':>11}  {'Rem Bytes':>10}  {'Tot Bytes':>10}  STT_FILE")
                print("-" * 78)
                for t in show:
                    rem = t.total_bytes - t.matched_bytes
                    print(f"{t.matched_count:5d}/{len(t.functions):<5d}  {rem:10,d}  {t.total_bytes:10,d}  {t.file}")
            return 0

        if args.cmd == "classes":
            classes = extract_classes(img, class_filter=args.class_filter)
            if args.emit_headers:
                qt_map = {m.class_name: m for m in extract_qt4_metaobjects(img, class_filter=args.class_filter)}
                n = emit_class_headers(classes, args.emit_headers, qt_metas=qt_map)
                print(
                    f"Wrote {n} C++ header scaffold(s) to {args.emit_headers}",
                    file=sys.stderr if args.json else sys.stdout,
                )
            if args.json:
                print(json.dumps([asdict(c) for c in classes], indent=2))
            else:
                show = classes[: args.top] if (not args.class_filter and args.top > 0) else classes
                for c in show:
                    bases = ", ".join(
                        f"{'virtual ' if b.is_virtual else ''}{b.name}(+0x{b.offset:x})" for b in c.bases
                    ) or "(none)"
                    print(f"class {c.name}  [bases: {bases}]  rtti=0x{c.rtti_va:08x} vtable=0x{c.vtable_va:08x} ({len(c.vtable_slots)} slots, {len(c.methods)} methods)")
                    if args.class_filter:
                        for sl in c.vtable_slots:
                            print(f"  vtable[{sl.index:2d}] @ 0x{sl.target_va:08x}: {sl.demangled}")
            return 0

        if args.cmd == "qt-meta":
            metas = extract_qt4_metaobjects(img, class_filter=args.class_filter)
            if args.json:
                print(json.dumps([asdict(m) for m in metas], indent=2))
            else:
                for m in metas:
                    sigs = [x for x in m.methods if x.kind == "signal"]
                    slots = [x for x in m.methods if x.kind == "slot"]
                    print(f"{m.class_name} : {m.super_class or '<root>'}  (rev={m.revision}, {len(sigs)} signals, {len(slots)} slots, {len(m.properties)} props, {len(m.enums)} enums)")
                    if args.class_filter:
                        for s in sigs:
                            print(f"  signal: {s.signature}")
                        for s in slots:
                            print(f"  slot  : {s.signature}")
                        for p in m.properties:
                            print(f"  prop  : {p.type_name} {p.name}")
                        for e in m.enums:
                            vals = ", ".join(f"{k}={v}" for k, v in e.values[:8])
                            print(f"  enum  : {e.name} {{ {vals} }}")
            return 0

        if args.cmd == "dwarf":
            dw = extract_dwarf(img)
            if args.emit_header:
                emit_dwarf_header(dw, args.emit_header)
                print(
                    f"Wrote {len(dw['structs'])} DWARF struct(s) to {args.emit_header}",
                    file=sys.stderr if args.json else sys.stdout,
                )
            if args.json:
                print(
                    json.dumps(
                        {
                            "has_dwarf": dw["has_dwarf"],
                            "cus": dw["cus"],
                            "structs": [asdict(s) for s in dw["structs"]],
                            "functions": [asdict(f) for f in dw["functions"]],
                        },
                        indent=2,
                    )
                )
            else:
                print(f"DWARF: {len(dw['cus'])} CUs, {len(dw['structs'])} structs, {len(dw['functions'])} functions")
                for st in dw["structs"][:20]:
                    print(f"  struct {st.name} ({st.byte_size} B, {len(st.fields)} fields)")
            return 0

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
