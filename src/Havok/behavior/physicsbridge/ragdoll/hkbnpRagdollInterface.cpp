// Functions of Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1417360a0
namespace ns_hkbnpRagdollInterface_ctor_hkbnpPhysicsInterface_hknpRagdoll {
// src: PC_PDB_2019 0x1417360a0
class hkReferencedObject {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    hkReferencedObject() : m_refDword(0xffff0001) {}
    void addReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
class hkbnpPhysicsInterface : public hkReferencedObject { public: char pad[160 - 16]; };
class hknpRagdoll : public hkReferencedObject { public: char pad[88 - 16]; };
class hkbRagdollInterface : public hkReferencedObject {};
template<class T> struct hkRefPtr_t {
    T* m_pntr;
    hkRefPtr_t() : m_pntr(0) {}
    hkRefPtr_t(T* p) { if (p) p->addReference(); m_pntr = p; }
    __forceinline void set(T* p) { if (p) p->addReference(); T* o = m_pntr; if (o) o->removeReference(); m_pntr = p; }
};
struct hkArr { void* data; int size; int capAndFlags; hkArr() : data(0), size(0), capAndFlags(0x80000000) {} };
class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll);
    virtual void vs0();
protected:
    void cacheRigidBodyHandles();
public:
    hkRefPtr_t<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr_t<hknpRagdoll> m_ragdoll;
    hkArr m_scaledObjects;
    hkArr m_rigidBodyHandles;
    hkArr m_bits;
    int m_numBits;
    int padBits;
    char m_addedToWorld;
};
hkbnpRagdollInterface::hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll)
    : m_physicsInterface(physicsInterface), m_numBits(0), m_addedToWorld(0)
{
    m_ragdoll.set(ragdoll);
    cacheRigidBodyHandles();
}
}   // namespace ns_hkbnpRagdollInterface_ctor_hkbnpPhysicsInterface_hknpRagdoll

// @f4 0x1417363f0
namespace ns_hkbnpRagdollInterface_isInWorld {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};


bool hkbnpRagdollInterface_isInWorld(Object* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace ns_hkbnpRagdollInterface_isInWorld

// @f4 0x141736a20
namespace ns_hkbnpRagdollInterface_getRigidBodyOfBone {
struct TableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** table;
};

void* hkbnpRagdollInterface_getRigidBodyOfBone(TableHolder* holder, int index)
{
    return holder->table[index];
}
}   // namespace ns_hkbnpRagdollInterface_getRigidBodyOfBone

// @f4 0x141736a40
namespace ns_hkbnpRagdollInterface_getConstraintOfBone {
struct hknpConstraintIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffffu, hknpConstraintIdDiscriminant> ConstraintHandle;

template<class T>
struct hkbnpRefCountedId;

struct hkbnpPhysicsInterface {
    hkbnpRefCountedId<ConstraintHandle>* createHandle(ConstraintHandle handle) const;
};

struct Data {
    char pad0[0x30];
    uint32_t* m30;
    char pad38[0x10];
    uint32_t* m48;
};

struct Outer {
    char pad0[0x10];
    hkbnpPhysicsInterface* m10;
    Data* m18;
};

hkbnpRefCountedId<ConstraintHandle>* hkbnpRagdollInterface_getConstraintOfBone(Outer* self, int index)
{
    Data* data = self->m18;
    int slot = (int)data->m48[index] - 1;
    ConstraintHandle handle = (slot < 0) ? ConstraintHandle::invalid() : ConstraintHandle((int)data->m30[slot]);
    return self->m10->createHandle(handle);
}
}   // namespace ns_hkbnpRagdollInterface_getConstraintOfBone

// @f4 0x141736cc0
namespace ns_hkbnpRagdollInterface_getSkeleton {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* hkbnpRagdollInterface_getSkeleton(Object* apArg1)
{
    return apArg1->m18->m40;
}
}   // namespace ns_hkbnpRagdollInterface_getSkeleton

// @f4 0x141736cd0
namespace ns_hkbnpRagdollInterface_setSkeleton {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x28];
    void* m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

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

void hkbnpRagdollInterface_setSkeleton(Object* apArg1, void* apArg2)
{
    Object3* value3 = apArg1->m18->m10;
    if (apArg2 != 0)
    {
        void* value2 = apArg1->m18->m10;
        HkAddReference(apArg2);
        value3 = (Object3*)value2;
    }
    if (value3->m78 != 0)
    {
        HkRemoveReference(value3->m78);
    }
    value3->m78 = apArg2;
    Object2* value5 = apArg1->m18;
    if (apArg2 != 0)
    {
        void* value4 = apArg1->m18;
        HkAddReference(apArg2);
        value5 = (Object2*)value4;
    }
    if (value5->m40 != 0)
    {
        HkRemoveReference(value5->m40);
    }
    value5->m40 = apArg2;
}
}   // namespace ns_hkbnpRagdollInterface_setSkeleton

// @f4 0x141736de0
namespace ns_hkbnpRagdollInterface_getPoseWorldSpace {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hknpRagdoll_getPoseWorldSpace_hkQsTransformf(void*);

void hkbnpRagdollInterface_getPoseWorldSpace(Object* apArg1)
{
    hknpRagdoll_getPoseWorldSpace_hkQsTransformf(apArg1->m18);
}
}   // namespace ns_hkbnpRagdollInterface_getPoseWorldSpace

// @f4 0x141736df0
namespace ns_hkbnpRagdollInterface_setPoseWorldSpace {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hknpRagdoll_setPoseWorldSpace(void*);

void hkbnpRagdollInterface_setPoseWorldSpace(Object* apArg1)
{
    hknpRagdoll_setPoseWorldSpace(apArg1->m18);
}
}   // namespace ns_hkbnpRagdollInterface_setPoseWorldSpace

// @f4 0x141736e00
namespace ns_hkbnpRagdollInterface_addToWorld {
class hkbPhysicsInterface {
};

class hkbRagdoll {
};

class hkbnpRagdollInterface {
public:
    virtual void addToWorld(hkbPhysicsInterface* physicsInterface) const;

private:
    void* unk08;
    void* unk10;
    hkbRagdoll* m_ragdoll;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    mutable bool m_addedToWorld;
};

extern "C" void hknpPhysicsSystem_addToWorld(hkbRagdoll* ragdoll, int count, bool flag, int level);

// src: PC_PDB_2019 0x141736e00
void hkbnpRagdollInterface::addToWorld(hkbPhysicsInterface* physicsInterface) const
{
    hknpPhysicsSystem_addToWorld(m_ragdoll, 1, false, 1);
    m_addedToWorld = true;
}
}   // namespace ns_hkbnpRagdollInterface_addToWorld

// @f4 0x141736e30
namespace ns_hkbnpRagdollInterface_removeFromWorld {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x38];
    unsigned char m58; // +0x58
};

void hknpPhysicsSystem_removeFromWorld(void*);

void hkbnpRagdollInterface_removeFromWorld(Object* apArg1)
{
    hknpPhysicsSystem_removeFromWorld(apArg1->m18);
    apArg1->m58 = 0;
}
}   // namespace ns_hkbnpRagdollInterface_removeFromWorld

// @f4 0x141736e60
namespace ns_hkbnpRagdollInterface_getPhysicsInterface {
// hkbnpRagdollInterface_getPhysicsInterface: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkbnpRagdollInterface_getPhysicsInterface(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkbnpRagdollInterface_getPhysicsInterface

// @f4 0x141736e70
namespace ns_hkbnpRagdollInterface_getRagdollData {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* hkbnpRagdollInterface_getRagdollData(Object* apArg1)
{
    return apArg1->m18->m10;
}
}   // namespace ns_hkbnpRagdollInterface_getRagdollData

// @f4 0x141736e80
namespace ns_hkbnpRagdollInterface_setRigidBodyDisabled_hkReferencedObject_bool {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void hkbnpRagdollInterface_setRigidBodyDisabled_hknpBodyId_bool(void*, int);

void hkbnpRagdollInterface_setRigidBodyDisabled_hkReferencedObject_bool(void* apArg1, Object* apArg2)
{
    hkbnpRagdollInterface_setRigidBodyDisabled_hknpBodyId_bool(apArg1, apArg2->m10);
}
}   // namespace ns_hkbnpRagdollInterface_setRigidBodyDisabled_hkReferencedObject_bool

// @f4 0x141736e90
namespace ns_hkbnpRagdollInterface_isRigidBodyDisabled_hkReferencedObject {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void hkbnpRagdollInterface_isRigidBodyDisabled_hknpBodyId(void*, int);

void hkbnpRagdollInterface_isRigidBodyDisabled_hkReferencedObject(void* apArg1, Object* apArg2)
{
    hkbnpRagdollInterface_isRigidBodyDisabled_hknpBodyId(apArg1, apArg2->m10);
}
}   // namespace ns_hkbnpRagdollInterface_isRigidBodyDisabled_hkReferencedObject

// @f4 0x141736fa0
namespace ns_hkbnpRagdollInterface_isRigidBodyDisabled_hknpBodyId {
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(unsigned int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
};

class hknpPhysicsSystemData;
class hknpWorld;
class hkaSkeleton;
class hkbnpPhysicsInterface;

class hknpRagdoll : public hkReferencedObject
{
public:
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hknpWorld* m_world;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<hkUint32, hkContainerHeapAllocator> m_constraintIds;
    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int, hkContainerHeapAllocator> m_boneToBody;

    __forceinline int getBoneIndexOfBody(hknpBodyId bodyId) const
    {
        int bodyIdx = m_bodyIds.indexOf(bodyId);
        return (bodyIdx != -1) ? m_boneToBody.indexOf(bodyIdx) : -1;
    }
};

class hkBitField
{
public:
    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;

    __forceinline hkUint32 get(int index) const
    {
        return (m_words.begin()[index >> 5] >> (index & 0x1f)) & 1;
    }
};

class hkbnpRagdollInterface : public hkReferencedObject
{
public:
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;

private:
    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    hkBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

// src: PC_PDB_2019 0x141736fa0
bool hkbnpRagdollInterface::isRigidBodyDisabled(hknpBodyId bodyId) const
{
    int boneIdx = m_ragdoll ? m_ragdoll->getBoneIndexOfBody(bodyId) : -1;
    return (boneIdx != -1) ? (m_disabledRigidBodies.get(boneIdx) != 0) : false;
}
}   // namespace ns_hkbnpRagdollInterface_isRigidBodyDisabled_hknpBodyId

// @f4 0x141737040
namespace ns_hkbnpRagdollInterface_isBoneDisabled {
struct BitField {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t* bits;
};

bool hkbnpRagdollInterface_isBoneDisabled(BitField* field, int index)
{
    return (field->bits[index >> 5] >> (index & 0x1f)) & 1;
}
}   // namespace ns_hkbnpRagdollInterface_isBoneDisabled

// @f4 0x141737070
namespace ns_hkbnpRagdollInterface_isAnyRigidBodyDisabled {
struct hkBitField
{
    unsigned int* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
};

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual bool isAnyRigidBodyDisabled() const;

    void* m_physicsInterface;
    void* m_ragdoll;
    char m_scaled[16];
    char m_handles[16];
    hkBitField m_disabledRigidBodies;
};

// src: PC_PDB_2019 0x141737070
bool hkbnpRagdollInterface::isAnyRigidBodyDisabled() const
{
    int numWords = m_disabledRigidBodies.m_size;
    unsigned int mask = (~(~0u << ((m_disabledRigidBodies.m_numBits - 1) & 31)) << 1) | 1;
    int i = numWords - 1;
    while (i >= 0)
    {
        if (m_disabledRigidBodies.m_data[i] & mask)
            return true;
        --i;
        mask = ~0u;
    }
    return false;
}
}   // namespace ns_hkbnpRagdollInterface_isAnyRigidBodyDisabled

// @f4 0x1417370c0
namespace ns_hkbnpRagdollInterface_addRagdollToWorld {
struct hknpBodyIdDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;                 // +0x04
    hkRefPtr<hkReferencedObject> m_data;  // +0x08
    hknpConstraintId m_id;                // +0x10
    hkUint16 m_immediateId;               // +0x14
    hkUint8 m_flags;                      // +0x16
    hkUint8 m_type;                       // +0x17
    const void* m_atoms;                  // +0x18
    hkUint16 m_sizeOfAtoms;               // +0x20
    hkUint16 m_sizeOfSchemas;             // +0x22
    hkUint8 m_numSolverResults;           // +0x24
    hkUint8 m_numSolverElemTemps;         // +0x25
    hkUint16 m_runtimeSize;               // +0x26
    void* m_runtime;                      // +0x28
    hkUint64 m_userData;                  // +0x30
};

class hknpWorld;

class hknpConstraintManager
{
public:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;   // +0x08
    hkUint32 m_capacity;                  // +0x10
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED = 0, ACTIVATE = 1 };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    enum AdditionMode { ADD_BODIES_NOW = 0, ADD_BODIES_LATER = 1 };
    enum AdditionFlagsEnum { NO_FLAGS = 0 };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode mode, AdditionFlags flags);
    void enableConstraint(hknpConstraintId id, hknpActivationMode::Enum activation);

    // Only the members this function reads; their offsets come from the game (the rest of the class is not declared).
    __forceinline const hknpConstraintManager& constraintManager() const
    {
        return *reinterpret_cast<const hknpConstraintManager*>(reinterpret_cast<const char*>(this) + 0x120);
    }

    __forceinline hknpThreadSafetyCheck& threadSafetyCheck() const
    {
        return *reinterpret_cast<hknpThreadSafetyCheck*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x690);
    }
};

struct hkArrayBodyIds
{
    hknpBodyId* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;                 // +0x10
    hkArray<hkInt16> m_parentIndices;   // +0x18
    hkArray<hkaBone*> m_bones;          // +0x28
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    void addToWorld(hknpWorld::AdditionMode mode, hknpWorld::AdditionFlags flags, hknpActivationMode::Enum activation);

    hkReferencedObject* m_data;               // +0x10
    hknpWorld* m_world;                       // +0x18
    hkArrayBodyIds m_bodyIds;                 // +0x20
    hkArray<hknpConstraintId> m_constraintIds; // +0x30
};

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hkaSkeleton* m_skeleton;                  // +0x40
};

struct hkBitFieldStorage
{
    unsigned int* m_data;   // +0
    int m_size;             // +8
    int m_capacity;         // +0xc
    int m_numBits;          // +0x10
};

struct hkbPhysicsInterface;

class hkbRagdollInterface : public hkReferencedObject
{
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    void* m_physicsInterface;                 // +0x10
    hknpRagdoll* m_ragdoll;                   // +0x18
    hkArray<hkReferencedObject*> m_scaledObjects;                     // +0x20
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;        // +0x30
    hkBitFieldStorage m_disabledRigidBodies;  // +0x40
    unsigned char m_addedToWorld;             // +0x58

    virtual hkResult addRagdollToWorld(hkbPhysicsInterface* physicsInterface); // src: PC_PDB_2019 0x1417370c0
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;
};

struct hkLocalArrayBodyId
{
    hknpBodyId* m_data;          // +0
    int m_size;                  // +8
    int m_capacityAndFlags;      // +0xc
    hknpBodyId* m_localMemory;   // +0x10
    int m_initialCapacity;       // +0x18
};

// hkbnpRagdollInterface::addRagdollToWorld  // src: PC_PDB_2019 0x1417370c0
hkResult hkbnpRagdollInterface::addRagdollToWorld(hkbPhysicsInterface* physicsInterface)
{
    hkResult result(HK_FAILURE);
    hknpRagdoll* ragdoll = m_ragdoll;
    if (ragdoll == nullptr || ragdoll->m_world == nullptr)
        return result;

    unsigned int mask = (2 * ~(0xffffffffu << ((m_disabledRigidBodies.m_numBits - 1) & 0x1F))) | 1;
    bool anySet = false;
    int k = m_disabledRigidBodies.m_size - 1;
    while (k >= 0)
    {
        if (m_disabledRigidBodies.m_data[k] & mask) { anySet = true; break; }
        k--;
        mask = 0xffffffffu;
    }
    if (!anySet)
    {
        ragdoll->addToWorld(hknpWorld::ADD_BODIES_LATER, hknpWorld::AdditionFlags(0), hknpActivationMode::ACTIVATE);
    }
    else
    {
        int bonesSize = ragdoll->m_skeleton->m_bones.getSize();
        hkLocalArrayBodyId addBodyA;
        addBodyA.m_data = nullptr;
        int count = 0;
        addBodyA.m_size = 0;
        addBodyA.m_capacityAndFlags = 0x80000000;
        addBodyA.m_initialCapacity = bonesSize;
        hknpBodyId* localMemory;
        if (bonesSize != 0)
        {
            hkLifoAllocator* allocator = &hkMemoryRouter::getInstance().stack();
            localMemory = (hknpBodyId*)allocator->fastBlockAlloc((4 * bonesSize + 127) & ~127);
            count = addBodyA.m_size;
            addBodyA.m_data = localMemory;
        }
        else
        {
            localMemory = nullptr;
            addBodyA.m_data = nullptr;
        }
        hknpRagdoll* bodyOwner = m_ragdoll;
        addBodyA.m_localMemory = localMemory;
        addBodyA.m_capacityAndFlags = bonesSize | 0x80000000;
        for (int i = 0; i < bodyOwner->m_bodyIds.m_size; ++i)
        {
            hknpBodyId bodyId = bodyOwner->m_bodyIds.m_data[i];
            if (!isRigidBodyDisabled(bodyId))
            {
                if (count == (addBodyA.m_capacityAndFlags & 0x3FFFFFFF))
                {
                    hkArrayUtil::_reserveMore(hkContainerHeapAllocator::s_alloc, &addBodyA, 4);
                    count = addBodyA.m_size;
                    localMemory = addBodyA.m_data;
                }
                hknpBodyId* slot = &localMemory[count];
                if (slot != nullptr)
                {
                    slot->m_value = bodyId.m_value;
                    count = addBodyA.m_size;
                    localMemory = addBodyA.m_data;
                }
                addBodyA.m_size = ++count;
            }
        }
        m_ragdoll->m_world->addBodies(localMemory, count, hknpWorld::ADD_BODIES_LATER, hknpWorld::AdditionFlags(0));
        const hkArray<hknpConstraintId>& constraintIds = m_ragdoll->m_constraintIds;
        for (int j = 0; j < constraintIds.getSize(); ++j)
        {
            hkUint32 id = constraintIds[j].value();
            hknpWorld* world = m_ragdoll->m_world;
            if (id != hknpConstraintId::InvalidValue && id < world->constraintManager().m_capacity &&
                world->constraintManager().m_constraintBuffer[id].m_bodyIdA.isValid())
            {
                // Same steps as hknpWorld::getConstraint (read access held while the entry is looked up).
                hkUint32 constraintIndex = constraintIds[j].value();
                world->threadSafetyCheck().acquireReadAccess();
                world->threadSafetyCheck().acquireReadAccess();
                world->threadSafetyCheck().releaseReadAccess();
                const hknpConstraint* constraint = &world->constraintManager().m_constraintBuffer[constraintIndex];
                world->threadSafetyCheck().releaseReadAccess();
                if (constraint != nullptr &&
                    !isRigidBodyDisabled(constraint->m_bodyIdA) &&
                    !isRigidBodyDisabled(constraint->m_bodyIdB))
                {
                    m_ragdoll->m_world->enableConstraint(constraintIds[j], hknpActivationMode::ACTIVATE);
                }
            }
        }
        hknpBodyId* localMemoryToFree = addBodyA.m_localMemory;
        if (localMemoryToFree == addBodyA.m_data)
        {
            addBodyA.m_size = 0;
        }
        hkDeallocateStack<hknpBodyId>(localMemoryToFree, addBodyA.m_initialCapacity);
        addBodyA.m_size = 0;
        if ((addBodyA.m_capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator.bufFree(addBodyA.m_data, (addBodyA.m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        addBodyA.m_data = 0;
        addBodyA.m_capacityAndFlags = 0x80000000;
    }
    m_addedToWorld = 1;
    result.m_enum = HK_SUCCESS;
    return result;
}
}   // namespace ns_hkbnpRagdollInterface_addRagdollToWorld

// @f4 0x141737430
namespace ns_hkbnpRagdollInterface_setDisabledRigidBodiesSize {
void hkBitFieldBase_setSizeAndFill(void* obj, int a, int b, int c);

void hkbnpRagdollInterface_setDisabledRigidBodiesSize(void* obj, int16_t value)
{
	hkBitFieldBase_setSizeAndFill((char*)obj + 0x40, 0, (int)value, 0);
}
}   // namespace ns_hkbnpRagdollInterface_setDisabledRigidBodiesSize

// @f4 0x141737450
namespace ns_hkbnpRagdollInterface_getDisabledRigidBodySize {
// src: PC_PDB_2019 0x141737450  virtual int hkbnpRagdollInterface::getDisabledRigidBodySize() const
struct hkbnpRagdollInterface_getDisabledRigidBodySize
{
    uint8_t pad0[0x50];   // 0x00
    int value;                // 0x50
    int get() const;
};

int hkbnpRagdollInterface_getDisabledRigidBodySize::get() const
{
    return value;
}
}   // namespace ns_hkbnpRagdollInterface_getDisabledRigidBodySize

// @f4 0x141737460
namespace ns_hkbnpRagdollInterface_getOriginalMassOfBody {
// src: reasoned 0x141737460
struct Body96_x { char pad[0xc]; int motionId; char pad2[0x60 - 0x10]; };
struct Motion112_x { float pad0; float invMass; char pad2[0x70 - 8]; };
struct World_x {
    char pad[0x30];
    Motion112_x* motions;
    char pad1[0x40 - 0x38];
    Body96_x* bodies;
    int numBodies;
};
struct Ids_x {
    char pad[0x10];
    World_x* world;
    char pad1[0x20 - 0x18];
    int* ids;
    int numIds;
};
struct Ragdoll_x { char pad[0x18]; Ids_x* ids; };
float hkbnpRagdollInterface_getOriginalMassOfBody(Ragdoll_x* self, int bodyId)
{
    float result = 0.0f;
    Ids_x* d = self->ids;
    if (d) {
        int idx = 0;
        long long n = d->numIds;
        long long j = 0;
        bool hit = false;
        if (n > 0) {
            int* p = d->ids;
            for (; j < n; ++j, ++idx, ++p) {
                if (*p == bodyId) {
                    hit = true;
                    break;
                }
            }
        }
        if (!hit)
            idx = -1;
        World_x* w = d->world;
        if (w && idx < w->numBodies) {
            float m = w->motions[w->bodies[idx].motionId].invMass;
            if (m > 0.0f)
                result = 1.0f / m;
        }
    }
    return result;
}
}   // namespace ns_hkbnpRagdollInterface_getOriginalMassOfBody

// @f4 0x1417374e0
namespace ns_hkbnpRagdollInterface_setAddedToWorld {
// src: PC_PDB_2019 0x1417374e0  hkbnpRagdollInterface::setAddedToWorld
struct hkbnpRagdollInterface
{
    uint8_t pad0[0x58];       // 0x00
    bool addedToWorld;        // 0x58
    void setAddedToWorld(bool addedToWorld);
};

void hkbnpRagdollInterface::setAddedToWorld(bool addedToWorld)
{
    this->addedToWorld = addedToWorld;
}
}   // namespace ns_hkbnpRagdollInterface_setAddedToWorld

// @f4 0x141739030
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clear_hkbnpRagdollInterface {
// The same machine code as hkArrayBase<hkRefPtr<hknpAction>>::clear(void) (0x1414d6ba0); the declarations below are named after that copy's types.

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hknpAction : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::clear()
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clear_hkbnpRagdollInterface

// @f4 0x1417390e0
namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkLocalFrame_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkLocalFrame_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141739140
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkReferencedObject_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkReferencedObject_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417391a0
namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollInterface {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1417391a0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1417391a0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1417391a0 hkContainerHeapAllocator_s_alloc;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1417391a0 {
    RefCountedObject_1417391a0** data;
    int32_t size;
    int32_t capacity;
};

void hkArray_clearAndDeallocate_hkbnpRagdollInterface(PointerArray_1417391a0* array)
{
    RefCountedObject_1417391a0** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1417391a0*& slot = items[i];
        RefCountedObject_1417391a0* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        Allocator_1417391a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollInterface

// @f4 0x1417392a0
namespace ns_hkArrayBase_hkReferencedObject_copyFromArray {
// Reviewed against this target independently: all instructions and virtual slots agree with local matched task-0837. Distinct address-specific target symbol retained.
// Reference: FNV hkserverprocesshandler.cpp copyFromArray; target has 8-byte elements and returns this.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);};
struct Array {unsigned __int64* data;int count,capacity;Array& hkArrayBase_hkReferencedObject_copyFromArray(Allocator&,const Array&);};
Array& Array::hkArrayBase_hkReferencedObject_copyFromArray(Allocator& allocator,const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)allocator.Free(data,(capacity&0x3fffffff)*8);int bytes=other.count*8;data=(unsigned __int64*)allocator.AllocBytes(&bytes);capacity=bytes/8;}int n=other.count;count=n;unsigned __int64* d=data;const unsigned __int64* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkArrayBase_hkReferencedObject_copyFromArray

// @f4 0x141739360
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_expandOne {
extern "C" void hkArrayUtil_reserveMore(void* table, void* self, uint32_t stride);
extern "C" char hkContainerHeapAllocator_s_alloc[];

// One stored entry.
// src: reasoned name
struct Element {
    void* value;  // +0x00
};

// A counted array of entries.
// src: reasoned name
struct ElementArray {
    Element* data;    // +0x00
    int32_t count;    // +0x08
    int32_t capacity; // +0x0c
};

// Appends a cleared element and returns it.
// src: reasoned name
Element* AddElement(ElementArray* self)
{
    if (self->count == (self->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, 8);
    Element* element = &self->data[self->count];
    if (element != NULL)
        element->value = 0;
    Element* result = &self->data[self->count];
    self->count = self->count + 1;
    return result;
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_expandOne

// @f4 0x1417393c0
namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_get {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417393c0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hknpShape;

typedef const hknpShape* ConstShapePtr;
typedef hknpShape* ShapePtr;

template hkResult hkPointerMap<ConstShapePtr, ShapePtr, hkContainerHeapAllocator>::get(ConstShapePtr key, ShapePtr* out) const;
}   // namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_get

// @f4 0x141739420
namespace ns_hknpRagdoll_getBoneIndexOfBody {
struct hknpBodyId {
	uint32_t m_serialAndIndex;
	bool operator==(const hknpBodyId& o) const { return m_serialAndIndex == o.m_serialAndIndex; }
};

template <class T> struct hkArray {
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	int indexOf(const T& t) const {
		for (int i = 0; i < m_size; ++i) {
			if (m_data[i] == t) return i;
		}
		return -1;
	}
};

class hknpRagdoll {
public:
	int getBoneIndexOfBody(hknpBodyId bodyId) const;
	uint64_t unk00[4];
	hkArray<hknpBodyId> m_bodyIds;
	uint64_t unk30[3];
	hkArray<int> m_boneToBodyMap;
};

// src: PC_PDB_2019 0x141739420
int hknpRagdoll::getBoneIndexOfBody(hknpBodyId bodyId) const
{
	const int bodyIndex = m_bodyIds.indexOf(bodyId);
	if (bodyIndex != -1) {
		for (int i = 0; i < m_boneToBodyMap.m_size; ++i) {
			if (m_boneToBodyMap.m_data[i] == bodyIndex) return i;
		}
	}
	return -1;
}
}   // namespace ns_hknpRagdoll_getBoneIndexOfBody

// @f4 0x141739570
namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_hasKey {
int hkMapBase_findKey_u_int64(void* object, long long key);

struct Object {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_u_int64's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_hasKey(Object* object, bool* result, long long key)
{
    *result = hkMapBase_findKey_u_int64(object, key) <= object->limit;
    return result;
}
}   // namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_hasKey

// @f4 0x141739640
namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_pushBack

// @f4 0x1417396a0
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_pushBack

// @f4 0x141739700
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_reserve

// @f4 0x141739760
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_reserveExactly {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkReferencedObject_hkContainerHeapAllocator_reserveExactly(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_reserveExactly

// @f4 0x1417397b0
namespace ns_hkRefPtr_hknpRagdoll_setAndDontIncrementRefCount {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_hknpRagdoll_setAndDontIncrementRefCount(PackedRefObject* newObject);
};

// Points at newObject, first dropping one reference on the old object (deleting it on the last).
void PackedRefPointer::hkRefPtr_hknpRagdoll_setAndDontIncrementRefCount(PackedRefObject* newObject)
{
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject != newObject && oldObject->ownerCount)
    {
        long* word = reinterpret_cast<long*>(&oldObject->refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            oldObject->DeleteThis();
    }
    object = newObject;
}
}   // namespace ns_hkRefPtr_hknpRagdoll_setAndDontIncrementRefCount

// @f4 0x141739820
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_swap {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_hkReferencedObject_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_swap

// @f4 0x141739850
namespace ns_hkRefPtr_hkLocalFrame_val {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t hkRefPtr_hkLocalFrame_val(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkRefPtr_hkLocalFrame_val

// @f4 0x141739860
namespace ns_hkRefPtr_hknpRagdollData_val {
__int64 hkRefPtr_hknpRagdollData_val(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hknpRagdollData_val
