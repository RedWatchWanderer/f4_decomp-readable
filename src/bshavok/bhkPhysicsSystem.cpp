// Functions of bshavok/bhkPhysicsSystem in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141d83730
namespace ns_bhkPhysicsSystem_LoadBinary {
struct NiStream;
struct hknpPhysicsSystemData;
struct hknpPhysicsSystem;
struct hkReferencedObject;

struct NiObject
{

};

struct bhkPhysicsSystem : NiObject
{
    uint64_t basePadding0;
    uint64_t basePadding8;
    void* spSystemData;
    void* spSystemInstance;
    bool ActivateOnAdd;
};

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

extern "C" void* hknpPhysicsSystemData_staticClass(void);
extern "C" unsigned int bhkStream_LoadBinary(NiStream& arStream, void*& psystemData, void* hkClass);

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void bhkPhysicsSystem_LoadBinary(bhkPhysicsSystem* apThis, NiStream& arStream)
{
    void* psystemData = 0;
    void* hkClass = hknpPhysicsSystemData_staticClass();
    bhkStream_LoadBinary(arStream, psystemData, hkClass);
    void* oldData = apThis->spSystemData;
    void* newData = psystemData;
    if (oldData != nullptr && oldData != newData)
    {
        HkRemoveReference(oldData);
    }
    apThis->spSystemData = newData;
}
}   // namespace ns_bhkPhysicsSystem_LoadBinary

// @f4 0x141d837c0
namespace ns_bhkPhysicsSystem_LinkObject {
void NiObject_LinkObject();

void bhkPhysicsSystem_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_bhkPhysicsSystem_LinkObject

// @f4 0x141d837d0
namespace ns_bhkPhysicsSystem_RegisterStreamables {
void NiObject_RegisterStreamables();

void bhkPhysicsSystem_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_bhkPhysicsSystem_RegisterStreamables

// @f4 0x141d837e0
namespace ns_bhkPhysicsSystem_SaveBinary {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 hknpPhysicsSystemData_staticClass();
void bhkStream_SaveBinary_hkClass(unsigned __int64, unsigned __int64, unsigned __int64);

void bhkPhysicsSystem_SaveBinary(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	unsigned __int64 r0 = hknpPhysicsSystemData_staticClass();
	bhkStream_SaveBinary_hkClass(auiArg1, v0, r0);
}
}   // namespace ns_bhkPhysicsSystem_SaveBinary

// @f4 0x141d83820
namespace ns_bhkPhysicsSystem_IsEqual {
void NiObject_IsEqual();

void bhkPhysicsSystem_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_bhkPhysicsSystem_IsEqual

// @f4 0x141d83b60
namespace ns_bhkPhysicsSystem_ctor_hknpPhysicsSystemData {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
};


extern unsigned char bhkPhysicsSystem_vftable[];
void NiObject_ctor(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* bhkPhysicsSystem_ctor_hknpPhysicsSystemData(Object* apArg1, void* apArg2)
{
    NiObject_ctor(apArg1, apArg2);
    apArg1->m0 = bhkPhysicsSystem_vftable;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m10 = apArg2;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace ns_bhkPhysicsSystem_ctor_hknpPhysicsSystemData

// @f4 0x141d83bd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkPhysicsSystem_CreateInstance {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem : public hkReferencedObject
{
};

class bhkWorld;

class bhkPhysicsSystem : public NiRefObject
{
public:
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual hknpPhysicsSystem* CreateSystemInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf);

    bool CreateInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf);
    bool ChangeWorld(bhkWorld& arWorld, const hkTransformf& arInitialTransf);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d83bd0
bool bhkPhysicsSystem::CreateInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf)
{
    bool bCreated = false;
    if (!spSystemInstance && spSystemData)
    {
        spSystemInstance.setAndDontIncrementRefCount(CreateSystemInstance(arWorld, arInitialTransf));
        bCreated = true;
    }
    else
    {
        ChangeWorld(arWorld, arInitialTransf);
    }
    return bCreated;
}
}   // namespace ns_bhkPhysicsSystem_CreateInstance
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d83c60
namespace ns_bhkPhysicsSystem_ReleaseInstance {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x18.  src: reasoned
struct HavokReferenceOwner {
    bool ReleaseReference();

    uint8_t unk000[0x18];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer; true when there was one)
bool HavokReferenceOwner::ReleaseReference()
{
    bool had = object != 0;
    if (object)
        object->removeReference();
    object = 0;
    return had;
}
}   // namespace ns_bhkPhysicsSystem_ReleaseInstance

// @f4 0x141d83ce0
namespace ns_bhkPhysicsSystem_HasInstanceInWorld {
struct CollisionShape;
struct ShapeOwner
{
    unsigned char ownerState[0x18];
    const CollisionShape* shape;
};

struct CollisionBody
{
    unsigned char bodyState[0x60];
    const CollisionShape* shape;
};

struct ShapeFilter
{
    unsigned char filterState[0x18];
    const ShapeOwner* owner;

    bool bhkPhysicsSystem_HasInstanceInWorld(const CollisionBody* body) const;
};

bool ShapeFilter::bhkPhysicsSystem_HasInstanceInWorld(const CollisionBody* body) const
{
    return owner && owner->shape == body->shape;
}
}   // namespace ns_bhkPhysicsSystem_HasInstanceInWorld

// @f4 0x141d83d00
namespace ns_bhkPhysicsSystem_IsSameInstance {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt18Equals(const uint64_t* fields, uint64_t expected) {
    return fields[3] == expected;
}
}   // namespace ns_bhkPhysicsSystem_IsSameInstance

// @f4 0x141d83d10
namespace ns_bhkPhysicsSystem_GetBodyId {
struct Int {
    int value;
    Int(int v) : value(v) {}
};

struct Owner {
    char unused0[0x20];
    int* values;
};

struct View {
    char unused0[0x18];
    Owner* owner;
    Int bhkPhysicsSystem_GetBodyId(int index) const;
};

// Returns value `index` of the owner's table (+0x20) as a 32-bit value by value, or 0x7FFFFFFF without an owner.
Int View::bhkPhysicsSystem_GetBodyId(int index) const
{
    Int result(0x7FFFFFFF);
    if (owner) {
        result.value = owner->values[index];
    }
    return result;
}
}   // namespace ns_bhkPhysicsSystem_GetBodyId

// @f4 0x141d83d40
namespace ns_bhkPhysicsSystem_ContainsBodyId {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class hknpWorld;
class hknpPhysicsSystemData;
struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    hkRefPtr<const hknpPhysicsSystemData> data;
    hkRefPtr<hknpWorld> world;
    hkArray<hknpBodyId> bodyIds;
};

class bhkWorld {
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);
    void RemovePhysicsSystem(hknpPhysicsSystem& system);
};

class bhkPhysicsSystem : public NiObject {
public:
    hkRefPtr<hknpPhysicsSystemData> data;
    hkRefPtr<hknpPhysicsSystem> instance;
    bool activate;

    bool ContainsBodyId(hknpBodyId id) const;
    bool AddToWorld();
    bool RemoveFromWorld();
};

// src: PC_PDB_2019 0x141d83d40
bool bhkPhysicsSystem::ContainsBodyId(hknpBodyId id) const
{
    bool contains = false;
    if (instance)
        contains = instance->bodyIds.indexOf(id) != -1;
    return contains;
}
}   // namespace ns_bhkPhysicsSystem_ContainsBodyId

// @f4 0x141d83d90
namespace ns_bhkPhysicsSystem_accessWorld {
// Private stand-in for bhkPhysicsSystem_accessWorld (Q5 debt): a linked node with the next
// pointer at 0x18.
struct LinkNode {
    char pad0000[0x18];
    LinkNode* next;      // 0x18
};

// One hop further along the chain, when there is one.
LinkNode* bhkPhysicsSystem_accessWorld(LinkNode* self)
{
    LinkNode* o = self->next;
    return o ? o->next : NULL;
}
}   // namespace ns_bhkPhysicsSystem_accessWorld

// @f4 0x141d83db0
namespace ns_bhkPhysicsSystem_accessBhkWorld {
// Returns the pointer at +0x6D0 of the object's owner's owner (both at +0x18), or null when either is missing.
void* bhkPhysicsSystem_accessBhkWorld(const char* object)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x18);
    if (owner) {
        const char* root = *reinterpret_cast<const char* const*>(owner + 0x18);
        if (root) {
            return *reinterpret_cast<void* const*>(root + 0x6D0);
        }
    }
    return 0;
}
}   // namespace ns_bhkPhysicsSystem_accessBhkWorld

// @f4 0x141d83de0
namespace ns_bhkPhysicsSystem_getWorld {
struct Obj {
    char m_pad_0x0[0x18];
    char* m_value;
};

void* bhkPhysicsSystem_getWorld(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x18) : 0; }
}   // namespace ns_bhkPhysicsSystem_getWorld

// @f4 0x141d83e00
namespace ns_bhkPhysicsSystem_getBhkWorld {
// Returns the pointer at +0x6D0 of the owner of the object's owner (each at +0x18), or null without them.
void* bhkPhysicsSystem_getBhkWorld(const char* object)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x18);
    if (owner) {
        const char* root = *reinterpret_cast<const char* const*>(owner + 0x18);
        if (root) {
            return *reinterpret_cast<void* const*>(root + 0x6D0);
        }
    }
    return 0;
}
}   // namespace ns_bhkPhysicsSystem_getBhkWorld

// @f4 0x141d83e30
namespace ns_bhkPhysicsSystem_AddToWorld {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class hknpWorld;
class hknpPhysicsSystemData;
struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    hkRefPtr<const hknpPhysicsSystemData> data;
    hkRefPtr<hknpWorld> world;
    hkArray<hknpBodyId> bodyIds;
};

class bhkWorld {
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);
    void RemovePhysicsSystem(hknpPhysicsSystem& system);
};

class bhkPhysicsSystem : public NiObject {
public:
    hkRefPtr<hknpPhysicsSystemData> data;
    hkRefPtr<hknpPhysicsSystem> instance;
    bool activate;

    bool ContainsBodyId(hknpBodyId id) const;
    bool AddToWorld();
    bool RemoveFromWorld();

    bhkWorld* accessBhkWorld()
    {
        hknpWorld* world = instance ? instance->world.val() : 0;
        return world ? *reinterpret_cast<bhkWorld**>(reinterpret_cast<char*>(world) + 0x6d0) : 0;
    }
};

// src: PC_PDB_2019 0x141d83e30
bool bhkPhysicsSystem::AddToWorld()
{
    if (instance) {
        accessBhkWorld()->AddPhysicsSystem(*instance, activate);
        return true;
    }
    return false;
}
}   // namespace ns_bhkPhysicsSystem_AddToWorld

// @f4 0x141d83e90
namespace ns_bhkPhysicsSystem_RemoveFromWorld {
// src: PC_PDB_2019 0x141d83e90 (declaration types; members are read and written at byte offsets)

void bhkWorld_RemovePhysicsSystem(uint8_t*, uint8_t*);

struct Acc6d0_uint64_t {
    uint8_t pad[0x6d0];
    uint64_t f;
    uint64_t Get() const { return f; }
};

bool bhkPhysicsSystem_RemoveFromWorld(uint8_t* self)
{
    uint64_t v0;
    if ((*(uint64_t*)(self + 0x18) != (uint64_t)0)) {
            v0 = (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x18) != (uint64_t)0) ? ((const Acc6d0_uint64_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x18)))->Get() : (uint64_t)0;
        if ((v0 != (uint64_t)0)) {
            bhkWorld_RemovePhysicsSystem((uint8_t*)v0, (uint8_t*)*(uint64_t*)(self + 0x18));
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace ns_bhkPhysicsSystem_RemoveFromWorld

// @f4 0x141d83ed0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkPhysicsSystem_ChangeWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS

class bhkWorld;

class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
public:
    unsigned char pad10[0x6C0];
    bhkWorld* pBhkWorld;

    bhkWorld* GetBhkWorld() const { return pBhkWorld; }
};

class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    unsigned char pad10[0x08];
    hknpWorld* m_world;

    void removeFromWorld();
};

class bhkWorld : public NiRefObject
{
public:
    unsigned char pad10[0x50];
    hkRefPtr<hknpBSWorld> spWorldNP;

    void RemovePhysicsSystem(hknpPhysicsSystem& arSystem);
};

class bhkPhysicsSystem : public NiRefObject
{
public:
    bool CreateInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf);
    bool ChangeWorld(bhkWorld& arWorld, const hkTransformf& arInitialTransf);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d83ed0
bool bhkPhysicsSystem::ChangeWorld(bhkWorld& arWorld, const hkTransformf& arInitialTransf)
{
    bool bChanged = false;
    if (spSystemInstance)
    {
        hknpWorld* pOldNPWorld = spSystemInstance->m_world;
        if (pOldNPWorld != arWorld.spWorldNP)
        {
            bhkWorld* pOldWorld = pOldNPWorld ? static_cast<hknpBSWorld*>(pOldNPWorld)->GetBhkWorld() : 0;
            if (pOldWorld)
                pOldWorld->RemovePhysicsSystem(*spSystemInstance);
            else
                spSystemInstance->removeFromWorld();

            spSystemInstance = 0;
            CreateInstance(arWorld, arInitialTransf);
            bChanged = true;
        }
    }
    return bChanged;
}
}   // namespace ns_bhkPhysicsSystem_ChangeWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d83fb0
namespace ns_bhkPhysicsSystem_GetBodyCinfo {
struct Inner
{
    uint8_t pad0[0x40];
    uint8_t* items;
};

struct Outer
{
    uint8_t pad0[0x10];
    Inner* inner;
    uint8_t* bhkPhysicsSystem_GetBodyCinfo(int32_t index);
};

uint8_t* Outer::bhkPhysicsSystem_GetBodyCinfo(int32_t index)
{
    Inner* inner = this->inner;
    return inner->items + (int64_t)index * 3 * 32;
}
}   // namespace ns_bhkPhysicsSystem_GetBodyCinfo

// @f4 0x141d83fd0
namespace ns_bhkPhysicsSystem_GetMotionCinfo {
struct Item {
    char bytes[0x70];
};

// Returns the address of 0x70-byte item `index` of the table at +0x30 of the object's owner (+0x10).
Item* bhkPhysicsSystem_GetMotionCinfo(const char* object, int index)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x10);
    return *reinterpret_cast<Item* const*>(owner + 0x30) + index;
}
}   // namespace ns_bhkPhysicsSystem_GetMotionCinfo

// @f4 0x141d83ff0
namespace ns_bhkPhysicsSystem_GetMaterialCinfo {
struct Element
{
    char data[0x50];
};

struct Block
{
    char pad00[0x10];
    Element* elements;    // 0x10
};

struct Owner
{
    char pad00[0x10];
    Block* block;         // 0x10

    Element* bhkPhysicsSystem_GetMaterialCinfo(int index);
};

Element* Owner::bhkPhysicsSystem_GetMaterialCinfo(int index)
{
    return &block->elements[index];
}
}   // namespace ns_bhkPhysicsSystem_GetMaterialCinfo

// @f4 0x141d84010
namespace ns_bhkPhysicsSystem_GetConstraintCinfo {
struct Item {
    char bytes[0x18];
};

// Returns the address of 0x18-byte item `index` of the table at +0x50 of the object's owner (+0x10).
Item* bhkPhysicsSystem_GetConstraintCinfo(const char* object, int index)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x10);
    return *reinterpret_cast<Item* const*>(owner + 0x50) + index;
}
}   // namespace ns_bhkPhysicsSystem_GetConstraintCinfo

// @f4 0x141d84030
namespace ns_bhkPhysicsSystem_GetNumBodies {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int bhkPhysicsSystem_GetNumBodies(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x48) : 0; }
}   // namespace ns_bhkPhysicsSystem_GetNumBodies

// @f4 0x141d84050
namespace ns_bhkPhysicsSystem_GetNumConstraintCinfo {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int bhkPhysicsSystem_GetNumConstraintCinfo(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x58) : 0; }
}   // namespace ns_bhkPhysicsSystem_GetNumConstraintCinfo

// @f4 0x141d84070
namespace ns_bhkPhysicsSystem_GetNumMotionCinfo {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int bhkPhysicsSystem_GetNumMotionCinfo(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x38) : 0; }
}   // namespace ns_bhkPhysicsSystem_GetNumMotionCinfo

// @f4 0x141d84ef0
namespace ns_bhkPhysicsSystem_AccessSystemData {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* bhkPhysicsSystem_AccessSystemData(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace ns_bhkPhysicsSystem_AccessSystemData

// @f4 0x141d84f00
namespace ns_bhkPhysicsSystem_CreateInstanceImpl {
struct Obj {
    char m_pad_0[0x10];
    void* m_v;
};

extern "C" void bhkWorld_CreatePhysicsSystemInstance(unsigned __int64, void*);
void bhkPhysicsSystem_CreateInstanceImpl(Obj* self, unsigned __int64 a) { bhkWorld_CreatePhysicsSystemInstance(a, self->m_v); }
}   // namespace ns_bhkPhysicsSystem_CreateInstanceImpl

// @f4 0x141d84f20
namespace ns_bhkRagdollSystem_LoadBinary {
// src: PC_PDB_2019 0x141d84f20
// bhkRagdollSystem::LoadBinary -- virtual slot 27

class NiStream {};
class hkClass {};

extern "C" hkClass const& hknpRagdollData_staticClass();

namespace bhkStream {
    unsigned int LoadBinary(NiStream& stream, void*& out, hkClass const& klass);
}

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unknown1();
    virtual void unknown2();
    virtual void deleteThisReferencedObject() const;

    union {
        struct {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        mutable volatile long m_sizeAndCount;
    };

    void removeReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_sizeAndCount, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }
};

class bhkRagdollSystem {
public:
    virtual void LoadBinary(NiStream& arStream);
    char pad[8];
    hkReferencedObject* m_pkSystemData;  // offset 0x10
};

void bhkRagdollSystem::LoadBinary(NiStream& arStream)
{
    void* psystemData = nullptr;
    bhkStream::LoadBinary(arStream, psystemData, hknpRagdollData_staticClass());
    hkReferencedObject* old = static_cast<hkReferencedObject*>(m_pkSystemData);
    hkReferencedObject* fresh = static_cast<hkReferencedObject*>(psystemData);
    if (old && old != fresh)
        old->removeReference();
    m_pkSystemData = fresh;
}
}   // namespace ns_bhkRagdollSystem_LoadBinary

// @f4 0x141d84fb0
namespace ns_bhkRagdollSystem_LinkObject {
void NiObject_LinkObject();

void bhkRagdollSystem_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_bhkRagdollSystem_LinkObject

// @f4 0x141d84fc0
namespace ns_bhkRagdollSystem_RegisterStreamables {
void NiObject_RegisterStreamables();

void bhkRagdollSystem_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_bhkRagdollSystem_RegisterStreamables

// @f4 0x141d84fd0
namespace ns_bhkRagdollSystem_SaveBinary {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 hknpRagdollData_staticClass();
void bhkStream_SaveBinary_hkClass(unsigned __int64, unsigned __int64, unsigned __int64);

void bhkRagdollSystem_SaveBinary(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	unsigned __int64 r0 = hknpRagdollData_staticClass();
	bhkStream_SaveBinary_hkClass(auiArg1, v0, r0);
}
}   // namespace ns_bhkRagdollSystem_SaveBinary

// @f4 0x141d85010
namespace ns_bhkRagdollSystem_IsEqual {
void NiObject_IsEqual();

void bhkRagdollSystem_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_bhkRagdollSystem_IsEqual

// @f4 0x141d85020
namespace ns_bhkRagdollSystem_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the base class of bhkRagdollSystem; its constructor is NiObject_ctor.
class RagdollSystemBase_NiObject_ctor
{
public:
    RagdollSystemBase_NiObject_ctor() throw();
    virtual ~RagdollSystemBase_NiObject_ctor();

    char pad08[0x10 - 0x8];
};

struct RefPtr
{
    RefPtr() : ptr(0) {}
    void* ptr;
};
struct RagdollLinks
{
    RefPtr first;    // 0x10
    RefPtr second;   // 0x18
};

// src: RTTI (class name)
class bhkRagdollSystem : public RagdollSystemBase_NiObject_ctor, public RagdollLinks
{
public:
    bhkRagdollSystem() throw() : flag(false) {}
    virtual ~bhkRagdollSystem();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    bool flag;      // 0x20
};

bhkRagdollSystem* bhkRagdollSystem_CreateObject()
{
    return new bhkRagdollSystem;
}
}   // namespace ns_bhkRagdollSystem_CreateObject

// @f4 0x141d85ca0
namespace ns_bhkRagdollSystem_ctor_hknpRagdollData {
// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }

    T* m_pntr;
};

// src: Havok (hknpPhysicsSystemData / hknpRagdollData, layout only)
class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpRagdollData : public hknpPhysicsSystemData
{
};

class hknpPhysicsSystem;

// src: PC_PDB_2019 (NiObject, reduced)
class NiObject
{
public:
    virtual ~NiObject();

protected:
    NiObject();

    unsigned int m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (bhkPhysicsSystem, reduced)
class bhkPhysicsSystem : public NiObject
{
public:
    bhkPhysicsSystem(hknpPhysicsSystemData* apSystemData)
        : spSystemData(apSystemData)
    {
    }
    virtual ~bhkPhysicsSystem();

    hkRefPtr<hknpPhysicsSystemData> spSystemData;   // 10
    hkRefPtr<hknpPhysicsSystem> spSystem;           // 18
};

// src: PC_PDB_2019 (bhkRagdollSystem)
class bhkRagdollSystem : public bhkPhysicsSystem
{
public:
    bhkRagdollSystem(hknpRagdollData& arSystemData);
    virtual ~bhkRagdollSystem();

    bool bAdded;   // 20
};

// src: PC_PDB_2019 0x141d85ca0
bhkRagdollSystem::bhkRagdollSystem(hknpRagdollData& arSystemData)
    : bhkPhysicsSystem(&arSystemData), bAdded(false)
{
}
}   // namespace ns_bhkRagdollSystem_ctor_hknpRagdollData

// @f4 0x141d85da0
namespace ns_bhkRagdollSystem_GetSkeleton {
// Returns the pointer at +0x40 of the object's primary owner (+0x18) or else the one at +0x78 of its secondary owner
// (+0x10); null without either.
void* bhkRagdollSystem_GetSkeleton(const char* object)
{
    const char* primary = *reinterpret_cast<const char* const*>(object + 0x18);
    if (primary) {
        return *reinterpret_cast<void* const*>(primary + 0x40);
    }
    const char* secondary = *reinterpret_cast<const char* const*>(object + 0x10);
    if (secondary) {
        return *reinterpret_cast<void* const*>(secondary + 0x78);
    }
    return 0;
}
}   // namespace ns_bhkRagdollSystem_GetSkeleton

// @f4 0x141d85dd0
namespace ns_bhkRagdollSystem_GetPoseWorldSpace {
void** hkaPose_accessUnsyncedPoseModelSpace(void* source);
void hknpRagdoll_getPoseWorldSpace(void* target, void* value);

// Hands the value hkaPose_accessUnsyncedPoseModelSpace finds for the source to the object's owner (+0x18) with hknpRagdoll_getPoseWorldSpace; answers whether
// there was an owner.
bool bhkRagdollSystem_GetPoseWorldSpace(const char* object, void* source)
{
    void* owner = *reinterpret_cast<void* const*>(object + 0x18);
    if (owner) {
        hknpRagdoll_getPoseWorldSpace(owner, *hkaPose_accessUnsyncedPoseModelSpace(source));
        return true;
    }
    return false;
}
}   // namespace ns_bhkRagdollSystem_GetPoseWorldSpace

// @f4 0x141d85e10
namespace ns_bhkRagdollSystem_CreateUniqueSystem {
void bhkPhysicsSystem_CreateUniqueSystem();

void bhkRagdollSystem_CreateUniqueSystem(void)
{
    bhkPhysicsSystem_CreateUniqueSystem();
    return;
}
}   // namespace ns_bhkRagdollSystem_CreateUniqueSystem

// @f4 0x141d85e20
namespace ns_bhkRagdollSystem_RemoveSubSystemFromWorld {
void bhkPhysicsSystem_RemoveSubSystemFromWorld();

void bhkRagdollSystem_RemoveSubSystemFromWorld(void)
{
    bhkPhysicsSystem_RemoveSubSystemFromWorld();
    return;
}
}   // namespace ns_bhkRagdollSystem_RemoveSubSystemFromWorld

// @f4 0x141d85e30
namespace ns_bhkRagdollSystem_CreateInstanceImpl {
struct Obj {
    char m_pad_0[0x10];
    void* m_v;
};

extern "C" void bhkWorld_CreateRagdollInstance(unsigned __int64, void*);
void bhkRagdollSystem_CreateInstanceImpl(Obj* self, unsigned __int64 a) { bhkWorld_CreateRagdollInstance(a, self->m_v); }
}   // namespace ns_bhkRagdollSystem_CreateInstanceImpl

// @f4 0x141d87260
namespace ns_CreateNS_bhkPhysicsSystem_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void bhkPhysicsSystem_CreateObject();

void CreateNS_bhkPhysicsSystem_Create(void)
{
    bhkPhysicsSystem_CreateObject();
    return;
}
}   // namespace ns_CreateNS_bhkPhysicsSystem_Create

// @f4 0x141d87270
namespace ns_CreateNS_bhkRagdollSystem_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void bhkRagdollSystem_CreateObject();

void CreateNS_bhkRagdollSystem_Create(void)
{
    bhkRagdollSystem_CreateObject();
    return;
}
}   // namespace ns_CreateNS_bhkRagdollSystem_Create

// @f4 0x141d87310
namespace ns_Find_hknpMaterialId {
struct Find_hknpMaterialId_Struct {
    uint64_t unk00;
    uint16_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" uint32_t Find_hknpMaterialId(Find_hknpMaterialId_Struct* self, const uint16_t* value, uint32_t start)
{
    uint32_t count = self->size;
    uint32_t index = 0xFFFFFFFF;
    uint32_t i = start;
    if (start < count) {
        do {
            if (index != 0xFFFFFFFF) {
                break;
            }
            if (self->data[i] == *value) {
                index = i;
            }
            ++i;
        } while (i < count);
    }
    return index;
}
}   // namespace ns_Find_hknpMaterialId

// @f4 0x141d87360
namespace ns_Find_hknpMaterialId_BSScrapArrayAllocator_hknpMaterialId {
uint32_t Find_hknpMaterialId_BSScrapArrayAllocator_hknpMaterialId(uint8_t* arr, const uint16_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint16_t* buf = *reinterpret_cast<const uint16_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_hknpMaterialId_BSScrapArrayAllocator_hknpMaterialId

// @f4 0x141d873b0
namespace ns_Find_hknpMotionId {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// The array sits after one leading pointer-sized member of the owning class.
// src: reasoned name (shape found on 530 template instantiations)

struct Prefix {
    uint64_t unknown0;
};

struct Arr : Prefix, BSTArrayHeapAllocator, BSTArrayBase {};

int Find_hknpMotionId(const Arr* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_hknpMotionId

// @f4 0x141d87400
namespace ns_Find_hknpMotionId_BSScrapArrayAllocator_hknpMotionId {
uint32_t Find_hknpMotionId_BSScrapArrayAllocator_hknpMotionId(uint8_t* arr, const uint32_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint32_t* buf = *reinterpret_cast<const uint32_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_hknpMotionId_BSScrapArrayAllocator_hknpMotionId

// @f4 0x141d87450
namespace ns_Find_hknpMotionPropertiesId {
struct Find_hknpMaterialId_Struct {
    uint64_t unk00;
    uint16_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" uint32_t Find_hknpMotionPropertiesId(Find_hknpMaterialId_Struct* self, const uint16_t* value, uint32_t start)
{
    uint32_t count = self->size;
    uint32_t index = 0xFFFFFFFF;
    uint32_t i = start;
    if (start < count) {
        do {
            if (index != 0xFFFFFFFF) {
                break;
            }
            if (self->data[i] == *value) {
                index = i;
            }
            ++i;
        } while (i < count);
    }
    return index;
}
}   // namespace ns_Find_hknpMotionPropertiesId

// @f4 0x141d874a0
namespace ns_Find_hknpMotionPropertiesId_BSScrapArrayAllocator_hknpMotionPropertiesId {
uint32_t Find_hknpMotionPropertiesId_BSScrapArrayAllocator_hknpMotionPropertiesId(uint8_t* arr, const uint16_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint16_t* buf = *reinterpret_cast<const uint16_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_hknpMotionPropertiesId_BSScrapArrayAllocator_hknpMotionPropertiesId

// @f4 0x141d87590
namespace ns_hkArrayUtil_destruct_hknpShapeScalingUtil_ShapePair {
namespace hkTrait
{
    template <int Value>
    struct TraitBool {};
}

class hknpShape;

template <class Type>
class hkRefPtr
{
    Type* m_pntr;
};

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
        ~ShapePair();

        hkRefPtr<const hknpShape> m_originalShape;
        hkRefPtr<hknpShape> m_newShape;
    };
};

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141d87590
template <>
void hkArrayUtil::destruct<hknpShapeScalingUtil::ShapePair>(
    hknpShapeScalingUtil::ShapePair* t, int n, hkTrait::TraitBool<0>)
{
    for (int index = n - 1; index >= 0; --index)
        t[index].~ShapePair();
}
}   // namespace ns_hkArrayUtil_destruct_hknpShapeScalingUtil_ShapePair

// @f4 0x141d875e0
namespace ns_hkAllocateStack_hknpShapeScalingUtil_ShapePair {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* hkAllocateStack_hknpShapeScalingUtil_ShapePair(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hknpShapeScalingUtil_ShapePair

// @f4 0x141d87630
namespace ns_hkDeallocateStack_hknpShapeScalingUtil_ShapePair {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x10 bytes.  src: reasoned name
struct Entry10 {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hknpShapeScalingUtil_ShapePair(Entry10* block, int count)
{
    int size = (count * (int)sizeof(Entry10) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkDeallocateStack_hknpShapeScalingUtil_ShapePair

// @f4 0x141d876a0
namespace ns_BSScrapArray_hknpMaterialId_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hknpMaterialId>: a BSTArray<hknpMaterialId, BSScrapArrayAllocator>.
class HknpMaterialIdScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMaterialIdScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMaterialIdScrapArray* HknpMaterialIdScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMaterialId) */);
    return this;
}
}   // namespace ns_BSScrapArray_hknpMaterialId_ctor

// @f4 0x141d87710
namespace ns_BSScrapArray_hknpMotionId_ctor {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* BSScrapArray_hknpMotionId_ctor(UintScrapBSTArray* array, uint32_t count)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(array));
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(array), &functor, count, sizeof(uint32_t));
    return array;
}
}   // namespace ns_BSScrapArray_hknpMotionId_ctor

// @f4 0x141d87780
namespace ns_BSScrapArray_hknpMotionPropertiesId_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hknpMotionPropertiesId>: a BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>.
class HknpMotionPropertiesIdScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionPropertiesIdScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionPropertiesIdScrapArray* HknpMotionPropertiesIdScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMotionPropertiesId) */);
    return this;
}
}   // namespace ns_BSScrapArray_hknpMotionPropertiesId_ctor

// @f4 0x141d877f0
namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMaterialId, BSScrapArrayAllocator>
class HknpMaterialIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMaterialIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMaterialIdScrapBSTArray* HknpMaterialIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMaterialId) */);
    return this;
}
}   // namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_ctor

// @f4 0x141d87860
namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMotionId, BSScrapArrayAllocator>
class HknpMotionIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionIdScrapBSTArray* HknpMotionIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 4  /* sizeof(hknpMotionId) */);
    return this;
}
}   // namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_ctor

// @f4 0x141d878d0
namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
class HknpMotionPropertiesIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionPropertiesIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionPropertiesIdScrapBSTArray* HknpMotionPropertiesIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMotionPropertiesId) */);
    return this;
}
}   // namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_ctor

// @f4 0x141d87980
namespace ns_hkLocalArray_hknpShapeScalingUtil_ShapePair_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
class hknpShapeScalingUtil {
public:
    // class key unknown (no RTTI)
    struct ShapePair {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpShapeScalingUtil::ShapePair>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpShapeScalingUtil::ShapePair>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpShapeScalingUtil_ShapePair_ctor

// @f4 0x141d87ac0
namespace ns_bhkPhysicsSystem_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};
extern void* bhkPhysicsSystem_vftable[];
void NiObject_ctor(Object* apThis);

Object* bhkPhysicsSystem_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = bhkPhysicsSystem_vftable;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_bhkPhysicsSystem_ctor

// @f4 0x141d87af0
namespace ns_bhkRagdollSystem_ctor_bhkPhysicsSystem {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};
void NiObject_ctor(Object* apThis);
extern void* bhkRagdollSystem_vftable[];

Object* bhkRagdollSystem_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = bhkRagdollSystem_vftable;
	return apThis;
}
}   // namespace ns_bhkRagdollSystem_ctor_bhkPhysicsSystem

// @f4 0x141d87b80
namespace ns_BSScrapArray_hknpMaterialId_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_hknpMaterialId_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_hknpMaterialId_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_hknpMaterialId_dtor

// @f4 0x141d87bb0
namespace ns_BSScrapArray_hknpMotionId_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_hknpMotionId_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_hknpMotionId_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_hknpMotionId_dtor

// @f4 0x141d87be0
namespace ns_BSScrapArray_hknpMotionPropertiesId_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_hknpMotionPropertiesId_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_hknpMotionPropertiesId_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_hknpMotionPropertiesId_dtor

// @f4 0x141d87c10
namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_hknpMaterialId_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_hknpMaterialId_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_dtor

// @f4 0x141d87c40
namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_hknpMotionId_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_hknpMotionId_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_dtor

// @f4 0x141d87c70
namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_dtor

// @f4 0x141d87e30
namespace ns_hkRefPtr_hknpPhysicsSystem_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hknpPhysicsSystem_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystem_dtor

// @f4 0x141d87e90
namespace ns_hknpShapeScalingUtil_ShapePair_dtor {
// src: RTTI
class hkReferencedObject
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    // Drops a reference: the count is the low 16 bits, decremented atomically; objects with no memory size are not counted.
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long previous;
            long next;
            do
            {
                previous = countAndSize;
                next = (((previous - 1) ^ previous) & 0xFFFF) ^ previous;
            } while (_InterlockedCompareExchange(&countAndSize, next, previous) != previous);
            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: modding community (Havok hkRefPtr)
struct LocalHkRefPtr
{
    void Release()
    {
        if (object)
        {
            object->RemoveReference();
        }
        object = NULL;
    }

    hkReferencedObject* object;
};

struct Pair
{
    void hknpShapeScalingUtil_ShapePair_dtor();

    LocalHkRefPtr first;  // 0x00
    LocalHkRefPtr second; // 0x08
};

// Releases both references and clears them.
void Pair::hknpShapeScalingUtil_ShapePair_dtor()
{
    second.Release();
    first.Release();
}
}   // namespace ns_hknpShapeScalingUtil_ShapePair_dtor

// @f4 0x141d87f30
namespace ns_bhkPhysicsSystem_dtor {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

extern long NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void bhkPhysicsSystem_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    (&apArg1->m10)[0] = 0;
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_bhkPhysicsSystem_dtor

// @f4 0x141d88000
namespace ns_hknpRagdollData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpRagdollData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpRagdollData_operator_new

// @f4 0x141d88030
namespace ns_hknpShapeScalingUtil_ShapePair_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpShapeScalingUtil_ShapePair_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpShapeScalingUtil_ShapePair_operator_delete

// @f4 0x141d88070
namespace ns_hkRefPtr_hkReferencedObject_operator_assign_bhkPhysicsSystem {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hkReferencedObject_operator_assign_bhkPhysicsSystem(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkReferencedObject_operator_assign_bhkPhysicsSystem

// @f4 0x141d88100
namespace ns_hkRefPtr_hknpPhysicsSystem_operator_assign {
class AtomicPair {
public:
    virtual ~AtomicPair();
    virtual void reserveSlot();
    virtual void growSlot();
    virtual void release();

    union {
        struct {
            unsigned short references;   // 0x08
            unsigned short capacity;     // 0x0A
        };
        volatile long counter;           // 0x08
    };
};

// CandV: mask step forces the 32-bit flip materialization before narrowing.
void hkRefPtr_hknpPhysicsSystem_operator_assign(AtomicPair** slot, AtomicPair* next)
{
    if (next != NULL && next->capacity != 0) {
        auto counter = &next->counter;
        for (;;) {
            long current = *counter;
            long flipped = (current + 1) ^ current;
            if (_InterlockedCompareExchange(counter, (unsigned short)flipped ^ current, current) == current) {
                break;
            }
        }
    }

    AtomicPair* previous = *slot;
    if (previous != NULL && previous->capacity != 0) {
        auto counter = &previous->counter;
        long updated = 0;
        for (;;) {
            long current = *counter;
            long flipped = (current - 1) ^ current;
            updated = flipped & 0xFFFF;
            updated ^= current;
            if (_InterlockedCompareExchange(counter, updated, current) == current) {
                break;
            }
        }
        if ((unsigned short)updated == 0) {
            previous->release();
        }
    }

    *slot = next;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystem_operator_assign

// @f4 0x141d88190
namespace ns_hkRefPtr_hknpPhysicsSystemData_operator_assign_bhkPhysicsSystem {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr {
    RefCountedObject* object;
};

void hkRefPtr_hknpPhysicsSystemData_operator_assign_bhkPhysicsSystem(RefPtr* self, RefPtr* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystemData_operator_assign_bhkPhysicsSystem

// @f4 0x141d882e0
namespace ns_hknpShapeScalingUtil_ShapePair_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShapeScalingUtil_ShapePair_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hknpShapeScalingUtil_ShapePair_scalar_deleting_dtor(void* p, uint32_t flags) {
    hknpShapeScalingUtil_ShapePair_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x10);
    }
    return p;
}
}   // namespace ns_hknpShapeScalingUtil_ShapePair_scalar_deleting_dtor

// @f4 0x141d88330
namespace ns_bhkPhysicsSystem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkPhysicsSystem_dtor(void*, int);

void* bhkPhysicsSystem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkPhysicsSystem_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkPhysicsSystem_scalar_deleting_dtor

// @f4 0x141d88390
namespace ns_bhkRagdollSystem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkPhysicsSystem_dtor(void*, int);

void* bhkRagdollSystem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkPhysicsSystem_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkRagdollSystem_scalar_deleting_dtor

// @f4 0x141d883f0
namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_Add {
class BSScrapArrayAllocator {
public:
    void* reserved;
    uint16_t* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    uint32_t BSTArray_hknpMaterialId_BSScrapArrayAllocator_Add(const uint16_t& value);
};

uint32_t BSScrapArrayAllocator::BSTArray_hknpMaterialId_BSScrapArrayAllocator_Add(const uint16_t& value) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(uint16_t));
    if (idx != static_cast<uint32_t>(-1)) {
        uint16_t* p = data + idx;
        if (p) *p = value;
    }
    return idx;
}
}   // namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_Add

// @f4 0x141d88450
namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_Add {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_hknpMotionId_BSScrapArrayAllocator_Add(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSTArray_hknpMotionId_BSScrapArrayAllocator_Add(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_Add

// @f4 0x141d884b0
namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_Add {
// hknpMotionPropertiesId
struct HknpMotionPropertiesId {
    HknpMotionPropertiesId(const HknpMotionPropertiesId& other)
    {
        value0 = other.value0;
    }

    uint16_t value0;
};
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const HknpMotionPropertiesId& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HknpMotionPropertiesIdArrayScrap::Add(const HknpMotionPropertiesId& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpMotionPropertiesId));
    if (index != (uint32_t)-1) {
        new (&static_cast<HknpMotionPropertiesId*>(data)[index]) HknpMotionPropertiesId(item);
    }
    return index;
}
}   // namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_Add

// @f4 0x141d88510
namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_AddUninitialized {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_hknpMaterialId_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_hknpMaterialId_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 2);
}
}   // namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141d88550
namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_AddUninitialized {
struct HknpMotionId;  // hknpMotionId
class ScrapHeap;

// BSTArray<hknpMotionId, BSScrapArrayAllocator>
struct HknpMotionIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpMotionIdArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(hknpMotionId) */);
}
}   // namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141d88590
namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_AddUninitialized {
struct HknpMotionPropertiesId;  // hknpMotionPropertiesId
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpMotionPropertiesIdArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(hknpMotionPropertiesId) */);
}
}   // namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141d885d0
namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_hknpMaterialId_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_hknpMaterialId_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_Clear

// @f4 0x141d88600
namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_hknpMotionId_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_hknpMotionId_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_Clear

// @f4 0x141d88630
namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_Clear

// @f4 0x141d88690
namespace ns_bhkPhysicsSystem_GetRTTI {
class NiRTTI;
class bhkPhysicsSystem;
extern const NiRTTI bhkPhysicsSystem_ms_RTTI;

// src: RTTI identifies the receiver of bhkPhysicsSystem_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkPhysicsSystem_GetRTTI(const bhkPhysicsSystem*)
{
    return &bhkPhysicsSystem_ms_RTTI;
}
}   // namespace ns_bhkPhysicsSystem_GetRTTI

// @f4 0x141d886a0
namespace ns_bhkRagdollSystem_GetRTTI {
struct NiRTTI;
extern const NiRTTI bhkRagdollSystem_ms_RTTI;

class bhkRagdollSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkRagdollSystem::GetRTTI() const
{
    return &bhkRagdollSystem_ms_RTTI;
}
}   // namespace ns_bhkRagdollSystem_GetRTTI

// @f4 0x141d886b0
namespace ns_bhkWorld_Getbhk {
// Returns the pointer at offset 0x6D0 of the object, or null without an object.
void* bhkWorld_Getbhk(const char* object)
{
    if (object) {
        return *reinterpret_cast<void* const*>(object + 0x6D0);
    }
    return 0;
}
}   // namespace ns_bhkWorld_Getbhk

// @f4 0x141d886c0
namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_hknpMaterialId_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_hknpMaterialId_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 2);
}
}   // namespace ns_BSTArray_hknpMaterialId_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d88700
namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_hknpMotionId_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_hknpMotionId_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace ns_BSTArray_hknpMotionId_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d88740
namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 2);
}
}   // namespace ns_BSTArray_hknpMotionPropertiesId_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d88780
namespace ns_hkArrayBase_hknpShapeScalingUtil_ShapePair_clearAndDeallocate {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
    public:
        ~ShapePair();

        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141d88780
template <>
void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hknpShapeScalingUtil::ShapePair>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpShapeScalingUtil_ShapePair_clearAndDeallocate

// @f4 0x141d88810
namespace ns_hkArrayBase_hknpShapeScalingUtil_ShapePair_pushBack {
class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void virtualSlot1();
    virtual void virtualSlot2();

    void addReference() const
    {
        if (m_flags == 0)
        {
            return;
        }
        for (;;)
        {
            unsigned int oldWord = m_word;
            unsigned int newWord = (oldWord & 0xffff0000u) | ((oldWord + 1u) & 0xffffu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned int*>(&m_word)), newWord, oldWord) == oldWord)
            {
                break;
            }
        }
    }

private:
    union
    {
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_flags;
        };
        unsigned int m_word;
    };
};

