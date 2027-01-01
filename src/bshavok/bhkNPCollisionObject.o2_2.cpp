// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "shared/AlwaysMatch.h"
#include "shared/NiBinaryStream.h"
#include "shared/ScatterTable.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "shared/NiTFlags.h"
#include "shared/RefCounted.h"
#include "types/NiStream.h"
#include "types/bhkNPCollisionObjectBase.h"
#include "enums/BSContainer.h"
#include "NiRefObject.h"

// @f4 0x141d82040  bshavok/bhkNPCollisionObject.cpp:1185
namespace ns_bhkNPCollisionObject_lambda_d0384080_helper_func_cdecl {
extern "C" void* bhkNPCollisionObject_GetBody(void* self);
extern "C" void* bhkNPCollisionObject_AccessBody(void* self);

struct Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct bhkNPCollisionObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    void* spSystem;
};

extern "C" int bhkNPCollisionObject_lambda_d0384080_helper_func_cdecl(bhkNPCollisionObject* arColObj)
{
    void* p = arColObj->spSystem;
    if (p != nullptr && *(void**)((uint8_t*)p + 0x18) != nullptr) {
        if (bhkNPCollisionObject_GetBody(arColObj) != nullptr) {
            Inner* r = static_cast<Inner*>(bhkNPCollisionObject_AccessBody(arColObj));
            r->unk88 = 0;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_bhkNPCollisionObject_lambda_d0384080_helper_func_cdecl

// @f4 0x141d820a0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_NiPointer_bhkNPCollisionObjectUnlinked {
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, const void* key, uint32_t seed);

// Returns the CRC32 of a pointer key, starting from seed.
uint32_t BSCRC32_CRC_NiPointer_bhkNPCollisionObjectUnlinked(const void* const& aData, uint32_t aInitialValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, aData, aInitialValue);
    return crc;
}
}   // namespace ns_BSCRC32_CRC_NiPointer_bhkNPCollisionObjectUnlinked

// @f4 0x141d820c0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_NiPointer_bhkNPCollisionObjectUnlinked_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_NiPointer_bhkNPCollisionObjectUnlinked_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_NiPointer_bhkNPCollisionObjectUnlinked_BSIntToType

