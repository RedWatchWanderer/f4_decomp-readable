// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraphData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419af5b0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbBehaviorGraphData_ctor_void {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};
// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}
    T* m_pntr;
};
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkbVariableInfo;
struct hkbEventInfo;
struct hkbVariableBounds;
struct hkVariant;
class hkbBehaviorGraphStringData;

// The current values of a behavior's variables.  src: PC_PDB_2019 (class name); layout src: modding community
// (Havok headers)
class hkbVariableValueSet : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkbVariableValueSet() {}
    hkArray<int, hkContainerHeapAllocator> m_wordVariableValues;          // +10
    hkArray<__m128, hkContainerHeapAllocator> m_quadVariableValues;       // +20
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_variantVariableValues;  // +30
};

// The data a behavior graph is made from: its variables, events and their defaults.
// src: PC_PDB_2019 (class name, field names and types of 0x1419af5b0)
class hkbBehaviorGraphData : public hkReferencedObject {
public:
    hkbBehaviorGraphData();

    hkArray<float, hkContainerHeapAllocator> m_attributeDefaults;                 // +10
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_variableInfos;           // +20
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_characterPropertyInfos;  // +30
    hkArray<hkbEventInfo, hkContainerHeapAllocator> m_eventInfos;                 // +40
    hkArray<hkbVariableBounds, hkContainerHeapAllocator> m_variableBounds;        // +50
    hkbVariableValueSet* m_variableInitialValues;                                 // +60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;                            // +68
};

// Makes empty graph data with an empty set of initial values.
// src: PC_PDB_2019 0x1419af5b0
hkbBehaviorGraphData::hkbBehaviorGraphData()
{
    m_variableInitialValues = new hkbVariableValueSet();
}
}   // namespace ns_hkbBehaviorGraphData_ctor_void
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1419af6a0
namespace ns_hkbBehaviorGraphData_dtor {
// src: PC_PDB_2019 0x1419af6a0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem6 {
    uint16_t v[3];
};

class hkbBehaviorGraphData : public hkReferencedObject {
public:
    virtual ~hkbBehaviorGraphData();
    hkPodArray<uint32_t> m_unk10;         // +0x10
    hkPodArray<Elem6> m_unk20;            // +0x20
    hkPodArray<Elem6> m_unk30;            // +0x30
    hkPodArray<uint32_t> m_unk40;         // +0x40
    hkPodArray<uint64_t> m_unk50;         // +0x50
    hkReferencedObject* m_unk60;          // +0x60
    hkReferencedObject* m_unk68;          // +0x68
};

hkbBehaviorGraphData::~hkbBehaviorGraphData() {
    m_unk60->removeReference();
    if (m_unk68) {
        m_unk68->removeReference();
    }
    m_unk68 = 0;
}
}   // namespace ns_hkbBehaviorGraphData_dtor

// @f4 0x1419afc60
namespace ns_hkbBehaviorGraphData_addCharacterProperty {
struct hkbRoleAttribute {
  short m_role, m_flags;
};
class hkbVariableInfo {
public:
  enum VariableType { VARIABLE_TYPE_INVALID = -1, VARIABLE_TYPE_BOOL };
  hkbRoleAttribute m_role;
  hkEnum<VariableType, hkInt8> m_type;
};
struct hkbBehaviorGraphStringData {
  char pad[0x40];
  hkArray<hkStringPtr> m_characterPropertyNames;
};
class hkbBehaviorGraphData {
public:
  int addCharacterProperty(const char *name, hkbVariableInfo::VariableType type);
  char pad0[0x30];
  hkArray<hkbVariableInfo> m_characterPropertyInfos;
  char pad1[0x68 - 0x40];
  hkbBehaviorGraphStringData *m_stringData;
};

// src: PC_PDB_2019 0x1419afc60
int hkbBehaviorGraphData::addCharacterProperty(const char *name, hkbVariableInfo::VariableType type)
{
  hkbVariableInfo info;
  info.m_type = type;
  info.m_role.m_role = 0;
  info.m_role.m_flags = 0;
  m_stringData->m_characterPropertyNames.pushBack(name);
  const int index = m_characterPropertyInfos.getSize();
  m_characterPropertyInfos.pushBack(info);
  return index;
}
}   // namespace ns_hkbBehaviorGraphData_addCharacterProperty