class hknpShape : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    T* m_object;

    hkRefPtr() {}

    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_object != 0)
        {
            other.m_object->addReference();
        }
        m_object = other.m_object;
    }
};

namespace hknpShapeScalingUtil
{
struct ShapePair
{
    hkRefPtr<const hknpShape> m_originalShape;
    hkRefPtr<hknpShape> m_newShape;

    __forceinline ShapePair(const ShapePair& other)
        : m_originalShape(other.m_originalShape), m_newShape(other.m_newShape)
    {
    }
};
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x141d88810
template <>
void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_pushBack(hkMemoryAllocator& alloc, const hknpShapeScalingUtil::ShapePair& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpShapeScalingUtil::ShapePair));
    }
    new (m_data + m_size) hknpShapeScalingUtil::ShapePair(t);
    ++m_size;
}
}   // namespace ns_hkArrayBase_hknpShapeScalingUtil_ShapePair_pushBack

// @f4 0x141d889e0
namespace ns_hkArrayBase_hknpShapeScalingUtil_ShapePair_clear {
namespace hknpShapeScalingUtil_ShapePair_dtor
{
// Element destroyed by hkArrayBase::clear(); the namespace fixes the destructor's
// symbol to the address of hknpShapeScalingUtil::ShapePair::~ShapePair.
struct ShapePair
{
    char m_storage[16];
    ~ShapePair();
};
}

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141d889e0
template <>
void hkArrayBase<hknpShapeScalingUtil_ShapePair_dtor::ShapePair>::clear()
{
    hknpShapeScalingUtil_ShapePair_dtor::ShapePair* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~ShapePair();
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hknpShapeScalingUtil_ShapePair_clear

// @f4 0x141d88a30
namespace ns_hkArray_clearAndDeallocate_hknpShapeScalingUtil {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
    public:
        ~ShapePair();

        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141d88a30
template <>
void hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpShapeScalingUtil

// @f4 0x141d88ac0
namespace ns_hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator_pushBack {
extern char hkContainerHeapAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

class hkReferencedObject_d88ac0
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();

    void addReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    unsigned int m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr& operator=(T* value)
    {
        if (value != 0)
        {
            value->addReference();
        }
        m_pntr = value;
        return *this;
    }

    T* m_pntr;
};

namespace hknpShapeScalingUtil
{
    struct ShapePair
    {
        hkRefPtr<const hkReferencedObject_d88ac0> m_originalShape;
        hkRefPtr<hkReferencedObject_d88ac0> m_newShape;
    };
}

class hkArrayBase_hknpShapeScalingUtil_ShapePair
{
public:
    hknpShapeScalingUtil::ShapePair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator : public hkArrayBase_hknpShapeScalingUtil_ShapePair
{
public:
    void pushBack(const hknpShapeScalingUtil::ShapePair& e);
};

// src: PC_PDB_2019 0x141d88ac0
void hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator::pushBack(const hknpShapeScalingUtil::ShapePair& e)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (m_size == capacity)
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 16);
    }

    hknpShapeScalingUtil::ShapePair* dest = m_data + (int64_t)m_size;
    if (dest != 0)
    {
        const hkReferencedObject_d88ac0* original = e.m_originalShape.m_pntr;
        if (original != 0)
        {
            if (((original->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&original->m_memSizeAndRefCount;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            }
        }
        const hkReferencedObject_d88ac0* storedOriginal = e.m_originalShape.m_pntr;
        dest->m_originalShape.m_pntr = storedOriginal;

        hkReferencedObject_d88ac0* newShape = e.m_newShape.m_pntr;
        if (newShape != 0)
        {
            if (((newShape->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&newShape->m_memSizeAndRefCount;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            }
        }
        hkReferencedObject_d88ac0* storedNewShape = e.m_newShape.m_pntr;
        dest->m_newShape.m_pntr = storedNewShape;
    }
    ++m_size;
}
}   // namespace ns_hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator_pushBack

// @f4 0x141d88b80
namespace ns_hkRefPtr_hknpPhysicsSystem_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpPhysicsSystem_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystem_setAndDontIncrementRefCount

// @f4 0x142af7a10
namespace ns_init_bhkPhysicsSystem_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkPhysicsSystem_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkPhysicsSystem type by name.  src: STRING "bhkPhysicsSystem"
void init_bhkPhysicsSystem_ms_RTTI()
{
    NiRTTI_ctor(&bhkPhysicsSystem_ms_RTTI, "bhkPhysicsSystem", &NiObject_ms_RTTI);
}
}   // namespace ns_init_bhkPhysicsSystem_ms_RTTI

// @f4 0x142af7a30
namespace ns_init_bhkRagdollSystem_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkRagdollSystem_ms_RTTI;
extern TypeInfo bhkPhysicsSystem_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkRagdollSystem type by name.  src: STRING "bhkRagdollSystem"
void init_bhkRagdollSystem_ms_RTTI()
{
    NiRTTI_ctor(&bhkRagdollSystem_ms_RTTI, "bhkRagdollSystem", &bhkPhysicsSystem_ms_RTTI);
}
}   // namespace ns_init_bhkRagdollSystem_ms_RTTI

// @f4 0x142af7a50
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkPhysicsSystem {
extern float fHk2BSScaleSC_bhkPhysicsSystem;
extern float fBS2HkScaleSC_bhkPhysicsSystem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkPhysicsSystem()
{
    fBS2HkScaleSC_bhkPhysicsSystem = 1.0f / fHk2BSScaleSC_bhkPhysicsSystem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkPhysicsSystem

// @f4 0x142af7a70
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkPhysicsSystem {
extern float fBS2HkScaleSC_bhkPhysicsSystem;
extern float vBS2HkScaleSC_bhkPhysicsSystem;
extern float vBS2HkScaleSC_m128_f32_1_bhkPhysicsSystem;
extern float vBS2HkScaleSC_m128_f32_2_bhkPhysicsSystem;

void init_bhkConvert_vBS2HkScaleSC_bhkPhysicsSystem()
{
	vBS2HkScaleSC_bhkPhysicsSystem = fBS2HkScaleSC_bhkPhysicsSystem;
	vBS2HkScaleSC_m128_f32_1_bhkPhysicsSystem = fBS2HkScaleSC_bhkPhysicsSystem;
	vBS2HkScaleSC_m128_f32_2_bhkPhysicsSystem = fBS2HkScaleSC_bhkPhysicsSystem;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkPhysicsSystem
