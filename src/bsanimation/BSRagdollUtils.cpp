// Functions of bsanimation/BSRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/hkbRagdollInterface.h"
#include "types/hkQsTransformf.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hknpRagdollData.h"
#include "types/hkbnpSerializedRagdollInterface.h"
#include "enums/BSContainer.h"
#include "types/ScrapHeap.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"
#include "BSTScrapHashMap.h"

// @f4 0x141734a60  bsanimation/BSRagdollUtils.cpp:26
namespace ns_hkbnpSerializedRagdollInterfaceClass_ctor {
class hkbnpSerializedRagdollInterfaceClass;
void hkClass_ctor(void*, const char*, int, int, __int64, int, __int64, int, __int64, int, __int64, __int64, int, int);

void* hkbnpSerializedRagdollInterfaceClass_ctor(hkbnpSerializedRagdollInterfaceClass* apArg1)
{
    hkClass_ctor(apArg1, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return apArg1;
}
}   // namespace ns_hkbnpSerializedRagdollInterfaceClass_ctor

// @f4 0x141734ac0  bsanimation/BSRagdollUtils.cpp:30
extern unsigned char hkbnpSerializedRagdollInterfaceClass_sInstance[];

void* hkbnpSerializedRagdollInterface_getClassType()
{
    return hkbnpSerializedRagdollInterfaceClass_sInstance;
}

// @f4 0x141734ad0  bsanimation/BSRagdollUtils.cpp:33
namespace ns_hkbnpSerializedRagdollInterface_ctor {
struct hkbnpSerializedRagdollInterface;

struct hkbnpSerializedRagdollInterface
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* pRagdollData; // +0x10
};

extern unsigned char hkbnpSerializedRagdollInterface_vftable[];

hkbnpSerializedRagdollInterface* hkbnpSerializedRagdollInterface_ctor(hkbnpSerializedRagdollInterface* apArg1, hknpRagdollData* apRagdollData)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->pRagdollData = apRagdollData;
    apArg1->m0 = hkbnpSerializedRagdollInterface_vftable;
    return apArg1;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_ctor

// @f4 0x141734af0  bsanimation/BSRagdollUtils.cpp:36
// A predicate with no reason to refuse.
// src: PC_PDB_2019 0x141734af0
extern "C" bool hkbnpSerializedRagdollInterface_isInWorld()
{
    return false;
}

// @f4 0x141734b00  bsanimation/BSRagdollUtils.cpp:37
namespace ns_hkbnpSerializedRagdollInterface_clone {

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

// @f4 0x141734b10  bsanimation/BSRagdollUtils.cpp:38
// src: PC_PDB_2019 0x141734b10
extern "C" void hkbnpSerializedRagdollInterface_scaleBy()
{
}

// @f4 0x141734b20  bsanimation/BSRagdollUtils.cpp:39
int hkbnpSerializedRagdollInterface_getRigidBodyOfBone()
{
    return 0;
}

// @f4 0x141734b30  bsanimation/BSRagdollUtils.cpp:40
// Returns a null result for this interface slot.
int hkbnpSerializedRagdollInterface_getConstraintOfBone()
{
    return 0;
}

// @f4 0x141734b40  bsanimation/BSRagdollUtils.cpp:41
// src: PC_PDB_2019 0x141734b40
class hkbBaseObject {
public:
    virtual void hkbnpSerializedRagdollInterface_updateConstraints();
};

void hkbBaseObject::hkbnpSerializedRagdollInterface_updateConstraints() {}

// @f4 0x141734c70  bsanimation/BSRagdollUtils.cpp:43
namespace ns_hkbnpSerializedRagdollInterface_setSkeleton {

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

// @f4 0x141734c80  bsanimation/BSRagdollUtils.cpp:44
namespace ns_hkbnpSerializedRagdollInterface_getPoseWorldSpace {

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

// @f4 0x141734c90  bsanimation/BSRagdollUtils.cpp:45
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

// @f4 0x141734ca0  bsanimation/BSRagdollUtils.cpp:46
namespace ns_hkbnpSerializedRagdollInterface_addToWorld {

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

// @f4 0x141734cb0  bsanimation/BSRagdollUtils.cpp:47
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

// @f4 0x141734cc0  bsanimation/BSRagdollUtils.cpp:48



void hkbnpSerializedRagdollInterface::setRigidBodyDisabled(hkReferencedObject*, bool)
{
}

// @f4 0x141734cd0  bsanimation/BSRagdollUtils.cpp:49
// src: PC_PDB_2019 0x141734cd0
extern "C" bool hkbnpSerializedRagdollInterface_isRigidBodyDisabled()
{
    return false;
}

// @f4 0x141734ce0  bsanimation/BSRagdollUtils.cpp:50
namespace ns_hkbnpSerializedRagdollInterface_addRagdollToWorld {
struct hkbPhysicsInterface;

struct hkbPhysicsInterface
{
    int m0; // +0x0
};


hkbPhysicsInterface* hkbnpSerializedRagdollInterface_addRagdollToWorld(void* apArg1, hkbPhysicsInterface* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_addRagdollToWorld

// @f4 0x141734cf0  bsanimation/BSRagdollUtils.cpp:51
// src: PC_PDB_2019 0x141734cf0
extern "C" void hkbnpSerializedRagdollInterface_setDisabledRigidBodiesSize()
{
}

// @f4 0x141734d00  bsanimation/BSRagdollUtils.cpp:52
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

// @f4 0x141734d10  bsanimation/BSRagdollUtils.cpp:53
// A predicate that has no reason to answer true.
// src: PC_PDB_2019 0x141734d10
extern "C" bool hkbnpSerializedRagdollInterface_isBoneDisabled()
{
    return false;
}

// @f4 0x141734d20  bsanimation/BSRagdollUtils.cpp:54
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

// @f4 0x141734d30  bsanimation/BSRagdollUtils.cpp:57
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

// @f4 0x141734ee0  bsanimation/BSRagdollUtils.cpp:61
namespace ns_hkbnpRagdollSkeletonRemapData_getClassType {
extern unsigned char hkbnpRagdollSkeletonRemapDataClass_sInstance[];

void* hkbnpRagdollSkeletonRemapData_getClassType()
{
    return hkbnpRagdollSkeletonRemapDataClass_sInstance;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_getClassType

// @f4 0x141734ef0  bsanimation/BSRagdollUtils.cpp:74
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

// @f4 0x141734f50  bsanimation/BSRagdollUtils.cpp:81
namespace ns_hkbnpRagdollScaledSkeleton_ctor {
// src: PC_PDB_2019 0x141734f50 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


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

// @f4 0x141734f70  bsanimation/BSRagdollUtils.cpp:78
namespace ns_hkbnpRagdollScaledSkeleton_getClassType {
extern unsigned char hkbnpRagdollScaledSkeletonClass_sInstance[];

void* hkbnpRagdollScaledSkeleton_getClassType()
{
    return hkbnpRagdollScaledSkeletonClass_sInstance;
}
}   // namespace ns_hkbnpRagdollScaledSkeleton_getClassType

// @f4 0x141734f80  bsanimation/BSRagdollUtils.cpp:86
namespace ns_BSRagdollUtils_GetNPRagdollInterface {
extern uint8_t hkbnpSerializedRagdollInterfaceClass_sInstance;

struct hkbRagdollInterface
{
    virtual void unk00();
    virtual void unk08();
    virtual void* getClassType();
};

hkbRagdollInterface* BSRagdollUtils_GetNPRagdollInterface(hkbRagdollInterface* apRagdollInterface)
{
    if (apRagdollInterface != 0)
    {
        if (apRagdollInterface->getClassType() == &hkbnpSerializedRagdollInterfaceClass_sInstance)
            return 0;
    }
    return apRagdollInterface;
}
}   // namespace ns_BSRagdollUtils_GetNPRagdollInterface

// @f4 0x141734fd0  bsanimation/BSRagdollUtils.cpp:66
namespace ns_BSRagdollUtils_lambda_8ecb477d_operator_call {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aResult, unsigned int aData, unsigned int aSeed);

// BSTScatterTableKernel<...>::SetAt  // src: PDB 1.10.155
extern "C" char BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(void* aTable, void* aEntries, unsigned int aHash,
                              const short* aOldBone, const short* aNewBone,
                              const void* aFunctor);

// BSTScatterTableBase<...>::Rehash  // src: PDB 1.10.155
extern "C" void BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator(void* aTable);

struct ScatterTable  // src: PDB 1.10.155
{
    char reserved[0x20];
    void* pTable;
};

struct RagdollSkeletonRemapData  // src: PDB 1.10.155
{
    char reserved[0x18];
    ScatterTable table;
};


// <lambda_8ecb477d8725a578874f83be5429c01e>::operator()  // src: PC_PDB_2019 0x141734fd0
int BSRagdollUtils_lambda_8ecb477d_operator_call(RagdollSkeletonRemapData** aOwner, unsigned short aOldBoneIdx, short aNewBoneIdx)
{
    ScatterTable* table = (ScatterTable*)((char*)*aOwner + 0x18);
    unsigned int crc;
    BSCRC32_GenerateCRC_2(&crc, aOldBoneIdx, 0);
    unsigned int hash = crc;
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(table, table->pTable, hash,
                          (const short*)&aOldBoneIdx, (const short*)&aNewBoneIdx, &functor))
        BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator(table);
    return BSContainer::Continue;
}
}   // namespace ns_BSRagdollUtils_lambda_8ecb477d_operator_call

// @f4 0x141735080  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_short {
extern "C" uint32_t BSRagdollUtils_lambda_8ecb477d_operator_call(void* visitor, uint16_t k0, uint16_t k1);
struct BSTScatterTableEntry_short_short {
    uint16_t Key;
    uint16_t Value;
    uint32_t pad04;
    BSTScatterTableEntry_short_short* pNext;
};

struct Iter {
    BSTScatterTableEntry_short_short* cur;
    BSTScatterTableEntry_short_short* end;

    Iter(BSTScatterTableEntry_short_short* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry_short_short* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry_short_short* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141735080
void TraverseEntries(BSTScatterTableBase* table, void* aFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry_short_short* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSRagdollUtils_lambda_8ecb477d_operator_call(aFunctor, it.cur->Key, it.cur->Value);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_short

// @f4 0x141735120  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<short, short>::TableBase::KillTable(void (&)(const short&, const short&), bool);

// @f4 0x141735370  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<short, short>::TableBase::SetAtImpl(const short&, const short&, BSTDefaultScatterTable<short, short>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141735400  bscore/BSTScatterTable.h:1679
void BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(void*);
template BSTDefaultScatterTable<short, short>::BSTDefaultScatterTable(unsigned int);

// @f4 0x141735420  bscore/bsthashmap.h:455
template BSTHashMap<short, short>::BSTHashMap(unsigned int);

// @f4 0x141735440  bscore/bsthashmap.h:153
template BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScatterTable<short, short>>>::BSTHashMapBase(unsigned int);

// @f4 0x141735460  bscore/BSTScatterTable.h:1593
template BSTScatterTable<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable(unsigned int);

// @f4 0x141735480  bscore/BSTScatterTable.h:1012
template BSTScatterTableBase<BSTDefaultScatterTable<short, short>::TableTraits>::BSTScatterTableBase(unsigned int);

// @f4 0x141735630  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<short, short>::TableBase::~BSTScatterTableBase();

// @f4 0x141735740
namespace ns_hkbnpRagdollSkeletonRemapData_dtor {
struct hkbnpRagdollSkeletonRemapData;

struct hkbnpRagdollSkeletonRemapData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(void*);

void* hkbnpRagdollSkeletonRemapData_dtor(hkbnpRagdollSkeletonRemapData* apArg1)
{
    BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_dtor

// @f4 0x141735780  Havok/behavior/utilities/physics/interface/hkbRagdollInterface.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbRagdollInterface_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141735810
namespace ns_hkbRagdollInterface_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141735810
// Deleting destructor of a Havok referenced object: the destructor only walks the base
// classes (writing the base-most vtable), and the delete flag returns the block to the
// heap allocator of the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index




// The size the object was allocated with rides in the header word right under the
// reference count; 0xFFFF means "not recorded".
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_pad08;      // +0x08
    unsigned short m_memSize;    // +0x0a
};

class hkbRagdollInterface : public hkReferencedObject
{
};

void* hkbRagdollInterface_scalar_deleting_dtor(hkbRagdollInterface* self, unsigned int flags)
{
    self->hkReferencedObject::~hkReferencedObject();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkbRagdollInterface);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hkbRagdollInterface_scalar_deleting_dtor

// @f4 0x141735870
namespace ns_hkbnpRagdollScaledSkeleton_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpRagdollScaledSkeleton_scalar_deleting_dtor

// @f4 0x1417358d0
namespace ns_hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor {
struct hkbnpRagdollSkeletonRemapData;
struct Object2;
struct hkMemoryAllocator;

struct hkbnpRagdollSkeletonRemapData
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void unk0();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void* BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(void*, int);

void* hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor(hkbnpRagdollSkeletonRemapData* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(&apArg1->m18, apArg2);
    apArg1->m0 = hkBaseObject_vftable;
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2* memoryRouter = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        memoryRouter->m58->blockFree(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor

// @f4 0x141735940
namespace ns_hkbnpSerializedRagdollInterface_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_scalar_deleting_dtor

// @f4 0x1417359a0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141735a50  bscore/BSTScatterTable.h:1666
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x141735ad0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<short, short>::TableEntry* BSTDefaultScatterTable<short, short>::TableKernel::GetNewEntry(BSTDefaultScatterTable<short, short>::TableEntry*);

// @f4 0x141735b20  bscore/BSTScatterTable.h:171
template BSTDefaultScrapScatterTable<short, short>::TableEntry* BSTDefaultScrapScatterTable<short, short>::TableKernel::GetOccupied(BSTDefaultScrapScatterTable<short, short>::TableEntry*, const BSTDefaultScrapScatterTable<short, short>::TableEntry*);

// @f4 0x141735b40  bscore/BSTScatterTable.h:217
template BSTDefaultScatterTable<short, short>::TableEntry* BSTDefaultScatterTable<short, short>::TableKernel::HashToEntry(BSTDefaultScatterTable<short, short>::TableEntry*, unsigned int);

// @f4 0x141735b60  bscore/BSTScatterTable.h:701
template void BSTDefaultScatterTable<short, short>::TableKernel::InitializeTable(BSTDefaultScatterTable<short, short>::TableEntry*);

// @f4 0x141735b80  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<short, short>::TableKernel::NoOpFunctor(const short&, const short&);

// @f4 0x141735b90  bscore/BSTScatterTable.h:163
extern unsigned char BSTScatterTableKernel_deadbeef_short_BSTScatterTableHeapAllocator[];
template BSTDefaultScatterTable<short, short>::TableEntry* BSTDefaultScatterTable<short, short>::TableKernel::QTerminatorAddr();

// @f4 0x141735ba0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator {
struct BSTScatterTableDefaultKVStorage {};
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, static_cast<uint16_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* poldTable = allocator.entries;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(uinewsize);
    this->capacity = uinewsize;
    this->free = uinewsize;
    allocator.entries = newEntries;
    this->lastFree = uinewsize;
    if (newEntries) {
        for (uint32_t i = uinewsize; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (poldTable) {
        Entry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize) {
            --uioldsize;
            if (pentry->next) {
                this->SetAt(allocator.entries, HashPolicy()(pentry->key), pentry);
            }
            ++pentry;
        }
        allocator.Deallocate(poldTable);
    }
}

typedef BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x141735ba0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator

// @f4 0x141735cf0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<short, short>::TableKernel::SetAt(BSTDefaultScatterTable<short, short>::TableEntry*, unsigned int, BSTDefaultScatterTable<short, short>::TableEntry*);

// @f4 0x141735e90  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<short, short>::TableBase::SetAtImpl(const short&, const short&);

// @f4 0x142ae13d0  bsanimation/BSRagdollUtils.cpp:21
namespace ns_init_hkbnpRagdollScaledSkeletonClass_sInstance {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbnpRagdollScaledSkeletonClass_sInstance;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpRagdollScaledSkeletonClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpRagdollScaledSkeletonClass()
{
    hkClass_ctor(&hkbnpRagdollScaledSkeletonClass_sInstance, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbnpRagdollScaledSkeletonClass_sInstance

// @f4 0x142ae1430  bsanimation/BSRagdollUtils.cpp:22
struct HKClass;
struct HKClassEnum;
struct HKClassMember;

// Fills in a class description in place.
// Original: dynamic initializer for 'hkbnpRagdollSkeletonRemapDataClass::sInstance'. src: reasoned name (twin of 0x142b01ea0 RegisterHkClass_hkcdPlanarGeometryPrimitivesPlane)
extern void hkClass_ctor(HKClass* self, const char* name, const HKClass* parent, int objectSize,
                          const HKClass** interfaces, int numInterfaces,
                          const HKClassEnum* enums, int numEnums,
                          const HKClassMember* members, int numMembers,
                          const void* defaults, const HKClass* attributes,
                          int flags, int version);

// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
extern HKClass hkbnpRagdollSkeletonRemapDataClass_sInstance;

// Registers the ragdoll skeleton remap class description with the class registry.
// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
void RegisterHkClass_hkbnpRagdollSkeletonRemapDataClass()
{
    hkClass_ctor(&hkbnpRagdollSkeletonRemapDataClass_sInstance, "hkbnpRagdollSkeletonRemapDataClass", 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142ae1490  bsanimation/BSRagdollUtils.cpp:23
namespace ns_init_hkbnpSerializedRagdollInterfaceClass_sInstance {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbnpSerializedRagdollInterfaceClass_sInstance;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpSerializedRagdollInterfaceClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpSerializedRagdollInterfaceClass()
{
    hkClass_ctor(&hkbnpSerializedRagdollInterfaceClass_sInstance, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbnpSerializedRagdollInterfaceClass_sInstance