// @f4 0x141d820e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked {
struct bhkNPCollisionObjectUnlinked {
    virtual ~bhkNPCollisionObjectUnlinked();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct NiPointer_bhkNPCollisionObjectUnlinked {
    bhkNPCollisionObjectUnlinked* m_pObject;

    __forceinline ~NiPointer_bhkNPCollisionObjectUnlinked() {
        bhkNPCollisionObjectUnlinked* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct BSTScatterTableEntry {
    NiPointer_bhkNPCollisionObjectUnlinked Item;
    BSTScatterTableEntry* pNext;

    __forceinline ~BSTScatterTableEntry() {
        pNext = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool ConditionalRemoveAt(BSTScatterTableEntry* entries, uint32_t hash, const NiPointer_bhkNPCollisionObjectUnlinked* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x141d820e0
bool ScatterTable::ConditionalRemoveAt(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer_bhkNPCollisionObjectUnlinked* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* prev = 0;
            do {
                if (pentry->Item.m_pObject == arKey->m_pObject) {
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == sentinel) {
                        if (prev) {
                            prev->pNext = sentinel;
                        }
                        pentry->~BSTScatterTableEntry();
                    } else {
                        pentry->~BSTScatterTableEntry();
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry), pfree, sizeof(BSTScatterTableEntry));
                        pfree->pNext = 0;
                    }
                    ++freeCount;
                } else {
                    prev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked

// @f4 0x141d82270  bshavok/bhkPhysicsSystem.h:124
namespace ns_bhkPhysicsSystem_ForEachBody_lambda_d0384080 {
// src: PC_PDB_2019 0x141d82270

class bhkNPCollisionObject;


class hknpBody {
public:
    char unk00[0x88];
    bhkNPCollisionObject* m_userData; // 0x88
};

class hknpBSWorld {
public:
    char unk00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char unk28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadCheck; // 0x690
};

class ReadScope {
    hknpThreadSafetyCheck& m_check;

public:
    ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadScope() { m_check.releaseReadAccess(); }
};


class hkArray_hknpBodyId {
public:
    hknpBodyId* m_data; // 0x20
    int m_size;         // 0x28
    int m_capacityAndFlags;
};

class hknpPhysicsSystem {
public:
    char unk00[0x18];
    hknpBSWorld* m_world; // 0x18
    hkArray_hknpBodyId m_bodyIds;
};

class bhkPhysicsSystem {
public:
    char unk00[0x18];
    hknpPhysicsSystem* spSystemInstance; // 0x18
public:
    void ForEachBody();
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& id)
    {
        if (!world)
            return 0;
        if (id.m_value == 0x7fffffff)
            return 0;
        int index = id.m_value;
        hknpBody* body;
        {
            ReadScope lock(world->m_threadCheck);
            body = &world->m_bodies[index];
        }
        return body->m_userData;
    }
    bool HasInstance() const { return spSystem && spSystem->spSystemInstance; }
    const hknpBody* GetBody() const;
    hknpBody* AccessBody();
    char unk00[0x20];
    bhkPhysicsSystem* spSystem; // 0x20
    unsigned int uiSystemBodyIdx;          // 0x28
};

struct BodyFunctor {
    void operator()(bhkNPCollisionObject* object) const
    {
        if (object && object->HasInstance())
        {
            if (object->GetBody())
                object->AccessBody()->m_userData = 0;
        }
    }
};

void bhkPhysicsSystem::ForEachBody()
{
    hknpPhysicsSystem* system = spSystemInstance;
    if (!system)
        return;
    BodyFunctor functor;
    for (int i = 0; i < system->m_bodyIds.m_size; i++)
    {
        const hknpBodyId& id = system->m_bodyIds.m_data[i];
        hknpBSWorld* pWorld = spSystemInstance->m_world;
        bhkNPCollisionObject* pcolObj = pWorld ? bhkNPCollisionObject::Getbhk(pWorld, id) : 0;
        functor(pcolObj);
    }
}
}   // namespace ns_bhkPhysicsSystem_ForEachBody_lambda_d0384080

// @f4 0x141d823f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObjectUnlinked {
struct BSTScatterTableBase;
struct Object2;
struct NiRefObject;

struct BSTScatterTableBase
{
    uint8_t pad0[0x4];
    int uiSize;
    int uiFree;
    int uiLastFree;
    uint8_t pad10[0x10];
    void* pTable;
};

struct Object2
{
    NiRefObject* m0;
    void* m8;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_KillTable_bhkNPCollisionObjectUnlinked(BSTScatterTableBase* apArg1, void* aFunctor, unsigned char abFreeMemory)
{
    Object2* pentry = (Object2*)apArg1->pTable;
    void* zero = nullptr;
    if (pentry != nullptr)
    {
        uint32_t uisize = (uint32_t)apArg1->uiSize;
        if (uisize != 0)
        {
            do
            {
                --uisize;
                if (pentry->m8 != zero)
                {
                    ((void (*)(void*, void*))aFunctor)(pentry, pentry);
                    NiRefObject* value = pentry->m0;
                    pentry->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m_uiRefCount);
                        if (refCount == 0)
                        {
                            value->DeleteThis();
                        }
                    }
                }
                pentry = (Object2*)((uint8_t*)pentry + 0x10);
            } while (uisize != 0);
        }
        if (abFreeMemory != 0)
        {
            Object2* block = (Object2*)apArg1->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
            apArg1->uiSize = 0;
            apArg1->pTable = zero;
        }
    }
    else
    {
        apArg1->uiSize = 0;
    }
    int value = apArg1->uiSize;
    apArg1->uiFree = value;
    apArg1->uiLastFree = value;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObjectUnlinked

// @f4 0x141d824c0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_bhkNPCollisionObjectBase {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 DoRead(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
    __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
    {
        const __int64 uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_bhkNPCollisionObjectBase(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->Read(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_bhkNPCollisionObjectBase

// @f4 0x141d824e0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92

// src: RTTI (class key)


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, bhkNPCollisionObjectBase>>(NiBinaryStream& os, NiTFlags<uint16_t, bhkNPCollisionObjectBase>* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, bhkNPCollisionObjectBase>);
    os.Write(pValue, uiNumEls * elementSize);
}

// @f4 0x141d82500  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_bhkNPCollisionObjectBase {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t DoRead(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Read(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// The reader's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;

    void NiStreamLoadBinary_NiTFlags_unsigned_short_bhkNPCollisionObjectBase(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void NiStream::NiStreamLoadBinary_NiTFlags_unsigned_short_bhkNPCollisionObjectBase(void* value)
{
    NiBinaryStream* s = m_pkIstr;
    s->Read(value, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_bhkNPCollisionObjectBase

// @f4 0x141d82530  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_bhkNPCollisionObjectBase {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t Write(void* apBuffer, uint32_t auiBytes)
    {
        const uint64_t uiBytes = DoWrite(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;

    void NiStreamSaveBinary_NiTFlags_unsigned_short_bhkNPCollisionObjectBase(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void NiStream::NiStreamSaveBinary_NiTFlags_unsigned_short_bhkNPCollisionObjectBase(void* value)
{
    NiBinaryStream* s = m_pkOstr;
    s->Write(value, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_bhkNPCollisionObjectBase

// @f4 0x141d82560  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject {
struct bhkNPCollisionObjectUnlinked {
    uint64_t unk00;
    volatile long m_uiRefCount;
};

struct NiPointer_bhkNPCollisionObjectUnlinked {
    bhkNPCollisionObjectUnlinked* m_pObject;
    NiPointer_bhkNPCollisionObjectUnlinked(const NiPointer_bhkNPCollisionObjectUnlinked& other) : m_pObject(other.m_pObject) {
        bhkNPCollisionObjectUnlinked* p = other.m_pObject;
        if (p) {
            _InterlockedIncrement(&p->m_uiRefCount);
        }
        m_pObject = p;
    }
};

struct BSTScatterTableEntry {
    NiPointer_bhkNPCollisionObjectUnlinked Item;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const NiPointer_bhkNPCollisionObjectUnlinked& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObjectUnlinked(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, bhkNPCollisionObjectUnlinked* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const NiPointer_bhkNPCollisionObjectUnlinked* key);
};

// src: PC_PDB_2019 0x141d82560
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const NiPointer_bhkNPCollisionObjectUnlinked* aKey) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item.m_pObject == aKey->m_pObject) {
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkNPCollisionObjectUnlinked(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Item.m_pObject, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject

// @f4 0x141d826c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject {
void BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_bhkNPCollisionObject(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkNPCollisionObject(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject

// @f4 0x141d82750  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b43810d0 {
class NiNode;

// Scene graph object; IsNode is its fifth virtual function.
class NiAVObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual NiNode* IsNode();

    uint8_t pad08[0xf8];
    struct CollisionObject* m_spCollisionObject;  // 0x100
};

// Collision object attached to a scene graph object.
struct CollisionObject
{
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();

    uint8_t pad08[0x10];
    uint16_t flags;  // 0x18
};

// Scene graph node: children array at 0x128, child count at 0x132.
class NiNode : public NiAVObject
{
public:
    uint8_t pad108[0x20];
    NiAVObject** m_kChildren_m_pBase;  // 0x128
    uint16_t m_kChildren_m_usMaxSize;      // 0x130
    uint16_t m_kChildren_m_usSize;    // 0x132
};

struct VisitContext;

// Marks every collision object with a body in the subtree (flag 0x40); stops when a visit returns 1.
int BSVisit_TraverseScenegraphNPCollision_lambda_b43810d0(NiAVObject* apAVObject, VisitContext* visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (apAVObject)
    {
        CollisionObject* pcolObj = apAVObject->m_spCollisionObject;
        if (pcolObj && pcolObj->IsbhkNPCollisionObject())
            pcolObj->flags |= 0x40;
        NiNode* pnode = apAVObject->IsNode();
        if (pnode)
        {
            uint32_t icount = pnode->m_kChildren_m_usSize;
            for (; i < icount && result != 1; ++i)
            {
                NiAVObject* child = pnode->m_kChildren_m_pBase[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_b43810d0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b43810d0

// @f4 0x141d82980
extern void* bhkNPCollisionObjectUnlinked_LinkExtraData_vftable[]; // ??_7LinkExtraData@bhkNPCollisionObjectUnlinked@@6B@
extern uint8_t BSTScatterTableKernel_deadbeef_bhkNPCollisionObjectUnlinked[];

void NiExtraData_ctor(void* object); // base constructor

#pragma pack(push, 4)
// src: RTTI (bhkNPCollisionObjectUnlinked::LinkExtraData)
struct LocalLinkExtraData
{
    LocalLinkExtraData* bhkNPCollisionObjectUnlinked_LinkExtraData_ctor(); // constructor

    void**   vtable; // 0x00
    uint8_t  unk08[0x1c];
    struct Link
    {
        void Init()
        {
            unk00 = 0;
            pTerminator = BSTScatterTableKernel_deadbeef_bhkNPCollisionObjectUnlinked;
            uiLastFree = 0;
            unk1C = 0;
        }

        uint64_t unk00; // 0x24
        uint32_t uiLastFree; // 0x2c
        void*    pTerminator; // 0x30
        uint8_t  unk14[8];
        uint64_t unk1C; // 0x40
    } link;
};
#pragma pack(pop)

LocalLinkExtraData* LocalLinkExtraData::bhkNPCollisionObjectUnlinked_LinkExtraData_ctor()
{
    NiExtraData_ctor(this);
    vtable = bhkNPCollisionObjectUnlinked_LinkExtraData_vftable;
    link.Init();
    return this;
}

// @f4 0x141d829c0  bshavok/bhkNPCollisionObject.h:154
// src: PC_PDB_2019 0x141d829c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char bhkNPCollisionObject_vftable[];

void* NiCollisionObject_ctor(void* self);

class bhkNPCollisionObject
{
public:
    bhkNPCollisionObject();

    uint8_t base00[0x18];   // NiCollisionObject (constructor 0x142971eb0)
    uint16_t m_uFlags_Flags;   // 18
    uint8_t pad1A[0x6];
    struct { uint64_t unk00; } spSystem;   // 20 NiPointer<bhkPhysicsSystem>
    unsigned int uiSystemBodyIdx;   // 28
};

bhkNPCollisionObject::bhkNPCollisionObject()
{
    NiCollisionObject_ctor(this);
    m_uFlags_Flags = 0;
    ((void**)this)[0] = bhkNPCollisionObject_vftable;
    spSystem.unk00 = 0;
    uiSystemBodyIdx = (unsigned int)0xffffffff;
}

// @f4 0x141d82a00  bshavok/bhkNPCollisionObject.h:93
namespace ns_bhkNPCollisionObjectBase_ctor {
// Reference: saved FNV base-constructor/derived-vtable/zero-word constructor pattern; reference names are not target identities.
extern const unsigned char bhkNPCollisionObjectBase_vftable[];
struct bhkNPCollisionObjectBase {const void* vtable;void* field8;void* m_pkSceneObject;unsigned short m_uFlags;void NiCollisionObject_ctor();bhkNPCollisionObjectBase* bhkNPCollisionObjectBase_ctor();};
bhkNPCollisionObjectBase* bhkNPCollisionObjectBase::bhkNPCollisionObjectBase_ctor(){NiCollisionObject_ctor();vtable=bhkNPCollisionObjectBase_vftable;m_uFlags=0;return this;}
}   // namespace ns_bhkNPCollisionObjectBase_ctor

// @f4 0x141d82a40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_bhkNPCollisionObjectUnlinked {
struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object2
{
    NiRefObject* m0;
    void* m8;
};

struct BSTScatterTableBase
{
    uint8_t pad0[0x4];
    int uiSize;
    uint8_t pad8[0x4];
    int uiLastFree;
    uint8_t pad10[0x10];
    void* pTable;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObjectUnlinked(void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_dtor_bhkNPCollisionObjectUnlinked(BSTScatterTableBase* apArg1)
{
    Object2* pTable = (Object2*)apArg1->pTable;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->uiSize;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    BSTScatterTableKernel_NoOpFunctor_bhkNPCollisionObjectUnlinked(pTable, pTable);
                    NiRefObject* value = pTable->m0;
                    pTable->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m_uiRefCount);
                        if (refCount == 0)
                        {
                            value->DeleteThis();
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->pTable = zero;
        apArg1->uiLastFree = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkNPCollisionObjectUnlinked

// @f4 0x141d82bf0
extern "C" {
    void NiCollisionObject_dtor(void* param);
}


struct RefCountedVTable {
    void* unk_0;
    void (*DeleteThis)(RefCounted* self);
};

struct bhkNPCollisionProxyObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t m_pkSceneObject;
    uint64_t unk_field_4;
    RefCounted* spCollisionObject;
};

void bhkNPCollisionProxyObject_dtor(bhkNPCollisionProxyObject* self) {
    RefCounted* rc = self->spCollisionObject;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->DeleteThis(rc);
        }
    }
    NiCollisionObject_dtor(self);
}

// @f4 0x141d82c20  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_bhkPhysicsSystem_operator_assign_bhkNPCollisionObject(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x141d82d10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObjectUnlinked {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BSTScatterTableEntry
{
	NiRefObject* Item;
	unsigned __int64 pNext;
};


BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObjectUnlinked(BSTScatterTableEntry* apThis, unsigned int auiFlags)
{
	apThis->pNext = 0;
	if (NiRefObject* p0 = apThis->Item)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkNPCollisionObjectUnlinked

// @f4 0x141d82d80
namespace ns_bhkNPCollisionObjectUnlinked_LinkExtraData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkNPCollisionObjectUnlinked_LinkExtraData_dtor(void*, int);

void* bhkNPCollisionObjectUnlinked_LinkExtraData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkNPCollisionObjectUnlinked_LinkExtraData_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkNPCollisionObjectUnlinked_LinkExtraData_scalar_deleting_dtor

// @f4 0x141d82de0
namespace ns_bhkNPCollisionObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkNPCollisionObject_dtor(void*, int);

void* bhkNPCollisionObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkNPCollisionObject_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkNPCollisionObject_scalar_deleting_dtor

// @f4 0x141d82e40
namespace ns_bhkNPCollisionObjectBase_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiCollisionObject_dtor(void*, int);

void* bhkNPCollisionObjectBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiCollisionObject_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkNPCollisionObjectBase_scalar_deleting_dtor

// @f4 0x141d82ea0
namespace ns_bhkNPCollisionObjectUnlinked_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkNPCollisionObject_dtor(void*, int);

void* bhkNPCollisionObjectUnlinked_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkNPCollisionObject_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkNPCollisionObjectUnlinked_scalar_deleting_dtor

// @f4 0x141d82f00
namespace ns_bhkNPCollisionProxyObject_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiCollisionObject_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bhkNPCollisionProxyObject_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    NiCollisionObject_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_bhkNPCollisionProxyObject_scalar_deleting_dtor

// @f4 0x141d82f90  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_bhkNPCollisionObjectUnlinked(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
