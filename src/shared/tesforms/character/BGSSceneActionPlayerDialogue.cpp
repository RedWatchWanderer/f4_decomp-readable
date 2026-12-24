// Functions of shared/tesforms/character/BGSSceneActionPlayerDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>

// @f4 0x1402c40d0
namespace ns_BGSSceneActionPlayerDialogue_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionPlayerDialogue_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_3917b636_operator_call

// @f4 0x1402c4120
namespace ns_BGSSceneActionPlayerDialogue_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionPlayerDialogue_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_4b841932_operator_call

// @f4 0x1402c4170
namespace ns_BGSSceneActionPlayerDialogue_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x88];
	volatile unsigned int u90;
	char pad94[0x4];
	volatile unsigned __int64 u98;
	volatile unsigned __int64 ua0;
	volatile unsigned __int64 ua8;
	volatile unsigned __int64 ub0;
	volatile unsigned __int64 ub8;
	volatile unsigned __int64 uc0;
	volatile unsigned __int64 uc8;
	volatile unsigned __int64 ud0;
	volatile unsigned __int64 ud8;
	volatile unsigned int ue0;
};
void BGSSceneActionConversationBase_ctor(Object* apThis);
extern void* BGSSceneActionPlayerDialogue_vftable[];

Object* BGSSceneActionPlayerDialogue_ctor(Object* apThis)
{
	BGSSceneActionConversationBase_ctor(apThis);
	apThis->u90 = 0xffffffff;
	apThis->ue0 = 4;
	apThis->pVtable = BGSSceneActionPlayerDialogue_vftable;
	apThis->ud8 = 0;
	apThis->u98 = 0;
	apThis->ub8 = 0;
	apThis->ua0 = 0;
	apThis->uc0 = 0;
	apThis->ua8 = 0;
	apThis->uc8 = 0;
	apThis->ub0 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_ctor

// @f4 0x1402c41f0
namespace ns_BGSSceneActionPlayerDialogue_Load {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_DTID = 0x44495444,
    CHUNK_DTGT = 0x54475444,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
};

extern const uint32_t pNPCResponseTopicChunksA[4];                           // player topic chunks (NPOT NNGT NNUT NQUT)
extern const uint32_t pNPCResponseSubtypeChunksA[4];                           // shared topic chunks (NPOS NNGS NNUS NQUS)

class TESTopic;

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool BGSSceneAction_Load(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool BGSSceneActionConversationBase_LoadChunk(TESFile* file);                            // loads the chunks shared by the conversation actions

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionPlayerDialogue)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    virtual bool Load(TESFile* file);                             // slot 1

    uint32_t m_dialogueTarget;      // 90 DTGT (DTID before form version 0x42)
    TESTopic* m_playerTopics[4];    // 98
    TESTopic* m_sharedTopics[4];    // b8
};

