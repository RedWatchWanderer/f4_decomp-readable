// Functions of shared/tesforms/character/TESTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <new>
#include "Setting.h"

// @f4 0x1406189c0
namespace ns_TESTopic_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// The kinds of dialogue topic.  src: PC_PDB_2019 (enum name); values src: reasoned
enum DIALOGUE_TYPE {
    DIALOGUE_TYPE_0 = 0
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BGSDialogueBranch;
class TESQuest;
class BGSKeyword;
class TESTopicInfo;

// A dialogue topic: the lines an actor can say about one subject.  src: PC_PDB_2019 (class name, field names)
class TESTopic : public TESForm, public TESFullName {
public:
    // src: PC_PDB_2019 (bound name)
    TESTopic(DIALOGUE_TYPE type);
    virtual ~TESTopic();
    // src: PC_PDB_2019 (class name)
    class InfoTree;
    // The topic's flags and type.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct DIALOGUE_DATA {
        uint8_t ucFlags;
        uint8_t ucType;
        uint16_t usSubtype;
    } m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
    BGSDialogueBranch* pOwnerBranch;
    TESQuest* pOwnerQuest;
    BGSKeyword* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    InfoTree* pInfoTree;
    unsigned int uiNumTopicInfos;
    unsigned int uiTopicInfoAllocSize;
    unsigned int uiFirstFileOffset;
    BSFixedString cFormEditorID;
};

TESTopic::TESTopic(DIALOGUE_TYPE type)
    : pOwnerBranch(0), pOwnerQuest(0), pSubtypeKeyword(0), pTopicInfosA(0), pInfoTree(0), uiNumTopicInfos(0),
      uiTopicInfoAllocSize(0), uiFirstFileOffset(0)
{
    memset(&m_Data, 0, sizeof(m_Data));
    m_Data.ucType = (uint8_t)type;
    m_uiPriorityAndJournalIndex = 0x32000000;
    formType = 0x4e;
}
}   // namespace ns_TESTopic_ctor

// @f4 0x140618a50
namespace ns_TESTopic_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();
    void* pData;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
};

class __declspec(novtable) TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName() {}
    BSFixedStringCS sFullName;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();
    char pad08[0x18];
};

class TESTopic;

class TESTopicInfo
{
public:
    virtual ~TESTopicInfo();
    void SetInfoIndex(unsigned short ausIndex);
};

class TESQuest
{
public:
    void RemoveTopic(TESTopic* apTopic);
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    void EraseEntry(Entry* apEntry, const Key& arKey)
    {
        if (apEntry->pNext)
        {
            Entry* pPrev = 0;
            do
            {
                if (apEntry->key == arKey)
                {
                    Entry* pNext = apEntry->pNext;
                    if (pNext == pSentinel)
                    {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        apEntry->pNext = 0;
                    }
                    else
                    {
                        apEntry->pNext = 0;
                        memcpy_s(apEntry, sizeof(Entry), pNext, sizeof(Entry));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                    return;
                }
                pPrev = apEntry;
                apEntry = apEntry->pNext;
            } while (apEntry != pSentinel);
        }
    }

    void EraseCRC(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        if (pEntries)
            EraseEntry(&pEntries[uiHash & (uiCapacity - 1)], arKey);
    }

    void ErasePointer(const Key& arKey)
    {
        if (pEntries)
            EraseEntry(&pEntries[(unsigned int)((unsigned __int64)arKey >> 3) & (uiCapacity - 1)], arKey);
    }

    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    unsigned int uiCapacity;  // 0c
    unsigned int uiFree;      // 10
    unsigned int uiGood;      // 14
    Entry* pSentinel;         // 18
    void* pAllocator;         // 20
    Entry* pEntries;          // 28
};

extern BSTHashMap<TESTopic*, void*> OldFileFormIDMap;
extern BSTHashMap<TESTopic*, void*> TESTopic_AllTopicInSceneMap;
extern TESTopic* TESTopic_pLastTopic;

class TESTopic : public TESForm, public TESFullName
{
public:
    virtual ~TESTopic();

    struct InfoTree
    {
        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }
    };

    unsigned int m_Data;                     // 30
    unsigned int m_uiPriorityAndJournalIndex;  // 34
    void* pOwnerBranch;                      // 38
    TESQuest* pOwnerQuest;                   // 40
    void* pSubtypeKeyword;                   // 48
    TESTopicInfo** pTopicInfosA;             // 50
    InfoTree* pInfoTree;                     // 58
    unsigned int uiNumTopicInfos;            // 60
    unsigned int uiTopicInfoAllocSize;       // 64
    unsigned int uiFirstFileOffset;          // 68
    BSFixedString cFormEditorID;             // 70
};

// src: PC_PDB_2019 0x140618a50
TESTopic::~TESTopic()
{
    OldFileFormIDMap.EraseCRC(this);
    if (pOwnerQuest)
    {
        pOwnerQuest->RemoveTopic(this);
    }
    for (unsigned int i = 0; i < uiNumTopicInfos; ++i)
    {
        TESTopicInfo* pInfo = pTopicInfosA[i];
        if (pInfo)
        {
            pInfo->SetInfoIndex(0xFFFF);
            delete pInfo;
        }
    }
    TESTopicInfo** ppInfos = pTopicInfosA;
    MemoryManager::GetSingleton().Deallocate(ppInfos, false);
    pTopicInfosA = 0;
    uiNumTopicInfos = 0;
    uiTopicInfoAllocSize = 0;
    TESTopic_AllTopicInSceneMap.ErasePointer(this);
    if (pInfoTree)
    {
        delete pInfoTree;
    }
    ClearData();
    TESTopic_pLastTopic = (this == TESTopic_pLastTopic) ? 0 : TESTopic_pLastTopic;
}
}   // namespace ns_TESTopic_dtor

// @f4 0x14061a310
namespace ns_TESTopic_InitDialogueItem {
struct MemoryManager;
class TESQuest;
class TESTopicInfo;
class TESTopic;
class Actor;
struct TESNPC;
struct BGSVoiceType;

struct BSFixedStringCS {
    const char* data;
};

struct DialogueResponse {
    BSFixedStringCS text;
    char responseData[0x18 - sizeof(BSFixedStringCS)];
    BSFixedString voiceFile;
    char tailData[0x39 - 0x20];
    bool isPlayerAddress;
    char endPad[0x40 - 0x3a];
};

class DialogueItem {
public:
    DialogueItem(TESQuest* apQuest, TESTopic* apTopic, TESTopicInfo* apInfo, TESObjectREFR* apSpeaker);
    ~DialogueItem();
    const DialogueItem& operator=(DialogueItem&& arOther);

    DialogueResponse** responsesData;
    uint32_t responsesCapacity;
    uint32_t responsesSize;
    uint32_t responsesPad;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned int CurrentResponse;
    bool bEndResponse;
    bool bCanSkip;
    bool bSubtitle;
};

class TESTopicInfo {
public:
    char formData[0x44];
    union {
        uint16_t topicInfoFlags;
        struct {
            uint8_t flagsLow;
            uint8_t flagsHigh;
        };
    };
    char tailData[0x50 - 0x46];
};

class TESTopic {
public:
    char formAndNameData[0x40];
    TESQuest* pOwnerQuest;
    char topicTail[0x78 - 0x48];

    TESTopicInfo* GetMatchingInfo(bool&, TESObjectREFR*, TESObjectREFR*, bool, TESTopic*, BSSimpleList<DialogueItem*>*, TESTopicInfo*) const;

    // src: PC_PDB_2019 0x14061a310
    bool InitDialogueItem(
        DialogueItem& arOutItem,
        TESObjectREFR* apSpeaker,
        TESObjectREFR* apTarget,
        TESTopicInfo* apInfo,
        TESTopic* apPreviousTopic,
        BSSimpleList<DialogueItem*>* apConversationList);
};

struct TESFullName {
    virtual ~TESFullName();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual const char* GetFullName();
};

struct TESNPC {
    char npcHeader[0x120];
    TESFullName fullName;
};

struct BGSVoiceType {
    void** vtable;
    const char* GetFormEditorID() {
        typedef const char* (*GetEditorIDFn)(BGSVoiceType*);
        return reinterpret_cast<GetEditorIDFn>(vtable[0x1d0 / 8])(this);
    }
};

extern __declspec(thread) int32_t etMemContextS_2;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern Actor* pPlayer_2;
extern bool bUseSeparatePlayerAddressTitle_uValue_str;
extern const char* TESResponse_sFileTypeGame_uValue_str;
extern const char* sDefaultPlayerAddressDisplayMr_uValue_str;
extern const char* sDefaultPlayerAddressDisplayMiss_uValue_str;
extern const char* sDefaultPlayerAddressFileMr_uValue_str;
extern const char* sDefaultPlayerAddressFileMiss_uValue_str;

extern void DialogueItem_InsertResponse(DialogueItem*, DialogueResponse*);
extern DialogueResponse* DialogueResponse_ctor_void(void*);
extern void* operator_new(size_t);
extern void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
extern int BSsprintf_char_u_int64_char(char*, size_t, const char*, ...);
extern BGSVoiceType* TESObjectREFR_GetVoiceType(const TESObjectREFR*);
extern TESNPC* Actor_GetNPC(const Actor*);
extern int Actor_GetSex(const Actor*);
extern bool TESTopicInfo_GetPlayerAddressDataForName(const BSFixedString&, BSFixedStringCS&, BSFixedString&);
extern BSFixedString* BSFixedString_ctor_void(BSFixedString*);
extern BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);
extern void BSFixedString_dtor(BSFixedString*);
extern BSFixedString& BSFixedString_operator_shl(BSFixedString*, const char*);
extern BSFixedString& BSFixedString_operator_assign_BSFixedString(BSFixedString*, const BSFixedString&);
extern const char* BSFixedString_QString(const BSFixedString*);
extern unsigned int BSFixedString_QLength(const BSFixedString*);
extern BSFixedStringCS* BSFixedStringCS_ctor_void(BSFixedStringCS*);
extern BSFixedStringCS* BSFixedStringCS_ctor_BSFixedString(BSFixedStringCS*, const BSFixedStringCS&);
extern void BSFixedStringCS_dtor(BSFixedStringCS*);
extern BSFixedStringCS& BSFixedStringCS_operator_shl(BSFixedStringCS*, const char*);
extern BSFixedStringCS& BSFixedStringCS_operator_assign_BSFixedString(BSFixedStringCS*, const BSFixedStringCS&);
extern const char* BSFixedStringCS_QString(const BSFixedStringCS*);

