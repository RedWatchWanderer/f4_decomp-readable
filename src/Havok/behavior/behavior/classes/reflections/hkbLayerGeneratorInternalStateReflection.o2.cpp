// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5060
namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141de5060)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_clearAndDeallocate

// @f4 0x141de50d0
namespace ns_hkArray_clearAndDeallocate_hkbLayerGeneratorInternalStateReflection {
// src: PC_PDB_2019 0x140060630 (twin 0x141de50d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkbLayerGeneratorInternalStateReflection

// @f4 0x142afd780
namespace ns_init_hkbLayerGeneratorInternalStateClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbLayerGeneratorInternalStateClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbLayerGeneratorInternalStateClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkbLayerGeneratorInternalStateClass()
{
    hkClass_ctor(&hkbLayerGeneratorInternalStateClass, "hkbLayerGeneratorInternalState", &hkReferencedObjectClass_2, 0x30,
        0, 0, 0, 0, hkbLayerGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbLayerGeneratorInternalStateClass

// @f4 0x142afd7f0
namespace ns_init_hkbLayerGeneratorInternalStateTypeInfo {
extern const char* hkbLayerGeneratorInternalStateTypeInfo;
extern const char* hkbLayerGeneratorInternalStateTypeInfo_m_scopedName;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbLayerGeneratorInternalStateTypeInfo_m_size;
void* getVtablehkbLayerGeneratorInternalState();
void finishLoadedObjecthkbLayerGeneratorInternalState(void* apObject);
void cleanupLoadedObjecthkbLayerGeneratorInternalState(void* apObject);

void init_hkbLayerGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbLayerGeneratorInternalState();
	hkbLayerGeneratorInternalStateTypeInfo = "hkbLayerGeneratorInternalState";
	hkbLayerGeneratorInternalStateTypeInfo_m_scopedName = "!hkbLayerGeneratorInternalState";
	hkbLayerGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbLayerGeneratorInternalState;
	hkbLayerGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbLayerGeneratorInternalState;
	hkbLayerGeneratorInternalStateTypeInfo_m_vtable = pType;
	hkbLayerGeneratorInternalStateTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbLayerGeneratorInternalStateTypeInfo
