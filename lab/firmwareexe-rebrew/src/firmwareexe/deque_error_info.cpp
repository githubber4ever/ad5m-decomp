#include <deque>
#include <string>

namespace Json {
class Reader {
public:
    struct Token {
        int type_;
        const char *start_;
        const char *end_;
    };

    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };
};
} // namespace Json

using ErrorInfo = Json::Reader::ErrorInfo;
using ErrorIterator = std::deque<ErrorInfo>::iterator;

struct StringRepHeader {
    std::size_t length;
    std::size_t capacity;
    int refCount;
};

// Ordinary deque instantiation inlines every string disposal. The stock clone outlines the same-node case.
extern "C" const StringRepHeader emptyStringRep __asm__("_ZNSs4_Rep20_S_empty_rep_storageE");
extern "C" void disposeStringRep(const StringRepHeader *, const std::allocator<char> &)
    __asm__("_ZNSs4_Rep10_M_disposeERKSaIcE.part.3");

static inline void destroySameNode(ErrorInfo *first, ErrorInfo *last)
{
    for (; first != last; ++first) {
        const char *data = first->message_.data();
        const auto *rep = reinterpret_cast<const StringRepHeader *>(data - sizeof(StringRepHeader));
        if (__builtin_expect(rep != &emptyStringRep, 0)) {
            disposeStringRep(rep, std::allocator<char>());
        }
    }
}

void destroyErrorInfo(const ErrorIterator &first, const ErrorIterator &last)
    __asm__("_ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.106");

// ADDRESS: FIRMWAREEXE 0x0003d2e8
// SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.106
void destroyErrorInfo(const ErrorIterator &first, const ErrorIterator &last)
{
    std::allocator<ErrorInfo> allocator;
    for (auto node = first._M_node + 1; node < last._M_node; ++node) {
        std::_Destroy(*node, *node + ErrorIterator::_S_buffer_size(), allocator);
    }
    if (first._M_node != last._M_node) {
        std::_Destroy(first._M_cur, first._M_last, allocator);
        std::_Destroy(last._M_first, last._M_cur, allocator);
    } else {
        destroySameNode(first._M_cur, last._M_cur);
    }
}
