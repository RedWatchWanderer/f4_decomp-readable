// Functions of shared/events/BGSMiscEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407e71d0
namespace ns_BGSChangeLocationEvent_ctor {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint64_t);

uint32_t * BGSChangeLocationEvent_ctor(uint32_t * __restrict argument1,int64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint32_t handleStorage [2];

  *argument1 = 0;
  if ((argument2 == 0) || ((*(uint32_t *)(argument2 + 0x28) & 0x3ff) != 0)) {
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((uint64_t)(handleStorage));
  } else {
    handleStorage[0] = BSUntypedPointerHandle_21_5_hNull;
  }
  *argument1 = handleStorage[0];
  *(uint64_t *)((uint8_t *)argument1 + 8) = argument3;
  *(uint64_t *)(&argument1[4]) = argument4;
  return (uint32_t *)((uint64_t)argument1);
}
}   // namespace ns_BGSChangeLocationEvent_ctor

// @f4 0x1407e7240
namespace ns_BGSClearLocationEvent_ctor {
void* BGSClearLocationEvent_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BGSClearLocationEvent_ctor

// @f4 0x1407e7250
namespace ns_BGSScriptEvent_ctor {
struct Reference_1407e6380;

struct Reference_1407e7250
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference_1407e6380*);

struct HandleInfo
{
    void* unk00;
    void* unk08;
    uint32_t first;
    uint32_t second;
    uint32_t unk18;
    uint32_t unk1c;
};

HandleInfo* BGSScriptEvent_ctor(HandleInfo* out, void* firstObject,
                                    void* secondObject, Reference_1407e7250* firstReference,
                                    Reference_1407e7250* secondReference,
                                    uint32_t firstValue, uint32_t secondValue)
{
    out->first = 0;
    out->second = 0;
    (&out->unk00)[0] = firstObject;
    out->unk08 = secondObject;

    uint32_t handle;
    if (firstReference && (firstReference->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)firstReference);
        handle = resolved;
    }
    out->first = handle;

    if (secondReference && (secondReference->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)secondReference);
        handle = resolved;
    }
    out->second = handle;
    out->unk18 = firstValue;
    out->unk1c = secondValue;
    return out;
}
}   // namespace ns_BGSScriptEvent_ctor

// @f4 0x1407e72e0
namespace ns_BGSDialogueEvent_ctor {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BGSDialogueEvent here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// BGSDialogueEvent_ctor: initialise a descriptor that carries a pointer and a pair of
// thread-owner/count values.  A source that has no index yet is resolved through
// the engine helper; otherwise the global default value is used.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct IndexSource {
    uint8_t     reserved[0x28];  // +0x00
    uint32_t    flags;           // +0x28
};

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, IndexSource* source);

struct Descriptor {
    void*       object;   // +0x00
    PairOfUInt32  ids;      // +0x08
};

Descriptor* BGSDialogueEvent_ctor(Descriptor* self, void* object, IndexSource* firstSource, IndexSource* secondSource)
{
    memset(&self->ids, 0, sizeof(PairOfUInt32));
    self->object = object;

    uint32_t firstId;
    if (firstSource && !(firstSource->flags & 0x3ff))
        firstId = BSUntypedPointerHandle_21_5_hNull;
    else {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, firstSource);
        firstId = resolved;
    }
    self->ids.first = firstId;

    uint32_t secondId;
    if (secondSource && !(secondSource->flags & 0x3ff))
        secondId = BSUntypedPointerHandle_21_5_hNull;
    else {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, secondSource);
        secondId = resolved;
    }
    self->ids.second = secondId;

    return self;
}
}   // namespace ns_BGSDialogueEvent_ctor

// @f4 0x1407e7380
namespace ns_BGSHelloEvent_ctor {
class BGSLocation;
class HandleManager;

template <int N, int M>
class BSUntypedPointerHandle
{
public:
    unsigned int m_handle;                  // +0x00
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class HandleManagerType>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apRef);
};

extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

class BGSHelloEvent
{
public:
    BGSHelloEvent(BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2);

    BGSLocation* pLocation;                 // +0x00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor1; // +0x08
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor2; // +0x0c
};

// src: PC_PDB_2019 0x1407e7380
BGSHelloEvent::BGSHelloEvent(BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2)
    : hActor1()
    , hActor2()
{
    pLocation = apLocation;

    unsigned int h1;
    if (apRef1 && (apRef1->m_uiRefCount & 0x3FF) == 0)
        h1 = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > created =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef1);
        h1 = created.m_handle;
    }
    hActor1.m_handle = h1;

    unsigned int h2;
    if (apRef2 && (apRef2->m_uiRefCount & 0x3FF) == 0)
        h2 = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > created =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef2);
        h2 = created.m_handle;
    }
    hActor2.m_handle = h2;
}
}   // namespace ns_BGSHelloEvent_ctor

// @f4 0x1407e7420
namespace ns_BGSFavorEvent_ctor {
// A reference whose low ten count bits say how many holders it has.
struct CountedReference {
    uint32_t GetRefCount() const throw() { return countAndFlags & 0x3FF; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t countAndFlags;
};

// A handle to a reference; zero-initialised until one is assigned.
struct ReferenceHandle {
    ReferenceHandle() throw() : value(0) {}

    uint32_t value;
};

ReferenceHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(CountedReference* reference) throw();

// The handle that refers to nothing.
extern ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

// The handle for a reference: nothing for one that no longer has holders, otherwise the one the engine makes.
inline ReferenceHandle GetHandle(CountedReference* reference) throw()
{
    if (reference && reference->GetRefCount() == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(reference);
}

// An object together with a handle to a reference.
struct ObjectAndReference {
    ObjectAndReference(void* object, CountedReference* reference) throw();

    void* object;
    ReferenceHandle handle;
};

ObjectAndReference::ObjectAndReference(void* object, CountedReference* reference) throw()
{
    this->object = object;
    handle = GetHandle(reference);
}
}   // namespace ns_BGSFavorEvent_ctor

// @f4 0x1407e7480
namespace ns_BGSAddToPlayerInventoryEvent_ctor {
class TESForm
{
public:
    uint8_t unk00[0x28];
    uint32_t iFormFlags;  // 0x28
};

class TESObjectREFR : public TESForm
{
};

class BGSLocation;

enum AQUIRE_TYPE
{
    AQUIRE_TYPE_NONE = 0
};

class ObjectHandle
{
public:
    ObjectHandle() : iBits(0) {}
    ObjectHandle(const ObjectHandle& aRhs) : iBits(aRhs.iBits) {}
    ObjectHandle& operator=(const ObjectHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }

    uint32_t iBits;
};

extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;  // the invalid (null) handle

ObjectHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apObject);  // CreateHandle

// Objects with no reference handle bits get the null handle without asking the manager.
inline ObjectHandle GetObjectHandle(TESObjectREFR* apObject)
{
    if (apObject && !(apObject->iFormFlags & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apObject);
}

class BGSAddToPlayerInventoryEvent
{
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation, TESObjectREFR* apContainer,
                                 TESForm* apBaseObject, AQUIRE_TYPE aeAquireType, unsigned int auiVal);

    ObjectHandle hOwnerRef;      // 0x00
    ObjectHandle hContainerRef;  // 0x04
    BGSLocation* pLocation;      // 0x08
    TESForm* pItemBase;          // 0x10
    AQUIRE_TYPE eAquiretype;     // 0x18
    unsigned int uiItemValue;    // 0x1C
};

// src: PC_PDB_2019 0x1407e7480
BGSAddToPlayerInventoryEvent::BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation,
                                                           TESObjectREFR* apContainer, TESForm* apBaseObject,
                                                           AQUIRE_TYPE aeAquireType, unsigned int auiVal)
    : pLocation(apLocation)
{
    hOwnerRef = GetObjectHandle(apOwner);
    hContainerRef = GetObjectHandle(apContainer);
    pItemBase = apBaseObject;
    eAquiretype = aeAquireType;
    uiItemValue = auiVal;
}
}   // namespace ns_BGSAddToPlayerInventoryEvent_ctor

// @f4 0x1407e7520
namespace ns_BGSRemoveFromPlayerEvent_ctor {
struct Reference_1407e6380;

struct Reference_1407e7520;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7520
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

struct HandleRecord
{
    uint32_t first;
    uint32_t second;
    void* context;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

HandleRecord* BGSRemoveFromPlayerEvent_ctor(HandleRecord* out,
                                      Reference_1407e7520* first,
                                      Reference_1407e7520* second,
                                      void* context,
                                      uint64_t unk10,
                                      uint32_t unk18,
                                      uint32_t unk1c)
{
    out->first = 0;
    out->second = 0;
    (&out->context)[0] = context;

    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;

    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;

    out->unk10 = unk10;
    out->unk18 = unk18;
    out->unk1c = unk1c;

    return out;
}
}   // namespace ns_BGSRemoveFromPlayerEvent_ctor

// @f4 0x1407e75c0
namespace ns_BGSCraftItemEvent_ctor {
struct Object {
    char pad00[0x28];
    unsigned int flags;        // 0x28
};

struct Result {
    int value;                 // 0x00
    void* fields[2];           // 0x08, 0x10
};

extern int BSUntypedPointerHandle_21_5_hNull;

extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(int* out, Object* object);

Result* BGSCraftItemEvent_ctor(Result* result, Object* object, void* arg3, void* arg4)
{
    int value;
    result->value = 0;
    if (object != nullptr && (object->flags & 0x3ff) == 0) {
        value = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value, object);
    }
    result->value = value;
    result->fields[0] = arg3;
    result->fields[1] = arg4;
    return result;
}
}   // namespace ns_BGSCraftItemEvent_ctor

// @f4 0x1407e7630
namespace ns_BGSPickLockEvent_ctor {
struct Reference_1407e6380;

struct Reference_1407e7630;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7630
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

struct HandlePair
{
    uint32_t first;
    uint32_t second;
    uint32_t flag;
};

HandlePair* BGSPickLockEvent_ctor(HandlePair* out, Reference_1407e7630* first,
                                    Reference_1407e7630* second, uint8_t flag)
{
    uint64_t zero = 0;
    *(uint64_t*)out = zero;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    (&out->second)[0] = handle;
    out->flag = flag != 0 ? 1 : 0;
    return out;
}
}   // namespace ns_BGSPickLockEvent_ctor

// @f4 0x1407e76d0
namespace ns_BGSInfectionEvent_ctor {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    void* unknown008;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint32_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* result);

Object* BGSInfectionEvent_ctor(Object* object, const Source* source, void* value)
{
    object->unknown000 = 0;
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&field);
    object->unknown000 = field;
    object->unknown008 = value;
    return object;
}
}   // namespace ns_BGSInfectionEvent_ctor

// @f4 0x1407e7730
namespace ns_BGSCureEvent_ctor {
void* BGSCureEvent_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BGSCureEvent_ctor

// @f4 0x1407e7740
namespace ns_BGSNewVoicePowerEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the null handle

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* ref);   // gets/creates the reference's handle

// The handle for a reference: the null handle for an unreferenced object.
inline uint32_t GetHandle(TESObjectREFR* ref)
{
    if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    uint32_t handle;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
    return handle;
}

// A reference handle paired with a data pointer.
class RefHandlePair_BGSNewVoicePowerEvent_ctor
{
public:
    RefHandlePair_BGSNewVoicePowerEvent_ctor(TESObjectREFR* ref, void* data);

    uint32_t handle;    // 0x00
    void* data;         // 0x08
};

RefHandlePair_BGSNewVoicePowerEvent_ctor::RefHandlePair_BGSNewVoicePowerEvent_ctor(TESObjectREFR* ref, void* data) : handle(0)
{
    handle = GetHandle(ref);
    this->data = data;
}
}   // namespace ns_BGSNewVoicePowerEvent_ctor

// @f4 0x1407e77a0
namespace ns_BGSDiscoverDeadBodyEvent_ctor {
// The input object.
struct Input
{
    unsigned char pad28[0x28];
    uint32_t flags;           // 0x28
};

// The result written to the caller.
struct Result
{
    int32_t field0;           // 0x00
    int32_t field4;           // 0x04
    void* field8;             // 0x08
};

// The lookup output.
struct Temp
{
    int32_t value;            // 0x00
};

extern "C" int32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Temp* temp, Input* input);

// Resolves the two inputs into the result.
extern "C" Result* BGSDiscoverDeadBodyEvent_ctor(Result* out, Input* first, Input* second, void* extra)
{
    out->field0 = 0;
    out->field4 = 0;

    int32_t value0;
    if (first != 0 && (first->flags & 0x3ff) == 0)
    {
        value0 = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        Temp temp;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&temp, first);
        value0 = temp.value;
    }
    out->field0 = value0;

    int32_t value1;
    if (second != 0 && (second->flags & 0x3ff) == 0)
    {
        value1 = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        Temp temp;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&temp, second);
        value1 = temp.value;
    }
    out->field4 = value1;
    out->field8 = extra;
    return out;
}
}   // namespace ns_BGSDiscoverDeadBodyEvent_ctor

// @f4 0x1407e7830
namespace ns_BGSIncreaseLevelEvent_ctor {
struct Self {
    int value;
};

// src: reasoned — stores a dword and returns the object
Self* BGSIncreaseLevelEvent_ctor(Self* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace ns_BGSIncreaseLevelEvent_ctor

// @f4 0x1407e7840
namespace ns_BGSRelationshipChangeRankEvent_ctor {
class TESObjectREFR
{
public:
    uint32_t GetRefCount() const { return refCountAndFlags & 0x3ff; }

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* handleVtable;
    uint32_t refCountAndFlags;
};

struct ObjectRefHandle
{
    uint32_t handle;
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

ObjectRefHandle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle* handle, TESObjectREFR* ref);

inline ObjectRefHandle GetHandle(TESObjectREFR* ref)
{
    if (ref && ref->GetRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    ObjectRefHandle handle;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
    return handle;
}

struct HandlePair
{
    ObjectRefHandle first;
    ObjectRefHandle second;
    uint32_t unk08;
    uint32_t unk0C;

    HandlePair* BGSRelationshipChangeRankEvent_ctor(TESObjectREFR* a, TESObjectREFR* b, uint32_t value08, uint32_t value0C);
};

HandlePair* HandlePair::BGSRelationshipChangeRankEvent_ctor(TESObjectREFR* a, TESObjectREFR* b, uint32_t value08, uint32_t value0C)
{
    first.handle = 0;
    second.handle = 0;
    first = GetHandle(a);
    second = GetHandle(b);
    unk08 = value08;
    unk0C = value0C;
    return this;
}
}   // namespace ns_BGSRelationshipChangeRankEvent_ctor

// @f4 0x1407e78d0
namespace ns_BGSIntimidateNPCEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e78d0 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls {
public:
    uint32_t f00;          // +0x00

    Cls* BGSIntimidateNPCEvent_ctor(P2_1407e78d0* p2);
};

extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*);

Cls* Cls::BGSIntimidateNPCEvent_ctor(P2_1407e78d0* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = BSUntypedPointerHandle_21_5_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out);
    f00 = out;
    return this;
}
}   // namespace ns_BGSIntimidateNPCEvent_ctor

