// Functions of shared/tesforms/character/BGSSceneActionPlayerDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/BGSSceneAction.h"
#include "shared/HandleManager.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "AIProcess.h"
#include "Actor.h"
#include "fields/BGSSceneActionPlayerDialogue.h"
#include "types/BGSKeyword.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/BGSSceneActionConversationBase.h"
#include "types/ExtraDataList.h"
#include "types/MemoryManager.h"
#include "enums/BSContainer.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/SCENE_ACTION_TYPE.h"
#include "enums/CHARISMA_CHALLENGE_SUCCESS.h"

// @f4 0x1402c40d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionPlayerDialogue_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionPlayerDialogue_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_3917b636_operator_call

// @f4 0x1402c4120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionPlayerDialogue_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionPlayerDialogue_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_4b841932_operator_call

// @f4 0x1402c4170  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:60
namespace ns_BGSSceneActionPlayerDialogue_ctor {
struct BGSSceneActionPlayerDialogue
{
	void** pVtable;
	char pad08[0x88];
	volatile unsigned int iDialogueTarget;
	char pad94[0x4];
	volatile unsigned __int64 pNPCResponseTopicsA[4]; // +0x98
	volatile unsigned __int64 pNPCResponseSubtypeKeywordsA[4]; // +0xB8
	volatile unsigned __int64 pTopic;
	volatile unsigned int ePlayerInput;
};
void BGSSceneActionConversationBase_ctor(BGSSceneActionPlayerDialogue* apThis);
extern void* BGSSceneActionPlayerDialogue_vftable[];

BGSSceneActionPlayerDialogue* BGSSceneActionPlayerDialogue_ctor(BGSSceneActionPlayerDialogue* apThis)
{
	BGSSceneActionConversationBase_ctor(apThis);
	apThis->iDialogueTarget = 0xffffffff;
	apThis->ePlayerInput = 4;
	apThis->pVtable = BGSSceneActionPlayerDialogue_vftable;
	apThis->pTopic = 0;
	apThis->pNPCResponseTopicsA[0] = 0;
	apThis->pNPCResponseSubtypeKeywordsA[0] = 0;
	apThis->pNPCResponseTopicsA[1] = 0;
	apThis->pNPCResponseSubtypeKeywordsA[1] = 0;
	apThis->pNPCResponseTopicsA[2] = 0;
	apThis->pNPCResponseSubtypeKeywordsA[2] = 0;
	apThis->pNPCResponseTopicsA[3] = 0;
	apThis->pNPCResponseSubtypeKeywordsA[3] = 0;
	return apThis;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_ctor

// @f4 0x1402c41f0  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:75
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
    uint16_t m_currentform_sFormVersion; // 2b0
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

    uint32_t iDialogueTarget;      // 90 DTGT (DTID before form version 0x42)
    TESTopic* pNPCResponseTopicsA[4];    // 98
    TESTopic* pNPCResponseSubtypeKeywordsA[4];    // b8
};

// src: RTTI (vtable slot 1 of BGSSceneActionPlayerDialogue)
bool BGSSceneActionPlayerDialogue::Load(TESFile* apFile)
{
    bool result = BGSSceneAction_Load(apFile);
    bool done = false;
    while (!done && result) {
        apFile->NextChunk();
        bool bhandled = false;
        const ChunkID chunk = apFile->TESFile_GetTESChunk();
        for (uint32_t i = 0; !bhandled && i < 4; ++i) {
            if (chunk == pNPCResponseTopicChunksA[i]) {
                uint32_t uiid = 0;
                apFile->TESFile_GetChunkData_uint(&uiid, 4);
                pNPCResponseTopicsA[i] = (TESTopic*)(uintptr_t)uiid;
                bhandled = true;
            } else if (chunk == pNPCResponseSubtypeChunksA[i]) {
                uint32_t uiid = 0;
                apFile->TESFile_GetChunkData_uint(&uiid, 4);
                pNPCResponseSubtypeKeywordsA[i] = (TESTopic*)(uintptr_t)uiid;
                bhandled = true;
            }
        }
        if (!bhandled && !BGSSceneActionConversationBase_LoadChunk(apFile)) {
            switch (chunk) {
            case CHUNK_DTID:
                if (apFile->m_currentform_sFormVersion < 0x42) {
                    uint32_t iid;
                    result = apFile->TESFile_GetChunkData_uint(&iid, 4);
                    iDialogueTarget = iid;
                }
                break;
            case CHUNK_DTGT: {
                uint32_t iid;
                result = apFile->TESFile_GetChunkData_uint(&iid, 4);
                iDialogueTarget = iid;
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

// @f4 0x1402c4380  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:140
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
    TESQuest* pParentQuest;    // a8
};

class TESTopic : public TESForm
{
public:
    void TESTopic_SetSceneforTopic(BGSScene* scene);                          // registers the scene with the topic

    uint8_t pad20[0x40 - 0x20];
    TESQuest* pOwnerQuest;     // 40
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

    uint32_t iDialogueTarget;      // 90
    TESTopic* pNPCResponseTopicsA[4];    // 98
    BGSKeyword* pNPCResponseSubtypeKeywordsA[4]; // b8
};

// src: RTTI (vtable slot 2 of BGSSceneActionPlayerDialogue)
void BGSSceneActionPlayerDialogue::InitItem(BGSScene* apParentScene)
{
    BGSSceneActionConversationBase_InitItem(apParentScene);
    for (uint32_t i = 0; i < 4; ++i) {
        if (FixupForm(pNPCResponseTopicsA[i], apParentScene) && pNPCResponseTopicsA[i]) {
            pNPCResponseTopicsA[i]->pOwnerQuest = apParentScene->pParentQuest;
            pNPCResponseTopicsA[i]->TESTopic_SetSceneforTopic(apParentScene);
        }
        FixupForm(pNPCResponseSubtypeKeywordsA[i], apParentScene);
    }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_InitItem

// @f4 0x1402c44a0  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:912
namespace ns_BGSSceneActionPlayerDialogue_Copy {
struct Arg1;
struct BGSSceneActionPlayerDialogue;

struct Arg1
{
	char pad00[0x90];
	unsigned int iDialogueTarget;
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

struct BGSSceneActionPlayerDialogue
{
	char pad00[0x90];
	unsigned int iDialogueTarget;
	char pad94[0x4];
	unsigned __int64 pNPCResponseTopicsA[4]; // +0x98
	unsigned __int64 pNPCResponseSubtypeKeywordsA[4]; // +0xB8
};

void BGSSceneActionConversationBase_Copy();

void BGSSceneActionPlayerDialogue_Copy(BGSSceneActionPlayerDialogue* apThis, Arg1* apCopy)
{
	BGSSceneActionConversationBase_Copy();
	apThis->iDialogueTarget = apCopy->iDialogueTarget;
	apThis->pNPCResponseTopicsA[0] = apCopy->u98;
	apThis->pNPCResponseSubtypeKeywordsA[0] = apCopy->ub8;
	apThis->pNPCResponseTopicsA[1] = apCopy->ua0;
	apThis->pNPCResponseSubtypeKeywordsA[1] = apCopy->uc0;
	apThis->pNPCResponseTopicsA[2] = apCopy->ua8;
	apThis->pNPCResponseSubtypeKeywordsA[2] = apCopy->uc8;
	apThis->pNPCResponseTopicsA[3] = apCopy->ub0;
	unsigned __int64 ud02 = apCopy->ud0;
	apThis->pNPCResponseSubtypeKeywordsA[3] = ud02;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_Copy

// @f4 0x1402c4660  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:906
namespace ns_BGSSceneActionPlayerDialogue_GetActionType {
class BGSSceneActionPlayerDialogue;

unsigned int BGSSceneActionPlayerDialogue_GetActionType(const BGSSceneActionPlayerDialogue*)
{
    return SAT_PLAYER_DIALOGUE;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_GetActionType

// @f4 0x1402c4670  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:897
namespace ns_BGSSceneActionPlayerDialogue_SetInput {
struct Type_145aa4388;
struct BGSSceneActionPlayerDialogue;

struct Type_145aa4388
{
	char pad00[0xd3c];
	unsigned int ud3c;
};

struct BGSSceneActionPlayerDialogue
{
	char pad00[0xe0];
	unsigned int ePlayerInput;
};

extern Type_145aa4388* pPlayer;

void BGSSceneActionPlayerDialogue_SetInput(BGSSceneActionPlayerDialogue* apThis)
{
	Type_145aa4388* v0 = pPlayer;
	apThis->ePlayerInput = pPlayer->ud3c;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_SetInput

// @f4 0x1402c5cc0  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:1060
namespace ns_BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo {
void TESTopic_ResetChallengeInfos(__int64);

struct BGSSceneActionPlayerDialogue
{
    uint8_t pad[0x20]; // +0x0
    void* pResponseTopicsA[4]; // +0x20
    void ResetSpeechChallengeInfo();
};

static inline bool HasMore(uint32_t index, uint32_t count)
{
    return index < count && index <= count;
}

void BGSSceneActionPlayerDialogue::ResetSpeechChallengeInfo()
{
    uint32_t count = 4;
    uint32_t index = 0;
    while (HasMore(index, count))
    {
        void* topic = pResponseTopicsA[index];
        if (topic != 0)
        {
            TESTopic_ResetChallengeInfos((__int64)topic);
        }
        ++index;
    }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo

// @f4 0x1402c5d00  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:854
namespace ns_BGSSceneActionPlayerDialogue_LoadGame {
class BGSScene;

struct Reader;

void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSSceneAction_LoadGame(void* first, void* second, void* third);


struct BGSSceneActionPlayerDialogue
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
    uint64_t pOutputModel;
    uint64_t iHeadTrackTargetA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t pCurrentTopic;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESTopic* pTopic;
};

TESTopic* ReadTopic(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(formID));
}

void BGSSceneActionPlayerDialogue_LoadGame(BGSSceneActionPlayerDialogue* data, BGSScene* apParentScene, Reader* apLoadGameBuffer)
{
    data->pTopic = ReadTopic(apLoadGameBuffer);
    return BGSSceneAction_LoadGame(data, apParentScene, apLoadGameBuffer);
}
}   // namespace ns_BGSSceneActionPlayerDialogue_LoadGame

// @f4 0x1402c5d80  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:861
namespace ns_BGSSceneActionPlayerDialogue_SaveGame {
struct BGSSceneActionPlayerDialogue;

struct BGSSceneActionPlayerDialogue
{
	char pad00[0xd8];
	unsigned __int64 pTopic;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(unsigned __int64, unsigned __int64, unsigned int);
void BGSSceneAction_SaveGame(BGSSceneActionPlayerDialogue*, unsigned __int64);

void BGSSceneActionPlayerDialogue_SaveGame(BGSSceneActionPlayerDialogue* apThis, unsigned __int64 apSaveGameBuffer)
{
	BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, apThis->pTopic, 0);
	BGSSceneAction_SaveGame(apThis, apSaveGameBuffer);
}
}   // namespace ns_BGSSceneActionPlayerDialogue_SaveGame

// @f4 0x1402c5dc0  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:869
namespace ns_BGSSceneActionPlayerDialogue_Revert {
struct BGSSceneActionPlayerDialogue;

struct BGSSceneActionPlayerDialogue
{
	char pad00[0x10];
	unsigned int iFlags;
	char pad14[0x74];
	unsigned __int64 pCurrentTopic;
	char pad90[0x48];
	unsigned __int64 pTopic;
	unsigned int ue0;
};

unsigned __int64 BGSSceneAction_Revert();

void BGSSceneActionPlayerDialogue_Revert(BGSSceneActionPlayerDialogue* apThis)
{
	apThis->iFlags = apThis->iFlags & 0xfdffbfff;
	apThis->pTopic = 0;
	unsigned __int64 revert = BGSSceneAction_Revert();
	unsigned __int64 v0 = revert;
	apThis->ue0 = 4;
	apThis->pCurrentTopic = 0;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_Revert

// @f4 0x1402c5ea0  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:1001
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
extern TESObjectREFR *pPlayer;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
void EvaluateSpeechChallengeText(TESTopicInfo *apInfo, unsigned char byActionType,
                                 TESTopicInfo *apResponse, TESQuest *apParentQuest) throw();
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
  for (unsigned char bytype = 0; bytype < 4; ++bytype) {
    TESTopicInfo *pinfo;
    TESTopicInfo *presponse;
    if (spref == TESObjectREFR_pPlayerRefr) {
      BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker);
      pinfo = GetCurrentTopicInfo(apParentScene, spspeaker, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(bytype));
      presponse = GetCurrentTopicInfo(apParentScene, spref, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(bytype));
    } else {
      pinfo = GetCurrentTopicInfo(apParentScene, spref, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(bytype));
      presponse = GetCurrentTopicInfo(apParentScene, pPlayer, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(bytype));
    }
    EvaluateSpeechChallengeText(pinfo, bytype, presponse, pquest);
  }
}
}   // namespace ns_BGSSceneActionPlayerDialogue_DisplaySpeechChallenge

// @f4 0x1402c6050  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:761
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

struct TESObjectREFR
{
    char pad00[0x20];
    LocalBSHandleRefObject handleRef;
};

struct LocalSmartPtr
{
    TESObjectREFR* ptr;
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

struct TESTopicInfo
{
    char pad00[0x20];
    LocalTESTopic* pParentTopic;
};

TESTopicInfo* BGSStoryTeller_GetRunningQuestTopicInfo(void* storyTeller, int type, int subtype,
    TESObjectREFR* speaker, TESObjectREFR* target,
    LocalTESTopic* topic, LocalBGSDialogueBranch* branch, LocalBGSKeyword* keyword);

extern void* pPlayer;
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
    const LocalBGSScene* scene, TESObjectREFR* target)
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
        if (target != pPlayer)
        {
            if ((self->flags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[response]) != 0)
            {
                LocalBGSKeyword* keyword = self->keywords40[response];
                int subtype = keyword ? 0 : 2;
                TESTopicInfo* info = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_PLAYERDIALOGUE, subtype,
                    (TESObjectREFR*)pPlayer, target, 0, 0, keyword);
                if (info)
                    result = info->pParentTopic;
            }
            else
                result = self->topics20[response];
        }
        else
        {
            if ((self->flags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[response + 4]) != 0)
            {
                int subtype = self->keywordsB8[response] ? 0 : 2;
                TESTopicInfo* info = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_PLAYERDIALOGUE, subtype,
                    (TESObjectREFR*)pPlayer, target, 0, 0, 0);
                if (info)
                    result = info->pParentTopic;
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

// @f4 0x1402c63c0  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:1030
// src: PC_PDB_2019 0x1402c63c0 (declaration types; members are read and written at byte offsets)

extern uint64_t pPlayer;
bool DialogueItem_HasNextResponse(uint8_t*);
float Actor_GetPercentVoiceDone(uint8_t*);
uint8_t* AIProcess_GetGreetingInfo(uint8_t*);

float BGSSceneActionPlayerDialogue_GetActionPercentDone(uint8_t* self, uint8_t* apParentScene)
{
    uint64_t t0;
    uint64_t t1;
    uint8_t* greetingInfo;
    bool hasNextResponse;
    uint64_t t4;
    if (((uint8_t)((uint8_t)(((fields::BGSSceneActionPlayerDialogue *)self)->iFlags >> (uint8_t)0xe) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((uint8_t)((uint8_t)(((fields::BGSSceneActionPlayerDialogue *)self)->iFlags >> (uint8_t)0x19) & (uint8_t)0x1) != (uint8_t)0x0)) {
            t0 = pPlayer;
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x300);
            greetingInfo = AIProcess_GetGreetingInfo((uint8_t*)t1);
            if (((uint64_t)greetingInfo != (uint64_t)0)) {
                hasNextResponse = DialogueItem_HasNextResponse(greetingInfo);
                if (((uint8_t)hasNextResponse == (uint8_t)0x0)) {
                    t4 = pPlayer;
                    return Actor_GetPercentVoiceDone((uint8_t*)t4);
                } else {
                    return 0.0f;
                }
            } else {
                return 100.0f;
            }
        } else {
            return 0.0f;
        }
    } else {
        return 100.0f;
    }
}

// @f4 0x1402c6430  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:1070
namespace ns_BGSSceneActionPlayerDialogue_ResetSpeechChallengeTopicInfosFunctor_operator_call {
void TESTopic_ResetChallengeInfos(void*, void*);

int BGSSceneActionPlayerDialogue_ResetSpeechChallengeTopicInfosFunctor_operator_call(void* apArg1, void* apTopic)
{
    if (apTopic != 0)
    {
        TESTopic_ResetChallengeInfos(apTopic, apTopic);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_ResetSpeechChallengeTopicInfosFunctor_operator_call

// @f4 0x1402c6460  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSSceneActionPlayerDialogue_lambda_c0e7b689_operator_call(void* self, Closable21e* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1402c6490  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSceneActionPlayerDialogue_lambda_c0e7b689_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1402c64d0  game/ai/AIProcess.h:1380
namespace ns_BGSSceneActionPlayerDialogue_lambda_28c40d9a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionPlayerDialogue_lambda_28c40d9a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_28c40d9a_operator_call

// @f4 0x1402c6500  game/ai/AIProcess.h:1395
namespace ns_BGSSceneActionPlayerDialogue_lambda_c43562b3_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSSceneActionPlayerDialogue_lambda_c43562b3_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_c43562b3_operator_call

// @f4 0x1402c6520  shared/tesforms/character/BGSSceneActionPlayerDialogue.cpp:928
namespace ns_EvaluateSpeechChallengeText {
class TESTopicInfo;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();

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
        (static_cast<unsigned int>(spSmartPointerOut.pObject->m_uiRefCount) >> 11) != iIndex) {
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

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class DialogueItem {
public:
  char lResponses[0x18];
  class TESTopicInfo *pInfo;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Refr0();
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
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
  unsigned short m_Data_usFlags;
  bool GetSaid() const throw() { return (m_Data_usFlags >> 14) & 1; }
};
class TESQuest : public TESForm {
public:
  char questData[0x50 - 0x20];
  unsigned uiCurrentInstanceID;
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
  unsigned int edifficulty = 0;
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
    if (TESTopicInfo_GetSuccessLevel(apInfo) == CC_SUCCESS_NONE)
      edifficulty = TESTopicInfo_GetChallengeLevel(apInfo);
  }
  bool bheard = false;
  if (apInfo)
    bheard = apInfo->GetSaid();
  if (apResponse && bheard)
    bheard = apResponse->GetSaid();
  if (!bheard) {
    BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker);
    if (spspeaker) {
      Actor *pact = spspeaker->AsActor();
      DialogueItem *item = pact ? AIProcess_GetGreetingInfo(pact->pCurrentProcess) : ExtraDataList_GetExtraSayToTopicDialogueItem(spspeaker->spExtraList);
      if (item && item->pInfo == apResponse)
        bheard = true;
    }
  }
  if (apParentQuest)
    BGSQuestInstanceText_ParseString(strInfoText, apParentQuest, apParentQuest->uiCurrentInstanceID);
  DialogueMenuUtils_SetButtonText(byActionType, strInfoText, edifficulty, bheard);
}
}   // namespace ns_EvaluateSpeechChallengeText

// @f4 0x1402c6720  bsmain/BSQueuedResourceCollection.h:216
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

// @f4 0x1402c67a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSceneActionPlayerDialogue_lambda_28e90981_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSSceneActionPlayerDialogue_lambda_28e90981_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_28e90981_operator_call

// @f4 0x1402c6830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionPlayerDialogue_lambda_f17d5035_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionPlayerDialogue_lambda_f17d5035_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_f17d5035_operator_call

// @f4 0x1402c6880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionPlayerDialogue_lambda_f17d5035_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSceneActionPlayerDialogue_lambda_f17d5035_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_f17d5035_helper_func_cdecl

// @f4 0x1402c6900  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1402c6920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_eb1c0c0a_helper_func_cdecl

// @f4 0x1402c6990  game/ai/AIProcess.h:1441
namespace ns_BGSSceneActionPlayerDialogue_lambda_4978c533_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_4978c533_operator_call

// @f4 0x1402c69d0  game/ai/AIProcess.h:1453
namespace ns_BGSSceneActionPlayerDialogue_lambda_80353a6a_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSSceneActionPlayerDialogue_lambda_80353a6a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_80353a6a_operator_call

// @f4 0x1402c6a10  game/ai/AIProcess.h:1441
namespace ns_BGSSceneActionPlayerDialogue_lambda_77e06a6f_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSSceneActionPlayerDialogue_lambda_77e06a6f_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_lambda_77e06a6f_operator_call

// @f4 0x1402c6a40  shared/tesforms/character/BGSSceneActionConversationBase.h:100
namespace ns_BGSSceneActionConversationBase_ForEachResponseTopic {
void TESTopic_ResetChallengeInfos(void* obj);

struct BGSSceneActionConversationBase
{
    char pad[0x20];
    void* items[4];     // 0x20

    int BGSSceneActionConversationBase_ForEachResponseTopic();
};

int BGSSceneActionConversationBase::BGSSceneActionConversationBase_ForEachResponseTopic()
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
    return BSContainer::Continue;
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

struct BGSSceneActionPlayerDialogue {
    void* vtbl;
    uint64_t pad08[12];
    Arr iHeadTrackTargetA;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~BGSSceneActionPlayerDialogue();
};

BGSSceneActionPlayerDialogue::~BGSSceneActionPlayerDialogue() {
    iHeadTrackTargetA.Clear();
    BSTArrayBase_dtor(&iHeadTrackTargetA.base);
    BSTArrayHeapAllocator_dtor(&iHeadTrackTargetA.alloc);
    vtbl = BGSSceneAction_vftable;
}
}   // namespace ns_BGSSceneActionPlayerDialogue_dtor

// @f4 0x1402c6ae0
struct Counted
{
    virtual void unknown000();
    virtual void DeleteThis();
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
                oldCounted->DeleteThis();
        }
    }
    return *self;
}

// @f4 0x1402c6b30
namespace ns_BGSSceneActionPlayerDialogue_scalar_deleting_dtor {
struct BGSSceneActionPlayerDialogue;

struct BGSSceneActionPlayerDialogue
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* iHeadTrackTargetA_pBuffer; // +0x68
    uint8_t pad70[0x8];
    int iHeadTrackTargetA_iSize; // +0x78
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSSceneAction_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, BGSSceneActionPlayerDialogue*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

BGSSceneActionPlayerDialogue* BGSSceneActionPlayerDialogue_scalar_deleting_dtor(BGSSceneActionPlayerDialogue* apArg1, int apArg2)
{
    if (apArg1->iHeadTrackTargetA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->iHeadTrackTargetA_pBuffer, apArg2);
        apArg1->iHeadTrackTargetA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->iHeadTrackTargetA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->iHeadTrackTargetA_pBuffer);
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

// @f4 0x1402c6be0  shared/ai/ActorValue.h:208
// ActorValue_QCHARISMA: the pointer at +0x88 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    void*    pCHARISMA;  // 88
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QCHARISMA()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pCHARISMA;
}

// @f4 0x1429c0240  bsmain/bspointerhandlemanager.h:615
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

// @f4 0x1429c0270  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSceneActionPlayerDialogue(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c0280  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// Original: dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity'. src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x1429c02d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue

// @f4 0x1429c02e0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue);
}

// @f4 0x1429c02f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue

// @f4 0x1429c0300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue

// @f4 0x1429c0310  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSceneActionPlayerDialogue {
extern float DEG_1_BGSSceneActionPlayerDialogue;
extern float DEG_15_BGSSceneActionPlayerDialogue;

void init_DEG_15_BGSSceneActionPlayerDialogue()
{
	DEG_15_BGSSceneActionPlayerDialogue = 15.0f * DEG_1_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_DEG_15_BGSSceneActionPlayerDialogue

// @f4 0x1429c0330  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSSceneActionPlayerDialogue;
extern float DEG_1_BGSSceneActionPlayerDialogue;

void init_DEG_1_BGSSceneActionPlayerDialogue()
{
    DEG_1_BGSSceneActionPlayerDialogue = DEG_TO_RAD_BGSSceneActionPlayerDialogue;
}

// @f4 0x1429c0350  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSceneActionPlayerDialogue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSceneActionPlayerDialogue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSceneActionPlayerDialogue, 0);
}

// @f4 0x1429c0360  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionPlayerDialogue {
extern float fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
extern float fBS2HkScaleSC_BGSSceneActionPlayerDialogue;

float init_bhkConvert_fBS2HkScaleSC_BGSSceneActionPlayerDialogue()
{
    fBS2HkScaleSC_BGSSceneActionPlayerDialogue = 1.0f / fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
    return 1.0f / fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSceneActionPlayerDialogue

// @f4 0x1429c0380  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue {
extern float DEG_15_BGSSceneActionPlayerDialogue;
extern float fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue()
{
    fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue = DEG_15_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSceneActionPlayerDialogue

// @f4 0x1429c03a0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BGSSceneActionPlayerDialogue;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPlayerDialogue;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPlayerDialogue()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSceneActionPlayerDialogue = DEG_15_BGSSceneActionPlayerDialogue;
}

// @f4 0x1429c03c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionPlayerDialogue {
extern float DEG_1_BGSSceneActionPlayerDialogue;
extern float fSmallAngleS_BGSSceneActionPlayerDialogue;

void init_Movement_Constants_fSmallAngleS_BGSSceneActionPlayerDialogue()
{
    fSmallAngleS_BGSSceneActionPlayerDialogue = DEG_1_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSceneActionPlayerDialogue

// @f4 0x1429c03e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionPlayerDialogue {
extern float DEG_1_BGSSceneActionPlayerDialogue;
extern float fSmallAngleSpeedS_BGSSceneActionPlayerDialogue;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionPlayerDialogue()
{
    fSmallAngleSpeedS_BGSSceneActionPlayerDialogue = DEG_1_BGSSceneActionPlayerDialogue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSceneActionPlayerDialogue

// @f4 0x1429c0400  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPlayerDialogue {
extern "C" float fBS2HkScaleSC_BGSSceneActionPlayerDialogue;
extern "C" float vBS2HkScaleSC_BGSSceneActionPlayerDialogue;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSSceneActionPlayerDialogue;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSSceneActionPlayerDialogue;

// Original: dynamic initializer for 'bhkConvert::vBS2HkScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPlayerDialogue()
{
    float v = fBS2HkScaleSC_BGSSceneActionPlayerDialogue;
    vBS2HkScaleSC_BGSSceneActionPlayerDialogue = v;
    vBS2HkScaleSC_m128_f32_1_BGSSceneActionPlayerDialogue = v;
    vBS2HkScaleSC_m128_f32_2_BGSSceneActionPlayerDialogue = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSceneActionPlayerDialogue

// @f4 0x1429c0430  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
extern "C" float vHk2BSScaleSC_BGSSceneActionPlayerDialogue;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSSceneActionPlayerDialogue;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSSceneActionPlayerDialogue;

// Original: dynamic initializer for 'bhkConvert::vHk2BSScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSSceneActionPlayerDialogue()
{
    float v = fHk2BSScaleSC_BGSSceneActionPlayerDialogue;
    vHk2BSScaleSC_BGSSceneActionPlayerDialogue = v;
    vHk2BSScaleSC_m128_f32_1_BGSSceneActionPlayerDialogue = v;
    vHk2BSScaleSC_m128_f32_2_BGSSceneActionPlayerDialogue = v;
}

// @f4 0x142b62220
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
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

// @f4 0x142b62280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSceneActionPlayerDialogue

// @f4 0x142b62290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSceneActionPlayerDialogue

// @f4 0x142b622a0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSSceneActionPlayerDialogue()
{
}

// @f4 0x142b622b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSceneActionPlayerDialogue
