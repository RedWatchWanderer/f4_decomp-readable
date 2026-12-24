// Functions of Havok/common/serialize/data/util/hkDataWorldCloner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14193db40
namespace ns_hkDataWorldCloner_getClassMemberInfos {
struct hkDataClass_MemberInfo
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    void* m_type;
    uint64_t m_unk18;
};

struct hkTypeManager_Type;
struct hkDataClassImpl;

struct hkArrayView
{
    hkDataClass_MemberInfo* data;
    int size;
    int capacity;
};

struct hkDataClass
{
    hkDataClassImpl* m_impl;
};

struct hkDataWorldCloner
{
    void* m_dstWorld;
    void* m_srcWorld;
    uint64_t m_copied[2];

    // src: PC_PDB_2019 0x14193db40
    void getClassMemberInfos(hkArrayView& dstInfos, hkDataClass const& dstClass, hkDataClass const& srcClass);
};

extern "C" hkTypeManager_Type* hkTypeManager_Type_findTerminal(hkTypeManager_Type* type);
extern "C" const char* hkTypeManager_Type_getTypeName(hkTypeManager_Type* type);
extern "C" hkDataClassImpl* hkDataWorldCloner_findDestClass(hkDataWorldCloner* self, const char* name);
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int count, int itemSize);
extern "C" hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

static __forceinline int getClassCount(hkDataClass const& cls)
{
    void** vtable = *(void***)cls.m_impl;
    return ((int (__fastcall *)(hkDataClassImpl*))vtable[9])(cls.m_impl);
}

static __forceinline void fillMemberInfos(hkDataClass const& cls, hkArrayView& infos)
{
    void** vtable = *(void***)cls.m_impl;
    ((void (__fastcall *)(hkDataClassImpl*, void*))vtable[12])(cls.m_impl, &infos);
}

static __forceinline void setSizeAndClear(hkArrayView& arr, int newSize)
{
    int oldSize = arr.size;
    int extra = newSize - oldSize;
    hkDataClass_MemberInfo* items = arr.data + oldSize;
    for (int i = 0; i < extra; ++i)
    {
        hkDataClass_MemberInfo* item = items + i;
        if (item)
        {
            item->m_unk00 = 0;
            item->m_unk08 = 0;
            item->m_type = 0;
            item->m_unk18 = 0;
        }
    }
    arr.size = newSize;
}

static __forceinline void reserveIfNeeded(hkArrayView& arr, int count)
{
    const int capacity = arr.capacity & 0x3fffffff;
    if (capacity < count) {
        int cap2 = 2 * capacity;
        int newSize = (count < cap2) ? cap2 : count;
        hkArrayUtil_reserve(hkContainerTempAllocator_s_alloc, &arr, newSize, 0x20);
    }
}

// src: PC_PDB_2019 0x14193db40
void hkDataWorldCloner::getClassMemberInfos(hkArrayView& dstInfos, hkDataClass const& dstClass, hkDataClass const& srcClass)
{
    int dstCount = getClassCount(dstClass);
    reserveIfNeeded(dstInfos, dstCount);
    setSizeAndClear(dstInfos, dstCount);
    fillMemberInfos(dstClass, dstInfos);

    hkArrayView srcInfos;
    srcInfos.data = 0;
    srcInfos.size = 0;
    srcInfos.capacity = (int)0x80000000;
    int srcCount = getClassCount(srcClass);
    reserveIfNeeded(srcInfos, srcCount);
    setSizeAndClear(srcInfos, srcCount);
    fillMemberInfos(srcClass, srcInfos);

    int i = 0;
    int n = getClassCount(srcClass);
    for (; i < n; ++i) {
        hkDataClass_MemberInfo* info = srcInfos.data + i;
        hkTypeManager_Type* terminal = hkTypeManager_Type_findTerminal((hkTypeManager_Type*)info->m_type);
        if (*(int*)terminal == 6)
            hkDataWorldCloner_findDestClass(this, hkTypeManager_Type_getTypeName(terminal));
        n = getClassCount(srcClass);
    }

    srcInfos.size = 0;
    if (srcInfos.capacity >= 0) {
        hkMemoryAllocator& alloc = hkContainerTempAllocator_s_alloc;
        alloc.bufFree(srcInfos.data, (srcInfos.capacity & 0x3fffffff) * 32);
    }
}
}   // namespace ns_hkDataWorldCloner_getClassMemberInfos