struct AllocationContextScope {
    int32_t previous;

    AllocationContextScope(int32_t context) {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    ~AllocationContextScope() {
        etMemContextS_2 = previous;
    }
};

static inline void* AllocateDialogueMemory(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

static inline void SetResponseText(DialogueResponse* apResponse, const BSFixedStringCS& arText) {
    BSFixedStringCS tempText;
    BSFixedStringCS_operator_assign_BSFixedString(&apResponse->text, *BSFixedStringCS_ctor_BSFixedString(&tempText, arText));
    BSFixedStringCS_dtor(&tempText);
}

bool TESTopic::InitDialogueItem(
    DialogueItem& arOutItem,
    TESObjectREFR* apSpeaker,
    TESObjectREFR* apTarget,
    TESTopicInfo* apInfo,
    TESTopic* apPreviousTopic,
    BSSimpleList<DialogueItem*>* apConversationList) {
    AllocationContextScope scope(0x6c);

    bool bResult = false;
    if (!apInfo) {
        bool bscratch = false;
        apInfo = GetMatchingInfo(bscratch, apSpeaker, apTarget, true, apPreviousTopic, apConversationList, 0);
    }
    if (apInfo) {
        arOutItem = DialogueItem(pOwnerQuest, this, apInfo, apSpeaker);

    if ((static_cast<uint8_t>(apInfo->topicInfoFlags >> 14) & 1) != 0) {
        arOutItem.bCanSkip = true;
    }

    if ((apInfo->flagsHigh & 1) != 0) {
        BSFixedStringCS outdisplayname;
        BSFixedStringCS_ctor_void(&outdisplayname);
        BSFixedString outvoicefilename;
        BSFixedString_ctor_void(&outvoicefilename);

        bool bAddPrefix;
        {
            BSFixedString nameStr;
            bAddPrefix = TESTopicInfo_GetPlayerAddressDataForName(
                *BSFixedString_ctor_char(&nameStr, Actor_GetNPC(pPlayer_2)->fullName.GetFullName()),
                outdisplayname,
                outvoicefilename);
            BSFixedString_dtor(&nameStr);
        }

        if (BSFixedString_QLength(&outvoicefilename) != 0) {
            char voicePath[260];
            if (bUseSeparatePlayerAddressTitle_uValue_str) {
                BGSVoiceType* voiceType = TESObjectREFR_GetVoiceType(apSpeaker);
                const char* ext = TESResponse_sFileTypeGame_uValue_str;
                const char* voiceFile = BSFixedString_QString(&outvoicefilename);
                BSsprintf_char_u_int64_char(
                    voicePath,
                    260,
                    "Data\\Sound\\Voice\\Fallout4.esm\\%s\\%s.%s",
                    voiceType->GetFormEditorID(),
                    voiceFile,
                    ext);
            } else {
                BGSVoiceType* voiceType = TESObjectREFR_GetVoiceType(apSpeaker);
                const char* ext = TESResponse_sFileTypeGame_uValue_str;
                Actor* player = pPlayer_2;
                const char* voiceFile = BSFixedString_QString(&outvoicefilename);
                const char* sexTag = Actor_GetSex(player) == 0 ? "M" : "F";
                BSsprintf_char_u_int64_char(
                    voicePath,
                    260,
                    "Data\\Sound\\Voice\\Fallout4.esm\\%s\\%s_%s.%s",
                    voiceType->GetFormEditorID(),
                    voiceFile,
                    sexTag,
                    ext);
            }
            BSFixedString_operator_shl(&outvoicefilename, voicePath);
        }

        if (bAddPrefix) {
            char displayPath[260];
            const char* title = Actor_GetSex(pPlayer_2) == 0 ? sDefaultPlayerAddressDisplayMr_uValue_str : sDefaultPlayerAddressDisplayMiss_uValue_str;
            BSsprintf_char_u_int64_char(displayPath, 260, "%s %s", title, BSFixedStringCS_QString(&outdisplayname));
            BSFixedStringCS_operator_shl(&outdisplayname, displayPath);
        }

        void* mem = AllocateDialogueMemory(sizeof(DialogueResponse));
        DialogueResponse* response = mem ? DialogueResponse_ctor_void(mem) : 0;
        SetResponseText(response, outdisplayname);
        BSFixedString_operator_assign_BSFixedString(&response->voiceFile, outvoicefilename);
        response->isPlayerAddress = true;
        DialogueItem_InsertResponse(&arOutItem, response);

        if (bAddPrefix && bUseSeparatePlayerAddressTitle_uValue_str) {
            if (Actor_GetSex(pPlayer_2) == 0) {
                BSFixedString_operator_shl(&outvoicefilename, sDefaultPlayerAddressFileMr_uValue_str);
            } else {
                BSFixedString_operator_shl(&outvoicefilename, sDefaultPlayerAddressFileMiss_uValue_str);
            }
            if (BSFixedString_QLength(&outvoicefilename) != 0) {
                char titlePath[260];
                BGSVoiceType* voiceType = TESObjectREFR_GetVoiceType(apSpeaker);
                const char* ext = TESResponse_sFileTypeGame_uValue_str;
                const char* voiceFile = BSFixedString_QString(&outvoicefilename);
                BSsprintf_char_u_int64_char(
                    titlePath,
                    260,
                    "Data\\Sound\\Voice\\Fallout4.esm\\%s\\%s.%s",
                    voiceType->GetFormEditorID(),
                    voiceFile,
                    ext);
                BSFixedString_operator_shl(&outvoicefilename, titlePath);
            }

            void* mem2 = operator_new(sizeof(DialogueResponse));
            DialogueResponse* response2 = mem2 ? DialogueResponse_ctor_void(mem2) : 0;
            SetResponseText(response2, outdisplayname);
            BSFixedString_operator_assign_BSFixedString(&response2->voiceFile, outvoicefilename);
            response2->isPlayerAddress = true;
            DialogueItem_InsertResponse(&arOutItem, response2);
        }

        BSFixedString_dtor(&outvoicefilename);
        BSFixedStringCS_dtor(&outdisplayname);
    }

        bResult = true;
    }
    return bResult;
}
}   // namespace ns_TESTopic_InitDialogueItem

// @f4 0x14061a940
namespace ns_TESTopic_GetAllMatchingInfos {
// src: PC_PDB_2019 0x14061a940

extern "C" __declspec(thread) int etMemContextS_2;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~MemoryContextScope() { etMemContextS_2 = iOld; }
    int iOld;
};

class TESTopicInfo;
class TESObjectREFR;
class TESCondition;
struct ConditionCheckParams;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual TESCondition* GetConditions() const;   // +0x260
    char pad08[0x10 - 0x08];
    unsigned int iFormFlags;   // +0x10
};

struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apQuest);
    char pad00[0x70];
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
};

class TESQuest : public TESForm
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

extern "C" TESObjectREFR* TESObjectREFR_pPlayerRefr;

class TESTopic : public TESForm
{
public:
    class InfoTree;

    bool GetAllMatchingInfos(BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apAddToArray, bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abIsConversation, TESTopic* apPreviousTopic) const;

private:
    bool GetAllMatchingInfosHelper(BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apAddToArray, bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abIsConversation, TESTopic* apPreviousTopic, TESTopicInfo* apStartInfo) const;

public:
    char pad18[0x40 - 0x18];
    TESQuest* pOwnerQuest;     // +0x40
    char pad48[0x58 - 0x48];
    InfoTree* pInfoTree;       // +0x58
};

bool TESTopic::GetAllMatchingInfos(BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apAddToArray, bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abIsConversation, TESTopic* apPreviousTopic) const
{
    MemoryContextScope kContext(0x6c);
    abDispositionFailure = false;
    bool bResult = false;
    if (!static_cast<bool>((iFormFlags >> 5) & 1) && pInfoTree) {
        const TESQuest* pQuest = pOwnerQuest;
        ConditionCheckParams kParams(apSpeaker, apTarget, pQuest);
        if (apSpeaker == TESObjectREFR_pPlayerRefr || pQuest->GetConditions()->IsTrue(kParams))
            bResult = GetAllMatchingInfosHelper(apAddToArray, abDispositionFailure, apSpeaker, apTarget, abIsConversation, apPreviousTopic, 0);
    }
    return bResult;
}
}   // namespace ns_TESTopic_GetAllMatchingInfos

// @f4 0x14061abf0
namespace ns_TESTopic_SetFormEditorID {
// src: Bethesda's BSFixedString (constructor and destructor are imports)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

void BSFixedString_operator_assign_BSFixedString(BSFixedString* target, const BSFixedString& value); // assign

struct Object
{
    bool TESTopic_SetFormEditorID(const char* name);

    uint8_t       unk00[0x70];
    BSFixedString name; // 0x70
};

// Sets the name; true when it was already that name.
bool Object::TESTopic_SetFormEditorID(const char* text)
{
    BSFixedString value(text);
    bool same = name.data == value.data;
    BSFixedString_operator_assign_BSFixedString(&name, value);
    return same;
}
}   // namespace ns_TESTopic_SetFormEditorID

// @f4 0x14061ad70
namespace ns_TESTopic_InitSDM {
class BSFixedString;
class BSString;
class MemoryManager;
class TESTopic;
int FormatBSString(BSString *, char const *, ...);
class BSFixedString {
public:
    char const * QString() const;
};
class MemoryManager {
    friend class TESTopic;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESTopic {
public:
    static void InitSDM();
};

extern uint8_t SettingT_GameSettingCollection_vftable;
extern uint8_t pTopicTypeData;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * SettingT_GameSettingCollection_pCollection;
extern __declspec(thread) uint32_t etMemContextS_2;
uint64_t GameSettingCollection_ctor(uint8_t *);

uint64_t BSFixedString_ctor_char(uint8_t *, char *);

struct Ent { uint64_t prefix; int32_t idx; int32_t pad; uint64_t pad2; uint8_t *obj; uint64_t fs; };
extern Ent pTopicSubtypeData[125];

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x14061ad70
void TESTopic::InitSDM()
{
    uint64_t *table = (uint64_t *)&pTopicTypeData;
    MemoryContextScope ctx0(0x62);
    Ent *e = pTopicSubtypeData;
    uint8_t *obj;
    int n = 0;
    do {
        uint64_t prefix = e->prefix;
        int64_t idx = e->idx;
        struct { char *f0; uint32_t f1; } s;
        s.f0 = 0;
        s.f1 = 0;
        FormatBSString((BSString *)((uint8_t *)&s.f0), (char const *)("sTopicSubtypeText%s%s"), table[idx * 2], prefix);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        uint8_t *self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(8, 0, false)));
        char *str = s.f0;
        e->fs = self ? BSFixedString_ctor_char(self,str ? str : (char *)"") : 0;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        obj = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
        if (obj != 0) {
            char *q = ((char *)(((BSFixedString *)((uint8_t *)e->fs))->QString()));
            uint64_t pf = e->prefix;
            *(uint8_t ***)obj = (uint8_t **)&SettingT_GameSettingCollection_vftable;
            *(uint64_t *)(obj + 8) = pf;
            *(char **)(obj + 0x10) = q;
            MemoryContextScope ctx1(99);
            uint8_t *coll = SettingT_GameSettingCollection_pCollection;
            if (coll == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                }
                uint8_t *mem = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x138, 0, false)));
                SettingT_GameSettingCollection_pCollection = mem ? (uint8_t *)GameSettingCollection_ctor(mem) : 0;
                coll = SettingT_GameSettingCollection_pCollection;
            }
            (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)coll + 8))(coll,obj);
        } else {
            obj = 0;
        }
        e->obj = obj;
        if (str != 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)((uint8_t *)str), false);
            s.f0 = 0;
        }
        ++e;
        ++n;
    } while (n != 0x7d);
}
}   // namespace ns_TESTopic_InitSDM

// @f4 0x14061b080
namespace ns_TESTopic_GetMatchingInfoHelper {
class TESQuest;
class TESGlobal;
class TESObjectREFR;
class BGSDialogueBranch;
class BGSKeyword;
class TESTopic;
class TESTopicInfo;
class ScrapHeap;

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap *pScrapHeap;
    BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned int auiSize) const;
    void Deallocate(void *apBlock) const;
};

template <class T, class Alloc, int N> class BSTObjectArena : public Alloc {
  public:
    struct Page {
        T entries[N];
        Page *pNext;
    };
    struct Iterator {
        T *pValue;
        Page *pPage;
        Iterator(T *apValue, Page *apPage) : pValue(apValue), pPage(apPage) {}
        Iterator(const Iterator &arOther) : pValue(arOther.pValue), pPage(arOther.pPage) {}
        void Advance() {
            ++pValue;
            if (pValue >= pPage->entries + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pValue = pPage->entries;
            }
        }
    };

    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    T *pCurrAddPos;
    T *pCurrHeadPos;
    unsigned int Size;

    __forceinline BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    __forceinline void Push(const T &arValue) {
        if (!pCurr || pCurrAddPos == pCurr->entries + N) {
            Page *pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            } else {
                pPage = 0;
                pCurr = 0;
            }
            pCurrAddPos = pCurr->entries;
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurr->entries;
        }
        T *pSlot = pCurrAddPos++;
        ++Size;
        if (pSlot)
            *pSlot = arValue;
    }
    __forceinline Iterator End() const {
        T *pLimit = pCurrAddPos;
        if (pCurr && pLimit >= pCurr->entries + N && pCurr->pNext)
            pLimit = pCurr->pNext->entries;
        return Iterator(pLimit, 0);
    }
    __forceinline Iterator Begin() const {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
    __forceinline void PopPage() {
        Page *pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = pNext->entries;
        }
        this->Deallocate(pHead);
        pHead = pNext;
    }
    __forceinline void Clear() {
        for (; Size; --Size) {
            ++pCurrHeadPos;
            if (pCurrHeadPos >= pHead->entries + N)
                PopPage();
        }
        while (pHead)
            PopPage();
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        while (pAvail) {
            Page *pNext = pAvail->pNext;
            this->Deallocate(pAvail);
            pAvail = pNext;
        }
    }
};

class TESFullName : public BaseFormComponent {
  public:
    BSFixedString strFullName;
};

struct DIALOGUE_DATA {
    char cFlags;
    char type;
    unsigned short iSubtype;
};

struct TOPIC_INFO_DATA {
    unsigned short usFlags;
    unsigned short usTimeUntilReset;
};

class TESTopicInfo : public TESForm {
  public:
    TESTopic *pParentTopic;
    TESGlobal *pResetGlobal;
    TESTopicInfo *pDataInfo;
    void *objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;

    bool CheckChildInfoSaid(const TESTopicInfo &arInfo);
    bool CheckCondition(bool &abDispositionFailure, TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef);
    bool GetInfoFlag(unsigned int auiBit) const { return (m_Data.usFlags >> auiBit) & 1; }
    bool GetInfoFlagClear(unsigned int auiBit) const { return ~(m_Data.usFlags >> auiBit) & 1; }
    bool GetFormFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }
};

class PlayerCharacter {
  public:
    bool HasSaidTopicInfo(const TESTopicInfo *apTopicInfo) const;
};
extern PlayerCharacter *pPlayer_2;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMin, unsigned int aMax);
}

class DialogueItem {
  public:
    char lResponses[0x18];
    TESTopicInfo *pInfo;
    TESTopic *pTopic;
    TESQuest *pQuest;
    TESObjectREFR *pSpeaker;
};

struct DialogueSubtypeData {
    int iType;
    char subtypeDetails[0x24];
};
extern DialogueSubtypeData pTopicSubtypeData_0_eType[];

typedef BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32> TopicInfoArena;

class TESTopic : public TESForm, public TESFullName {
  public:
    struct InfoTreeNode {
        unsigned short usNext;
        unsigned short usFirstChild;
    };
    class InfoTree {
      public:
        InfoTreeNode Root;
        InfoTreeNode Nodes[1];
    };
    DIALOGUE_DATA m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
    BGSDialogueBranch *pOwnerBranch;
    TESQuest *pOwnerQuest;
    BGSKeyword *pSubtypeKeyword;
    TESTopicInfo **pTopicInfosA;
    InfoTree *pInfoTree;
    unsigned int uiNumTopicInfos;
    unsigned int uiTopicInfoAllocSize;
    unsigned int uiFirstFileOffset;
    BSFixedString cFormEditorID;

  private:
    TESTopicInfo *GetMatchingInfoHelper(TESQuest *apQuest, bool &abDispositionFailure,
                                        TESObjectREFR *apSpeaker, TESObjectREFR *apTarget,
                                        bool abIsConversation, TESTopic *apPreviousTopic,
                                        BSSimpleList<DialogueItem *> *apConversationList,
                                        TESTopicInfo *apAllowedInfoGroup) const;
};

// src: PC_PDB_2019 0x14061b080
TESTopicInfo *TESTopic::GetMatchingInfoHelper(TESQuest *apQuest, bool &abDispositionFailure,
                                              TESObjectREFR *apSpeaker, TESObjectREFR *apTarget,
                                              bool abIsConversation, TESTopic *apPreviousTopic,
                                              BSSimpleList<DialogueItem *> *apConversationList,
                                              TESTopicInfo *apAllowedInfoGroup) const {
    TESTopicInfo *pResult = 0;
    unsigned short usIndex;
    if (apAllowedInfoGroup)
        usIndex = pInfoTree->Nodes[apAllowedInfoGroup->iInfoIndex].usFirstChild;
    else
        usIndex = pInfoTree->Root.usFirstChild;
    if (usIndex != 0xffff) {

        TopicInfoArena matchingInfoA;
        TopicInfoArena sayallA;
        bool bDone = false;
        TESTopicInfo *pDispositionInfo = 0;
        do {
            TESTopicInfo *pInfo = pTopicInfosA[usIndex];
            if (pInfo) {
                bool bDispositionInfoFailure = false;
                if ((!pInfo->m_Data.usTimeUntilReset && !pInfo->pResetGlobal) ||
                    !pPlayer_2->HasSaidTopicInfo(pInfo)) {
                    bool bCheckConditions = true;
                    if (apAllowedInfoGroup && apAllowedInfoGroup->GetInfoFlagClear(11))
                        bCheckConditions = !apAllowedInfoGroup->CheckChildInfoSaid(*pInfo);
                    if (bCheckConditions) {
                        if (pInfo->CheckCondition(bDispositionInfoFailure, apSpeaker, apTarget)) {
                            abDispositionFailure = false;
                            bool bValid = true;
                            if (abIsConversation ||
                                (apPreviousTopic &&
                                 pTopicSubtypeData_0_eType[apPreviousTopic->m_Data.iSubtype].iType == 0)) {
                                if (pInfo->GetInfoFlag(5))
                                    bDone = true;
                                BSSimpleList<DialogueItem *> *pIter = apConversationList;
                                while (pIter && !(!pIter->m_pkNext && !pIter->m_item) && bValid) {
                                    DialogueItem *pItem = pIter->m_item;
                                    if (pItem->pInfo == pInfo)
                                        bValid = false;
                                    else if (pItem->pQuest == apQuest && pItem->pTopic == this)
                                        bValid = false;
                                    else
                                        pIter = pIter->m_pkNext;
                                }
                            }
                            if (bValid) {
                                if (pInfo->GetInfoFlag(5))
                                    bDone = true;
                                if (!matchingInfoA.Size && !pInfo->GetInfoFlag(1)) {
                                    if (!pInfo->GetFormFlag(6))
                                        return pInfo;
                                    bDone = true;
                                    matchingInfoA.Push(pInfo);
                                } else if (pInfo->GetInfoFlag(1)) {
                                    if ((m_Data.cFlags & 1) && pInfo->GetInfoFlag(15))
                                        sayallA.Push(pInfo);
                                    else
                                        matchingInfoA.Push(pInfo);
                                } else {
                                    break;
                                }
                            }
                        }
                    } else {
                        sayallA.Push(pInfo);
                    }
                }
                if (!abIsConversation && bDispositionInfoFailure) {
                    pDispositionInfo = pInfo;
                    abDispositionFailure = true;
                }
            }
            if (!bDone)
                usIndex = pInfoTree->Nodes[usIndex].usNext;
        } while (!bDone && usIndex != 0xffff);

        if ((m_Data.cFlags & 1) || (apAllowedInfoGroup && apAllowedInfoGroup->GetInfoFlagClear(11))) {
            if (!matchingInfoA.Size) {
                TopicInfoArena::Iterator kIter = sayallA.Begin();
                TopicInfoArena::Iterator kEnd = sayallA.End();
                for (; kIter.pValue != kEnd.pValue; kIter.Advance()) {
                    TESTopicInfo *pSaidInfo = *kIter.pValue;
                    pSaidInfo->m_Data.usFlags &= 0x7fff;
                    matchingInfoA.Push(pSaidInfo);
                }
            }
        }

        if (!matchingInfoA.Size) {
            if (!abIsConversation)
                pResult = pDispositionInfo;
        } else {
            if (matchingInfoA.Size > 1) {
                unsigned int uiChoice = BSRandom::UnsignedInt(0, matchingInfoA.Size);
                unsigned int uiCount = 0;
                TopicInfoArena::Iterator kIter = matchingInfoA.Begin();
                TopicInfoArena::Iterator kEnd = matchingInfoA.End();
                for (; kIter.pValue != kEnd.pValue; kIter.Advance()) {
                    TESTopicInfo *pCurrent = *kIter.pValue;
                    if (uiCount == uiChoice) {
                        pResult = pCurrent;
                        break;
                    }
                    ++uiCount;
                }
            } else {
                pResult = *matchingInfoA.Begin().pValue;
            }
            if (pResult && pResult->GetFormFlag(6)) {
                sayallA.Clear();
                matchingInfoA.Clear();
                pResult =
                    GetMatchingInfoHelper(apQuest, abDispositionFailure, apSpeaker, apTarget,
                                          abIsConversation, apPreviousTopic, apConversationList, pResult);
            }
        }
    }
    return pResult;
}
}   // namespace ns_TESTopic_GetMatchingInfoHelper

// @f4 0x14061ba30
namespace ns_TESTopic_GetAllMatchingInfosHelper {
class TESObjectREFR;
class TESTopicInfo;
class BSTObjectArenaScrapAllocBase {
public:
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Allocator, unsigned N> class BSTObjectArena {
public:
  struct Chunk {
    T entries[N];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const { return entry != other.entry; }
    Iterator &operator++() {
      if (++entry >= block->entries + N) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  Allocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0), count(0) {}
  ~BSTObjectArena();
  __forceinline void Push(T value) {
    if (!tail || write == tail->entries + N) {
      Chunk *page = freeBlocks;
      if (page)
        freeBlocks = page->next;
      else
        page = static_cast<Chunk *>(allocator.Allocate(sizeof(Chunk)));
      if (page) {
        page->next = 0;
        *tailLink = page;
        tailLink = &page->next;
        tail = page;
      } else
        tail = 0;
      write = reinterpret_cast<T *>(tail);
      if (!read)
        read = write;
    }
    T *slot = write++;
    ++count;
    if (slot)
      new (slot) T(value);
  }
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + N && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const { return read == write ? end() : Iterator(head ? read : 0, head); }
};

extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T, class Alloc> class BSTArray : public Alloc, public BSTArrayBase {
public:
  void Add(const T &item) {
    struct Functor {
      const void **vtable;
      Alloc *allocator;
    };
    Functor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i =
        AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u)
      new (static_cast<T *>(data) + i) T(item);
  }
};
typedef BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> InfoArray;
class TESTopicInfo {
public:
  char formBase[16];
  unsigned formFlags;
  char topicData[20];
  class TESGlobal *pResetGlobal;
  char infoData[16];
  unsigned short iInfoIndex;
  signed char ucSubtitlePriority;
  bool bSaidOnce;
  struct {
    unsigned short flags, timeUntilReset;
  } m_Data;
  bool CheckChildInfoSaid(const TESTopicInfo &);
  unsigned GetChallengeLevel() const;
  void ClearChildInfoSaidData();
  bool CheckCondition(bool &, TESObjectREFR *, TESObjectREFR *);
  bool CanRepeatChildren() const { return ((~(m_Data.flags >> 11)) & 1) != 0; }
  bool IsGroup() const { return (formFlags >> 6) & 1; }
  bool Flag(unsigned bit) const { return static_cast<unsigned char>(m_Data.flags >> bit) & 1; }
};
class PlayerCharacter {
public:
  bool HasRumorInfo(TESTopicInfo *) const;
  bool HasSaidTopicInfo(const TESTopicInfo *) const;
  void SetChallengeTestInfo(TESTopicInfo *);
};
extern PlayerCharacter *pPlayer_2;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
struct TopicSubtype {
  unsigned category;
  char data[36];
};
extern TopicSubtype pTopicSubtypeData_0_eType[];
struct DIALOGUE_DATA {
  unsigned char flags, category;
  unsigned short subtype;
};
class TESTopic {
  struct InfoTree {
    unsigned short first, children;
  };
  char form[0x30];
  DIALOGUE_DATA m_Data;
  unsigned m_uiPriorityAndJournalIndex;
  class BGSDialogueBranch *pOwnerBranch;
  class TESQuest *pOwnerQuest;
  class BGSKeyword *pSubtypeKeyword;
  TESTopicInfo **pTopicInfosA;
  InfoTree *pInfoTree;

private:
  bool GetAllMatchingInfosHelper(InfoArray *, bool &, TESObjectREFR *, TESObjectREFR *, bool,
                                 TESTopic *, TESTopicInfo *) const;
};
// src: PC_PDB_2019 0x14061ba30
bool TESTopic::GetAllMatchingInfosHelper(InfoArray *apAddToArray, bool &abDispositionFailure,
                                         TESObjectREFR *apSpeaker, TESObjectREFR *apTarget,
                                         bool abIsConversation, TESTopic *apPreviousTopic,
                                         TESTopicInfo *apAllowedInfoGroup) const {
  unsigned short index = apAllowedInfoGroup ? pInfoTree[1 + apAllowedInfoGroup->iInfoIndex].children
                                            : pInfoTree[0].children;
  bool done = false;
  if (index != 0xffff) {
    BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32> sayallA;
    do {
      TESTopicInfo *info = pTopicInfosA[index];
      bool eligible = true;
      bool bDispositionInfoFailure = false;
      if (!info->m_Data.timeUntilReset && !info->pResetGlobal) {
        if (m_Data.subtype == 2 && pPlayer_2->HasRumorInfo(info))
          eligible = false;
      } else if (pPlayer_2->HasSaidTopicInfo(info))
        eligible = false;
      if (eligible && apAllowedInfoGroup && apAllowedInfoGroup->CanRepeatChildren())
        eligible = !apAllowedInfoGroup->CheckChildInfoSaid(*info);
      if (apSpeaker == TESObjectREFR_pPlayerRefr && info->GetChallengeLevel())
        pPlayer_2->SetChallengeTestInfo(info);
      if (eligible && info->CheckCondition(bDispositionInfoFailure, apSpeaker, apTarget)) {
        abDispositionFailure = false;
        if (info->IsGroup()) {
          unsigned before = apAddToArray->size;
          if (!GetAllMatchingInfosHelper(apAddToArray, abDispositionFailure, apSpeaker, apTarget,
                                         abIsConversation, apPreviousTopic, info) &&
              apAddToArray->size == before) {
            if (!info->CanRepeatChildren())
              eligible = false;
            else {
              info->ClearChildInfoSaidData();
              eligible =
                  GetAllMatchingInfosHelper(apAddToArray, abDispositionFailure, apSpeaker, apTarget,
                                            abIsConversation, apPreviousTopic, info) ||
                  apAddToArray->size != before;
            }
          }
        }
        if (eligible) {
          if (abIsConversation ||
              (apPreviousTopic && !pTopicSubtypeData_0_eType[apPreviousTopic->m_Data.subtype].category))
            if (info->Flag(5))
              done = true;
          if ((m_Data.flags & 1) && info->Flag(15))
            sayallA.Push(info);
          else {
            if (!apAddToArray->size || info->Flag(1) || info->Flag(5))
              apAddToArray->Add(info);
            if (!info->Flag(1) || info->Flag(5))
              done = true;
          }
        }
      }
      if (!abIsConversation && bDispositionInfoFailure)
        abDispositionFailure = true;
      if (done)
        break;
      index = pInfoTree[1 + index].first;
    } while (index != 0xffff);
    if ((m_Data.flags & 1) && !apAddToArray->size) {
      for (auto info : sayallA) {
        info->m_Data.flags &= 0x7fff;
        apAddToArray->Add(info);
      }
    }
  }
  return done;
}
}   // namespace ns_TESTopic_GetAllMatchingInfosHelper

// @f4 0x1429d84f0
namespace ns_init_bUseSeparatePlayerAddressTitle {
// src: PC_PDB_2019 0x1429d84f0: bUseSeparatePlayerAddressTitle. One definition, two functions: its dynamic initializer 0x1429d84f0 and its atexit
// destructor 0x142b6fa30.
SettingT<INISettingCollection> bUseSeparatePlayerAddressTitle("bUseSeparatePlayerAddressTitle:General", false);
}   // namespace ns_init_bUseSeparatePlayerAddressTitle

// @f4 0x1429d8770
namespace ns_init_sTestTopicSetting {
// src: PC_PDB_2019 0x1429d8770: sTestTopicSetting. One definition, two functions: its dynamic initializer 0x1429d8770 and its atexit
// destructor 0x142b6fc30.
SettingT<GameSettingCollection> sTestTopicSetting("sTestTopicSetting", "");
}   // namespace ns_init_sTestTopicSetting

// @f4 0x142b6fa30
namespace ns_atexit_bUseSeparatePlayerAddressTitle {
// src: PC_PDB_2019 0x1429d84f0: bUseSeparatePlayerAddressTitle. One definition, two functions: its dynamic initializer 0x1429d84f0 and its atexit
// destructor 0x142b6fa30.
SettingT<INISettingCollection> bUseSeparatePlayerAddressTitle("bUseSeparatePlayerAddressTitle:General", false);
}   // namespace ns_atexit_bUseSeparatePlayerAddressTitle

// @f4 0x142b6fc30
namespace ns_atexit_sTestTopicSetting {
// src: PC_PDB_2019 0x1429d8770: sTestTopicSetting. One definition, two functions: its dynamic initializer 0x1429d8770 and its atexit
// destructor 0x142b6fc30.
SettingT<GameSettingCollection> sTestTopicSetting("sTestTopicSetting", "");
}   // namespace ns_atexit_sTestTopicSetting

// @f4 0x142b6fc70
namespace ns_atexit_sTopicFactory {
// Destroys the global ConcreteFormFactory<TESTopic, 78>: clears the factory slot of form type 78 (0x4e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESTopic;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESTopic (form type 78).
extern ConcreteFormFactory<TESTopic, 78> sTopicFactory;

// Destroys the global factory at shutdown.
void atexit_sTopicFactory()
{
    sTopicFactory.ConcreteFormFactory<TESTopic, 78>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sTopicFactory