// src: RTTI (vtable slot 1 of BGSSceneActionPlayerDialogue)
bool BGSSceneActionPlayerDialogue::Load(TESFile* file)
{
    bool result = BGSSceneAction_Load(file);
    bool done = false;
    while (!done && result) {
        file->NextChunk();
        bool handled = false;
        const ChunkID chunk = file->TESFile_GetTESChunk();
        for (uint32_t i = 0; !handled && i < 4; ++i) {
            if (chunk == pNPCResponseTopicChunksA[i]) {
                uint32_t formID = 0;
                file->TESFile_GetChunkData_uint(&formID, 4);
                m_playerTopics[i] = (TESTopic*)(uintptr_t)formID;
                handled = true;
            } else if (chunk == pNPCResponseSubtypeChunksA[i]) {
                uint32_t formID = 0;
                file->TESFile_GetChunkData_uint(&formID, 4);
                m_sharedTopics[i] = (TESTopic*)(uintptr_t)formID;
                handled = true;
            }
        }
        if (!handled && !BGSSceneActionConversationBase_LoadChunk(file)) {
            switch (chunk) {
            case CHUNK_DTID:
                if (file->m_formVersion < 0x42) {
                    uint32_t target;
                    result = file->TESFile_GetChunkData_uint(&target, 4);
                    m_dialogueTarget = target;
                }
                break;
            case CHUNK_DTGT: {
                uint32_t target;
                result = file->TESFile_GetChunkData_uint(&target, 4);
                m_dialogueTarget = target;
                break;
            }
            case CHUNK_ANAM:
                done = true;
                break;
            default:
                done = true;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_Load

// @f4 0x1402c4380
namespace ns_BGSSceneActionPlayerDialogue_InitItem {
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

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    void BGSSceneActionConversationBase_InitItem(BGSScene* scene);                          // BGSSceneActionConversationBase::InitItem (slot 2), called directly

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionPlayerDialogue)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    uint32_t m_dialogueTarget;      // 90
    TESTopic* m_playerTopics[4];    // 98
    BGSKeyword* m_playerKeywords[4]; // b8
};

// src: RTTI (vtable slot 2 of BGSSceneActionPlayerDialogue)
void BGSSceneActionPlayerDialogue::InitItem(BGSScene* scene)
{
    BGSSceneActionConversationBase_InitItem(scene);
    for (uint32_t i = 0; i < 4; ++i) {
        if (FixupForm(m_playerTopics[i], scene) && m_playerTopics[i]) {
            m_playerTopics[i]->m_ownerQuest = scene->m_parentQuest;
            m_playerTopics[i]->TESTopic_SetSceneforTopic(scene);
        }
        FixupForm(m_playerKeywords[i], scene);
    }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_InitItem

// @f4 0x1402c44a0
namespace ns_BGSSceneActionPlayerDialogue_Copy {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x90];
	unsigned int u90;
	char pad94[0x4];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	char pad94[0x4];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

void BGSSceneActionConversationBase_Copy();

void BGSSceneActionPlayerDialogue_Copy(Object* apThis, Arg1* apArg1)
{
	BGSSceneActionConversationBase_Copy();
	apThis->u90 = apArg1->u90;
	apThis->u98 = apArg1->u98;
	apThis->ub8 = apArg1->ub8;
	apThis->ua0 = apArg1->ua0;
	apThis->uc0 = apArg1->uc0;
	apThis->ua8 = apArg1->ua8;
	apThis->uc8 = apArg1->uc8;
	apThis->ub0 = apArg1->ub0;
	unsigned __int64 v0 = apArg1->ud0;
	apThis->ud0 = v0;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_Copy

// @f4 0x1402c4660
namespace ns_BGSSceneActionPlayerDialogue_GetActionType {
class BGSSceneActionPlayerDialogue;

unsigned int BGSSceneActionPlayerDialogue_GetActionType(const BGSSceneActionPlayerDialogue*)
{
    return 0x3u;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_GetActionType

// @f4 0x1402c4670
namespace ns_BGSSceneActionPlayerDialogue_SetInput {
struct Type_145aa4388;
struct Object;

struct Type_145aa4388
{
	char pad00[0xd3c];
	unsigned int ud3c;
};

struct Object
{
	char pad00[0xe0];
	unsigned int ue0;
};

extern Type_145aa4388* pPlayer_2;

void BGSSceneActionPlayerDialogue_SetInput(Object* apThis)
{
	Type_145aa4388* v0 = pPlayer_2;
	apThis->ue0 = pPlayer_2->ud3c;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_SetInput

// @f4 0x1402c5cc0
namespace ns_BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo {
void TESTopic_ResetChallengeInfos(__int64);

struct Object
{
    uint8_t pad[0x20]; // +0x0
    void* topics[4]; // +0x20
};

static inline bool HasMore(uint32_t index, uint32_t count)
{
    return index < count && index <= count;
}

void BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo(Object* obj)
{
    uint32_t count = 4;
    uint32_t index = 0;
    while (HasMore(index, count))
    {
        void* topic = obj->topics[index];
        if (topic != 0)
        {
            TESTopic_ResetChallengeInfos((__int64)topic);
        }
        ++index;
    }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo

// @f4 0x1402c5d00
namespace ns_BGSSceneActionPlayerDialogue_LoadGame {
// src: RTTI
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

struct Reader;

void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSSceneAction_LoadGame(void* first, void* second, void* third);


struct TopicLoadData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESTopic* topic;
};

TESTopic* ReadTopic(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(formID));
}

void BGSSceneActionPlayerDialogue_LoadGame(TopicLoadData* data, void* second, Reader* reader)
{
    data->topic = ReadTopic(reader);
    return BGSSceneAction_LoadGame(data, second, reader);
}
}   // namespace ns_BGSSceneActionPlayerDialogue_LoadGame

// @f4 0x1402c5d80
namespace ns_BGSSceneActionPlayerDialogue_SaveGame {
struct Object;

struct Object
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(unsigned __int64, unsigned __int64, unsigned int);
void BGSSceneAction_SaveGame(Object*, unsigned __int64);

void BGSSceneActionPlayerDialogue_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSSaveGameBuffer_SaveFormID_TESForm(auiArg1, apThis->ud8, 0);
	BGSSceneAction_SaveGame(apThis, auiArg1);
}
}   // namespace ns_BGSSceneActionPlayerDialogue_SaveGame

// @f4 0x1402c5dc0
namespace ns_BGSSceneActionPlayerDialogue_Revert {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x74];
	unsigned __int64 u88;
	char pad90[0x48];
	unsigned __int64 ud8;
	unsigned int ue0;
};

unsigned __int64 BGSSceneAction_Revert();

void BGSSceneActionPlayerDialogue_Revert(Object* apThis)
{
	apThis->u10 = apThis->u10 & 0xfdffbfff;
	apThis->ud8 = 0;
	unsigned __int64 r0 = BGSSceneAction_Revert();
	unsigned __int64 v0 = r0;
	apThis->ue0 = 4;
	apThis->u88 = 0;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_Revert

// @f4 0x1402c5ea0
namespace ns_BGSSceneActionPlayerDialogue_DisplaySpeechChallenge {
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->m_uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};
class TESTopicInfo;
class MenuTopicManager {
public:
  char data[0x14];
  BSPointerHandle<TESObjectREFR> hSpeaker;
};
class TESQuest {
public:
  BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int aiAliasID) const throw();
};
class BGSScene {
public:
  char header[0xa8];
  TESQuest *pParentQuest;
};
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {};
extern TESObjectREFR *pPlayer_2;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
void EvaluateSpeechChallengeText(TESTopicInfo *apInfo, unsigned char byActionType,
                                 TESTopicInfo *apResponse, TESQuest *apParentQuest) throw();
class BGSSceneAction {
public:
  virtual ~BGSSceneAction();
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  char conversationData[0x90 - 0x20];
};
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase {
public:
  TESTopicInfo *GetCurrentTopicInfo(BGSScene *apParentScene, TESObjectREFR *apTarget,
                                    SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const throw();
  void DisplaySpeechChallenge(BGSScene *apParentScene);
  unsigned iDialogueTarget;
  void *pNPCResponseTopicsA[4];
  void *pNPCResponseSubtypeKeywordsA[4];
  void *pTopic;
  SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerInput;
};
// src: PC_PDB_2019 0x1402c5ea0
void BGSSceneActionPlayerDialogue::DisplaySpeechChallenge(BGSScene *apParentScene) {
  TESQuest *pquest = apParentScene->pParentQuest;
  BSPointerHandleSmartPointer<TESObjectREFR> spref(pquest->GetAliasedRef(iActorID));
  for (unsigned char i = 0; i < 4; ++i) {
    TESTopicInfo *pinfo;
    TESTopicInfo *presponse;
    if (spref == TESObjectREFR_pPlayerRefr) {
      BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker);
      pinfo = GetCurrentTopicInfo(apParentScene, spspeaker, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
      presponse = GetCurrentTopicInfo(apParentScene, spref, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
    } else {
      pinfo = GetCurrentTopicInfo(apParentScene, spref, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
      presponse = GetCurrentTopicInfo(apParentScene, pPlayer_2, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
    }
    EvaluateSpeechChallengeText(pinfo, i, presponse, pquest);
  }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_DisplaySpeechChallenge

// @f4 0x1402c6050
#pragma push_macro("LocalBGSDialogueBranch")
#pragma push_macro("LocalBGSKeyword")
#pragma push_macro("LocalBGSSceneActionPlayerDialogue")
#pragma push_macro("LocalBGSScene")
#pragma push_macro("LocalBGSStoryTeller")
#pragma push_macro("LocalBSHandleRefObject")
#pragma push_macro("BGSSceneActionPlayerDialogue_GetCurrentTopic")
#pragma push_macro("LocalSmartPtr")
#pragma push_macro("LocalTESObjectREFR")
#pragma push_macro("LocalTESQuest")
#pragma push_macro("LocalTESTopicInfo")
#pragma push_macro("LocalTESTopic")
namespace ns_BGSSceneActionPlayerDialogue_GetCurrentTopic {
// addr: 0x1402c6050
// src: Fallout 4 PC_PDB_2019 0x1402c6050

#define LocalSmartPtr SmartPtr
#define LocalBSHandleRefObject BSHandleRefObject
#define LocalTESObjectREFR TESObjectREFR
#define LocalTESQuest TESQuest
#define LocalBGSScene BGSScene
#define LocalTESTopic TESTopic
#define LocalTESTopicInfo TESTopicInfo
#define LocalBGSKeyword BGSKeyword
#define LocalBGSDialogueBranch BGSDialogueBranch
#define LocalBGSStoryTeller BGSStoryTeller
#define LocalBGSSceneActionPlayerDialogue BGSSceneActionPlayerDialogue

struct LocalTESTopic;
struct LocalBGSKeyword;
struct LocalBGSDialogueBranch;
struct LocalBGSStoryTeller;

#define BGSSceneActionPlayerDialogue_GetCurrentTopic ReleaseHandleRef
struct LocalBSHandleRefObject
{
    void** vtable;
    volatile long refCount;
    void BGSSceneActionPlayerDialogue_GetCurrentTopic()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            ((void(__stdcall*)(LocalBSHandleRefObject*))vtable[1])(this);
    }
};
#undef BGSSceneActionPlayerDialogue_GetCurrentTopic

struct LocalTESObjectREFR
{
    char pad00[0x20];
    LocalBSHandleRefObject handleRef;
};

struct LocalSmartPtr
{
    LocalTESObjectREFR* ptr;
};

struct ObjectRefHandle
{
    unsigned int value;
};

unsigned __int64 TESQuest_GetAliasedRef(void* quest, unsigned int* out, unsigned int alias);
bool ResolveHandle(const unsigned int* handle, LocalSmartPtr& out);

struct LocalTESQuest
{
    char pad00[0xa8];
};

struct LocalBGSScene
{
    char pad00[0xa8];
    LocalTESQuest* quest;
};

struct LocalTESTopicInfo
{
    char pad00[0x20];
    LocalTESTopic* topic;
};

LocalTESTopicInfo* BGSStoryTeller_GetRunningQuestTopicInfo(void* storyTeller, int type, int subtype,
    LocalTESObjectREFR* speaker, LocalTESObjectREFR* target,
    LocalTESTopic* topic, LocalBGSDialogueBranch* branch, LocalBGSKeyword* keyword);

extern void* pPlayer_2;
extern unsigned int BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

struct LocalBGSSceneActionPlayerDialogue
{
    char pad00[8];
    unsigned int alias;
    unsigned int pad0c;
    unsigned int flags;
    char pad14[0x20 - 0x14];
    LocalTESTopic* topics20[4];
    LocalBGSKeyword* keywords40[4];
    char pad60[0x98 - 0x60];
    LocalTESTopic* topics98[4];
    LocalBGSKeyword* keywordsB8[4];
    char padD8[8];
    int responseType;
};

LocalTESTopic* BGSSceneActionPlayerDialogue_GetCurrentTopic(const LocalBGSSceneActionPlayerDialogue* self,
    const LocalBGSScene* scene, LocalTESObjectREFR* target)
{
    LocalTESTopic* result = 0;
    unsigned int handle;
    unsigned __int64 handleValue = TESQuest_GetAliasedRef(scene->quest, &handle, self->alias);
    LocalSmartPtr smart;
    smart.ptr = 0;
    ResolveHandle((const unsigned int*)handleValue, smart);

    int response = self->responseType;
    if (response != 4)
    {
        if (target != (LocalTESObjectREFR*)pPlayer_2)
        {
            if ((self->flags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[response]) != 0)
            {
                LocalBGSKeyword* keyword = self->keywords40[response];
                int subtype = keyword ? 0 : 2;
                LocalTESTopicInfo* info = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, 0, subtype,
                    (LocalTESObjectREFR*)pPlayer_2, target, 0, 0, keyword);
                if (info)
                    result = info->topic;
            }
            else
                result = self->topics20[response];
        }
        else
        {
            if ((self->flags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[response + 4]) != 0)
            {
                int subtype = self->keywordsB8[response] ? 0 : 2;
                LocalTESTopicInfo* info = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, 0, subtype,
                    (LocalTESObjectREFR*)pPlayer_2, target, 0, 0, 0);
                if (info)
                    result = info->topic;
            }
            else
                result = self->topics98[response];
        }
    }
    if (smart.ptr)
        smart.ptr->handleRef.ReleaseHandleRef();
    return result;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_GetCurrentTopic
#pragma pop_macro("LocalBGSDialogueBranch")
#pragma pop_macro("LocalBGSKeyword")
#pragma pop_macro("LocalBGSSceneActionPlayerDialogue")
#pragma pop_macro("LocalBGSScene")
#pragma pop_macro("LocalBGSStoryTeller")
#pragma pop_macro("LocalBSHandleRefObject")
#pragma pop_macro("BGSSceneActionPlayerDialogue_GetCurrentTopic")
#pragma pop_macro("LocalSmartPtr")
#pragma pop_macro("LocalTESObjectREFR")
#pragma pop_macro("LocalTESQuest")
#pragma pop_macro("LocalTESTopicInfo")
#pragma pop_macro("LocalTESTopic")

// @f4 0x1402c63c0
namespace ns_BGSSceneActionPlayerDialogue_GetActionPercentDone {
// src: PC_PDB_2019 0x1402c63c0 (declaration types; members are read and written at byte offsets)

extern float real_42c80000;
extern uint64_t pPlayer_2;
bool DialogueItem_HasNextResponse(uint8_t*);
float Actor_GetPercentVoiceDone(uint8_t*);
uint8_t* AIProcess_GetGreetingInfo(uint8_t*);

float BGSSceneActionPlayerDialogue_GetActionPercentDone(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    bool r3;
    uint64_t t4;
    if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0xe) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0x19) & (uint8_t)0x1) != (uint8_t)0x0)) {
            t0 = pPlayer_2;
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x300);
            r2 = AIProcess_GetGreetingInfo((uint8_t*)t1);
            if (((uint64_t)r2 != (uint64_t)0)) {
                r3 = DialogueItem_HasNextResponse(r2);
                if (((uint8_t)r3 == (uint8_t)0x0)) {
                    t4 = pPlayer_2;
                    return Actor_GetPercentVoiceDone((uint8_t*)t4);
                } else {
                    return 0.0f;
                }
            } else {
                return real_42c80000;
            }
        } else {
            return 0.0f;
        }
    } else {
        return real_42c80000;
    }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_GetActionPercentDone

// @f4 0x1402c6430
namespace ns_BGSSceneActionPlayerDialogue_ResetSpeechChallengeTopicInfosFunctor_operator_call {
void TESTopic_ResetChallengeInfos(void*, void*);

int BGSSceneActionPlayerDialogue_ResetSpeechChallengeTopicInfosFunctor_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESTopic_ResetChallengeInfos(apArg2, apArg2);
    }
    return 1;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_ResetSpeechChallengeTopicInfosFunctor_operator_call

// @f4 0x1402c6460
namespace ns_BGSSceneActionPlayerDialogue_lambda_c0e7b689_operator_call {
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
int BGSSceneActionPlayerDialogue_lambda_c0e7b689_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_c0e7b689_operator_call

// @f4 0x1402c6490
namespace ns_BGSSceneActionPlayerDialogue_lambda_c0e7b689_helper_func_cdecl {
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
int BGSSceneActionPlayerDialogue_lambda_c0e7b689_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_c0e7b689_helper_func_cdecl

// @f4 0x1402c64d0
namespace ns_BGSSceneActionPlayerDialogue_lambda_28c40d9a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionPlayerDialogue_lambda_28c40d9a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_28c40d9a_operator_call

// @f4 0x1402c6500
namespace ns_BGSSceneActionPlayerDialogue_lambda_c43562b3_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionPlayerDialogue_lambda_c43562b3_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_c43562b3_operator_call

// @f4 0x1402c6520
namespace ns_EvaluateSpeechChallengeText {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();

class DynamicMemoryManagementPol {};
template <class Char, int Max, class Policy> class BSStringT : public Policy {
public:
  BSStringT() throw() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() throw() {
    Char *mem = pString;
    if (mem) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, mem, false);
    }
  }
  Char *pString;
  unsigned short sLen, sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *self, char const *apString, unsigned __int64 auiMaxLen) throw();

extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) throw() : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return pObject; }
  T *operator->() const throw() { return pObject; }
};

class TESObjectREFR;
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}
template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class ExtraDataList;
class AIProcess;
class DialogueItem {
public:
  char data[0x18];
  class TESTopicInfo *pInfo;
};
class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Refr0();
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
class MenuTopicManager {
public:
  char data[0x14];
  BSPointerHandle<TESObjectREFR> hSpeaker;
};
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

class TESTopicInfo : public TESForm {
public:
  char infoData[0x44 - 0x20];
  unsigned short wFlags;
  bool GetSaid() const throw() { return (wFlags >> 14) & 1; }
};
class TESQuest : public TESForm {
public:
  char questData[0x50 - 0x20];
  unsigned uiInstanceID;
};

extern bool TESTopicInfo_HasPrompt(TESTopicInfo const *self) throw();
extern char const *TESTopicInfo_GetPrompt(TESTopicInfo const *self) throw();
extern int TESTopicInfo_GetSuccessLevel(TESTopicInfo const *self) throw();
extern int TESTopicInfo_GetChallengeLevel(TESTopicInfo const *self) throw();
extern DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self) throw();
extern DialogueItem *ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList *self) throw();
extern void BGSQuestInstanceText_ParseString(BSString &aInOutText, TESQuest const *apQuest, unsigned int auiInstanceID) throw();
extern void DialogueMenuUtils_SetButtonText(unsigned char byButtonID, BSString &astrButtonText, unsigned char abyChallengeValue, bool abAlreadySaid) throw();

extern Setting sDialogResponsePositive, sDialogResponseNegative, sDialogResponseNeutral, sDialogResponseQuestion;

// src: PC_PDB_2019 0x1402c6520
void EvaluateSpeechChallengeText(TESTopicInfo *apInfo, unsigned char byActionType, TESTopicInfo *apResponse, TESQuest *apParentQuest) {
  BSString strInfoText;
  unsigned int challenge = 0;
  if (apInfo) {
    if (TESTopicInfo_HasPrompt(apInfo)) {
      BSStringT_char_1_DynamicMemoryManagementPol_Set(&strInfoText, TESTopicInfo_GetPrompt(apInfo), 0);
    } else {
      switch (byActionType) {
      case 0:
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&strInfoText, sDialogResponsePositive.uValue.str, 0);
        break;
      case 1:
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&strInfoText, sDialogResponseNegative.uValue.str, 0);
        break;
      case 2:
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&strInfoText, sDialogResponseNeutral.uValue.str, 0);
        break;
      case 3:
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&strInfoText, sDialogResponseQuestion.uValue.str, 0);
        break;
      }
    }
    if (TESTopicInfo_GetSuccessLevel(apInfo) == -1)
      challenge = TESTopicInfo_GetChallengeLevel(apInfo);
  }
  bool said = false;
  if (apInfo)
    said = apInfo->GetSaid();
  if (apResponse && said)
    said = apResponse->GetSaid();
  if (!said) {
    BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker);
    if (spspeaker) {
      Actor *actor = spspeaker->AsActor();
      DialogueItem *item = actor ? AIProcess_GetGreetingInfo(actor->pCurrentProcess) : ExtraDataList_GetExtraSayToTopicDialogueItem(spspeaker->spExtraList);
      if (item && item->pInfo == apResponse)
        said = true;
    }
  }
  if (apParentQuest)
    BGSQuestInstanceText_ParseString(strInfoText, apParentQuest, apParentQuest->uiInstanceID);
  DialogueMenuUtils_SetButtonText(byActionType, strInfoText, challenge, said);
}
}   // namespace ns_EvaluateSpeechChallengeText

