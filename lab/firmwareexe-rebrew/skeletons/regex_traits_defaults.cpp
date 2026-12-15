// TU boundary (reconstructed): boost::re_detail regex_traits_defaults,
// -O0 with exceptions ON (r7 frame, stack-spilled locals in target;
// lookup_default_collate_name @0x2a2a38 is 0x108 only with EH landing
// pads for the allocator temporaries -- -fno-exceptions gives 0xea).
// Functions in VA order. Bodies verified size-exact (-O0 nm: 0x2a294c
// 0x48, 0x2a2994 0x30, 0x2a29c4 0x74, 0x2a2a38 0x108, 0x2a2b40/0x2a2b60
// 0x1e, 0x2a2b80/0x2a2b98 0x18, 0x2a2bb0/0x2a2bd0 0x20, 0x2a2bf0 0x26);
// get_default_syntax @0x2a294c bounds-checks via
// sizeof(_table)/sizeof(_table[0]) (target movs r2,#60 / cmp r3,r2 /
// bcs; a literal 60 folds to cmp #59/bhi at -O0 and shrinks by 2B).
// no ADDRESS anchors: no rebrew-functions.toml row names
// these VAs yet and an anchor on an unbound VA yields an invalid
// size of 0 - they stay unanchored until the metadata lane registers it (cf.
// ff_batch11_dialogs.cpp NetworkEth bodies). Symbols in VA order:
// 0x002a294c get_default_syntax, 0x002a2994 get_default_error_string,
// 0x002a29c4 is_combining_implementation,
// 0x002a2a38 lookup_default_collate_name, 0x002a2b40 do_global_lower(char),
// 0x002a2b60 do_global_upper(char), 0x002a2b80 do_global_lower(wchar_t),
// 0x002a2b98 do_global_upper(wchar_t),
// 0x002a2bb0 get_default_escape_syntax_type,
// 0x002a2bd0 get_default_syntax_type, 0x002a2bf0 std::operator==(char const*, string).

#include <string>
#include <ctype.h>
#include <wctype.h>
#include <string.h>

// Explicit-specialization declaration up front (definition at tail,
// VA order 0x2a2bf0 last): without it the tail definition follows
// implicit instantiation of std::operator== by the string compares
// in lookup_default_collate_name, which GCC rejects.
namespace std {
template <> bool operator==(const char *a, const basic_string<char> &b);
} // namespace std

