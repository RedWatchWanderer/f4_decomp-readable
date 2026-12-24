// Functions of shared/tesforms/character/BGSSceneActionConversationBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "TESForm.h"

// @f4 0x1402c0c20
namespace ns_BGSSceneActionConversationBase_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionConversationBase_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_3917b636_operator_call

// @f4 0x1402c0c70
namespace ns_BGSSceneActionConversationBase_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionConversationBase_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionConversationBase_lambda_4b841932_operator_call

// @f4 0x1402c0cc0
namespace ns_BGSSceneActionConversationBase_lambda_3c1ce62d_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSSceneActionConversationBase_lambda_3c1ce62d_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_3c1ce62d_operator_call

// @f4 0x1402c0cf0
namespace ns_BGSSceneActionConversationBase_lambda_3c1ce62d_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSceneActionConversationBase_lambda_3c1ce62d_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_3c1ce62d_helper_func_cdecl

// @f4 0x1402c0d20
namespace ns_BGSSceneActionConversationBase_ctor {
extern const unsigned char BGSSceneActionConversationBase_vftable[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* base);                // src: PDB 1.10.155

// Base subobject of a scene action.  // src: PDB 1.10.155
struct SceneActionBase {
    const void* vftable;          // 0x00
    uint32_t iActorID;            // 0x08
    uint16_t iStartPhase;         // 0x0c
    uint16_t iEndPhase;           // 0x0e
    uint32_t iFlags;              // 0x10
    uint8_t bActive : 1;          // 0x14
    uint8_t bActionComplete : 1;  // 0x14
    uint32_t iUniqueID : 30;      // 0x18
};

// BSTArray<unsigned int, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct __declspec(align(8)) HeadTrackArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BGSSceneActionConversationBase  // src: PDB 1.10.155
struct ConversationAction {
    SceneActionBase base;                  // 0x00
    void* pResponseTopicsA[4];             // 0x20
    void* pResponseSubtypeKeywordsA[4];    // 0x40
    void* pOutputModel;                    // 0x60
    HeadTrackArray iHeadTrackTargetA;      // 0x68
    uint32_t iHeadTargetValue;             // 0x80
    float fHeadTrackChangeTimer;           // 0x84
    void* pCurrentTopic;                   // 0x88
};

// BGSSceneActionConversationBase::BGSSceneActionConversationBase  // src: PDB 1.10.155
ConversationAction* BGSSceneActionConversationBase_ctor(ConversationAction* thisPtr)
{
    HeadTrackArray* headTrack = &thisPtr->iHeadTrackTargetA;
    thisPtr->base.bActive = false;
    thisPtr->base.bActionComplete = false;
    thisPtr->base.iUniqueID = 0;
    thisPtr->base.vftable = BGSSceneActionConversationBase_vftable;
    thisPtr->base.iActorID = 0xFFFFFFFFu;
    thisPtr->base.iFlags = 0;
    thisPtr->base.iStartPhase = 0;
    thisPtr->base.iEndPhase = 0;
    BSTArrayHeapAllocator_ctor(&headTrack->allocator);
    BSTArrayBase_ctor(&headTrack->base);
    thisPtr->iHeadTargetValue = 0;
    thisPtr->fHeadTrackChangeTimer = 0.0f;
    thisPtr->pCurrentTopic = nullptr;
    for (uint32_t i = 0; i < 4; ++i) {
        thisPtr->pResponseTopicsA[i] = nullptr;
        thisPtr->pResponseSubtypeKeywordsA[i] = nullptr;
    }
    thisPtr->pOutputModel = nullptr;
    return thisPtr;
}
}   // namespace ns_BGSSceneActionConversationBase_ctor

// @f4 0x1402c0dc0
namespace ns_BGSSceneActionConversationBase_LoadChunk {
enum ChunkID
{
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_DTID = 0x44495444,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class ScrapHeap
{
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);         // Allocate
    void ScrapHeap_Deallocate(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton

extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern const uint32_t pResponseTopicChunksA[4];                           // topic chunks (PTOP NTOP NETO QTOP)
extern const uint32_t pResponseSubtypeChunksA[4];                           // keyword chunks (VENC PLVD JOUT DALC)

class TESTopic;
class BGSKeyword;

// stand-in: BSTArray<uint32_t> (the template is not in include/ yet)
class DialogueTargetIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t count);                           // resizes the array to count elements

    uint32_t* data_() const { return static_cast<uint32_t*>(data); }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual uint32_t GetType() const;                             // slot 8 (5 = dialogue)

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool LoadConversationChunk(TESFile* file);              // reads one chunk shared by the conversation actions

