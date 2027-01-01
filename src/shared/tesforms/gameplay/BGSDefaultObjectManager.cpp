// Functions of shared/tesforms/gameplay/BGSDefaultObjectManager in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/DispatchObject.h"
#include "BSTSingletonImplicit.h"
#include "types/ScrapHeap.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

// @f4 0x1404a8e20  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:36
namespace ns_DefaultObjectsReadyEvent_RegisterSink {
struct Object;
struct Owner;
Owner* DefaultObjectsReadyEvent_QEventSource(Object* object);
void BSTEventSource_DefaultObjectsReadyEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DefaultObjectsReadyEvent_RegisterSink(Object* apSink)
{
    BSTEventSource_DefaultObjectsReadyEvent_Event_RegisterSink(DefaultObjectsReadyEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_DefaultObjectsReadyEvent_RegisterSink

// @f4 0x1404a8e50  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:41
struct Object;
struct Owner;
Owner* DefaultObjectsReadyEvent_QEventSource(Object* object);
void BSTEventSource_DefaultObjectsReadyEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DefaultObjectsReadyEvent_UnregisterSink(Object* apSink)
{
    BSTEventSource_DefaultObjectsReadyEvent_Event_UnregisterSink(DefaultObjectsReadyEvent_QEventSource(apSink), apSink);
}

// @f4 0x1404a8e80  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:508
namespace ns_BGSDefaultObjectManager_ctor {
extern "C" void* BGSDefaultObjectManager_vftable;
extern "C" void TESForm_ctor(void* self);
extern "C" void TESForm_SetFormID(void* self, int a, uint8_t b);
extern "C" void* memset_2(void* dest, int value, size_t count);

struct BGSDefaultObjectManager {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x5];
    uint8_t unk20[0xc50];
    uint8_t unkc70[0x18a];
};

extern "C" BGSDefaultObjectManager* BGSDefaultObjectManager_ctor(BGSDefaultObjectManager* self)
{
    TESForm_ctor(self);
    self->vtable = &BGSDefaultObjectManager_vftable;
    self->cFormType = DOBJ_ID;
    TESForm_SetFormID(self, 0x31, 1);
    memset_2(self->unk20, 0, 0xc50);
    memset_2(self->unkc70, 0, 0x18a);
    return self;
}
}   // namespace ns_BGSDefaultObjectManager_ctor

// @f4 0x1404a8ee0  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:522
namespace ns_BGSDefaultObjectManager_dtor {
extern const char BGSDefaultObjectManager_vftable[];
void TESForm_dtor(DispatchObject* self);

void BGSDefaultObjectManager_dtor(DispatchObject* self)
{
    self->dispatch = BGSDefaultObjectManager_vftable;
    TESForm_dtor(self);
}
}   // namespace ns_BGSDefaultObjectManager_dtor

// @f4 0x1404a8f00  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:542
namespace ns_BGSDefaultObjectManager_Load {
enum ChunkID
{
    CHUNK_DNAM = 0x4D414E44,
};


class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();                                   // GetThreadScrapHeap
};

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_actualChunkSize;   // 2b8
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

// src: modding community (CommonLibF4 DEFAULT_OBJECT_DATA)
struct DEFAULT_OBJECT_DATA
{
    const char* name;           // 00
    uint8_t type;               // 08
    uint32_t uniqueID;          // 0c
    uint32_t doType;            // 10
    const char* newObjectName;  // 18
};

extern DEFAULT_OBJECT_DATA pDefaultObjectData[];                       // the default object table (394 entries)

const uint32_t DEFAULT_OBJECT_COUNT = 0x18a;

// One DNAM entry as stored in the file.  src: reasoned name
struct DefaultObjectEntry
{
    uint32_t uniqueID;          // 00
    uint32_t formID;            // 04
};


// src: PC_PDB_2019
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    virtual bool Load(TESFile* apFile);

    TESForm* pObjectArray[DEFAULT_OBJECT_COUNT];        // 20
    bool pObjectInitArray[DEFAULT_OBJECT_COUNT];        // c70
};

// src: PC_PDB_2019 (BGSDefaultObjectManager::Load)
bool BGSDefaultObjectManager::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != DOBJ_ID)
        return false;
    LoadForm(apFile);
    TESForm_SetInitialized(false);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        if (chunk == CHUNK_DNAM) {
            const uint32_t uifilesize = apFile->m_actualChunkSize;
            const uint32_t count = uifilesize / sizeof(DefaultObjectEntry);
            DefaultObjectEntry* pdataarray = (DefaultObjectEntry*)GetMemoryManager().GetThreadScrapHeap()->Allocate(uifilesize, 8);
            apFile->GetChunkData(pdataarray, uifilesize);
            for (uint32_t i = 0; i < count; ++i) {
                const uint32_t key = pdataarray[i].uniqueID;
                uint32_t index = i;
                if (key) {
                    if (pDefaultObjectData[index].uniqueID != key) {
                        index = DEFAULT_OBJECT_COUNT;
            const DEFAULT_OBJECT_DATA* pData = pDefaultObjectData;
                        uint32_t j = 0;
                        do {
                            if (index != DEFAULT_OBJECT_COUNT)
                                break;
                            if (pData->uniqueID == key)
                                index = j;
                            ++j;
                            ++pData;
                        } while (j < DEFAULT_OBJECT_COUNT);
                    }
                    if (index != DEFAULT_OBJECT_COUNT) {
                        TESForm::AddCompileIndex(pdataarray[i].formID, apFile);
                        pObjectArray[index] = (TESForm*)(uintptr_t)pdataarray[i].formID;
                        pObjectInitArray[index] = false;
                    }
                }
            }
            GetMemoryManager().GetThreadScrapHeap()->Deallocate(pdataarray);
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    TESForm_SetInitialized(false);
    return true;
}
}   // namespace ns_BGSDefaultObjectManager_Load

// @f4 0x1404a90e0  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:528
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" void BGSDefaultObjectManager_ClearAllData(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    memset_2(p + 0x20, 0, 0xC50);
    memset_2(p + 0xC70, 0, 0x18A);
}

// @f4 0x1404a9120  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:648
namespace ns_BGSDefaultObjectManager_InitItemImpl {
struct Form
{
    void* vtable;
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;

    bool IsLinked() const { return ((iFormFlags >> 3) & 1) != 0; }
};

struct DefaultObject : Form
{
    Form* object;
};

union DefaultObjectLink
{
    uint32_t formId;
    Form* form;
};

const uint32_t defaultObjectCount = 394;

struct DefaultObjectDescription
{
    uint8_t type;
    uint32_t category;
    const char* description;
    const char* editorId;
    const char* displayName;
};

struct BGSDefaultObjectManager : Form
{
    DefaultObjectLink pObjectArray[defaultObjectCount];
    bool pObjectInitArray[defaultObjectCount];

    void BGSDefaultObjectManager_InitItemImpl();
};

struct DefaultObjectBindings;

extern DefaultObjectDescription pDefaultObjectData_0_eType[defaultObjectCount];
Form* TESForm_GetFormByNumericID(uint32_t formId);
Form* TESForm_GetFormByEditorID_char(const char* editorId);
Form* BGSAudio_GetSoundDescriptor_uint(uint32_t formId);
void TESForm_SetInitialized(Form* form, bool linked);
DefaultObjectBindings* DefaultObjectsReadyEvent_QEventSource();
struct Event
{
    bool changed;
};

void BSTEventSource_DefaultObjectsReadyEvent_Event_Notify(DefaultObjectBindings* bindings, Event* changes);

void BGSDefaultObjectManager::BGSDefaultObjectManager_InitItemImpl()
{
    if (!IsLinked())
    {
        const DefaultObjectDescription* descriptions = pDefaultObjectData_0_eType;
        for (size_t index = 0; index < defaultObjectCount; ++index, ++descriptions)
        {
            if (!pObjectInitArray[index])
            {
                DefaultObjectLink& object = pObjectArray[index];
                const DefaultObjectDescription& description = *descriptions;
                Form* form = object.form = TESForm_GetFormByNumericID(object.formId);
                if (form && form->cFormType != description.type)
                {
                    if (form->cFormType == 0x12)
                        object.form = BGSAudio_GetSoundDescriptor_uint(form->iFormID);
                    else
                        object.form = 0;
                }

                pObjectInitArray[index] = true;
                if (description.editorId)
                {
                    Form* binding = TESForm_GetFormByEditorID_char(description.editorId);
                    if (binding && binding->cFormType == 0x6f && binding->iFormID == 0)
                        static_cast<DefaultObject*>(binding)->object = object.form;
                }
            }
        }

        TESForm_SetInitialized(this, true);
        Event changes = {};
        BSTEventSource_DefaultObjectsReadyEvent_Event_Notify(DefaultObjectsReadyEvent_QEventSource(), &changes);
    }
}
}   // namespace ns_BGSDefaultObjectManager_InitItemImpl

// @f4 0x1404a92a0  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:29
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_DefaultObjectsReadyEvent_QEventSource {
// plain data here: this function runs the constructors or destructors itself
struct BSSpinLock { uint32_t owningThread; volatile uint32_t lockCount; };
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct BSTEventSource_DefaultObjectsReadyEvent_Event {
    EventLockState mLock;
    EventSinkList pSinksA;
    EventSinkList pPendingRegistersA;
    EventSinkList pPendingUnregistersA;
    int8_t cNotifying;

    void Initialize()
    {
        mLock.Reset();
        pSinksA.Initialize();
        pPendingRegistersA.Initialize();
        pPendingUnregistersA.Initialize();
        cNotifying = 0;
    }
};
#endif

extern BSTEventSource_DefaultObjectsReadyEvent_Event evtSource_BGSDefaultObjectManager;
extern uint32_t S2_BGSDefaultObjectManager;
extern void atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

BSTEventSource_DefaultObjectsReadyEvent_Event* DefaultObjectsReadyEvent_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S2_BGSDefaultObjectManager & initialized) == 0) {
        S2_BGSDefaultObjectManager |= initialized;
        evtSource_BGSDefaultObjectManager.Initialize();
        atexit_atonexit(&atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_BGSDefaultObjectManager;
}
}   // namespace ns_DefaultObjectsReadyEvent_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404a9370  bscore/bstarrayalg.h:197
namespace ns_Find_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTEventSink<DefaultObjectsReadyEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDefaultObjectsReadyEvent_Event* a, const BSTEventSinkDefaultObjectsReadyEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& arArray, BSTEventSinkDefaultObjectsReadyEvent_Event*& arValue, uint32_t aiStartIndex, BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor

// @f4 0x1404a93c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DefaultObjectsReadyEvent_Event {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_DefaultObjectsReadyEvent_Event(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& arArray, BSTEventSinkDefaultObjectsReadyEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DefaultObjectsReadyEvent_Event

// @f4 0x1404a9410  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTEventSink<DefaultObjectsReadyEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDefaultObjectsReadyEvent_Event* a, const BSTEventSinkDefaultObjectsReadyEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& arArray, BSTEventSinkDefaultObjectsReadyEvent_Event*& arValue, BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor

// @f4 0x1404a9470  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DefaultObjectsReadyEvent_Event {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_DefaultObjectsReadyEvent_Event(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& arArray, BSTEventSinkDefaultObjectsReadyEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DefaultObjectsReadyEvent_Event

// @f4 0x1404a94d0  bscore/BSTArray.inl:43
namespace DefaultObjectsReadyEvent { struct Event; }
template BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x1404a9510  bscore/bstevent.h:126
// The array halves' constructors.  src: BSTArray.h note
namespace DefaultObjectsReadyEvent { struct Event; }
template BSTEventSource<DefaultObjectsReadyEvent::Event>::BSTEventSource();

// @f4 0x1404a9590  bscore/BSTArray.inl:155
namespace DefaultObjectsReadyEvent { struct Event; }
template BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1404a95f0
namespace DefaultObjectsReadyEvent { struct Event; }
template BSTEventSource<DefaultObjectsReadyEvent::Event>::~BSTEventSource();

// @f4 0x1404a96f0
namespace ns_BGSDefaultObjectManager_scalar_deleting_dtor {
extern const void* const BGSDefaultObjectManager_vftable[];
void TESForm_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSDefaultObjectManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSDefaultObjectManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSDefaultObjectManager_vftable;
    TESForm_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSDefaultObjectManager_scalar_deleting_dtor

// @f4 0x1404a9750  bscore/BSTArray.inl:584
template<class T0> class BSTEventSink;
namespace DefaultObjectsReadyEvent { struct Event; }
template unsigned int BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>::Add(BSTEventSink<DefaultObjectsReadyEvent::Event>* const&);

// @f4 0x1404a97b0  bscore/BSTArray.inl:731
template<class T0> class BSTEventSink;
namespace DefaultObjectsReadyEvent { struct Event; }
template unsigned int BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404a97f0  bscore/BSTArray.inl:1188
template<class T0> class BSTEventSink;
namespace DefaultObjectsReadyEvent { struct Event; }
template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1404a9820  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template<class T0> class BSTEventSink;
namespace DefaultObjectsReadyEvent { struct Event; }
template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x1404a9830  bscore/BSTArray.inl:1478
template<class T0> class BSTEventSink;
namespace DefaultObjectsReadyEvent { struct Event; }
template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1404a9860  bscore/bstevent.h:207
namespace DefaultObjectsReadyEvent { struct Event; }
template void BSTEventSource<DefaultObjectsReadyEvent::Event>::Notify(const DefaultObjectsReadyEvent::Event&);

// @f4 0x1404a9b60  bscore/bstevent.h:131
namespace DefaultObjectsReadyEvent { struct Event; }
template void BSTEventSource<DefaultObjectsReadyEvent::Event>::RegisterSink(BSTEventSink<DefaultObjectsReadyEvent::Event>*);

// @f4 0x1404a9d10  bscore/BSTArray.inl:1146
template<class T0> class BSTEventSink;
namespace DefaultObjectsReadyEvent { struct Event; }
template void BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1404a9d70  bscore/bstevent.h:166
namespace DefaultObjectsReadyEvent { struct Event; }
template void BSTEventSource<DefaultObjectsReadyEvent::Event>::UnregisterSink(BSTEventSink<DefaultObjectsReadyEvent::Event>*);

// @f4 0x142b6b8a0
namespace ns_atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_DefaultObjectsReadyEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_BGSDefaultObjectManager;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_BGSDefaultObjectManager;
extern ElementArray evtSource_pSinksA_pBuffer_BGSDefaultObjectManager;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_DefaultObjectsReadyEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_BGSDefaultObjectManager);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_BGSDefaultObjectManager);
    DestroyArray(&evtSource_pSinksA_pBuffer_BGSDefaultObjectManager);
}
}   // namespace ns_atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource
