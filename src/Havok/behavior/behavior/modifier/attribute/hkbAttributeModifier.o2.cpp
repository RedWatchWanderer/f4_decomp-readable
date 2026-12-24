// Functions of Havok/behavior/behavior/modifier/attribute/hkbAttributeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ecbe30
namespace ns_hkbAttributeModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbAttributeModifier_ctor_hkbAttributeModifier(uint64_t, uint64_t);

void hkbAttributeModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbAttributeModifier_ctor_hkbAttributeModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbAttributeModifier_cloneNode

// @f4 0x141ecbe80
namespace ns_hkbAttributeModifier_isValid {
struct IndexList {
    uint8_t unk00[0x58];
    int64_t* indices;
    int32_t count;
};

void hkStringPtr_operator_assign_char(void* context, const char* message);

bool hkbAttributeModifier_isValid(IndexList* list, void* unused, void* context)
{
    int64_t count = list->count;
    int64_t i = 0;
    if (count > 0) {
        int64_t* index = list->indices;
        do {
            if (*(int32_t*)index == -1) {
                hkStringPtr_operator_assign_char(context, "One of the assignment index is unspecified.");
                return false;
            }
            ++i;
            index = index + 1;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_hkbAttributeModifier_isValid

// @f4 0x141ecbed0
namespace ns_hkbAttributeModifier_modify {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x198];
    void* m198; // +0x198
};

void hkbAttributeModifierUtils_modifyInternal(void*, void*);

void hkbAttributeModifier_modify(void* apArg1, Object* apArg2)
{
    hkbAttributeModifierUtils_modifyInternal(apArg1, apArg2->m10->m198);
}
}   // namespace ns_hkbAttributeModifier_modify

// @f4 0x141ecbef0
namespace ns_hkbAttributeModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ecbef0

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkArrayBase
{
public:
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    void* m_unk08;
    void* m_unk10;
    void* m_unk18[4];
    void* m_name;
    unsigned char m_unk40[3];
    unsigned char m_nodeType;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    unsigned char m_unk44[0x14];
};

class hkbAttributeModifier : public hkbModifier
{
public:
    hkbAttributeModifier(hkFinishLoadedObjectFlag flag);

    hkArrayBase m_assignments;
};

hkbAttributeModifier::hkbAttributeModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x41;
}
}   // namespace ns_hkbAttributeModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ecbfc0
namespace ns_hkArray_hkbAttributeModifier_Assignment_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbAttributeModifier { public: struct Assignment { int m_attributeIndex; float m_attributeValue; }; };

// src: PC_PDB_2019 0x141ecbfc0
template <>
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkbAttributeModifier_Assignment_hkContainerHeapAllocator_dtor
