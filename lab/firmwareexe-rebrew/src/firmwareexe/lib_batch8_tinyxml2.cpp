#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace AlibabaCloud {
namespace OSS {
namespace tinyxml2 {

class XMLDocument;
class XMLNode;
class XMLElement;
class XMLComment;
class XMLText;
class XMLDeclaration;
class XMLUnknown;

enum XMLError {
    XML_SUCCESS = 0
};

class XMLUtil {
public:
    static void ToStr(int v, char *buffer, int bufferSize);
    static void ToStr(unsigned v, char *buffer, int bufferSize);
    static void ToStr(bool v, char *buffer, int bufferSize);
    static void ToStr(float v, char *buffer, int bufferSize);
    static void ToStr(double v, char *buffer, int bufferSize);
    static void ToStr(int64_t v, char *buffer, int bufferSize);
};

template <class T, int INITIAL_SIZE>
class DynArray {
public:
    DynArray()
        : _mem(_pool),
          _allocated(INITIAL_SIZE),
          _size(0)
    {
    }

    ~DynArray()
    {
        if (_mem != _pool) {
            delete[] _mem;
        }
    }

    void Clear()
    {
        _size = 0;
    }

    void Push(T t)
    {
        EnsureCapacity(_size + 1);
        _mem[_size] = t;
        ++_size;
    }

    T *PushArr(int count)
    {
        EnsureCapacity(_size + count);
        T *ret = &_mem[_size];
        _size += count;
        return ret;
    }

    T Pop()
    {
        --_size;
        return _mem[_size];
    }

    void PopArr(int count)
    {
        _size -= count;
    }

    bool Empty() const
    {
        return _size == 0;
    }

    T &operator[](int i)
    {
        return _mem[i];
    }

    const T &operator[](int i) const
    {
        return _mem[i];
    }

    const T &PeekTop() const
    {
        return _mem[_size - 1];
    }

    int Size() const
    {
        return _size;
    }

    int Capacity() const
    {
        return _allocated;
    }

    const T *Mem() const
    {
        return _mem;
    }

    T *Mem()
    {
        return _mem;
    }

private:
    void EnsureCapacity(int cap)
    {
        if (cap > _allocated) {
            int newAllocated = cap * 2;
            T *newMem = new T[newAllocated];
            memcpy(newMem, _mem, sizeof(T) * _size);
            if (_mem != _pool) {
                delete[] _mem;
            }
            _mem = newMem;
            _allocated = newAllocated;
        }
    }

    T *_mem;
    T _pool[INITIAL_SIZE];
    int _allocated;
    int _size;
};

class MemPool {
public:
    MemPool() {}
    virtual ~MemPool() {}
    virtual int ItemSize() const = 0;
    virtual void *Alloc() = 0;
    virtual void Free(void *) = 0;
    virtual void SetTracked() = 0;
    virtual void Clear() = 0;
};

template <int ITEM_SIZE>
class MemPoolT : public MemPool {
public:
    enum { ITEMS_PER_BLOCK = (4 * 1024) / ITEM_SIZE };

    union Item {
        Item *next;
        char itemData[ITEM_SIZE];
    };
    struct Block {
        Item items[ITEMS_PER_BLOCK];
    };

    MemPoolT() : _blockPtrs(), _root(0), _currentAllocs(0), _nAllocs(0), _maxAllocs(0), _nUntracked(0) {}
    ~MemPoolT()
    {
        Clear();
    }

    void Clear()
    {
        while (!_blockPtrs.Empty()) {
            Block *b = _blockPtrs.Pop();
            delete b;
        }
        _root = 0;
        _currentAllocs = 0;
        _nAllocs = 0;
        _maxAllocs = 0;
        _nUntracked = 0;
    }

    virtual int ItemSize() const
    {
        return ITEM_SIZE;
    }

    virtual void *Alloc()
    {
        if (!_root) {
            Block *block = new Block();
            _blockPtrs.Push(block);
            Item *blockItems = block->items;
            for (int i = 0; i < ITEMS_PER_BLOCK - 1; ++i) {
                blockItems[i].next = &(blockItems[i + 1]);
            }
            blockItems[ITEMS_PER_BLOCK - 1].next = 0;
            _root = blockItems;
        }
        Item *const result = _root;
        _root = _root->next;
        ++_currentAllocs;
        if (_currentAllocs > _maxAllocs) {
            _maxAllocs = _currentAllocs;
        }
        ++_nAllocs;
        ++_nUntracked;
        return result;
    }

    virtual void Free(void *mem)
    {
        if (!mem) {
            return;
        }
        --_currentAllocs;
        Item *item = static_cast<Item *>(mem);
        item->next = _root;
        _root = item;
    }

    virtual void SetTracked()
    {
        --_nUntracked;
    }

private:
    DynArray<Block *, 10> _blockPtrs;
    Item *_root;
    int _currentAllocs;
    int _nAllocs;
    int _maxAllocs;
    int _nUntracked;
};

// Explicit instantiations for DynArray and MemPoolT
template class DynArray<char, 20>;
template class DynArray<const char *, 10>;
template class DynArray<XMLNode *, 10>;
template class DynArray<MemPoolT<40>::Block *, 10>;
template class DynArray<MemPoolT<52>::Block *, 10>;
template class DynArray<MemPoolT<56>::Block *, 10>;
template class DynArray<MemPoolT<60>::Block *, 10>;
template class MemPoolT<40>;
template class MemPoolT<52>;
template class MemPoolT<56>;
template class MemPoolT<60>;

class XMLPrinter {
public:
    void Putc(char ch);
    void Print(const char *format, ...);
    void PrintSpace(int depth);
    void SealElementIfJustOpened();
    void PushAttribute(const char *name, const char *value);
    void PushAttribute(const char *name, int v);
    void PushAttribute(const char *name, unsigned v);
    void PushAttribute(const char *name, int64_t v);
    void PushAttribute(const char *name, bool v);
    void PushAttribute(const char *name, double v);
    void PushText(const char *text, bool cdata = false);
    void PushText(int value);
    void PushText(unsigned value);
    void PushText(int64_t value);
    void PushText(bool value);
    void PushText(float value);
    void PushText(double value);
private:
    void *vptr_;
    bool _elementJustOpened;
};

// ADDRESS: FIRMWAREEXE 0x0034d6a0
void XMLPrinter::PrintSpace(int depth)
{
    for (int i = 0; i < depth; ++i) {
        Print("    ");
    }
}

// ADDRESS: FIRMWAREEXE 0x0034db2c
void XMLPrinter::SealElementIfJustOpened()
{
    if (!_elementJustOpened) {
        return;
    }
    _elementJustOpened = false;
    Putc('>');
}

// ADDRESS: FIRMWAREEXE 0x0034d96c
void XMLPrinter::PushAttribute(const char *name, int v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}

// ADDRESS: FIRMWAREEXE 0x0034d99c
void XMLPrinter::PushAttribute(const char *name, unsigned v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}

// ADDRESS: FIRMWAREEXE 0x0034d9cc
void XMLPrinter::PushAttribute(const char *name, int64_t v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}

// ADDRESS: FIRMWAREEXE 0x0034d9fc
void XMLPrinter::PushAttribute(const char *name, bool v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}

// ADDRESS: FIRMWAREEXE 0x0034da30
void XMLPrinter::PushAttribute(const char *name, double v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}

// ADDRESS: FIRMWAREEXE 0x0034dbe8
void XMLPrinter::PushText(int value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}

// ADDRESS: FIRMWAREEXE 0x0034dc14
void XMLPrinter::PushText(unsigned value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}

// ADDRESS: FIRMWAREEXE 0x0034dbb8
void XMLPrinter::PushText(int64_t value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}

// ADDRESS: FIRMWAREEXE 0x0034dc40
void XMLPrinter::PushText(bool value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}

// ADDRESS: FIRMWAREEXE 0x0034dc70
void XMLPrinter::PushText(float value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}

// ADDRESS: FIRMWAREEXE 0x0034dc9c
void XMLPrinter::PushText(double value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}

} // namespace tinyxml2
} // namespace OSS
} // namespace AlibabaCloud