// @f4 0x1402c6720
namespace ns_BGSSceneActionPlayerDialogue_lambda_72a3dd98_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionPlayerDialogue_lambda_72a3dd98_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_72a3dd98_operator_call

// @f4 0x1402c67a0
namespace ns_BGSSceneActionPlayerDialogue_lambda_28e90981_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionPlayerDialogue_lambda_28e90981_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_28e90981_operator_call

// @f4 0x1402c6830
namespace ns_BGSSceneActionPlayerDialogue_lambda_f17d5035_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionPlayerDialogue_lambda_f17d5035_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_f17d5035_operator_call

// @f4 0x1402c6880
namespace ns_BGSSceneActionPlayerDialogue_lambda_f17d5035_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionPlayerDialogue_lambda_f17d5035_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_f17d5035_helper_func_cdecl

// @f4 0x1402c6900
namespace ns_BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_operator_call

// @f4 0x1402c6920
namespace ns_BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_helper_func_cdecl

// @f4 0x1402c6990
namespace ns_BGSSceneActionPlayerDialogue_lambda_4978c533_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_4978c533_operator_call

// @f4 0x1402c69d0
namespace ns_BGSSceneActionPlayerDialogue_lambda_80353a6a_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSSceneActionPlayerDialogue_lambda_80353a6a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_80353a6a_operator_call

// @f4 0x1402c6a10
namespace ns_BGSSceneActionPlayerDialogue_lambda_77e06a6f_operator_call {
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
int BGSSceneActionPlayerDialogue_lambda_77e06a6f_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_77e06a6f_operator_call

// @f4 0x1402c6a40
namespace ns_BGSSceneActionConversationBase_ForEachResponseTopic {
void TESTopic_ResetChallengeInfos(void* obj);

struct Owner
{
    char pad[0x20];
    void* items[4];     // 0x20

    int BGSSceneActionConversationBase_ForEachResponseTopic();
};

int Owner::BGSSceneActionConversationBase_ForEachResponseTopic()
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= 4)
            done = true;
        else
        {
            if (items[i])
                TESTopic_ResetChallengeInfos(items[i]);
            ++i;
        }
    }
    return 1;
}
}   // namespace ns_BGSSceneActionConversationBase_ForEachResponseTopic

// @f4 0x1402c6a90
namespace ns_BGSSceneActionPlayerDialogue_dtor {
extern "C" void* BGSSceneAction_vftable[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct Arr {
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

struct ExtraObj {
    void* vtbl;
    uint64_t pad08[12];
    Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~ExtraObj();
};

ExtraObj::~ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = BGSSceneAction_vftable;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_dtor

// @f4 0x1402c6ae0
namespace ns_BSPointerHandleSmartPointer_operator_assign_BGSSceneActionPlayerDialogue {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& BSPointerHandleSmartPointer_operator_assign_BGSSceneActionPlayerDialogue(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace ns_BSPointerHandleSmartPointer_operator_assign_BGSSceneActionPlayerDialogue

// @f4 0x1402c6b30
namespace ns_BGSSceneActionPlayerDialogue_scalar_deleting_dtor {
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

Object* BGSSceneActionPlayerDialogue_scalar_deleting_dtor(Object* apArg1, int apArg2)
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
}   // namespace ns_BGSSceneActionPlayerDialogue_scalar_deleting_dtor

// @f4 0x1402c6be0
namespace ns_ActorValue_QCHARISMA {
// ActorValue_QCHARISMA: the pointer at +0x88 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    void*    value;  // 88
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QCHARISMA()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QCHARISMA

// @f4 0x1429c0240
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPlayerDialogue {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPlayerDialogue();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPlayerDialogue() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPlayerDialogue);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPlayerDialogue

// @f4 0x1429c0270
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionPlayerDialogue {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionPlayerDialogue(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionPlayerDialogue

// @f4 0x1429c0280
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSSceneActionPlayerDialogue {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSSceneActionPlayerDialogue

// @f4 0x1429c02d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue

// @f4 0x1429c02e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue

// @f4 0x1429c02f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue

// @f4 0x1429c0300
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue

// @f4 0x1429c0310
namespace ns_init_DEG_15_BGSSceneActionPlayerDialogue {
extern float DEG_1_BGSSceneActionPlayerDialogue;
extern float real_41700000;
extern float DEG_15_BGSSceneActionPlayerDialogue;

void init_DEG_15_BGSSceneActionPlayerDialogue()
{
	DEG_15_BGSSceneActionPlayerDialogue = real_41700000 * DEG_1_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_DEG_15_BGSSceneActionPlayerDialogue

// @f4 0x1429c0330
namespace ns_init_DEG_1_BGSSceneActionPlayerDialogue {
extern float DEG_TO_RAD_BGSSceneActionPlayerDialogue;
extern float DEG_1_BGSSceneActionPlayerDialogue;

void init_DEG_1_BGSSceneActionPlayerDialogue()
{
    DEG_1_BGSSceneActionPlayerDialogue = DEG_TO_RAD_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_DEG_1_BGSSceneActionPlayerDialogue

// @f4 0x1429c0350
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionPlayerDialogue {
extern unsigned char EmptyIdentifierSC_BGSSceneActionPlayerDialogue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionPlayerDialogue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionPlayerDialogue, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionPlayerDialogue

// @f4 0x1429c0360
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionPlayerDialogue {
extern float fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
extern float fBS2HkScaleSC_BGSSceneActionPlayerDialogue;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionPlayerDialogue()
{
    fBS2HkScaleSC_BGSSceneActionPlayerDialogue = 1.0f / fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionPlayerDialogue

// @f4 0x1429c0380
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue {
extern float DEG_15_BGSSceneActionPlayerDialogue;
extern float fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue()
{
    fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue = DEG_15_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue

// @f4 0x1429c03a0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPlayerDialogue {
extern float DEG_15_BGSSceneActionPlayerDialogue;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPlayerDialogue;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPlayerDialogue()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPlayerDialogue = DEG_15_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPlayerDialogue

// @f4 0x1429c03c0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionPlayerDialogue {
extern float DEG_1_BGSSceneActionPlayerDialogue;
extern float fSmallAngleS_BGSSceneActionPlayerDialogue;

void init_Movement_Constants_fSmallAngleS_BGSSceneActionPlayerDialogue()
{
    fSmallAngleS_BGSSceneActionPlayerDialogue = DEG_1_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionPlayerDialogue

// @f4 0x1429c03e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionPlayerDialogue {
extern float DEG_1_BGSSceneActionPlayerDialogue;
extern float fSmallAngleSpeedS_BGSSceneActionPlayerDialogue;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionPlayerDialogue()
{
    fSmallAngleSpeedS_BGSSceneActionPlayerDialogue = DEG_1_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionPlayerDialogue

// @f4 0x1429c0400
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPlayerDialogue {
extern "C" float fBS2HkScaleSC_BGSSceneActionPlayerDialogue;
extern "C" float vBS2HkScaleSC_BGSSceneActionPlayerDialogue;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSSceneActionPlayerDialogue;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSSceneActionPlayerDialogue;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPlayerDialogue()
{
    float v = fBS2HkScaleSC_BGSSceneActionPlayerDialogue;
    vBS2HkScaleSC_BGSSceneActionPlayerDialogue = v;
    vBS2HkScaleSC_m128_f32_1_BGSSceneActionPlayerDialogue = v;
    vBS2HkScaleSC_m128_f32_2_BGSSceneActionPlayerDialogue = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPlayerDialogue

// @f4 0x1429c0430
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionPlayerDialogue {
extern "C" float fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
extern "C" float vHk2BSScaleSC_BGSSceneActionPlayerDialogue;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSSceneActionPlayerDialogue;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSSceneActionPlayerDialogue;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionPlayerDialogue()
{
    float v = fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
    vHk2BSScaleSC_BGSSceneActionPlayerDialogue = v;
    vHk2BSScaleSC_m128_f32_1_BGSSceneActionPlayerDialogue = v;
    vHk2BSScaleSC_m128_f32_2_BGSSceneActionPlayerDialogue = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSceneActionPlayerDialogue

// @f4 0x142b62220
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPlayerDialogue {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSceneActionPlayerDialogue

// @f4 0x142b62280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue

// @f4 0x142b62290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue

// @f4 0x142b622a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue

// @f4 0x142b622b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue
