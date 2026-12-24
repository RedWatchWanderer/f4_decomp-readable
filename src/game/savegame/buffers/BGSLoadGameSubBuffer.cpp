// Functions of game/savegame/buffers/BGSLoadGameSubBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d071c0
namespace ns_BGSLoadGameSubBuffer_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSLoadGameSubBuffer_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_3917b636_operator_call

// @f4 0x140d07210
namespace ns_BGSLoadGameSubBuffer_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSLoadGameSubBuffer_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_4b841932_operator_call

// @f4 0x140d07260
namespace ns_BGSLoadGameSubBuffer_ctor {
extern "C" {
void BGSLoadGameSubBuffer_CopyBuffer(void* self);
}

// BGSLoadGameSubBuffer_ctor: clear the head pointer and initialize the object.
void* BGSLoadGameSubBuffer_ctor(void* self)
{
    *(void**)self = nullptr;
    BGSLoadGameSubBuffer_CopyBuffer(self);
    return self;
}
}   // namespace ns_BGSLoadGameSubBuffer_ctor

// @f4 0x140d07290
namespace ns_BGSLoadGameSubBuffer_LoadAnimation {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSLoadFormData_ctor(void* self);
extern "C" void BGSLoadGameSubBuffer_CreateLoadFormData(void* self, void* buf, void* arg);
extern "C" void TESObjectREFR_LoadAnimation(void* self, void* buf);
extern "C" void SaveGameWarning_char(const char* fmt, const char* name, uint32_t id);
extern "C" void BGSLoadGameBuffer_dtor(void* self);
extern "C" uint8_t BGSLoadFormBuffer_vftable[];
extern "C" const char str_Form_s_08X_with_queued_havok_data_is_not[];

struct BGSLoadFormBuffer {
    void* vtable;
    uint8_t unk08[0x48];
};

struct Arg {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" void BGSLoadGameSubBuffer_LoadAnimation(void* self, Arg* arg)
{
    BGSLoadFormBuffer buf;
    BGSLoadGameBuffer_ctor(&buf);
    BGSLoadFormData_ctor(reinterpret_cast<uint8_t*>(&buf) + 0x28);
    buf.vtable = BGSLoadFormBuffer_vftable;
    BGSLoadGameSubBuffer_CreateLoadFormData(self, &buf, arg);
    void** vtbl = *reinterpret_cast<void***>(arg);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x33])(arg);
    if (r != nullptr) {
        TESObjectREFR_LoadAnimation(r, &buf);
    } else {
        void** vtbl2 = *reinterpret_cast<void***>(arg);
        uint32_t id = arg->unk14;
        const char* name = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(arg);
        SaveGameWarning_char(str_Form_s_08X_with_queued_havok_data_is_not, name, id);
    }
    BGSLoadGameBuffer_dtor(&buf);
}
}   // namespace ns_BGSLoadGameSubBuffer_LoadAnimation

// @f4 0x140d07420
namespace ns_BGSLoadGameSubBuffer_LoadHavokData {
extern uint8_t BGSLoadFormBuffer_vftable;
extern const char str_Form_s_08X_with_queued_havok_data_is_not;

struct FlagObject
{
    uint8_t unk00[0x20];
    uint8_t flag;
};

struct ExtraList;

struct RefObject
{
    uint8_t unk00[0xf0];
    FlagObject* flags;
    uint8_t unkf8[8];
    ExtraList* extraData;
};

struct FormObject;

struct FormVTable
{
    void* unk00[51];
    RefObject* (*unk198)(FormObject* form);
    void* unk1a0[6];
    const char* (*unk1d0)(FormObject* form);
};

struct FormObject
{
    FormVTable* vptr;
    uint8_t unk08[0xc];
    uint32_t formId;
};

struct SubBuffer
{
    uint64_t unk00;
};

struct FormData
{
    uint8_t unk00[0x28];
};

struct Object
{
    void* vptr;
    uint8_t unk08[0x20];
    FormData data;
};

extern "C" {
void BGSLoadGameBuffer_ctor(void* obj);
void BGSLoadFormData_ctor(void* obj);
void BGSLoadGameBuffer_dtor(void* obj);
void BGSLoadGameSubBuffer_CreateLoadFormData(SubBuffer* self, Object* lfb, FormObject* apForm);
void TESObjectREFR_LoadHavokData(RefObject* ref, Object* lfb);
void ExtraDataList_SetSavedHavokData(ExtraList* extraData, const SubBuffer* buffer);
void SaveGameWarning_char(const char* format, ...);
}

static inline bool FlagsEnabled(FlagObject* flags)
{
    if (!flags)
        return false;
    uint8_t mask = flags->flag & 1;
    return mask != 0;
}

// src: PC_PDB_2019 0x140d07420
void BGSLoadGameSubBuffer_LoadHavokData(SubBuffer* self, FormObject* apForm)
{
    Object lfb;
    BGSLoadGameBuffer_ctor(&lfb);
    BGSLoadFormData_ctor(&lfb.data);
    lfb.vptr = &BGSLoadFormBuffer_vftable;

    BGSLoadGameSubBuffer_CreateLoadFormData(self, &lfb, apForm);

    RefObject* ref = apForm->vptr->unk198(apForm);
    if (ref)
    {
        if (FlagsEnabled(ref->flags))
            TESObjectREFR_LoadHavokData(ref, &lfb);
        else
            ExtraDataList_SetSavedHavokData(ref->extraData, self);
    }
    else
    {
        uint32_t formId = apForm->formId;
        const char* name = apForm->vptr->unk1d0(apForm);
        SaveGameWarning_char(&str_Form_s_08X_with_queued_havok_data_is_not, name, formId);
    }

    BGSLoadGameBuffer_dtor(&lfb);
}
}   // namespace ns_BGSLoadGameSubBuffer_LoadHavokData

// @f4 0x140d074f0
namespace ns_BGSLoadGameSubBuffer_SaveAnimation {
// src: RTTI (vtable ??_7BGSSaveGameBuffer@@6B@)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    char state[0x20];
    void* form;
};

struct Target { };

struct Form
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
    virtual Target* GetTarget();
    virtual void w52();
    virtual void w53();
    virtual void w54();
    virtual void w55();
    virtual void w56();
    virtual void w57();
    virtual const char* GetName();
    char pad[0x14 - 8];
    uint32_t formID;
    char pad18[2];
    uint8_t flag;
};

struct Saver
{
    void BGSLoadGameSubBuffer_SaveAnimation(Form* form);
};

void BGSSaveFormBuffer_ctor(void* buffer);
void BGSSaveFormBuffer_SetHeader(void* buffer, uint32_t id, uint32_t mask, uint32_t flag, bool extra);
void TESObjectREFR_SaveAnimation(void* target, void* buffer);
void BGSLoadGameSubBuffer_CopyBuffer(void* self, void* buffer);
bool BGSSaveLoadManager_GetMinorVersion(void* mgr);
void SaveGameWarning_char(void* log, const char* name, uint32_t id);
extern void* pSaveLoadManager;
extern char str_Form_s_08X_passed_to_BGSLoadGameSubBuffe;

void Saver::BGSLoadGameSubBuffer_SaveAnimation(Form* form)
{
    Target* target = form->GetTarget();
    if (target)
    {
        char storage[0x30];
        BGSSaveGameBuffer* buffer = (BGSSaveGameBuffer*)storage;
        BGSSaveFormBuffer_ctor(buffer);
        uint8_t flag = form->flag;
        uint32_t id = form->formID;
        bool extra = BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
        BGSSaveFormBuffer_SetHeader(buffer, id, 0x10000000, flag, extra);
        buffer->form = form;
        TESObjectREFR_SaveAnimation(target, buffer);
        BGSLoadGameSubBuffer_CopyBuffer(this, buffer);
        buffer->BGSSaveGameBuffer::~BGSSaveGameBuffer();
    }
    else
    {
        uint32_t id = form->formID;
        SaveGameWarning_char(&str_Form_s_08X_passed_to_BGSLoadGameSubBuffe, form->GetName(), id);
    }
}
}   // namespace ns_BGSLoadGameSubBuffer_SaveAnimation

// @f4 0x140d075d0
namespace ns_BGSLoadGameSubBuffer_SaveHavokData {
typedef __int64 (*Callback)(__int64);
extern unsigned char str_Form_s_08X_passed_to_BGSLoadGameSubBuffe_2[];
extern unsigned char pSaveLoadManager[];
void TESObjectREFR_SaveHavokData(__int64, __int64);
void SaveGameWarning_char(__int64, __int64, int);
unsigned char BGSSaveLoadManager_GetMinorVersion(__int64);
void BGSLoadGameSubBuffer_CopyBuffer(__int64, __int64);
void BGSSaveFormBuffer_ctor(__int64);
void BGSSaveFormBuffer_SetHeader(__int64, int, int, int, unsigned char);
void BGSSaveGameBuffer_dtor(__int64);

void BGSLoadGameSubBuffer_SaveHavokData(__int64 value, __int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
    } locals;
    __int64 value3;
    unsigned int value4;
    unsigned int value5;
    __int64 value6;
    __int64 ptr;
    unsigned int value7;
    __int64 value2 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x198))(obj);
    if (value2 != 0) {
        BGSSaveFormBuffer_ctor((__int64)&locals);
        value3 = *(__int64*)pSaveLoadManager;
        value4 = *(unsigned char*)((char*)obj + 0x1a);
        value5 = *(int*)((char*)obj + 0x14);
        BGSSaveFormBuffer_SetHeader((__int64)&locals, value5, 4, value4, BGSSaveLoadManager_GetMinorVersion(value3));
        value6 = (__int64)&locals;
        locals.sixth = obj;
        TESObjectREFR_SaveHavokData(value2, value6);
        BGSLoadGameSubBuffer_CopyBuffer(value, (__int64)&locals);
        BGSSaveGameBuffer_dtor((__int64)&locals);
    } else {
        ptr = *(__int64*)obj;
        value7 = *(int*)((char*)obj + 0x14);
        SaveGameWarning_char((__int64)str_Form_s_08X_passed_to_BGSLoadGameSubBuffe_2, ((Callback)*(__int64*)((char*)ptr + 0x1d0))(obj), value7);
    }
}
}   // namespace ns_BGSLoadGameSubBuffer_SaveHavokData

// @f4 0x140d076b0
namespace ns_BGSLoadGameSubBuffer_SaveGame {
struct ByteBufferWriter {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

uint32_t LoadVariableSizedValueFromBuffer(const char* data, uint32_t* outLength);
void BGSSaveGameBuffer_ExpandBuffer(ByteBufferWriter* buffer, uint32_t newSize);
void BGSSaveGameBuffer_SaveVariableSizedValue(ByteBufferWriter* buffer, uint32_t length);
void BGSSaveGameBuffer_SaveDataToBuffer(ByteBufferWriter* buffer, const char* data, uint32_t length, uint32_t position, uint8_t flag);

void BGSLoadGameSubBuffer_SaveGame(ByteBufferWriter** source, ByteBufferWriter* buffer)
{
    const char* data = (const char*)*source;
    uint32_t length = 0;
    const char* payload = data + 1;
    uint32_t consumed = LoadVariableSizedValueFromBuffer(payload, &length);
    uint8_t tag = (uint8_t)data[0];
    payload += consumed;

    uint32_t newPosition = buffer->position + 1;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    buffer->data[buffer->position] = tag;
    buffer->position = newPosition;

    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, length);

    uint32_t position = buffer->position;
    uint32_t len = length;
    BGSSaveGameBuffer_SaveDataToBuffer(buffer, payload, len, position, 1);
}
}   // namespace ns_BGSLoadGameSubBuffer_SaveGame

// @f4 0x140d07750
namespace ns_BGSLoadGameSubBuffer_LoadGame {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);
extern "C" uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* self);
extern "C" int GetVariableSizedValueSize(uint32_t value);
extern "C" void BGSSaveLoadBuffer_AllocateBuffer(void* self, uint32_t count);
extern "C" void SaveVariableSizedValueToBuffer(void* dst, uint32_t value);
extern "C" void* memcpy_2(void* dst, const void* src, size_t count);

struct Cls {
    uint8_t unk00[8];
    uint8_t* data;
    uint8_t unk10[0x14];
    uint32_t unk24;
};

extern "C" void BGSLoadGameSubBuffer_LoadGame(void** out, Cls* self)
{
    uint8_t tag;
    BGSLoadGameBuffer_LoadDataEndian(self, &tag, 1, 1);
    uint32_t len = BGSLoadGameBuffer_LoadVariableSizedValue(self);
    if (len != 0) {
        uint32_t sz = static_cast<uint32_t>(GetVariableSizedValueSize(len));
        BGSSaveLoadBuffer_AllocateBuffer(out, len + 1 + sz);
        uint8_t* dst = static_cast<uint8_t*>(*out);
        *dst = tag;
        ++dst;
        SaveVariableSizedValueToBuffer(dst, len);
        memcpy_2(dst + sz, self->data + self->unk24, len);
        self->unk24 += len;
    }
}
}   // namespace ns_BGSLoadGameSubBuffer_LoadGame

// @f4 0x140d07960
namespace ns_BGSLoadGameSubBuffer_CopyBuffer {
extern __declspec(thread) uint32_t etMemContextS;

int GetPackedUIntSize(unsigned int value);

struct Buffer_BGSLoadGameSubBuffer_CopyBuffer {
    uint8_t* data;
};

struct Blob_BGSLoadGameSubBuffer_CopyBuffer {
    void* unk00;
    void* bytes;
    uint32_t unk10;
    uint32_t size;
    void* unk18;
    uint8_t type;
};

struct ContextSave {
    explicit ContextSave(uint32_t value) : old(etMemContextS) { etMemContextS = value; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

void BGSSaveLoadBuffer_AllocateBuffer(Buffer_BGSLoadGameSubBuffer_CopyBuffer* buffer, uint32_t size);
void SaveVariableSizedValueToBuffer(uint8_t* dest, uint32_t value);

void BGSLoadGameSubBuffer_CopyBuffer(Buffer_BGSLoadGameSubBuffer_CopyBuffer* buffer, Blob_BGSLoadGameSubBuffer_CopyBuffer* blob) {
    ContextSave context(0x58);
    uint32_t size = blob->size;
    if (size) {
        uint32_t packed = GetPackedUIntSize(size);
        BGSSaveLoadBuffer_AllocateBuffer(buffer, size + 1 + packed);
        uint8_t* p = buffer->data;
        *p = blob->type;
        ++p;
        SaveVariableSizedValueToBuffer(p, size);
        memcpy(p + packed, blob->bytes, size);
    }
    context.Restore();
}
}   // namespace ns_BGSLoadGameSubBuffer_CopyBuffer

// @f4 0x140d07a10
namespace ns_BGSSaveLoadQueuedSubBufferMap_ctor {
// src: PC_PDB_2019 0x140d07a10 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer[];

struct BSTHashMap_TESForm_BGSLoadGameSubBuffer_BSTDefau_85e4
{
    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
    uint8_t pad30[0xc];
    uint32_t unk3C;   // 3C
    uint32_t unk40;   // 40
    uint32_t unk44;   // 44
    void* unk48;   // 48
    uint8_t pad50[0x8];
    uint64_t unk58;   // 58
    uint8_t pad60[0xc];
    uint32_t unk6C;   // 6C
    uint32_t unk70;   // 70
    uint32_t unk74;   // 74
    void* unk78;   // 78
    uint8_t pad80[0x8];
    uint64_t unk88;   // 88
};

class BGSSaveLoadQueuedSubBufferMap
{
public:
    BGSSaveLoadQueuedSubBufferMap();

    BSTHashMap_TESForm_BGSLoadGameSubBuffer_BSTDefau_85e4 QueuedSubBuffers;   // 00 BSTHashMap<TESForm *,BGSLoadGameSubBuffer,BSTDefaultScatterTable>[144B]
};

BGSSaveLoadQueuedSubBufferMap::BGSSaveLoadQueuedSubBufferMap()
{
    QueuedSubBuffers.unk0C = 0;
    QueuedSubBuffers.unk10 = 0;
    QueuedSubBuffers.unk14 = 0;
    QueuedSubBuffers.unk18 = (void*)BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;
    QueuedSubBuffers.unk28 = 0;
    QueuedSubBuffers.unk3C = 0;
    QueuedSubBuffers.unk40 = 0;
    (&QueuedSubBuffers.unk44)[0] = 0;
    QueuedSubBuffers.unk48 = (void*)BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;
    QueuedSubBuffers.unk58 = 0;
    QueuedSubBuffers.unk6C = 0;
    QueuedSubBuffers.unk70 = 0;
    QueuedSubBuffers.unk74 = 0;
    (&QueuedSubBuffers.unk78)[0] = (void*)BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;
    QueuedSubBuffers.unk88 = 0;
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_ctor

// @f4 0x140d07a60
namespace ns_BGSSaveLoadQueuedSubBufferMap_dtor {
class MemoryManager;
void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self);
class MemoryManager {
    friend void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTScatterTableBase_dtor_BGSLoadGameSubBuffer(uint8_t *);

void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *v2;
    int64_t v3;
    int v4;
    int64_t *v5;

    v2 = self + 0x14;
    v3 = 3;
    do {
        if (*(int64_t *)(v2 + 0x14) != 0) {
            v4 = *(int *)(v2 + -8);
            if (v4 != 0) {
                v5 = (int64_t *)(*(int64_t *)(v2 + 0x14) + 0x10);
                do {
                    v4 = v4 + -1;
                    if (*v5 != 0) {
                        w_v1.v = (uint8_t *)v5[-1];
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                        }
                        ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(w_v1.v), false);
                        *v5 = 0;
                    }
                    v5 = v5 + 3;
                } while (v4 != 0);
            }
        }
        else {
            *(uint32_t *)(v2 + -8) = 0;
        }
        *(uint32_t *)(v2 + -4) = *(uint32_t *)(v2 + -8);
        *(uint32_t *)v2 = *(uint32_t *)(v2 + -8);
        v3 = v3 + -1;
        v2 = v2 + 0x30;
    } while (v3 != 0);
    v4 = 2;
    v2 = self + 0x98;
    do {
        v2 = v2 + -0x30;
        BSTScatterTableBase_dtor_BGSLoadGameSubBuffer ((uint8_t *)v2);
        v4 = v4 + -1;
    } while (v4 >= 0);
    return;
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_dtor

// @f4 0x140d07cf0
namespace ns_BGSSaveLoadQueuedSubBufferMap_LoadAllQueuedSubBuffers {
void BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(void*, int);

void BGSSaveLoadQueuedSubBufferMap_LoadAllQueuedSubBuffers(void* apArg1)
{
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(apArg1, 0);
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(apArg1, 1);
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(apArg1, 2);
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_LoadAllQueuedSubBuffers

// @f4 0x140d07d30
namespace ns_BGSSaveLoadQueuedSubBufferMap_ClearQueuedSubBuffer {
class TESForm;

namespace BSCRC32 {
void GenerateCRC(unsigned int&, unsigned long long, unsigned int);

inline unsigned int HashForm(TESForm* form) {
    unsigned int hash;
    GenerateCRC(hash, reinterpret_cast<unsigned long long>(form), 0);
    return hash;
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BGSLoadGameSubBuffer {
public:
    char* buffer;
};

struct QueuedSubBufferEntry {
    TESForm* form;
    BGSLoadGameSubBuffer subBuffer;
    QueuedSubBufferEntry* next;
};

struct QueuedSubBufferTable {
    void Remove(QueuedSubBufferEntry* entry, QueuedSubBufferEntry* previous, BGSLoadGameSubBuffer& buffer) {
        QueuedSubBufferEntry* next = entry->next;
        buffer = entry->subBuffer;
        if (next == end) {
            if (previous)
                previous->next = end;
            entry->next = nullptr;
        } else {
            entry->next = nullptr;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = nullptr;
        }
        ++freeCount;
    }

    unsigned long long reservedBase;
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    QueuedSubBufferEntry* end;
    unsigned long long reservedAllocator;
    QueuedSubBufferEntry* entries;
};

class BGSSaveLoadQueuedSubBufferMap {
public:
    void ClearQueuedSubBuffer(TESForm* apForm);

private:
    QueuedSubBufferTable queuedSubBuffers[3];
};

// src: PC_PDB_2019 0x140d07d30
void BGSSaveLoadQueuedSubBufferMap::ClearQueuedSubBuffer(TESForm* apForm) {
    for (size_t index = 0; index < sizeof(queuedSubBuffers) / sizeof(queuedSubBuffers[0]); ++index) {
        QueuedSubBufferTable& table = queuedSubBuffers[index];
        const unsigned int hash = BSCRC32::HashForm(apForm);
        QueuedSubBufferEntry* entries = table.entries;
        if (!entries)
            continue;

        QueuedSubBufferEntry* entry = entries + ((table.capacity - 1) & hash);
        if (!entry->next)
            continue;

        QueuedSubBufferEntry* previous = nullptr;
        do {
            if (entry->form == apForm) {
                BGSLoadGameSubBuffer buffer;
                table.Remove(entry, previous, buffer);
                MemoryManager::GetSingleton().Deallocate(buffer.buffer, false);
                break;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != table.end);
    }
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_ClearQueuedSubBuffer

// @f4 0x140d07e50
namespace ns_BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers {
struct PendingEntry {
    void* first;
    void* second;
    void* pending;
};

struct PendingBucket {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;
    uint32_t flushed;
    uint32_t total;
    uint64_t unk18;
    uint64_t unk20;
    PendingEntry* entries;
};

struct PendingTable {
    PendingBucket buckets[1];
};

void QueuedSubBufferLoadFunctor_operator_call(int32_t* bucket, void* first, void* second);

// Flushes every pending entry in the bucket and resets its counters to the entry count.
void BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(PendingTable* table, int32_t bucket) {
    int32_t key = bucket;
    PendingBucket* slot = &table->buckets[bucket];
    PendingEntry* entry = slot->entries;
    if (entry) {
        for (uint32_t remaining = slot->count; remaining != 0;) {
            --remaining;
            if (entry->pending) {
                QueuedSubBufferLoadFunctor_operator_call(&key, entry->first, entry->second);
                entry->pending = 0;
            }
            ++entry;
        }
    } else {
        slot->count = 0;
    }
    slot->flushed = slot->count;
    slot->total = slot->count;
}
}   // namespace ns_BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers

// @f4 0x140d07ef0
namespace ns_BGSLoadGameSubBuffer_lambda_d1e87784_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSLoadGameSubBuffer_lambda_d1e87784_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_d1e87784_operator_call

// @f4 0x140d07f20
namespace ns_BGSLoadGameSubBuffer_lambda_117e0635_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void *object);

int BGSLoadGameSubBuffer_lambda_117e0635_operator_call(void *object) {
  BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_117e0635_operator_call

// @f4 0x140d07f50
namespace ns_BGSLoadGameSubBuffer_lambda_6440b08e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSLoadGameSubBuffer_lambda_6440b08e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_6440b08e_operator_call

// @f4 0x140d07fd0
namespace ns_BGSLoadGameSubBuffer_lambda_190d833f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSLoadGameSubBuffer_lambda_190d833f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_190d833f_operator_call

// @f4 0x140d08080
namespace ns_BGSLoadGameSubBuffer_lambda_73db1553_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSLoadGameSubBuffer_lambda_73db1553_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_73db1553_operator_call

// @f4 0x140d080a0
namespace ns_BGSLoadGameSubBuffer_lambda_73db1553_helper_func_cdecl {
extern "C" {
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* global, void* self);
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
}

// BGSLoadGameSubBuffer_lambda_73db1553_helper_func_cdecl: forward this object to the global dispatcher.
bool BGSLoadGameSubBuffer_lambda_73db1553_helper_func_cdecl(void* self)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, self);
    return true;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_73db1553_helper_func_cdecl

// @f4 0x140d080f0
namespace ns_BGSLoadGameSubBuffer_lambda_2c846b4e_operator_call {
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
bool BGSLoadGameSubBuffer_lambda_2c846b4e_operator_call(void* context, Entry** item)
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
}   // namespace ns_BGSLoadGameSubBuffer_lambda_2c846b4e_operator_call

// @f4 0x140d08140
namespace ns_BGSLoadGameSubBuffer_lambda_2c846b4e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLoadGameSubBuffer_lambda_2c846b4e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSLoadGameSubBuffer_lambda_2c846b4e_helper_func_cdecl

// @f4 0x140d081c0
namespace ns_BGSLoadGameSubBuffer_lambda_0eb4a25b_operator_call {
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
int BGSLoadGameSubBuffer_lambda_0eb4a25b_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_0eb4a25b_operator_call

// @f4 0x140d08200
namespace ns_BGSLoadGameSubBuffer_lambda_94773b21_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apObject);

int BGSLoadGameSubBuffer_lambda_94773b21_operator_call(void*** apppObject)
{
	BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**apppObject);
	return 1;
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_94773b21_operator_call

// @f4 0x140d08240
namespace ns_BGSLoadGameSubBuffer_lambda_6dcb0e41_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSLoadGameSubBuffer_lambda_6dcb0e41_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_BGSLoadGameSubBuffer_lambda_6dcb0e41_operator_call

// @f4 0x140d082b0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer {
struct ScatterTableEntry
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer

// @f4 0x140d08390
namespace ns_BSTScatterTableBase_KillTable_TESForm_BGSLoadGameSubBuffer {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESForm_BGSLoadGameSubBuffer(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESForm_BGSLoadGameSubBuffer

// @f4 0x140d08450
namespace ns_BSTScatterTableBase_KillTable_QueuedSubBufferClearFunctor {
extern char MemoryManager_Instance_cbuffer[];          // storage of the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init state (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void __cdecl operator delete[](void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

class TESForm;
class BGSLoadGameSubBuffer
{
public:
    char* pBuffer; // name is a guess
};

namespace
{
    struct QueuedSubBufferClearFunctor
    {
        void operator()(TESForm* const&, BGSLoadGameSubBuffer value) const
        {
            operator delete[](value.pBuffer);
        }
    };
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* memory) const
    {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    typename Traits::entry_type* pTerminator;  // +10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;      // +20

    template <class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x140d08450
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    typedef typename Traits::entry_type Entry;
    Entry* entry = pTable;
    if (entry)
    {
        for (unsigned remaining = this->uiSize; remaining--; ++entry)
        {
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
                entry->~Entry();
            }
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
        this->uiSize = 0;
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

typedef BSTScatterTableEntry<TESForm*, BGSLoadGameSubBuffer, BSTScatterTableDefaultKVStorage> QueuedEntry;
typedef BSTScatterTableTraits<TESForm*, BGSLoadGameSubBuffer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESForm*>, BSTScatterTableHeapAllocator<QueuedEntry>, 8> QueuedTraits;
template void BSTScatterTableBase<QueuedTraits>::KillTable<QueuedSubBufferClearFunctor>(QueuedSubBufferClearFunctor&, bool);
}   // namespace ns_BSTScatterTableBase_KillTable_QueuedSubBufferClearFunctor

// @f4 0x140d08540
namespace ns_BSTScatterTableBase_KillTable_QueuedSubBufferLoadFunctor {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner;

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void QueuedSubBufferLoadFunctor_operator_call(EntryOwner* owner, void* key, uint64_t value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_QueuedSubBufferLoadFunctor(HashMap* map, EntryOwner* owner, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    QueuedSubBufferLoadFunctor_operator_call(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_QueuedSubBufferLoadFunctor

// @f4 0x140d08600
namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor

// @f4 0x140d08770
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableKernel

// @f4 0x140d08970
namespace ns_BSTScatterTableBase_dtor_BGSLoadGameSubBuffer {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSLoadGameSubBuffer(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSLoadGameSubBuffer

// @f4 0x140d08a80
namespace ns_QueuedSubBufferClearFunctor_operator_call {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int32_t       MemoryManager_Instance_uiinitFence;  // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state); // initialise once

// A size or count passed by value (unused here).
struct Count
{
    size_t value;
};

struct Allocator
{
    void QueuedSubBufferClearFunctor_operator_call(Count count, void* block); // free
};

void Allocator::QueuedSubBufferClearFunctor_operator_call(Count count, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}
}   // namespace ns_QueuedSubBufferClearFunctor_operator_call

// @f4 0x140d08ac0
namespace ns_QueuedSubBufferLoadFunctor_operator_call {
struct BGSLoadGameSubBuffer
{
    char* pBuffer; // src: PDB 1.10.155
};

struct TESForm
{
    char pad0[0x1a];
    unsigned char cFormType; // +0x1a  // src: PDB 1.10.155
};

struct TESObjectREFR : TESForm
{
    char pad1[0xe5];
    void* spExtraList; // +0x100  // src: PDB 1.10.155
};

typedef TESObjectREFR* (__fastcall *IsReferenceFn)(TESForm* self);

extern "C" void ExtraDataList_SetSavedAnimation(void* extraList, BGSLoadGameSubBuffer* buffer);
extern "C" void ExtraDataList_SetSavedHavokData(void* extraList, BGSLoadGameSubBuffer* buffer);
extern "C" void BGSLoadGameSubBuffer_DeleteBuffer(BGSLoadGameSubBuffer* buffer);
extern "C" void* TESObjectREFR_Get3D(TESObjectREFR* self);
extern "C" void BGSLoadGameSubBuffer_LoadAnimation(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void BGSLoadGameSubBuffer_LoadCharController(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void BGSLoadGameSubBuffer_LoadHavokData(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool freeMem);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

namespace
{
struct QueuedSubBufferLoadFunctor
{
    int eType; // +0  // src: PC_PDB_2019 0x140d08ac0
    void operator()(TESForm* apForm, BGSLoadGameSubBuffer aBuffer) const; // src: PC_PDB_2019 0x140d08ac0
};
}

void QueuedSubBufferLoadFunctor::operator()(TESForm* apForm, BGSLoadGameSubBuffer aBuffer) const
{
    TESObjectREFR* reference = ((IsReferenceFn*)*(void**)apForm)[0x198 / 8](apForm);
    if (reference == nullptr)
        goto loadBuffer;

    bool has3D = TESObjectREFR_Get3D(reference) != nullptr;
    void* form65 = (reference->cFormType == 65) ? (void*)reference : nullptr;
    if (has3D)
        goto loadBuffer;

    switch (eType)
    {
    case 0: // QUEUED_SUB_BUFFER_ANIMATION
        if (form65 != nullptr)
            BGSLoadGameSubBuffer_DeleteBuffer(&aBuffer);
        else
            ExtraDataList_SetSavedAnimation(reference->spExtraList, &aBuffer);
        return;
    case 1: // QUEUED_SUB_BUFFER_CHAR_CONTROLLER
    {
        char* pBuffer = aBuffer.pBuffer;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pBuffer, false);
        return;
    }
    case 2: // QUEUED_SUB_BUFFER_HAVOK_DATA
        ExtraDataList_SetSavedHavokData(reference->spExtraList, &aBuffer);
        return;
    default:
        return;
    }

loadBuffer:
    switch (eType)
    {
    case 0:
        BGSLoadGameSubBuffer_LoadAnimation(&aBuffer, apForm);
        return;
    case 1:
        BGSLoadGameSubBuffer_LoadCharController(&aBuffer, apForm);
        return;
    case 2:
        BGSLoadGameSubBuffer_LoadHavokData(&aBuffer, apForm);
        return;
    default:
        return;
    }
}
}   // namespace ns_QueuedSubBufferLoadFunctor_operator_call

// @f4 0x140d08c30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadGameSubBuffer {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadGameSubBuffer(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadGameSubBuffer

// @f4 0x140d08c90
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLoadGameSubBuffer {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSLoadGameSubBuffer(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLoadGameSubBuffer

// @f4 0x140d08d00
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLoadGameSubBuffer {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSLoadGameSubBuffer(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLoadGameSubBuffer

// @f4 0x140d08d50
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer

// @f4 0x140d08e00
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSLoadGameSubBuffer

// @f4 0x140d08e10
namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QKey {
void* BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QKey

// @f4 0x140d08e20
namespace ns_BSTScatterTableEntry_QKey_BGSLoadGameSubBuffer {
void* BSTScatterTableEntry_QKey_BGSLoadGameSubBuffer(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSLoadGameSubBuffer

// @f4 0x140d08e30
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSLoadGameSubBuffer {
extern char BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSLoadGameSubBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSLoadGameSubBuffer() const
{
    return &BSTScatterTableKernel_deadbeef_BGSLoadGameSubBuffer;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSLoadGameSubBuffer

// @f4 0x140d08e40
namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLoadGameSubBuffer_QValue

// @f4 0x140d08e50
namespace ns_BSTScatterTableEntry_QValue_BGSLoadGameSubBuffer {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSLoadGameSubBuffer(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSLoadGameSubBuffer

// @f4 0x140d08e60
namespace ns_BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer

// @f4 0x140d08f70
namespace ns_BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer {
// BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer(void* const& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSLoadGameSubBuffer

// @f4 0x140d08fd0
namespace ns_BSTScatterTableKernel_RemoveAt_BGSLoadGameSubBuffer {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BGSLoadGameSubBuffer(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSLoadGameSubBuffer

// @f4 0x140d09000
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer {
// BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadGameSubBuffer(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSLoadGameSubBuffer

// @f4 0x140d09060
namespace ns_BGSSaveGameBuffer_SaveDataToBuffer_BGSLoadGameSubBuffer {
void BGSSaveGameBuffer_SaveDataToBuffer(char*, void*, void*, uint32_t, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveGameBuffer_SaveDataToBuffer_BGSLoadGameSubBuffer(char* arg0, void* arg1, void* arg2, uint8_t arg3)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x14));
    BGSSaveGameBuffer_SaveDataToBuffer(arg0, arg1, arg2, value1, arg3);
}
}   // namespace ns_BGSSaveGameBuffer_SaveDataToBuffer_BGSLoadGameSubBuffer

// @f4 0x140d09090
namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSLoadGameSubBuffer(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator

// @f4 0x140d091e0
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_BGSLoadGameSubBuffer_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSLoadGameSubBuffer(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLoadGameSubBuffer_BSTScatterTableHeapAllocator

// @f4 0x142a9dab0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer

// @f4 0x142a9dae0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLoadGameSubBuffer {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLoadGameSubBuffer()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSLoadGameSubBuffer

// @f4 0x142a9daf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer

// @f4 0x142a9db00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer

// @f4 0x142a9db10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer

// @f4 0x142a9db20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer

// @f4 0x142a9db30
namespace ns_init_DEG_15_BGSLoadGameSubBuffer {
extern float DEG_1_BGSLoadGameSubBuffer;
extern float real_41700000;
extern float DEG_15_BGSLoadGameSubBuffer;

void init_DEG_15_BGSLoadGameSubBuffer()
{
	DEG_15_BGSLoadGameSubBuffer = real_41700000 * DEG_1_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_DEG_15_BGSLoadGameSubBuffer

// @f4 0x142a9db50
namespace ns_init_DEG_1_BGSLoadGameSubBuffer {
extern float DEG_TO_RAD_BGSLoadGameSubBuffer;
extern float DEG_1_BGSLoadGameSubBuffer;

void init_DEG_1_BGSLoadGameSubBuffer()
{
    DEG_1_BGSLoadGameSubBuffer = DEG_TO_RAD_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_DEG_1_BGSLoadGameSubBuffer

// @f4 0x142a9db70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadGameSubBuffer {
extern unsigned char EmptyIdentifierSC_BGSLoadGameSubBuffer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadGameSubBuffer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSLoadGameSubBuffer, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadGameSubBuffer

// @f4 0x142a9db80
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLoadGameSubBuffer {
extern float fHk2BSScaleSC_BGSLoadGameSubBuffer;
extern float fBS2HkScaleSC_BGSLoadGameSubBuffer;

float init_bhkConvert_fBS2HkScaleSC_BGSLoadGameSubBuffer()
{
    fBS2HkScaleSC_BGSLoadGameSubBuffer = 1.0f / fHk2BSScaleSC_BGSLoadGameSubBuffer;
    return 1.0f / fHk2BSScaleSC_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSLoadGameSubBuffer

// @f4 0x142a9dba0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLoadGameSubBuffer {
extern float DEG_15_BGSLoadGameSubBuffer;
extern float fMaxAngleToConsiderForwardC_BGSLoadGameSubBuffer;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLoadGameSubBuffer()
{
    fMaxAngleToConsiderForwardC_BGSLoadGameSubBuffer = DEG_15_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSLoadGameSubBuffer

// @f4 0x142a9dbc0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer {
extern float DEG_15_BGSLoadGameSubBuffer;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer = DEG_15_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSLoadGameSubBuffer

// @f4 0x142a9dbe0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSLoadGameSubBuffer {
extern float DEG_1_BGSLoadGameSubBuffer;
extern float fSmallAngleS_BGSLoadGameSubBuffer;

void init_Movement_Constants_fSmallAngleS_BGSLoadGameSubBuffer()
{
    fSmallAngleS_BGSLoadGameSubBuffer = DEG_1_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSLoadGameSubBuffer

// @f4 0x142a9dc00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSLoadGameSubBuffer {
extern float DEG_1_BGSLoadGameSubBuffer;
extern float fSmallAngleSpeedS_BGSLoadGameSubBuffer;

void init_Movement_Constants_fSmallAngleSpeedS_BGSLoadGameSubBuffer()
{
    fSmallAngleSpeedS_BGSLoadGameSubBuffer = DEG_1_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSLoadGameSubBuffer

// @f4 0x142a9dc20
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLoadGameSubBuffer {
extern float fBS2HkScaleSC_BGSLoadGameSubBuffer;
extern float vBS2HkScaleSC_BGSLoadGameSubBuffer;
extern float vBS2HkScaleSC_m128_f32_1_BGSLoadGameSubBuffer;
extern float vBS2HkScaleSC_m128_f32_2_BGSLoadGameSubBuffer;

void init_bhkConvert_vBS2HkScaleSC_BGSLoadGameSubBuffer()
{
	vBS2HkScaleSC_BGSLoadGameSubBuffer = fBS2HkScaleSC_BGSLoadGameSubBuffer;
	vBS2HkScaleSC_m128_f32_1_BGSLoadGameSubBuffer = fBS2HkScaleSC_BGSLoadGameSubBuffer;
	vBS2HkScaleSC_m128_f32_2_BGSLoadGameSubBuffer = fBS2HkScaleSC_BGSLoadGameSubBuffer;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSLoadGameSubBuffer

// @f4 0x142a9dc50
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLoadGameSubBuffer {
struct Vector3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC_BGSLoadGameSubBuffer;
extern Vector3 vHk2BSScaleSC_BGSLoadGameSubBuffer;

void init_bhkConvert_vHk2BSScaleSC_BGSLoadGameSubBuffer()
{
    const float value = fHk2BSScaleSC_BGSLoadGameSubBuffer;
    vHk2BSScaleSC_BGSLoadGameSubBuffer.x = value;
    vHk2BSScaleSC_BGSLoadGameSubBuffer.y = value;
    vHk2BSScaleSC_BGSLoadGameSubBuffer.z = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSLoadGameSubBuffer

// @f4 0x142bd8a60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSLoadGameSubBuffer

// @f4 0x142bd8ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSLoadGameSubBuffer

// @f4 0x142bd8ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSLoadGameSubBuffer

// @f4 0x142bd8ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSLoadGameSubBuffer

// @f4 0x142bd8af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSLoadGameSubBuffer
