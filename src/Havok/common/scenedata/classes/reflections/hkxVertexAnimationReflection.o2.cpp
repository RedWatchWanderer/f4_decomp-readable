// Functions of Havok/common/scenedata/classes/reflections/hkxVertexAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141a99070
namespace ns_hkArray_clearAndDeallocate_hkxVertexAnimationReflection_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a99070)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkxVertexAnimationReflection_2

// @f4 0x142ae9f00
namespace ns_init_hkxVertexAnimationClass {
extern unsigned char hkxVertexAnimationClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxVertexAnimationClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxVertexAnimationClass()
{
    hkClass_ctor(hkxVertexAnimationClass, "hkxVertexAnimation", hkReferencedObjectClass_2, 192, 0, 0, 0, 0, hkxVertexAnimationClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkxVertexAnimationClass

// @f4 0x142ae9f70
namespace ns_init_hkxVertexAnimationTypeInfo {
// A Havok class registration entry (hkTypeInfo-style): names, finish/cleanup callbacks, class and size.
struct HavokClassEntry {
    const char* name;                 // 00
    const char* scopedName;           // 08
    void (*finishFunction)(void*);    // 10
    void (*cleanupFunction)(void*);   // 18
    void* classInfo;                  // 20
    uint64_t size;                    // 28
};

extern HavokClassEntry hkxVertexAnimationTypeInfo;
// Returns the hkClass of hkxVertexAnimation.
void* getVtablehkxVertexAnimation();
void finishLoadedObjecthkxVertexAnimation(void* object);
void cleanupLoadedObjecthkxVertexAnimation(void* object);

// src: string "hkxVertexAnimation" - static initializer of its class entry.
void init_hkxVertexAnimationTypeInfo()
{
    void* classInfo = getVtablehkxVertexAnimation();
    hkxVertexAnimationTypeInfo.name = "hkxVertexAnimation";
    hkxVertexAnimationTypeInfo.scopedName = "!hkxVertexAnimation";
    hkxVertexAnimationTypeInfo.finishFunction = finishLoadedObjecthkxVertexAnimation;
    hkxVertexAnimationTypeInfo.cleanupFunction = cleanupLoadedObjecthkxVertexAnimation;
    hkxVertexAnimationTypeInfo.classInfo = classInfo;
    hkxVertexAnimationTypeInfo.size = 0xc0;
}
}   // namespace ns_init_hkxVertexAnimationTypeInfo

// @f4 0x142ae9fd0
namespace ns_init_hkxVertexAnimationUsageMapClass {
extern unsigned char hkxVertexAnimation_UsageMapClass_Members[];
extern unsigned char hkxVertexAnimationUsageMapClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxVertexAnimationUsageMapClass()
{
    hkClass_ctor(hkxVertexAnimationUsageMapClass, "hkxVertexAnimationUsageMap", 0, 4, 0, 0, 0, 0, hkxVertexAnimation_UsageMapClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkxVertexAnimationUsageMapClass

// @f4 0x142aea030
namespace ns_init_hkxVertexAnimation_UsageMapClass_Members {
extern uint64_t hkxVertexDescriptionDataUsageEnum;
extern uint64_t hkxVertexAnimation_UsageMapClass_Members_0_m_enum;

void init_hkxVertexAnimation_UsageMapClass_Members()
{
    hkxVertexAnimation_UsageMapClass_Members_0_m_enum = hkxVertexDescriptionDataUsageEnum;
}
}   // namespace ns_init_hkxVertexAnimation_UsageMapClass_Members
