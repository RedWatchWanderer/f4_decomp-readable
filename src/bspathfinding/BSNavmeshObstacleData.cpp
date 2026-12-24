// Functions of bspathfinding/BSNavmeshObstacleData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424fae00
namespace ns_BSNavmeshObstacleData_ctor {
// src: PC_PDB_2019 0x1424fae00
extern "C" {
    extern long NiRefObject_ms_uiObjects;
    void BSTArrayHeapAllocator_ctor(void*);
    void BSTArrayBase_ctor(void*);
}
class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void UnknownVirtual();
    volatile unsigned int m_uiRefCount;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<void*, BSTArrayHeapAllocator> NavArray;

struct FieldsBase {
    void* pColObj;
    void* spCoverData;
    char pad20[0x110 - 0x20];
    unsigned __int64 iLastUpdateTime;
    unsigned int SourceFormID;
    float SourceScale;
    bool bActive;
    bool bExterior;
    bool bExternallyControlled;
    char pad123[5];
    void zeroInit() {
        pColObj = 0; spCoverData = 0; iLastUpdateTime = 0;
        SourceFormID = 0xffffffff; SourceScale = 1.0f;
        bActive = true; bExterior = true; bExternallyControlled = false;
    }
};
struct NavBase {
    NavArray arr;
    void* sp3DNode;
};
class BSNavmeshObstacleData : public NiRefObject, public FieldsBase, public NavBase {
public:
    BSNavmeshObstacleData(); // src: PC_PDB_2019 0x1424fae00
    virtual ~BSNavmeshObstacleData();
    virtual void UnknownVirtual();
};
BSNavmeshObstacleData::BSNavmeshObstacleData() {
    NavArray* nav = &arr;
    zeroInit();
    BSTArrayHeapAllocator_ctor(nav);
    BSTArrayBase_ctor((char*)nav + 0x10);
    sp3DNode = 0;
    (void)nav;
}
}   // namespace ns_BSNavmeshObstacleData_ctor

// @f4 0x1424faea0
namespace ns_BSNavmeshObstacleData_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object4* m10; // +0x10
    Object3* m18; // +0x18
    uint8_t pad20[0x108];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x4];
    Object2* m140; // +0x140
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSNavmeshObstacleData_vftable[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void* BSNavmeshObstacleData_dtor(Object* apArg1)
{
    apArg1->m0 = BSNavmeshObstacleData_vftable;
    if (apArg1->m140 != 0)
    {
        Object2* value = apArg1->m140;
        long count0 = _InterlockedDecrement((long*)&apArg1->m140->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m128 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m128);
        apArg1->m138 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m138);
    BSTArrayHeapAllocator_dtor(&apArg1->m128);
    if (apArg1->m18 != 0)
    {
        Object3* value6 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object4* value8 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value8->vf1();
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return NiRefObject_vftable;
}
}   // namespace ns_BSNavmeshObstacleData_dtor

// @f4 0x1424fb0e0
namespace ns_BSNavmeshObstacleCoverData_ctor {
extern long NiRefObject_ms_uiObjects;

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    long m_uiRefCount;
};

struct BSNavmeshCoverEdge
{
    uint8_t data[8];
};

class CoverEdgeStorage
{
public:
    CoverEdgeStorage()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSNavmeshObstacleCoverData : public NiRefObject
{
public:
    BSNavmeshObstacleCoverData();
    virtual ~BSNavmeshObstacleCoverData();

    CoverEdgeStorage CoverEdgeArray;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1424fb0e0
BSNavmeshObstacleCoverData::BSNavmeshObstacleCoverData() : uiFlags(0)
{
}
}   // namespace ns_BSNavmeshObstacleCoverData_ctor

// @f4 0x1424fb1b0
namespace ns_BSNavmeshObstacleCoverData_AddCoverEdge {
// Records an entry of the given kind: marks the kind's bit in the mask (+0x28) and appends the 8-byte value to the
// entry array (+0x10). Real names unknown.

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(void* const& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(void*));
        if (index != (uint32_t)-1)
            ::new ((void*)&((void**)data)[index]) (void*)(value);
    }
};

struct Recorder
{
    void Record(uint32_t kind, void* const& value);

    char unk00[0x10];
    EntryArray entries;   // 10
    uint32_t kindMask;             // 28
};

void Recorder::Record(uint32_t kind, void* const& value)
{
    kindMask |= 1 << kind;
    entries.push_back(value);
}
}   // namespace ns_BSNavmeshObstacleCoverData_AddCoverEdge

// @f4 0x1424fb230
namespace ns_BSNavmeshObstacleCoverData_QCoverEdge {
struct Object
{
    uint64_t* BSNavmeshObstacleCoverData_QCoverEdge(uint32_t index) const;

    uint8_t unk00[0x10];
    uint64_t* items; // 0x10
};

// The address of the item at the index.
uint64_t* Object::BSNavmeshObstacleCoverData_QCoverEdge(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSNavmeshObstacleCoverData_QCoverEdge

// @f4 0x1424fb380
namespace ns_BSNavmeshObstacleData_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSNavmeshObstacleData_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_BSNavmeshObstacleData_operator_delete

// @f4 0x1424fb3c0
namespace ns_BSNavmeshObstacleCoverData_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSNavmeshObstacleCoverData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* BSNavmeshObstacleCoverData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSNavmeshObstacleCoverData_vftable;
    if ((&apArg1->m10)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSNavmeshObstacleCoverData_scalar_deleting_dtor

// @f4 0x1424fb460
namespace ns_BSNavmeshObstacleData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmeshObstacleData_dtor(void*, int);

void* BSNavmeshObstacleData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNavmeshObstacleData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSNavmeshObstacleData_scalar_deleting_dtor

// @f4 0x142b3a5f0
namespace ns_init_DEG_1_BSNavmeshObstacleData {
extern float DEG_TO_RAD_BSNavmeshObstacleData;
extern float DEG_1_BSNavmeshObstacleData;

void init_DEG_1_BSNavmeshObstacleData()
{
    DEG_1_BSNavmeshObstacleData = DEG_TO_RAD_BSNavmeshObstacleData;
}
}   // namespace ns_init_DEG_1_BSNavmeshObstacleData

// @f4 0x142b3a610
namespace ns_init_OBSTACLE_MIN_ANGLE_DELTA {
extern float DEG_1_BSNavmeshObstacleData;
extern float real_40a00000;
extern float OBSTACLE_MIN_ANGLE_DELTA_BSNavmeshObstacleData;

void init_OBSTACLE_MIN_ANGLE_DELTA()
{
	OBSTACLE_MIN_ANGLE_DELTA_BSNavmeshObstacleData = real_40a00000 * DEG_1_BSNavmeshObstacleData;
}
}   // namespace ns_init_OBSTACLE_MIN_ANGLE_DELTA

// @f4 0x142b3a630
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSNavmeshObstacleData {
extern float real_3f800000;
extern float fHk2BSScaleSC_BSNavmeshObstacleData;
extern float fBS2HkScaleSC_BSNavmeshObstacleData;

void init_bhkConvert_fBS2HkScaleSC_BSNavmeshObstacleData()
{
	fBS2HkScaleSC_BSNavmeshObstacleData = real_3f800000 / fHk2BSScaleSC_BSNavmeshObstacleData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSNavmeshObstacleData

// @f4 0x142b3a650
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSNavmeshObstacleData {
extern float fBS2HkScaleSC_BSNavmeshObstacleData;
extern float vBS2HkScaleSC_BSNavmeshObstacleData;
extern float vBS2HkScaleSC_m128_f32_1_BSNavmeshObstacleData;
extern float vBS2HkScaleSC_m128_f32_2_BSNavmeshObstacleData;

void init_bhkConvert_vBS2HkScaleSC_BSNavmeshObstacleData()
{
	vBS2HkScaleSC_BSNavmeshObstacleData = fBS2HkScaleSC_BSNavmeshObstacleData;
	vBS2HkScaleSC_m128_f32_1_BSNavmeshObstacleData = fBS2HkScaleSC_BSNavmeshObstacleData;
	vBS2HkScaleSC_m128_f32_2_BSNavmeshObstacleData = fBS2HkScaleSC_BSNavmeshObstacleData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSNavmeshObstacleData

// @f4 0x142b3a680
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSNavmeshObstacleData {
extern float fHk2BSScaleSC_BSNavmeshObstacleData;
extern float vHk2BSScaleSC_BSNavmeshObstacleData;
extern float vHk2BSScaleSC_m128_f32_1_BSNavmeshObstacleData;
extern float vHk2BSScaleSC_m128_f32_2_BSNavmeshObstacleData;

void init_bhkConvert_vHk2BSScaleSC_BSNavmeshObstacleData()
{
	vHk2BSScaleSC_BSNavmeshObstacleData = fHk2BSScaleSC_BSNavmeshObstacleData;
	vHk2BSScaleSC_m128_f32_1_BSNavmeshObstacleData = fHk2BSScaleSC_BSNavmeshObstacleData;
	vHk2BSScaleSC_m128_f32_2_BSNavmeshObstacleData = fHk2BSScaleSC_BSNavmeshObstacleData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSNavmeshObstacleData
