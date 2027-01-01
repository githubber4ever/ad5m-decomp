#include <deque>
#include <string>

namespace Json {
class Reader {
public:
    struct Token {
        int type;
        const char *start;
        const char *end;
    };
    struct ErrorInfo {
        Token token;
        std::string message;
        const char *extra;
    };
};
}

using ErrorInfo = Json::Reader::ErrorInfo;
using Iterator = std::deque<ErrorInfo>::iterator;

struct StringRepHeader {
    std::size_t length;
    std::size_t capacity;
    int refCount;
};

extern "C" const StringRepHeader emptyStringRep __asm__("_ZNSs4_Rep20_S_empty_rep_storageE");
extern "C" void disposeConfigString(const StringRepHeader *, const std::allocator<char> &)
    __asm__("_ZNSs4_Rep10_M_disposeERKSaIcE.part.1");
extern "C" void disposeAppString(const StringRepHeader *, const std::allocator<char> &)
    __asm__("_ZNSs4_Rep10_M_disposeERKSaIcE.part.6");

using Disposal = void (*)(const StringRepHeader *, const std::allocator<char> &);

template <Disposal disposeStringRep>
static inline void destroyPartial(ErrorInfo *first, ErrorInfo *last) {
    for (; first != last; ++first) {
        const char *data = first->message.data();
        const auto *rep = reinterpret_cast<const StringRepHeader *>(data - sizeof(StringRepHeader));
        if (__builtin_expect(rep != &emptyStringRep, 0))
            disposeStringRep(rep, std::allocator<char>());
    }
}

template <Disposal disposeStringRep>
static inline __attribute__((always_inline)) void destroyErrorInfo(const Iterator * begin, const Iterator * end) {
    const Iterator &first = *begin;
    const Iterator &last = *end;
    std::allocator<ErrorInfo> allocator;
    for (auto node = first._M_node + 1; __builtin_expect(node < last._M_node, 1); ++node)
        std::_Destroy(*node, *node + Iterator::_S_buffer_size(), allocator);
    if (__builtin_expect(first._M_node == last._M_node, 0)) {
        destroyPartial<disposeStringRep>(first._M_cur, last._M_cur);
        return;
    }
    destroyPartial<disposeStringRep>(first._M_cur, first._M_last);
    destroyPartial<disposeStringRep>(last._M_first, last._M_cur);
}

// UNPROMOTED: FIRMWAREEXE 0x000ec258
// UNPROMOTED_SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.26
extern "C" void destroyConfigErrors(const Iterator * first, const Iterator * last)
{
    destroyErrorInfo<disposeConfigString>(first, last);
}

// UNPROMOTED: FIRMWAREEXE 0x001b0b40
// UNPROMOTED_SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.199
extern "C" void destroyAppErrors(const Iterator * first, const Iterator * last)
{
    destroyErrorInfo<disposeAppString>(first, last);
}
