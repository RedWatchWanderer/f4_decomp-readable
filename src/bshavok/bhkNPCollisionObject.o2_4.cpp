// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"
#include <stdint.h>
#include <new>
#include "types/bhkPhysicsSystem.h"
#include "types/NiStream.h"
#include "layout/NiBinaryStream.h"
#include "layout/NiPointer_bhkPhysicsSystem.h"
#include "layout/NiTFlags_unsigned_short_bhkNPCollisionObjectBase.h"
#include "layout/bhkNPCollisionObject.h"

// @f4 0x141d7e8b0  bshavok/bhkNPCollisionObject.cpp:156
uint64_t NiCollisionObject_CopyMembers();
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t CreateClone(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_5e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void DeleteThis() = 0;
};

void bhkNPCollisionObject_CopyMembers(layout::bhkNPCollisionObject* self, layout::bhkNPCollisionObject* apDest, uint64_t arCloneData)
{
    NiCollisionObject_CopyMembers();
    const uint16_t value291 = self->m_uFlags.Flags;
    apDest->m_uFlags.Flags = static_cast<uint16_t>(static_cast<uint32_t>(value291));
    bhkPhysicsSystem* value371 = self->spSystem.m_pObject;
    if (!(value371 == 0)) {
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value371);
        const uint64_t callResult521 = reinterpret_cast<DispatchInterface_34*>(value371)->CreateClone(arCloneData);
        bhkPhysicsSystem* value581 = apDest->spSystem.m_pObject;
        if (!(reinterpret_cast<uint64_t>(value581) == callResult521)) {
            if (!(callResult521 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult521)->value);
            }
            apDest->spSystem.m_pObject = reinterpret_cast<bhkPhysicsSystem*>(callResult521);
            if (!(value581 == 0)) {
                const uint32_t atomicValue851 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value581)->value));
                if (!(atomicValue851 != 0)) {
                    const uint64_t value911 = *reinterpret_cast<const uint64_t*>(value581);
                    reinterpret_cast<DispatchInterface_5e*>(value581)->DeleteThis();
                }
            }
        }
        const uint32_t value971 = self->uiSystemBodyIdx;
        apDest->uiSystemBodyIdx = value971;
    }
}

// @f4 0x141d7e930  bshavok/bhkNPCollisionObject.cpp:170
// The part of the writer's vtable this function uses.  src: reasoned name
struct ChunkWriter;

struct ChunkWriterVtable
{
    void* m_pUnused[0x28 / 8];
    unsigned long long (*m_pWrite)(ChunkWriter* aSelf, const void* aData, unsigned int aSize);
};

// The writer the chunks are handed to.  src: reasoned name
struct ChunkWriter
{
    ChunkWriterVtable* m_pVtable;  // +0x00
    unsigned long long m_uiAbsoluteCurrentPos; // +0x08
};

// The record that carries the writer.  src: reasoned name
struct ChunkRecord
{
    char pad0[8];
    unsigned int m_BSStreamHeader_uiVersion;   // +0x08
    char pad0C[0x38C];
    ChunkWriter* m_pkIstr;     // +0x398
};

// The chunk data being written.  src: reasoned name
struct Chunk
{
    char pad0[0x18];
    unsigned short m_uFlags;  // +0x18
    char pad1A[0x0E];
    unsigned int uiSystemBodyIdx;    // +0x28
};

void NiCollisionObject_LoadBinary(void* aChunk, ChunkRecord* aRecord);
void NiStream_ReadLinkID(ChunkRecord* aRecord);

// Writes the chunk's two blocks into the record's writer.
// src: reasoned name
void bhkNPCollisionObject_LoadBinary(Chunk* aChunk, ChunkRecord* arStream)
{
    NiCollisionObject_LoadBinary(aChunk, arStream);

    ChunkWriter* writer = arStream->m_pkIstr;
    writer->m_uiAbsoluteCurrentPos += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + 0x18, 2);

    if (arStream->m_BSStreamHeader_uiVersion < 0x78)
        NiStream_ReadLinkID(arStream);
    aChunk->m_uFlags |= 0x80;
    NiStream_ReadLinkID(arStream);

    writer = arStream->m_pkIstr;
    writer->m_uiAbsoluteCurrentPos += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + 0x28, 4);
}

// @f4 0x141d7e9d0  bshavok/bhkNPCollisionObject.cpp:191
// An object whose flags live at offset 0x108.
struct FlagValue {
    uint64_t reserved[33];   // 0x00 .. 0x107
    volatile uint64_t m_uFlags; // 0x108
};

// Reference-counted object: vtable at 0, count at 8.
struct RefObject {
    virtual void First();
    virtual void DeleteThis();
    volatile long m_uiRefCount;  // 0x08
};

// First argument: owns a flags object at 0x10 and a reference at 0x20.
struct FlagOwner {
    uint64_t reserved0;      // 0x00
    uint64_t reserved1;      // 0x08
    FlagValue* m_pkSceneObject;    // 0x10
    uint64_t reserved2;      // 0x18
    RefObject* spSystem;       // 0x20
};

// Second argument: has a 32-bit count at offset 8.
struct Counted {
    uint64_t reserved0;      // 0x00
    uint32_t m_BSStreamHeader_uiVersion;          // 0x08
};

void NiCollisionObject_LinkObject(void* obj);
RefObject* NiStream_GetObjectFromLinkID(void* obj);

// Refreshes the owner: updates its flags object (clears bit 4, sets bits 1 and 2), then replaces its held reference
// with the one looked up from the counted object.
void bhkNPCollisionObject_LinkObject(FlagOwner* owner, Counted* counted) {
    NiCollisionObject_LinkObject(owner);

    FlagValue* apObject = owner->m_pkSceneObject;
    if (apObject) {
        uint64_t flags = apObject->m_uFlags;
        apObject->m_uFlags = (flags & ~0x10ull) | 6ull;
    }

    if (counted->m_BSStreamHeader_uiVersion < 0x78u) {
        NiStream_GetObjectFromLinkID(counted);
    }
    RefObject* newValue = NiStream_GetObjectFromLinkID(counted);

    RefObject* oldValue = owner->spSystem;
    if (oldValue != newValue) {
        if (newValue) {
            _InterlockedIncrement(&newValue->m_uiRefCount);
        }
        owner->spSystem = newValue;
        if (oldValue) {
            long remaining = _InterlockedDecrement(&oldValue->m_uiRefCount);
            if (remaining == 0) {
                oldValue->DeleteThis();
            }
        }
    }
}

// @f4 0x141d7ea60  bshavok/bhkNPCollisionObject.cpp:229
struct Event;
struct EventTarget;

struct EventDispatch {
    void (*otherMethods[29])();
    void (*onEvent)(EventTarget*, const Event*);
};

struct EventTarget {
    const EventDispatch* dispatch;
};

struct EventForwarder {
    const void* dispatch;
    void* context;
    EventTarget* m_pkSceneObject;
    void* handlerState;
    EventTarget* spSystem;

    bool NiCollisionObject_RegisterStreamables(const Event*);
    void bhkNPCollisionObject_RegisterStreamables(const Event*);
};

void EventForwarder::bhkNPCollisionObject_RegisterStreamables(const Event* arStream)
{
    if (NiCollisionObject_RegisterStreamables(arStream)) {
        EventTarget* target = spSystem;
        if (target) {
            target->dispatch->onEvent(target, arStream);
        }
    }
}

// @f4 0x141d7eaa0  bshavok/bhkNPCollisionObject.cpp:238
uint64_t NiCollisionObject_SaveBinary();
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void SaveLinkID(uint64_t) = 0;
};
class DispatchInterface_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t bhkNPCollisionObject_SaveBinary(layout::bhkNPCollisionObject* self, NiStream* arStream)
{
    NiCollisionObject_SaveBinary();
    layout::NiBinaryStream* value2 = reinterpret_cast<layout::NiBinaryStream*>(arStream->m_pkOstr);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_31*>(value2)->Invoke(reinterpret_cast<uint64_t>(&self->m_uFlags), 2);
    value2->m_uiAbsoluteCurrentPos = (value2->m_uiAbsoluteCurrentPos + callResult2);
    bhkPhysicsSystem* value7 = self->spSystem.m_pObject;
    reinterpret_cast<DispatchInterface_42*>(arStream)->SaveLinkID(reinterpret_cast<uint64_t>(value7));
    layout::NiBinaryStream* value9 = reinterpret_cast<layout::NiBinaryStream*>(arStream->m_pkOstr);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_5c*>(value9)->Invoke(reinterpret_cast<uint64_t>(self) + 0x28, 4);
    value9->m_uiAbsoluteCurrentPos = (value9->m_uiAbsoluteCurrentPos + callResult4);
    return callResult4;
}

// @f4 0x141d7eb20  bshavok/bhkNPCollisionObject.cpp:137
namespace ns_bhkNPCollisionObject_CreateObject {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();

class bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObjectBase() : flags(0) {}
    virtual ~bhkNPCollisionObjectBase() {}

    uint8_t unknown08[0x10];
    uint16_t flags;
};

// Reference-counted pointer to the physics system the body lives in.
struct bhkPhysicsSystemPtr {
    bhkPhysicsSystemPtr() : system(0) {}
    void* system;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObject() : bodyId(0xffffffff) {}
    virtual ~bhkNPCollisionObject() {}

    bhkPhysicsSystemPtr physicsSystem;
    uint32_t bodyId;
};

void NiCollisionObject_ctor(bhkNPCollisionObject* object) throw();

// Switches the per-thread memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI bhkNPCollisionObject (NiRTTI CreateObject: allocates and default-constructs one under memory context 0x41)
bhkNPCollisionObject* bhkNPCollisionObject_CreateObject()
{
    ScopedMemoryContext context(0x41);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, false);
    if (memory) {
        NiCollisionObject_ctor(static_cast<bhkNPCollisionObject*>(memory));
        return new (memory) bhkNPCollisionObject;
    }
    return 0;
}
}   // namespace ns_bhkNPCollisionObject_CreateObject

// @f4 0x141d7ef70  bshavok/bhkNPCollisionObject.cpp:1162
namespace ns_bhkNPCollisionObject_ForceNoSync {
struct ForceNoSyncArgs
{
    float fTime;
    void* pCamera;
    void* unk10;
    unsigned int FadeNodeDepth;
};

class bhkNPCollisionObject
{
public:
    virtual void unk000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk018();
    virtual void unk020();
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
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData(ForceNoSyncArgs* args);

    void ForceNoSync();

    unsigned long long unk08;
    unsigned long long m_pkSceneObject;
    unsigned short m_uFlags;
};

// src: PC_PDB_2019 0x141d7ef70
void bhkNPCollisionObject::ForceNoSync()
{
    m_uFlags |= 0xc0;
    ForceNoSyncArgs ud = { 0.0f, 0, 0, 0 };
    UpdateWorldData(&ud);
    m_uFlags &= 0xffbf;
    bool synced = (m_uFlags >> 11) & 1;
    unsigned short* p = &m_uFlags;
    if (synced)
        *p |= 0x80;
    else
        *p &= 0xff7f;
}
}   // namespace ns_bhkNPCollisionObject_ForceNoSync

// @f4 0x141d7eff0  bshavok/bhkNPCollisionObject.cpp:29
namespace ns_bhkNPCollisionObject_ctor_uint {
struct bhkNPCollisionObject;

struct bhkNPCollisionObject
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned short m_uFlags; // +0x18
    uint8_t pad1a[0x6];
    bhkPhysicsSystem* spSystem; // +0x20
    int uiSystemBodyIdx; // +0x28
};



extern unsigned char bhkNPCollisionObject_vftable[];
void NiCollisionObject_ctor(void*, int, void*);

void* bhkNPCollisionObject_ctor(bhkNPCollisionObject* apArg1, unsigned int auiSystemBodyIdx, bhkPhysicsSystem* arSystem)
{
    NiCollisionObject_ctor(apArg1, auiSystemBodyIdx, arSystem);
    apArg1->m_uFlags = 0;
    apArg1->m0 = bhkNPCollisionObject_vftable;
    (&apArg1->spSystem)[0] = arSystem;
    if (arSystem != 0)
    {
        _InterlockedIncrement((long*)&arSystem->m_uiRefCount);
    }
    (&apArg1->uiSystemBodyIdx)[0] = auiSystemBodyIdx;
    apArg1->m_uFlags &= 0xffbf;
    apArg1->m_uFlags |= 0x80;
    return apArg1;
}
}   // namespace ns_bhkNPCollisionObject_ctor_uint
