#include <cassert>

static const char * __attribute__((used)) assertion_anchor() {
    return __func__;
}

// ADDRESS: FIRMWAREEXE 0x00032af0
// SYMBOL: _Z35stream_line_reader_append_assertionv
[[noreturn]] void stream_line_reader_append_assertion() {
    static const char function[] = "void httplib::detail::stream_line_reader::append(char)";
#line 2552 "../source/httplib/httplib.h"
    __assert_fail("fixed_buffer_[fixed_buffer_used_size_] == '\\0'", __FILE__, __LINE__, function);
}
