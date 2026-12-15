#!/usr/bin/env python3
"""Read-only GNU ld 2.25 build-ID model for this stock ARM32 link pipeline.

Supply the ELF before sortextable/objcopy, not the delivered raw Image.
This models the observed BFD write-time buffers, not every GNU ld version.
"""

import hashlib
from io import BytesIO
import json
from pathlib import Path
import struct
import sys
import zlib

try:
    from elftools.common.exceptions import ELFError
    from elftools.elf.elffile import ELFFile
except ModuleNotFoundError as _elf_error:
    if _elf_error.name != 'elftools':
        raise
    ELFError = Exception  # type: ignore[assignment,misc]
    ELFFile = None  # type: ignore[assignment]
try:
    from elftools.construct.core import ConstructError
except Exception:  # vendored construct layout varies by pyelftools version
    ConstructError = None  # type: ignore[assignment,misc]

# pyelftools leaks ConstructError (note parsing), zlib.error
# (corrupt SHF_COMPRESSED section.data() decompression), and, on
# corrupt section headers, TypeError from a None section header
# besides ELFError (incl. ELFCompressionError from section.data()).
# Filter None: an `except (..., ())` fallback raises TypeError
# ("catching classes that do not inherit from BaseException")
# instead of catching the malformed-ELF error it guards.
_MALFORMED = tuple(exc for exc in (
    ELFError, IndexError, struct.error, TypeError, ConstructError,
    zlib.error) if exc is not None)


def _json_fields(header):
    # pyelftools field types vary by version (bytes for some header
    # fields); normalize so --headers JSON never leaks TypeError.
    return {key: bytes(value).hex() if isinstance(value, (bytes, bytearray)) else value
            for key, value in header.items()}


def _section_name(section):
    name = section.name
    if isinstance(name, (bytes, bytearray)):
        return bytes(name).decode('utf-8', 'replace')
    return name


def calculate(data, include_headers=False):
    if ELFFile is None:
        raise ModuleNotFoundError('pyelftools (elftools) is required: pip install pyelftools')
    if not isinstance(data, (bytes, bytearray, memoryview)):
        raise ValueError(f'expected a bytes-like ELF image, got {type(data).__name__}')
    if len(data) < 52:
        raise ValueError('expected at least a 52-byte ELF32 header')
    try:
        elf = ELFFile(BytesIO(data))
    except _MALFORMED as error:
        raise ValueError(f'malformed ELF: {error}') from error
    if not (elf.elfclass == 32 and elf.little_endian and elf['e_machine'] == 'EM_ARM'
            and elf['e_ehsize'] == 52 and elf['e_shentsize'] == 40
            and (not elf['e_phnum'] or elf['e_phentsize'] == 32)):
        raise ValueError('expected the stock pipeline\'s little-endian ARM32 ELF layout')
    try:
        notes = [(index, note) for index, section in enumerate(elf.iter_sections())
                 if section['sh_type'] == 'SHT_NOTE' for note in section.iter_notes()
                 if note['n_name'] == 'GNU' and note['n_type'] == 'NT_GNU_BUILD_ID']
    except _MALFORMED as error:
        raise ValueError(f'malformed ELF: {error}') from error
    if len(notes) != 1 or notes[0][1]['n_namesz'] != 4 or notes[0][1]['n_descsz'] != 20:
        raise ValueError('expected exactly one 20-byte GNU build-ID note')
    note_index, note = notes[0]
    header = bytearray(data[:52])
    struct.pack_into('<II', header, 28, 0, 0)  # BFD zeros e_phoff and e_shoff.
    fields = {key: value for key, value in elf.header.items() if key != 'e_ident'}
    fields.update(e_ident=data[:16].hex(), e_phoff=0, e_shoff=0)
    headers = {'elf': {'fields': fields, 'hashed_bytes': header.hex()},
               'program': [], 'section': []}
    digest = hashlib.sha1(header)
    for index in range(elf['e_phnum']):
        offset = elf['e_phoff'] + index * 32
        if offset + 32 > len(data):
            raise ValueError(
                f"program header {index} truncated: "
                f"expected {offset + 32} bytes, got {len(data)}")
        digest.update(data[offset:offset + 32])
        if include_headers:
            try:
                segment_header = elf.get_segment(index).header
            except _MALFORMED as error:
                raise ValueError(f'malformed ELF: {error}') from error
            headers['program'].append({'index': index,
                'fields': _json_fields(segment_header),
                'hashed_bytes': data[offset:offset + 32].hex()})
    for index, section in enumerate(elf.iter_sections()):
        offset = elf['e_shoff'] + index * 40
        if offset + 40 > len(data):
            raise ValueError(
                f"section header {index} truncated: "
                f"expected {offset + 40} bytes, got {len(data)}")
        header = bytearray(data[offset:offset + 40])
        struct.pack_into('<I', header, 16, 0)  # BFD zeros sh_offset.
        digest.update(header)
        section_name = _section_name(section)
        skipped = (section['sh_type'] == 'SHT_NOBITS'
                   or section_name in {'.symtab', '.strtab', '.shstrtab'})
        entry = {'index': index, 'name': section_name,
                 'fields': dict(_json_fields(section.header), sh_offset=0),
                 'hashed_bytes': header.hex(), 'contents_hashed': not skipped}
        if include_headers:
            headers['section'].append(entry)
        # These table contents are not materialized in BFD's checksum pass.
        if skipped:
            continue
        try:
            contents = bytearray(section.data())
        except _MALFORMED as error:
            raise ValueError(
                f'malformed ELF: section {section_name!r}: {error}') from error
        if len(contents) != section['sh_size']:
            raise ValueError(
                f"section {section_name!r} contents truncated: "
                f"expected {section['sh_size']} bytes, got {len(contents)}")
        if index == note_index:
            offset = note['n_offset'] - section['sh_offset']
            if offset < 0 or offset + 36 > len(contents):
                raise ValueError('GNU build-ID note extends past its section')
            # The entire generated GNU note is still zero in the hashed buffer.
            contents[offset:offset + 36] = bytes(36)
        digest.update(contents)
        if include_headers:
            entry['hashed_contents_sha256'] = hashlib.sha256(contents).hexdigest()
    computed = digest.hexdigest()
    # pyelftools returns n_desc as a hex str for GNU build-ID notes in some
    # versions and as raw bytes in others; normalize to hex str so the
    # comparison and JSON output work either way.
    stored = note['n_desc']
    if isinstance(stored, (bytes, bytearray)):
        stored = bytes(stored).hex()
    result = {'stored': stored, 'computed': computed,
              'matches': computed == stored}
    if include_headers:
        result['headers'] = headers
    return result


if __name__ == '__main__':
    if len(sys.argv) not in (2, 3) or (len(sys.argv) == 3 and sys.argv[2] != '--headers'):
        raise SystemExit(f'usage: {sys.argv[0]} PRE_SORT_ELF [--headers]')
    try:
        result = calculate(Path(sys.argv[1]).read_bytes(), include_headers=len(sys.argv) == 3)
    except (OSError, ValueError, ELFError, ModuleNotFoundError) as error:
        print(f'calculate-stock-build-id: {error}', file=sys.stderr)
        raise SystemExit(1)
    print(json.dumps(result, indent=2))
    raise SystemExit(0 if result['matches'] else 1)
