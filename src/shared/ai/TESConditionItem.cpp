// Functions of shared/ai/TESConditionItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x14072bac0
namespace ns_TESConditionItem_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESConditionItem_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESConditionItem_lambda_3917b636_operator_call

// @f4 0x14072bb10
namespace ns_TESConditionItem_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionItem_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESConditionItem_lambda_4b841932_operator_call

// @f4 0x14072bb60
namespace ns_FUNCTION_DATA_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* ptr, int flags) throw();

struct BSFixedString
{
    ~BSFixedString() throw();
};

struct TESParameters
{
    static unsigned int GetParamCount(const struct FUNCTION_DATA& data) throw();
    static bool GetParamIsString(const struct FUNCTION_DATA& data, unsigned int index) throw();
};

struct FUNCTION_DATA
{
    uint16_t iFunction;
    char pad02[6];
    void* pParam[2];

    ~FUNCTION_DATA() throw();
};

// src: PC_PDB_2019 0x14072bb60
FUNCTION_DATA::~FUNCTION_DATA() throw()
{
    unsigned int count = TESParameters::GetParamCount(*this);
    if (count > 2)
        count = 2;
    unsigned int index = 0;
    if (count != 0) {
        void** param = pParam;
        do {
            if (*param && TESParameters::GetParamIsString(*this, index)) {
                BSFixedString* value = (BSFixedString*)*param;
                if (value) {
                    value->~BSFixedString();
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, value, 0);
                }
                *param = nullptr;
            }
            ++index;
            ++param;
        } while (index < count);
    }
}
}   // namespace ns_FUNCTION_DATA_dtor

// @f4 0x14072bc20
namespace ns_CONDITION_ITEM_DATA_Copy {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x18];
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned char u28;
	unsigned char u29;
};

struct Member10_Object
{
	char data[0x18];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned char u28;
	unsigned char u29;
};

void TESParameters_Copy(void*, void*);

void CONDITION_ITEM_DATA_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	TESParameters_Copy(&apArg1->k10, &apThis->k10);
	apThis->u28 = (unsigned char)apArg1->u28;
	unsigned char v0 = apArg1->u29;
	apThis->u29 = (unsigned char)v0;
}
}   // namespace ns_CONDITION_ITEM_DATA_Copy

// @f4 0x14072bc70
namespace ns_CONDITION_ITEM_DATA_Compare {
struct FUNCTION_DATA
{
    uint32_t function;
    void* argument1;
    void* argument2;
};

class TESGlobal;
struct CONDITION_ITEM_DATA
{
    union { TESGlobal* pGlobal; float fValue; };
    uint32_t hRunOnRef;
    uint32_t uiDataID;
    FUNCTION_DATA FunctionData;
    char iFlags;
    uint8_t eObject;

    bool Compare(const CONDITION_ITEM_DATA& arCompare) const;
};

class TESParameters { public: static bool Compare(const FUNCTION_DATA&, const FUNCTION_DATA&); };

// src: PC_PDB_2019 0x14072bc70
bool CONDITION_ITEM_DATA::Compare(const CONDITION_ITEM_DATA& arCompare) const
{
    bool different = false;
    if (iFlags != arCompare.iFlags ||
        pGlobal != arCompare.pGlobal ||
        eObject != arCompare.eObject ||
        hRunOnRef != arCompare.hRunOnRef ||
        uiDataID != arCompare.uiDataID ||
        TESParameters::Compare(arCompare.FunctionData, FunctionData))
    {
        different = true;
    }
    return different;
}
}   // namespace ns_CONDITION_ITEM_DATA_Compare

// @f4 0x14072bcd0
namespace ns_CONDITION_ITEM_DATA_GetLinkedKeyword {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

// src: reasoned name
struct Result
{
    uint8_t m_auGap00[0x1a];
    uint8_t m_byte1a;  // 0x1a
};

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[0xc];
    uint32_t m_uField0c;  // 0x0c
    uint8_t  m_auGap10[0x19];
    uint8_t  m_byte29;    // 0x29
};

// src: reasoned name
Result* CONDITION_ITEM_DATA_GetLinkedKeyword(Self* self)
{
    Result* result = NULL;
    if (self->m_byte29 == 4)
    {
        Result* candidate = (Result*)TESForm_GetFormByNumericID(self->m_uField0c);
        if (candidate && candidate->m_byte1a == 4)
            result = candidate;
    }
    return result;
}
}   // namespace ns_CONDITION_ITEM_DATA_GetLinkedKeyword

// @f4 0x14072bd10
namespace ns_TESConditionItem_ctor {
void TESConditionItem_SetDefaultDataForFunction(uint64_t, uint64_t, uint64_t);

uint64_t * TESConditionItem_ctor(uint64_t *argument1)

{
  *argument1 = 0;
  argument1[1] = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x14) = 0xffffffff;
  *(uint16_t *)(argument1 + 3) = 0;
  argument1[4] = 0;
  argument1[5] = 0;
  *(uint16_t *)(argument1 + 6) = 0;
  TESConditionItem_SetDefaultDataForFunction((uint64_t)(argument1),(uint64_t)(0x1048),(uint64_t)(0));
  return argument1;
}
}   // namespace ns_TESConditionItem_ctor

// @f4 0x14072bd60
namespace ns_TESConditionItem_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUNCTION_DATA_dtor(void*);

void TESConditionItem_dtor(Object* apArg1)
{
    FUNCTION_DATA_dtor(&apArg1->m18);
}
}   // namespace ns_TESConditionItem_dtor

// @f4 0x14072bd70
namespace ns_TESConditionItem_Load {
// src: PC_PDB_2019 (TESFile::m_currentform)
struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

// The chunk ids this function reads.  src: chunk names in the plugin format
enum CHUNK_ID {
    CHUNK_CTDA = 0x41445443,
    CHUNK_CIS1 = 0x31534943,
    CHUNK_CIS2 = 0x32534943
};

// src: PC_PDB_2019 (field names and offsets)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    char pad000[0x29c];
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: modding community (script parameter layout)
struct SCRIPT_PARAMETER {
    const char* pParamName;
    uint32_t eParamType;
    bool bOptional;
};

// One 0x50-byte entry of the script function table.  src: modding community
struct SCRIPT_FUNCTION {
    const char* pFunctionName;
    const char* pShortName;
    uint32_t eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    uint16_t sParamCount;
    SCRIPT_PARAMETER* pParameters;
    void* pExecuteFunction;
    void* pCompileFunction;
    void* pConditionFunction;
    bool bEditorFilter;
    bool bInvalidatesCellList;
};

// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION scriptFunctions_2[];

class ActorValueInfo {
public:
    char pad00[0x14];
    uint32_t formID;
};

class ActorValue {
public:
    static const ActorValueInfo* RemapActorValueIndex(int aiIndex);
};

// src: modding community
struct FUNCTION_DATA {
    uint16_t function;
    void* pParam[2];
};

// src: modding community
struct CONDITION_ITEM_DATA {
    float fComparisonValue;
    uint32_t pad04;
    uint32_t runOnRef;
    uint32_t dataID;
    FUNCTION_DATA functionData;
    uint8_t condFlags;
    uint8_t object;
};

class TESParameters {
public:
    static bool GetParamIsString(const FUNCTION_DATA& arData, uint32_t auiIndex);
    static void SetParameter(FUNCTION_DATA& arData, uint32_t auiIndex, void* apValue);
};

// The CTDA chunk as stored in the file.  src: reasoned name
struct CONDITION_ITEM_SAVE_DATA {
    // src: reasoned name
    struct FunctionData {
        FunctionData() : function(0) { param[0] = 0; param[1] = 0; }
        uint16_t function;
        uint32_t param[2];
    };
    // src: reasoned name
    struct RefHandle {
        RefHandle() : handle(0) {}
        uint32_t handle;
    };

    uint8_t condFlags;
    float fComparisonValue;
    FunctionData functionData;
    uint8_t object;
    RefHandle runOnRef;
    uint32_t dataID;
};

class TESConditionItem {
public:
    void Load(TESFile* apFile);

    TESConditionItem* pNext;
    CONDITION_ITEM_DATA Data;
};

// src: PC_PDB_2019 0x14072bd70
void TESConditionItem::Load(TESFile* apFile)
{
    if (!apFile) return;
    if (apFile->GetTESChunk() != CHUNK_CTDA) return;

    CONDITION_ITEM_SAVE_DATA saveData;
    apFile->GetChunkData(&saveData, sizeof(saveData));
    Data.functionData.function = saveData.functionData.function;
    Data.functionData.pParam[0] = (void*)(uintptr_t)saveData.functionData.param[0];
    Data.functionData.pParam[1] = (void*)(uintptr_t)saveData.functionData.param[1];
    Data.object = saveData.object;
    Data.fComparisonValue = saveData.fComparisonValue;
    Data.condFlags = saveData.condFlags;
    Data.runOnRef = saveData.runOnRef.handle;
    Data.dataID = saveData.dataID;

    if (apFile->m_currentform.sFormVersion < 0x4e) {
        const SCRIPT_PARAMETER* pParams = scriptFunctions_2[Data.functionData.function].pParameters;
        if (pParams && pParams[0].eParamType == 5) {
            const ActorValueInfo* pInfo = ActorValue::RemapActorValueIndex((int)(uintptr_t)Data.functionData.pParam[0]);
            Data.functionData.pParam[0] = (void*)(uintptr_t)(pInfo ? pInfo->formID : 0);
        }
    }

    if (TESParameters::GetParamIsString(Data.functionData, 0)) {
        Data.functionData.pParam[0] = 0;
        if (apFile->NextChunk() && apFile->GetTESChunk() == CHUNK_CIS1 && apFile->m_actualChunkSize) {
            char pstring[0x104];
            apFile->GetChunkData(pstring, sizeof(pstring));
            TESParameters::SetParameter(Data.functionData, 0, pstring);
        }
    }
    if (TESParameters::GetParamIsString(Data.functionData, 1)) {
        Data.functionData.pParam[1] = 0;
        if (apFile->NextChunk() && apFile->GetTESChunk() == CHUNK_CIS2 && apFile->m_actualChunkSize > 1) {
            char pstring[0x104];
            apFile->GetChunkData(pstring, sizeof(pstring));
            TESParameters::SetParameter(Data.functionData, 1, pstring);
        }
    }
}
}   // namespace ns_TESConditionItem_Load

// @f4 0x14072bf40
namespace ns_TESConditionItem_InitItem {
class BF40Loader;

// A reference handle.
struct BF40Handle {
    uint32_t value;   // 00

    BF40Handle() {}
    explicit BF40Handle(uint32_t value) : value(value) {}
    BF40Handle(const BF40Handle& other) : value(other.value) {}

    BF40Handle& operator=(const BF40Handle& other)
    {
        value = other.value;
        return *this;
    }
};

// A form as this fixup reads it: its type at +0x1A; slot 51 (vtable offset 0x198) gives its reference.
class BF40Form {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk50();
    virtual void* GetReference();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// The data fixed up after loading.
struct BF40Data {
    char unk00[0x08];        // 00
    BF40Form* form;          // 08 (a form id until fixed up)
    BF40Handle target;       // 10 (a form id, then a handle)
    uint32_t extraID;        // 14
    char unk18[0x18];        // 18
    int8_t flags;            // 30 (bit 1, bit 2: has a form, bit 3)
    uint8_t kind;            // 31
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

void TESParameters_InitItem(BF40Loader* loader, void* part, uint32_t mode);   // fixes up the part at +0x18
void* TESForm_GetFile(BF40Loader* loader, int32_t unk);                 // the loader's id map
void TESForm_AddCompileIndex(uint32_t* formID, void* map);                      // remaps a form id
BF40Form* TESForm_GetFormByNumericID(uint32_t formID);                             // looks a form up
// A reference handle.
struct T93F0Handle {
    uint32_t value;   // 00
};

T93F0Handle* TESObjectREFR_GetHandle(void* reference, T93F0Handle* handle);                 // a reference's handle

inline bool BF40Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (fixes up loaded data; the real name is not known yet).
// After loading: fixes up the part at +0x18, turns the target id into a handle (invalid when it does not name a
// reference), remaps the extra id for kind 4 and resolves the form id (kept only for type 0x0B forms).
void TESConditionItem_InitItem(BF40Data* data, BF40Loader* loader)
{
    uint32_t mode = 0;
    if (BF40Bit(data->flags, 1)) {
        mode = 1;
    } else if (BF40Bit(data->flags, 3)) {
        mode = 2;
    }
    TESParameters_InitItem(loader, data->unk18, mode);
    uint32_t targetID = data->target.value;
    if (targetID) {
        TESForm_AddCompileIndex(&targetID, TESForm_GetFile(loader, -1));
        BF40Form* form = TESForm_GetFormByNumericID(targetID);
        void* reference;
        BF40Handle found;
        const BF40Handle handle = form && (reference = form->GetReference()) != NULL
                                      ? *reinterpret_cast<BF40Handle*>(
                                            TESObjectREFR_GetHandle(reference, reinterpret_cast<T93F0Handle*>(&found)))
                                      : BF40Handle(BSUntypedPointerHandle_21_5_hNull);
        data->target = handle;
    }
    if (data->kind == 4 && data->extraID - 1 <= 0xFFFFFFFD) {
        TESForm_AddCompileIndex(&data->extraID, TESForm_GetFile(loader, -1));
    }
    if (BF40Bit(data->flags, 2) && data->form) {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data->form));
        TESForm_AddCompileIndex(&formID, TESForm_GetFile(loader, -1));
        BF40Form* form = TESForm_GetFormByNumericID(formID);
        data->form = form && form->formType == 0x0B ? form : NULL;
    }
}
}   // namespace ns_TESConditionItem_InitItem

// @f4 0x14072c080
namespace ns_TESConditionItem_Copy {
extern "C" void TESParameters_Copy(const void* source, void* dest);

// A copyable record with a small payload and a sub-object in the middle.
// src: reasoned name
struct CopiedRecord
{
    uint8_t m_auGap00[8];        // 0x00
    void* m_pField08;            // 0x08
    uint32_t m_uiField10;        // 0x10
    uint32_t m_uiField14;        // 0x14
    uint8_t m_auField18[0x18];   // 0x18
    uint8_t m_ucField30;         // 0x30
    uint8_t m_ucField31;         // 0x31
};

// src: reasoned name — copies the payload and then the sub-object at 0x18.
void CopyRecord(CopiedRecord* self, const CopiedRecord* other)
{
    self->m_pField08 = other->m_pField08;
    self->m_uiField10 = other->m_uiField10;
    self->m_uiField14 = other->m_uiField14;
    TESParameters_Copy(other->m_auField18, self->m_auField18);
    self->m_ucField30 = other->m_ucField30;
    self->m_ucField31 = other->m_ucField31;
}
}   // namespace ns_TESConditionItem_Copy

// @f4 0x14072c0d0
namespace ns_TESConditionItem_Compare {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x18];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	Member18_Arg1 k18;
	unsigned char u30;
	unsigned char u31;
};

struct Member18_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	Member18_Object k18;
	unsigned char u30;
	unsigned char u31;
};

unsigned char TESParameters_Compare(void*, void*, Arg1*);

unsigned char TESConditionItem_Compare(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	if (apThis->u30 == (unsigned char)apArg1->u30)
	{
	if (apThis->u8 == apArg1->u8)
	{
	if (apThis->u31 == (unsigned char)apArg1->u31)
	{
	if (apThis->u10 == apArg1->u10)
	{
	if (apThis->u14 == apArg1->u14)
	{
	unsigned char r0 = TESParameters_Compare(&apArg1->k18, &apThis->k18, apArg1);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace ns_TESConditionItem_Compare

// @f4 0x14072c140
namespace ns_TESConditionItem_SetDefaultDataForFunction {
enum ScriptFunction {
    FunctionBase = 0x1000,
    LastFunction = 0x1331,
    FUNCTION_GET_DISTANCE = 0x1001,
    FUNCTION_GET_STAGE = 0x103a,
    FUNCTION_GET_STAGE_DONE = 0x103b,
    FUNCTION_IS_RAINING = 0x103e,
    FUNCTION_GET_IS_CREATURE = 0x1040,
    FUNCTION_GET_IN_CELL = 0x1043,
    FUNCTION_GET_IS_CLASS = 0x1044,
    FUNCTION_GET_IS_RACE = 0x1045,
    FUNCTION_GET_IS_SEX = 0x1046,
    FUNCTION_GET_IN_FACTION = 0x1047,
    FUNCTION_GET_IS_ID = 0x1048,
    FUNCTION_GET_ALERT = 0x105b,
    FUNCTION_IS_TORCH_OUT = 0x1066,
    FUNCTION_IS_SHIELD_OUT = 0x1067,
    FUNCTION_IS_FACING_UP = 0x106a,
    FUNCTION_GET_KNOCKED_STATE = 0x106b,
    FUNCTION_IS_WAITING = 0x106f,
    FUNCTION_IS_IDLE_PLAYING = 0x1070,
    FUNCTION_GET_IS_USED_ITEM_TYPE = 0x10f7,
    FUNCTION_GET_SCENE_ACTIVE = 0x10f8,
    FUNCTION_IS_WEAPON_OUT = 0x1107,
    FUNCTION_GET_IN_WORLDSPACE = 0x1136,
    FUNCTION_IS_FURN_ENTRYTYPE = 0x11b7,
    FUNCTION_IS_SCENE_ACTION_COMPLETE = 0x1226,
    FUNCTION_IS_FURN_EXITTYPE = 0x127d,
};

struct FunctionData {
    unsigned short function;
    void* parameters[2];
};
struct ConditionItemData {
    union { void* global; float value; };
    unsigned runOnRef, dataID;
    FunctionData functionData;
    signed char flags;
    unsigned char object;

    bool UsesGlobal() const { return ((unsigned(flags) >> 2) & 1) != 0; }
    void SetComparison(unsigned mode, float number) {
        flags = static_cast<signed char>((flags & 31) | (mode << 5));
        if (!UsesGlobal()) value = number;
    }
};
class TESConditionItem {
public:
    TESConditionItem* next;
    ConditionItemData data;
    void SetFunction(int command);
};

// src: reasoned from the script command range and condition-item layout
void TESConditionItem::SetFunction(int command) {
    int index = command;
    if (command >= FunctionBase && command <= LastFunction)
        index = command - FunctionBase;
    else if (command >= 0 && command <= LastFunction - FunctionBase)
        command += FunctionBase;
    if (index < 0 || index > LastFunction - FunctionBase) return;
    memset(&data.functionData, 0, sizeof(data.functionData));
    data.functionData.function = static_cast<unsigned short>(index);
    switch (command) {
    case FUNCTION_GET_DISTANCE:
        data.SetComparison(4, 100.0f);
        break;
    case FUNCTION_GET_KNOCKED_STATE:
        data.SetComparison(1, 0.0f);
        break;
    case FUNCTION_GET_IS_USED_ITEM_TYPE:
        data.functionData.parameters[0] = reinterpret_cast<void*>(43);
        data.SetComparison(0, 1.0f);
        break;
    case FUNCTION_IS_FURN_ENTRYTYPE:
    case FUNCTION_IS_FURN_EXITTYPE:
        data.functionData.parameters[0] = reinterpret_cast<void*>(1);
        data.SetComparison(0, 1.0f);
        break;
    case FUNCTION_GET_STAGE:
    case FUNCTION_GET_STAGE_DONE:
    case FUNCTION_IS_RAINING:
    case FUNCTION_GET_IS_CREATURE:
    case FUNCTION_GET_IN_CELL:
    case FUNCTION_GET_IS_CLASS:
    case FUNCTION_GET_IS_RACE:
    case FUNCTION_GET_IS_SEX:
    case FUNCTION_GET_IN_FACTION:
    case FUNCTION_GET_IS_ID:
    case FUNCTION_GET_ALERT:
    case FUNCTION_IS_TORCH_OUT:
    case FUNCTION_IS_SHIELD_OUT:
    case FUNCTION_IS_FACING_UP:
    case FUNCTION_IS_WAITING:
    case FUNCTION_IS_IDLE_PLAYING:
    case FUNCTION_GET_SCENE_ACTIVE:
    case FUNCTION_IS_WEAPON_OUT:
    case FUNCTION_GET_IN_WORLDSPACE:
    case FUNCTION_IS_SCENE_ACTION_COMPLETE:
        data.SetComparison(0, 1.0f);
        break;
    }
}
}   // namespace ns_TESConditionItem_SetDefaultDataForFunction

// @f4 0x14072c360
namespace ns_TESConditionItem_SetHasAliasParams {
struct Self
{
    char pad000[0x20];
    void* volatile m_p20;  // 0x20
    void* volatile m_p28;  // 0x28
    char m_b30;            // 0x30
};

void TESConditionItem_SetHasAliasParams(Self* self, unsigned char a2)
{
    int flags = self->m_b30;
    unsigned char bit = (unsigned char)(((unsigned int)flags >> 1) & 1);
    if (a2 == bit)
        return;

    if (a2)
    {
        flags |= 2;
        self->m_b30 = (char)flags;
        self->m_p20 = NULL;
        self->m_p28 = NULL;
        return;
    }

    flags &= ~2;
    self->m_b30 = (char)flags;
    self->m_p20 = NULL;
    self->m_p28 = NULL;
}
}   // namespace ns_TESConditionItem_SetHasAliasParams

// @f4 0x14072c3b0
namespace ns_TESConditionItem_SetHasPackDataParams {
// The owner.  src: reasoned name
struct Self
{
    char pad000[0x20];
    void* volatile m_p20;  // 0x20
    void* volatile m_p28;  // 0x28
    char m_b30;   // 0x30
};

// Sets or clears the third state bit and resets the two pointers.
// src: reasoned name
void TESConditionItem_SetHasPackDataParams(Self* self, unsigned char a2)
{
    int flags = self->m_b30;
    unsigned char bit = (unsigned char)(((unsigned int)flags >> 3) & 1);
    if (a2 == bit)
        return;

    if (a2)
    {
        flags |= 8;
        self->m_b30 = (char)flags;
        self->m_p20 = NULL;
        self->m_p28 = NULL;
        return;
    }

    flags &= ~8;
    self->m_b30 = (char)flags;
    self->m_p20 = NULL;
    self->m_p28 = NULL;
}
}   // namespace ns_TESConditionItem_SetHasPackDataParams

// @f4 0x14072c400
namespace ns_TESConditionItem_SetValueIsGlobal {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x20];
    uint8_t flags;
};

void TESConditionItem_SetValueIsGlobal(Object* object, uint8_t value)
{
    int8_t flags = object->flags;
    uint8_t bit = (static_cast<uint32_t>(flags) >> 2) & 1;
    if (value != bit)
    {
        if (value != 0)
        {
            flags |= 4;
        }
        else
        {
            flags &= ~4;
        }
        object->unknown008 = nullptr;
        object->flags = flags;
    }
}
}   // namespace ns_TESConditionItem_SetValueIsGlobal

// @f4 0x14072c440
namespace ns_TESConditionItem_GetComparisonValue {
// src: PC_PDB_2019 0x14072c440
struct CONDITION_ITEM_DATA { float comparisonValue; uint8_t pad04[0x2C]; };
class TESConditionItem { public: TESConditionItem* pNext; CONDITION_ITEM_DATA Data; float GetComparisonValue() const; };

float TESConditionItem::GetComparisonValue() const {
    int f = *(signed char*)((char*)this + 0x30);
    unsigned int x = (unsigned int)f >> 2;
    if ((unsigned char)x & 1) {
        const float* value = *(const float**)&Data;
        if (value) return value[12];
        return 0.0f;
    }
    return Data.comparisonValue;
}
}   // namespace ns_TESConditionItem_GetComparisonValue

// @f4 0x14072c470
namespace ns_TESConditionItem_GetComparisonValueGlobal {
uint64_t TESConditionItem_GetComparisonValueGlobal(uint64_t arg1)
{
    const int8_t value1 = *reinterpret_cast<const int8_t*>(arg1 + 0x30);
    if (!((static_cast<uint8_t>((static_cast<uint32_t>(static_cast<int32_t>(value1)) >> 2)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        return value2;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_TESConditionItem_GetComparisonValueGlobal

// @f4 0x14072c490
namespace ns_TESConditionItem_SetComparisonValueFloat {
// Reasoned: stores the value at 0x08 unless bit 2 of the signed flag byte at 0x30 is set.
struct TESConditionItem_SetComparisonValueFloat_Object
{
    void TESConditionItem_SetComparisonValueFloat(float value);
    bool IsBit2() const { return (((uint32_t)flags >> 2) & 1) ? true : false; }

    uint64_t unk00;
    float    value; // 0x08
    uint8_t  unk0C[0x24];
    char     flags; // 0x30
};

void TESConditionItem_SetComparisonValueFloat_Object::TESConditionItem_SetComparisonValueFloat(float v)
{
    if (!IsBit2())
        value = v;
}
}   // namespace ns_TESConditionItem_SetComparisonValueFloat

// @f4 0x14072c4b0
namespace ns_TESConditionItem_SetComparisonValueGlobal {
// Reasoned: stores the object at 0x08 only while bit 2 of the signed flag byte at 0x30 is set.
struct TESConditionItem_SetComparisonValueGlobal_Object
{
    void TESConditionItem_SetComparisonValueGlobal(void* value);
    bool IsBit2() const { return (((uint32_t)flags >> 2) & 1) ? true : false; }

    uint64_t unk00;
    void*    object; // 0x08
    uint8_t  unk10[0x20];
    char     flags;  // 0x30
};

void TESConditionItem_SetComparisonValueGlobal_Object::TESConditionItem_SetComparisonValueGlobal(void* value)
{
    if (IsBit2())
        object = value;
}
}   // namespace ns_TESConditionItem_SetComparisonValueGlobal

// @f4 0x14072c4d0
namespace ns_TESConditionItem_SetComparisonCondition {
extern "C" void TESConditionItem_SetComparisonCondition(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0x30;

    uint32_t val = 0;
    uint32_t check = edx;
    if (check > 5)
    {
        check = val;
    }

    uint8_t mask = static_cast<uint8_t>(check & 0x1F);
    uint8_t shifted = static_cast<uint8_t>(mask << 5);

    *target = (*target & 0x1F) | shifted;
}
}   // namespace ns_TESConditionItem_SetComparisonCondition

// @f4 0x14072c4f0
namespace ns_TESConditionItem_IsTrue_TESObjectREFR {
struct Localm78;

struct Localm78
{
	char pad00[0x70];
};

void ConditionCheckParams_ctor_TESForm(void*, unsigned __int64, unsigned __int64, unsigned int);
void TESConditionItem_IsTrue_ConditionCheckParams(unsigned __int64, void*);

void TESConditionItem_IsTrue_TESObjectREFR(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm78 kLocalm78;
	ConditionCheckParams_ctor_TESForm(&kLocalm78, auiArg1, auiArg2, 0);
	TESConditionItem_IsTrue_ConditionCheckParams(auiArg0, &kLocalm78);
}
}   // namespace ns_TESConditionItem_IsTrue_TESObjectREFR

// @f4 0x14072ce00
namespace ns_TESConditionItem_lambda_2ec5af14_operator_call {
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
int TESConditionItem_lambda_2ec5af14_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_TESConditionItem_lambda_2ec5af14_operator_call

// @f4 0x14072ce30
namespace ns_TESConditionItem_lambda_2ec5af14_helper_func_cdecl {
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
int TESConditionItem_lambda_2ec5af14_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_TESConditionItem_lambda_2ec5af14_helper_func_cdecl

// @f4 0x14072ce70
namespace ns_TESConditionItem_lambda_c9095acc_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESConditionItem_lambda_c9095acc_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESConditionItem_lambda_c9095acc_operator_call

// @f4 0x14072cea0
namespace ns_TESConditionItem_lambda_c4c1d934_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESConditionItem_lambda_c4c1d934_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESConditionItem_lambda_c4c1d934_operator_call

// @f4 0x14072ced0
namespace ns_TESConditionItem_lambda_1b9564d4_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESConditionItem_lambda_1b9564d4_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESConditionItem_lambda_1b9564d4_operator_call

// @f4 0x14072cf50
namespace ns_TESConditionItem_lambda_65324b1f_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESConditionItem_lambda_65324b1f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESConditionItem_lambda_65324b1f_operator_call

// @f4 0x14072d020
namespace ns_TESConditionItem_lambda_8b188edb_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionItem_lambda_8b188edb_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESConditionItem_lambda_8b188edb_operator_call

// @f4 0x14072d070
namespace ns_TESConditionItem_lambda_8b188edb_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESConditionItem_lambda_8b188edb_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESConditionItem_lambda_8b188edb_helper_func_cdecl

// @f4 0x14072d0f0
namespace ns_TESConditionItem_lambda_52c90465_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESConditionItem_lambda_52c90465_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESConditionItem_lambda_52c90465_operator_call

// @f4 0x14072d110
namespace ns_TESConditionItem_lambda_52c90465_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESConditionItem_lambda_52c90465_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESConditionItem_lambda_52c90465_helper_func_cdecl

// @f4 0x14072d180
namespace ns_TESConditionItem_lambda_7332c77c_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESConditionItem_lambda_7332c77c_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_TESConditionItem_lambda_7332c77c_operator_call

// @f4 0x14072d1c0
namespace ns_TESConditionItem_lambda_299c1fb6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESConditionItem_lambda_299c1fb6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TESConditionItem_lambda_299c1fb6_operator_call

// @f4 0x14072d200
namespace ns_TESConditionItem_lambda_f445f7cf_operator_call {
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
int TESConditionItem_lambda_f445f7cf_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_TESConditionItem_lambda_f445f7cf_operator_call

// @f4 0x142a63830
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem

// @f4 0x142a63860
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionItem {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionItem()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionItem

// @f4 0x142a63870
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem

// @f4 0x142a63880
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem

// @f4 0x142a63890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem

// @f4 0x142a638a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem

// @f4 0x142a638b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem

// @f4 0x142a638c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem

// @f4 0x142a638d0
namespace ns_init_DEG_15_TESConditionItem {
extern float DEG_1_TESConditionItem;
extern float DEG_15_TESConditionItem;

// Derives one global setting from another at startup.
void init_DEG_15_TESConditionItem()
{
    DEG_15_TESConditionItem = DEG_1_TESConditionItem * 15.0f;
}
}   // namespace ns_init_DEG_15_TESConditionItem

// @f4 0x142a638f0
namespace ns_init_DEG_1_TESConditionItem {
extern float DEG_TO_RAD_TESConditionItem;
extern float DEG_1_TESConditionItem;

void init_DEG_1_TESConditionItem()
{
    DEG_1_TESConditionItem = DEG_TO_RAD_TESConditionItem;
}
}   // namespace ns_init_DEG_1_TESConditionItem

// @f4 0x142a63910
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionItem {
extern unsigned char EmptyIdentifierSC_TESConditionItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESConditionItem, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionItem

// @f4 0x142a63920
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESConditionItem {
extern float fHk2BSScaleSC_TESConditionItem;
extern float fBS2HkScaleSC_TESConditionItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESConditionItem()
{
    fBS2HkScaleSC_TESConditionItem = 1.0f / fHk2BSScaleSC_TESConditionItem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESConditionItem

// @f4 0x142a63940
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionItem {
extern float DEG_15_TESConditionItem;
extern float fMaxAngleToConsiderForwardC_TESConditionItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionItem()
{
    fMaxAngleToConsiderForwardC_TESConditionItem = DEG_15_TESConditionItem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionItem

// @f4 0x142a63960
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem {
extern float DEG_15_TESConditionItem;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem = DEG_15_TESConditionItem;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionItem

// @f4 0x142a63980
namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionItem {
extern float DEG_1_TESConditionItem;
extern float fSmallAngleS_TESConditionItem;

void init_Movement_Constants_fSmallAngleS_TESConditionItem()
{
    fSmallAngleS_TESConditionItem = DEG_1_TESConditionItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionItem

// @f4 0x142a639a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESConditionItem {
extern float DEG_1_TESConditionItem;
extern float fSmallAngleSpeedS_TESConditionItem;

void init_Movement_Constants_fSmallAngleSpeedS_TESConditionItem()
{
    fSmallAngleSpeedS_TESConditionItem = DEG_1_TESConditionItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESConditionItem

// @f4 0x142a639c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionItem {
extern float fBS2HkScaleSC_TESConditionItem;
extern float vBS2HkScaleSC_TESConditionItem;
extern float vBS2HkScaleSC_m128_f32_1_TESConditionItem;
extern float vBS2HkScaleSC_m128_f32_2_TESConditionItem;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_TESConditionItem()
{
    vBS2HkScaleSC_TESConditionItem = fBS2HkScaleSC_TESConditionItem;
    vBS2HkScaleSC_m128_f32_1_TESConditionItem = fBS2HkScaleSC_TESConditionItem;
    vBS2HkScaleSC_m128_f32_2_TESConditionItem = fBS2HkScaleSC_TESConditionItem;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionItem

// @f4 0x142a639f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionItem {
extern float fHk2BSScaleSC_TESConditionItem;
extern float vHk2BSScaleSC_TESConditionItem;
extern float vHk2BSScaleSC_m128_f32_1_TESConditionItem;
extern float vHk2BSScaleSC_m128_f32_2_TESConditionItem;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_TESConditionItem()
{
    vHk2BSScaleSC_TESConditionItem = fHk2BSScaleSC_TESConditionItem;
    vHk2BSScaleSC_m128_f32_1_TESConditionItem = fHk2BSScaleSC_TESConditionItem;
    vHk2BSScaleSC_m128_f32_2_TESConditionItem = fHk2BSScaleSC_TESConditionItem;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionItem

// @f4 0x142bbcff0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionItem

// @f4 0x142bbd050
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESConditionItem

// @f4 0x142bbd060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESConditionItem

// @f4 0x142bbd070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESConditionItem

// @f4 0x142bbd080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESConditionItem

// @f4 0x142bbd090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESConditionItem

// @f4 0x142bbd0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESConditionItem
