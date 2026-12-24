// Functions of bsanimation/BSRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x141734a60
namespace ns_hkbnpSerializedRagdollInterfaceClass_ctor {
void hkClass_ctor(void*, const char*, int, int, __int64, int, __int64, int, __int64, int, __int64, __int64, int, int);

void* hkbnpSerializedRagdollInterfaceClass_ctor(void* apArg1)
{
    hkClass_ctor(apArg1, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return apArg1;
}
}   // namespace ns_hkbnpSerializedRagdollInterfaceClass_ctor

// @f4 0x141734ac0
namespace ns_hkbnpSerializedRagdollInterface_getClassType {
extern unsigned char hkbnpSerializedRagdollInterfaceClass_sInstance[];

void* hkbnpSerializedRagdollInterface_getClassType()
{
    return hkbnpSerializedRagdollInterfaceClass_sInstance;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_getClassType

// @f4 0x141734ad0
namespace ns_hkbnpSerializedRagdollInterface_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char hkbnpSerializedRagdollInterface_vftable[];

Object* hkbnpSerializedRagdollInterface_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = hkbnpSerializedRagdollInterface_vftable;
    return apArg1;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_ctor

// @f4 0x141734af0
namespace ns_hkbnpSerializedRagdollInterface_isInWorld {
// A predicate with no reason to refuse.
// src: PC_PDB_2019 0x141734af0
extern "C" bool hkbnpSerializedRagdollInterface_isInWorld()
{
    return false;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_isInWorld

// @f4 0x141734b00
namespace ns_hkbnpSerializedRagdollInterface_clone {
// src: PC_PDB_2019 (hkbRagdollInterface), 16 bytes
class hkbRagdollInterface {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual hkbRagdollInterface* clone() const;
};

// A serialized interface has no live ragdoll to copy.
// src: PC_PDB_2019 0x141734b00
hkbRagdollInterface* hkbnpSerializedRagdollInterface::clone() const
{
    return NULL;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_clone

// @f4 0x141734b10
namespace ns_hkbnpSerializedRagdollInterface_scaleBy {
// src: PC_PDB_2019 0x141734b10
extern "C" void hkbnpSerializedRagdollInterface_scaleBy()
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_scaleBy

// @f4 0x141734b20
namespace ns_hkbnpSerializedRagdollInterface_getRigidBodyOfBone {
int hkbnpSerializedRagdollInterface_getRigidBodyOfBone()
{
    return 0;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_getRigidBodyOfBone

// @f4 0x141734b30
namespace ns_hkbnpSerializedRagdollInterface_getConstraintOfBone {
// Returns a null result for this interface slot.
int hkbnpSerializedRagdollInterface_getConstraintOfBone()
{
    return 0;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_getConstraintOfBone

// @f4 0x141734b40
namespace ns_hkbnpSerializedRagdollInterface_updateConstraints {
// src: PC_PDB_2019 0x141734b40
class hkbBaseObject {
public:
    virtual void hkbnpSerializedRagdollInterface_updateConstraints();
};

void hkbBaseObject::hkbnpSerializedRagdollInterface_updateConstraints() {}
}   // namespace ns_hkbnpSerializedRagdollInterface_updateConstraints

// @f4 0x141734c70
namespace ns_hkbnpSerializedRagdollInterface_setSkeleton {
class hkQsTransformf;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void setPoseWorldSpace(hkQsTransformf const* pose);
};

// src: PC_PDB_2019 0x141734c70
void hkbnpSerializedRagdollInterface::setPoseWorldSpace(hkQsTransformf const* pose)
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_setSkeleton

// @f4 0x141734c80
namespace ns_hkbnpSerializedRagdollInterface_getPoseWorldSpace {
class hkQsTransformf;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void getPoseWorldSpace(hkQsTransformf* pose) const;
};

// src: PC_PDB_2019 0x141734c80
void hkbnpSerializedRagdollInterface::getPoseWorldSpace(hkQsTransformf* pose) const
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_getPoseWorldSpace

// @f4 0x141734c90
namespace ns_hkbnpSerializedRagdollInterface_setPoseWorldSpace {
class hkbnpSerializedRagdollInterface
{
public:
    virtual void removeFromWorld() const;
};

// src: PC_PDB_2019 0x141734c90
void hkbnpSerializedRagdollInterface::removeFromWorld() const
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_setPoseWorldSpace

// @f4 0x141734ca0
namespace ns_hkbnpSerializedRagdollInterface_addToWorld {
class hkbPhysicsInterface;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void addToWorld(hkbPhysicsInterface* physics) const;
};

// src: PC_PDB_2019 0x141734ca0
void hkbnpSerializedRagdollInterface::addToWorld(hkbPhysicsInterface* physics) const
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_addToWorld

// @f4 0x141734cb0
namespace ns_hkbnpSerializedRagdollInterface_removeFromWorld {
class hkBaseObject
{
public:
    virtual void __vtable_slot_15__();
};

// src: PC_PDB_2019 0x141734cb0
void hkBaseObject::__vtable_slot_15__()
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_removeFromWorld

// @f4 0x141734cc0
namespace ns_hkbnpSerializedRagdollInterface_setRigidBodyDisabled {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
};

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface {
public:
    // src: PC_PDB_2019 0x141734cc0
    virtual void setRigidBodyDisabled(hkReferencedObject* object, bool disabled);
    void* pRagdollData;
};

void hkbnpSerializedRagdollInterface::setRigidBodyDisabled(hkReferencedObject*, bool)
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_setRigidBodyDisabled

// @f4 0x141734cd0
namespace ns_hkbnpSerializedRagdollInterface_isRigidBodyDisabled {
// src: PC_PDB_2019 0x141734cd0
extern "C" bool hkbnpSerializedRagdollInterface_isRigidBodyDisabled()
{
    return false;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_isRigidBodyDisabled

// @f4 0x141734ce0
namespace ns_hkbnpSerializedRagdollInterface_addRagdollToWorld {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkbnpSerializedRagdollInterface_addRagdollToWorld(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_addRagdollToWorld

// @f4 0x141734cf0
namespace ns_hkbnpSerializedRagdollInterface_setDisabledRigidBodiesSize {
// src: PC_PDB_2019 0x141734cf0
extern "C" void hkbnpSerializedRagdollInterface_setDisabledRigidBodiesSize()
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_setDisabledRigidBodiesSize

// @f4 0x141734d00
namespace ns_hkbnpSerializedRagdollInterface_isAnyRigidBodyDisabled {
// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual bool isAnyRigidBodyDisabled() const;
};

// A serialized interface has no live rigid bodies.
// src: PC_PDB_2019 0x141734d00
bool hkbnpSerializedRagdollInterface::isAnyRigidBodyDisabled() const
{
    return false;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_isAnyRigidBodyDisabled

// @f4 0x141734d10
namespace ns_hkbnpSerializedRagdollInterface_isBoneDisabled {
// A predicate that has no reason to answer true.
// src: PC_PDB_2019 0x141734d10
extern "C" bool hkbnpSerializedRagdollInterface_isBoneDisabled()
{
    return false;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_isBoneDisabled

// @f4 0x141734d20
namespace ns_hkbnpSerializedRagdollInterface_getDisabledRigidBodySize {
// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual int getDisabledRigidBodySize() const;
};

// A serialized interface has no live rigid bodies, so none are disabled.
// src: PC_PDB_2019 0x141734d20
int hkbnpSerializedRagdollInterface::getDisabledRigidBodySize() const
{
    return 0;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_getDisabledRigidBodySize

// @f4 0x141734d30
namespace ns_hkbnpRagdollSkeletonRemapDataClass_ctor {
// hkClass::hkClass(name, parent, objectSize, interfaces, numInterfaces,
//                  enums, numEnums, members, numMembers, defaults,
//                  attributes, flags, version)
void* hkClass_ctor(void* self, const char* className, const void* parentClass,
                    int objectSizeInBytes, const void** implementedInterfaces,
                    int numImplementedInterfaces, const void* declaredEnums,
                    int numDeclaredEnums, const void* declaredMembers,
                    int numDeclaredMembers, const void* defaults,
                    const void* attributes, unsigned int flags,
                    unsigned int describedVersion);

// addr: 0x141734d30
// src: STRING hkbnpRagdollSkeletonRemapDataClass (class reflection constructor)
void* hkbnpRagdollSkeletonRemapDataClass_ctor(void* self)
{
    hkClass_ctor(self, "hkbnpRagdollSkeletonRemapDataClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return self;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapDataClass_ctor

// @f4 0x141734ee0
namespace ns_hkbnpRagdollSkeletonRemapData_getClassType {
extern unsigned char hkbnpRagdollSkeletonRemapDataClass_sInstance[];

void* hkbnpRagdollSkeletonRemapData_getClassType()
{
    return hkbnpRagdollSkeletonRemapDataClass_sInstance;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_getClassType

// @f4 0x141734ef0
namespace ns_hkbnpRagdollScaledSkeletonClass_ctor {
// hkClass::hkClass(name, parent, objectSize, interfaces, numInterfaces,
//                  enums, numEnums, members, numMembers, defaults,
//                  attributes, flags, version)
void* hkClass_ctor(void* self, const char* className, const void* parentClass,
                    int objectSizeInBytes, const void** implementedInterfaces,
                    int numImplementedInterfaces, const void* declaredEnums,
                    int numDeclaredEnums, const void* declaredMembers,
                    int numDeclaredMembers, const void* defaults,
                    const void* attributes, unsigned int flags,
                    unsigned int describedVersion);

// addr: 0x141734ef0
// src: STRING hkbnpRagdollScaledSkeletonClass (class reflection constructor)
void* hkbnpRagdollScaledSkeletonClass_ctor(void* self)
{
    hkClass_ctor(self, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return self;
}
}   // namespace ns_hkbnpRagdollScaledSkeletonClass_ctor

// @f4 0x141734f50
namespace ns_hkbnpRagdollScaledSkeleton_ctor {
// src: PC_PDB_2019 0x141734f50 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkbnpRagdollScaledSkeleton : public hkReferencedObject
{
public:
    hkbnpRagdollScaledSkeleton(float);

    float fScale;   // 10
};

hkbnpRagdollScaledSkeleton::hkbnpRagdollScaledSkeleton(float afScale)
    : fScale(afScale)
{
}
}   // namespace ns_hkbnpRagdollScaledSkeleton_ctor

// @f4 0x141734f70
namespace ns_hkbnpRagdollScaledSkeleton_getClassType {
extern unsigned char hkbnpRagdollScaledSkeletonClass_sInstance[];

void* hkbnpRagdollScaledSkeleton_getClassType()
{
    return hkbnpRagdollScaledSkeletonClass_sInstance;
}
}   // namespace ns_hkbnpRagdollScaledSkeleton_getClassType

// @f4 0x141734f80
namespace ns_BSRagdollUtils_GetNPRagdollInterface {
extern uint8_t hkbnpSerializedRagdollInterfaceClass_sInstance;

struct QueryObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

QueryObject* BSRagdollUtils_GetNPRagdollInterface(QueryObject* object)
{
    if (object != 0)
    {
        if (object->unk10() == &hkbnpSerializedRagdollInterfaceClass_sInstance)
            return 0;
    }
    return object;
}
}   // namespace ns_BSRagdollUtils_GetNPRagdollInterface

// @f4 0x141734fd0
namespace ns_lambda_8ecb477d_operator_call {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* aResult, unsigned int aData, unsigned int aSeed);

// BSTScatterTableKernel<...>::SetAt  // src: PDB 1.10.155
extern "C" char BSTScatterTableKernel_SetAt_BSRagdollUtils(void* aTable, void* aEntries, unsigned int aHash,
                              const short* aOldBone, const short* aNewBone,
                              const void* aFunctor);

// BSTScatterTableBase<...>::Rehash  // src: PDB 1.10.155
extern "C" void BSTScatterTableBase_Rehash_BSRagdollUtils(void* aTable);

struct ScatterTable  // src: PDB 1.10.155
{
    char reserved[0x20];
    void* pEntries;
};

struct RagdollSkeletonRemapData  // src: PDB 1.10.155
{
    char reserved[0x18];
    ScatterTable table;
};

struct NoOpPreviousValueFunctor  // src: PDB 1.10.155
{
};

// <lambda_8ecb477d8725a578874f83be5429c01e>::operator()  // src: PC_PDB_2019 0x141734fd0
int lambda_8ecb477d_operator_call(RagdollSkeletonRemapData** aOwner, unsigned short aNewBoneIdx, short a3)
{
    ScatterTable* table = (ScatterTable*)((char*)*aOwner + 0x18);
    unsigned int crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&crc, aNewBoneIdx, 0);
    unsigned int hash = crc;
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSRagdollUtils(table, table->pEntries, hash,
                          (const short*)&aNewBoneIdx, (const short*)&a3, &functor))
        BSTScatterTableBase_Rehash_BSRagdollUtils(table);
    return 1;
}
}   // namespace ns_lambda_8ecb477d_operator_call
