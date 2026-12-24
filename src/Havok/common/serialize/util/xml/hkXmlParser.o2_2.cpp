// Functions of Havok/common/serialize/util/xml/hkXmlParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141946180
namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_clear {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkTree_hkRefPtr_hkXmlParser_Node_remove(Object*, void*);

void hkTree_hkRefPtr_hkXmlParser_Node_clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkTree_hkRefPtr_hkXmlParser_Node_remove(apArg1, apArg1->m0);
        apArg1->m0 = 0;
    }
}
}   // namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_clear

// @f4 0x1419461b0
namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419461b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419462f0
namespace ns_hkArray_char_hkContainerHeapAllocator_insertAt {
// src: PC_PDB_2019 0x1419462f0
// hkArray<char, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, t, count);
}

template void hkArray<char, hkContainerHeapAllocator>::insertAt(int i, char const* t, int count);
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_insertAt

// @f4 0x141946330
namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_pushBack

// @f4 0x141946400
namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_remove {
namespace hkXmlParser
{
    struct Node : hkReferencedObject {};
}

// src: PC_PDB_2019 0x141946400
class hkTree
{
public:
    struct Node
    {
        Node* m_firstChild;
        Node* m_nextSibling;
        Node* m_parent;
        void* m_value;
    };

    Node* m_root;

    void remove(Node* iter);
};

void hkTree::remove(Node* iter)
{
    Node* node = iter;
    Node* parent = iter->m_parent;
    if (parent)
    {
        if (parent->m_firstChild == iter)
        {
            parent->m_firstChild = 0;
        }
        else
        {
            Node* child = parent->m_firstChild;
            while (child->m_nextSibling != iter)
            {
                child = child->m_nextSibling;
            }
            child->m_nextSibling = iter->m_nextSibling;
        }
        iter->m_parent = 0;
    }

    for (;;)
    {
        Node* child = node->m_firstChild;
        while (child)
        {
            node = child;
            child = child->m_firstChild;
        }

        Node* next = node->m_nextSibling;
        if (!next)
        {
            next = node->m_parent;
        }
        if (node->m_parent)
        {
            node->m_parent->m_firstChild = 0;
        }

        hkXmlParser::Node* value = static_cast<hkXmlParser::Node*>(node->m_value);
        if (value)
        {
            value->removeReference();
        }
        node->m_value = 0;

        hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));

        node = next;
        if (!node)
        {
            break;
        }
    }
}
}   // namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_remove

// @f4 0x141946520
namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_swap {
void hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_swap

// @f4 0x141946550
namespace ns_hkRefPtr_hkXmlParser_Node_val {
// src: PC_PDB_2019 0x141946550  hkXmlParser::Node* hkRefPtr<hkXmlParser::Node>::val() const
struct hkRefPtr_hkXmlParser_Node_val
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkRefPtr_hkXmlParser_Node_val::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkRefPtr_hkXmlParser_Node_val