namespace boost {
namespace regex_constants {
enum error_type { error_ok = 0, error_no_match = 1, error_invalid_regex = 2, error_invalid_collation = 3, error_invalid_classid = 4, error_escape = 5, error_bad_id = 6, error_bracket = 7, error_paren = 8, error_brace = 9, error_badrange = 10, error_range = 11, error_memory = 12, error_badrepeat = 13, error_complexity = 14, error_stack = 15, error_wrong_paren = 16, error_empty = 17, error_possessive = 18, error_unmatched = 19, error_perl = 20, error_terminator = 21 };
} // namespace regex_constants
namespace re_detail {

// get_default_syntax lookup strings (single-char syntax tokens).
static const char _syntax_str_0[] = "";
static const char _syntax_str_1[] = "(";
static const char _syntax_str_2[] = ")";
static const char _syntax_str_3[] = "$";
static const char _syntax_str_4[] = "^";
static const char _syntax_str_5[] = ".";
static const char _syntax_str_6[] = "*";
static const char _syntax_str_7[] = "+";
static const char _syntax_str_8[] = "?";
static const char _syntax_str_9[] = "[";
static const char _syntax_str_10[] = "]";
static const char _syntax_str_11[] = "|";
static const char _syntax_str_12[] = "\\";
static const char _syntax_str_13[] = "#";
static const char _syntax_str_14[] = "-";
static const char _syntax_str_15[] = "{";
static const char _syntax_str_16[] = "}";
static const char _syntax_str_17[] = "0123456789";
static const char _syntax_str_18[] = "b";
static const char _syntax_str_19[] = "B";
static const char _syntax_str_20[] = "<";
static const char _syntax_str_21[] = ">";
static const char _syntax_str_22[] = "A`";
static const char _syntax_str_23[] = "z'";
static const char _syntax_str_24[] = "\n";
static const char _syntax_str_25[] = ",";
static const char _syntax_str_26[] = "a";
static const char _syntax_str_27[] = "f";
static const char _syntax_str_28[] = "n";
static const char _syntax_str_29[] = "r";
static const char _syntax_str_30[] = "t";
static const char _syntax_str_31[] = "v";
static const char _syntax_str_32[] = "x";
static const char _syntax_str_33[] = "c";
static const char _syntax_str_34[] = ":";
static const char _syntax_str_35[] = "=";
static const char _syntax_str_36[] = "e";
static const char _syntax_str_37[] = "E";
static const char _syntax_str_38[] = "Q";
static const char _syntax_str_39[] = "X";
static const char _syntax_str_40[] = "C";
static const char _syntax_str_41[] = "Z";
static const char _syntax_str_42[] = "G";
static const char _syntax_str_43[] = "!";
static const char _syntax_str_44[] = "p";
static const char _syntax_str_45[] = "P";
static const char _syntax_str_46[] = "N";
static const char _syntax_str_47[] = "gk";
static const char _syntax_str_48[] = "K";
static const char _syntax_str_49[] = "R";
static const char *_syntax_table_src[60] = {
    &_syntax_str_0[0], // 0
    &_syntax_str_1[0], // 1
    &_syntax_str_2[0], // 2
    &_syntax_str_3[0], // 3
    &_syntax_str_4[0], // 4
    &_syntax_str_5[0], // 5
    &_syntax_str_6[0], // 6
    &_syntax_str_7[0], // 7
    &_syntax_str_8[0], // 8
    &_syntax_str_9[0], // 9
    &_syntax_str_10[0], // 10
    &_syntax_str_11[0], // 11
    &_syntax_str_12[0], // 12
    &_syntax_str_13[0], // 13
    &_syntax_str_14[0], // 14
    &_syntax_str_15[0], // 15
    &_syntax_str_16[0], // 16
    &_syntax_str_17[0], // 17
    &_syntax_str_18[0], // 18
    &_syntax_str_19[0], // 19
    &_syntax_str_20[0], // 20
    &_syntax_str_21[0], // 21
    &_syntax_str_0[0], // 22
    &_syntax_str_0[0], // 23
    &_syntax_str_22[0], // 24
    &_syntax_str_23[0], // 25
    &_syntax_str_24[0], // 26
    &_syntax_str_25[0], // 27
    &_syntax_str_26[0], // 28
    &_syntax_str_27[0], // 29
    &_syntax_str_28[0], // 30
    &_syntax_str_29[0], // 31
    &_syntax_str_30[0], // 32
    &_syntax_str_31[0], // 33
    &_syntax_str_32[0], // 34
    &_syntax_str_33[0], // 35
    &_syntax_str_34[0], // 36
    &_syntax_str_35[0], // 37
    &_syntax_str_36[0], // 38
    &_syntax_str_0[0], // 39
    &_syntax_str_0[0], // 40
    &_syntax_str_0[0], // 41
    &_syntax_str_0[0], // 42
    &_syntax_str_0[0], // 43
    &_syntax_str_0[0], // 44
    &_syntax_str_0[0], // 45
    &_syntax_str_0[0], // 46
    &_syntax_str_37[0], // 47
    &_syntax_str_38[0], // 48
    &_syntax_str_39[0], // 49
    &_syntax_str_40[0], // 50
    &_syntax_str_41[0], // 51
    &_syntax_str_42[0], // 52
    &_syntax_str_43[0], // 53
    &_syntax_str_44[0], // 54
    &_syntax_str_45[0], // 55
    &_syntax_str_46[0], // 56
    &_syntax_str_47[0], // 57
    &_syntax_str_48[0], // 58
    &_syntax_str_49[0], // 59
};

const char *get_default_syntax(unsigned char h)
{
    const char *_table[60];
    memcpy(_table, _syntax_table_src, 0xf0);
    if (h < sizeof(_table) / sizeof(_table[0]))
        return _table[h];
    return &_syntax_str_0[0];
}

// Stock table is a function-local static in .rodata (sec15):
// _ZZN5boost9re_detail24get_default_error_stringE...EE24s_default_error_messages
// @0x61270c, 88B OBJECT LOCAL = 22 pointers (entries 0..21 incl. the
// terminator slot "Unknown error." @0x612794), not a TU-scope array
// plus a literal. get_default_error_string @0x2a2994 (48B): cmp #21 /
// ble -> load table[e]; else movw/movt 0x611e64 ("Unknown error."
// string, also entry 21). Declaring the table function-local keeps
// GCC emitting it in .rodata with the stock _ZZ symbol; the former
// TU-scope _error_strings[21] landed in .data.rel.ro and could never
// match the stock .rodata object.
const char *get_default_error_string(regex_constants::error_type e)
{
    static const char *const s_default_error_messages[22] = {
        "Success",
        "No match",
        "Invalid regular expression.",
        "Invalid collation character.",
        "Invalid character class name, collating name, or character range.",
        "Invalid or unterminated escape sequence.",
        "Invalid back reference: specified capturing group does not exist.",
        "Unmatched [ or [^ in character class declaration.",
        "Unmatched marking parenthesis ( or \\(.",
        "Unmatched quantified repeat operator { or \\{.",
        "Invalid content of repeat range.",
        "Invalid range end in character class",
        "Out of memory.",
        "Invalid preceding regular expression prior to repetition operator.",
        "Premature end of regular expression",
        "Regular expression is too large.",
        "Unmatched ) or \\)",
        "Empty regular expression.",
        "The complexity of matching the regular expression exceeded predefined bounds.  Try refactoring the regular expression to make each choice made by the state machine unambiguous.  This exception is thrown to prevent \"eternal\" matches that take an indefinite period time to locate.",
        "Ran out of stack space trying to match the regular expression.",
        "Invalid or unterminated Perl (?...) sequence.",
        "Unknown error.",
    };
    if (e > regex_constants::error_terminator)
        return s_default_error_messages[21];
    return s_default_error_messages[e];
}

static const unsigned short _combining_src[76] = {
    768, 865, 1155, 1158, 2307, 2307, 2366, 2368,
    2377, 2380, 2434, 2435, 2494, 2496, 2503, 2508,
    2519, 2519, 2622, 2624, 2691, 2691, 2750, 2752,
    2761, 2764, 2818, 2819, 2878, 2878, 2880, 2880,
    2887, 2892, 2903, 2903, 2947, 2947, 3006, 3007,
    3009, 3020, 3031, 3031, 3073, 3075, 3137, 3140,
    3202, 3203, 3262, 3262, 3264, 3268, 3271, 3275,
    3285, 3286, 3330, 3331, 3390, 3392, 3398, 3404,
    3415, 3415, 3967, 3967, 8400, 8417, 12441, 12442,
    65056, 65059, 65535, 65535,
};
bool is_combining_implementation(unsigned short c)
{
    unsigned short _ranges[76];
    memcpy(_ranges, _combining_src, 0x98);
    const unsigned short *_p = _ranges + 1;
    while (c > *_p) {
        _p += 2;
    }
    _p--;
    if (*_p <= c && c <= *(_p + 1))
        return true;
    return false;
}

static const char *_collate_names1[] = {
    "NUL", "SOH", "STX", "ETX",
    "EOT", "ENQ", "ACK", "alert",
    "backspace", "tab", "newline", "vertical-tab",
    "form-feed", "carriage-return", "SO", "SI",
    "DLE", "DC1", "DC2", "DC3",
    "DC4", "NAK", "SYN", "ETB",
    "CAN", "EM", "SUB", "ESC",
    "IS4", "IS3", "IS2", "IS1",
    "space", "exclamation-mark", "quotation-mark", "number-sign",
    "dollar-sign", "percent-sign", "ampersand", "apostrophe",
    "left-parenthesis", "right-parenthesis", "asterisk", "plus-sign",
    "comma", "hyphen", "period", "slash",
    "zero", "one", "two", "three",
    "four", "five", "six", "seven",
    "eight", "nine", "colon", "semicolon",
    "less-than-sign", "equals-sign", "greater-than-sign", "question-mark",
    "commercial-at", "A", "B", "C",
    "D", "E", "F", "G",
    "H", "I", "J", "K",
    "L", "M", "N", "O",
    "P", "Q", "R", "S",
    "T", "U", "V", "W",
    "X", "Y", "Z", "left-square-bracket",
    "backslash", "right-square-bracket", "circumflex", "underscore",
    "grave-accent", "a", "b", "c",
    "d", "e", "f", "g",
    "h", "i", "j", "k",
    "l", "m", "n", "o",
    "p", "q", "r", "s",
    "t", "u", "v", "w",
    "x", "y", "z", "left-curly-bracket",
    "vertical-line", "right-curly-bracket", "tilde", "DEL", ""
};
static const char *_collate_names2[] = {
    "ae", "Ae", "AE", "ch",
    "Ch", "CH", "ll", "Ll",
    "LL", "ss", "Ss", "SS",
    "nj", "Nj", "NJ", "dz",
    "Dz", "DZ", "lj", "Lj",
    "LJ", ""
};
std::string lookup_default_collate_name(const std::string &s)
{
    int _i = 0;
    while (_collate_names1[_i][0] != '\0') {
        if (_collate_names1[_i] == s) {
            return std::string(1, (char)_i, std::allocator<char>());
        }
        _i++;
    }
    _i = 0;
    while (_collate_names2[_i][0] != '\0') {
        if (_collate_names2[_i] == s) {
            return std::string(_collate_names2[_i], std::allocator<char>());
        }
        _i++;
    }
    return std::string();
}

char do_global_lower(char c)
{
    return (char)::tolower(c);
}

char do_global_upper(char c)
{
    return (char)::toupper(c);
}

wchar_t do_global_lower(wchar_t c)
{
    return ::towlower(c);
}

wchar_t do_global_upper(wchar_t c)
{
    return ::towupper(c);
}


unsigned char get_default_escape_syntax_type(char c)
{
    // Stock table is a function-local static in .rodata (sec25):
    // _ZZN5boost9re_detail30get_default_escape_syntax_typeEcE11char_syntax
    // @0x6a0a74, 183B OBJECT LOCAL (nm/readelf). TU-scope spelling
    // landed in .rodata as _char_syntax_escape and could never
    // match the stock object (cf. s_default_error_messages fix above).
    static const unsigned char char_syntax[183] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 25, 1, 2, 0, 7, 0, 0, 0, 0,
        17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 0, 0,
        20, 0, 21, 8, 0, 24, 19, 50, 23, 47, 23, 52,
        23, 23, 23, 58, 23, 23, 56, 23, 55, 48, 59, 23,
        23, 23, 23, 23, 49, 23, 51, 0, 0, 0, 0, 0,
        24, 28, 18, 35, 22, 38, 29, 57, 22, 22, 22, 57,
        22, 22, 30, 22, 54, 22, 31, 22, 32, 22, 33, 22,
        34, 22, 25, 15, 11, 16, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0,
    };
    return char_syntax[(unsigned char)c];
}

unsigned char get_default_syntax_type(char c)
{
    // Stock table likewise function-local: _ZZN5boost9re_detail23
    // get_default_syntax_typeEcE11char_syntax @0x6a0b2c, 183B LOCAL.
    static const unsigned char char_syntax[183] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 26, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 53, 0, 13,
        3, 0, 0, 25, 1, 2, 6, 7, 27, 14, 5, 0,
        17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 36, 0,
        20, 37, 21, 8, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 9, 12, 10, 4, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 15, 11, 16, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0,
    };
    return char_syntax[(unsigned char)c];
}

} // namespace re_detail
} // namespace boost

namespace std {
template <> bool operator==(const char *a, const basic_string<char> &b)
{
    return b.compare(a) == 0;
}
} // namespace std

