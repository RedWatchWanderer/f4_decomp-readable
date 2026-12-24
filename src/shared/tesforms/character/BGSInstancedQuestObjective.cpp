// Functions of shared/tesforms/character/BGSInstancedQuestObjective in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x140568460
namespace ns_BGSInstancedQuestObjective_ctor {
struct BGSInstancedQuestObjective_ctor_Form
{
    uint8_t unk00[0x1f];
    int8_t  level; // 0x1f
};

// Reasoned: a reference to a form with a count, caching the form's level.
struct BGSInstancedQuestObjective_ctor_Entry
{
    BGSInstancedQuestObjective_ctor_Entry* BGSInstancedQuestObjective_ctor(BGSInstancedQuestObjective_ctor_Form* form, uint32_t count);

    BGSInstancedQuestObjective_ctor_Form* form;  // 0x00
    uint32_t            count; // 0x08
    int32_t             level; // 0x0c
};

BGSInstancedQuestObjective_ctor_Entry* BGSInstancedQuestObjective_ctor_Entry::BGSInstancedQuestObjective_ctor(BGSInstancedQuestObjective_ctor_Form* f, uint32_t c)
{
    form = f;
    count = c;
    level = f->level;
    return this;
}
}   // namespace ns_BGSInstancedQuestObjective_ctor

// @f4 0x140568480
namespace ns_BGSInstancedQuestObjective_operator_eq {
struct Value
{
    uint64_t component1;
    uint32_t component2;
};

bool BGSInstancedQuestObjective_operator_eq(const Value& left, const Value& right)
{
    return (left.component1 == right.component1)
        && (left.component2 == right.component2);
}
}   // namespace ns_BGSInstancedQuestObjective_operator_eq

// @f4 0x1405684a0
namespace ns_BGSInstancedQuestObjective_operator_ne {
// Reasoned: whether two (a, b) pairs differ.
struct BGSInstancedQuestObjective_operator_ne_Pair
{
    bool BGSInstancedQuestObjective_operator_ne(const BGSInstancedQuestObjective_operator_ne_Pair& other) const;
    bool operator==(const BGSInstancedQuestObjective_operator_ne_Pair& other) const { return a == other.a && b == other.b; }

    uint64_t a;
    uint32_t b;
};

bool BGSInstancedQuestObjective_operator_ne_Pair::BGSInstancedQuestObjective_operator_ne(const BGSInstancedQuestObjective_operator_ne_Pair& other) const
{
    return !(*this == other);
}
}   // namespace ns_BGSInstancedQuestObjective_operator_ne

// @f4 0x1405684d0
namespace ns_BGSInstancedQuestObjective_RefreshState {
struct Inner579 {
    char unk00[0x1f];
    signed char val1f;
};

struct Outer579 {
    Inner579* ptr00;
    char unk08[4];
    int field0c;
};

void BGSInstancedQuestObjective_RefreshState(Outer579* p)
{
    p->field0c = p->ptr00->val1f;
}
}   // namespace ns_BGSInstancedQuestObjective_RefreshState

// @f4 0x1405684f0
namespace ns_BGSInstancedQuestObjective_GetDisplayText {
uint64_t BGSLocalizedString_QString(uint64_t);
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);
uint64_t BGSQuestInstanceText_ParseString(uint64_t, uint64_t, uint32_t);

void BGSInstancedQuestObjective_GetDisplayText(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BGSLocalizedString_QString(value1);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg2, callResult1, 0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
    BGSQuestInstanceText_ParseString(arg2, value6, value5);
    return;
}
}   // namespace ns_BGSInstancedQuestObjective_GetDisplayText

// @f4 0x140568540
namespace ns_BGSInstancedQuestObjective_SaveGame {
// src: PC_PDB_2019 0x140568540 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts, the save helpers'
// layering)

class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (base)
class TESQuest : public TESForm
{
};

// src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
enum QUEST_OBJECTIVE_STATE
{
};

// src: PDB 1.10.155 (members; the size, 0x28)
class BGSQuestObjective
{
public:
    uint8_t unknown000[0x8];
    TESQuest* pOwnerQuest;
    uint8_t unknown010[0xC];
    unsigned short usIndex;
    uint8_t unknown01e[0xA];
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x10)
class BGSInstancedQuestObjective
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};

// Saves the objective as its quest and its index in the quest, then the instance's id and state. The quest is read
// first, as the game's code reads it. The state, an enumeration, goes through SaveDataEndian with its own size, as the
// game's code calls it. The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void BGSInstancedQuestObjective::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    TESQuest* quest = pObjective->pOwnerQuest;
    unsigned int iindex = pObjective->usIndex;
    unsigned int uiinstanceID = uiInstanceID;
    QUEST_OBJECTIVE_STATE estate = eInstanceState;
    apSaveGameBuffer->SaveFormID(quest, 0);
    apSaveGameBuffer->SaveData(&iindex, sizeof(iindex), 0);
    apSaveGameBuffer->SaveData(&uiinstanceID, sizeof(uiinstanceID), 0);
    apSaveGameBuffer->SaveDataEndian(&estate, sizeof(estate), sizeof(estate), 0);
}
}   // namespace ns_BGSInstancedQuestObjective_SaveGame

// @f4 0x1405685f0
namespace ns_BGSInstancedQuestObjective_LoadGame {
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t TESQuest_GetObjective(uint64_t, uint32_t);

extern unsigned char TESQuest_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t BGSInstancedQuestObjective_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    outputValue2 = 0;
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value441 = outputValue1;
    const uint64_t callResult481 = TESForm_GetFormByNumericID(value441);
    const uint64_t callResult761 = RTDynamicCast(callResult481, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESQuest_RTTI_Type_Descriptor), 0);
    BGSLoadGameBuffer_LoadDataEndian(arg2, reinterpret_cast<uintptr_t>(&outputValue2), 4, 4);
    if (!(callResult761 == 0)) {
        const uint32_t value1111 = outputValue2;
        const uint64_t callResult1181 = TESQuest_GetObjective(callResult761, value1111);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1181;
    }
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x8, 4, 4);
    const uint64_t callResult1631 = BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0xc, 4, 4);
    return callResult1631;
}
}   // namespace ns_BGSInstancedQuestObjective_LoadGame

// @f4 0x1405686b0
namespace ns_BGSInstancedQuestObjective_IsValid {
bool BGSInstancedQuestObjective_IsValid(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace ns_BGSInstancedQuestObjective_IsValid

// @f4 0x1405686c0
namespace ns_BGSInstancedQuestObjective_lambda_2a618bcc_operator_call {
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
int BGSInstancedQuestObjective_lambda_2a618bcc_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSInstancedQuestObjective_lambda_2a618bcc_operator_call

// @f4 0x1405686f0
namespace ns_BGSInstancedQuestObjective_lambda_2a618bcc_helper_func_cdecl {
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
int BGSInstancedQuestObjective_lambda_2a618bcc_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSInstancedQuestObjective_lambda_2a618bcc_helper_func_cdecl
