// Functions of bshavok/bhkCharacterPointCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <emmintrin.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x141e1b0d0
namespace ns_bhkCharacterPointCollector_addHit_hknpCollisionResult {
void bhkCharacterPointCollector_addHit_hknpCollisionResult_bool(void*, void*, unsigned char);

void bhkCharacterPointCollector_addHit_hknpCollisionResult(void* apArg1, void* apArg2)
{
    bhkCharacterPointCollector_addHit_hknpCollisionResult_bool(apArg1, apArg2, 1);
}
}   // namespace ns_bhkCharacterPointCollector_addHit_hknpCollisionResult

// @f4 0x141e1b900
namespace ns_bhkCharacterPointCollector_reset {
extern "C" __m128 g_vectorfConstants_34_m128_f32_0;

struct Cls {
    uint8_t unk00[0x10];
    __m128 field_10;
    uint8_t unk20[8];
    uint32_t field_28;
};

extern "C" void bhkCharacterPointCollector_reset(Cls* self)
{
    __m128 v = g_vectorfConstants_34_m128_f32_0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->field_10 = v;
    self->field_28 = 0;
}
}   // namespace ns_bhkCharacterPointCollector_reset

// @f4 0x141e1bae0
namespace ns_bhkCharacterPointCollector_GatherCollisionObjects {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x408.  src: reasoned name
struct Owner {
    char unknown000[0x408];
    Member member;

    void bhkCharacterPointCollector_GatherCollisionObjects(Arg* arg);
};

void BSTArray_ForEach_lambda_3bb9f513(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::bhkCharacterPointCollector_GatherCollisionObjects(Arg* arg)
{
    Arg* copy = arg;
    BSTArray_ForEach_lambda_3bb9f513(&member, &copy);
}
}   // namespace ns_bhkCharacterPointCollector_GatherCollisionObjects

// @f4 0x141e1bb10
namespace ns_bhkCharacterPointCollector_ClearCollisionData {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x408];
    unsigned char m408; // +0x408
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSTAlignedHeapArrayAllocatorBase_Deallocate(Object2*);

void bhkCharacterPointCollector_ClearCollisionData(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m408;
    Object4* value8 = (Object4*)sub->m0;
    if (sub->m0 != 0)
    {
        Object4* value7 = (Object4*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = &sub->m0->m70;
            int value3 = sub->m10;
            Object4* cur = (Object4*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object4*)((uint8_t*)cur + 0x80);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(sub);
        sub->m10 = 0;
        value8 = value7;
    }
}
}   // namespace ns_bhkCharacterPointCollector_ClearCollisionData

// @f4 0x141e1be40
namespace ns_bhkCharacterPointCollector_CollisionHandlerFunc_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1  // src: reasoned from the collision visitor's return value
};
}

template <class T>
class NiPointer  // src: PC_PDB_2019 0x141e1be40
{
public:
    T* object;  // src: reasoned intrusive pointer storage
};

struct __declspec(align(16)) hknpCollisionResult  // src: PC_PDB_2019 0x141e1be40
{
    std::aligned_storage<0x60, 16>::type resultData;
};

class CFilter  // src: PC_PDB_2019 0x141d80640
{
public:
    unsigned int collisionLayerAndFlags;  // src: reasoned from the layer mask
};

class bhkNPCollisionObject  // src: PC_PDB_2019 0x141d80640
{
public:
    CFilter GetCollisionFilterInfo() const;  // src: PC_PDB_2019 0x141d80640
};

class bhkTrapListener  // src: PC_PDB_2019 0x141d6e910
{
public:
    virtual ~bhkTrapListener();
    virtual bool contactPointAddedCallback(const hknpCollisionResult& point);    // src: derived callbacks at 0x1406412a0
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& point);  // src: derived callbacks at 0x140641380
};

class bhkWorld  // src: PC_PDB_2019 0x141d6e910
{
public:
    std::aligned_storage<0x160, 16>::type worldData;
    bhkTrapListener* trapListener;  // src: reasoned from the contact callbacks
};

class hknpBSWorld  // src: PC_PDB_2019 0x141d83d90
{
public:
    std::aligned_storage<0x6d0, 16>::type physicsWorldData;
    bhkWorld* world;  // src: reasoned back pointer to the owning world
};

hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* collisionObject);

class bhkCharacterPointCollector  // src: PC_PDB_2019 0x141e1be40
{
public:
    enum bhkCollisionObjectState
    {
        kContactAdded,
        kContactRemoved
    };  // src: reasoned from the contact callbacks

    struct CollisionData
    {
        bhkCollisionObjectState eColState;
        hknpCollisionResult Point;
        NiPointer<bhkNPCollisionObject> spColObj;
    };

    struct CollisionHandlerFunc
    {
        BSContainer::ForEachResult operator()(CollisionData& arData);
    };
};

// Q14: Keep each address comparison local to the lookup that needs it.
template <class T>
inline bool HasAddress(T* pointer)
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(pointer);
    const uintptr_t nullAddress = 0;
    return memcmp(&address, &nullAddress, sizeof(address)) != 0;
}

// src: PC_PDB_2019 0x141e1be40
BSContainer::ForEachResult bhkCharacterPointCollector::CollisionHandlerFunc::operator()(CollisionData& arData)
{
    hknpBSWorld* physicsWorld = bhkNPCollisionObject_GetWorld(arData.spColObj.object);
    bhkWorld* missingWorld;
    // Q14: Share the null representation between the world and listener lookups.
    memset(&missingWorld, 0, sizeof(missingWorld));
    bhkTrapListener* listener = reinterpret_cast<bhkTrapListener*>(missingWorld);
    bhkWorld* world = physicsWorld ? physicsWorld->world : missingWorld;

    if (HasAddress(world)) {
        const CFilter filter = arData.spColObj.object->GetCollisionFilterInfo();
        const unsigned int layer = filter.collisionLayerAndFlags & 0x7f;
        // src: modding community collision layer names
        const unsigned int trapLayer = 14;
        const unsigned int cloudTrapLayer = 16;
        if (layer == trapLayer || layer == cloudTrapLayer) {
            listener = world->trapListener;
        }

        if (HasAddress(listener)) {
            if (arData.eColState == kContactAdded) {
                listener->contactPointAddedCallback(arData.Point);
            } else if (arData.eColState == kContactRemoved) {
                listener->contactPointRemovedCallback(arData.Point);
            }
        }
    } else if (HasAddress(physicsWorld)) {
        arData.eColState = kContactRemoved;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_bhkCharacterPointCollector_CollisionHandlerFunc_operator_call

// @f4 0x141e1bfb0
namespace ns_lambda_3bb9f513_operator_call {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

int lambda_3bb9f513_operator_call(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr = *(__int64*)obj;
    unsigned int value = *(int*)((char*)ptr + 8);
    __int64 value2 = (__int64)&locals;
    __int64 value3 = ptr + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    locals.second = ptr;
    unsigned int value4 = BSTArrayBase_AddUninitialized(value3, value2, value, 8);
    if (value4 != -1) {
        ptr2 = *(__int64*)ptr + ((__int64)value4 << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)((char*)obj2 + 0x70);
            ptr3 = *(__int64*)((char*)obj2 + 0x70);
            if (ptr3 != 0) {
                _InterlockedIncrement((long*)((char*)ptr3 + 8));
            }
            *(__int64*)ptr2 = ptr3;
        }
    }
    return 1;
}
}   // namespace ns_lambda_3bb9f513_operator_call
