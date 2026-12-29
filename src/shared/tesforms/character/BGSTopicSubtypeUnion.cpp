// Functions of shared/tesforms/character/BGSTopicSubtypeUnion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1405a0e50
namespace ns_BGSTopicSubtypeUnion_ctor {
struct Record
{
    unsigned int first;
    unsigned int second;
};

// src: reasoned - clears both record fields and returns the record.
Record* ClearRecordFields(Record* record)
{
    record->first = 0;
    record->second = 0;
    return record;
}
}   // namespace ns_BGSTopicSubtypeUnion_ctor

// @f4 0x1405a0e60
namespace ns_BGSTopicSubtypeUnion_dtor {
// The object whose leading two 32-bit fields this function clears.
struct UnkPairHolder
{
    int32_t unk00;     // 00
    int32_t unk04;     // 04
};

void BGSTopicSubtypeUnion_dtor(UnkPairHolder* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
}
}   // namespace ns_BGSTopicSubtypeUnion_dtor

// @f4 0x1405a0e70
namespace ns_BGSTopicSubtypeUnion_GetTopicInfo {
// addr: 0x1405a0e70
// src: Fallout 4 0x1405a0e70

struct TESForm;
struct TESObjectREFR;
struct TESTopic;
struct TESTopicInfo;
struct BGSDialogueBranch;
struct BGSKeyword;
struct BGSStoryTeller;
struct DialogueItem;

struct SubtypeData
{
    int type;
    int pad[9];
};

struct BGSTopicSubtypeUnion
{
    int eMode;
    union
    {
        int eGeneralTopicSubtype;
        unsigned int uiSpecificTopicID;
    };
};

extern SubtypeData pTopicSubtypeData_0_eType[];
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

TESForm* TESForm_GetFormByNumericID(unsigned int id);
TESTopicInfo* TESTopic_GetMatchingInfo_TESTopicInfo(
    const TESTopic* topic,
    bool& dispositionFailure,
    TESObjectREFR* speaker,
    TESObjectREFR* talkTarget,
    bool flag,
    TESTopic* p5,
    BSSimpleList<DialogueItem*>* p6,
    TESTopicInfo* p7);
TESTopicInfo* BGSStoryTeller_GetRunningQuestTopicInfo(
    BGSStoryTeller* storyTeller,
    int type,
    int subtype,
    TESObjectREFR* speaker,
    TESObjectREFR* talkTarget,
    TESTopic* topic,
    BGSDialogueBranch* branch,
    BGSKeyword* keyword);

TESTopicInfo* BGSTopicSubtypeUnion_GetTopicInfo(
    const BGSTopicSubtypeUnion* self,
    TESObjectREFR* apSpeaker,
    TESObjectREFR* apTalkTarget,
    bool& arbDispositionFailureOut)
{
    TESTopicInfo* result = nullptr;
    arbDispositionFailureOut = false;

    if (self->eMode == 0)
    {
        TESTopic* topic = (TESTopic*)TESForm_GetFormByNumericID(self->uiSpecificTopicID);
        if (topic)
        {
            result = TESTopic_GetMatchingInfo_TESTopicInfo(topic, arbDispositionFailureOut, apSpeaker, apTalkTarget, false, nullptr, nullptr, nullptr);
        }
    }
    else
    {
        int subtype = self->eGeneralTopicSubtype;
        int type = (subtype < 0x7d) ? pTopicSubtypeData_0_eType[subtype].type : 8;
        result = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, type, subtype, apSpeaker, apTalkTarget, nullptr, nullptr, nullptr);
    }

    return result;
}
}   // namespace ns_BGSTopicSubtypeUnion_GetTopicInfo

// @f4 0x1405a0f30
namespace ns_BGSTopicSubtypeUnion_QTopicSpecific {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" void* TESForm_GetFormByNumericID(uint32_t val);

extern "C" void* BGSTopicSubtypeUnion_QTopicSpecific(TargetStruct* self)
{
    if (self->unk00 == 0)
    {
        return TESForm_GetFormByNumericID(self->unk04);
    }
    return 0;
}
}   // namespace ns_BGSTopicSubtypeUnion_QTopicSpecific

// @f4 0x1405a0f50
namespace ns_BGSTopicSubtypeUnion_SetTopic {
uint32_t BGSTopicSubtypeUnion_SetTopic(uint64_t self, uint64_t apTopic)
{
    *reinterpret_cast<uint32_t*>(self) = 0;
    if (apTopic == 0) {
        *reinterpret_cast<uint32_t*>(self + 0x4) = 0;
        return 0;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apTopic + 0x14);
    *reinterpret_cast<uint32_t*>(self + 0x4) = value2;
    return value2;
}
}   // namespace ns_BGSTopicSubtypeUnion_SetTopic

// @f4 0x1405a0f70
namespace ns_BGSTopicSubtypeUnion_SetTopicSubtype {
// A 32-bit kind at +0x0 and a 32-bit value at +0x4.
struct KindAndValue
{
	int m_kind;   // 00
	int m_value;  // 04

	void BGSTopicSubtypeUnion_SetTopicSubtype(int a_value);
};

// Sets the kind to 1 and stores the value.
void KindAndValue::BGSTopicSubtypeUnion_SetTopicSubtype(int a_value)
{
	m_kind = 1;
	m_value = a_value;
}
}   // namespace ns_BGSTopicSubtypeUnion_SetTopicSubtype

// @f4 0x1405a0f80
namespace ns_BGSTopicSubtypeUnion_GetDescription {
class BSString;
int FormatBSString(BSString* out, const char* format, ...);

struct Entry
{
    const char* name;
    char pad[0x20];
};

struct Named
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

extern const char str_s[];
extern Entry pTopicSubtypeData[];

Named* TESForm_GetFormByNumericID(uint32_t id);

struct Reference
{
    int kind;
    int index;

    int BGSTopicSubtypeUnion_GetDescription(BSString* out);
};

int Reference::BGSTopicSubtypeUnion_GetDescription(BSString* out)
{
    if (kind == 0) {
        Named* object = TESForm_GetFormByNumericID(index);
        const char* name = object ? object->GetName() : "NONE";
        return FormatBSString(out, str_s, name);
    }
    return FormatBSString(out, "(%s)", pTopicSubtypeData[index].name);
}
}   // namespace ns_BGSTopicSubtypeUnion_GetDescription

// @f4 0x1405a1010
namespace ns_BGSTopicSubtypeUnion_InitItem {
// Does nothing (an empty override or callback).
void BGSTopicSubtypeUnion_InitItem()
{
}
}   // namespace ns_BGSTopicSubtypeUnion_InitItem

// @f4 0x1405a1020
namespace ns_BGSTopicSubtypeUnion_Load {
struct LoadBuffer;

struct SerializedReference
{
    uint8_t kind;
    uint32_t id;
};

struct FormReference
{
    uint32_t kind;
    uint32_t id;

    void BGSTopicSubtypeUnion_Load(LoadBuffer* buffer);
};

void TESFile_GetChunkData_uint(LoadBuffer* buffer, void* destination, uint32_t size);
void TESForm_AddCompileIndex(uint32_t* id, LoadBuffer* buffer);
uint32_t TESTopic_GetDialogueSubtypeFrom4CC(uint32_t id);

void FormReference::BGSTopicSubtypeUnion_Load(LoadBuffer* buffer)
{
    SerializedReference record = {};
    TESFile_GetChunkData_uint(buffer, &record, sizeof(record));
    kind = record.kind;
    if (kind == 0)
    {
        id = record.id;
        if (id)
        {
            TESForm_AddCompileIndex(&id, buffer);
        }
    }
    else
    {
        id = TESTopic_GetDialogueSubtypeFrom4CC(record.id);
        if (id == 0x7d)
        {
            id = 0;
        }
    }
}
}   // namespace ns_BGSTopicSubtypeUnion_Load

// @f4 0x1405a10a0
namespace ns_BGSTopicSubtypeUnion_Copy {
struct InputData
{
    uint32_t kind;
    uint32_t value;
};

struct OutputData
{
    uint32_t status;
    uint32_t value;
};

struct LookupResult
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

extern LookupResult* TESForm_GetFormByNumericID(uint32_t value);

void BGSTopicSubtypeUnion_Copy(OutputData* output, const InputData* input)
{
    uint32_t kind = input->kind;
    if (kind == 0)
    {
        LookupResult* found = TESForm_GetFormByNumericID(input->value);
        output->status = 0;
        uint32_t resultValue = 0;
        if (found)
            resultValue = found->unknown014;
        output->value = resultValue;
        return;
    }
    uint32_t resultValue;
    if (kind == 1)
        resultValue = input->value;
    else
        resultValue = 0x7d;
    output->status = 1;
    output->value = resultValue;
}
}   // namespace ns_BGSTopicSubtypeUnion_Copy

// @f4 0x1405a1100
namespace ns_BGSTopicSubtypeUnion_Compare {
struct Referenced;

struct Handle {
    uint32_t kind;
    uint32_t id;
};

Referenced* TESForm_GetFormByNumericID(uint32_t id);

bool BGSTopicSubtypeUnion_Compare(const Handle* a, const Handle* b)
{
    uint32_t kind = a->kind;
    bool result = kind != b->kind;
    if (!result) {
        if (kind == 0) {
            Referenced* first = TESForm_GetFormByNumericID(a->id);
            Referenced* second = b->kind == 0 ? TESForm_GetFormByNumericID(b->id) : 0;
            result = first != second;
        } else {
            result = a->id != b->id;
        }
    }
    return result;
}
}   // namespace ns_BGSTopicSubtypeUnion_Compare

// @f4 0x1405a1170
namespace ns_BGSTopicSubtypeUnion_SaveGame {
uint64_t BGSSaveGameBuffer_SaveDataEndian(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
uint64_t BGSSaveGameBuffer_SaveFormID(uint64_t, uint32_t, uint32_t);

uint64_t BGSTopicSubtypeUnion_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, self, 4, 4, 0);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self);
    if (!(value2 != 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x4);
        return BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, value3, 0);
    }
    const uint64_t callResult2 = BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, self + 0x4, 4, 4, 0);
    return callResult2;
}
}   // namespace ns_BGSTopicSubtypeUnion_SaveGame

// @f4 0x1405a11f0
namespace ns_BGSTopicSubtypeUnion_LoadGame {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);

uint64_t BGSTopicSubtypeUnion_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self, 4, 4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self);
    if (!(value2 != 0)) {
        return BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, self + 0x4);
    }
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x4, 4, 4);
}
}   // namespace ns_BGSTopicSubtypeUnion_LoadGame
