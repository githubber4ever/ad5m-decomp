#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// AlibabaCloud OSS tinyxml2: DynArray/MemPoolT explicit
// instantiations + XMLPrinter helpers.
// -O0 -std=gnu++11 -fno-exceptions -fPIC; VA 0x0034d6a0-0x0034febc.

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
// ADDRESS: FIRMWAREEXE 0x0034E0B0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27MemPoolC2Ev
// ADDRESS: FIRMWAREEXE 0x0034E0DC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27MemPoolD2Ev
// ADDRESS: FIRMWAREEXE 0x0034EB00
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034EB30
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034EB60
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EE4PushEc
// ADDRESS: FIRMWAREEXE 0x0034ED3C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EE5AllocEv
// ADDRESS: FIRMWAREEXE 0x0034EE00
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_7XMLNodeELi10EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034EE28
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_7XMLNodeELi10EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034EE58
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034EEB0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034EF1C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034EF74
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034EFE0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034F038
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034F0A4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034F0FC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034F1FC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EE5ClearEv
// ADDRESS: FIRMWAREEXE 0x0034F254
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EE5ClearEv
// ADDRESS: FIRMWAREEXE 0x0034F2AC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EE5ClearEv
// ADDRESS: FIRMWAREEXE 0x0034F304
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EE5ClearEv
// ADDRESS: FIRMWAREEXE 0x0034F35C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034F384
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034F3AC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EE7PushArrEi
// ADDRESS: FIRMWAREEXE 0x0034F3E8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EE4PushES4_
// ADDRESS: FIRMWAREEXE 0x0034F420
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EE3PopEv
// ADDRESS: FIRMWAREEXE 0x0034F44C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EE14EnsureCapacityEi
// ADDRESS: FIRMWAREEXE 0x0034F4B0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EE5AllocEv
// ADDRESS: FIRMWAREEXE 0x0034F588
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_7XMLNodeELi10EE4PushES4_
// ADDRESS: FIRMWAREEXE 0x0034F5C0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EE5AllocEv
// ADDRESS: FIRMWAREEXE 0x0034F684
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EE5AllocEv
// ADDRESS: FIRMWAREEXE 0x0034F748
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EE4PushES6_
// ADDRESS: FIRMWAREEXE 0x0034F780
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034F7A8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034F7D8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034F800
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034F830
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034F858
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034F888
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EEC2Ev
// ADDRESS: FIRMWAREEXE 0x0034F8B0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EED2Ev
// ADDRESS: FIRMWAREEXE 0x0034F900
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EE3PopEv
// ADDRESS: FIRMWAREEXE 0x0034F94C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EE3PopEv
// ADDRESS: FIRMWAREEXE 0x0034F998
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EE3PopEv
// ADDRESS: FIRMWAREEXE 0x0034F9E4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EE3PopEv
// ADDRESS: FIRMWAREEXE 0x0034FA10
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EE14EnsureCapacityEi
// ADDRESS: FIRMWAREEXE 0x0034FA84
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EE4PushES6_
// ADDRESS: FIRMWAREEXE 0x0034FABC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_7XMLNodeELi10EE14EnsureCapacityEi
// ADDRESS: FIRMWAREEXE 0x0034FB30
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EE4PushES6_
// ADDRESS: FIRMWAREEXE 0x0034FB68
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EE4PushES6_
// ADDRESS: FIRMWAREEXE 0x0034FBA0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EE14EnsureCapacityEi
// ADDRESS: FIRMWAREEXE 0x0034FC14
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EE14EnsureCapacityEi
// ADDRESS: FIRMWAREEXE 0x0034FC88
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EE14EnsureCapacityEi
// ADDRESS: FIRMWAREEXE 0x0034FCFC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EE14EnsureCapacityEi
// ADDRESS: FIRMWAREEXE 0x0034FD84
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EE4FreeEPv
// ADDRESS: FIRMWAREEXE 0x0034FDEC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EE4FreeEPv
// ADDRESS: FIRMWAREEXE 0x0034FE54
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EE4FreeEPv
// ADDRESS: FIRMWAREEXE 0x0034FEBC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EE4FreeEPv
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
    // vptr_ models the XMLVisitor base vtable word (+0x00) only; the
    // remaining XMLPrinter state (depth/compact/elementJustOpened
    // tail) is not modelled here because the functions in this TU
    // only access _elementJustOpened via SealElementIfJustOpened.
    void *vptr_;
    bool _elementJustOpened; // modelled offset only; see note above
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

// ADDRESS: FIRMWAREEXE 0x0034da2c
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
