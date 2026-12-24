// Functions of game/ai/custompackages/PatrolPackage in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <type_traits>
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include "BSPointerHandle.h"
#include <float.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "NiPointer.h"

// @f4 0x140f57380
namespace ns_PatrolPackage_lambda_3763db3e_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* PatrolPackage_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_PatrolPackage_lambda_3763db3e_ctor

// @f4 0x140f573a0
namespace ns_PatrolPackage_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PatrolPackage_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PatrolPackage_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_PatrolPackage_lambda_3763db3e_operator_call

// @f4 0x140f573e0
namespace ns_PatrolPackage_lambda_3917b636_ctor {
// PatrolPackage_lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* PatrolPackage_lambda_3917b636_ctor(Self* self, Self* other) {
    self->value = other->value;
    return self;
}
}   // namespace ns_PatrolPackage_lambda_3917b636_ctor

// @f4 0x140f573f0
namespace ns_PatrolPackage_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PatrolPackage_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PatrolPackage_lambda_3917b636_operator_call

// @f4 0x140f57440
namespace ns_PatrolPackage_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PatrolPackage_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PatrolPackage_lambda_4b841932_operator_call

// @f4 0x140f57490
namespace ns_PatrolActorPackageData_ctor {
// The entry's vtable.  src: RTTI (??_7PatrolActorPackageData@@6B@)
extern "C" unsigned char PatrolActorPackageData_vftable[];

// The handle value that means "no object".  src: reasoned name
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

// Allocator and count constructors of the shared array type; they are not part of
// the shared headers yet.  src: BSTArray.h (0x141b10fd0, 0x141b10d00)
extern "C" void* BSTArrayHeapAllocator_ctor(void* p);
extern "C" void* BSTArrayBase_ctor(void* p);

// A handle slot; starts out empty.  src: reasoned name
struct HandleSlot
{
    uint32_t value;   // 0x00
    HandleSlot() : value(0) {}
};

// One array of the package: the allocator block followed by the element count.
// src: reasoned name (BSTArray<T> layout)
struct PackageArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    PackageArray()
    {
        BSTArrayHeapAllocator_ctor(&this->allocator);
        BSTArrayBase_ctor(&this->base);
    }
};

// A patrol package: a flag word, a handle slot and the array of patrol data.
// src: RTTI (class key ??_7PatrolActorPackageData@@6B@)
struct PatrolActorPackageData
{
    void* vtable;        // 0x00
    uint32_t field08;    // 0x08
    uint32_t pad0c;      // 0x0c
    HandleSlot handle;   // 0x10
    uint32_t pad14;      // 0x14
    PackageArray array;  // 0x18

    PatrolActorPackageData();
};

// src: RTTI (class key ??_7PatrolActorPackageData@@6B@)
PatrolActorPackageData::PatrolActorPackageData()
    : vtable(PatrolActorPackageData_vftable)
{
    this->field08 = 0;
    this->handle.value = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_PatrolActorPackageData_ctor

// @f4 0x140f574f0
namespace ns_PatrolActorPackageData_dtor {
extern uint8_t PatrolActorPackageData_vftable[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void ActorPackageData_dtor(uint64_t);
extern void PatrolActorPackageData_ClearReservedPatrolRef(void);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void PatrolActorPackageData_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(PatrolActorPackageData_vftable);
  if (*(char *)(BSTSingletonSDMBase_pinstanceS_TESDataHandler + 0x100d) == '\0') {
    PatrolActorPackageData_ClearReservedPatrolRef();
  }
  if (argument1[3] != 0) {
    *(uint32_t *)(argument1 + 5) = 0;
  }
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)(argument1 + 1) = 5;
  *(uint32_t *)(argument1 + 2) = BSUntypedPointerHandle_21_5_hNull;
  if (argument1[3] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 3));
    *(uint32_t *)(argument1 + 5) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 5));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 3));
  ActorPackageData_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_PatrolActorPackageData_dtor

// @f4 0x140f57590
namespace ns_PatrolActorPackageData_Init {
struct ActionState
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t handle;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
    uint8_t flag35;
    uint8_t unk36;
    uint8_t unk37;
    uint32_t unk38;
};

struct Reference
{
    uint8_t unk00[0x28];
    uint32_t handleBits;
    uint8_t unk2c[0xa4];
    uint8_t unkd0;
};

struct Holder
{
    uint32_t value;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* handle, Reference* reference);
uint8_t PatrolActorPackageData_BuildReferenceArray(ActionState* state, uint32_t* value, uint8_t flag1);
uint8_t PatrolActorPackageData_SetCurrentReference(ActionState* state, int mode, uint8_t flag3);
void PatrolActorPackageData_StartAtNearestPoint(ActionState* state, uint8_t* detail, uint8_t flag1, uint8_t flag3);

uint8_t PatrolActorPackageData_Init(ActionState* state, Reference* reference,
                      Holder* holder, uint8_t flag1, uint8_t flag2, uint8_t flag3)
{
    uint32_t local;
    uint32_t handle;
    if (reference && (reference->handleBits & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&local, reference);
        handle = local;
    }
    state->handle = handle;

    state->flag35 = 1;
    state->unk38 = 0;
    state->unk30 = 0;

    local = holder->value;
    uint8_t result = PatrolActorPackageData_BuildReferenceArray(state, &local, flag1);
    PatrolActorPackageData_SetCurrentReference(state, 0, flag3);
    if (result && flag2)
        PatrolActorPackageData_StartAtNearestPoint(state, &reference->unkd0, flag1, flag3);
    return result;
}
}   // namespace ns_PatrolActorPackageData_Init

// @f4 0x140f57860
namespace ns_PatrolActorPackageData_QHasPatrolPoints {
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    int value;
};

// src: reasoned — tests a dword field for non-zero
bool PatrolActorPackageData_QHasPatrolPoints(Self* self)
{
    return !(self->value == 0);
}
}   // namespace ns_PatrolActorPackageData_QHasPatrolPoints

// @f4 0x140f57870
namespace ns_PatrolActorPackageData_GetCurrentReference {
class ReferenceHandle
{
public:
    uint32_t value;

    ReferenceHandle(const ReferenceHandle& source) : value(source.value) {}
};

extern const ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

struct HandleQueue
{
    std::aligned_storage<0x18, 8>::type queueState;
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
    std::aligned_storage<0xc, 4>::type cursorState;
    uint32_t head;

    ReferenceHandle PatrolActorPackageData_GetCurrentReference() const;
};

ReferenceHandle HandleQueue::PatrolActorPackageData_GetCurrentReference() const
{
    const ReferenceHandle* source;
    if (count)
        source = &entries[head];
    else
        source = &BSUntypedPointerHandle_21_5_hNull;
    return *source;
}
}   // namespace ns_PatrolActorPackageData_GetCurrentReference

// @f4 0x140f578b0
namespace ns_PatrolActorPackageData_GetFutureReference {
struct TESObjectREFR;

template <int IndexBits, int HandleBits>
struct BSUntypedPointerHandle
{
};

template <class T, class H>
struct BSPointerHandle
{
    uint32_t iBits;
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

class PatrolActorPackageData
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFutureReference(unsigned int auiNumberToLookAheadC, bool abAllowLoopC);

private:
    uint8_t pad00[0x18];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* pReferences;
    uint8_t pad20[8];
    unsigned int iSize;
    uint8_t pad2c[4];
    unsigned int iLoopAroundIndex;
    bool bCircularArray;
    bool bPatrolDirection;
    uint8_t pad36[2];
    unsigned int iCurrentReference;
    uint8_t pad3c[4];
};

// src: PC_PDB_2019 0x140f578b0
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PatrolActorPackageData::GetFutureReference(unsigned int auiNumberToLookAheadC, bool abAllowLoopC)
{
    unsigned int index = 0xffffffff;

    if (bCircularArray)
    {
        index = iCurrentReference + auiNumberToLookAheadC;
        if (index >= iSize)
        {
            if (abAllowLoopC)
                index = iLoopAroundIndex + (index - iSize) % (iSize - iLoopAroundIndex);
        }
    }
    else
    {
        bool forward = bPatrolDirection;
        int candidate = forward ? (int)(auiNumberToLookAheadC + iCurrentReference)
                                : (int)(iCurrentReference - auiNumberToLookAheadC);

        if (iSize == 1 && abAllowLoopC)
        {
            index = 0;
        }
        else if ((candidate < 0 || (unsigned int)candidate >= iSize) && abAllowLoopC)
        {
            if (candidate < 0)
                index = (unsigned int)(-1 - candidate);
            else
                index = (unsigned int)candidate - iSize;

            if (((index / (iSize - 1)) & 1) == 0)
                forward = !forward;
            index = index % (iSize - 1) + 1;
            if (!forward)
                index = iSize - index - 1;
        }
    }

    return index < iSize ? pReferences[index] : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_PatrolActorPackageData_GetFutureReference

// @f4 0x140f579c0
namespace ns_PatrolActorPackageData_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class PatrolActorPackageData : public ActorPackageData
{
public:
    // src: PC_PDB_2019
    enum PATROL_STATE
    {
        PATROL_STATE_NONE = 0,
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PATROL_STATE eState;                                            // 08
    float fCurrentTimeAtReference;                                  // 0c
    ActorHandle hActor;                                             // 10
    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> References;    // 18
    uint32_t iLoopAroundIndex;                                      // 30
    bool bCircularArray;                                            // 34
    bool bPatrolDirection;                                          // 35
    uint32_t iCurrentReference;                                     // 38
};

// src: PC_PDB_2019 0x140f579c0
void PatrolActorPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->Write(fCurrentTimeAtReference);
    apSaveGameBuffer->Write(iCurrentReference);
    apSaveGameBuffer->Write(bPatrolDirection);
    apSaveGameBuffer->Write(bCircularArray);
    apSaveGameBuffer->Write(iLoopAroundIndex);
    const BSTArray<ObjectRefHandle, BSTArrayHeapAllocator>* pReferences = &References;
    const uint32_t uiCount = pReferences ? References.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        HandlePointer<TESObjectREFR> spref = LookupHandle((*pReferences)[i]);
        apSaveGameBuffer->SaveFormID(spref.m_pointer, 0);
        if (spref.m_pointer)
            spref.m_pointer->DecRefHandle();
    }
}
}   // namespace ns_PatrolActorPackageData_SaveGame

// @f4 0x140f57b50
namespace ns_PatrolActorPackageData_LoadGame {
// Reads a 32-bit value from the stream.  src: traced callee
extern "C" void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* reader, void* value);

// Resizes the array to the given element count.  src: traced callee
extern "C" void BSTArray_SetSize_BGSProcedureStayAway(void* array, uint32_t newSize);

// Returns the element count that follows the fixed fields.  src: traced callee
extern "C" int32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* reader);

// Reads a block of elements from the stream.  src: traced callee
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* reader, void* target, uint32_t itemSize,
                              uint32_t count);

// The loaded package data.  src: RTTI (PatrolActorPackageData)
struct PatrolActorPackageData {
    uint8_t pad00[8];      // 0x00
    uint32_t field08;      // 0x08
    int32_t field0c;       // 0x0c
    uint8_t pad10[8];      // 0x10
    void* items;           // 0x18
    uint8_t pad20[0x10];   // 0x20
    int32_t field30;       // 0x30
    uint8_t field34;       // 0x34
    uint8_t field35;       // 0x35
    uint8_t pad36[2];      // 0x36
    int32_t field38;       // 0x38
};

// Loads the fixed fields and the trailing array.  src: reasoned name
void PatrolActorPackageData_LoadGame(PatrolActorPackageData* self, void** arg2)
{
    void* reader = *arg2;

    BGSLoadGameBuffer_LoadDataEndian(reader, &self->field08, 4, 4);
    self->field08 = (self->field08 <= 3) ? self->field08 : 0;

    BGSLoadGameBuffer_LoadDataEndian(reader, &self->field0c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &self->field38, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &self->field35, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &self->field34, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &self->field30, 4, 4);

    uint32_t count = (uint32_t)BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    BSTArray_SetSize_BGSProcedureStayAway(&self->items, count);

    if (count != 0) {
        uint64_t offset = 0;
        uint64_t remaining = count;
        do {
            BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(reader, (uint8_t*)self->items + offset);
            offset += 4;
        } while (--remaining != 0);
    }
}
}   // namespace ns_PatrolActorPackageData_LoadGame

// @f4 0x140f57c50
namespace ns_PatrolActorPackageData_InitLoadGame {
class Actor;
class ExtraDataList;

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3ff) == 0) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xa0];
    NiPoint3 position;
    char referenceData[0x24];
    ExtraDataList* extraList;
};
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
template<class T> class NiPointer;
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& rhs) throw() : m_pObject(rhs.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21,5> > CreateHandle(T* apPtr) throw();
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class Actor : public TESObjectREFR {};
class BGSLoadFormData { public: Actor* GetActor() throw(); };
class BGSLoadFormBuffer { public:
    char bufferHeader[0x28];
    BGSLoadFormData loadData;
};
struct ActorPackageLoadFormBuffer { BGSLoadFormBuffer* pBuffer; };
extern void TESObjectREFR_SetTargeted(TESObjectREFR* self, bool abVal) throw();
class ExtraDataList { public: bool SetPatrolRefInUse(TESObjectREFR* apUser) throw(); };
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
static inline ActorHandle GetHandle(Actor* actor) throw() {
    if (actor && !(actor->m_uiRefCount & 0x3ff)) return ActorHandle();
    return BSPointerHandleManagerInterface<Actor,HandleManager>::CreateHandle(actor);
}
struct PatrolReferences : BSTArrayHeapAllocator, BSTArrayBase {
    RefHandle& operator[](unsigned index) throw() { return static_cast<RefHandle*>(data)[index]; }
    void RemoveAt(unsigned index) throw() {
        unsigned count = size - index - 1;
        count = count < 1 ? count : 1;
        MoveItems(data, index, size - count, count, sizeof(RefHandle));
        --size;
    }
};
class PatrolActorPackageData {
public:
    virtual void InitLoadGame(ActorPackageLoadFormBuffer* apActorPackageLoadGameBuffer);
    unsigned eState;
    float fCurrentTimeAtReference;
    ActorHandle hActor;
    PatrolReferences References;
    unsigned iLoopAroundIndex;
    bool bCircularArray, bPatrolDirection;
    unsigned iCurrentReference;
protected:
    bool SetCurrentReference(unsigned aiRefIndex, bool abWaitForOccupiedPoints) throw();
    void StartAtNearestPoint(const NiPoint3& aActorPos, bool abRepeatable, bool abWaitForOccupiedPoints) throw();
};

// src: PC_PDB_2019 0x140f57c50
void PatrolActorPackageData::InitLoadGame(ActorPackageLoadFormBuffer* apActorPackageLoadGameBuffer)
{
    for (unsigned i = 0, count = References.size; i < count; ++i) {
        NiPointer<TESObjectREFR> spref;
        RefManager::GetSmartPointer(References[i], spref);
        if (spref) {
            TESObjectREFR_SetTargeted(spref, true);
        } else {
            iCurrentReference = iCurrentReference ? iCurrentReference - 1 : 0;
            References.RemoveAt(i);
            --i;
            --count;
        }
    }
    Actor* actor = apActorPackageLoadGameBuffer->pBuffer->loadData.GetActor();
    hActor = GetHandle(actor);
    RefHandle actorRef;
    actorRef.iBits = hActor.iBits;
    NiPointer<TESObjectREFR> spactor;
    RefManager::GetSmartPointer(static_cast<const RefHandle&>(actorRef), spactor);
    if (!SetCurrentReference(iCurrentReference, false))
        StartAtNearestPoint(spactor->position, false, false);
    if (References.size && bCircularArray) {
        RefHandle hpatrolRef = References[iCurrentReference];
        NiPointer<TESObjectREFR> sppatrolRef;
        RefManager::GetSmartPointer(hpatrolRef, sppatrolRef);
        if (sppatrolRef) {
            RefHandle user;
            user.iBits = hActor.iBits;
            NiPointer<TESObjectREFR> spUser;
            RefManager::GetSmartPointer(static_cast<const RefHandle&>(user), spUser);
            sppatrolRef->extraList->SetPatrolRefInUse(spUser);
        }
    }
}
}   // namespace ns_PatrolActorPackageData_InitLoadGame

// @f4 0x140f57f20
namespace ns_PatrolActorPackageData_BuildReferenceArray {
class BGSKeyword;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() {}
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  RefHandle GetHandle() throw();
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword) throw();
};
extern void TESObjectREFR_SetTargeted(TESObjectREFR *self, bool abVal) throw();

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
  NiPointer &operator=(T *value) throw() {
    Set(value);
    return *this;
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[]; // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[]; // BSTArrayBase::IAllocatorFunctor vtable
struct HeapFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *Data() const throw() { return static_cast<T *>(this->data); }
  void Clear() throw() {
    if (this->data)
      size = 0;
    size = 0;
  }
  void Push(const T &item) throw() {
    HeapFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        this->capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (&Data()[index]) T(item);
  }
  unsigned Find(const T &item) const throw() {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (Data()[i].value == item.value)
        index = i;
    return index;
  }
  unsigned Add(T &&amValue) throw();
};

class PatrolActorPackageData {
public:
  virtual ~PatrolActorPackageData();
  int eState;
  float fCurrentTimeAtReference;
  unsigned hActor;
  BSTArray<RefHandle, BSTArrayHeapAllocator> References;
  unsigned iLoopAroundIndex;
  bool bCircularArray, bPatrolDirection;
  unsigned iCurrentReference;

protected:
  bool BuildReferenceArray(RefHandle ahCurrentReference, bool abRepeatable);
};

// src: PC_PDB_2019 0x140f57f20
bool PatrolActorPackageData::BuildReferenceArray(RefHandle ahCurrentReference,
                                                 bool abRepeatable) {
  NiPointer<TESObjectREFR> spcurrentReference;
  RefManager::GetSmartPointer(ahCurrentReference, spcurrentReference);
  if (!spcurrentReference.ptr)
    return false;
  bCircularArray = false;
  References.Clear();
  for (;;) {
    TESObjectREFR_SetTargeted(spcurrentReference.ptr, true);
    References.Push(spcurrentReference.ptr->GetHandle());
    spcurrentReference = spcurrentReference.ptr->GetLinkedRef(0);
    if (!spcurrentReference.ptr)
      break;
    unsigned index = References.Find(spcurrentReference.ptr->GetHandle());
    if (index != ~0u) {
      if (!abRepeatable)
        References.Add(spcurrentReference.ptr->GetHandle());
      else {
        bCircularArray = true;
        iLoopAroundIndex = index;
      }
      break;
    }
  }
  return References.size != 0;
}
}   // namespace ns_PatrolActorPackageData_BuildReferenceArray

// @f4 0x140f582a0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_PatrolActorPackageData_StartAtNearestPoint {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
class TESForm;
class ExtraDataList;
struct HandleBase {
  virtual ~HandleBase();
  virtual void deleteThis();
  long refs;
  void release() {
    if (!(_InterlockedDecrement(&refs) & 0x3ff))
      deleteThis();
  }
};
class TESObjectREFR {
public:
  char form[0x20];
  HandleBase handle;
  char objectData[0xa0];
  NiPoint3 position;
  char referenceData[0x24];
  ExtraDataList *extra;
};
struct ObjectPtr {
  TESObjectREFR *ptr;
  ObjectPtr() : ptr(0) {}
  void release() {
    if (ptr)
      ptr->handle.release();
  }
  void operator=(const ObjectPtr &rhs) {
    TESObjectREFR *incoming = rhs.ptr;
    if (ptr != incoming) {
      TESObjectREFR *old = ptr;
      if (incoming)
        _InterlockedIncrement(&incoming->handle.refs);
      ptr = rhs.ptr;
      if (old)
        old->handle.release();
    }
  }
};
struct ScopedObjectPtr : ObjectPtr {
  ~ScopedObjectPtr() { release(); }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &, ObjectPtr &);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(RefHandle &, ObjectPtr &);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(unsigned &, ObjectPtr &);
TESForm *TESObjectREFR_GetSpace(TESObjectREFR *);
bool ExtraDataList_GetPatrolRefCanBeUsedBy(ExtraDataList *, TESObjectREFR *);
struct PatrolActorPackageData {
  void StartAtNearestPoint(const NiPoint3 &aActorPos, bool abRepeatable,
                           bool abWaitForOccupiedPoints);
  void *vtable;  // ActorPackageData base
  int eState;
  float fCurrentTimeAtReference;
  unsigned hActor;
  unsigned *References;  // BSTArray data
  unsigned uiReferencesCapacity;
  unsigned uiReferencesPad;
  unsigned uiReferencesSize;
  unsigned uiReferencesPad2;
  unsigned iLoopAroundIndex;
  bool bCircularArray, bPatrolDirection;
  unsigned iCurrentReference;
};
bool PatrolActorPackageData_SetCurrentReference(PatrolActorPackageData *, unsigned, bool);
// Stand-in for a compiled-out trace condition: the game still reserves and
// zeroes the flag word of a conditional temporary at function entry.
static inline bool TraceEnabled() { return false; }
// src: PC_PDB_2019 0x140f582a0
void PatrolActorPackageData::StartAtNearestPoint(const NiPoint3 &aActorPos,
                                                 bool abRepeatable,
                                                 bool abWaitForOccupiedPoints) {
  if (TraceEnabled() && ScopedObjectPtr().ptr) {
  }
  ObjectPtr spactor;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActor, spactor);
  if (!spactor.ptr)
    return;
  int iCount = uiReferencesSize;
  TESForm *pActorSpace = TESObjectREFR_GetSpace(spactor.ptr);
  unsigned hRef =
      *(uiReferencesSize ? &References[iCurrentReference] : &BSUntypedPointerHandle_21_5_hNull);
  ObjectPtr spsegmentEndRef;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hRef, spsegmentEndRef);
  if (spsegmentEndRef.ptr) {
    const NiPoint3 &point = spsegmentEndRef.ptr->position;
    float nearest = FLT_MAX;

    unsigned best = 0;
    bool bestForward = true, found = false;
    for (int i = 0; i < iCount; ++i) {
      unsigned iPrevious = iCurrentReference;
      bool bPreviousDirection = bPatrolDirection;
      TESObjectREFR *previous = spsegmentEndRef.ptr;
      unsigned iNext = iCurrentReference;
      if (bPatrolDirection) {
        if (++iNext == uiReferencesSize) {
          if (abRepeatable) {
            if (bCircularArray)
              iNext = iLoopAroundIndex;
            else {
              iNext = uiReferencesSize == 1 ? 0 : iNext - 2;
              bPatrolDirection = false;
            }
          } else
            iNext = iCurrentReference;
        }
      } else if (--iNext == ~0u) {
        if (abRepeatable) {
          if (!bCircularArray) {
            iNext = uiReferencesSize == 1 ? 0 : 1;
            bPatrolDirection = true;
          }
        } else
          iNext = 0;
      }
      iCurrentReference = iNext;
      unsigned nextHandle =
          *(uiReferencesSize ? &References[iCurrentReference] : &BSUntypedPointerHandle_21_5_hNull);
      ObjectPtr spnewRef;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(nextHandle, spnewRef);
      ExtraDataList *extra = spnewRef.ptr ? spnewRef.ptr->extra : 0;
      if (!spnewRef.ptr || ExtraDataList_GetPatrolRefCanBeUsedBy(extra, spactor.ptr)) {
        {
          unsigned selected =
              *(uiReferencesSize ? &References[iCurrentReference] : &BSUntypedPointerHandle_21_5_hNull);
          ObjectPtr replacement;
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(selected, replacement);
          spsegmentEndRef = replacement;
          replacement.release();
        }
        if (!spsegmentEndRef.ptr) {
          spnewRef.release();
          break;
        }
        if (pActorSpace == TESObjectREFR_GetSpace(previous)) {
          float x = point.x - aActorPos.x, y = point.y - aActorPos.y;
          float distance = x * x + y * y;
          if (!(distance >= nearest)) {
            nearest = distance;
            best = iPrevious;
            bestForward = bPreviousDirection;
            found = true;
          }
        }
      }
      spnewRef.release();
    }
    if (found) {
      PatrolActorPackageData_SetCurrentReference(this, best, abWaitForOccupiedPoints);
      bPatrolDirection = bestForward;
    }
    bPatrolDirection = true;
    spsegmentEndRef.release();
  }
  spactor.ptr->handle.release();
}
}   // namespace ns_PatrolActorPackageData_StartAtNearestPoint
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140f58640
namespace ns_PatrolPackage_lambda_f0dfc6ba_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PatrolPackage_lambda_f0dfc6ba_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PatrolPackage_lambda_f0dfc6ba_operator_call

// @f4 0x140f586c0
namespace ns_PatrolPackage_lambda_84e7187a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PatrolPackage_lambda_84e7187a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PatrolPackage_lambda_84e7187a_operator_call

// @f4 0x140f58750
namespace ns_PatrolPackage_lambda_1ed5d831_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PatrolPackage_lambda_1ed5d831_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PatrolPackage_lambda_1ed5d831_operator_call

// @f4 0x140f58770
namespace ns_PatrolPackage_lambda_1ed5d831_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool PatrolPackage_lambda_1ed5d831_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_PatrolPackage_lambda_1ed5d831_helper_func_cdecl

// @f4 0x140f587c0
namespace ns_PatrolPackage_lambda_11577cf9_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PatrolPackage_lambda_11577cf9_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PatrolPackage_lambda_11577cf9_operator_call

// @f4 0x140f58810
namespace ns_PatrolPackage_lambda_11577cf9_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PatrolPackage_lambda_11577cf9_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PatrolPackage_lambda_11577cf9_helper_func_cdecl

// @f4 0x140f58870
namespace ns_PatrolActorPackageData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PatrolActorPackageData;

void PatrolActorPackageData_dtor(PatrolActorPackageData* object);  // PatrolActorPackageData's destructor

// src: RTTI (slot 0 of PatrolActorPackageData's vtable, .?AVPatrolActorPackageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PatrolActorPackageData* object, unsigned int flags)
{
    PatrolActorPackageData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PatrolActorPackageData_scalar_deleting_dtor

// @f4 0x140f588d0
namespace ns_PatrolActorPackageData_GetPackageType {
class PatrolActorPackageData;

unsigned int PatrolActorPackageData_GetPackageType(const PatrolActorPackageData*)
{
    return 0xdu;
}
}   // namespace ns_PatrolActorPackageData_GetPackageType

// @f4 0x142ab20c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PatrolPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PatrolPackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PatrolPackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PatrolPackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PatrolPackage

// @f4 0x142ab20f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PatrolPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PatrolPackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PatrolPackage

// @f4 0x142ab2100
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PatrolPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PatrolPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PatrolPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PatrolPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PatrolPackage

// @f4 0x142ab2110
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PatrolPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PatrolPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PatrolPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PatrolPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PatrolPackage

// @f4 0x142ab2120
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PatrolPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PatrolPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PatrolPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PatrolPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PatrolPackage

// @f4 0x142ab2130
namespace ns_init_DEG_15_PatrolPackage {
extern float DEG_1_PatrolPackage;
extern float DEG_15_PatrolPackage;

// Derives one global setting from another at startup.
void init_DEG_15_PatrolPackage()
{
    DEG_15_PatrolPackage = DEG_1_PatrolPackage * 15.0f;
}
}   // namespace ns_init_DEG_15_PatrolPackage

// @f4 0x142ab2150
namespace ns_init_DEG_1_PatrolPackage {
extern float DEG_TO_RAD_PatrolPackage;
extern float DEG_1_PatrolPackage;

void init_DEG_1_PatrolPackage()
{
    DEG_1_PatrolPackage = DEG_TO_RAD_PatrolPackage;
}
}   // namespace ns_init_DEG_1_PatrolPackage

// @f4 0x142ab2170
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PatrolPackage {
extern unsigned char EmptyIdentifierSC_PatrolPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PatrolPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PatrolPackage, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PatrolPackage

// @f4 0x142ab2180
namespace ns_init_bhkConvert_fBS2HkScaleSC_PatrolPackage {
extern float fHk2BSScaleSC_PatrolPackage;
extern float fBS2HkScaleSC_PatrolPackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PatrolPackage()
{
    fBS2HkScaleSC_PatrolPackage = 1.0f / fHk2BSScaleSC_PatrolPackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PatrolPackage

// @f4 0x142ab21a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PatrolPackage {
extern float DEG_15_PatrolPackage;
extern float fMaxAngleToConsiderForwardC_PatrolPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PatrolPackage()
{
    fMaxAngleToConsiderForwardC_PatrolPackage = DEG_15_PatrolPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PatrolPackage

// @f4 0x142ab21c0
namespace ns_init_Movement_Constants_fSmallAngleS_PatrolPackage {
extern float DEG_1_PatrolPackage;
extern float fSmallAngleS_PatrolPackage;

void init_Movement_Constants_fSmallAngleS_PatrolPackage()
{
    fSmallAngleS_PatrolPackage = DEG_1_PatrolPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PatrolPackage

// @f4 0x142ab21e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PatrolPackage {
extern float DEG_1_PatrolPackage;
extern float fSmallAngleSpeedS_PatrolPackage;

void init_Movement_Constants_fSmallAngleSpeedS_PatrolPackage()
{
    fSmallAngleSpeedS_PatrolPackage = DEG_1_PatrolPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PatrolPackage

// @f4 0x142ab2200
namespace ns_init_bhkConvert_vBS2HkScaleSC_PatrolPackage {
extern float fBS2HkScaleSC_PatrolPackage;
extern float vBS2HkScaleSC_PatrolPackage;
extern float vBS2HkScaleSC_m128_f32_1_PatrolPackage;
extern float vBS2HkScaleSC_m128_f32_2_PatrolPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PatrolPackage()
{
    vBS2HkScaleSC_PatrolPackage = fBS2HkScaleSC_PatrolPackage;
    vBS2HkScaleSC_m128_f32_1_PatrolPackage = fBS2HkScaleSC_PatrolPackage;
    vBS2HkScaleSC_m128_f32_2_PatrolPackage = fBS2HkScaleSC_PatrolPackage;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PatrolPackage

// @f4 0x142ab2230
namespace ns_init_bhkConvert_vHk2BSScaleSC_PatrolPackage {
extern float fHk2BSScaleSC_PatrolPackage;
extern float vHk2BSScaleSC_PatrolPackage;
extern float vHk2BSScaleSC_m128_f32_1_PatrolPackage;
extern float vHk2BSScaleSC_m128_f32_2_PatrolPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PatrolPackage()
{
    vHk2BSScaleSC_PatrolPackage = fHk2BSScaleSC_PatrolPackage;
    vHk2BSScaleSC_m128_f32_1_PatrolPackage = fHk2BSScaleSC_PatrolPackage;
    vHk2BSScaleSC_m128_f32_2_PatrolPackage = fHk2BSScaleSC_PatrolPackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PatrolPackage

// @f4 0x142be6900
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PatrolPackage {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PatrolPackage()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PatrolPackage

// @f4 0x142be6960
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PatrolPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PatrolPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PatrolPackage

// @f4 0x142be6970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PatrolPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PatrolPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PatrolPackage

// @f4 0x142be6980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PatrolPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PatrolPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PatrolPackage