// @f4 0x1407e7920
namespace ns_BGSBribeNPCEvent_ctor {
// A reference handle and the mask that goes with it.  src: reasoned name
struct RefHandlePair {
    uint32_t handle;                 // 0x00
    volatile uint32_t mask;          // 0x04
};

// The part of a handle-bearing object this helper inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" int BSUntypedPointerHandle_21_5_hNull;

// Resolves the object's handle, creating one when it does not have it yet.
// src: reasoned name (BSHandleRefObject handle helper)
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Fills the handle/mask pair for the object.  src: reasoned name
RefHandlePair* BGSBribeNPCEvent_ctor(RefHandlePair* result, HandleRefObject* object, uint32_t mask)
{
    result->handle = 0;

    if (object && (object->handleBits & 0x3ff) == 0) {
        result->handle = BSUntypedPointerHandle_21_5_hNull;
    } else {
        uint32_t handle;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, object);
        result->handle = handle;
    }

    result->mask = mask;
    return result;
}
}   // namespace ns_BGSBribeNPCEvent_ctor

// @f4 0x1407e7990
namespace ns_BGSFlatterNPCEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e7990 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls {
public:
    uint32_t f00;          // +0x00

    Cls* BGSFlatterNPCEvent_ctor(P2_1407e7990* p2);
};

extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*);

Cls* Cls::BGSFlatterNPCEvent_ctor(P2_1407e7990* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = BSUntypedPointerHandle_21_5_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out);
    f00 = out;
    return this;
}
}   // namespace ns_BGSFlatterNPCEvent_ctor

// @f4 0x1407e79e0
namespace ns_BGSPlayerGetsFavorEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// Stand-ins (Q5 flagged until include/ has the classes).
struct P2_1407e79e0 {
    char pad[0x28];        // Q4 debt
    uint32_t f28;          // +0x28
};

class Cls {
public:
    uint32_t f00;          // +0x00

    Cls* BGSPlayerGetsFavorEvent_ctor(P2_1407e79e0* p2);
};

extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*);

Cls* Cls::BGSPlayerGetsFavorEvent_ctor(P2_1407e79e0* p2)
{
    f00 = 0;
    if (p2 != 0 && (p2->f28 & 0x3ff) == 0) {
        f00 = BSUntypedPointerHandle_21_5_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out);
    f00 = out;
    return this;
}
}   // namespace ns_BGSPlayerGetsFavorEvent_ctor

// @f4 0x1407e7a30
namespace ns_BGSPayFine_ctor {
struct HandleRef {
    uint8_t unk00[0x28];
    uint32_t refCount;
};

struct ObjectHandle {
    __forceinline ObjectHandle() : value(0) {}

    uint32_t value;
};

extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;
ObjectHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(HandleRef* ref);

__forceinline ObjectHandle GetHandle(HandleRef* ref) {
    if (ref && (ref->refCount & 0x3ff) == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}

struct HandlePairData {
    __forceinline HandlePairData(HandleRef* first, HandleRef* second, void* data, uint32_t flags) {
        this->first = GetHandle(first);
        this->second = GetHandle(second);
        this->data = data;
        this->flags = flags;
    }

    ObjectHandle first;
    ObjectHandle second;
    void* data;
    uint32_t flags;
};

HandlePairData BGSPayFine_ctor(HandleRef* first, HandleRef* second, void* data, uint32_t flags) {
    return HandlePairData(first, second, data, flags);
}
}   // namespace ns_BGSPayFine_ctor

// @f4 0x1407e7ad0
namespace ns_BGSJailEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull; // the invalid handle

// src: reasoned (a reference: handle reference count in the low 10 bits of 0x28)
struct Reference
{
    uint8_t  unk00[0x28];
    uint32_t handleRefCount; // 0x28
};

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, Reference* reference); // creates the reference's handle

// src: reasoned
struct Entry
{
    Entry(Reference* reference, uint32_t kind, void* data, void* extra);

    uint32_t handle; // 0x00
    uint32_t unk04;
    void*    data;   // 0x08
    void*    extra;  // 0x10
    uint32_t kind;   // 0x18
};

// Constructor: holds a handle to the reference (invalid for a reference without handles).
Entry::Entry(Reference* reference, uint32_t k, void* d, void* e)
{
    handle = 0;
    uint32_t value;
    if (reference && !(reference->handleRefCount & 0x3FF))
    {
        value = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        uint32_t created;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&created, reference);
        value = created;
    }
    handle = value;
    kind = k;
    extra = e;
    data = d;
}
}   // namespace ns_BGSJailEvent_ctor

// @f4 0x1407e7b40
namespace ns_BGSServedTime_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

Object* BGSServedTime_ctor(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	apThis->u10 = (unsigned int)auiArg1;
	apThis->u8 = auiArg2;
	apThis->u14 = (unsigned int)auiArg4;
	apThis->u0 = auiArg3;
	return apThis;
}
}   // namespace ns_BGSServedTime_ctor

// @f4 0x1407e7b60
namespace ns_BGSEscapeJailEvent_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSEscapeJailEvent_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSEscapeJailEvent_ctor

// @f4 0x1407e7b80
namespace ns_BGSTrespassEvent_ctor {
struct Reference_1407e6380;

struct Reference_1407e7b80;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference_1407e6380*);

// A reference object; only its handle bits are read here.
struct Reference_1407e7b80
{
    uint8_t unk00[0x28];
    uint32_t handleBits;  // 0x28
};

// A pair of handles with the pointer and flag that travel with them.
struct HandlePair
{
    uint32_t first;       // 0x00
    uint32_t second;      // 0x04
    void* context;        // 0x08
    uint8_t flag;         // 0x10
};

HandlePair* BGSTrespassEvent_ctor(HandlePair* out, Reference_1407e7b80* first,
                                    Reference_1407e7b80* second, void* context, uint8_t flag)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace ns_BGSTrespassEvent_ctor

// @f4 0x1407e7c20
namespace ns_BGSCrimeGoldEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, void* obj);

struct Obj
{
    char pad[0x28];
    uint32_t flags;
};

struct Rec
{
    uint32_t idA;
    uint32_t idB;
    void* ptr;
    uint32_t d;
    uint32_t e;
};

static uint32_t GetId(Obj* o)
{
    if (o && !(o->flags & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    uint32_t id;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&id, o);
    return id;
}

Rec* BGSCrimeGoldEvent_ctor(Rec* self, Obj* a, Obj* b, void* ptr, uint32_t d, uint32_t e)
{
    self->idA = 0;
    self->idB = 0;
    self->idA = GetId(a);
    self->idB = GetId(b);
    self->ptr = ptr;
    self->d = d;
    self->e = e;
    return self;
}
}   // namespace ns_BGSCrimeGoldEvent_ctor

// @f4 0x1407e7cc0
namespace ns_BGSArrestEvent_ctor {
struct Reference_1407e6380;

struct Reference_1407e7cc0;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7cc0
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

struct HandlePair
{
    uint32_t first;
    uint32_t second;
    void* context;
    uint32_t flag;
};

HandlePair* BGSArrestEvent_ctor(HandlePair* out, Reference_1407e7cc0* first,
                                    Reference_1407e7cc0* second, void* context, uint32_t flag)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->flag = flag;
    return out;
}
}   // namespace ns_BGSArrestEvent_ctor

// @f4 0x1407e7d60
namespace ns_BGSCastMagicEvent_ctor {
struct Reference_1407e6380;

struct Reference_1407e7d60;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference_1407e6380*);

struct Reference_1407e7d60
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

struct HandlePair
{
    uint32_t first;
    uint32_t second;
    void* context;
    uint64_t extra;
};

HandlePair* BGSCastMagicEvent_ctor(HandlePair* out, Reference_1407e7d60* first,
                                    Reference_1407e7d60* second, void* context, uint64_t extra)
{
    out->first = 0;
    out->second = 0;
    uint32_t handle;
    if (first && (first->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)first);
        handle = resolved;
    }
    out->first = handle;
    if (second && (second->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference_1407e6380*)second);
        handle = resolved;
    }
    out->second = handle;
    out->context = context;
    out->extra = extra;
    return out;
}
}   // namespace ns_BGSCastMagicEvent_ctor

// @f4 0x1407e7e00
namespace ns_BGSStartQuestEvent_ctor {
void* BGSStartQuestEvent_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BGSStartQuestEvent_ctor

// @f4 0x1407e7e10
namespace ns_BGSLocationLoadedStoryEvent_ctor {
void* BGSLocationLoadedStoryEvent_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BGSLocationLoadedStoryEvent_ctor

// @f4 0x1407e7e20
namespace ns_BGSOnActorAttachEvent_ctor {
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* in);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    void* unk00;
    uint32_t unk08;
};

struct Param {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" Cls* BGSOnActorAttachEvent_ctor(Cls* self, void* a2, Param* a3)
{
    self->unk08 = 0;
    uint32_t val;
    if (a3 != nullptr && (a3->flags & 0x3ff) == 0) {
        val = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&val, a3);
    }
    self->unk08 = val;
    self->unk00 = a2;
    return self;
}
}   // namespace ns_BGSOnActorAttachEvent_ctor

// @f4 0x1407e7e80
namespace ns_BGSAttractionObject_ctor {
// Four-byte typed reference handle: an opaque bit pattern until resolved.
// src: PDB 1.10.155 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
struct RefHandle {
    unsigned int iBits;
};

struct TESObjectREFR;  // src: PDB 1.10.155
struct BGSLocation;    // src: PDB 1.10.155

// Reference at offset 0x28 is the count whose low ten bits mark a valid handle.
// src: PDB 1.10.155 TESForm
struct TESObjectREFR {
    unsigned char reserved[0x28];
    unsigned int m_uiRefCount;
};

// Null handle bits shared by all typed reference handles.
// src: PDB 1.10.155 BSUntypedPointerHandle<21, 5>::hNull
extern unsigned BSUntypedPointerHandle_21_5_hNull;

// Turns a live reference into a typed handle, written through the first argument.
// src: PDB 1.10.155 BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle
void __fastcall BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(RefHandle* apHandleOut, TESObjectREFR* apRef);

// src: PDB 1.10.155 BGSAttractionObject
struct BGSAttractionObject {
    RefHandle hActor;
    RefHandle hObject;
    BGSLocation* pLocation;
    unsigned int iCommanded;
};

// BGSAttractionObject::BGSAttractionObject // src: PDB 1.10.155
BGSAttractionObject* __fastcall BGSAttractionObject_ctor(BGSAttractionObject* apThis,
                                              TESObjectREFR* apActor,
                                              TESObjectREFR* apObject,
                                              BGSLocation* apLocation,
                                              unsigned int aiCommanded)
{
    apThis->hActor.iBits = 0;
    apThis->hObject.iBits = 0;

    RefHandle handle;

    unsigned int actorBits;
    if (apActor == nullptr || (apActor->m_uiRefCount & 0x3ff) != 0)
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apActor);
        actorBits = handle.iBits;
    }
    else
    {
        actorBits = BSUntypedPointerHandle_21_5_hNull;
    }
    apThis->hActor.iBits = actorBits;

    unsigned int objectBits;
    if (apObject == nullptr || (apObject->m_uiRefCount & 0x3ff) != 0)
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apObject);
        objectBits = handle.iBits;
    }
    else
    {
        objectBits = BSUntypedPointerHandle_21_5_hNull;
    }
    apThis->hObject.iBits = objectBits;

    apThis->pLocation = apLocation;
    apThis->iCommanded = aiCommanded;
    return apThis;
}
}   // namespace ns_BGSAttractionObject_ctor

// @f4 0x1407e7f20
namespace ns_BGSIronSights_ctor {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    void* unknown008;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint32_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* result);

Object* BGSIronSights_ctor(Object* object, const Source* source, void* value)
{
    object->unknown000 = 0;
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&field);
    object->unknown000 = field;
    object->unknown008 = value;
    return object;
}
}   // namespace ns_BGSIronSights_ctor

// @f4 0x1407e7f80
namespace ns_BGSHackTerminal_ctor {
struct ObjectRefHandle;
ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* ref);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(TESObjectREFR* ref) : handle(0)
    {
        if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
        {
            ObjectRefHandle created = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
            handle = created.handle;
        }
    }
};

struct HandleAndValue
{
    HandleAndValue(TESObjectREFR* ref, uint32_t value);
    ObjectRefHandle handle;
    uint32_t value;
};

// src: reasoned name (constructor of a reference-handle plus value pair)
HandleAndValue::HandleAndValue(TESObjectREFR* ref, uint32_t initialValue) :
    handle(ref),
    value(initialValue)
{
}
}   // namespace ns_BGSHackTerminal_ctor

// @f4 0x1407e7ff0
namespace ns_BGSPickPocket_ctor {
struct ObjectRefHandle;
ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* ref);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(TESObjectREFR* ref) : handle(0)
    {
        if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
        {
            ObjectRefHandle created = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
            handle = created.handle;
        }
    }
};

struct HandleAndValue
{
    HandleAndValue(TESObjectREFR* ref, uint32_t value);
    ObjectRefHandle handle;
    uint32_t value;
};

// src: reasoned name (constructor of a reference-handle plus value pair)
HandleAndValue::HandleAndValue(TESObjectREFR* ref, uint32_t initialValue) :
    handle(ref),
    value(initialValue)
{
}
}   // namespace ns_BGSPickPocket_ctor

// @f4 0x1407e8070
namespace ns_lambda_1e95a345_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1e95a345_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_1e95a345_operator_call

// @f4 0x1407e80f0
namespace ns_lambda_8d088edb_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8d088edb_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_8d088edb_operator_call

// @f4 0x1407e8180
namespace ns_lambda_a86265c2_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a86265c2_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_a86265c2_operator_call

// @f4 0x1407e81d0
namespace ns_lambda_a86265c2_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a86265c2_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_a86265c2_helper_func_cdecl

// @f4 0x1407e8250
namespace ns_lambda_10fc3520_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_10fc3520_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_10fc3520_operator_call

// @f4 0x1407e8270
namespace ns_lambda_10fc3520_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_10fc3520_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_10fc3520_helper_func_cdecl

// @f4 0x1407e82a0
namespace ns_BGSStoryEventAutoRegister_BGSAddToPlayerInventoryEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSAddToPlayerInventoryEvent_uiIndex;
extern char BGSAddToPlayerInventoryEvent_MemberArray;

void BGSAddToPlayerInventoryEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSAddToPlayerInventoryEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSAddToPlayerInventoryEvent_CreateMembers();
    BGSAddToPlayerInventoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSAddToPlayerInventoryEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSAddToPlayerInventoryEvent_ctor

// @f4 0x1407e8340
namespace ns_BGSStoryEventAutoRegister_BGSArrestEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSArrestEvent_uiIndex;
extern char BGSArrestEvent_MemberArray;

void BGSArrestEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSArrestEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSArrestEvent_CreateMembers();
    BGSArrestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSArrestEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSArrestEvent_ctor

// @f4 0x1407e83e0
namespace ns_BGSStoryEventAutoRegister_BGSAttractionObject_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSAttractionObject_uiIndex;
extern char BGSAttractionObject_MemberArray;

void BGSAttractionObject_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSAttractionObject_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSAttractionObject_CreateMembers();
    BGSAttractionObject_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSAttractionObject_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSAttractionObject_ctor

// @f4 0x1407e8480
namespace ns_BGSStoryEventAutoRegister_BGSBribeNPCEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSBribeNPCEvent_uiIndex;
extern char BGSBribeNPCEvent_MemberArray;

void BGSBribeNPCEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSBribeNPCEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSBribeNPCEvent_CreateMembers();
    BGSBribeNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSBribeNPCEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSBribeNPCEvent_ctor

// @f4 0x1407e8520
namespace ns_BGSStoryEventAutoRegister_BGSCastMagicEvent_ctor {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern uint32_t BGSCastMagicEvent_uiIndex;
extern char BGSCastMagicEvent_MemberArray;

void BGSCastMagicEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(void* manager, void* first, void* second, void* table, bool flag);

struct Registrar
{
    Registrar* BGSStoryEventAutoRegister_BGSCastMagicEvent_ctor(void* first, void* second, bool flag);
};

// With the thread memory context set to 0x6C, prepares via BGSCastMagicEvent_CreateMembers and stores the id BGSStoryEventManager_RegisterEvent
// assigns for the arguments in BGSCastMagicEvent_uiIndex.
Registrar* Registrar::BGSStoryEventAutoRegister_BGSCastMagicEvent_ctor(void* first, void* second, bool flag)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSCastMagicEvent_CreateMembers();
    BGSCastMagicEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSCastMagicEvent_MemberArray, flag);
    etMemContextS_2 = saved;
    return this;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSCastMagicEvent_ctor

// @f4 0x1407e85c0
namespace ns_BGSStoryEventAutoRegister_BGSChangeLocationEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSChangeLocationEvent_uiIndex;
extern char BGSChangeLocationEvent_MemberArray;

void BGSChangeLocationEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSChangeLocationEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSChangeLocationEvent_CreateMembers();
    BGSChangeLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSChangeLocationEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSChangeLocationEvent_ctor

// @f4 0x1407e8660
namespace ns_BGSStoryEventAutoRegister_BGSClearLocationEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSClearLocationEvent_uiIndex;
extern char BGSClearLocationEvent_MemberArray;

void BGSClearLocationEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSClearLocationEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSClearLocationEvent_CreateMembers();
    BGSClearLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSClearLocationEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSClearLocationEvent_ctor

// @f4 0x1407e8700
namespace ns_BGSStoryEventAutoRegister_BGSCraftItemEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSCraftItemEvent_uiIndex;
extern char BGSCraftItemEvent_MemberArray;

void BGSCraftItemEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSCraftItemEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSCraftItemEvent_CreateMembers();
    BGSCraftItemEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSCraftItemEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSCraftItemEvent_ctor

// @f4 0x1407e87a0
namespace ns_BGSStoryEventAutoRegister_BGSCrimeGoldEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSCrimeGoldEvent_uiIndex;
extern char BGSCrimeGoldEvent_MemberArray;

void BGSCrimeGoldEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSCrimeGoldEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSCrimeGoldEvent_CreateMembers();
    BGSCrimeGoldEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSCrimeGoldEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSCrimeGoldEvent_ctor

// @f4 0x1407e8840
namespace ns_BGSStoryEventAutoRegister_BGSCureEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSCureEvent_uiIndex;
extern char BGSCureEvent_MemberArray;

void BGSCureEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSCureEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSCureEvent_CreateMembers();
    BGSCureEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSCureEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSCureEvent_ctor

// @f4 0x1407e88e0
namespace ns_BGSStoryEventAutoRegister_BGSDialogueEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSDialogueEvent_uiIndex;
extern char BGSDialogueEvent_MemberArray;

void BGSDialogueEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSDialogueEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSDialogueEvent_CreateMembers();
    BGSDialogueEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSDialogueEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSDialogueEvent_ctor

// @f4 0x1407e8980
namespace ns_BGSStoryEventAutoRegister_BGSDiscoverDeadBodyEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSDiscoverDeadBodyEvent_uiIndex;
extern char BGSDiscoverDeadBodyEvent_MemberArray;

void BGSDiscoverDeadBodyEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSDiscoverDeadBodyEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSDiscoverDeadBodyEvent_CreateMembers();
    BGSDiscoverDeadBodyEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSDiscoverDeadBodyEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSDiscoverDeadBodyEvent_ctor

// @f4 0x1407e8a20
namespace ns_BGSStoryEventAutoRegister_BGSEscapeJailEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSEscapeJailEvent_uiIndex;
extern char BGSEscapeJailEvent_MemberArray;

void BGSEscapeJailEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSEscapeJailEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSEscapeJailEvent_CreateMembers();
    BGSEscapeJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSEscapeJailEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSEscapeJailEvent_ctor

// @f4 0x1407e8ac0
namespace ns_BGSStoryEventAutoRegister_BGSFavorEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSFavorEvent_uiIndex;
extern char BGSFavorEvent_MemberArray;

void BGSFavorEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSFavorEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSFavorEvent_CreateMembers();
    BGSFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSFavorEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSFavorEvent_ctor

// @f4 0x1407e8b60
namespace ns_BGSStoryEventAutoRegister_BGSFlatterNPCEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSFlatterNPCEvent_uiIndex;
extern char BGSFlatterNPCEvent_MemberArray;

void BGSFlatterNPCEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSFlatterNPCEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSFlatterNPCEvent_CreateMembers();
    BGSFlatterNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSFlatterNPCEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSFlatterNPCEvent_ctor

// @f4 0x1407e8c00
namespace ns_BGSStoryEventAutoRegister_BGSHackTerminal_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSHackTerminal_uiIndex;
extern char BGSHackTerminal_MemberArray;

void BGSHackTerminal_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSHackTerminal_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSHackTerminal_CreateMembers();
    BGSHackTerminal_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSHackTerminal_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSHackTerminal_ctor

// @f4 0x1407e8ca0
namespace ns_BGSStoryEventAutoRegister_BGSHelloEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSHelloEvent_uiIndex;
extern char BGSHelloEvent_MemberArray;

void BGSHelloEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSHelloEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSHelloEvent_CreateMembers();
    BGSHelloEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSHelloEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSHelloEvent_ctor

// @f4 0x1407e8d40
namespace ns_BGSStoryEventAutoRegister_BGSIncreaseLevelEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSIncreaseLevelEvent_uiIndex;
extern char BGSIncreaseLevelEvent_MemberArray;

void BGSIncreaseLevelEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSIncreaseLevelEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSIncreaseLevelEvent_CreateMembers();
    BGSIncreaseLevelEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSIncreaseLevelEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSIncreaseLevelEvent_ctor

// @f4 0x1407e8de0
namespace ns_BGSStoryEventAutoRegister_BGSInfectionEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSInfectionEvent_uiIndex;
extern char BGSInfectionEvent_MemberArray;

void BGSInfectionEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSInfectionEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSInfectionEvent_CreateMembers();
    BGSInfectionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSInfectionEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSInfectionEvent_ctor

// @f4 0x1407e8e80
namespace ns_BGSStoryEventAutoRegister_BGSIntimidateNPCEvent_ctor {
struct Manager;
struct EntryArray;

extern __declspec(thread) uint32_t etMemContextS_2;
extern EntryArray BGSIntimidateNPCEvent_MemberArray;
extern int32_t BGSIntimidateNPCEvent_uiIndex;

void BGSIntimidateNPCEvent_CreateMembers();
Manager* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_RegisterEvent(Manager* manager, const void* name, const char* signature, EntryArray* table,
                      bool flag);

// Under memory context 0x6c: adds an entry to the array, then registers the name and four-character
// signature with the manager and keeps the returned id.
void** BGSStoryEventAutoRegister_BGSIntimidateNPCEvent_ctor(void** result, const void* name, const char* signature, bool flag)
{
    uint32_t savedContext = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSIntimidateNPCEvent_CreateMembers();
    BGSIntimidateNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), name, signature, &BGSIntimidateNPCEvent_MemberArray, flag);
    etMemContextS_2 = savedContext;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSIntimidateNPCEvent_ctor

// @f4 0x1407e8f20
namespace ns_BGSStoryEventAutoRegister_BGSIronSights_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSIronSights_uiIndex;
extern char BGSIronSights_MemberArray;

void BGSIronSights_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSIronSights_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSIronSights_CreateMembers();
    BGSIronSights_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSIronSights_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSIronSights_ctor

// @f4 0x1407e8fc0
namespace ns_BGSStoryEventAutoRegister_BGSJailEvent_ctor {

extern __declspec(thread) int etMemContextS_2;
extern int BGSJailEvent_uiIndex;
extern char BGSJailEvent_MemberArray;

void BGSJailEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSJailEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSJailEvent_CreateMembers();
    BGSJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSJailEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSJailEvent_ctor

// @f4 0x1407e9060
namespace ns_BGSStoryEventAutoRegister_BGSLocationLoadedStoryEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSLocationLoadedStoryEvent_uiIndex;
extern char BGSLocationLoadedStoryEvent_MemberArray;

void BGSLocationLoadedStoryEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSLocationLoadedStoryEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSLocationLoadedStoryEvent_CreateMembers();
    BGSLocationLoadedStoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSLocationLoadedStoryEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSLocationLoadedStoryEvent_ctor

// @f4 0x1407e9100
namespace ns_BGSStoryEventAutoRegister_BGSNewVoicePowerEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSNewVoicePowerEvent_uiIndex;
extern char BGSNewVoicePowerEvent_MemberArray;

void BGSNewVoicePowerEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSNewVoicePowerEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSNewVoicePowerEvent_CreateMembers();
    BGSNewVoicePowerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSNewVoicePowerEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSNewVoicePowerEvent_ctor

// @f4 0x1407e91a0
namespace ns_BGSStoryEventAutoRegister_BGSOnActorAttachEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSOnActorAttachEvent_uiIndex;
extern char BGSOnActorAttachEvent_MemberArray;

void BGSOnActorAttachEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSOnActorAttachEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSOnActorAttachEvent_CreateMembers();
    BGSOnActorAttachEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSOnActorAttachEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSOnActorAttachEvent_ctor

// @f4 0x1407e9240
namespace ns_BGSStoryEventAutoRegister_BGSPayFine_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSPayFine_uiIndex;
extern char BGSPayFine_MemberArray;

void BGSPayFine_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSPayFine_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSPayFine_CreateMembers();
    BGSPayFine_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSPayFine_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSPayFine_ctor

// @f4 0x1407e92e0
namespace ns_BGSStoryEventAutoRegister_BGSPickLockEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSPickLockEvent_uiIndex;
extern char BGSPickLockEvent_MemberArray;

void BGSPickLockEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSPickLockEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSPickLockEvent_CreateMembers();
    BGSPickLockEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSPickLockEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSPickLockEvent_ctor

// @f4 0x1407e9380
namespace ns_BGSStoryEventAutoRegister_BGSPickPocket_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSPickPocket_uiIndex;
extern char BGSPickPocket_MemberArray;

void BGSPickPocket_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSPickPocket_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSPickPocket_CreateMembers();
    BGSPickPocket_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSPickPocket_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSPickPocket_ctor

// @f4 0x1407e9420
namespace ns_BGSStoryEventAutoRegister_BGSPlayerGetsFavorEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSPlayerGetsFavorEvent_uiIndex;
extern char BGSPlayerGetsFavorEvent_MemberArray;

void BGSPlayerGetsFavorEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSPlayerGetsFavorEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSPlayerGetsFavorEvent_CreateMembers();
    BGSPlayerGetsFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSPlayerGetsFavorEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSPlayerGetsFavorEvent_ctor

// @f4 0x1407e94c0
namespace ns_BGSStoryEventAutoRegister_BGSRelationshipChangeRankEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSRelationshipChangeRankEvent_uiIndex;
extern char BGSRelationshipChangeRankEvent_MemberArray;

void BGSRelationshipChangeRankEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSRelationshipChangeRankEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSRelationshipChangeRankEvent_CreateMembers();
    BGSRelationshipChangeRankEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSRelationshipChangeRankEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSRelationshipChangeRankEvent_ctor

// @f4 0x1407e9560
namespace ns_BGSStoryEventAutoRegister_BGSRemoveFromPlayerEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSRemoveFromPlayerEvent_uiIndex;
extern char BGSRemoveFromPlayerEvent_MemberArray;

void BGSRemoveFromPlayerEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSRemoveFromPlayerEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSRemoveFromPlayerEvent_CreateMembers();
    BGSRemoveFromPlayerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSRemoveFromPlayerEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSRemoveFromPlayerEvent_ctor

// @f4 0x1407e9600
namespace ns_BGSStoryEventAutoRegister_BGSScriptEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSScriptEvent_uiIndex;
extern char BGSScriptEvent_MemberArray;

void BGSScriptEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSScriptEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSScriptEvent_CreateMembers();
    BGSScriptEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSScriptEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSScriptEvent_ctor

// @f4 0x1407e96a0
namespace ns_BGSStoryEventAutoRegister_BGSServedTime_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSServedTime_uiIndex;
extern char BGSServedTime_MemberArray;

void BGSServedTime_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSServedTime_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSServedTime_CreateMembers();
    BGSServedTime_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSServedTime_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSServedTime_ctor

// @f4 0x1407e9740
namespace ns_BGSStoryEventAutoRegister_BGSStartQuestEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSStartQuestEvent_uiIndex;
extern char BGSStartQuestEvent_MemberArray;

void BGSStartQuestEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSStartQuestEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSStartQuestEvent_CreateMembers();
    BGSStartQuestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSStartQuestEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSStartQuestEvent_ctor

// @f4 0x1407e97e0
namespace ns_BGSStoryEventAutoRegister_BGSTrespassEvent_ctor {
extern __declspec(thread) int etMemContextS_2;
extern int BGSTrespassEvent_uiIndex;
extern char BGSTrespassEvent_MemberArray;

void BGSTrespassEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSTrespassEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSTrespassEvent_CreateMembers();
    BGSTrespassEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSTrespassEvent_MemberArray, flag);
    etMemContextS_2 = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSTrespassEvent_ctor

// @f4 0x1407e9af0
namespace ns_BGSArrestEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char string_494[];
extern const char string_495[];
extern const char string_496[];
extern const char string_497[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSArrestEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSArrestEvent_CreateMembers()
{
    BGSArrestEvent_MemberArray.Add(0, "ArestingGuard", string_494);
    BGSArrestEvent_MemberArray.Add(0, "Criminal", string_495);
    BGSArrestEvent_MemberArray.Add(2, "Location", string_496);
    BGSArrestEvent_MemberArray.Add(3, "iCrimeType", string_497);
}
}   // namespace ns_BGSArrestEvent_CreateMembers

// @f4 0x1407e9ca0
namespace ns_BGSAttractionObject_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char string_494[];
extern const char string_495[];
extern const char string_496[];
extern const char string_497[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSAttractionObject_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSAttractionObject_CreateMembers()
{
    BGSAttractionObject_MemberArray.Add(0, "ActorSeesObject", string_494);
    BGSAttractionObject_MemberArray.Add(0, "Object", string_495);
    BGSAttractionObject_MemberArray.Add(2, "Location", string_496);
    BGSAttractionObject_MemberArray.Add(3, "iCommanded", string_497);
}
}   // namespace ns_BGSAttractionObject_CreateMembers

// @f4 0x1407e9e50
namespace ns_BGSBribeNPCEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSBribeNPCEvent_MemberArray;
extern const char string_494[];
extern const char string_497[];

// Adds the "Actor" and "Gold Value" entries to the list.
void BGSBribeNPCEvent_CreateMembers()
{
    BGSBribeNPCEvent_MemberArray.Add(0, "Actor", string_494);
    BGSBribeNPCEvent_MemberArray.Add(3, "Gold Value", string_497);
}
}   // namespace ns_BGSBribeNPCEvent_CreateMembers

// @f4 0x1407e9f50
namespace ns_BGSCastMagicEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char string_494[];
extern const char string_495[];
extern const char string_496[];
extern const char string_503[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSCastMagicEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSCastMagicEvent_CreateMembers()
{
    BGSCastMagicEvent_MemberArray.Add(0, "CastingActor", string_494);
    BGSCastMagicEvent_MemberArray.Add(0, "SpellTarget", string_495);
    BGSCastMagicEvent_MemberArray.Add(2, "Location", string_496);
    BGSCastMagicEvent_MemberArray.Add(1, "SpellForm", string_503);
}
}   // namespace ns_BGSCastMagicEvent_CreateMembers

// @f4 0x1407ea100
namespace ns_BGSChangeLocationEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char string_494[];
extern const char string_496[];
extern const char string_501[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSChangeLocationEvent_MemberArray;

// Fills the table with the Actor, Old Location and New Location entries.
void BGSChangeLocationEvent_CreateMembers()
{
    BGSChangeLocationEvent_MemberArray.Add(0, "Actor", string_494);
    BGSChangeLocationEvent_MemberArray.Add(2, "Old Location", string_496);
    BGSChangeLocationEvent_MemberArray.Add(2, "New Location", string_501);
}
}   // namespace ns_BGSChangeLocationEvent_CreateMembers

// @f4 0x1407ea260
namespace ns_BGSClearLocationEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSClearLocationEvent_MemberArray;
extern const char string_496[];

// Adds the "Location" entry to the list.
void BGSClearLocationEvent_CreateMembers()
{
    BGSClearLocationEvent_MemberArray.Add(2, "Location", string_496);
}
}   // namespace ns_BGSClearLocationEvent_CreateMembers

// @f4 0x1407ea2e0
namespace ns_BGSCraftItemEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char string_494[];
extern const char string_496[];
extern const char string_504[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSCraftItemEvent_MemberArray;

// Fills the table with the Actor, Old Location and New Location entries.
void BGSCraftItemEvent_CreateMembers()
{
    BGSCraftItemEvent_MemberArray.Add(0, "Workbench", string_494);
    BGSCraftItemEvent_MemberArray.Add(2, "BenchLocation", string_496);
    BGSCraftItemEvent_MemberArray.Add(1, "CreatedObject", string_504);
}
}   // namespace ns_BGSCraftItemEvent_CreateMembers

// @f4 0x1407ea650
namespace ns_BGSCureEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSCureEvent_MemberArray;
extern const char string_503[];

// Adds the "Infection" entry to the list.
void BGSCureEvent_CreateMembers()
{
    BGSCureEvent_MemberArray.Add(1, "Infection", string_503);
}
}   // namespace ns_BGSCureEvent_CreateMembers

// @f4 0x1407ea6d0
namespace ns_BGSDialogueEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry of the table.
struct Unknown_Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Item* item, uint32_t type, const char* name, const uint32_t* value);

// A BSTArray of 24-byte entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const uint32_t* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 24);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Item* item = static_cast<Unknown_Item*>(allocator.data) + index;
            if (item) {
                BGSStoryEventMember_ctor(item, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSDialogueEvent_MemberArray;
extern const uint32_t string_496;
extern const uint32_t string_494;
extern const uint32_t string_495;

// Fills the table with its three entries: the location and the two actors.
void BGSDialogueEvent_CreateMembers()
{
    BGSDialogueEvent_MemberArray.Add(2, "Location", &string_496);
    BGSDialogueEvent_MemberArray.Add(0, "Actor 1", &string_494);
    BGSDialogueEvent_MemberArray.Add(0, "Actor 2", &string_495);
}
}   // namespace ns_BGSDialogueEvent_CreateMembers

// @f4 0x1407ea820
namespace ns_BGSDiscoverDeadBodyEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry: a kind, a two-character code and a name.
struct Unknown_Entry {
    uint32_t kind;
    uint32_t code;
    void* name;
    uint32_t unk10;
};

Unknown_Entry* BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t kind, const char* name, const char* code);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* code)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* entry = &Data()[index];
            if (entry) {
                BGSStoryEventMember_ctor(entry, kind, name, code);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSDiscoverDeadBodyEvent_MemberArray;
extern const char string_494[];
extern const char string_495[];
extern const char string_496[];

// Fills the table of entries.
void BGSDiscoverDeadBodyEvent_CreateMembers()
{
    BGSDiscoverDeadBodyEvent_MemberArray.Add(0, "Actor", string_494);
    BGSDiscoverDeadBodyEvent_MemberArray.Add(0, "Dead Actor", string_495);
    BGSDiscoverDeadBodyEvent_MemberArray.Add(2, "Location", string_496);
}
}   // namespace ns_BGSDiscoverDeadBodyEvent_CreateMembers

// @f4 0x1407eab70
namespace ns_BGSFlatterNPCEvent_CreateMembers {
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;
extern void* BGSFlatterNPCEvent_MemberArray;
extern uint32_t BGSFlatterNPCEvent_MemberArray_iAllocSize;
extern uint32_t BGSFlatterNPCEvent_MemberArray_iSize;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor {
    const void* vftable;
    void* allocator;
};

void BGSFlatterNPCEvent_CreateMembers() {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &BGSFlatterNPCEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&BGSFlatterNPCEvent_MemberArray_iSize, &functor, BGSFlatterNPCEvent_MemberArray_iAllocSize, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSFlatterNPCEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace ns_BGSFlatterNPCEvent_CreateMembers

// @f4 0x1407eabf0
namespace ns_BGSHackTerminal_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSHackTerminal_MemberArray;
extern const char string_494[];
extern const char string_497[];

// Adds the "Computer" and "Success" entries to the list.
void BGSHackTerminal_CreateMembers()
{
    BGSHackTerminal_MemberArray.Add(0, "Computer", string_494);
    BGSHackTerminal_MemberArray.Add(3, "Success", string_497);
}
}   // namespace ns_BGSHackTerminal_CreateMembers

// @f4 0x1407eacf0
namespace ns_BGSHelloEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry of the table.
struct Unknown_Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Item* item, uint32_t type, const char* name, const uint32_t* value);

// A BSTArray of 24-byte entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const uint32_t* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 24);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Item* item = static_cast<Unknown_Item*>(allocator.data) + index;
            if (item) {
                BGSStoryEventMember_ctor(item, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSHelloEvent_MemberArray;
extern const uint32_t string_496;
extern const uint32_t string_494;
extern const uint32_t string_495;

// Fills the table with its three entries: the location and the two actors.
void BGSHelloEvent_CreateMembers()
{
    BGSHelloEvent_MemberArray.Add(2, "Location", &string_496);
    BGSHelloEvent_MemberArray.Add(0, "Actor 1", &string_494);
    BGSHelloEvent_MemberArray.Add(0, "Actor 2", &string_495);
}
}   // namespace ns_BGSHelloEvent_CreateMembers

// @f4 0x1407eae40
namespace ns_BGSIncreaseLevelEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSIncreaseLevelEvent_MemberArray;
extern const char string_497[];

// Adds the "New Level" entry to the list.
void BGSIncreaseLevelEvent_CreateMembers()
{
    BGSIncreaseLevelEvent_MemberArray.Add(3, "New Level", string_497);
}
}   // namespace ns_BGSIncreaseLevelEvent_CreateMembers

// @f4 0x1407eaec0
namespace ns_BGSInfectionEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSInfectionEvent_MemberArray;
extern const char string_494[];
extern const char string_503[];

// Adds the "Transmitting Actor" and "Infection" entries to the list.
void BGSInfectionEvent_CreateMembers()
{
    BGSInfectionEvent_MemberArray.Add(0, "Transmitting Actor", string_494);
    BGSInfectionEvent_MemberArray.Add(1, "Infection", string_503);
}
}   // namespace ns_BGSInfectionEvent_CreateMembers

// @f4 0x1407eafc0
namespace ns_BGSIntimidateNPCEvent_CreateMembers {
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;
extern void* BGSIntimidateNPCEvent_MemberArray;
extern uint32_t BGSIntimidateNPCEvent_MemberArray_iAllocSize;
extern uint32_t BGSIntimidateNPCEvent_MemberArray_iSize;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor {
    const void* vftable;
    void* allocator;
};

void BGSIntimidateNPCEvent_CreateMembers() {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &BGSIntimidateNPCEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&BGSIntimidateNPCEvent_MemberArray_iSize, &functor, BGSIntimidateNPCEvent_MemberArray_iAllocSize, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSIntimidateNPCEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace ns_BGSIntimidateNPCEvent_CreateMembers

// @f4 0x1407eb040
namespace ns_BGSIronSights_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSIronSights_MemberArray;
extern const char string_494[];
extern const char string_503[];

// Adds the "Actor in IronSights" and "Weapon Aimed" entries to the list.
void BGSIronSights_CreateMembers()
{
    BGSIronSights_MemberArray.Add(0, "Actor in IronSights", string_494);
    BGSIronSights_MemberArray.Add(1, "Weapon Aimed", string_503);
}
}   // namespace ns_BGSIronSights_CreateMembers

// @f4 0x1407eb300
namespace ns_BGSLocationLoadedStoryEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSLocationLoadedStoryEvent_MemberArray;
extern const char string_496[];

// Adds the "Location" entry to the list.
void BGSLocationLoadedStoryEvent_CreateMembers()
{
    BGSLocationLoadedStoryEvent_MemberArray.Add(2, "Location", string_496);
}
}   // namespace ns_BGSLocationLoadedStoryEvent_CreateMembers

// @f4 0x1407eb380
namespace ns_BGSNewVoicePowerEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSNewVoicePowerEvent_MemberArray;
extern const char string_494[];
extern const char string_503[];

// Adds the "Actor" and "Voice Power" entries to the list.
void BGSNewVoicePowerEvent_CreateMembers()
{
    BGSNewVoicePowerEvent_MemberArray.Add(0, "Actor", string_494);
    BGSNewVoicePowerEvent_MemberArray.Add(1, "Voice Power", string_503);
}
}   // namespace ns_BGSNewVoicePowerEvent_CreateMembers

// @f4 0x1407eb580
namespace ns_BGSPayFine_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char string_494[];
extern const char string_495[];
extern const char string_503[];
extern const char string_497[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSPayFine_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSPayFine_CreateMembers()
{
    BGSPayFine_MemberArray.Add(0, "hCriminal", string_494);
    BGSPayFine_MemberArray.Add(0, "hGuard", string_495);
    BGSPayFine_MemberArray.Add(1, "pCrimeGroup", string_503);
    BGSPayFine_MemberArray.Add(3, "Crime Gold", string_497);
}
}   // namespace ns_BGSPayFine_CreateMembers

// @f4 0x1407eb730
namespace ns_BGSPickLockEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry: a kind, a two-character code and a name.
struct Unknown_Entry {
    uint32_t kind;
    uint32_t code;
    void* name;
    uint32_t unk10;
};

Unknown_Entry* BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t kind, const char* name, const char* code);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* code)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* entry = &Data()[index];
            if (entry) {
                BGSStoryEventMember_ctor(entry, kind, name, code);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSPickLockEvent_MemberArray;
extern const char string_494[];
extern const char string_495[];
extern const char string_497[];

// Fills the table of entries.
void BGSPickLockEvent_CreateMembers()
{
    BGSPickLockEvent_MemberArray.Add(0, "Actor", string_494);
    BGSPickLockEvent_MemberArray.Add(0, "Lock Object", string_495);
    BGSPickLockEvent_MemberArray.Add(3, "Is Crime", string_497);
}
}   // namespace ns_BGSPickLockEvent_CreateMembers

// @f4 0x1407eb880
namespace ns_BGSPickPocket_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSPickPocket_MemberArray;
extern const char string_494[];
extern const char string_497[];

// Adds the "Target" and "Success" entries to the list.
void BGSPickPocket_CreateMembers()
{
    BGSPickPocket_MemberArray.Add(0, "Target", string_494);
    BGSPickPocket_MemberArray.Add(3, "Success", string_497);
}
}   // namespace ns_BGSPickPocket_CreateMembers

// @f4 0x1407eb980
namespace ns_BGSPlayerGetsFavorEvent_CreateMembers {
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;
extern void* BGSPlayerGetsFavorEvent_MemberArray;
extern uint32_t BGSPlayerGetsFavorEvent_MemberArray_iAllocSize;
extern uint32_t BGSPlayerGetsFavorEvent_MemberArray_iSize;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor {
    const void* vftable;
    void* allocator;
};

void BGSPlayerGetsFavorEvent_CreateMembers() {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &BGSPlayerGetsFavorEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&BGSPlayerGetsFavorEvent_MemberArray_iSize, &functor, BGSPlayerGetsFavorEvent_MemberArray_iAllocSize, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSPlayerGetsFavorEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace ns_BGSPlayerGetsFavorEvent_CreateMembers

// @f4 0x1407eba00
namespace ns_BGSRelationshipChangeRankEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char string_494[];
extern const char string_495[];
extern const char string_497[];
extern const char string_498[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSRelationshipChangeRankEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSRelationshipChangeRankEvent_CreateMembers()
{
    BGSRelationshipChangeRankEvent_MemberArray.Add(0, "NPC 1", string_494);
    BGSRelationshipChangeRankEvent_MemberArray.Add(0, "NPC 2", string_495);
    BGSRelationshipChangeRankEvent_MemberArray.Add(3, "Old Relationship", string_497);
    BGSRelationshipChangeRankEvent_MemberArray.Add(3, "New Relationship", string_498);
}
}   // namespace ns_BGSRelationshipChangeRankEvent_CreateMembers

// @f4 0x1407ec250
namespace ns_BGSStartQuestEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSStartQuestEvent_MemberArray;
extern const char string_505[];

// Adds the "Quest" entry to the list.
void BGSStartQuestEvent_CreateMembers()
{
    BGSStartQuestEvent_MemberArray.Add(1, "Quest", string_505);
}
}   // namespace ns_BGSStartQuestEvent_CreateMembers

// @f4 0x1407ec2d0
namespace ns_BGSTrespassEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char string_494[];
extern const char string_495[];
extern const char string_496[];
extern const char string_497[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSTrespassEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSTrespassEvent_CreateMembers()
{
    BGSTrespassEvent_MemberArray.Add(0, "Victim", string_494);
    BGSTrespassEvent_MemberArray.Add(0, "Trespasser", string_495);
    BGSTrespassEvent_MemberArray.Add(2, "Location", string_496);
    BGSTrespassEvent_MemberArray.Add(3, "Crime", string_497);
}
}   // namespace ns_BGSTrespassEvent_CreateMembers

// @f4 0x142a698d0
namespace ns_init_BGSAddToPlayerInventoryEvent_MemberArray {
extern unsigned char BGSAddToPlayerInventoryEvent_MemberArray[];
extern unsigned char BGSAddToPlayerInventoryEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSAddToPlayerInventoryEvent_MemberArray();

void init_BGSAddToPlayerInventoryEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSAddToPlayerInventoryEvent_MemberArray);
    BSTArrayBase_ctor(BGSAddToPlayerInventoryEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSAddToPlayerInventoryEvent_MemberArray);
}
}   // namespace ns_init_BGSAddToPlayerInventoryEvent_MemberArray

// @f4 0x142a69900
namespace ns_init_BGSArrestEvent_MemberArray {
extern unsigned char BGSArrestEvent_MemberArray[];
extern unsigned char BGSArrestEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSArrestEvent_MemberArray();

void init_BGSArrestEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSArrestEvent_MemberArray);
    BSTArrayBase_ctor(BGSArrestEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSArrestEvent_MemberArray);
}
}   // namespace ns_init_BGSArrestEvent_MemberArray

// @f4 0x142a69930
namespace ns_init_BGSAttractionObject_MemberArray {
extern unsigned char BGSAttractionObject_MemberArray[];
extern unsigned char BGSAttractionObject_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSAttractionObject_MemberArray();

void init_BGSAttractionObject_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSAttractionObject_MemberArray);
    BSTArrayBase_ctor(BGSAttractionObject_MemberArray_iSize);
    atexit_atonexit(atexit_BGSAttractionObject_MemberArray);
}
}   // namespace ns_init_BGSAttractionObject_MemberArray

// @f4 0x142a69960
namespace ns_init_BGSBribeNPCEvent_MemberArray {
extern unsigned char BGSBribeNPCEvent_MemberArray[];
extern unsigned char BGSBribeNPCEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSBribeNPCEvent_MemberArray();

void init_BGSBribeNPCEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSBribeNPCEvent_MemberArray);
    BSTArrayBase_ctor(BGSBribeNPCEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSBribeNPCEvent_MemberArray);
}
}   // namespace ns_init_BGSBribeNPCEvent_MemberArray

// @f4 0x142a69990
namespace ns_init_BGSCastMagicEvent_MemberArray {
extern unsigned char BGSCastMagicEvent_MemberArray[];
extern unsigned char BGSCastMagicEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSCastMagicEvent_MemberArray();

void init_BGSCastMagicEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSCastMagicEvent_MemberArray);
    BSTArrayBase_ctor(BGSCastMagicEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSCastMagicEvent_MemberArray);
}
}   // namespace ns_init_BGSCastMagicEvent_MemberArray

// @f4 0x142a699c0
namespace ns_init_BGSChangeLocationEvent_MemberArray {
extern unsigned char BGSChangeLocationEvent_MemberArray[];
extern unsigned char BGSChangeLocationEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSChangeLocationEvent_MemberArray();

void init_BGSChangeLocationEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSChangeLocationEvent_MemberArray);
    BSTArrayBase_ctor(BGSChangeLocationEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSChangeLocationEvent_MemberArray);
}
}   // namespace ns_init_BGSChangeLocationEvent_MemberArray

// @f4 0x142a699f0
namespace ns_init_BGSClearLocationEvent_MemberArray {
extern unsigned char BGSClearLocationEvent_MemberArray[];
extern unsigned char BGSClearLocationEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSClearLocationEvent_MemberArray();

void init_BGSClearLocationEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSClearLocationEvent_MemberArray);
    BSTArrayBase_ctor(BGSClearLocationEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSClearLocationEvent_MemberArray);
}
}   // namespace ns_init_BGSClearLocationEvent_MemberArray

// @f4 0x142a69a20
namespace ns_init_BGSCraftItemEvent_MemberArray {
extern unsigned char BGSCraftItemEvent_MemberArray[];
extern unsigned char BGSCraftItemEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSCraftItemEvent_MemberArray();

void init_BGSCraftItemEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSCraftItemEvent_MemberArray);
    BSTArrayBase_ctor(BGSCraftItemEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSCraftItemEvent_MemberArray);
}
}   // namespace ns_init_BGSCraftItemEvent_MemberArray

// @f4 0x142a69a50
namespace ns_init_BGSCrimeGoldEvent_MemberArray {
extern unsigned char BGSCrimeGoldEvent_MemberArray[];
extern unsigned char BGSCrimeGoldEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSCrimeGoldEvent_MemberArray();

void init_BGSCrimeGoldEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSCrimeGoldEvent_MemberArray);
    BSTArrayBase_ctor(BGSCrimeGoldEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSCrimeGoldEvent_MemberArray);
}
}   // namespace ns_init_BGSCrimeGoldEvent_MemberArray

// @f4 0x142a69a80
namespace ns_init_BGSCureEvent_MemberArray {
extern unsigned char BGSCureEvent_MemberArray[];
extern unsigned char BGSCureEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSCureEvent_MemberArray();

void init_BGSCureEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSCureEvent_MemberArray);
    BSTArrayBase_ctor(BGSCureEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSCureEvent_MemberArray);
}
}   // namespace ns_init_BGSCureEvent_MemberArray

// @f4 0x142a69ab0
namespace ns_init_BGSDialogueEvent_MemberArray {
extern unsigned char BGSDialogueEvent_MemberArray[];
extern unsigned char BGSDialogueEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSDialogueEvent_MemberArray();

void init_BGSDialogueEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSDialogueEvent_MemberArray);
    BSTArrayBase_ctor(BGSDialogueEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSDialogueEvent_MemberArray);
}
}   // namespace ns_init_BGSDialogueEvent_MemberArray

// @f4 0x142a69ae0
namespace ns_init_BGSDiscoverDeadBodyEvent_MemberArray {
extern unsigned char BGSDiscoverDeadBodyEvent_MemberArray[];
extern unsigned char BGSDiscoverDeadBodyEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSDiscoverDeadBodyEvent_MemberArray();

void init_BGSDiscoverDeadBodyEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSDiscoverDeadBodyEvent_MemberArray);
    BSTArrayBase_ctor(BGSDiscoverDeadBodyEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSDiscoverDeadBodyEvent_MemberArray);
}
}   // namespace ns_init_BGSDiscoverDeadBodyEvent_MemberArray

// @f4 0x142a69b10
namespace ns_init_BGSEscapeJailEvent_MemberArray {
extern unsigned char BGSEscapeJailEvent_MemberArray[];
extern unsigned char BGSEscapeJailEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSEscapeJailEvent_MemberArray();

void init_BGSEscapeJailEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSEscapeJailEvent_MemberArray);
    BSTArrayBase_ctor(BGSEscapeJailEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSEscapeJailEvent_MemberArray);
}
}   // namespace ns_init_BGSEscapeJailEvent_MemberArray

// @f4 0x142a69b40
namespace ns_init_BGSFavorEvent_MemberArray {
extern unsigned char BGSFavorEvent_MemberArray[];
extern unsigned char BGSFavorEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSFavorEvent_MemberArray();

void init_BGSFavorEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSFavorEvent_MemberArray);
    BSTArrayBase_ctor(BGSFavorEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSFavorEvent_MemberArray);
}
}   // namespace ns_init_BGSFavorEvent_MemberArray

// @f4 0x142a69b70
namespace ns_init_BGSFlatterNPCEvent_MemberArray {
extern unsigned char BGSFlatterNPCEvent_MemberArray[];
extern unsigned char BGSFlatterNPCEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSFlatterNPCEvent_MemberArray();

void init_BGSFlatterNPCEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSFlatterNPCEvent_MemberArray);
    BSTArrayBase_ctor(BGSFlatterNPCEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSFlatterNPCEvent_MemberArray);
}
}   // namespace ns_init_BGSFlatterNPCEvent_MemberArray

// @f4 0x142a69ba0
namespace ns_init_BGSHackTerminal_MemberArray {
extern unsigned char BGSHackTerminal_MemberArray[];
extern unsigned char BGSHackTerminal_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSHackTerminal_MemberArray();

void init_BGSHackTerminal_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSHackTerminal_MemberArray);
    BSTArrayBase_ctor(BGSHackTerminal_MemberArray_iSize);
    atexit_atonexit(atexit_BGSHackTerminal_MemberArray);
}
}   // namespace ns_init_BGSHackTerminal_MemberArray

// @f4 0x142a69bd0
namespace ns_init_BGSHelloEvent_MemberArray {
extern unsigned char BGSHelloEvent_MemberArray[];
extern unsigned char BGSHelloEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSHelloEvent_MemberArray();

void init_BGSHelloEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSHelloEvent_MemberArray);
    BSTArrayBase_ctor(BGSHelloEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSHelloEvent_MemberArray);
}
}   // namespace ns_init_BGSHelloEvent_MemberArray

// @f4 0x142a69c00
namespace ns_init_BGSIncreaseLevelEvent_MemberArray {
extern unsigned char BGSIncreaseLevelEvent_MemberArray[];
extern unsigned char BGSIncreaseLevelEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSIncreaseLevelEvent_MemberArray();

void init_BGSIncreaseLevelEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSIncreaseLevelEvent_MemberArray);
    BSTArrayBase_ctor(BGSIncreaseLevelEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSIncreaseLevelEvent_MemberArray);
}
}   // namespace ns_init_BGSIncreaseLevelEvent_MemberArray

// @f4 0x142a69c30
namespace ns_init_BGSInfectionEvent_MemberArray {
extern unsigned char BGSInfectionEvent_MemberArray[];
extern unsigned char BGSInfectionEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSInfectionEvent_MemberArray();

void init_BGSInfectionEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSInfectionEvent_MemberArray);
    BSTArrayBase_ctor(BGSInfectionEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSInfectionEvent_MemberArray);
}
}   // namespace ns_init_BGSInfectionEvent_MemberArray

// @f4 0x142a69c60
namespace ns_init_BGSIntimidateNPCEvent_MemberArray {
extern unsigned char BGSIntimidateNPCEvent_MemberArray[];
extern unsigned char BGSIntimidateNPCEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSIntimidateNPCEvent_MemberArray();

void init_BGSIntimidateNPCEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSIntimidateNPCEvent_MemberArray);
    BSTArrayBase_ctor(BGSIntimidateNPCEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSIntimidateNPCEvent_MemberArray);
}
}   // namespace ns_init_BGSIntimidateNPCEvent_MemberArray

// @f4 0x142a69c90
namespace ns_init_BGSIronSights_MemberArray {
extern unsigned char BGSIronSights_MemberArray[];
extern unsigned char BGSIronSights_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSIronSights_MemberArray();

void init_BGSIronSights_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSIronSights_MemberArray);
    BSTArrayBase_ctor(BGSIronSights_MemberArray_iSize);
    atexit_atonexit(atexit_BGSIronSights_MemberArray);
}
}   // namespace ns_init_BGSIronSights_MemberArray

// @f4 0x142a69cc0
namespace ns_init_BGSJailEvent_MemberArray {
extern unsigned char BGSJailEvent_MemberArray[];
extern unsigned char BGSJailEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSJailEvent_MemberArray();

void init_BGSJailEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSJailEvent_MemberArray);
    BSTArrayBase_ctor(BGSJailEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSJailEvent_MemberArray);
}
}   // namespace ns_init_BGSJailEvent_MemberArray

// @f4 0x142a69cf0
namespace ns_init_BGSLocationLoadedStoryEvent_MemberArray {
extern unsigned char BGSLocationLoadedStoryEvent_MemberArray[];
extern unsigned char BGSLocationLoadedStoryEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSLocationLoadedStoryEvent_MemberArray();

void init_BGSLocationLoadedStoryEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSLocationLoadedStoryEvent_MemberArray);
    BSTArrayBase_ctor(BGSLocationLoadedStoryEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSLocationLoadedStoryEvent_MemberArray);
}
}   // namespace ns_init_BGSLocationLoadedStoryEvent_MemberArray

// @f4 0x142a69d20
namespace ns_init_BGSNewVoicePowerEvent_MemberArray {
extern unsigned char BGSNewVoicePowerEvent_MemberArray[];
extern unsigned char BGSNewVoicePowerEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSNewVoicePowerEvent_MemberArray();

void init_BGSNewVoicePowerEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSNewVoicePowerEvent_MemberArray);
    BSTArrayBase_ctor(BGSNewVoicePowerEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSNewVoicePowerEvent_MemberArray);
}
}   // namespace ns_init_BGSNewVoicePowerEvent_MemberArray

// @f4 0x142a69d50
namespace ns_init_BGSOnActorAttachEvent_MemberArray {
extern unsigned char BGSOnActorAttachEvent_MemberArray[];
extern unsigned char BGSOnActorAttachEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSOnActorAttachEvent_MemberArray();

void init_BGSOnActorAttachEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSOnActorAttachEvent_MemberArray);
    BSTArrayBase_ctor(BGSOnActorAttachEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSOnActorAttachEvent_MemberArray);
}
}   // namespace ns_init_BGSOnActorAttachEvent_MemberArray

// @f4 0x142a69d80
namespace ns_init_BGSPayFine_MemberArray {
extern unsigned char BGSPayFine_MemberArray[];
extern unsigned char BGSPayFine_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSPayFine_MemberArray();

void init_BGSPayFine_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSPayFine_MemberArray);
    BSTArrayBase_ctor(BGSPayFine_MemberArray_iSize);
    atexit_atonexit(atexit_BGSPayFine_MemberArray);
}
}   // namespace ns_init_BGSPayFine_MemberArray

// @f4 0x142a69db0
namespace ns_init_BGSPickLockEvent_MemberArray {
extern unsigned char BGSPickLockEvent_MemberArray[];
extern unsigned char BGSPickLockEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSPickLockEvent_MemberArray();

void init_BGSPickLockEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSPickLockEvent_MemberArray);
    BSTArrayBase_ctor(BGSPickLockEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSPickLockEvent_MemberArray);
}
}   // namespace ns_init_BGSPickLockEvent_MemberArray

// @f4 0x142a69de0
namespace ns_init_BGSPickPocket_MemberArray {
extern unsigned char BGSPickPocket_MemberArray[];
extern unsigned char BGSPickPocket_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSPickPocket_MemberArray();

void init_BGSPickPocket_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSPickPocket_MemberArray);
    BSTArrayBase_ctor(BGSPickPocket_MemberArray_iSize);
    atexit_atonexit(atexit_BGSPickPocket_MemberArray);
}
}   // namespace ns_init_BGSPickPocket_MemberArray

// @f4 0x142a69e10
namespace ns_init_BGSPlayerGetsFavorEvent_MemberArray {
extern unsigned char BGSPlayerGetsFavorEvent_MemberArray[];
extern unsigned char BGSPlayerGetsFavorEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSPlayerGetsFavorEvent_MemberArray();

void init_BGSPlayerGetsFavorEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSPlayerGetsFavorEvent_MemberArray);
    BSTArrayBase_ctor(BGSPlayerGetsFavorEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSPlayerGetsFavorEvent_MemberArray);
}
}   // namespace ns_init_BGSPlayerGetsFavorEvent_MemberArray

// @f4 0x142a69e40
namespace ns_init_BGSRelationshipChangeRankEvent_MemberArray {
extern unsigned char BGSRelationshipChangeRankEvent_MemberArray[];
extern unsigned char BGSRelationshipChangeRankEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSRelationshipChangeRankEvent_MemberArray();

void init_BGSRelationshipChangeRankEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSRelationshipChangeRankEvent_MemberArray);
    BSTArrayBase_ctor(BGSRelationshipChangeRankEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSRelationshipChangeRankEvent_MemberArray);
}
}   // namespace ns_init_BGSRelationshipChangeRankEvent_MemberArray

// @f4 0x142a69e70
namespace ns_init_BGSRemoveFromPlayerEvent_MemberArray {
extern unsigned char BGSRemoveFromPlayerEvent_MemberArray[];
extern unsigned char BGSRemoveFromPlayerEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSRemoveFromPlayerEvent_MemberArray();

void init_BGSRemoveFromPlayerEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSRemoveFromPlayerEvent_MemberArray);
    BSTArrayBase_ctor(BGSRemoveFromPlayerEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSRemoveFromPlayerEvent_MemberArray);
}
}   // namespace ns_init_BGSRemoveFromPlayerEvent_MemberArray

// @f4 0x142a69ea0
namespace ns_init_BGSScriptEvent_MemberArray {
extern unsigned char BGSScriptEvent_MemberArray[];
extern unsigned char BGSScriptEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSScriptEvent_MemberArray();

void init_BGSScriptEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSScriptEvent_MemberArray);
    BSTArrayBase_ctor(BGSScriptEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSScriptEvent_MemberArray);
}
}   // namespace ns_init_BGSScriptEvent_MemberArray

// @f4 0x142a69ed0
namespace ns_init_BGSServedTime_MemberArray {
extern unsigned char BGSServedTime_MemberArray[];
extern unsigned char BGSServedTime_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSServedTime_MemberArray();

void init_BGSServedTime_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSServedTime_MemberArray);
    BSTArrayBase_ctor(BGSServedTime_MemberArray_iSize);
    atexit_atonexit(atexit_BGSServedTime_MemberArray);
}
}   // namespace ns_init_BGSServedTime_MemberArray

// @f4 0x142a69f00
namespace ns_init_BGSStartQuestEvent_MemberArray {
extern unsigned char BGSStartQuestEvent_MemberArray[];
extern unsigned char BGSStartQuestEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSStartQuestEvent_MemberArray();

void init_BGSStartQuestEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSStartQuestEvent_MemberArray);
    BSTArrayBase_ctor(BGSStartQuestEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSStartQuestEvent_MemberArray);
}
}   // namespace ns_init_BGSStartQuestEvent_MemberArray

// @f4 0x142a69f30
namespace ns_init_BGSTrespassEvent_MemberArray {
extern unsigned char BGSTrespassEvent_MemberArray[];
extern unsigned char BGSTrespassEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTrespassEvent_MemberArray();

void init_BGSTrespassEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSTrespassEvent_MemberArray);
    BSTArrayBase_ctor(BGSTrespassEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSTrespassEvent_MemberArray);
}
}   // namespace ns_init_BGSTrespassEvent_MemberArray

// @f4 0x142a69f60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSMiscEvents {
extern unsigned char EmptyIdentifierSC_BGSMiscEvents[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSMiscEvents()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSMiscEvents, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSMiscEvents

// @f4 0x142a69f70
namespace ns_init_RegisterBGSAddToPlayerInventoryEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSAddToPlayerInventoryEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSAddToPlayerInventoryEvent_uiIndex;

void BGSAddToPlayerInventoryEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Add Item", id "AIPL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerAddItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSAddToPlayerInventoryEvent_CreateMembers();
    BGSAddToPlayerInventoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Add Item", "AIPL", BGSAddToPlayerInventoryEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSAddToPlayerInventoryEvent

// @f4 0x142a69fe0
namespace ns_init_RegisterBGSArrestEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSArrestEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSArrestEvent_uiIndex;

void BGSArrestEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Arrest Event", id "ARRT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterArrestEvent()
{
    MemoryContextScope scope(0x6c);
    BGSArrestEvent_CreateMembers();
    BGSArrestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Arrest Event", "ARRT", BGSArrestEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSArrestEvent

// @f4 0x142a6a050
namespace ns_init_RegisterBGSAttractionObject {
// Thread-local event dispatch guard: save the depth, mark it, dispatch, restore.
// src: reasoned name (TLS slot at .tls+0x9c0 holds the event-dispatch guard value).
extern __declspec(thread) int etMemContextS_2;
extern int BGSAttractionObject_uiIndex;
extern const char BGSAttractionObject_MemberArray[];

void BGSAttractionObject_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* pListener, const char* pEvent, const char* pTag, const void* pData, bool bImmediate);

void init_RegisterBGSAttractionObject()
{
    int previousGuard = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSAttractionObject_CreateMembers();
    void* pListener = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    int status = BGSStoryEventManager_RegisterEvent(pListener, "Attraction Object Event", "AOBJ", BGSAttractionObject_MemberArray, false);
    etMemContextS_2 = previousGuard;
    BGSAttractionObject_uiIndex = status;
}
}   // namespace ns_init_RegisterBGSAttractionObject

// @f4 0x142a6a0c0
namespace ns_init_RegisterBGSBribeNPCEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSBribeNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSBribeNPCEvent_uiIndex;

void BGSBribeNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Bribe", id "BRIB"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterBribeEvent()
{
    MemoryContextScope scope(0x6c);
    BGSBribeNPCEvent_CreateMembers();
    BGSBribeNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Bribe", "BRIB", BGSBribeNPCEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSBribeNPCEvent

// @f4 0x142a6a130
namespace ns_init_RegisterBGSCastMagicEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCastMagicEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCastMagicEvent_uiIndex;

void BGSCastMagicEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Cast Magic Event", id "CAST"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCastMagicEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCastMagicEvent_CreateMembers();
    BGSCastMagicEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Cast Magic Event", "CAST", BGSCastMagicEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSCastMagicEvent

// @f4 0x142a6a1a0
namespace ns_init_RegisterBGSChangeLocationEvent {
struct StoryEventRegistry;
struct StoryEventFields;

extern __declspec(thread) int32_t etMemContextS_2;
extern StoryEventFields BGSChangeLocationEvent_MemberArray;
extern uint32_t BGSChangeLocationEvent_uiIndex;

void BGSChangeLocationEvent_CreateMembers();
StoryEventRegistry* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(StoryEventRegistry*, const char* name, const char* code,
                       StoryEventFields* fields, bool hidden);

void init_RegisterBGSChangeLocationEvent()
{
    int32_t* context = &etMemContextS_2;
    const int32_t previous = etMemContextS_2;
    etMemContextS_2 = 0x6c;

    BGSChangeLocationEvent_CreateMembers();
    StoryEventRegistry* registry = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    const uint32_t eventId = BGSStoryEventManager_RegisterEvent(registry, "Change Location Event", "CLOC",
                                          &BGSChangeLocationEvent_MemberArray, false);

    *context = previous;
    BGSChangeLocationEvent_uiIndex = eventId;
}
}   // namespace ns_init_RegisterBGSChangeLocationEvent

// @f4 0x142a6a210
namespace ns_init_RegisterBGSClearLocationEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSClearLocationEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSClearLocationEvent_uiIndex;

void BGSClearLocationEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Clear Location Event", id "CLRL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterClearLocationEvent()
{
    MemoryContextScope scope(0x6c);
    BGSClearLocationEvent_CreateMembers();
    BGSClearLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Clear Location Event", "CLRL", BGSClearLocationEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSClearLocationEvent

// @f4 0x142a6a280
namespace ns_init_RegisterBGSCraftItemEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCraftItemEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCraftItemEvent_uiIndex;

void BGSCraftItemEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Craft Item", id "CRFT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCraftItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCraftItemEvent_CreateMembers();
    BGSCraftItemEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Craft Item", "CRFT", BGSCraftItemEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSCraftItemEvent

// @f4 0x142a6a2f0
namespace ns_init_RegisterBGSCrimeGoldEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCrimeGoldEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCrimeGoldEvent_uiIndex;

void BGSCrimeGoldEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Crime Gold Event", id "ADCR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCrimeGoldEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCrimeGoldEvent_CreateMembers();
    BGSCrimeGoldEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Crime Gold Event", "ADCR", BGSCrimeGoldEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSCrimeGoldEvent

// @f4 0x142a6a360
namespace ns_init_RegisterBGSCureEvent {
extern __declspec(thread) uint32_t etMemContextS_2; // per-thread memory context id
extern uint32_t BGSCureEvent_uiIndex;
extern char BGSCureEvent_MemberArray[];

void BGSCureEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(void* manager, const char* name, const char* code, void* owner, bool flag);

// src: STRING "Player Cured" (registers the player-cured event under memory context 0x6c)
void RegisterPlayerCuredEvent()
{
    uint32_t savedContext = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSCureEvent_CreateMembers();
    BGSCureEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Cured", "CURE", BGSCureEvent_MemberArray, false);
    etMemContextS_2 = savedContext;
}
}   // namespace ns_init_RegisterBGSCureEvent

// @f4 0x142a6a3d0
namespace ns_init_RegisterBGSDialogueEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSDialogueEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSDialogueEvent_uiIndex;

void BGSDialogueEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Actor Dialogue Event", id "ADIA"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterActorDialogueEvent()
{
    MemoryContextScope scope(0x6c);
    BGSDialogueEvent_CreateMembers();
    BGSDialogueEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Actor Dialogue Event", "ADIA", BGSDialogueEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSDialogueEvent

// @f4 0x142a6a440
namespace ns_init_RegisterBGSDiscoverDeadBodyEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSDiscoverDeadBodyEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSDiscoverDeadBodyEvent_uiIndex;

void BGSDiscoverDeadBodyEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Dead Body", id "DEAD"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterDeadBodyEvent()
{
    MemoryContextScope scope(0x6c);
    BGSDiscoverDeadBodyEvent_CreateMembers();
    BGSDiscoverDeadBodyEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Dead Body", "DEAD", BGSDiscoverDeadBodyEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSDiscoverDeadBodyEvent

// @f4 0x142a6a4b0
namespace ns_init_RegisterBGSEscapeJailEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSEscapeJailEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSEscapeJailEvent_uiIndex;

void BGSEscapeJailEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Escape Jail", id "ESJA"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterEscapeJailEvent()
{
    MemoryContextScope scope(0x6c);
    BGSEscapeJailEvent_CreateMembers();
    BGSEscapeJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Escape Jail", "ESJA", BGSEscapeJailEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSEscapeJailEvent

// @f4 0x142a6a520
namespace ns_init_RegisterBGSFavorEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSFavorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSFavorEvent_uiIndex;

void BGSFavorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Activate Actor", id "AFAV"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerActivateActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSFavorEvent_CreateMembers();
    BGSFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Activate Actor", "AFAV", BGSFavorEvent_MemberArray, true);
}
}   // namespace ns_init_RegisterBGSFavorEvent

// @f4 0x142a6a590
namespace ns_init_RegisterBGSFlatterNPCEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSFlatterNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSFlatterNPCEvent_uiIndex;

void BGSFlatterNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Flatter", id "FLAT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterFlatterEvent()
{
    MemoryContextScope scope(0x6c);
    BGSFlatterNPCEvent_CreateMembers();
    BGSFlatterNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Flatter", "FLAT", BGSFlatterNPCEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSFlatterNPCEvent

// @f4 0x142a6a600
namespace ns_init_RegisterBGSHackTerminal {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSHackTerminal_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSHackTerminal_uiIndex;

void BGSHackTerminal_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Hack Computer", id "HACK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterHackComputerEvent()
{
    MemoryContextScope scope(0x6c);
    BGSHackTerminal_CreateMembers();
    BGSHackTerminal_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Hack Computer", "HACK", BGSHackTerminal_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSHackTerminal

// @f4 0x142a6a670
namespace ns_init_RegisterBGSHelloEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSHelloEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSHelloEvent_uiIndex;

void BGSHelloEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Actor Hello Event", id "AHEL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterActorHelloEvent()
{
    MemoryContextScope scope(0x6c);
    BGSHelloEvent_CreateMembers();
    BGSHelloEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Actor Hello Event", "AHEL", BGSHelloEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSHelloEvent

// @f4 0x142a6a6e0
namespace ns_init_RegisterBGSIncreaseLevelEvent {
// src: reasoned name -- sets a thread-local context before reporting a scripted level change
extern "C" void BGSIncreaseLevelEvent_CreateMembers();
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" int BGSStoryEventManager_RegisterEvent(void* a1, const char* a2, const char* a3, const void* a4, bool a5);

extern "C" __declspec(thread) int etMemContextS_2;
extern "C" int BGSIncreaseLevelEvent_uiIndex;
extern "C" char BGSIncreaseLevelEvent_MemberArray;

int init_RegisterBGSIncreaseLevelEvent()
{
    int old = etMemContextS_2;
    etMemContextS_2 = 0x6c;
    BGSIncreaseLevelEvent_CreateMembers();
    void* ctx = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    int result = BGSStoryEventManager_RegisterEvent(ctx, "Increase Level", "LEVL", &BGSIncreaseLevelEvent_MemberArray, false);
    etMemContextS_2 = old;
    BGSIncreaseLevelEvent_uiIndex = result;
    return result;
}
}   // namespace ns_init_RegisterBGSIncreaseLevelEvent

// @f4 0x142a6a750
namespace ns_init_RegisterBGSInfectionEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSInfectionEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSInfectionEvent_uiIndex;

void BGSInfectionEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Infected", id "INFC"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerInfectedEvent()
{
    MemoryContextScope scope(0x6c);
    BGSInfectionEvent_CreateMembers();
    BGSInfectionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Infected", "INFC", BGSInfectionEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSInfectionEvent

// @f4 0x142a6a7c0
namespace ns_init_RegisterBGSIntimidateNPCEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSIntimidateNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSIntimidateNPCEvent_uiIndex;

void BGSIntimidateNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Intimidate", id "INTM"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterIntimidateEvent()
{
    MemoryContextScope scope(0x6c);
    BGSIntimidateNPCEvent_CreateMembers();
    BGSIntimidateNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Intimidate", "INTM", BGSIntimidateNPCEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSIntimidateNPCEvent

// @f4 0x142a6a830
namespace ns_init_RegisterBGSIronSights {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSIronSights_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSIronSights_uiIndex;

void BGSIronSights_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Iron Sights", id "IRON"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterIronSightsEvent()
{
    MemoryContextScope scope(0x6c);
    BGSIronSights_CreateMembers();
    BGSIronSights_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Iron Sights", "IRON", BGSIronSights_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSIronSights

// @f4 0x142a6a8a0
namespace ns_init_RegisterBGSJailEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSJailEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSJailEvent_uiIndex;

void BGSJailEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Jail Event", id "JAIL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterJailEvent()
{
    MemoryContextScope scope(0x6c);
    BGSJailEvent_CreateMembers();
    BGSJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Jail Event", "JAIL", BGSJailEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSJailEvent

// @f4 0x142a6a910
namespace ns_init_RegisterBGSLocationLoadedStoryEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSLocationLoadedStoryEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSLocationLoadedStoryEvent_uiIndex;

void BGSLocationLoadedStoryEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Location Loaded", id "LCLD"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterLocationLoadedEvent()
{
    MemoryContextScope scope(0x6c);
    BGSLocationLoadedStoryEvent_CreateMembers();
    BGSLocationLoadedStoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Location Loaded", "LCLD", BGSLocationLoadedStoryEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSLocationLoadedStoryEvent

// @f4 0x142a6a980
namespace ns_init_RegisterBGSNewVoicePowerEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSNewVoicePowerEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSNewVoicePowerEvent_uiIndex;

void BGSNewVoicePowerEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("New Voice Power", id "NVPE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterNewVoicePowerEvent()
{
    MemoryContextScope scope(0x6c);
    BGSNewVoicePowerEvent_CreateMembers();
    BGSNewVoicePowerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "New Voice Power", "NVPE", BGSNewVoicePowerEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSNewVoicePowerEvent

// @f4 0x142a6a9f0
namespace ns_init_RegisterBGSOnActorAttachEvent {
class StoryEventRegistry;
class StoryEventDescription;

extern __declspec(thread) uint32_t etMemContextS_2;
extern StoryEventDescription BGSOnActorAttachEvent_MemberArray;
extern uint32_t BGSOnActorAttachEvent_uiIndex;

void BGSOnActorAttachEvent_CreateMembers();
StoryEventRegistry* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(StoryEventRegistry* registry, const char* name, const char* tag,
                      StoryEventDescription* description, bool option);

// src: string "On Actor Attach" and its OAAT event tag.
void RegisterOnActorAttachStoryEvent()
{
    const uint32_t previousMemoryContext = etMemContextS_2;
    etMemContextS_2 = 0x6c;

    BGSOnActorAttachEvent_CreateMembers();
    StoryEventRegistry* registry = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    const uint32_t eventId = BGSStoryEventManager_RegisterEvent(registry, "On Actor Attach", "OAAT", &BGSOnActorAttachEvent_MemberArray, false);

    etMemContextS_2 = previousMemoryContext;
    BGSOnActorAttachEvent_uiIndex = eventId;
}
}   // namespace ns_init_RegisterBGSOnActorAttachEvent

// @f4 0x142a6aa60
namespace ns_init_RegisterBGSPayFine {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPayFine_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPayFine_uiIndex;

void BGSPayFine_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Pay Fine Event", id "PFIN"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPayFineEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPayFine_CreateMembers();
    BGSPayFine_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Pay Fine Event", "PFIN", BGSPayFine_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSPayFine

// @f4 0x142a6aad0
namespace ns_init_RegisterBGSPickLockEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPickLockEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPickLockEvent_uiIndex;

void BGSPickLockEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Lock Pick", id "LOCK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterLockPickEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPickLockEvent_CreateMembers();
    BGSPickLockEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Lock Pick", "LOCK", BGSPickLockEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSPickLockEvent

// @f4 0x142a6ab40
namespace ns_init_RegisterBGSPickPocket {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPickPocket_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPickPocket_uiIndex;

void BGSPickPocket_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("PickPocket", id "PICK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPickPocketEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPickPocket_CreateMembers();
    BGSPickPocket_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "PickPocket", "PICK", BGSPickPocket_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSPickPocket

// @f4 0x142a6abb0
namespace ns_init_RegisterBGSPlayerGetsFavorEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPlayerGetsFavorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPlayerGetsFavorEvent_uiIndex;

void BGSPlayerGetsFavorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Recieves Favor", id "PRFV"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerRecievesFavorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPlayerGetsFavorEvent_CreateMembers();
    BGSPlayerGetsFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Recieves Favor", "PRFV", BGSPlayerGetsFavorEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSPlayerGetsFavorEvent

// @f4 0x142a6ac20
namespace ns_init_RegisterBGSRelationshipChangeRankEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSRelationshipChangeRankEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSRelationshipChangeRankEvent_uiIndex;

void BGSRelationshipChangeRankEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Change Relationship Rank", id "CHRR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterChangeRelationshipRankEvent()
{
    MemoryContextScope scope(0x6c);
    BGSRelationshipChangeRankEvent_CreateMembers();
    BGSRelationshipChangeRankEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Change Relationship Rank", "CHRR", BGSRelationshipChangeRankEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSRelationshipChangeRankEvent

// @f4 0x142a6ac90
namespace ns_init_RegisterBGSRemoveFromPlayerEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSRemoveFromPlayerEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSRemoveFromPlayerEvent_uiIndex;

void BGSRemoveFromPlayerEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Remove Item", id "REMP"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerRemoveItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSRemoveFromPlayerEvent_CreateMembers();
    BGSRemoveFromPlayerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Remove Item", "REMP", BGSRemoveFromPlayerEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSRemoveFromPlayerEvent

// @f4 0x142a6ad00
namespace ns_init_RegisterBGSScriptEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSScriptEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSScriptEvent_uiIndex;

void BGSScriptEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Script Event", id "SCPT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterScriptEvent()
{
    MemoryContextScope scope(0x6c);
    BGSScriptEvent_CreateMembers();
    BGSScriptEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Script Event", "SCPT", BGSScriptEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSScriptEvent

// @f4 0x142a6ad70
namespace ns_init_RegisterBGSServedTime {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSServedTime_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSServedTime_uiIndex;

void BGSServedTime_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Served Time", id "STIJ"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterServedTimeEvent()
{
    MemoryContextScope scope(0x6c);
    BGSServedTime_CreateMembers();
    BGSServedTime_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Served Time", "STIJ", BGSServedTime_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSServedTime

// @f4 0x142a6ade0
namespace ns_init_RegisterBGSStartQuestEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSStartQuestEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSStartQuestEvent_uiIndex;

void BGSStartQuestEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Quest Start", id "QSTR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterQuestStartEvent()
{
    MemoryContextScope scope(0x6c);
    BGSStartQuestEvent_CreateMembers();
    BGSStartQuestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Quest Start", "QSTR", BGSStartQuestEvent_MemberArray, true);
}
}   // namespace ns_init_RegisterBGSStartQuestEvent

// @f4 0x142a6ae50
namespace ns_init_RegisterBGSTrespassEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSTrespassEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSTrespassEvent_uiIndex;

void BGSTrespassEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trespass Actor Event", id "TRES"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTrespassActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSTrespassEvent_CreateMembers();
    BGSTrespassEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Trespass Actor Event", "TRES", BGSTrespassEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSTrespassEvent

// @f4 0x142bc0380
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSMiscEvents {
struct HandleObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t state;
};

extern HandleEntry BSTSingletonSDMBase_pinstanceS_3;

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSMiscEvents()
{

    int32_t remaining = 0x1fffff;
    HandleEntry* entry = &BSTSingletonSDMBase_pinstanceS_3;
    for (; remaining >= 0; --remaining)
    {
        HandleObject* object = (--entry)->object;
        if (object && ((_InterlockedDecrement(&object->referenceState) & 0x3ff) == 0))
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSMiscEvents

// @f4 0x142bc0400
namespace ns_atexit_BGSAddToPlayerInventoryEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAddToPlayerInventoryEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSAddToPlayerInventoryEvent_MemberArray() {
    if (BGSAddToPlayerInventoryEvent_MemberArray.allocator.data) {
        uint32_t size = BGSAddToPlayerInventoryEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAddToPlayerInventoryEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAddToPlayerInventoryEvent_MemberArray.allocator.Deallocate();
        BGSAddToPlayerInventoryEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAddToPlayerInventoryEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAddToPlayerInventoryEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSAddToPlayerInventoryEvent_MemberArray

// @f4 0x142bc04c0
namespace ns_atexit_BGSArrestEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSArrestEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSArrestEvent_MemberArray() {
    if (BGSArrestEvent_MemberArray.allocator.data) {
        uint32_t size = BGSArrestEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSArrestEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSArrestEvent_MemberArray.allocator.Deallocate();
        BGSArrestEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSArrestEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSArrestEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSArrestEvent_MemberArray

// @f4 0x142bc0580
namespace ns_atexit_BGSAttractionObject_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAttractionObject_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSAttractionObject_MemberArray() {
    if (BGSAttractionObject_MemberArray.allocator.data) {
        uint32_t size = BGSAttractionObject_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAttractionObject_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAttractionObject_MemberArray.allocator.Deallocate();
        BGSAttractionObject_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAttractionObject_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAttractionObject_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSAttractionObject_MemberArray

// @f4 0x142bc0640
namespace ns_atexit_BGSBribeNPCEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSBribeNPCEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSBribeNPCEvent_MemberArray() {
    if (BGSBribeNPCEvent_MemberArray.allocator.data) {
        uint32_t size = BGSBribeNPCEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSBribeNPCEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSBribeNPCEvent_MemberArray.allocator.Deallocate();
        BGSBribeNPCEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSBribeNPCEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSBribeNPCEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSBribeNPCEvent_MemberArray

// @f4 0x142bc0700
namespace ns_atexit_BGSCastMagicEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCastMagicEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSCastMagicEvent_MemberArray() {
    if (BGSCastMagicEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCastMagicEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCastMagicEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCastMagicEvent_MemberArray.allocator.Deallocate();
        BGSCastMagicEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCastMagicEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCastMagicEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSCastMagicEvent_MemberArray

// @f4 0x142bc07c0
namespace ns_atexit_BGSChangeLocationEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSChangeLocationEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSChangeLocationEvent_MemberArray() {
    if (BGSChangeLocationEvent_MemberArray.allocator.data) {
        uint32_t size = BGSChangeLocationEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSChangeLocationEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSChangeLocationEvent_MemberArray.allocator.Deallocate();
        BGSChangeLocationEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSChangeLocationEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSChangeLocationEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSChangeLocationEvent_MemberArray

// @f4 0x142bc0880
namespace ns_atexit_BGSClearLocationEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSClearLocationEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSClearLocationEvent_MemberArray() {
    if (BGSClearLocationEvent_MemberArray.allocator.data) {
        uint32_t size = BGSClearLocationEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSClearLocationEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSClearLocationEvent_MemberArray.allocator.Deallocate();
        BGSClearLocationEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSClearLocationEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSClearLocationEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSClearLocationEvent_MemberArray

// @f4 0x142bc0940
namespace ns_atexit_BGSCraftItemEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCraftItemEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSCraftItemEvent_MemberArray() {
    if (BGSCraftItemEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCraftItemEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCraftItemEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCraftItemEvent_MemberArray.allocator.Deallocate();
        BGSCraftItemEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCraftItemEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCraftItemEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSCraftItemEvent_MemberArray

// @f4 0x142bc0a00
namespace ns_atexit_BGSCrimeGoldEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCrimeGoldEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSCrimeGoldEvent_MemberArray() {
    if (BGSCrimeGoldEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCrimeGoldEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCrimeGoldEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCrimeGoldEvent_MemberArray.allocator.Deallocate();
        BGSCrimeGoldEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCrimeGoldEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCrimeGoldEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSCrimeGoldEvent_MemberArray

// @f4 0x142bc0ac0
namespace ns_atexit_BGSCureEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCureEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSCureEvent_MemberArray() {
    if (BGSCureEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCureEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCureEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCureEvent_MemberArray.allocator.Deallocate();
        BGSCureEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCureEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCureEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSCureEvent_MemberArray

// @f4 0x142bc0b80
namespace ns_atexit_BGSDialogueEvent_MemberArray {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct CacheEntry
{
    uint64_t key;
    void* allocation;
    size_t length;
};

struct CacheStorage
{
    CacheEntry* entries;
    uint32_t capacity;
};

extern CacheStorage BGSDialogueEvent_MemberArray;
extern uint32_t BGSDialogueEvent_MemberArray_iSize;
void BSTArrayHeapAllocator_Deallocate(CacheStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(CacheStorage* storage);

void atexit_BGSDialogueEvent_MemberArray()
{
    CacheEntry* entry = BGSDialogueEvent_MemberArray.entries;
    if (entry)
    {
        const uint32_t count = BGSDialogueEvent_MemberArray_iSize;
        void* emptyAllocation = 0;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                void* allocation = entry->allocation;
                if (allocation)
                {
                    FreeAllocation(allocation);
                    entry->allocation = emptyAllocation;
                }
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSDialogueEvent_MemberArray);
        BGSDialogueEvent_MemberArray_iSize = 0;
    }
    BSTArrayBase_dtor(&BGSDialogueEvent_MemberArray_iSize);
    BSTArrayHeapAllocator_dtor(&BGSDialogueEvent_MemberArray);
}
}   // namespace ns_atexit_BGSDialogueEvent_MemberArray

// @f4 0x142bc0c40
namespace ns_atexit_BGSDiscoverDeadBodyEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSDiscoverDeadBodyEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSDiscoverDeadBodyEvent_MemberArray() {
    if (BGSDiscoverDeadBodyEvent_MemberArray.allocator.data) {
        uint32_t size = BGSDiscoverDeadBodyEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSDiscoverDeadBodyEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSDiscoverDeadBodyEvent_MemberArray.allocator.Deallocate();
        BGSDiscoverDeadBodyEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSDiscoverDeadBodyEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSDiscoverDeadBodyEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSDiscoverDeadBodyEvent_MemberArray

// @f4 0x142bc0d00
namespace ns_atexit_BGSEscapeJailEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSEscapeJailEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSEscapeJailEvent_MemberArray() {
    if (BGSEscapeJailEvent_MemberArray.allocator.data) {
        uint32_t size = BGSEscapeJailEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSEscapeJailEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSEscapeJailEvent_MemberArray.allocator.Deallocate();
        BGSEscapeJailEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSEscapeJailEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSEscapeJailEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSEscapeJailEvent_MemberArray

// @f4 0x142bc0dc0
namespace ns_atexit_BGSFavorEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSFavorEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSFavorEvent_MemberArray() {
    if (BGSFavorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSFavorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSFavorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSFavorEvent_MemberArray.allocator.Deallocate();
        BGSFavorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSFavorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSFavorEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSFavorEvent_MemberArray

// @f4 0x142bc0e80
namespace ns_atexit_BGSFlatterNPCEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSFlatterNPCEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSFlatterNPCEvent_MemberArray() {
    if (BGSFlatterNPCEvent_MemberArray.allocator.data) {
        uint32_t size = BGSFlatterNPCEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSFlatterNPCEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSFlatterNPCEvent_MemberArray.allocator.Deallocate();
        BGSFlatterNPCEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSFlatterNPCEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSFlatterNPCEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSFlatterNPCEvent_MemberArray

// @f4 0x142bc0f40
namespace ns_atexit_BGSHackTerminal_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSHackTerminal_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSHackTerminal_MemberArray() {
    if (BGSHackTerminal_MemberArray.allocator.data) {
        uint32_t size = BGSHackTerminal_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSHackTerminal_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSHackTerminal_MemberArray.allocator.Deallocate();
        BGSHackTerminal_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSHackTerminal_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSHackTerminal_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSHackTerminal_MemberArray

// @f4 0x142bc1000
namespace ns_atexit_BGSHelloEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSHelloEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSHelloEvent_MemberArray() {
    if (BGSHelloEvent_MemberArray.allocator.data) {
        uint32_t size = BGSHelloEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSHelloEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSHelloEvent_MemberArray.allocator.Deallocate();
        BGSHelloEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSHelloEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSHelloEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSHelloEvent_MemberArray

// @f4 0x142bc10c0
namespace ns_atexit_BGSIncreaseLevelEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSIncreaseLevelEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSIncreaseLevelEvent_MemberArray() {
    if (BGSIncreaseLevelEvent_MemberArray.allocator.data) {
        uint32_t size = BGSIncreaseLevelEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSIncreaseLevelEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSIncreaseLevelEvent_MemberArray.allocator.Deallocate();
        BGSIncreaseLevelEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSIncreaseLevelEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSIncreaseLevelEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSIncreaseLevelEvent_MemberArray

// @f4 0x142bc1180
namespace ns_atexit_BGSInfectionEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSInfectionEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSInfectionEvent_MemberArray() {
    if (BGSInfectionEvent_MemberArray.allocator.data) {
        uint32_t size = BGSInfectionEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSInfectionEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSInfectionEvent_MemberArray.allocator.Deallocate();
        BGSInfectionEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSInfectionEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSInfectionEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSInfectionEvent_MemberArray

// @f4 0x142bc1240
namespace ns_atexit_BGSIntimidateNPCEvent_MemberArray {
struct MemoryManager;
struct CacheEntry
{
    void* key;
    void* data;
    size_t length;
};

struct CacheStorage
{
    CacheEntry* entries;
    uint32_t capacity;
    uint32_t growth;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern CacheStorage BGSIntimidateNPCEvent_MemberArray;
extern uint32_t BGSIntimidateNPCEvent_MemberArray_iSize;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTArrayHeapAllocator_Deallocate(CacheStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(CacheStorage* storage);

inline void FreeCacheData(void* data)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
}

void atexit_BGSIntimidateNPCEvent_MemberArray()
{
    CacheEntry* entry = BGSIntimidateNPCEvent_MemberArray.entries;
    if (entry)
    {
        const uint32_t count = BGSIntimidateNPCEvent_MemberArray_iSize;
        if (count)
        {
            size_t remaining = count;
            do
            {
                void* data = entry->data;
                if (data)
                {
                    FreeCacheData(data);
                    entry->data = 0;
                }
                ++entry;
            }
            while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSIntimidateNPCEvent_MemberArray);
        BGSIntimidateNPCEvent_MemberArray_iSize = 0;
    }

    BSTArrayBase_dtor(&BGSIntimidateNPCEvent_MemberArray_iSize);
    return BSTArrayHeapAllocator_dtor(&BGSIntimidateNPCEvent_MemberArray);
}
}   // namespace ns_atexit_BGSIntimidateNPCEvent_MemberArray

// @f4 0x142bc1300
namespace ns_atexit_BGSIronSights_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSIronSights_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSIronSights_MemberArray() {
    if (BGSIronSights_MemberArray.allocator.data) {
        uint32_t size = BGSIronSights_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSIronSights_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSIronSights_MemberArray.allocator.Deallocate();
        BGSIronSights_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSIronSights_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSIronSights_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSIronSights_MemberArray

// @f4 0x142bc13c0
namespace ns_atexit_BGSJailEvent_MemberArray {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BufferEntry
{
    size_t size;
    void* allocation;
    size_t capacity;
};

extern BufferEntry* BGSJailEvent_MemberArray;
extern uint32_t BGSJailEvent_MemberArray_iSize;

void BSTArrayHeapAllocator_Deallocate(BufferEntry** storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(BufferEntry** storage);

inline void ReleaseEntry(BufferEntry& entry)
{
    void* allocation = entry.allocation;
    if (allocation)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
        entry.allocation = 0;
    }
}

void atexit_BGSJailEvent_MemberArray()
{
    BufferEntry* entry = BGSJailEvent_MemberArray;
    if (entry)
    {
        const uint32_t count = BGSJailEvent_MemberArray_iSize;
        if (count)
        {
            size_t remaining = count;
            do
            {
                ReleaseEntry(*entry++);
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSJailEvent_MemberArray);
        BGSJailEvent_MemberArray_iSize = 0;
    }
    BSTArrayBase_dtor(&BGSJailEvent_MemberArray_iSize);
    BSTArrayHeapAllocator_dtor(&BGSJailEvent_MemberArray);
}
}   // namespace ns_atexit_BGSJailEvent_MemberArray

// @f4 0x142bc1480
namespace ns_atexit_BGSLocationLoadedStoryEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSLocationLoadedStoryEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSLocationLoadedStoryEvent_MemberArray() {
    if (BGSLocationLoadedStoryEvent_MemberArray.allocator.data) {
        uint32_t size = BGSLocationLoadedStoryEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSLocationLoadedStoryEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSLocationLoadedStoryEvent_MemberArray.allocator.Deallocate();
        BGSLocationLoadedStoryEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSLocationLoadedStoryEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSLocationLoadedStoryEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSLocationLoadedStoryEvent_MemberArray

// @f4 0x142bc1540
namespace ns_atexit_BGSNewVoicePowerEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSNewVoicePowerEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSNewVoicePowerEvent_MemberArray() {
    if (BGSNewVoicePowerEvent_MemberArray.allocator.data) {
        uint32_t size = BGSNewVoicePowerEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSNewVoicePowerEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSNewVoicePowerEvent_MemberArray.allocator.Deallocate();
        BGSNewVoicePowerEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSNewVoicePowerEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSNewVoicePowerEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSNewVoicePowerEvent_MemberArray

// @f4 0x142bc1600
namespace ns_atexit_BGSOnActorAttachEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSOnActorAttachEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSOnActorAttachEvent_MemberArray() {
    if (BGSOnActorAttachEvent_MemberArray.allocator.data) {
        uint32_t size = BGSOnActorAttachEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSOnActorAttachEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSOnActorAttachEvent_MemberArray.allocator.Deallocate();
        BGSOnActorAttachEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSOnActorAttachEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSOnActorAttachEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSOnActorAttachEvent_MemberArray

// @f4 0x142bc16c0
namespace ns_atexit_BGSPayFine_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPayFine_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSPayFine_MemberArray() {
    if (BGSPayFine_MemberArray.allocator.data) {
        uint32_t size = BGSPayFine_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPayFine_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPayFine_MemberArray.allocator.Deallocate();
        BGSPayFine_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPayFine_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPayFine_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSPayFine_MemberArray

// @f4 0x142bc1780
namespace ns_atexit_BGSPickLockEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPickLockEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSPickLockEvent_MemberArray() {
    if (BGSPickLockEvent_MemberArray.allocator.data) {
        uint32_t size = BGSPickLockEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPickLockEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPickLockEvent_MemberArray.allocator.Deallocate();
        BGSPickLockEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPickLockEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPickLockEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSPickLockEvent_MemberArray

// @f4 0x142bc1840
namespace ns_atexit_BGSPickPocket_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPickPocket_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSPickPocket_MemberArray() {
    if (BGSPickPocket_MemberArray.allocator.data) {
        uint32_t size = BGSPickPocket_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPickPocket_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPickPocket_MemberArray.allocator.Deallocate();
        BGSPickPocket_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPickPocket_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPickPocket_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSPickPocket_MemberArray

// @f4 0x142bc1900
namespace ns_atexit_BGSPlayerGetsFavorEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPlayerGetsFavorEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSPlayerGetsFavorEvent_MemberArray() {
    if (BGSPlayerGetsFavorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSPlayerGetsFavorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPlayerGetsFavorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPlayerGetsFavorEvent_MemberArray.allocator.Deallocate();
        BGSPlayerGetsFavorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPlayerGetsFavorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPlayerGetsFavorEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSPlayerGetsFavorEvent_MemberArray

// @f4 0x142bc19c0
namespace ns_atexit_BGSRelationshipChangeRankEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSRelationshipChangeRankEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSRelationshipChangeRankEvent_MemberArray() {
    if (BGSRelationshipChangeRankEvent_MemberArray.allocator.data) {
        uint32_t size = BGSRelationshipChangeRankEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSRelationshipChangeRankEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSRelationshipChangeRankEvent_MemberArray.allocator.Deallocate();
        BGSRelationshipChangeRankEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSRelationshipChangeRankEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSRelationshipChangeRankEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSRelationshipChangeRankEvent_MemberArray

// @f4 0x142bc1a80
namespace ns_atexit_BGSRemoveFromPlayerEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSRemoveFromPlayerEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSRemoveFromPlayerEvent_MemberArray() {
    if (BGSRemoveFromPlayerEvent_MemberArray.allocator.data) {
        uint32_t size = BGSRemoveFromPlayerEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSRemoveFromPlayerEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSRemoveFromPlayerEvent_MemberArray.allocator.Deallocate();
        BGSRemoveFromPlayerEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSRemoveFromPlayerEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSRemoveFromPlayerEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSRemoveFromPlayerEvent_MemberArray

// @f4 0x142bc1b40
namespace ns_atexit_BGSScriptEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSScriptEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSScriptEvent_MemberArray() {
    if (BGSScriptEvent_MemberArray.allocator.data) {
        uint32_t size = BGSScriptEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSScriptEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSScriptEvent_MemberArray.allocator.Deallocate();
        BGSScriptEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSScriptEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSScriptEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSScriptEvent_MemberArray

// @f4 0x142bc1c00
namespace ns_atexit_BGSServedTime_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSServedTime_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSServedTime_MemberArray() {
    if (BGSServedTime_MemberArray.allocator.data) {
        uint32_t size = BGSServedTime_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSServedTime_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSServedTime_MemberArray.allocator.Deallocate();
        BGSServedTime_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSServedTime_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSServedTime_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSServedTime_MemberArray

// @f4 0x142bc1cc0
namespace ns_atexit_BGSStartQuestEvent_MemberArray {
struct Entry { void* unk00; void* unk08; void* unk10; };
extern Entry* BGSStartQuestEvent_MemberArray;
extern uint32_t BGSStartQuestEvent_MemberArray_iSize;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_Deallocate(char* heap, void* block, uint8_t aligned);
void MemoryManager_UpdateInitState(char* heap, uint32_t* lock);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_Deallocate(Entry** array);
void BSTArrayHeapAllocator_dtor(Entry** array);
void atexit_BGSStartQuestEvent_MemberArray()
{
    Entry* e = BGSStartQuestEvent_MemberArray;
    if (e) {
        uint32_t n = BGSStartQuestEvent_MemberArray_iSize;
        for (uint32_t i = 0; i < n; ++i) {
            void* block = e[i].unk08;
            if (block) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
                e[i].unk08 = 0;
            }
        }
        BSTArrayHeapAllocator_Deallocate(&BGSStartQuestEvent_MemberArray);
        BGSStartQuestEvent_MemberArray_iSize = 0;
    }
    BSTArrayBase_dtor(&BGSStartQuestEvent_MemberArray_iSize);
    BSTArrayHeapAllocator_dtor(&BGSStartQuestEvent_MemberArray);
}
}   // namespace ns_atexit_BGSStartQuestEvent_MemberArray

// @f4 0x142bc1d80
namespace ns_atexit_BGSTrespassEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSTrespassEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSTrespassEvent_MemberArray() {
    if (BGSTrespassEvent_MemberArray.allocator.data) {
        uint32_t size = BGSTrespassEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSTrespassEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSTrespassEvent_MemberArray.allocator.Deallocate();
        BGSTrespassEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSTrespassEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSTrespassEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSTrespassEvent_MemberArray
