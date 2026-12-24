// Functions of Havok/common/base/system/io/filesystem/hkFileSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416df030
namespace ns_hkArrayBase_hkStringPtr_pushBack {
struct Item8;

struct Object_1416df030 {
    void* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, Object_1416df030* array, int32_t itemSize);
void hkStringPtr_ctor_hkStringPtr(Item8*,void*);

void hkArrayBase_hkStringPtr_pushBack(Object_1416df030* array, void* lock, void* src)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 8);

    void* slot = (char*)array->items + (int64_t)array->size * 8;
    if (slot != 0)
        hkStringPtr_ctor_hkStringPtr((Item8*)slot, src);

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkStringPtr_pushBack

// @f4 0x1416df090
namespace ns_hkFileSystem_DirectoryListing_addEntry {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor_hkStringPtr(void*, void*);
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkFileSystem_DirectoryListing_addEntry(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        hkStringPtr_ctor_hkStringPtr(&sub->m8, &apArg2->m8);
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkFileSystem_DirectoryListing_addEntry

// @f4 0x1416df150
namespace ns_hkArrayBase_hkStringPtr_popBack {
class hkStringPtr
{
    char* m_string;

public:
    ~hkStringPtr();
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x1416df150
template <>
void hkArrayBase<hkStringPtr>::popBack(int numToRemove)
{
    __int64 newSize = static_cast<__int64>(m_size) - numToRemove;
    hkStringPtr* p = m_data + newSize;
    for (int i = numToRemove - 1; i >= 0; --i)
    {
        p[i].~hkStringPtr();
    }
    m_size -= numToRemove;
}
}   // namespace ns_hkArrayBase_hkStringPtr_popBack

// @f4 0x1416df1b0
namespace ns_hkArray_hkFileSystem_Entry_hkContainerHeapAllocator_pushBack {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor_hkStringPtr(void*, void*);
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_hkFileSystem_Entry_hkContainerHeapAllocator_pushBack(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        hkStringPtr_ctor_hkStringPtr(&sub->m8, &apArg2->m8);
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_hkFileSystem_Entry_hkContainerHeapAllocator_pushBack

// @f4 0x1416df240
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_pushBack {
struct Item8;
struct Object_1416df030;

struct Object_1416df240 {
    void* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,Object_1416df030*,int32_t);
void hkStringPtr_ctor_hkStringPtr(Item8*,void*);

void hkArray_hkStringPtr_hkContainerHeapAllocator_pushBack(Object_1416df240* array, const void* item)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (Object_1416df030*)array, 8);

    void* slot = (char*)array->items + (int64_t)array->size * 8;
    if (slot != 0)
        hkStringPtr_ctor_hkStringPtr((Item8*)slot, (void*)item);

    ++array->size;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_pushBack