    TESTopic* m_topics[4];                  // 20 PTOP NTOP NETO QTOP
    BGSKeyword* m_keywords[4];              // 40 VENC PLVD JOUT DALC
    TESTopic* m_onam;                       // 60 ONAM
    DialogueTargetIDArray m_dialogueTargets; // 68 DTID
};

// src: reasoned name (loads the chunks shared by the conversation scene actions; called from their Load)
bool BGSSceneActionConversationBase::LoadConversationChunk(TESFile* file)
{
    bool handled = false;
    const ChunkID chunk = file->TESFile_GetTESChunk();
    for (uint32_t i = 0; !handled && i < 4; ++i) {
        if (chunk == pResponseTopicChunksA[i]) {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_uint(&formID, 4);
            m_topics[i] = (TESTopic*)(uintptr_t)formID;
            handled = true;
        } else if (chunk == pResponseSubtypeChunksA[i]) {
            uint32_t formID = 0;
            file->TESFile_GetChunkData_uint(&formID, 4);
            m_keywords[i] = (BGSKeyword*)(uintptr_t)(formID == 2 ? 0 : formID);
            handled = true;
        }
    }
    if (!handled) {
        if (file->TESFile_GetTESChunk() == CHUNK_ONAM) {
        uint32_t formID = 0;
        if (file->TESFile_GetChunkData_uint(&formID, 4))
            m_onam = (TESTopic*)(uintptr_t)formID;
            handled = true;
        } else if (file->TESFile_GetTESChunk() == CHUNK_DTID && (file->m_formVersion >= 0x42 || GetType() == 5)) {
        const uint32_t count = file->m_chunkSize >> 2;
        if (count) {
            uint32_t* ids = (uint32_t*)GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate(count * sizeof(uint32_t), 8);
            file->TESFile_GetChunkData_uint(ids, count * sizeof(uint32_t));
            m_dialogueTargets.BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(count);
            for (uint32_t i = 0; i < count; ++i)
                m_dialogueTargets.data_()[i] = ids[i];
            GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(ids);
        }
            handled = true;
        }
    }
    return handled;
}
}   // namespace ns_BGSSceneActionConversationBase_LoadChunk

// @f4 0x1402c0fd0
namespace ns_BGSSceneActionConversationBase_InitItem {
class TESFile;
class TESQuest;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                          // looks a form up by its form ID

class BGSScene : public TESForm
{
public:
    uint8_t pad20[0xa8 - 0x20];
    TESQuest* m_parentQuest;    // a8
};

class TESTopic : public TESForm
{
public:
    void TESTopic_SetSceneforTopic(BGSScene* scene);                          // registers the scene with the topic

    uint8_t pad20[0x40 - 0x20];
    TESQuest* m_ownerQuest;     // 40
};

class BGSKeyword : public TESForm
{
};

class BGSSoundOutput : public TESForm
{
};

template <class T>
inline bool FixupForm(T*& form, BGSScene* scene)
{
    uint32_t formID = (uint32_t)(uintptr_t)form;
    if (formID && scene) {
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        return form != 0;
    }
    return true;
}
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    void BGSSceneAction_InitItem(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    TESTopic* m_topics[4];                  // 20 PTOP NTOP NETO QTOP
    BGSKeyword* m_keywords[4];              // 40 VENC PLVD JOUT DALC
    BGSSoundOutput* m_soundOutput;          // 60 ONAM
};

// src: RTTI (vtable slot 2 of BGSSceneActionConversationBase)
void BGSSceneActionConversationBase::InitItem(BGSScene* scene)
{
    uint32_t formID;
    BGSSceneAction_InitItem(scene);
    for (uint32_t i = 0; i < 4; ++i) {
        if (FixupForm(m_topics[i], scene) && m_topics[i]) {
            m_topics[i]->m_ownerQuest = scene->m_parentQuest;
            m_topics[i]->TESTopic_SetSceneforTopic(scene);
        }
        FixupForm(m_keywords[i], scene);
    }
    BGSSoundOutput* output = m_soundOutput;
    if (output) {
        formID = (uint32_t)(uintptr_t)output;
        if (formID && scene) {
            TESForm::AddCompileIndex(formID, scene->GetFile(-1));
            output = dynamic_cast<BGSSoundOutput*>(TESForm_GetFormByNumericID(formID));
        }
        m_soundOutput = output;
    }
}
}   // namespace ns_BGSSceneActionConversationBase_InitItem

// @f4 0x1402c1150
namespace ns_BGSSceneActionConversationBase_OnDelete {
// The array member: allocator at 0, base at 0x10.  src: reasoned name
struct ArrayMember
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The object holding the array at 0x68.  src: reasoned name
struct Owner
{
    char pad000[0x68];
    ArrayMember m_array;  // 0x68
};

// Releases the array's block and clears its size.
// src: reasoned name
void BGSSceneActionConversationBase_OnDelete(Owner* self)
{
    ArrayMember* array = &self->m_array;
    if (array->alloc.data != NULL)
    {
        array->alloc.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace ns_BGSSceneActionConversationBase_OnDelete

// @f4 0x1402c1180
namespace ns_BGSSceneActionConversationBase_Copy {
class TESTopic;
class BGSKeyword;
class BGSSoundOutput;

// stand-in: BSTArray<uint32_t> (the template is not in include/ yet)
class DialogueTargetIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    void BGSSceneAction_Copy(const BGSSceneAction& other);              // BGSSceneAction::Copy (slot 5), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    virtual void Copy(const BGSSceneActionConversationBase& other); // slot 5

    void BGSSceneActionConversationBase_CopyHeadTrackArray(DialogueTargetIDArray& targets) const;     // copies the dialogue target IDs into targets

    TESTopic* m_topics[4];                  // 20 PTOP NTOP NETO QTOP
    BGSKeyword* m_keywords[4];              // 40 VENC PLVD JOUT DALC
    BGSSoundOutput* m_soundOutput;          // 60 ONAM
    DialogueTargetIDArray m_dialogueTargets; // 68 DTID
};

// src: reasoned name (vtable slot 5 of BGSSceneActionConversationBase: copies another action's data)
void BGSSceneActionConversationBase::Copy(const BGSSceneActionConversationBase& other)
{
    BGSSceneAction_Copy(other);
    for (uint32_t i = 0; i < 4; ++i) {
        m_topics[i] = other.m_topics[i];
        m_keywords[i] = other.m_keywords[i];
    }
    m_dialogueTargets.Clear();
    other.BGSSceneActionConversationBase_CopyHeadTrackArray(m_dialogueTargets);
    m_soundOutput = other.m_soundOutput;
}
}   // namespace ns_BGSSceneActionConversationBase_Copy

// @f4 0x1402c1220
namespace ns_BGSSceneActionConversationBase_CopyHeadTrackArray {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402c1220Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x1402c1220 (parameter type)
class Unknown1402c1220Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown1402c1220Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            uint32_t* slot = static_cast<uint32_t*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

class TESTopic;
class BGSKeyword;
class BGSSoundOutput;

// One action of a scene.  src: PC_PDB_2019 BGSSceneAction
class BGSSceneAction {
public:
    virtual ~BGSSceneAction();

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    uint32_t iUniqueID : 30;
};

// The shared part of the scene's dialogue actions.  src: PC_PDB_2019 BGSSceneActionConversationBase
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
    void CopyHeadTrackArray(Unknown1402c1220Array& aiCopyTo);

    TESTopic* pResponseTopicsA[4];
    BGSKeyword* pResponseSubtypeKeywordsA[4];
    BGSSoundOutput* pOutputModel;
    Unknown1402c1220Array iHeadTrackTargetA;
    uint32_t iHeadTargetValue;
    float fHeadTrackChangeTimer;
    TESTopic* pCurrentTopic;
};

// src: PC_PDB_2019 0x1402c1220
void BGSSceneActionConversationBase::CopyHeadTrackArray(Unknown1402c1220Array& aiCopyTo)
{
    for (uint32_t i = 0; i < iHeadTrackTargetA.size; ++i) {
        uint32_t* items = static_cast<uint32_t*>(iHeadTrackTargetA.data);
        aiCopyTo.Add(items[i]);
    }
}
}   // namespace ns_BGSSceneActionConversationBase_CopyHeadTrackArray

// @f4 0x1402c12d0
namespace ns_BGSSceneActionConversationBase_QFaceHeadTrackTarget {
// stand-in: ObjectRefHandle (a reference handle)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;                  // 00
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;          // the invalid handle

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

class TESBoundObject;

class TESFurniture {
public:
    bool QMustExitToTalk();
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x20 - 0x1b];
    BSHandleRefObject m_handleRefObject; // 20
    uint8_t pad30[0xe0 - 0x30];
    TESBoundObject* m_baseForm;         // e0
};

class AIProcess {
public:
    ObjectRefHandle AIProcess_GetOccupiedFurniture();    // handle of the occupied furniture
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t padf0[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, TESObjectREFR*& ref);  // looks up a reference by handle (adds a reference)

inline TESObjectREFR* LookupReference(const ObjectRefHandle& handle)
{
    TESObjectREFR* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, ref);
    return ref;
}

class TESQuest {
public:
    ObjectRefHandle TESQuest_GetAliasedRef(uint32_t aliasID);              // handle of the reference filling the alias
};

class BGSScene {
public:
    uint8_t pad00[0xa8];
    TESQuest* m_parentQuest;            // a8
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    uint32_t m_actorID;     // 08 ALID
    uint8_t pad0c[0x10 - 0x0c];
    uint32_t m_flags;       // 10 FNAM
    uint8_t pad14[0x20 - 0x14];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool ShouldFaceTarget(BGSScene* scene);
};

// src: reasoned name (vtable slot 7 of BGSSceneActionConversationBase: the face-target flag 0x8000, cleared when the actor sits in furniture it need not leave to talk)
bool BGSSceneActionConversationBase::ShouldFaceTarget(BGSScene* scene)
{
    bool result = false;
    if (m_flags & 0x8000)
        result = true;
    if (scene) {
        TESObjectREFR* ref = LookupReference(scene->m_parentQuest->TESQuest_GetAliasedRef(m_actorID));
        if (ref) {
            Actor* actor = ref->m_formType == 0x41 ? (Actor*)ref : 0;
            if (actor && actor->m_currentProcess && actor->m_currentProcess->AIProcess_GetOccupiedFurniture().m_handle != BSUntypedPointerHandle_21_5_hNull) {
                TESObjectREFR* furniture = LookupReference(actor->m_currentProcess->AIProcess_GetOccupiedFurniture());
                if (!((TESFurniture*)furniture->m_baseForm)->QMustExitToTalk())
                    result = false;
                furniture->m_handleRefObject.DecRefHandle();
            }
            ref->m_handleRefObject.DecRefHandle();
        }
    }
    return result;
}
}   // namespace ns_BGSSceneActionConversationBase_QFaceHeadTrackTarget

// @f4 0x1402c1580
namespace ns_BGSSceneActionConversationBase_lambda_87720bd8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionConversationBase_lambda_87720bd8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_87720bd8_operator_call

// @f4 0x1402c15b0
namespace ns_BGSSceneActionConversationBase_lambda_90a7c1c9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionConversationBase_lambda_90a7c1c9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_90a7c1c9_operator_call

// @f4 0x1402c15e0
namespace ns_BGSSceneActionConversationBase_lambda_806df27a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionConversationBase_lambda_806df27a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_806df27a_operator_call

// @f4 0x1402c1660
namespace ns_BGSSceneActionConversationBase_lambda_0872edad_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionConversationBase_lambda_0872edad_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_0872edad_operator_call

// @f4 0x1402c16f0
namespace ns_BGSSceneActionConversationBase_lambda_2b178da5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionConversationBase_lambda_2b178da5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionConversationBase_lambda_2b178da5_operator_call

// @f4 0x1402c1740
namespace ns_BGSSceneActionConversationBase_lambda_2b178da5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionConversationBase_lambda_2b178da5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionConversationBase_lambda_2b178da5_helper_func_cdecl

// @f4 0x1402c17c0
namespace ns_BGSSceneActionConversationBase_lambda_89a37dc4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionConversationBase_lambda_89a37dc4_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_89a37dc4_operator_call

// @f4 0x1402c17e0
namespace ns_BGSSceneActionConversationBase_lambda_89a37dc4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionConversationBase_lambda_89a37dc4_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_89a37dc4_helper_func_cdecl

// @f4 0x1402c1850
namespace ns_BGSSceneActionConversationBase_lambda_85403fa4_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry1402c1850 {
    TESForm* form;
};

struct FormTypeCollector1402c1850 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry1402c1850* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402c1850(FormTypeCollector1402c1850* collector, const FormEntry1402c1850& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_85403fa4_operator_call

// @f4 0x1402c1890
namespace ns_BGSSceneActionConversationBase_lambda_b6757e35_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSSceneActionConversationBase_lambda_b6757e35_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_b6757e35_operator_call

// @f4 0x1402c18d0
namespace ns_BGSSceneActionConversationBase_lambda_e518e282_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSSceneActionConversationBase_lambda_e518e282_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSSceneActionConversationBase_lambda_e518e282_operator_call

// @f4 0x1402c1900
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_BGSScene {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402c1900(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_BGSScene

// @f4 0x1402c19f0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundOutput_DEFINED")
namespace ns_TESForm_InitItemTT_BGSSoundOutput {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundOutput_DEFINED
#define F4_FORM_REFERENCE_BGSSoundOutput_DEFINED
class BGSSoundOutput : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSSoundOutput(FormReference<BGSSoundOutput>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSSoundOutput*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSSoundOutput
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundOutput_DEFINED")

// @f4 0x1402c1a70
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESTopic_DEFINED")
namespace ns_TESForm_InitItemTT_TESTopic_TESForm_DefaultFormIDResolver_TESTopic {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESTopic_DEFINED
#define F4_FORM_REFERENCE_TESTopic_DEFINED
class TESTopic : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESTopic_TESForm_DefaultFormIDResolver_TESTopic(FormReference<TESTopic>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESTopic*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESTopic_TESForm_DefaultFormIDResolver_TESTopic
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESTopic_DEFINED")

// @f4 0x1402c1af0
namespace ns_BSTScatterTableKernel_SetAt_TESTopic_BGSScene_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopic_BGSScene(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_TESTopic_BGSScene_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopic_BGSScene(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopic_BGSScene_NoOpPreviousValueFunctor

// @f4 0x1402c1c70
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopic_BGSScene_BSTScatterTableKernel {
extern bool BSTScatterTableKernel_SetAt_TESTopic_BGSScene_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_TESTopic_BGSScene(void* table);

void BSTScatterTableBase_SetAtImpl_TESTopic_BGSScene_BSTScatterTableKernel(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_TESTopic_BGSScene_NoOpPreviousValueFunctor(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        BSTScatterTableBase_Rehash_TESTopic_BGSScene(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopic_BGSScene_BSTScatterTableKernel

// @f4 0x1402c1da0
namespace ns_BGSSceneActionConversationBase_dtor {
extern "C" void* BGSSceneAction_vftable[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct _1402c1da0_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _1402c1da0_ExtraObj {
    void* vtbl;
    uint64_t pad08[12];
    _1402c1da0_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_1402c1da0_ExtraObj();
};

_1402c1da0_ExtraObj::~_1402c1da0_ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = BGSSceneAction_vftable;
}
}   // namespace ns_BGSSceneActionConversationBase_dtor

// @f4 0x1402c1e00
namespace ns_TESForm_DefaultFormIDResolver_BGSSoundOutput_operator_call {
// src: RTTI
class BGSSoundOutput : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSSoundOutput.
BGSSoundOutput* TESForm_DefaultFormIDResolver_BGSSoundOutput_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSSoundOutput*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSSoundOutput_operator_call

// @f4 0x1402c1e30
namespace ns_TESForm_DefaultFormIDResolver_TESTopic_operator_call {
// src: RTTI
class TESTopic : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESTopic.
TESTopic* TESForm_DefaultFormIDResolver_TESTopic_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESTopic_operator_call

// @f4 0x1402c1e70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopic_BGSScene {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESTopic*, BGSScene*>: one slot of the hash table.
struct TESTopicBGSSceneEntry {
    void* key;
    void* value;
    TESTopicBGSSceneEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESTopicBGSSceneEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESTopic_BGSScene(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESTopicBGSSceneEntry* TESTopicBGSSceneEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESTopic_BGSScene(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopic_BGSScene

// @f4 0x1402c1ec0
namespace ns_BGSSceneAction_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSSceneAction_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSSceneAction_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSSceneAction_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSSceneAction_scalar_deleting_dtor

// @f4 0x1402c1f10
namespace ns_BGSSceneActionConversationBase_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSSceneAction_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BGSSceneActionConversationBase_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m68, apArg2);
        apArg1->m78 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m78);
    BSTArrayHeapAllocator_dtor(&apArg1->m68);
    apArg1->m0 = BGSSceneAction_vftable;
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
}   // namespace ns_BGSSceneActionConversationBase_scalar_deleting_dtor

// @f4 0x1402c1fa0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopic_BGSScene {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESTopic*, BGSScene*>: one slot of the hash table.
struct TESTopicBGSSceneEntry {
    void* key;
    void* value;
    TESTopicBGSSceneEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESTopic*, BGSScene*>>
struct TESTopicBGSSceneEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESTopic_BGSScene(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESTopicBGSSceneEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESTopic_BGSScene(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESTopicBGSSceneEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopic_BGSScene

// @f4 0x1402c2010
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopic_BGSScene {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESTopic_BGSScene(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopic_BGSScene

// @f4 0x1402c2060
namespace ns_BGSSceneAction_GetActionPercentDone {
extern float real_bf800000;

float BGSSceneAction_GetActionPercentDone()
{
    return real_bf800000;
}
}   // namespace ns_BGSSceneAction_GetActionPercentDone

// @f4 0x1402c2070
namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopic_BGSScene {
// BSTScatterTableEntry<TESTopic*, BGSScene*>: one slot of the hash table.
struct TESTopicBGSSceneEntry {
    void* key;
    void* value;
    TESTopicBGSSceneEntry* next;
};

// BSTScatterTableKernel for keys TESTopic* and values BGSScene*: the counts of a hash table.
struct TESTopicBGSSceneEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESTopicBGSSceneEntry* BSTScatterTableKernel_GetNewEntry_TESTopic_BGSScene(TESTopicBGSSceneEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESTopicBGSSceneEntry* TESTopicBGSSceneEntryKernel::BSTScatterTableKernel_GetNewEntry_TESTopic_BGSScene(TESTopicBGSSceneEntry* entries)
{
    TESTopicBGSSceneEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopic_BGSScene

// @f4 0x1402c2130
namespace ns_BGSSceneAction_OnDelete {
// Does nothing (an empty override or callback).
void BGSSceneAction_OnDelete()
{
}
}   // namespace ns_BGSSceneAction_OnDelete

// @f4 0x1402c2140
namespace ns_BGSSceneAction_QActionCanEnd {
struct Record_1402c2140
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSSceneAction_QActionCanEnd(const Record_1402c2140* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 19);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSSceneAction_QActionCanEnd

// @f4 0x1402c2150
namespace ns_BGSScene_QAllowDialogueCamera {
struct Owner;

bool BGSScene_QPlayerDialogueScene(void* object);

struct StateObject
{
    uint8_t unk00[0xB0];
    void* owner;
    uint32_t flags;
};

uint32_t BGSScene_QAllowDialogueCamera(StateObject* self)
{
    bool flag;
    if (self->owner != 0)
        flag = BGSScene_QPlayerDialogueScene(self->owner);
    else
        flag = ((self->flags >> 5) & 1) != 0;

    if (flag)
    {
        uint8_t inverted = (uint8_t)~(uint8_t)(self->flags >> 11);
        return inverted & 1;
    }
    return (self->flags >> 11) & 1;
}
}   // namespace ns_BGSScene_QAllowDialogueCamera

// @f4 0x1402c21f0
namespace ns_BGSScene_QPlayerDialogueScene {
class Parent_1402c21f0;
bool BGSScene_QPlayerDialogueScene(Parent_1402c21f0* p);

class Node_1402c21f0
{
public:
    bool BGSScene_QPlayerDialogueScene();
    bool Bit5() const { return (flags >> 5) & 1; }

    char pad00[0xb0];
    Parent_1402c21f0* parent;         // 0xb0
    uint32_t flags;                   // 0xb8
};

bool Node_1402c21f0::BGSScene_QPlayerDialogueScene()
{
    if (parent)
        return ns_BGSScene_QPlayerDialogueScene::BGSScene_QPlayerDialogueScene(parent);
    return (flags & 0x20) ? true : false;
}
}   // namespace ns_BGSScene_QPlayerDialogueScene

// @f4 0x1402c2210
namespace ns_BGSSceneActionConversationBase_QResponseSubtypeKeyword {
struct Object_1402c2210
{
    void* BGSSceneActionConversationBase_QResponseSubtypeKeyword(int32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object_1402c2210::BGSSceneActionConversationBase_QResponseSubtypeKeyword(int32_t index) const
{
    return items[index];
}
}   // namespace ns_BGSSceneActionConversationBase_QResponseSubtypeKeyword

// @f4 0x1402c2220
namespace ns_BGSSceneActionConversationBase_QResponseTopic {
struct Object_1402c2220
{
    void* BGSSceneActionConversationBase_QResponseTopic(int32_t index) const;

    uint8_t unk00[0x20];
    void* items[1]; // 0x20
};

// Returns the item at the index.
void* Object_1402c2220::BGSSceneActionConversationBase_QResponseTopic(int32_t index) const
{
    return items[index];
}
}   // namespace ns_BGSSceneActionConversationBase_QResponseTopic

// @f4 0x1402c2230
namespace ns_BGSSceneActionConversationBase_QSoundOutputModel {
struct Object_1402c2230
{
    uint8_t unk00[0x60];
    uint64_t value; // 0x60
};

// Returns the 64-bit field at offset 0x60.
uint64_t BGSSceneActionConversationBase_QSoundOutputModel(const Object_1402c2230* object)
{
    return object->value;
}
}   // namespace ns_BGSSceneActionConversationBase_QSoundOutputModel

// @f4 0x1402c2240
namespace ns_BGSScene_QTemplateScene {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void* BGSScene_QTemplateScene(Obj* self) { return self->m_value; }
}   // namespace ns_BGSScene_QTemplateScene

// @f4 0x1402c2250
namespace ns_BSTScatterTableDefaultKVStorage_TESTopic_BGSScene_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESTopic_BGSScene_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESTopic_BGSScene_QValue

// @f4 0x1402c2260
namespace ns_BSTScatterTableEntry_QValue_BGSScene {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSScene(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSScene

// @f4 0x1402c2270
namespace ns_BSTScatterTableBase_Rehash_TESTopic_BGSScene {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): scatter table cells — 24 bytes, the chain
// link at +0x10, the entry stored tagged in the first word.
struct ScatterCell {
    unsigned long long entry;    // 0x00
    char pad0008[0x08];
    ScatterCell* next;           // 0x10
};

// Private stand-in (Q5 debt): scatter table header.
struct ScatterMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    ScatterCell* buckets;       // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_TESTopic_BGSScene_BSTScatterTableHeapAllocator(ScatterMap* self, ScatterCell* table,
                    unsigned long long key, ScatterCell* cell);

// Doubles the bucket table (minimum 8 cells of 24 bytes), taking it from the
// guarded pool, clears the chain links, re-inserts the still-linked cells of
// the old table under their untagged key, then hands the old block back.
void BSTScatterTableBase_Rehash_TESTopic_BGSScene(ScatterMap* self)
{
    unsigned int oldCount = self->bucketCount;
    ScatterCell* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    ScatterCell* newTable = (ScatterCell*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) * 0x18,
        NULL, NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        ScatterCell* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        ScatterCell* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_TESTopic_BGSScene_BSTScatterTableHeapAllocator(self, self->buckets, s->entry >> 3, s);
                }
                ++s;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESTopic_BGSScene

// @f4 0x1402c2380
namespace ns_BSTHashMapBase_Remove_TESTopic_BGSScene {
void BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_BGSScene(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_TESTopic_BGSScene(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_BGSScene(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_TESTopic_BGSScene

// @f4 0x1402c23b0
namespace ns_BSTScatterTableKernel_Remove_TESTopic_BGSScene {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_BGSScene(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESTopic_BGSScene(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_BGSScene(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESTopic_BGSScene

// @f4 0x1402c23d0
namespace ns_BSTScatterTableBase_RemoveImpl_TESTopic_BGSScene {
struct Holder
{
    uint8_t unknown000[0x20];
    void* unknown020;
};

void BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_BGSScene(Holder* object, void* source, uint32_t index, const uint64_t& key, uint64_t* result);

void BSTScatterTableBase_RemoveImpl_TESTopic_BGSScene(Holder* object, const uint64_t& key)
{
    uint32_t index = static_cast<uint32_t>(key >> 3);
    uint64_t result;
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_BGSScene(object, object->unknown020, index, key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESTopic_BGSScene

// @f4 0x1402c2410
namespace ns_BSTScatterTableKernel_SetAt_TESTopic_BGSScene_BSTScatterTableHeapAllocator {
struct Item_1402c2410 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1402c2410 {
    uint64_t key;
    uint64_t val;
    Entry_1402c2410* next;
};

extern "C" {
    Entry_1402c2410* BSTScatterTableKernel_GetNewEntry_TESTopic_BGSScene(void* table, Entry_1402c2410* entries);
}

struct Table_1402c2410 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1402c2410* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1402c2410(Entry_1402c2410* entries, uint32_t hash, const Item_1402c2410& item);
};

bool Table_1402c2410::Insert_1402c2410(Entry_1402c2410* entries, uint32_t hash, const Item_1402c2410& item) {
    bool inserted = false;
    if (entries) {
        Entry_1402c2410* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1402c2410), &item, sizeof(Item_1402c2410));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1402c2410* spare = BSTScatterTableKernel_GetNewEntry_TESTopic_BGSScene(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1402c2410* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1402c2410), &item, sizeof(Item_1402c2410));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1402c2410* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1402c2410), slot, sizeof(Entry_1402c2410));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1402c2410), &item, sizeof(Item_1402c2410));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopic_BGSScene_BSTScatterTableHeapAllocator

// @f4 0x1402c2560
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopic_BGSScene_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_TESTopic_BGSScene_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_TESTopic_BGSScene(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESTopic_BGSScene_BSTScatterTableHeapAllocator(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_TESTopic_BGSScene_NoOpPreviousValueFunctor(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_TESTopic_BGSScene(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopic_BGSScene_BSTScatterTableHeapAllocator

// @f4 0x1402c2600
namespace ns_BGSSceneAction_SetInput {
// Does nothing (an empty override or callback).
void BGSSceneAction_SetInput()
{
}
}   // namespace ns_BGSSceneAction_SetInput

// @f4 0x1402c2610
namespace ns_BGSScene_SetLastTarget {
typedef uint64_t code_t(...);

uint8_t BGSScene_QPlayerDialogueScene(int64_t a1);
uint64_t TESObjectREFR_GetHandle(uint64_t, uint64_t);

struct Bits
{
    uint32_t low : 11;
    uint32_t bit11 : 1;
    uint32_t high : 20;
};

static inline uint8_t SecondFlag(int64_t p, uint32_t u)
{
    if (p != 0) {
        return BGSScene_QPlayerDialogueScene(p);
    }
    return (uint8_t)(u >> 5u) & 1;
}

void BGSScene_SetLastTarget(uint64_t a1,uint64_t a2)
{
  int64_t l2;
  uint32_t u1;
  uint32_t *pu4;
  uint8_t b3;
  uint8_t h8 [8];

  l2 = *(uint64_t *)(a1 + 0xb0);
  if (l2 != 0) {
    b3 = BGSScene_QPlayerDialogueScene(l2);
  } else {
    b3 = (uint8_t)(*(uint32_t *)(a1 + 0xb8) >> 5) & 1;
  }
  u1 = *(uint32_t *)(a1 + 0xb8);
  if (((uint8_t)((b3 != 0) ? (!((uint8_t)((Bits*)&u1)->bit11)) : (((uint8_t)((Bits*)&u1)->bit11) != 0))) != 0 ||
      (SecondFlag(l2, u1) != 0)) {
    pu4 = (uint32_t *)TESObjectREFR_GetHandle(a2,(uint64_t)(h8));
    *(uint32_t *)(a1 + 0xdc) = *pu4;
  }
  return;
}
}   // namespace ns_BGSScene_SetLastTarget

// @f4 0x1402c26e0
namespace ns_TESTopic_SetSceneforTopic {
struct MapKey;
struct MapValue;
template <class T> struct PointerMap {
  struct Payload {
    MapKey *key;
    T value;
  };
  struct Entry : Payload {
    Entry *next;
    Entry(MapKey *source, T data, Entry *link) : Payload(), next(link) {
      this->key = source;
      this->value = data;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned bucketMask() const { return capacity - 1; }
  Entry *bucketFromHash(unsigned hash, unsigned mask) const {
    return entries + (static_cast<size_t>(hash) & mask);
  }
  Entry *bucket(MapKey *key) const {
    unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
    return entries + (static_cast<size_t>(hash) & (capacity - 1));
  }
  bool updateExisting(Entry *entry, MapKey *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};
extern PointerMap<MapValue *> TESTopic_AllTopicInSceneMap_at_8;
extern void BSTScatterTableBase_Rehash_TESTopic_BGSScene(PointerMap<MapValue *> *);

void TESTopic_SetSceneforTopic(MapKey *key, MapValue *value) {
  PointerMap<MapValue *> &table = TESTopic_AllTopicInSceneMap_at_8;
  typedef PointerMap<MapValue *>::Entry Entry;
  if (!value) {
    if (table.entries) {

      Entry *entry = table.bucket(key);
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  } else {
    const unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);

    for (;;) {
      if (table.entries) {
        const unsigned mask = table.capacity - 1;
        Entry *entry = table.bucketFromHash(hash, table.bucketMask());
        if (!entry->next) {
          new (entry) Entry(key, value, table.sentinel);
          --table.freeCount;
          break;
        }
        if (table.updateExisting(entry, key, value))
          break;
        Entry *slot = 0;
        if (!table.freeCount) {
          goto growTable;
        }
        do {
          --table.freeIndex;
          table.freeIndex &= mask;
          if (!table.entries[table.freeIndex].next)
            slot = table.entries + table.freeIndex;
        } while (!slot);
        --table.freeCount;
        Entry *home = table.bucket(entry->key);
        if (entry == home) {
          new (slot) Entry(key, value, entry->next);
          entry->next = slot;
        } else {
          while (home->next != entry)
            home = home->next;
          memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
          home->next = slot;
          entry->next = table.sentinel;
          entry->key = key;
          entry->value = value;
        }

        break;
      }
    growTable:
      BSTScatterTableBase_Rehash_TESTopic_BGSScene(&table);
    }
  }
}
}   // namespace ns_TESTopic_SetSceneforTopic

// @f4 0x1429bfea0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionConversationBase {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionConversationBase();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionConversationBase() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionConversationBase);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionConversationBase

// @f4 0x1429bfed0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionConversationBase {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionConversationBase(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionConversationBase

// @f4 0x1429bfee0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionConversationBase {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionConversationBase;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionConversationBase(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionConversationBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionConversationBase

// @f4 0x1429bfef0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionConversationBase {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionConversationBase;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionConversationBase(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionConversationBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionConversationBase

// @f4 0x1429bff00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionConversationBase {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionConversationBase;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionConversationBase(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionConversationBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionConversationBase

// @f4 0x1429bff10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionConversationBase {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionConversationBase;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionConversationBase(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionConversationBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionConversationBase

// @f4 0x1429bff20
namespace ns_init_DEG_15_BGSSceneActionConversationBase {
extern float DEG_1_BGSSceneActionConversationBase;
extern float real_41700000;
extern float DEG_15_BGSSceneActionConversationBase;

void init_DEG_15_BGSSceneActionConversationBase()
{
	DEG_15_BGSSceneActionConversationBase = real_41700000 * DEG_1_BGSSceneActionConversationBase;
}
}   // namespace ns_init_DEG_15_BGSSceneActionConversationBase

// @f4 0x1429bff40
namespace ns_init_DEG_1_BGSSceneActionConversationBase {
extern float DEG_TO_RAD_BGSSceneActionConversationBase;
extern float DEG_1_BGSSceneActionConversationBase;

void init_DEG_1_BGSSceneActionConversationBase()
{
    DEG_1_BGSSceneActionConversationBase = DEG_TO_RAD_BGSSceneActionConversationBase;
}
}   // namespace ns_init_DEG_1_BGSSceneActionConversationBase

// @f4 0x1429bff60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionConversationBase {
extern unsigned char EmptyIdentifierSC_BGSSceneActionConversationBase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionConversationBase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionConversationBase, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionConversationBase

// @f4 0x1429bff70
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionConversationBase {
extern float fHk2BSScaleSC_BGSSceneActionConversationBase;
extern float fBS2HkScaleSC_BGSSceneActionConversationBase;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionConversationBase()
{
    fBS2HkScaleSC_BGSSceneActionConversationBase = 1.0f / fHk2BSScaleSC_BGSSceneActionConversationBase;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionConversationBase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionConversationBase

// @f4 0x1429bff90
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionConversationBase {
extern float DEG_15_BGSSceneActionConversationBase;
extern float fMaxAngleToConsiderForwardC_BGSSceneActionConversationBase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionConversationBase()
{
    fMaxAngleToConsiderForwardC_BGSSceneActionConversationBase = DEG_15_BGSSceneActionConversationBase;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionConversationBase

// @f4 0x1429bffb0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionConversationBase {
extern float DEG_15_BGSSceneActionConversationBase;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionConversationBase;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionConversationBase()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionConversationBase = DEG_15_BGSSceneActionConversationBase;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionConversationBase

// @f4 0x1429bffd0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionConversationBase {
extern float DEG_1_BGSSceneActionConversationBase;
extern float fSmallAngleS_BGSSceneActionConversationBase;

void init_Movement_Constants_fSmallAngleS_BGSSceneActionConversationBase()
{
    fSmallAngleS_BGSSceneActionConversationBase = DEG_1_BGSSceneActionConversationBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionConversationBase

// @f4 0x1429bfff0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionConversationBase {
extern float DEG_1_BGSSceneActionConversationBase;
extern float fSmallAngleSpeedS_BGSSceneActionConversationBase;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionConversationBase()
{
    fSmallAngleSpeedS_BGSSceneActionConversationBase = DEG_1_BGSSceneActionConversationBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionConversationBase

// @f4 0x1429c0010
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionConversationBase {
extern "C" float fBS2HkScaleSC_BGSSceneActionConversationBase;
extern "C" float vBS2HkScaleSC_BGSSceneActionConversationBase;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSSceneActionConversationBase;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSSceneActionConversationBase;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionConversationBase()
{
    float v = fBS2HkScaleSC_BGSSceneActionConversationBase;
    vBS2HkScaleSC_BGSSceneActionConversationBase = v;
    vBS2HkScaleSC_m128_f32_1_BGSSceneActionConversationBase = v;
    vBS2HkScaleSC_m128_f32_2_BGSSceneActionConversationBase = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionConversationBase

// @f4 0x1429c0040
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionConversationBase {
extern "C" float fHk2BSScaleSC_BGSSceneActionConversationBase;
extern "C" float vHk2BSScaleSC_BGSSceneActionConversationBase;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSSceneActionConversationBase;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSSceneActionConversationBase;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionConversationBase()
{
    float v = fHk2BSScaleSC_BGSSceneActionConversationBase;
    vHk2BSScaleSC_BGSSceneActionConversationBase = v;
    vHk2BSScaleSC_m128_f32_1_BGSSceneActionConversationBase = v;
    vHk2BSScaleSC_m128_f32_2_BGSSceneActionConversationBase = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionConversationBase

// @f4 0x142b620e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionConversationBase {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionConversationBase

// @f4 0x142b62140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionConversationBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionConversationBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionConversationBase

// @f4 0x142b62150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionConversationBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionConversationBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionConversationBase

// @f4 0x142b62160
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionConversationBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionConversationBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionConversationBase

// @f4 0x142b62170
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionConversationBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionConversationBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionConversationBase
