// TU layout: global Utils.cpp (-O2 -std=gnu++11, single original TU;
// tu-coverage.txt 125/164 matched, 164 FUNC total incl. boost::
// instantiations; .symtab 14 _ZN5Utils members, VA-ascending):
// leftTrim 0x00216b18, rightTrim, trim, toUpper, toLower,
// combine 0x00216ce4, startWith, endWith,
// isThreadExists 0x00216f0c (20B), split(string) 0x00216f20,
// split(boost::regex,bool) 0x00217060 (1160B),
// createThread 0x002174e8, killall 0x002177d8, system 0x00217f28
// (0x00216ad4 _Rep dispose precedes the block, not Utils).
// Bodies here (11 ADDRESS-anchored; `rebrew test` verifies all 11
// RELOC under this TU's two cflags sets, rebrew 6.154.0): 9 Utils
// bodies (-O2 -std=gnu++11) + setMax/on_btnClose_clicked in the
// Qt-gated section below (-O2 -std=gnu++11 -ffunction-sections
// -IQt include per their toml rows). 7 Utils rows are file-bound
// (leftTrim/rightTrim/trim/toUpper/toLower/startWith/endWith,
// kind=FUNCTION); LIBRARY audit re-confirmed 2026-12-15
// (rebrew 6.154.0, match-lib --dry-run): zero LIBRARY rows
// bound here (7 FUNCTION/RELOC, 622B) and zero third-party
// bodies defined here -- boost::regex/std::string helpers
// called below stay LIBRARY in their own TUs; toolchain-
// archive probes (libstdc++.a 5 matched 3 EXACT/2 RELOC 170B
// already LIBRARY, libc_nonshared.a 5 matched 1 EXACT/4 RELOC
// 96B: __libc_csu_init/fini, __stat/__fstat/stat64
// @0x3975d0..0x39762c, still no toml rows, libgcc.a/
// libsupc++.a 0) touch none of this TU's VAs. Combine
// (0x00216ce4, 382B), split(std::string)
// (0x00216f20, 320B), setMax (0x000d2ab4, 428B) and
// on_btnClose_clicked (0x001a9d58, 412B) have RELOC toml rows with
// no file/kind/symbol bind yet (rows hold only size/cflags/
// status) -- rehome refuses them ("no function row"); binding
// them needs `rebrew source register` (dry-run: 11 functions
// here), which writes rebrew-functions.toml (not hand-edited
// here), do not claim them bound.
// isThreadExists body @0x00216f0c (20B, -O2 no -std pin in its
// ff_batch7_controllers.cpp row) stays bound there (decl-only
// below emits no code, do not add a second body); consolidating
// it here would need `rebrew source rehome`
// 0x00216f0c=src/firmwareexe/ff_batch10_utils.cpp (source file
// must define it first) + deleting the body from the
// out-of-scope ff_batch7_controllers.cpp -- not a plain move.
// Consolidation re-verified 2026-12-14 lane-17, re-verified
// 2026-12-15 lane-17 (rebrew 6.154.0): `source rehome
// 0x216f0c=src/firmwareexe/ff_batch10_utils.cpp --dry-run`
// still refuses "does not define Utils::isThreadExists";
// `source register ff_batch10_utils.cpp --dry-run` = 11 fns
// (toml write, out of scope); rehome of the four unbound rows above
// (0x216ce4/0x216f20/0xd2ab4/0x1a9d58) refuses "no function row";
// applying any rebind writes rebrew-functions.toml (+
// ff_batch7_controllers.cpp for isThreadExists), both outside
// this lane's scope. `rebrew test` on this TU: 11/11 RELOC
// (9 Utils + 2 Qt-gated). Register-pending rows stay unbound;
// do not claim a clean utils.cpp rename.
// Boost split @0x00217060, createThread @0x002174e8,
// killall @0x002177d8, system @0x00217f28 are skeleton-only
// (skeletons/Utils.cpp, no toml row) and need boost::basic_regex
// / pthread surfaces this stub TU lacks -- out of scope here,
// not omitted by accident; ffsdk::Utils -O0 spellings in
// ff_batch8_ffsdk2.cpp/ff_batch9_o0_sdk*.cpp are the DISTINCT
// _ZN5ffsdk5Utils... class, not these bodies.
// Distinct from ffsdk::Utils (-O0 Utils.cpp block): ::Utils (-O2)
// vs ffsdk::Utils (-O0) are distinct classes (_ZN5Utils... vs
// _ZN5ffsdk5Utils...); do NOT merge -O0 ffsdk TUs with this -O2
// TU. Consolidation verdict (2026-12-14, re-verified): 9/14
// members body-bound here (7 file-bound + 2 register-pending);
// remaining 5 stay skeleton/ff_batch7_controllers until a
// rebind + boost surface re-earns RELOC here.

#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <algorithm>

extern "C" {
int isspace(int c);
int toupper(int c);
int tolower(int c);
}

class Utils {
public:
    static std::string leftTrim(const std::string &str);
    static std::string rightTrim(const std::string &str);
    static std::string trim(const std::string &str);
    static std::string toUpper(const std::string &str);
    static std::string toLower(const std::string &str);
    static std::string combine(const std::string &dir, const std::string &name);
    static bool startWith(const std::string &str, const std::string &prefix, bool ignoreCase);
    static bool endWith(const std::string &str, const std::string &suffix, bool ignoreCase);
    // Body @0x00216f0c bound in ff_batch7_controllers.cpp (see header);
    // declared here so this TU's class spelling is complete. No body.
    static bool isThreadExists(unsigned long tid);
    static std::vector<std::string> split(const std::string &str);
};

// ADDRESS: FIRMWAREEXE 0x00216b18
// SYMBOL: _ZN5Utils8leftTrimERKSs
std::string Utils::leftTrim(const std::string &str)
{
    size_t i = 0;
    while (i < str.size() && isspace((unsigned char)str[i])) {
        i++;
    }
    return str.substr(i);
}

// ADDRESS: FIRMWAREEXE 0x00216b74
// SYMBOL: _ZN5Utils9rightTrimERKSs
std::string Utils::rightTrim(const std::string &str)
{
    size_t len = str.size();
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        len--;
    }
    return str.substr(0, len);
}

// ADDRESS: FIRMWAREEXE 0x00216bb0
// SYMBOL: _ZN5Utils4trimERKSs
std::string Utils::trim(const std::string &str)
{
    size_t start = 0;
    size_t len = str.size();
    while (start < len && isspace((unsigned char)str[start])) {
        start++;
    }
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        len--;
    }
    return str.substr(start, len);
}

// ADDRESS: FIRMWAREEXE 0x00216c24
// SYMBOL: _ZN5Utils7toUpperERKSs
std::string Utils::toUpper(const std::string &str)
{
    std::string res = str;
    std::transform(str.begin(), str.end(), res.begin(),
                   [](char ch) { return static_cast<char>(::toupper(static_cast<unsigned char>(ch))); });
    return res;
}

// ADDRESS: FIRMWAREEXE 0x00216c84
// SYMBOL: _ZN5Utils7toLowerERKSs
std::string Utils::toLower(const std::string &str)
{
    std::string res = str;
    std::transform(str.begin(), str.end(), res.begin(),
                   [](char ch) { return static_cast<char>(::tolower(static_cast<unsigned char>(ch))); });
    return res;
}

// ADDRESS: FIRMWAREEXE 0x00216ce4
// SYMBOL: _ZN5Utils7combineERKSsS1_
std::string Utils::combine(const std::string &dir, const std::string &name)
{
    std::string prefix = dir;
    if (prefix.empty()) {
        prefix = "./";
    } else if (dir.at(dir.size() - 1) != '/' && !name.empty()) {
        prefix = dir + "/";
    }
    return prefix + name;
}

// ADDRESS: FIRMWAREEXE 0x00216e64
// SYMBOL: _ZN5Utils9startWithERKSsS1_b
bool Utils::startWith(const std::string &str, const std::string &prefix, bool ignoreCase)
{
    if (prefix.empty())
        return true;
    if (str.size() < prefix.size())
        return false;
    for (size_t i = 0; i < prefix.size(); ++i) {
        if (str[i] != prefix[i] && !ignoreCase && tolower((unsigned char)str[i]) != tolower((unsigned char)prefix[i]))
            return false;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x00216eb8
// SYMBOL: _ZN5Utils7endWithERKSsS1_b
bool Utils::endWith(const std::string &str, const std::string &suffix, bool ignoreCase)
{
    if (suffix.empty())
        return true;
    size_t off = str.size() - suffix.size();
    if (off != 0) {
        for (size_t i = 0; i < suffix.size(); ++i) {
            if (str[off + i] != suffix[i] && !ignoreCase && tolower((unsigned char)str[off + i]) != tolower((unsigned char)suffix[i]))
                return false;
        }
        return true;
    }
    return false;
}

extern template class std::vector<std::string>;

// ADDRESS: FIRMWAREEXE 0x00216f20
// SYMBOL: _ZN5Utils5splitERKSs
std::vector<std::string> Utils::split(const std::string &str)
{
    std::vector<std::string> res;
    size_t start = 0;
    size_t end = 0;
    while (end < str.size()) {
        while (start < str.size() && isspace((unsigned char)str[start])) {
            start++;
        }
        // No start>=size guard: stock split has none (0x216f88
        // cmp fp,r5; bls return only before the skip loop, then
        // 0x216fa4 reads str[end] unguarded) -- adding one broke
        // the RELOC match (72% sim). Trailing-space OOB read is
        // stock behaviour; do not "fix" here.
        end = start + 1;
        while (end < str.size() && !isspace((unsigned char)str[end])) {
            end++;
        }
        res.push_back(str.substr(start, end - start));
        start = end;
    }
    return res;
}

// ============================================================
// Qt-gated dialog slots (lane-17): ProgressDialog::setMax
// @0x000d2ab4 (428B) + LcdProtect::on_btnClose_clicked
// @0x001a9d58 (412B). Both stock bodies are
// `qCritical() << "../source/dialog/<file>.cpp" << __func__`
// (+ `<< max` for setMax) then one action (m_max=max /
// close()). Sibling bodies setButtonText/setLabelText/
// on_ok_clicked stay anchored in ff_batch7_ui.cpp (setValue
// likewise anchored there, toml row without file= bind); D0 in
// ff_batch7_dtors.cpp -- this section is the complement for the
// two unbound rows, same precedent as ff_batch8_singletons.cpp
// hosting MainWindow slots. Gated on the Qt include path so the
// 9 Utils rows above (-O2 -std=gnu++11, no -I/-ffunction-sections)
// are unaffected; QDebug stub mirrors
// camera_ui.cpp (stock-faithful: const char* insert inlines
// to QString::fromAscii + QTextStream::operator<<(QString),
// no quote wrapping; "setMax" literal spells __func__ --
// stock materialises it via movw/movt, not the __func__ pool).
// ============================================================
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QTextStream>)
#include <QtCore/QString>
#include <QtCore/QTextStream>

// Stock QDebug stub (camera_ui.cpp spelling, real Qt 4.8.6
// qdebug.h semantics minus QT_TRY/CATCH: stock pads are plain
// cleanup chains, no __cxa_begin_catch). Stream is 24B:
// ts+0, buffer+8, ref+12, type+16, space+20, message_output+21.
// Stock type store is 2 (QtCriticalMsg): both bodies below log
// via qCritical(), not qDebug() -- type word @stream+16 = 2 in
// firmwareExe (movs r2,#2; str [r4,#16] @0xd2afa / @0x1a9d9c).
class QDebug {
public:
    struct Stream {
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
        Stream(QtMsgType t) : ts(&buffer, QFlags<QIODevice::OpenModeFlag>(QIODevice::WriteOnly)), ref(1), type(t), space(true), message_output(true) {}
    } *stream;
    QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug() {
        if (!--stream->ref) {
            if (stream->message_output) {
                qt_message_output(stream->type, stream->buffer.toLocal8Bit().data());
            }
            delete stream;
        }
    }
    QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
};
inline QDebug qCriticalX() { return QDebug(QtCriticalMsg); }

#include <QtGui/QDialog>

// Canonical shared header is include/classes/ProgressDialog.h
// (Ui::ProgressDialog *ui @+0x14, int m_max @+0x18; setMax
// @0xd2ab4 ldr/str [this,#0x18]). rebrew compile line has no
// -I for include/, so this TU spells the same verified tail
// inline with real Qt types (was ad-hoc void *ui duplicate).
namespace Ui { struct ProgressDialog; }
class ProgressDialog : public QDialog {
public:
    Ui::ProgressDialog *ui; // +0x14
    int m_max;              // +0x18
    void setMax(int max);
};

// Canonical tail per ff_batch11_mainwindow.cpp (ctor
// _ZN10LcdProtectC1EP7QWidget @0x1aa0d4: new(4) Ui store
// [r5,#20] @0x1aa0fe, QString shared_null store [r5,#24]
// @0x1aa104; caller new(0x1c)/28 in showLcdProtect
// @0x499f6). Spelled here so this TU's LcdProtect layout
// matches the canonical tail; on_btnClose_clicked below
// touches no member, so this is codegen-neutral.
namespace Ui { struct LcdProtect; }
class LcdProtect : public QDialog {
public:
    Ui::LcdProtect *ui; // +0x14
    QString m_message;  // +0x18 (QString shared_null init in ctor)
    void on_btnClose_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000d2ab4
// SYMBOL: _ZN14ProgressDialog6setMaxEi
void ProgressDialog::setMax(int max)
{
    qCriticalX() << "../source/dialog/progressdialog.cpp" << "setMax" << max;
    m_max = max;
}

// ADDRESS: FIRMWAREEXE 0x001a9d58
// SYMBOL: _ZN10LcdProtect19on_btnClose_clickedEv
void LcdProtect::on_btnClose_clicked()
{
    qCriticalX() << "../source/dialog/lcdProtect.cpp" << __func__;
    close();
}
#endif
