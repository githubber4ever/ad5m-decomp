// TU layout: global Utils -O2 -std=gnu++11, single original TU Utils.cpp
// (firmwareExe .symtab: Utils cluster 0x00216b18-0x00216f20; leftTrim
// 0x216b18 through split 0x216f20 in VA order, all 10 same flags - see
// rebrew-functions.toml). Distinct from ffsdk::Utils (-O0, ff_batch8_ffsdk2.cpp
// Utils.cpp block). Utils::isThreadExists @0x00216f0c is the 10th
// member, interleaved between endWith @0x00216eb8 and split @0x00216f20;
// its body stays bound in ff_batch7_controllers.cpp (same -O2 flags, its
// singleton decl there) -- rehoming it here needs a rebrew rebind (see
// ff_batch7_controllers.cpp TU-boundary note), so only the decl below
// (no body, no anchor) completes this class; decl-only emits no code.
// Do not merge with -O0 ffsdk TUs: ::Utils (-O2 std::string helpers) and
// ffsdk::Utils (-O0, ff_batch8_ffsdk2.cpp) are distinct classes with
// distinct mangling (_ZN5Utils... vs _ZN5ffsdk5Utils...); neither is a
// duplicate declaration of the other.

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
    static bool startWith(const std::string &str, const std::string &prefix, bool ignoreCase);
    static bool endWith(const std::string &str, const std::string &suffix, bool ignoreCase);
    static std::vector<std::string> split(const std::string &str);
    static std::string combine(const std::string &dir, const std::string &name);
    // Body @0x00216f0c bound in ff_batch7_controllers.cpp (see header);
    // declared here so this TU's class spelling is complete. No body.
    static bool isThreadExists(unsigned long tid);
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
    std::transform(str.begin(), str.end(), res.begin(), toupper);
    return res;
}

// ADDRESS: FIRMWAREEXE 0x00216c84
// SYMBOL: _ZN5Utils7toLowerERKSs
std::string Utils::toLower(const std::string &str)
{
    std::string res = str;
    std::transform(str.begin(), str.end(), res.begin(), tolower);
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
