// Functions of shared/tesforms/character/BGSQuestInstanceText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405746c0
namespace ns_BGSQuestInstanceText_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSQuestInstanceText_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSQuestInstanceText_lambda_3917b636_operator_call

// @f4 0x140574710
namespace ns_BGSQuestInstanceText_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSQuestInstanceText_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSQuestInstanceText_lambda_4b841932_operator_call

// @f4 0x140574760
namespace ns_BGSQuestInstanceText_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The text of one quest instance.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSQuestInstanceText {
public:
    BGSQuestInstanceText();

    uint32_t instanceID;
    BSTArray stringData;
    BSTArray globalValues;
    uint16_t flags;
    uint8_t state;
};

// src: modding community (Buffout 4 PDB)
BGSQuestInstanceText::BGSQuestInstanceText() : instanceID(0), flags(0), state(0)
{
}
}   // namespace ns_BGSQuestInstanceText_ctor

// @f4 0x1405747c0
namespace ns_BGSQuestInstanceText_ctor_uint {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The text of one quest instance.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSQuestInstanceText {
public:
    BGSQuestInstanceText(uint32_t instanceID);

    uint32_t instanceID;
    BSTArray stringData;
    BSTArray globalValues;
    uint16_t flags;
    uint8_t state;
};

// src: modding community (Buffout 4 PDB)
BGSQuestInstanceText::BGSQuestInstanceText(uint32_t instanceID) : instanceID(instanceID), flags(0), state(0)
{
}
}   // namespace ns_BGSQuestInstanceText_ctor_uint

// @f4 0x140574880
namespace ns_BGSQuestInstanceText_SaveGame {
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class TESGlobal : public TESForm
{
};

// src: PC_PDB_2019 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    // src: PC_PDB_2019 (BGSQuestInstanceText::StringData)
    struct StringData
    {
        uint32_t uiAliasID;             // 00
        uint32_t uiFullNameFormID;      // 04
    };

    // src: PC_PDB_2019 (BGSQuestInstanceText::GlobalValueData)
    struct GlobalValueData
    {
        const TESGlobal* pGlobal;       // 00
        float fValue;                   // 08
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    uint32_t uiID;                              // 00
    BSTArray<StringData> StringDataA;           // 08
    BSTArray<GlobalValueData> ValueDataA;       // 20
    uint16_t usJournalStage;                    // 38
    uint8_t ucJournalStageItem;                 // 3a
};

// src: PC_PDB_2019 0x140574880
void BGSQuestInstanceText::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->Write(uiID);
    {
        const BSTArray<StringData>* strings = &StringDataA;
        const uint32_t count = strings ? StringDataA.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const StringData& data = (*strings)[i];
            apSaveGameBuffer->Write(data.uiAliasID);
            apSaveGameBuffer->SaveFormID(data.uiFullNameFormID, 0);
        }
    }
    {
        const BSTArray<GlobalValueData>* values = &ValueDataA;
        const uint32_t count = values ? ValueDataA.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const GlobalValueData& data = (*values)[i];
            apSaveGameBuffer->SaveFormID(data.pGlobal, 0);
            apSaveGameBuffer->Write(data.fValue);
        }
    }
    apSaveGameBuffer->Write(usJournalStage);
    apSaveGameBuffer->Write(ucJournalStageItem);
}
}   // namespace ns_BGSQuestInstanceText_SaveGame

// @f4 0x140574a50
namespace ns_BGSQuestInstanceText_LoadGame {
extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

// src: reasoned name (sets the thread's memory context form type, restored by hand)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& formID);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

class TESGlobal : public TESForm
{
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    // src: PC_PDB_2019 (BGSQuestInstanceText::StringData)
    struct StringData
    {
        uint32_t uiAliasID;             // 00
        uint32_t uiFullNameFormID;      // 04
    };

    // src: PC_PDB_2019 (BGSQuestInstanceText::GlobalValueData)
    struct GlobalValueData
    {
        const TESGlobal* pGlobal;       // 00
        float fValue;                   // 08
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint32_t uiID;                              // 00
    BSTArray<StringData> StringDataA;           // 08
    BSTArray<GlobalValueData> ValueDataA;       // 20
    uint16_t usJournalStage;                    // 38
    uint8_t ucJournalStageItem;                 // 3a
};

// src: PC_PDB_2019 0x140574a50
void BGSQuestInstanceText::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x6c);
    apLoadGameBuffer->LoadDataEndian(&uiID, sizeof(uiID), sizeof(uiID));
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    StringDataA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        StringData& data = StringDataA[i];
        apLoadGameBuffer->LoadDataEndian(&data.uiAliasID, sizeof(data.uiAliasID), sizeof(data.uiAliasID));
        apLoadGameBuffer->LoadFormID(data.uiFullNameFormID);
    }
    count = apLoadGameBuffer->LoadVariableSizedValue();
    ValueDataA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        GlobalValueData& data = ValueDataA[i];
        uint32_t formID = 0;
        apLoadGameBuffer->LoadFormID(formID);
        data.pGlobal = dynamic_cast<TESGlobal*>(TESForm::GetFormByNumericID(formID));
        apLoadGameBuffer->LoadDataEndian(&data.fValue, sizeof(data.fValue), sizeof(data.fValue));
    }
    apLoadGameBuffer->LoadDataEndian(&usJournalStage, sizeof(usJournalStage), sizeof(usJournalStage));
    apLoadGameBuffer->LoadDataEndian(&ucJournalStageItem, sizeof(ucJournalStageItem), sizeof(ucJournalStageItem));
    scope.Restore();
}
}   // namespace ns_BGSQuestInstanceText_LoadGame

// @f4 0x140574fc0
namespace ns_BGSQuestInstanceText_AddGlobal {
// Adds an object and its value at +0x30 to the array at +0x20, with the thread's
// memory context (TLS +0x9c0) set to 0x6c while it runs.
extern __declspec(thread) uint32_t etMemContextS;

struct ValueSource_BGSQuestInstanceText_AddGlobal
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	float value;
};

struct ValueEntry_BGSQuestInstanceText_AddGlobal
{
	ValueSource_BGSQuestInstanceText_AddGlobal* source;
	float value;
};

struct ValueArray_BGSQuestInstanceText_AddGlobal : BSTArrayHeapAllocator, BSTArrayBase
{
	void push_back(const ValueEntry_BGSQuestInstanceText_AddGlobal& a_entry)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
		uint32_t index = AddUninitialized(functor, capacity, sizeof(ValueEntry_BGSQuestInstanceText_AddGlobal));
		if (index != 0xFFFFFFFF) {
			new (static_cast<ValueEntry_BGSQuestInstanceText_AddGlobal*>(data) + index) ValueEntry_BGSQuestInstanceText_AddGlobal(a_entry);
		}
	}
};

struct ContextSave_BGSQuestInstanceText_AddGlobal
{
	explicit ContextSave_BGSQuestInstanceText_AddGlobal(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct ValueList_BGSQuestInstanceText_AddGlobal
{
	void BGSQuestInstanceText_AddGlobal(ValueSource_BGSQuestInstanceText_AddGlobal* a_source);

	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	ValueArray_BGSQuestInstanceText_AddGlobal entries;
};

void ValueList_BGSQuestInstanceText_AddGlobal::BGSQuestInstanceText_AddGlobal(ValueSource_BGSQuestInstanceText_AddGlobal* a_source)
{
	ContextSave_BGSQuestInstanceText_AddGlobal save(0x6c);
	if (a_source) {
		ValueEntry_BGSQuestInstanceText_AddGlobal entry;
		entry.source = a_source;
		entry.value = a_source->value;
		entries.push_back(entry);
	}
	save.Restore();
}
}   // namespace ns_BGSQuestInstanceText_AddGlobal

// @f4 0x140575170
namespace ns_BGSQuestInstanceText_GetFullNameFormIDForRef {
__int64 TESObjectREFR_IsLeveledCreature();
__int64 ExtraDataList_GetLevCreaOriginalBase(__int64);
__int64 ExtraDataList_GetLevCreaTemplate(__int64, int);
bool TESActorBaseData_GetTemplateUseFlag(__int64, int);
__int64 TESActorBaseData_GetTemplateForm(__int64, int);
static __forceinline bool Cond_1(uint8_t* p)
{
    return p == 0 || p[0x1a] != 0x2d;
}

unsigned int BGSQuestInstanceText_GetFullNameFormIDForRef(__int64 arRef)
{
    uint8_t* p = *(uint8_t**)((uint8_t*)arRef + 0xe0);
    if (p[0x1a] != 0x2d)
        return *(uint32_t*)(p + 0x14);
    if ((uint8_t)TESObjectREFR_IsLeveledCreature() != 0)
    {
        p = (uint8_t*)ExtraDataList_GetLevCreaOriginalBase(*(__int64*)((uint8_t*)arRef + 0x100));
        if (p != 0 && TESActorBaseData_GetTemplateUseFlag((__int64)(p + 0x68), 7))
            p = (uint8_t*)ExtraDataList_GetLevCreaTemplate(*(__int64*)((uint8_t*)arRef + 0x100), 7);
    }
    while (p != 0 && TESActorBaseData_GetTemplateUseFlag((__int64)(p + 0x68), 7))
    {
        p = (uint8_t*)TESActorBaseData_GetTemplateForm((__int64)(p + 0x68), 7);
        if (Cond_1(p))
            return 0;
    }
    return p != 0 ? *(uint32_t*)(p + 0x14) : 0;
}
}   // namespace ns_BGSQuestInstanceText_GetFullNameFormIDForRef

// @f4 0x1405752e0
namespace ns_BGSQuestInstanceText_UpdateValueForGlobal {
struct Entry {
    void* key;
    uint32_t value;
};

struct Table {
    uint8_t pad0[0x20];
    Entry* entries;
    uint8_t pad28[0x8];
    uint32_t count;
};

bool BGSQuestInstanceText_UpdateValueForGlobal(Table* table, void* key)
{
    bool found = false;
    Entry* it = table->count == 0 ? nullptr : table->entries;
    Entry* end = table->count == 0 ? nullptr : table->entries + table->count;
    while (it != end) {
        if (it->key == key) {
            it->value = *(uint32_t*)((char*)key + 0x30);
            found = true;
            break;
        }
        ++it;
    }
    return found;
}
}   // namespace ns_BGSQuestInstanceText_UpdateValueForGlobal

// @f4 0x140575330
namespace ns_BGSQuestInstanceText_UpdateValueForAlias {
class TESQuest;

// src: PDB 1.10.155 (class BGSBaseAlias: vtable, members at their offsets)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    uint32_t uiAliasID;           // 0x18
    uint32_t uiFlags;             // 0x1C
};

// src: PDB 1.10.155 (class BGSQuestInstanceText: nested StringData, iterator stand-in, members)
class BGSQuestInstanceText
{
public:
    struct StringData
    {
        uint32_t uiAliasID;          // 0x00
        uint32_t uiFullNameFormID;   // 0x04
    };

    struct StringDataIterator
    {
        ~StringDataIterator() {}
        StringData* pCurrent;
    };

    void UpdateValueForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);
    void AddAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);
    static uint32_t GetFullNameFormIDForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest);

    uint32_t uiID;                                                // 0x00
    BSTArray<StringData, BSTArrayHeapAllocator> StringDataA;     // 0x08
};

// src: PC_PDB_2019 0x140575330
void BGSQuestInstanceText::UpdateValueForAlias(BGSBaseAlias const* apAlias, TESQuest const* apQuest)
{
    if (!apQuest)
        return;
    if (!(static_cast<uint8_t>(apAlias->uiFlags >> 8) & 1))
        return;

    uint32_t uiAliasID = apAlias->uiAliasID;
    StringData* pEntry = 0;
    StringDataIterator it;
    it.pCurrent = 0;
    if (StringDataA.size != 0)
        it.pCurrent = static_cast<StringData*>(StringDataA.data);
    StringData* pFound = it.pCurrent;
    StringData* pEnd = StringDataA.size == 0 ? 0 : static_cast<StringData*>(StringDataA.data) + StringDataA.size;
    for (; it.pCurrent != pEnd; ++it.pCurrent, ++pFound)
    {
        if (it.pCurrent->uiAliasID == uiAliasID)
        {
            pEntry = pFound;
            break;
        }
    }
    if (pEntry)
        pEntry->uiFullNameFormID = GetFullNameFormIDForAlias(apAlias, apQuest);
    else
        AddAlias(apAlias, apQuest);
}
}   // namespace ns_BGSQuestInstanceText_UpdateValueForAlias

// @f4 0x1405753c0
namespace ns_BGSQuestInstanceText_SetJournalText {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30;
    unsigned short value;
    unsigned char flags;
};

// src: reasoned - assigns the record's 16-bit value and flag byte.
void SetRecordValueAndFlags(Record* record, unsigned short value, unsigned char flags)
{
    record->value = value;
    record->flags = flags;
}
}   // namespace ns_BGSQuestInstanceText_SetJournalText

// @f4 0x1405753d0
namespace ns_BGSQuestInstanceText_GetJournalText {
struct SaveBuffer;
struct SaveContext;

struct RecordHeader {
    uint32_t recordId;
    unsigned char recordData[0x34];
    uint16_t version;
    uint8_t flags;
};

extern "C" {
    void TESQuest_GetJournalTextForStageItem(SaveBuffer*, SaveContext*, uint16_t, uint8_t);
    void BGSQuestInstanceText_ParseString(SaveContext*, SaveBuffer*, uint32_t);
}

void BGSQuestInstanceText_GetJournalText(const RecordHeader* record, SaveBuffer* buffer, SaveContext* context)
{
    if (buffer) {
        TESQuest_GetJournalTextForStageItem(buffer, context, record->version, record->flags);
        BGSQuestInstanceText_ParseString(context, buffer, record->recordId);
    }
}
}   // namespace ns_BGSQuestInstanceText_GetJournalText

// @f4 0x140575430
namespace ns_BGSQuestInstanceText_ParseString {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t MemoryManager_Instance_uiinitFence;

extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();
void* TESQuest_GetInstanceData_2(void* object, uint32_t arg) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Request
{
    Request(void* source) throw() : source(source), resolved(0), buffer(0), count(0) {}
    ~Request() throw()
    {
        void* memory = buffer;
        if (memory)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(memory, false);
        }
    }

    void* source;
    void* resolved;
    void* buffer;
    uint32_t count;
};

struct Owner
{
    void ReplaceTagsWithText_InstanceDataParserFunc(Request* request) throw();
    void BGSQuestInstanceText_ParseString(void* source, uint32_t arg) throw();
};

void Owner::BGSQuestInstanceText_ParseString(void* source, uint32_t arg) throw()
{
    ScopedMemoryContext scope(0x6c);
    Request request(source);
    if (source)
        request.resolved = TESQuest_GetInstanceData_2(source, arg);
    ReplaceTagsWithText_InstanceDataParserFunc(&request);
}
}   // namespace ns_BGSQuestInstanceText_ParseString

// @f4 0x1405754f0
namespace ns_BGSQuestInstanceText_lambda_41165f27_operator_call {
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
int BGSQuestInstanceText_lambda_41165f27_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSQuestInstanceText_lambda_41165f27_operator_call

// @f4 0x140575520
namespace ns_BGSQuestInstanceText_lambda_41165f27_helper_func_cdecl {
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
int BGSQuestInstanceText_lambda_41165f27_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSQuestInstanceText_lambda_41165f27_helper_func_cdecl

// @f4 0x140575560
namespace ns_BGSQuestInstanceText_lambda_dc89395f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSQuestInstanceText_lambda_dc89395f_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSQuestInstanceText_lambda_dc89395f_operator_call

// @f4 0x1405755e0
namespace ns_BGSQuestInstanceText_lambda_e2162cf5_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSQuestInstanceText_lambda_e2162cf5_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSQuestInstanceText_lambda_e2162cf5_operator_call

// @f4 0x140575670
namespace ns_BGSQuestInstanceText_lambda_7b9d454d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSQuestInstanceText_lambda_7b9d454d_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSQuestInstanceText_lambda_7b9d454d_operator_call

// @f4 0x140575690
namespace ns_BGSQuestInstanceText_lambda_7b9d454d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSQuestInstanceText_lambda_7b9d454d_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSQuestInstanceText_lambda_7b9d454d_helper_func_cdecl

// @f4 0x140575700
namespace ns_BGSQuestInstanceText_lambda_72cb55ef_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSQuestInstanceText_lambda_72cb55ef_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSQuestInstanceText_lambda_72cb55ef_operator_call

// @f4 0x140575750
namespace ns_BGSQuestInstanceText_lambda_72cb55ef_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSQuestInstanceText_lambda_72cb55ef_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSQuestInstanceText_lambda_72cb55ef_helper_func_cdecl

// @f4 0x140575810
namespace ns_BSTArray_ForEach_BGSBaseAlias_QuestInstanceDataCollectFunc {
struct Item;
struct Context;

uint32_t QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_BGSBaseAlias_QuestInstanceDataCollectFunc(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSBaseAlias_QuestInstanceDataCollectFunc

// @f4 0x140575880
namespace ns_BSTArray_ForEach_TESGlobal {
struct Item;
struct Context;

uint32_t QuestInstanceDataCollectFunc_operator_call_TESGlobal(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_TESGlobal(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = QuestInstanceDataCollectFunc_operator_call_TESGlobal(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_TESGlobal

// @f4 0x1405758f0
namespace ns_BSTArray_ForEach_StringData {
struct Pair
{
    uint32_t key;               // 0x00
    uint32_t value;             // 0x04
};

struct PairList
{
    Pair* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Pair* begin() { return size == 0 ? 0 : data; }
    Pair* end() { return size == 0 ? 0 : data + size; }
};

struct Request
{
    uint32_t key;               // 0x00
    char pad04[4];
    void* result;               // 0x08

    int Visit(const Pair* pair);
};

void* TESForm_GetFormByNumericID(uint32_t value) throw();

inline int Request::Visit(const Pair* pair)
{
    int status = 1;
    if (pair->key == key)
    {
        result = TESForm_GetFormByNumericID(pair->value);
        status = 0;
    }
    return status;
}

int BSTArray_ForEach_StringData(PairList* list, Request* request)
{
    Pair* it = list->begin();
    int result = 1;
    Pair* last = list->end();
    for (; it != last; ++it)
    {
        result = request->Visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_StringData

// @f4 0x140575ae0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESGlobal_BGSQuestInstanceText {
class TESGlobal : public TESForm
{
};

struct ScriptReader;

bool BGSLoadGameBuffer_LoadFormID(ScriptReader* a_reader, unsigned int* a_formID);
TESForm* TESForm_GetFormByNumericID(unsigned int a_formID);

// Reads a form ID and looks the form up as a global variable; returns whether the read succeeded.
bool BGSLoadGameBuffer_LoadFormID_TESGlobal_BGSQuestInstanceText(ScriptReader* a_reader, TESGlobal** a_global)
{
	unsigned int formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_reader, &formID);
	*a_global = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESGlobal_BGSQuestInstanceText

// @f4 0x140575b40
namespace ns_ReplaceTagsWithText_InstanceDataParserFunc {
// ReplaceTagsWithText<InstanceDataParserFunc> (src: PC_PDB_2019 0x140575b40): copies the text into a scrap buffer, then rebuilds
// it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member capitalizes
// the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as it is.
// The body is the one of its sibling instance ReplaceTagsWithText<EffectItemReplaceTagsFunc> (0x14006da50).
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=, InstanceDataParserFunc::operator())
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      the parameter names)

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

template <class, int> class DynamicMemoryManagementPol;
template <class, int, template <class, int> class> class BSStringT;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x140576270 (its operator(), defined in the game's BGSQuestInstanceText.cpp)
struct InstanceDataParserFunc
{
    const char* operator()(const char* apTag, const char* apMember, const char* apLabel);
};

template <class ReplaceFunc>
void ReplaceTagsWithText(BSString& aInOutText, ReplaceFunc& arReplaceFunc);

template <>
void ReplaceTagsWithText<InstanceDataParserFunc>(BSString& aInOutText, InstanceDataParserFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace ns_ReplaceTagsWithText_InstanceDataParserFunc

// @f4 0x140575e70
namespace ns_BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_ctor

// @f4 0x140575e90
namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_ctor

// @f4 0x140575f30
namespace ns_InstanceDataParserFunc_ctor {
uint64_t TESQuest_GetInstanceData_2(uint64_t, uint64_t);

int64_t * InstanceDataParserFunc_ctor(int64_t *argument1,int64_t argument2,uint32_t argument3)

{

  int64_t value1;

  *argument1 = argument2;

  argument1[1] = 0;

  argument1[2] = 0;

  *(uint32_t *)(argument1 + 3) = 0;

  if (*argument1 != 0) {

    value1 = TESQuest_GetInstanceData_2((uint64_t)(*argument1),(uint64_t)(argument3));

    argument1[1] = value1;

  }

  return argument1;

}
}   // namespace ns_InstanceDataParserFunc_ctor

// @f4 0x140575fe0
namespace ns_BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_dtor {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestInstanceText_GlobalValueDataArray::BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_dtor

// @f4 0x140576020
namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_dtor {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestInstanceText_StringDataArray::BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_dtor

// @f4 0x1405760d0
namespace ns_InstanceDataParserFunc_dtor {
struct InstanceDataParserFunc_dtor_Object {
    uint8_t base[0x10];
    void* buffer;
};

void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Frees the object's buffer through the pool allocator and clears the pointer.
void InstanceDataParserFunc_dtor(InstanceDataParserFunc_dtor_Object* object)
{
    void* buffer = object->buffer;
    if (buffer) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, 0);
        object->buffer = 0;
    }
}
}   // namespace ns_InstanceDataParserFunc_dtor

// @f4 0x140576270
namespace ns_InstanceDataParserFunc_operator_call {
struct Identifier {
    void* data;
};

extern "C" void* AliasTag;
extern "C" void* GlobalTag;
extern "C" void* RelationshipTag;
extern "C" void* sInvalidTagString_uValue_str;

void BSFixedString_ctor_char(Identifier* self, const char* text);
void BSFixedString_dtor(Identifier* self);
void* InstanceDataParserFunc_GetAliasText(void* context, void* arg3, void* arg4);
void* InstanceDataParserFunc_GetGlobalText(void* context, void* arg3, void* arg4);
void* InstanceDataParserFunc_GetRelationshipText(void* context, void* arg3, void* arg4);

void* InstanceDataParserFunc_operator_call(void* context, const char* name, void* arg3, void* arg4)
{
    void* result = 0;
    if (name != 0 && arg4 != 0) {
        Identifier identifier;
        BSFixedString_ctor_char(&identifier, name);
        void* key = identifier.data;
        void* handler;
        bool found = true;
        if (key == AliasTag)
            handler = InstanceDataParserFunc_GetAliasText(context, arg3, arg4);
        else if (key == GlobalTag)
            handler = InstanceDataParserFunc_GetGlobalText(context, arg3, arg4);
        else if (key == RelationshipTag && arg3 != 0)
            handler = InstanceDataParserFunc_GetRelationshipText(context, arg3, arg4);
        else
            found = false;
        if (found)
            result = handler == 0 ? sInvalidTagString_uValue_str : handler;
        BSFixedString_dtor(&identifier);
    }
    return result;
}
}   // namespace ns_InstanceDataParserFunc_operator_call

// @f4 0x1405764c0
namespace ns_QuestInstanceTextFindFunc_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);

uint32_t QuestInstanceTextFindFunc_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        const uint64_t callResult1 = TESForm_GetFormByNumericID(value3);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return 0;
    }
    return 1;
}
}   // namespace ns_QuestInstanceTextFindFunc_operator_call

// @f4 0x140576560
namespace ns_BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_GlobalValueData_BSTArrayHeapAllocator_Add

// @f4 0x1405765d0
namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_Add

// @f4 0x140576630
namespace ns_BSTArray_AddUninitialized_GlobalValueData {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQuestInstanceText_GlobalValueDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSQuestInstanceText::GlobalValueData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_GlobalValueData

// @f4 0x140576670
namespace ns_BSTArray_AddUninitialized_StringData {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQuestInstanceText_StringDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BGSQuestInstanceText::StringData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_StringData

// @f4 0x1405766b0
namespace ns_BSTArray_Clear_BGSQuestInstanceText {
struct BGSQuestInstanceText_GlobalValueData;  // BGSQuestInstanceText::GlobalValueData

// BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_GlobalValueDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestInstanceText_GlobalValueDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSQuestInstanceText

// @f4 0x1405766e0
namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_Clear {
struct BGSQuestInstanceText_StringData;  // BGSQuestInstanceText::StringData

// BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator>
struct BGSQuestInstanceText_StringDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestInstanceText_StringDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_Clear

// @f4 0x140576c80
namespace ns_BGSRefAlias_IsRefAlias_BGSQuestInstanceText {
struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

class NiObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual const NiRTTI* GetRTTI() const;
};

extern NiRTTI BGSRefAlias_Type;
extern NiRTTI BGSRefAlias_CollType;

// Returns the object when its exact runtime type is one of two classes, else null.
NiObject* BGSRefAlias_IsRefAlias(NiObject* object)
{
    NiObject* result = 0;
    if (object)
    {
        if (object->GetRTTI()->name == BGSRefAlias_Type.name || object->GetRTTI()->name == BGSRefAlias_CollType.name)
            result = object;
    }
    return result;
}
}   // namespace ns_BGSRefAlias_IsRefAlias_BGSQuestInstanceText

// @f4 0x140576cd0
namespace ns_BGSRefAlias_IsRefAlias_BGSQuestInstanceText_2 {
// src: PC_PDB_2019 0x140576cd0

// An interned string: the pointer alone identifies the text, so two fixed strings
// are equal when they name the same pooled text.
class BSFixedString
{
public:
    const char* data;

    bool operator==(const BSFixedString& arRhs) const { return data == arRhs.data; }
};

class TESQuest;

// The alias type names, shared by every alias of that kind.
extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void InitItem(TESQuest* apOwningQuest);
    virtual void Unk02();
    virtual const BSFixedString& QType() const;

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    unsigned int uiAliasID;       // 0x18
    unsigned int uiFlags;         // 0x1c
    unsigned short eFillType;     // 0x20
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    static BGSRefAlias const* IsRefAlias(BGSBaseAlias const* apBase);
};

BGSRefAlias const* BGSRefAlias::IsRefAlias(BGSBaseAlias const* apBase)
{
    BGSRefAlias const* pResult = NULL;
    if (apBase != NULL)
    {
        if (apBase->QType() == BGSRefAlias_Type || apBase->QType() == BGSRefAlias_CollType)
            pResult = (BGSRefAlias const*)apBase;
    }
    return pResult;
}
}   // namespace ns_BGSRefAlias_IsRefAlias_BGSQuestInstanceText_2

// @f4 0x140576d40
namespace ns_BSTArray_SetSize_BGSQuestInstanceText {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BGSKeyword;

class BGSLocation {
public:
	// One keyword attached to a location and its value: 16 bytes, a keyword pointer then a float
	// (layout inferred from the element size and the default constructor this function inlines;
	// field names and the float type are not PDB facts).
	struct KEYWORD_DATA {
		KEYWORD_DATA() : pKeyword(NULL), fData(0.0f) {}

		BGSKeyword* pKeyword;
		float fData;
	};
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140576d40
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	// Default-constructs aiCount elements in place, starting at aiStartIndex.
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			new (pItem) T();
		}
	}

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* pItem = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++pItem) {
			pItem->~T();
		}
	}
};

typedef BSTArray<BGSLocation::KEYWORD_DATA, BSTArrayHeapAllocator> KeywordDataArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x140576d40
template <>
bool KeywordDataArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		if (data) {
			DestructItems(0, size);
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BGSLocation::KEYWORD_DATA));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BGSLocation::KEYWORD_DATA));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace ns_BSTArray_SetSize_BGSQuestInstanceText

// @f4 0x140576e30
namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_SetSize {
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_StringData_BSTArrayHeapAllocator_SetSize

// @f4 0x1429d4200
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestInstanceText {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestInstanceText();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestInstanceText() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestInstanceText);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestInstanceText

// @f4 0x1429d4230
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSQuestInstanceText {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSQuestInstanceText(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSQuestInstanceText

// @f4 0x1429d4240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestInstanceText {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestInstanceText;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestInstanceText(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestInstanceText);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestInstanceText

// @f4 0x1429d4250
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestInstanceText {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestInstanceText;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestInstanceText(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestInstanceText);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestInstanceText

// @f4 0x1429d4260
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSQuestInstanceText {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSQuestInstanceText;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSQuestInstanceText(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSQuestInstanceText);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSQuestInstanceText

// @f4 0x1429d4270
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestInstanceText {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestInstanceText;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestInstanceText(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestInstanceText);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestInstanceText

// @f4 0x1429d4280
namespace ns_init_AliasTag {
class BSFixedString;

extern BSFixedString AliasTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_AliasTag();
extern int atexit_atonexit(void (*cleanup)());

void init_AliasTag()
{
    BSFixedString_ctor_char(&AliasTag, "Alias");
    atexit_atonexit(atexit_AliasTag);
}
}   // namespace ns_init_AliasTag

// @f4 0x1429d42b0
namespace ns_init_CurrentNameSubTag {
class BSFixedString;

extern BSFixedString CurrentNameSubTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_CurrentNameSubTag();
extern int atexit_atonexit(void (*cleanup)());

void init_CurrentNameSubTag()
{
    BSFixedString_ctor_char(&CurrentNameSubTag, "CurrentName");
    atexit_atonexit(atexit_CurrentNameSubTag);
}
}   // namespace ns_init_CurrentNameSubTag

// @f4 0x1429d42e0
namespace ns_init_DEG_15_BGSQuestInstanceText {
extern float DEG_1_BGSQuestInstanceText;
extern float real_41700000;
extern float DEG_15_BGSQuestInstanceText;

void init_DEG_15_BGSQuestInstanceText()
{
	DEG_15_BGSQuestInstanceText = real_41700000 * DEG_1_BGSQuestInstanceText;
}
}   // namespace ns_init_DEG_15_BGSQuestInstanceText

// @f4 0x1429d4300
namespace ns_init_DEG_1_BGSQuestInstanceText {
extern float DEG_TO_RAD_BGSQuestInstanceText;
extern float DEG_1_BGSQuestInstanceText;

void init_DEG_1_BGSQuestInstanceText()
{
    DEG_1_BGSQuestInstanceText = DEG_TO_RAD_BGSQuestInstanceText;
}
}   // namespace ns_init_DEG_1_BGSQuestInstanceText

// @f4 0x1429d4320
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSQuestInstanceText {
extern unsigned char EmptyIdentifierSC_BGSQuestInstanceText[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSQuestInstanceText()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSQuestInstanceText, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSQuestInstanceText

// @f4 0x1429d4330
namespace ns_init_GlobalTag {
class BSFixedString;

extern BSFixedString GlobalTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_GlobalTag();
extern int atexit_atonexit(void (*cleanup)());

void init_GlobalTag()
{
    BSFixedString_ctor_char(&GlobalTag, "Global");
    atexit_atonexit(atexit_GlobalTag);
}
}   // namespace ns_init_GlobalTag

// @f4 0x1429d4360
namespace ns_init_PlayerLabel {
extern const char* PlayerLabel;

void BSFixedString_ctor_char(const char** storage, const char* text);
void atexit_PlayerLabel();
int atexit_atonexit(void (*cleanup)());

int init_PlayerLabel()
{
    BSFixedString_ctor_char(&PlayerLabel, "Player");
    return atexit_atonexit(atexit_PlayerLabel);
}
}   // namespace ns_init_PlayerLabel

// @f4 0x1429d4390
namespace ns_init_RelationshipTag {
class BSFixedString;

extern BSFixedString RelationshipTag;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_RelationshipTag();
extern int atexit_atonexit(void (*cleanup)());

void init_RelationshipTag()
{
    BSFixedString_ctor_char(&RelationshipTag, "Relationship");
    atexit_atonexit(atexit_RelationshipTag);
}
}   // namespace ns_init_RelationshipTag

// @f4 0x1429d43c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSQuestInstanceText {
extern float fHk2BSScaleSC_BGSQuestInstanceText;
extern float fBS2HkScaleSC_BGSQuestInstanceText;

float init_bhkConvert_fBS2HkScaleSC_BGSQuestInstanceText()
{
    fBS2HkScaleSC_BGSQuestInstanceText = 1.0f / fHk2BSScaleSC_BGSQuestInstanceText;
    return 1.0f / fHk2BSScaleSC_BGSQuestInstanceText;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSQuestInstanceText

// @f4 0x1429d43e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSQuestInstanceText {
extern float DEG_15_BGSQuestInstanceText;
extern float fMaxAngleToConsiderForwardC_BGSQuestInstanceText;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSQuestInstanceText()
{
    fMaxAngleToConsiderForwardC_BGSQuestInstanceText = DEG_15_BGSQuestInstanceText;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSQuestInstanceText

// @f4 0x1429d4400
namespace ns_init_Movement_Constants_fSmallAngleS_BGSQuestInstanceText {
extern float DEG_1_BGSQuestInstanceText;
extern float fSmallAngleS_BGSQuestInstanceText;

void init_Movement_Constants_fSmallAngleS_BGSQuestInstanceText()
{
    fSmallAngleS_BGSQuestInstanceText = DEG_1_BGSQuestInstanceText;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSQuestInstanceText

// @f4 0x1429d4420
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSQuestInstanceText {
extern float DEG_1_BGSQuestInstanceText;
extern float fSmallAngleSpeedS_BGSQuestInstanceText;

void init_Movement_Constants_fSmallAngleSpeedS_BGSQuestInstanceText()
{
    fSmallAngleSpeedS_BGSQuestInstanceText = DEG_1_BGSQuestInstanceText;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSQuestInstanceText

// @f4 0x1429d4440
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSQuestInstanceText {
extern float fBS2HkScaleSC_BGSQuestInstanceText;
extern float vBS2HkScaleSC_BGSQuestInstanceText;
extern float vBS2HkScaleSC_m128_f32_1_BGSQuestInstanceText;
extern float vBS2HkScaleSC_m128_f32_2_BGSQuestInstanceText;

void init_bhkConvert_vBS2HkScaleSC_BGSQuestInstanceText()
{
	vBS2HkScaleSC_BGSQuestInstanceText = fBS2HkScaleSC_BGSQuestInstanceText;
	vBS2HkScaleSC_m128_f32_1_BGSQuestInstanceText = fBS2HkScaleSC_BGSQuestInstanceText;
	vBS2HkScaleSC_m128_f32_2_BGSQuestInstanceText = fBS2HkScaleSC_BGSQuestInstanceText;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSQuestInstanceText

// @f4 0x1429d4470
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSQuestInstanceText {
extern float fHk2BSScaleSC_BGSQuestInstanceText;
extern float vHk2BSScaleSC_BGSQuestInstanceText;
extern float vHk2BSScaleSC_m128_f32_1_BGSQuestInstanceText;
extern float vHk2BSScaleSC_m128_f32_2_BGSQuestInstanceText;

void init_bhkConvert_vHk2BSScaleSC_BGSQuestInstanceText()
{
	vHk2BSScaleSC_BGSQuestInstanceText = fHk2BSScaleSC_BGSQuestInstanceText;
	vHk2BSScaleSC_m128_f32_1_BGSQuestInstanceText = fHk2BSScaleSC_BGSQuestInstanceText;
	vHk2BSScaleSC_m128_f32_2_BGSQuestInstanceText = fHk2BSScaleSC_BGSQuestInstanceText;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSQuestInstanceText

// @f4 0x142b6d7b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestInstanceText {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestInstanceText

// @f4 0x142b6d810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestInstanceText {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestInstanceText()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestInstanceText

// @f4 0x142b6d820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestInstanceText {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestInstanceText()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestInstanceText

// @f4 0x142b6d830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSQuestInstanceText {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSQuestInstanceText()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSQuestInstanceText

// @f4 0x142b6d840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestInstanceText {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestInstanceText()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestInstanceText

// @f4 0x142b6d850
namespace ns_atexit_AliasTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AliasTag;
void BSFixedString_dtor(void *object);

void atexit_AliasTag() { BSFixedString_dtor(&AliasTag); }
}   // namespace ns_atexit_AliasTag

// @f4 0x142b6d860
namespace ns_atexit_CurrentNameSubTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CurrentNameSubTag;
void BSFixedString_dtor(void *object);

void atexit_CurrentNameSubTag() { BSFixedString_dtor(&CurrentNameSubTag); }
}   // namespace ns_atexit_CurrentNameSubTag

// @f4 0x142b6d870
namespace ns_atexit_GlobalTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GlobalTag;
void BSFixedString_dtor(void *object);

void atexit_GlobalTag() { BSFixedString_dtor(&GlobalTag); }
}   // namespace ns_atexit_GlobalTag

// @f4 0x142b6d880
namespace ns_atexit_PlayerLabel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerLabel;
void BSFixedString_dtor(void *object);

void atexit_PlayerLabel() { BSFixedString_dtor(&PlayerLabel); }
}   // namespace ns_atexit_PlayerLabel

// @f4 0x142b6d890
namespace ns_atexit_RelationshipTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RelationshipTag;
void BSFixedString_dtor(void *object);

void atexit_RelationshipTag() { BSFixedString_dtor(&RelationshipTag); }
}   // namespace ns_atexit_RelationshipTag
