"""Offline unit tests for tools/cpp_elf_import.py.

Compiles a small synthetic C++11 + DWARF + mock-Qt4 ELF binary into ``tmp_path``
using the host ``g++`` toolchain so tests run completely offline without any
proprietary firmware binaries.  When ``original/firmwareexe-rebrew/firmwareExe``
is present locally, an additional smoke test validates real-world extraction.
"""

from __future__ import annotations

import json
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

REPO_ROOT = Path(__file__).resolve().parents[2]
TOOL = REPO_ROOT / "tools" / "cpp_elf_import.py"
FIRMWARE_EXE = REPO_ROOT / "original" / "firmwareexe-rebrew" / "firmwareExe"

SYNTHETIC_CPP = r"""
#include <stdint.h>

struct SensorPacket {
    uint32_t magic;
    uint16_t temp_c;
    uint16_t flags;
    int32_t  position_um;
};

class Base {
public:
    int base_val;
    Base() : base_val(1) {}
    virtual ~Base() {}
    virtual int compute(int x) const { return x + base_val; }
};

class Mixin {
public:
    int mixin_val;
    Mixin() : mixin_val(2) {}
    virtual ~Mixin() {}
    virtual int tag() const { return mixin_val; }
};

class Derived : public Base {
public:
    int extra;
    Derived() : extra(3) {}
    virtual ~Derived() {}
    virtual int compute(int x) const { return x * extra + base_val; }
    int helper(const SensorPacket *p) const { return p ? (int)p->temp_c : 0; }
};

class Multi : public Base, public Mixin {
public:
    int m_val;
    Multi() : m_val(4) {}
    virtual ~Multi() {}
    virtual int compute(int x) const { return x + m_val; }
    virtual int tag() const { return m_val; }
};

// Mock Qt 4 QMetaObject (revision 6) matching Qt 4.8 ABI layout:
//   struct QMetaObject { const QMetaObject *superdata; const char *stringdata;
//                        const uint *data; const void *extradata; };
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};

// String table offsets:
//   0:  "MockWidget\0"   (11)
//   11: "\0"             (1)
//   12: "changed(int)\0" (13)
//   25: "onReset()\0"    (10)
//   35: "enabled\0"      (8)
//   43: "bool\0"         (5)
//   48: "Mode\0"         (5)
//   53: "Fast\0"         (5)
//   58: "Slow\0"         (5)
static const char mock_stringdata[] =
    "MockWidget\0"
    "\0"
    "changed(int)\0"
    "onReset()\0"
    "enabled\0"
    "bool\0"
    "Mode\0"
    "Fast\0"
    "Slow\0";

static const uint32_t mock_data[] = {
    6,   // revision = 6 (Qt 4.8)
    0,   // classname -> "MockWidget"
    0, 0, // classinfo count, offset
    2, 14, // methods count=2, offset=14
    1, 24, // properties count=1, offset=24
    1, 27, // enums count=1, offset=27
    0, 0,  // constructors
    0,     // flags
    1,     // signalCount = 1
    // Methods @ 14 (5 uints each): sig, params, type, tag, flags
    12, 11, 11, 11, 0x05, // signal changed(int) (0x04 | 0x01)
    25, 11, 11, 11, 0x0a, // slot   onReset()    (0x08 | 0x02)
    // Properties @ 24 (3 uints each): name, type, flags
    35, 43, 0x00095103,
    // Enums @ 27 (4 uints each): name, flags, count, data_offset
    48, 0x0, 2, 31,
    // Enum values @ 31 (2 uints each): key, value
    53, 1,
    58, 2,
    0,
};

class MockWidget {
public:
    static const QMetaObject staticMetaObject;
};

const QMetaObject MockWidget::staticMetaObject = {
    0, mock_stringdata, mock_data, 0
};

int main() {
    SensorPacket pkt = {0x12345678u, 200u, 1u, -50};
    Derived d;
    Multi m;
    return d.compute(m.tag()) + d.helper(&pkt) + (MockWidget::staticMetaObject.data[0] == 6 ? 0 : 1);
}
"""


def _find_python() -> str:
    candidates = [
        sys.executable,
        str(REPO_ROOT / ".venv" / "bin" / "python"),
        shutil.which("python3") or "python3",
    ]
    for py in candidates:
        if not py:
            continue
        try:
            probe = subprocess.run(
                [py, "-c", "import elftools"],
                capture_output=True,
                text=True,
                timeout=30,
            )
        except (OSError, subprocess.TimeoutExpired):
            continue
        if probe.returncode == 0:
            return py
    pytest.skip("pyelftools not available in any Python environment")


_PYTHON = None


def _run_tool(*args: str) -> subprocess.CompletedProcess[str]:
    global _PYTHON
    if _PYTHON is None:
        _PYTHON = _find_python()
    return subprocess.run(
        [_PYTHON, str(TOOL), *args],
        capture_output=True,
        text=True,
        check=True,
        timeout=120,
    )


@pytest.fixture(scope="module")
def synthetic_elf(tmp_path_factory: pytest.TempPathFactory) -> Path:
    if shutil.which("g++") is None:
        pytest.skip("g++ not available")
    workdir = tmp_path_factory.mktemp("cpp_elf_import")
    src = workdir / "sample_widget.cpp"
    out = workdir / "sample_widget.elf"
    src.write_text(SYNTHETIC_CPP, encoding="utf-8")
    subprocess.run(
        ["g++", "-g", "-O0", "-std=gnu++11", "-no-pie", str(src), "-o", str(out)],
        check=True,
        capture_output=True,
        text=True,
        timeout=60,
    )
    return out


def test_summary_json(synthetic_elf: Path) -> None:
    res = _run_tool("summary", str(synthetic_elf), "--json")
    data = json.loads(res.stdout)
    assert data["tus"] >= 1
    assert data["classes"] >= 4
    assert data["rtti"] >= 4
    assert data["vtables"] >= 4
    assert data["qt4_metaobjects"] == 1
    assert data["qt4_signals"] == 1
    assert data["qt4_slots"] == 1
    assert data["dwarf_cus"] >= 1
    assert data["dwarf_structs"] >= 1


def test_tus_and_skeletons(synthetic_elf: Path, tmp_path: Path) -> None:
    res = _run_tool("tus", str(synthetic_elf), "--filter", "sample_widget", "--json")
    tus = json.loads(res.stdout)
    assert len(tus) == 1
    tu = tus[0]
    assert "sample_widget.cpp" in tu["file"]
    assert tu["total_funcs"] >= 3
    first_va = tu["functions"][0]["va"]

    # Create a minimal rebrew-functions.toml marking first_va as EXACT
    toml_path = tmp_path / "rebrew-functions.toml"
    toml_path.write_text(
        f'["SAMPLE.0x{first_va:08x}"]\nstatus = "EXACT"\nsize = 16\n',
        encoding="utf-8",
    )
    skel_dir = tmp_path / "skeletons"
    res2 = _run_tool(
        "tus",
        str(synthetic_elf),
        "--rebrew-toml",
        str(toml_path),
        "--filter",
        "sample_widget",
        "--emit-skeletons",
        str(skel_dir),
        "--module",
        "SAMPLE",
    )
    assert "Wrote 1 TU skeleton" in res2.stdout
    skel_file = skel_dir / "sample_widget.cpp"
    assert skel_file.is_file()
    content = skel_file.read_text(encoding="utf-8")
    assert "// ADDRESS: 0x" in content
    assert f"0x{first_va:08x}" not in content


def test_classes_rtti_vtable_and_headers(synthetic_elf: Path, tmp_path: Path) -> None:
    res = _run_tool("classes", str(synthetic_elf), "--json")
    classes = {c["name"]: c for c in json.loads(res.stdout)}

    assert "Derived" in classes
    derived = classes["Derived"]
    assert derived["rtti_kind"] == "single_inheritance"
    assert [b["name"] for b in derived["bases"]] == ["Base"]
    assert derived["bases"][0]["offset"] == 0
    assert any("Derived::compute" in s["demangled"] for s in derived["vtable_slots"])

    assert "Multi" in classes
    multi = classes["Multi"]
    assert multi["rtti_kind"] == "multiple_inheritance"
    base_map = {b["name"]: b["offset"] for b in multi["bases"]}
    assert base_map["Base"] == 0
    assert base_map["Mixin"] > 0

    hdr_dir = tmp_path / "headers"
    res2 = _run_tool(
        "classes",
        str(synthetic_elf),
        "--class",
        "^(Derived|Multi)$",
        "--emit-headers",
        str(hdr_dir),
    )
    assert "Wrote 2 C++ header scaffold" in res2.stdout
    derived_h = (hdr_dir / "Derived.h").read_text(encoding="utf-8")
    assert "class Derived : public Base" in derived_h
    assert "Derived::compute" in derived_h


def test_classes_qualified_namespace_and_lambda_skip(synthetic_elf: Path, tmp_path: Path) -> None:
    hdr_dir = tmp_path / "headers_ns"
    res = _run_tool(
        "classes",
        str(synthetic_elf),
        "--class",
        "^(Derived|Multi)$",
        "--emit-headers",
        str(hdr_dir),
    )
    assert "Wrote 2 C++ header scaffold" in res.stdout
    assert "class Derived : public Base" in (hdr_dir / "Derived.h").read_text(encoding="utf-8")
    import importlib.util

    # elftools lives in the interpreter _find_python picks, which may
    # differ from the pytest interpreter; load the tool with it.
    global _PYTHON
    if _PYTHON is None:
        _PYTHON = _find_python()
    site = subprocess.run(
        [_PYTHON, "-c", "import elftools, os; print(os.path.dirname(os.path.dirname(elftools.__file__)))"],
        capture_output=True,
        text=True,
        check=True,
        timeout=30,
    ).stdout.strip()
    if site not in sys.path:
        sys.path.insert(0, site)
    spec = importlib.util.spec_from_file_location("cpp_elf_import", TOOL)
    assert spec is not None and spec.loader is not None
    mod = importlib.util.module_from_spec(spec)
    sys.modules["cpp_elf_import"] = mod
    spec.loader.exec_module(mod)
    ns_dir = tmp_path / "headers_qualified"
    classes = [
        mod.CppClassInfo(
            name="WIFINAMESPACE::Wifi",
            rtti_va=0x1000,
            bases=[mod.BaseClassInfo(name="QObject", offset=0)],
        ),
        mod.CppClassInfo(
            name="A::B::Deep",
            rtti_va=0x2000,
            bases=[mod.BaseClassInfo(name="A::B::Base", offset=0)],
        ),
        mod.CppClassInfo(name="OrcaServer::doOrcaServer()::{lambda(httplib::Request const&)#10}", rtti_va=0x3000),
        mod.CppClassInfo(name="AlibabaCloud::OSS::basic_streambuf_proxy<char, std::char_traits<char> >", rtti_va=0x4000),
    ]
    written = mod.emit_class_headers(classes, ns_dir)
    assert written == 2
    wifi = (ns_dir / "WIFINAMESPACE_Wifi.h").read_text(encoding="utf-8")
    assert "namespace WIFINAMESPACE {" in wifi
    assert "class Wifi : public QObject" in wifi
    assert "class WIFINAMESPACE::Wifi" not in wifi
    assert "} // namespace WIFINAMESPACE" in wifi
    deep = (ns_dir / "A_B_Deep.h").read_text(encoding="utf-8")
    assert "namespace A {" in deep and "namespace B {" in deep
    assert "class Deep : public Base" in deep
    assert list(ns_dir.glob("*lambda*")) == []
    assert list(ns_dir.glob("*streambuf*")) == []


def test_qt4_metaobject(synthetic_elf: Path) -> None:
    res = _run_tool("qt-meta", str(synthetic_elf), "--class", "^MockWidget$", "--json")
    metas = json.loads(res.stdout)
    assert len(metas) == 1
    m = metas[0]
    assert m["class_name"] == "MockWidget"
    assert m["revision"] == 6
    sigs = [x["signature"] for x in m["methods"] if x["kind"] == "signal"]
    slots = [x["signature"] for x in m["methods"] if x["kind"] == "slot"]
    assert sigs == ["changed(int)"]
    assert slots == ["onReset()"]
    assert any(p["name"] == "enabled" and p["type_name"] == "bool" for p in m["properties"])
    assert any(
        e["name"] == "Mode" and e["values"] == [["Fast", 1], ["Slow", 2]]
        for e in m["enums"]
    )


def _load_tool_module():
    import importlib.util

    # elftools lives in the interpreter _find_python picks, which may
    # differ from the pytest interpreter; make it importable here too, so
    # direct-module tests pass standalone (not only after a _run_tool test
    # has populated sys.path as a side effect).
    global _PYTHON
    if _PYTHON is None:
        _PYTHON = _find_python()
    site = subprocess.run(
        [_PYTHON, "-c", "import elftools, os; print(os.path.dirname(os.path.dirname(elftools.__file__)))"],
        capture_output=True,
        text=True,
        check=True,
        timeout=30,
    ).stdout.strip()
    if site not in sys.path:
        sys.path.insert(0, site)
    spec = importlib.util.spec_from_file_location("cpp_elf_import", TOOL)
    assert spec is not None and spec.loader is not None
    mod = importlib.util.module_from_spec(spec)
    sys.modules["cpp_elf_import"] = mod
    spec.loader.exec_module(mod)
    return mod


def test_qt_module_for_core_network_classes() -> None:
    mod = _load_tool_module()
    assert mod.qt_module_for("QTimer") == "QtCore"
    assert mod.qt_module_for("QProcess") == "QtCore"
    assert mod.qt_module_for("QThread") == "QtCore"
    assert mod.qt_module_for("QTcpSocket") == "QtNetwork"
    assert mod.qt_module_for("QMainWindow") == "QtGui"
    assert mod.qt_module_for("QDialog") == "QtGui"
    qt_root = REPO_ROOT / "build" / "upstream-libs" / "qt-4.8.6" / "include"
    if qt_root.is_dir():
        for name, module in mod._QT_MODULE.items():
            assert (qt_root / module / name).is_file(), f"{module}/{name} missing"


def test_sibling_base_and_namespace_indent(tmp_path: Path) -> None:
    mod = _load_tool_module()
    classes = [
        mod.CppClassInfo(
            name="ssio::object_message",
            rtti_va=0x1000,
            bases=[mod.BaseClassInfo(name="ssio::message", offset=0)],
        ),
        mod.CppClassInfo(
            name="WIFINAMESPACE::Wifi",
            rtti_va=0x2000,
            bases=[mod.BaseClassInfo(name="QObject", offset=0)],
        ),
    ]
    assert mod.emit_class_headers(classes, tmp_path) == 2
    ssio = (tmp_path / "ssio_object_message.h").read_text(encoding="utf-8")
    assert "class object_message : public message" in ssio
    wifi = (tmp_path / "WIFINAMESPACE_Wifi.h").read_text(encoding="utf-8")
    assert "    class Wifi : public QObject" in wifi
    assert "\n    public:" in wifi
    assert "\npublic:" not in wifi


def test_dwarf_structs_and_header(synthetic_elf: Path, tmp_path: Path) -> None:
    out_h = tmp_path / "dwarf_types.h"
    res = _run_tool(
        "dwarf",
        str(synthetic_elf),
        "--emit-header",
        str(out_h),
        "--json",
    )
    dw = json.loads(res.stdout)
    structs = {s["name"]: s for s in dw["structs"]}
    assert "SensorPacket" in structs
    pkt = structs["SensorPacket"]
    assert pkt["byte_size"] == 12
    members = {m["name"]: m["offset"] for m in pkt["fields"]}
    assert members == {"magic": 0, "temp_c": 4, "flags": 6, "position_um": 8}

    header_text = out_h.read_text(encoding="utf-8")
    assert "struct SensorPacket" in header_text
    assert "uint16_t temp_c" in header_text
    if shutil.which("g++") is not None:
        probe = subprocess.run(
            ["g++", "-std=gnu++11", "-fsyntax-only", "-x", "c++", str(out_h)],
            capture_output=True,
            text=True,
            timeout=60,
        )
        assert probe.returncode == 0, probe.stderr


def test_next_candidate_queue_filters_library_and_clusters() -> None:
    mod = _load_tool_module()

    def fn(va: int, size: int, symbol: str, demangled: str, status: str = "UNMATCHED"):
        return mod.TUFunction(va=va, size=size, symbol=symbol, demangled=demangled, bind="STB_GLOBAL", status=status)

    tus = [
        mod.TranslationUnit(file="mainWindow.cpp", functions=[
            fn(0x1000, 240, "_ZN10MainWindow12on_filament_clickedEv", "MainWindow::on_filament_clicked()"),
            fn(0x1100, 276, "_ZN10MainWindow11checkAppTipEv", "MainWindow::checkAppTip()"),
            fn(0x1200, 50, "_ZN5QListI7QStringE4freeEPN9QListData4DataE", "QList<QString>::free(QListData::Data*)"),
            fn(0x1300, 60, "_ZNSs4_Rep10_M_disposeERKSaIcE.part.0", "std::basic_string::_Rep::_M_dispose(std::allocator<char> const&) [clone .part.0]"),
            fn(0x1400, 40, "_GLOBAL__sub_I__ZN10MainWindowC1Ev", "_GLOBAL__sub_I__ZN10MainWindowC1Ev"),
            fn(0x1500, 8, "_ZN10MainWindow3fooEv", "MainWindow::foo()"),  # below 16 B band
            fn(0x1600, 2000, "_ZN10MainWindow3barEv", "MainWindow::bar()"),  # above 1500 B band
            fn(0x1700, 100, "_ZN10MainWindow4doneEv", "MainWindow::done()", status="RELOC"),
        ]),
        mod.TranslationUnit(file="common.cpp", functions=[
            fn(0x2000, 172, "_Z10strToUtf_8RK7QString", "strToUtf_8(QString const&)"),
            fn(0x2100, 208, "_Z16getEtcMacAddressv", "getEtcMacAddress()"),
        ]),
        # Library TU: excluded wholesale even for plain names.
        mod.TranslationUnit(file="json_value.cpp", functions=[
            fn(0x3000, 78, "_ZN4Json5Value4swapERS0_", "Json::Value::swap(Json::Value&)"),
        ]),
        mod.TranslationUnit(file="async_client.cpp", functions=[
            fn(0x3100, 188, "_ZN4mqtt12async_client9add_tokenERKSt10shared_ptrINS_5tokenEE", "mqtt::async_client::add_token(std::shared_ptr<mqtt::token> const&)"),
        ]),
        mod.TranslationUnit(file="OssClient.cc", functions=[
            fn(0x3200, 100, "_ZN15AlibabaCloud3OSS3OSS9fooEv", "AlibabaCloud::OSS::foo()"),
        ]),
    ]
    q = mod.build_candidate_queue(tus)
    vas = [c.va for c in q]
    # Both clusters tie at 2; size breaks the tie (172 < 208 < 240 < 276).
    assert vas == [0x2000, 0x2100, 0x1000, 0x1100], vas
    assert [c.owner for c in q] == ["", "", "MainWindow", "MainWindow"]
    s = mod.summarize_candidates(q)
    assert s["candidates"] == 4 and s["owners"]["MainWindow"] == 2
    # Wider band / status is opt-in, never the default.
    q2 = mod.build_candidate_queue(tus, min_size=0, max_size=5000, statuses=("UNMATCHED", "RELOC"))
    assert 0x1700 in [c.va for c in q2] and 0x1500 in [c.va for c in q2]

    # Library-owner classifier: Qt/std/boost/Json/mqtt out, first-party in.
    for lib in (
        "QList<QString>::free(QListData::Data*)",
        "void std::_Destroy<ffsdk::FileInfo>(ffsdk::FileInfo*)",
        "std::vector<ffsdk::FileInfo>::push_back(ffsdk::FileInfo const&)",
        "Json::Value::begin() const",
        "mqtt::async_client::publish(int)",
        "boost::regex_error::raise() const",
        "AlibabaCloud::OSS::Client::getBucket()",
        "virtual thunk to mqtt::async_client::set_callback(mqtt::callback&)",
        "__static_initialization_and_destruction_0(int, int)",
        # Return-type-prefixed / owner-less LIBRARY helpers in firmwareExe
        # (matched Qt 4.8.6 / libstdc++ rows): multi-word return type
        # defeats single-strip owner parsing; free helpers have no owner.
        "unsigned int const& std::max<unsigned int>(unsigned int const&, unsigned int const&)",
        "qStringComparisonHelper(QString const&, char const*)",
        "operator+(QString const&, char const*)",
        "void* qMetaTypeConstructHelper<std::basic_string<char, std::char_traits<char>, std::allocator<char> > >(std::basic_string<char, std::char_traits<char>, std::allocator<char> > const*)",
        "void qMetaTypeDeleteHelper<std::basic_string<char>*>(std::basic_string<char>*)",
        "__gthread_active_p()",
    ):
        assert mod._is_library_demangled(lib), lib
    for fp in (
        "MainWindow::checkAppTip()",
        "QrencodeApp::clearUserThum()",
        "WIFINAMESPACE::Wifi::getDisConnect()",
        "ffsdk::FileManager::copy(std::basic_string const&)",
        "PolarClient::polarCloudStop()",
        "strToUtf_8(QString const&)",
        "getEtcMacAddress()",
        # First-party free functions taking Qt args must not be read as
        # Qt-owned from their last argument type (firmwareExe common.cpp /
        # hotPlug.cpp unmatched FUNCTION candidates).
        "ParseXYZEFField(QString, QString)",
        "read3mfConfig(QString, QMap<int, MFConfig>&)",
        "getMountPoint(QString const&, QString&)",
        "mountDev(QString const&, QString&)",
        "createQrenCode(QString, int)",
    ):
        assert not mod._is_library_demangled(fp), fp
    assert mod._is_library_tu("instances.cpp")
    assert mod._is_library_tu("OssClient.cc")
    assert mod._is_library_tu("rtmp.c")
    assert not mod._is_library_tu("mainWindow.cpp")
    assert not mod._is_library_tu("common.cpp")


def test_next_cli_on_synthetic_elf(synthetic_elf: Path) -> None:
    res = _run_tool("next", str(synthetic_elf), "--json", "--limit", "0")
    data = json.loads(res.stdout)
    assert "summary" in data and "candidates" in data
    for c in data["candidates"]:
        assert 16 <= c["size"] <= 1500
        assert not c["demangled"].startswith("_GLOBAL__sub_I")
        assert ".isra." not in c["symbol"] and ".part." not in c["symbol"]


@pytest.mark.skipif(not FIRMWARE_EXE.is_file(), reason="stock firmwareExe not present")
def test_firmwareexe_smoke() -> None:
    res = _run_tool("summary", str(FIRMWARE_EXE), "--json")
    data = json.loads(res.stdout)
    assert data["tus"] >= 300
    assert data["classes"] >= 500
    assert data["qt4_metaobjects"] >= 90
    assert data["dwarf_cus"] >= 15

    res_tu = _run_tool("tus", str(FIRMWARE_EXE), "--filter", "^mainWindow\\.cpp$", "--json")
    tus = json.loads(res_tu.stdout)
    assert len(tus) == 1
    assert tus[0]["total_funcs"] >= 250
