// Functions of shared/tesforms/objects/TESObjectARMO in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <type_traits>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <atomic>

// @f4 0x140330b60
namespace ns_TESObjectARMO_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMO_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMO_lambda_3917b636_operator_call

// @f4 0x140330bb0
namespace ns_TESObjectARMO_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESObjectARMO_lambda_4b841932_operator_call

// @f4 0x140330c20
namespace ns_TESObjectARMO_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESObjectARMO_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_TESObjectARMO_lambda_b4f61d57_operator_call

// @f4 0x140330c80
namespace ns_TESObjectARMO_lambda_8070c6ed_operator_call {
// TESObjectARMO_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESObjectARMO_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESObjectARMO_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_TESObjectARMO_lambda_8070c6ed_operator_call

// @f4 0x140330cc0
namespace ns_GetComponentsARMO {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18;
};
}}

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28;
    BGSMod::Template::Items objectTemplate;   // 0x30
    uint64_t unk50, unk58, unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESRaceForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// The first part of the class: up to the components this function returns.
class TESObjectARMO :
    public TESBoundObject,
    public TESFullName,
    public TESRaceForm,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public TESBipedModelForm,
    public BGSEquipType,
    public BGSBipedObjectForm,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    uint64_t unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288;
    uint64_t unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0;
    AttachParentArray attachParents;   // 0x2c8
};

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041,   // the attach parent points
    COMPONENT_ID_OBJT = 0x544a424f,   // the object template
    COMPONENT_ID_CINR = 0x524e4943,   // the instance naming rules
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a piece of armor, or null.
BaseFormComponent* GetComponentsARMO(TESForm* form, unsigned int componentID)
{
    TESObjectARMO* const item = static_cast<TESObjectARMO*>(form);
    if (componentID == COMPONENT_ID_APPA)
        return &item->attachParents;
    if (componentID == COMPONENT_ID_OBJT)
        return &item->objectTemplate;
    if (componentID == COMPONENT_ID_CINR)
        return static_cast<BGSInstanceNamingRulesForm*>(item);
    if (componentID == COMPONENT_ID_CKWD)
        return static_cast<BGSKeywordForm*>(item);
    return 0;
}
}   // namespace ns_GetComponentsARMO

// @f4 0x140330d60
namespace ns_TESObjectARMO_InstanceData_dtor {
extern uint64_t (*TESObjectARMO_dtor_data)();
class DispatchInterface_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSTypedFormValuePair_Clear(uint64_t);
uint64_t TBO_InstanceData_dtor(uint64_t);

extern unsigned char TESObjectARMO_InstanceData_vftable[];

uint64_t TESObjectARMO_InstanceData_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESObjectARMO_InstanceData_vftable);
    TESObjectARMO_dtor_data();
    reinterpret_cast<DispatchInterface_1f*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface_28*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface_31*>(arg1)->Invoke();
    BGSTypedFormValuePair_Clear(arg1 + 0x30);
    BGSTypedFormValuePair_Clear(arg1 + 0x38);
    return TBO_InstanceData_dtor(arg1);
}
}   // namespace ns_TESObjectARMO_InstanceData_dtor

// @f4 0x140330dc0
namespace ns_TESObjectARMO_InstanceData_operator_assign {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
    Object8* m18; // +0x18
    void* m20; // +0x20
    Object3* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    unsigned short m54; // +0x54
    unsigned short m56; // +0x56
};

struct Object2
{
    uint8_t pad0[0x10];
    Object7* m10; // +0x10
    Object9* m18; // +0x18
    Object10* m20; // +0x20
    Object4* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    unsigned short m54; // +0x54
    unsigned short m56; // +0x56
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

struct Object5
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
};

struct Object6
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object7
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object8
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
};

struct Object9
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object10
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSBlockBashData_ctor(Object6*);
void* BGSKeywordForm_ctor(Object6*);
void* BGSTypedFormValuePair_Copy(void*, void*);
void* BGSTypedFormValuePair_Clear(void*, void*);
void* BSTArray_CopyTo_BGSMaterialSwap(void*, void*);
void* BSTArray_CopyTo_EnchantmentItem(void*, void*);
Object6* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_ctor(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_ctor(Object6*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

// TESObjectARMO::InstanceData::operator= in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): TESObjectARMO::InstanceData::operator=)
void* TESObjectARMO_InstanceData_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m4c = apArg2->m4c;
    apArg1->m54 = apArg2->m54;
    apArg1->m56 = apArg2->m56;
    apArg1->m50 = apArg2->m50;
    if (apArg2->m28 != 0 && apArg2->m28->m18 != 0)
    {
        if (apArg1->m28 == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Object6* result2 = (Object6*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0));
            void* value4;
            if (result2 != 0)
            {
                void* result3 = BGSKeywordForm_ctor(result2);
                value4 = result3;
            }
            else
            {
                value4 = 0;
            }
            apArg1->m28 = (Object4*)value4;
        }
        apArg1->m28->vf6(apArg2->m28);
    }
    else
    {
        if (apArg1->m28 != 0)
        {
            apArg1->m28->vf0(1);
        }
        apArg1->m28 = 0;
    }
    if (apArg2->m10 != 0 && apArg2->m10->m10 > 0)
    {
        if (apArg1->m10 == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Object6* result7 = (Object6*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x18, 0, 0));
            Object6* value12;
            if (result7 != 0)
            {
                BSTArrayHeapAllocator_ctor(result7);
                BSTArrayBase_ctor(&result7->m10);
                value12 = result7;
            }
            else
            {
                value12 = 0;
            }
            apArg1->m10 = (Object7*)value12;
        }
        BSTArray_CopyTo_EnchantmentItem(apArg2->m10, apArg1->m10);
    }
    else
    {
        void* value21 = apArg1->m10;
        if (apArg1->m10 != 0)
        {
            Object7* value16 = apArg1->m10;
            if (apArg1->m10->m0 != 0)
            {
                Object7* value14 = apArg1->m10;
                BSTArrayHeapAllocator_Deallocate(apArg1->m10);
                value14->m10 = 0;
                value16 = value14;
            }
            BSTArrayBase_dtor(&value16->m10);
            BSTArrayHeapAllocator_dtor(value16);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value16, 0);
            value21 = value16;
        }
        apArg1->m10 = 0;
    }
    if (apArg2->m18 != 0 && apArg2->m18->m10 > 0)
    {
        if (apArg1->m18 == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Object6* result17 = (Object6*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x18, 0, 0));
            Object6* value27;
            if (result17 != 0)
            {
                BSTArrayHeapAllocator_ctor(result17);
                BSTArrayBase_ctor(&result17->m10);
                value27 = result17;
            }
            else
            {
                value27 = 0;
            }
            apArg1->m18 = (Object9*)value27;
        }
        BSTArray_CopyTo_BGSMaterialSwap(apArg2->m18, apArg1->m18);
    }
    else
    {
        void* value36 = apArg1->m18;
        if (apArg1->m18 != 0)
        {
            Object9* value31 = apArg1->m18;
            if (apArg1->m18->m0 != 0)
            {
                Object9* value29 = apArg1->m18;
                BSTArrayHeapAllocator_Deallocate(apArg1->m18);
                value29->m10 = 0;
                value31 = value29;
            }
            BSTArrayBase_dtor(&value31->m10);
            BSTArrayHeapAllocator_dtor(value31);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value31, 0);
            value36 = value31;
        }
        apArg1->m18 = 0;
    }
    if (apArg2->m20 != 0)
    {
        void* value41 = 0;
        if (apArg1->m20 == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Object6* result27 = (Object6*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x18, 0, 0));
            void* value40 = 0;
            if (result27 != 0)
            {
                void* result28 = BGSBlockBashData_ctor(result27);
                value40 = result28;
            }
            apArg1->m20 = (Object10*)value40;
            value41 = value40;
        }
        apArg1->m20->vf6(apArg2->m20);
    }
    else
    {
        if (apArg1->m20 != 0)
        {
            apArg1->m20->vf0(1);
        }
        apArg1->m20 = 0;
    }
    if (apArg2->m30 != 0)
    {
        BGSTypedFormValuePair_Copy(&apArg1->m30, apArg2->m30);
    }
    else
    {
        BGSTypedFormValuePair_Clear(&apArg1->m30, apArg2->m30);
    }
    if (apArg2->m38 != 0)
    {
        BGSTypedFormValuePair_Copy(&apArg1->m38, apArg2->m38);
        return apArg1;
    }
    BGSTypedFormValuePair_Clear(&apArg1->m38, apArg2->m38);
    return apArg1;
}
}   // namespace ns_TESObjectARMO_InstanceData_operator_assign

// @f4 0x140331110
namespace ns_TESObjectARMO_InstanceData_Clear {
extern "C" void BGSTypedFormValuePair_Clear(void* p);

struct LocalVT {
    void* s0; void* s1; void (*s2)(void* self); void* s3;
    void* s4; void (*s5)(void* self); void* s6; void* s7;
    void (*s8)(void* self); void* s9; void* s10;
    void (*s11)(void* self);
};

struct Self {
    LocalVT* vt;
    void* f08; void* f10; void* f18; void* f20; void* f28;
    void* f30; void* f38;
};

void TESObjectARMO_InstanceData_Clear(Self* self)
{
    self->vt->s5(self);
    self->vt->s8(self);
    self->vt->s11(self);
    self->vt->s2(self);
    BGSTypedFormValuePair_Clear(&self->f30);
    BGSTypedFormValuePair_Clear(&self->f38);
}
}   // namespace ns_TESObjectARMO_InstanceData_Clear

// @f4 0x140331160
namespace ns_TESObjectARMO_InstanceData_Load {
// The stream the serialized bytes are read from.  src: reasoned name
struct Stream
{
    uint8_t  pad000[0x2b0];
    uint16_t field2b0;   // +0x2b0
};

// The object receiving the eight bytes.  The first four are shared with other
// threads and are read through volatile accesses.  src: reasoned name
struct Object
{
    uint8_t pad000[0x50];
    uint8_t field50;   // +0x50
    uint8_t field51;   // +0x51
    uint8_t field52;   // +0x52
    uint8_t field53;   // +0x53
    volatile uint8_t field54;   // +0x54
    volatile uint8_t field55;   // +0x55
    volatile uint8_t field56;   // +0x56
    volatile uint8_t field57;   // +0x57
};

// The local read buffer, its cursor and a trailing word.  src: reasoned name
struct Reader
{
    uint8_t  buffer[0x58];   // +0x00
    uint8_t* cursor;         // +0x58
    uint16_t field;          // +0x60
};

extern "C" void TESFile_GetChunkData_uint(Stream* stream, uint8_t* buffer, uint32_t size);

// Reads the serialized bytes into the object.  src: reasoned name
void TESObjectARMO_InstanceData_Load(Object* self, Stream* stream)
{
    Reader reader;
    reader.field = 0;
    reader.cursor = reader.buffer;
    TESFile_GetChunkData_uint(stream, reader.buffer, 0x58);

    self->field54 = *reader.cursor++;
    self->field55 = *reader.cursor++;
    self->field56 = *reader.cursor++;
    self->field57 = *reader.cursor++;

    if (stream->field2b0 >= 0x63)
    {
        self->field50 = *reader.cursor++;
        self->field51 = *reader.cursor++;
        self->field52 = *reader.cursor++;
        self->field53 = *reader.cursor++;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_Load

// @f4 0x140331230
namespace ns_TESObjectARMO_InstanceData_GetKeywordData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* TESObjectARMO_InstanceData_GetKeywordData(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetKeywordData

// @f4 0x140331240
namespace ns_TESObjectARMO_InstanceData_CreateKeywordData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* BGSKeywordForm_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct TESObjectARMO_InstanceData_CreateKeywordData_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void TESObjectARMO_InstanceData_CreateKeywordData(TESObjectARMO_InstanceData_CreateKeywordData_Struct* self)
{
    void** vtbl = reinterpret_cast<void**>(self->vtable);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[2]);
    func(self);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (mem != nullptr) {
        self->unk28 = BGSKeywordForm_ctor(mem);
    } else {
        self->unk28 = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_CreateKeywordData

// @f4 0x1403312b0
namespace ns_TESObjectARMO_InstanceData_DeleteKeywordData {
struct RefObject {
    virtual void unk00(int flags) = 0;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RefObject* ref;
};

void TESObjectARMO_InstanceData_DeleteKeywordData(Container* container) {
    if (container->ref)
        container->ref->unk00(1);
    container->ref = 0;
}
}   // namespace ns_TESObjectARMO_InstanceData_DeleteKeywordData

// @f4 0x1403312e0
namespace ns_TESObjectARMO_InstanceData_GetBlockBashData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* TESObjectARMO_InstanceData_GetBlockBashData(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetBlockBashData

// @f4 0x1403312f0
namespace ns_TESObjectARMO_InstanceData_CreateBlockBashData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* BGSBlockBashData_ctor(void* ptr);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* vtable;
    uint8_t unk08[0x18];
    void* ptr20;
};

extern "C" void TESObjectARMO_InstanceData_CreateBlockBashData(Cls* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*Fn28)(Cls*);
    reinterpret_cast<Fn28>(vtbl[5])(self);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
    if (mem != nullptr) {
        self->ptr20 = BGSBlockBashData_ctor(mem);
    } else {
        self->ptr20 = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_CreateBlockBashData

// @f4 0x140331360
namespace ns_TESObjectARMO_InstanceData_DeleteBlockBashData {
class ArmorInstanceExtra {
public:
  virtual ~ArmorInstanceExtra();
};
// src: RTTI for TESObjectARMO::InstanceData, reasoned owned extra-data cleanup.
void ClearArmorInstanceExtra(void *instance) {
  ArmorInstanceExtra **extra = reinterpret_cast<ArmorInstanceExtra **>(
      static_cast<uint8_t *>(instance) + 0x20);
  if (*extra)
    delete *extra;
  *extra = 0;
}
}   // namespace ns_TESObjectARMO_InstanceData_DeleteBlockBashData

// @f4 0x140331390
namespace ns_TESObjectARMO_InstanceData_GetEnchantmentArray {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* TESObjectARMO_InstanceData_GetEnchantmentArray(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetEnchantmentArray

// @f4 0x1403313a0
namespace ns_TESObjectARMO_InstanceData_CreateEnchantmentArray {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct TESObjectARMO_InstanceData_CreateEnchantmentArray_Struct {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void TESObjectARMO_InstanceData_CreateEnchantmentArray(TESObjectARMO_InstanceData_CreateEnchantmentArray_Struct* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[8]);
    func(self);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk10 = mem;
    } else {
        self->unk10 = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_CreateEnchantmentArray

// @f4 0x140331430
namespace ns_TESObjectARMO_InstanceData_DeleteEnchantmentArray {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct TESObjectARMO_InstanceData_DeleteEnchantmentArray_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct TESObjectARMO_InstanceData_DeleteEnchantmentArray_Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t unk10;
};

extern "C" void TESObjectARMO_InstanceData_DeleteEnchantmentArray(TESObjectARMO_InstanceData_DeleteEnchantmentArray_Struct* self)
{
    TESObjectARMO_InstanceData_DeleteEnchantmentArray_Alloc* alloc = reinterpret_cast<TESObjectARMO_InstanceData_DeleteEnchantmentArray_Alloc*>(self->unk10);
    if (alloc != nullptr) {
        if (alloc->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(alloc));
            alloc->unk10 = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(alloc) + 0x10);
        BSTArrayHeapAllocator_dtor(alloc);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, alloc, false);
        self->unk10 = nullptr;
    } else {
        self->unk10 = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_DeleteEnchantmentArray

// @f4 0x1403314d0
namespace ns_TESObjectARMO_InstanceData_GetMaterialSwapArray {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* TESObjectARMO_InstanceData_GetMaterialSwapArray(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetMaterialSwapArray

// @f4 0x1403314e0
namespace ns_TESObjectARMO_InstanceData_CreateMaterialSwapArray {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* vtable;
    uint8_t unk08[0x10];
    void* ptr18;
};

extern "C" void TESObjectARMO_InstanceData_CreateMaterialSwapArray(Cls* self)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls*);
    reinterpret_cast<Fn>(vt[0x58 / 8])(self);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->ptr18 = mem;
    } else {
        self->ptr18 = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_CreateMaterialSwapArray

// @f4 0x140331570
namespace ns_TESObjectARMO_InstanceData_DeleteMaterialSwapArray {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

struct Holder {
    uint8_t pad0[0x18];
    BSTPointerArray* array;
};

void TESObjectARMO_InstanceData_DeleteMaterialSwapArray(Holder* obj)
{
    BSTPointerArray* arr = obj->array;
    if (arr != nullptr)
    {
        if (arr->data != nullptr)
        {
            arr->Deallocate();
            arr->size = 0;
        }
        BSTArrayBase_dtor((uint8_t*)arr + 0x10);
        BSTArrayHeapAllocator_dtor(arr);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arr, 0);
        obj->array = nullptr;
    }
    else
    {
        obj->array = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_DeleteMaterialSwapArray

// @f4 0x140331610
namespace ns_TESObjectARMO_InstanceData_GetWeight {
// Owner of a float at 0x40; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    float unk40;

    float TESObjectARMO_InstanceData_GetWeight() const;
};

// Returns the float stored at 0x40.
float Unknown::TESObjectARMO_InstanceData_GetWeight() const
{
    return unk40;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetWeight

// @f4 0x140331620
namespace ns_TESObjectARMO_InstanceData_GetValue {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[72];
    int value;
};

// Reads the value through argument 1.
int TESObjectARMO_InstanceData_GetValue(Owner* p) { return p->value; }
}   // namespace ns_TESObjectARMO_InstanceData_GetValue

// @f4 0x140331630
namespace ns_TESObjectARMO_InstanceData_GetHealth {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[76];
    int value;
};

// Reads the value through argument 1.
int TESObjectARMO_InstanceData_GetHealth(Owner* p) { return p->value; }
}   // namespace ns_TESObjectARMO_InstanceData_GetHealth

// @f4 0x140331640
namespace ns_TESObjectARMO_InstanceData_GetColorRemappingIndex {
// Owner of a float at 0x44; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    float unk44;

    float TESObjectARMO_InstanceData_GetColorRemappingIndex() const;
};

// Returns the float stored at 0x44.
float Unknown::TESObjectARMO_InstanceData_GetColorRemappingIndex() const
{
    return unk44;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetColorRemappingIndex

// @f4 0x140331650
namespace ns_TESObjectARMO_CreateInstanceData {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class TESObjectARMO {
public:
    struct InstanceData : public TBO_InstanceData {
        void* pEnchantments;
        void* pMaterialSwaps;
        void* pBlockMaterial;
        void* pKeywords;
        void* pDamageTypes;
        void* pActorValues;
        float fWeight;
        float fMaxHealth;
        uint32_t uiValue;
        uint32_t uiHealth;
        uint32_t uiArmorRating;
        uint32_t uiColorRemappingIndex;

        InstanceData()
            : pEnchantments(0)
            , pMaterialSwaps(0)
            , pBlockMaterial(0)
            , pKeywords(0)
            , pDamageTypes(0)
            , pActorValues(0)
            , fWeight(0.0f)
            , fMaxHealth(3.402823466e+38f)
            , uiValue(0)
            , uiHealth(0)
            , uiArmorRating(0)
            , uiColorRemappingIndex(0)
        {}

        const InstanceData& operator=(const InstanceData& arRhs);

        static void* operator new(size_t aSize) {
            return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
        }
    };

    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apCopyFrom) const;

    uint8_t pad008[0x248];
    InstanceData data;
};

// src: PC_PDB_2019 0x140331650
TBO_InstanceData* TESObjectARMO::CreateInstanceData(const TBO_InstanceData* apCopyFrom) const {
    InstanceData* pNewData = new InstanceData();
    if (apCopyFrom) {
        *pNewData = *static_cast<const InstanceData*>(apCopyFrom);
    } else {
        *pNewData = data;
    }
    return pNewData;
}
}   // namespace ns_TESObjectARMO_CreateInstanceData

// @f4 0x140331950
namespace ns_TESObjectARMO_dtor {
// TESObjectARMO::~TESObjectARMO  // src: PDB 1.10.155
// Restores each base subobject's vftable, releases owned arrays, then destroys the bases in reverse order.

extern void BGSAttachParentArray_dtor(void* self);   // BGSAttachParentArray::~BGSAttachParentArray
extern void BGSBipedObjectForm_dtor(void* self);   // BGSBipedObjectForm::~BGSBipedObjectForm
extern void BGSDestructibleObjectForm_dtor(void* self);   // BGSDestructibleObjectForm::~BGSDestructibleObjectForm
extern void BGSKeywordForm_dtor(void* self);   // BGSKeywordForm::~BGSKeywordForm
extern void BGSPickupPutdownSounds_dtor(void* self);   // BGSPickupPutdownSounds::~BGSPickupPutdownSounds
extern void TESBipedModelForm_dtor(void* self);   // TESBipedModelForm::~TESBipedModelForm
extern void BGSTypedFormValuePair_Clear(void* self);   // BGSTypedFormValuePair::Clear
extern void TBO_InstanceData_dtor(void* self);   // TBO_InstanceData::~TBO_InstanceData
extern void TESBoundObject_dtor(void* self);   // TESBoundObject::~TESBoundObject
extern void TESObjectARMO_ClearData(void* self);   // TESObjectARMO::ClearData
extern void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
extern void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
extern void BSFixedStringCS_dtor(void* self);   // BSFixedStringCS::~BSFixedStringCS

extern const unsigned __int64 TESObjectARMO_dtor_data; // InstanceData::DeleteBlockBashData
extern const unsigned char TESObjectARMO_InstanceData_vftable[];  // InstanceData vftable
extern const unsigned char TESObjectARMO_vftable_TESBoundObject[];  // TESBoundObject vftable
extern const unsigned char BaseFormComponent_vftable[];  // BaseFormComponent vftable
extern const unsigned char TESObjectARMO_vftable_TESFullName[];  // TESFullName vftable
extern const unsigned char TESObjectARMO_vftable_TESRaceForm[];  // TESRaceForm vftable
extern const unsigned char TESObjectARMO_vftable_TESEnchantableForm[];  // TESEnchantableForm vftable
extern const unsigned char TESObjectARMO_vftable_BGSDestructibleObjectForm[];  // BGSDestructibleObjectForm vftable
extern const unsigned char TESObjectARMO_vftable_BGSPickupPutdownSounds[];  // BGSPickupPutdownSounds vftable
extern const unsigned char TESObjectARMO_vftable_TESBipedModelForm[];  // TESBipedModelForm vftable
extern const unsigned char TESObjectARMO_vftable_BGSEquipType[];  // BGSEquipType vftable
extern const unsigned char TESObjectARMO_vftable_BGSBipedObjectForm[];  // BGSBipedObjectForm vftable
extern const unsigned char TESObjectARMO_vftable_BGSBlockBashData[];  // BGSBlockBashData vftable
extern const unsigned char TESObjectARMO_vftable_BaseFormComponent[];  // BGSKeywordForm::BaseFormComponent vftable
extern const unsigned char TESObjectARMO_vftable_IKeywordFormBase[];  // BGSKeywordForm::IKeywordFormBase vftable
extern const unsigned char TESObjectARMO_vftable_TESDescription[];  // TESDescription vftable
extern const unsigned char TESObjectARMO_vftable_BGSInstanceNamingRulesForm[];  // BGSInstanceNamingRulesForm vftable

struct VftHolder {
    void* vftable;
};

struct BSFixedStringData {
    void* data;
};

struct InstanceData {
    void* vftable;               // 0x00
    char pad008[0x28];           // 0x08
    void* pDamageTypesA;         // 0x30
    void* pActorValuesA;         // 0x38
    char pad040[0x18];           // 0x40
};

struct TESObjectARMO {
    VftHolder boundObject;            // 0x000
    char pad008[0x60];                // 0x008
    VftHolder fullName;               // 0x068
    BSFixedStringData fullNameString; // 0x070
    VftHolder raceForm;               // 0x078
    char pad080[0x8];                 // 0x080
    VftHolder enchantableForm;        // 0x088
    char pad090[0x10];                // 0x090
    VftHolder destructibleForm;       // 0x0a0
    char pad0a8[0x8];                 // 0x0a8
    VftHolder pickupPutdown;          // 0x0b0
    char pad0b8[0x10];                // 0x0b8
    VftHolder bipedModel;             // 0x0c8
    char pad0d0[0x100];               // 0x0d0
    VftHolder equipType;              // 0x1d0
    char pad1d8[0x8];                 // 0x1d8
    VftHolder bipedObject;            // 0x1e0
    char pad1e8[0x8];                 // 0x1e8
    VftHolder blockBash;              // 0x1f0
    char pad1f8[0x10];                // 0x1f8
    VftHolder keywordForm;            // 0x208
    VftHolder keywordBase;            // 0x210
    char pad218[0x10];                // 0x218
    VftHolder description;            // 0x228
    char pad230[0x10];                // 0x230
    VftHolder instanceNaming;         // 0x240
    char pad248[0x8];                 // 0x248
    InstanceData instanceData;        // 0x250
    BSTArrayHeapAllocator modelArray; // 0x2a8
    BSTArrayBase modelArrayBase;      // 0x2b8
    char pad2c0[0x8];                 // 0x2c0
    VftHolder attachParents;          // 0x2c8
};

void TESObjectARMO_dtor(TESObjectARMO* self)
{
    self->boundObject.vftable = (void*)TESObjectARMO_vftable_TESBoundObject;
    self->fullName.vftable = (void*)TESObjectARMO_vftable_TESFullName;
    self->raceForm.vftable = (void*)TESObjectARMO_vftable_TESRaceForm;
    self->enchantableForm.vftable = (void*)TESObjectARMO_vftable_TESEnchantableForm;
    self->destructibleForm.vftable = (void*)TESObjectARMO_vftable_BGSDestructibleObjectForm;
    self->pickupPutdown.vftable = (void*)TESObjectARMO_vftable_BGSPickupPutdownSounds;
    self->bipedModel.vftable = (void*)TESObjectARMO_vftable_TESBipedModelForm;
    self->equipType.vftable = (void*)TESObjectARMO_vftable_BGSEquipType;
    self->bipedObject.vftable = (void*)TESObjectARMO_vftable_BGSBipedObjectForm;
    self->blockBash.vftable = (void*)TESObjectARMO_vftable_BGSBlockBashData;
    self->keywordForm.vftable = (void*)TESObjectARMO_vftable_BaseFormComponent;
    self->keywordBase.vftable = (void*)TESObjectARMO_vftable_IKeywordFormBase;
    self->description.vftable = (void*)TESObjectARMO_vftable_TESDescription;
    self->instanceNaming.vftable = (void*)TESObjectARMO_vftable_BGSInstanceNamingRulesForm;

    TESObjectARMO_ClearData(self);
    BGSAttachParentArray_dtor(&self->attachParents);

    if (self->modelArray.data != nullptr) {
        self->modelArray.Deallocate();
        self->modelArrayBase.size = 0;
    }
    BSTArrayBase_dtor(&self->modelArrayBase);
    BSTArrayHeapAllocator_dtor(&self->modelArray);

    InstanceData* data = &self->instanceData;
    data->vftable = (void*)TESObjectARMO_InstanceData_vftable;
    ((void(*)(InstanceData*))TESObjectARMO_dtor_data)(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[8])(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[11])(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[2])(data);
    BGSTypedFormValuePair_Clear(&data->pDamageTypesA);
    BGSTypedFormValuePair_Clear(&data->pActorValuesA);
    TBO_InstanceData_dtor(data);

    self->instanceNaming.vftable = (void*)BaseFormComponent_vftable;
    self->description.vftable = (void*)BaseFormComponent_vftable;
    BGSKeywordForm_dtor(&self->keywordForm);
    self->blockBash.vftable = (void*)BaseFormComponent_vftable;
    BGSBipedObjectForm_dtor(&self->bipedObject);
    self->equipType.vftable = (void*)BaseFormComponent_vftable;
    TESBipedModelForm_dtor(&self->bipedModel);
    BGSPickupPutdownSounds_dtor(&self->pickupPutdown);
    BGSDestructibleObjectForm_dtor(&self->destructibleForm);
    self->enchantableForm.vftable = (void*)BaseFormComponent_vftable;
    self->raceForm.vftable = (void*)BaseFormComponent_vftable;
    BSFixedStringCS_dtor(&self->fullNameString);
    self->fullName.vftable = (void*)BaseFormComponent_vftable;

    return TESBoundObject_dtor(self);
}
}   // namespace ns_TESObjectARMO_dtor

// @f4 0x140331b70
namespace ns_TESObjectARMO_InitializeData {
// src: reasoned name unknown; kept as the placeholder.
// Resets an object's embedded armor instance data to a fresh default one, keeping the object's own reference.

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}

    long refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class TESObjectARMO
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData()
            : unk10(0), unk18(0), unk20(0), unk28(0), unk30(0), unk38(0), unk40(0), unk44(3.402823466e+38F),
              unk48(0), unk4c(0), unk50(0), unk54(0)
        {
        }
        virtual ~InstanceData();

        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        uint32_t unk40;
        float unk44;
        uint32_t unk48;
        uint32_t unk4c;
        uint32_t unk50;
        uint32_t unk54;
    };
};

struct Owner
{
    uint8_t unk000[0x98];
    uint16_t unk098;
    uint8_t unk09a[0x250 - 0x9a];
    TESObjectARMO::InstanceData instanceData;
    uint8_t unk2a8[0x2c0 - 0x2a8];
    void* unk2c0;

    void TESObjectARMO_InitializeData();
};

void Owner::TESObjectARMO_InitializeData()
{
    if (instanceData.refCount)
        _InterlockedDecrement(&instanceData.refCount);
    instanceData.~InstanceData();
    new (&instanceData) TESObjectARMO::InstanceData();
    _InterlockedIncrement(&instanceData.refCount);
    unk2c0 = 0;
    unk098 = 0;
}
}   // namespace ns_TESObjectARMO_InitializeData

// @f4 0x140331c10
namespace ns_TESObjectARMO_ClearData {
extern "C" void BGSTypedFormValuePair_Clear(void* self);

struct Cls {
    uint8_t unk00[0x250];
    void* vtable;
    long refCount;
};

extern "C" void TESObjectARMO_ClearData(Cls* self)
{
    void** obj = &self->vtable;
    void** vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[5])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[8])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[0xb])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(obj);
    BGSTypedFormValuePair_Clear(reinterpret_cast<uint8_t*>(obj) + 0x30);
    BGSTypedFormValuePair_Clear(reinterpret_cast<uint8_t*>(obj) + 0x38);
    if (self->refCount != 0) {
        _InterlockedDecrement(&self->refCount);
    }
}
}   // namespace ns_TESObjectARMO_ClearData

// @f4 0x140332610
namespace ns_TESObjectARMO_Copy {
uint64_t TESForm_CopyAllComponents();
uint64_t TESObjectARMO_CopyHelper(uint64_t, uint64_t);

void TESObjectARMO_Copy(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value151 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
        if (!(value151 != 0x1d)) {
            TESForm_CopyAllComponents();
            TESObjectARMO_CopyHelper(arg1, arg2);
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg2 + 0x2c0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x2c0) = value431;
        }
    }
}
}   // namespace ns_TESObjectARMO_Copy

// @f4 0x140332740
namespace ns_TESObjectARMO_CopyFromTemplate {
class TESForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* owner);
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};
} }

class TESForm : public BaseFormComponent
{
public:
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
    virtual BGSMod::Template::Items* Unk44();

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    BGSMod::Template::Items templateItems;  // 30
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
    uint64_t unk60;                         // 60
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
};

class TESRaceForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    struct ModelData
    {
        uint64_t unk00;  // 00
        uint64_t unk08;  // 08
        uint64_t unk10;  // 10
        uint64_t unk18;  // 18
        uint64_t unk20;  // 20
        uint64_t unk28;  // 28
        uint64_t unk30;  // 30
        uint64_t unk38;  // 38
    };

    ModelData unk08;  // 08
    ModelData unk48;  // 48
    ModelData unk88;  // 88
    ModelData unkC8;  // C8
};

class BGSEquipType : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

class TESDescription : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class TESObjectARMO :
    public TESBoundObject,
    public TESFullName,
    public TESRaceForm,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public TESBipedModelForm,
    public BGSEquipType,
    public BGSBipedObjectForm,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    void CopyFromTemplate();
    void CopyHelper(TESObjectARMO* source);

    uint64_t unk250;                // 250
    uint64_t unk258;                // 258
    uint64_t unk260;                // 260
    uint64_t unk268;                // 268
    uint64_t unk270;                // 270
    uint64_t unk278;                // 278
    uint64_t unk280;                // 280
    uint64_t unk288;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2A0;                // 2A0
    uint64_t unk2A8;                // 2A8
    uint64_t unk2B0;                // 2B0
    uint64_t unk2B8;                // 2B8
    TESObjectARMO* armorTemplate;   // 2C0
};

// Copies every component and the object template from the template armor, if this armor has one.
// src: PC_PDB_2019 0x140332740
void TESObjectARMO::CopyFromTemplate()
{
    if (armorTemplate) {
        TESRaceForm::CopyComponent(static_cast<TESRaceForm*>(armorTemplate));
        BGSDestructibleObjectForm::CopyComponent(static_cast<BGSDestructibleObjectForm*>(armorTemplate));
        BGSPickupPutdownSounds::CopyComponent(static_cast<BGSPickupPutdownSounds*>(armorTemplate));
        TESBipedModelForm::CopyComponent(static_cast<TESBipedModelForm*>(armorTemplate));
        BGSEquipType::CopyComponent(static_cast<BGSEquipType*>(armorTemplate));
        BGSBipedObjectForm::CopyComponent(static_cast<BGSBipedObjectForm*>(armorTemplate));
        BGSBlockBashData::CopyComponent(static_cast<BGSBlockBashData*>(armorTemplate));
        BGSKeywordForm::CopyComponent(static_cast<BGSKeywordForm*>(armorTemplate));
        TESDescription::CopyComponent(static_cast<TESDescription*>(armorTemplate));
        BGSInstanceNamingRulesForm::CopyComponent(static_cast<BGSInstanceNamingRulesForm*>(armorTemplate));
        templateItems.CopyComponent(armorTemplate->Unk44(), this);
        CopyHelper(armorTemplate);
    }
}
}   // namespace ns_TESObjectARMO_CopyFromTemplate

// @f4 0x140332900
namespace ns_TESObjectARMO_InitItemImpl {
// src: symbol map (TESFile)
class TESFile;

// The base of every form.  src: RTTI (TESForm), modding community (flags at 0x10, form id at 0x14)
class TESForm {
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFile)
    TESFile* GetFile(int index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_InitItem(TESForm* form);
void TESForm_SetInitialized(TESForm* form, bool value);

// src: RTTI (TESObjectARMA)
class TESObjectARMA : public TESForm {
};

// One armor addon of an armor.
struct Unknown_Addon {
    uint64_t unk00;
    TESObjectARMA* addon;
};

inline uint32_t Unknown_Min(uint32_t a, uint32_t b)
{
    return b < a ? b : a;
}

// A list of armor addons.
struct Unknown_AddonList {
    Unknown_Addon* Data() { return static_cast<Unknown_Addon*>(allocator.data); }

    void RemoveFast(uint32_t index)
    {
        uint32_t count = Unknown_Min(1u, base.size - index - 1);
        base.MoveItems(allocator.data, index, base.size - count, count, sizeof(Unknown_Addon));
        --base.size;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A component of the armor.
struct Unknown_Component {
    uint64_t unk00;
};

void BGSTypedFormValuePair_InitItem(Unknown_Component* component, TESForm* form);

// src: RTTI (TESObjectARMO)
class TESObjectARMO : public TESForm {
public:
    void CopyFromTemplate();
    void InitItemImpl();

    uint64_t unk18;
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
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    Unknown_Component unk280;
    Unknown_Component unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    Unknown_AddonList addons;
    TESObjectARMO* templateArmor;
};

// Resolves the template armor and the armor addons from their form ids, dropping addons that do not resolve.
void TESObjectARMO::InitItemImpl()
{
    if (!IsInitialized()) {
        BGSTypedFormValuePair_InitItem(&unk280, this);
        BGSTypedFormValuePair_InitItem(&unk288, this);
        if (templateArmor) {
            uint32_t id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(templateArmor));
            if (id) {
                AddCompileIndex(id, GetFile(-1));
                templateArmor = dynamic_cast<TESObjectARMO*>(TESForm_GetFormByNumericID(id));
            }
        }
        if (templateArmor) {
            if (!templateArmor->IsInitialized()) {
                TESForm_InitItem(templateArmor);
            }
            CopyFromTemplate();
        } else {
            for (uint32_t i = 0; i < addons.base.size; ++i) {
                uint32_t id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(addons.Data()[i].addon));
                AddCompileIndex(id, GetFile(-1));
                TESObjectARMA* addon = dynamic_cast<TESObjectARMA*>(TESForm_GetFormByNumericID(id));
                if (addon) {
                    addons.Data()[i].addon = addon;
                } else {
                    addons.RemoveFast(i);
                    --i;
                }
            }
        }
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace ns_TESObjectARMO_InitItemImpl

// @f4 0x140332ac0
namespace ns_TESObjectARMO_AddToBiped {
struct Object;
struct Inner;
struct Owner;

bool TESObjectARMA_UseModel(Object* object, void* context);
void TESObjectARMA_AddToBiped(Object* object, Owner* owner, void* extra, uint32_t flags);

struct Entry {
    uint16_t code;
    Object* object;
};

struct Table {
    Entry* items;
    uint64_t unk08;
    uint32_t count;
};

struct Inner {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    Table table;
};

struct EntryView {
    const Entry* pItems;
    EntryView(const Table& arTable) : pItems(arTable.items) {}
    const Entry& operator[](uint32_t auiIndex) const { return pItems[auiIndex]; }
};

struct Owner {
    Inner* inner;
};

void TESObjectARMO_AddToBiped(Owner* owner, void* context, void* extra, uint32_t flags, uint16_t target)
{
    Table* table = &owner->inner->table;
    uint16_t maxCode = 0;

    for (uint32_t i = 0; i < table->count; ++i)
    {
        const EntryView& kEntries = EntryView(owner->inner->table);
        Object* object = kEntries[i].object;
        if (object && TESObjectARMA_UseModel(object, context))
        {
            uint16_t code = table->items[i].code;
            if (code <= target && code > maxCode)
                maxCode = code;
            if (code == 0 || code == target)
                TESObjectARMA_AddToBiped(table->items[i].object, owner, extra, flags);
        }
    }

    if (maxCode == 0 || maxCode == target)
        return;

    for (uint32_t i = 0; i < table->count; ++i)
    {
        const EntryView& kEntries = EntryView(owner->inner->table);
        Object* object = kEntries[i].object;
        if (object && TESObjectARMA_UseModel(object, context) && table->items[i].code == maxCode)
            TESObjectARMA_AddToBiped(table->items[i].object, owner, extra, flags);
    }
}
}   // namespace ns_TESObjectARMO_AddToBiped

// @f4 0x140332c00
namespace ns_TESObjectARMO_BuildDefaultModelList {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_NONE = -1
};

class EnchantmentItem;
class BGSMaterialSwap;
class BGSBlockBashData;
class BGSKeywordForm;

class TESObjectARMA
{
public:
    const char* GetBipedModel(SEX aeSex);
};

class TESObjectARMO : public TESForm
{
public:
    struct ArmorAddon
    {
        uint16_t usIndex;

        TESObjectARMA* pArmorAddon;
    };

    TESObjectARMA* GetAddon(uint32_t index) const
    {
        return static_cast<ArmorAddon*>(ModelArray.data)[index].pArmorAddon;
    }

    void BuildDefaultModelList(BSSimpleList<char const*>& arList, SEX aeSex);

    // The base component sizes and offsets are known. Their internals are
    // unused by the model lookup and are represented as opaque subobjects.
    struct BoundData
    {
        int16_t minimum[3];
        int16_t maximum[3];
    };
    BoundData bounds;
    std::aligned_storage<32, 8>::type objectTemplate;
    std::aligned_storage<16, 8>::type previewTransform;
    std::aligned_storage<8, 8>::type soundTagComponent;
    std::aligned_storage<16, 8>::type fullName;
    std::aligned_storage<16, 8>::type raceForm;
    std::aligned_storage<24, 8>::type enchantableForm;
    std::aligned_storage<16, 8>::type destructibleObject;
    std::aligned_storage<24, 8>::type pickupPutdownSounds;
    std::aligned_storage<264, 8>::type bipedModelForm;
    std::aligned_storage<16, 8>::type equipType;
    std::aligned_storage<16, 8>::type bipedObjectForm;
    std::aligned_storage<24, 8>::type blockBashData;
    std::aligned_storage<32, 8>::type keywordForm;
    std::aligned_storage<24, 8>::type description;
    std::aligned_storage<16, 8>::type instanceNamingRules;

    struct InstanceData
    {
        std::aligned_storage<16, 8>::type instanceBase;
        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* enchantments;
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* materialSwaps;
        BGSBlockBashData* blockBashData;
        BGSKeywordForm* keywords;
        void* damageTypes;
        void* actorValues;
        float weight;
        float colorRemappingIndex;
        uint32_t value;
        uint32_t health;
        uint32_t staggerRating;
        uint16_t rating;
        uint16_t index;
    };
    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* armorTemplate;
    std::aligned_storage<24, 8>::type attachParents;
};

static_assert(offsetof(TESObjectARMO, ModelArray) == 0x2a8, "Armor model array offset");

static_assert(sizeof(TESObjectARMO) == 0x2e0, "Armor object size");

struct ModelListNode : public BSSimpleList<const char*>
{
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    explicit ModelListNode(const char* item)
    {
        m_item = item;
        m_pkNext = nullptr;
    }
};

__forceinline void AddModelToList(BSSimpleList<const char*>& arList, const char* apModel)
{
    if (!apModel)
        return;

    if (arList.m_item)
    {
        ModelListNode* pNode = new ModelListNode(arList.m_item);
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
        arList.m_item = apModel;
    }
    else
    {
        arList.m_item = apModel;
    }
}

// Build the default armor model list for one sex or for both.
void TESObjectARMO::BuildDefaultModelList(BSSimpleList<const char*>& arList, SEX aeSex)
{
    for (uint32_t i = 0; i < ModelArray.size; ++i)
    {
        if (aeSex != SEX_NONE)
        {
            AddModelToList(arList, GetAddon(i)->GetBipedModel(aeSex));
        }
        else
        {
            AddModelToList(arList, GetAddon(i)->GetBipedModel(SEX_MALE));
            AddModelToList(arList, GetAddon(i)->GetBipedModel(SEX_FEMALE));
        }
    }
}
}   // namespace ns_TESObjectARMO_BuildDefaultModelList

// @f4 0x140332db0
namespace ns_TESObjectARMO_UseArmor {
struct ChildEntry {
    uint64_t unk00;
    void* item;
};

struct ChildList {
    uint8_t unk00[0x2a8];
    ChildEntry* entries;
    uint8_t unk2b0[0x8];
    uint32_t count;
};

bool TESObjectARMA_UseModel(void* item, void* arg);

bool TESObjectARMO_UseArmor(ChildList* list, void* arg)
{
    bool found = false;
    for (uint32_t i = 0; i < list->count && !found; ++i) {
        void* item = list->entries[i].item;
        if (item != 0 && TESObjectARMA_UseModel(item, arg)) {
            found = true;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace ns_TESObjectARMO_UseArmor

// @f4 0x140332e20
namespace ns_TESObjectARMO_UseModel {
struct ArmorInstanceEntry {
  void *key;
  void *instance;
};
extern bool TESObjectARMA_UseModel(void *instance, void *context);
// src: reasoned — tests an indexed armor instance using the supplied context.
bool TestIndexedArmorInstance(const void *armor, void *context,
                              uint32_t index) {
  ArmorInstanceEntry *entries = *reinterpret_cast<ArmorInstanceEntry *const *>(
      static_cast<const uint8_t *>(armor) + 0x2A8);
  void *instance = entries[index].instance;
  return instance && TESObjectARMA_UseModel(instance, context);
}
}   // namespace ns_TESObjectARMO_UseModel

// @f4 0x140332e60
namespace ns_TESObjectARMO_GetShield {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x1e0];
    Base m_base;
};

void TESObjectARMO_GetShield(Obj* self) { self->m_base.target(); }
}   // namespace ns_TESObjectARMO_GetShield

// @f4 0x140332e80
namespace ns_TESObjectARMO_GetDefaultKeyword {
// TESObjectARMO_GetDefaultKeyword: the pointer at +0x758 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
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
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    void*    value;  // 758
};

Inner* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* TESObjectARMO_GetDefaultKeyword()
{
    return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
}
}   // namespace ns_TESObjectARMO_GetDefaultKeyword

// @f4 0x140332ea0
namespace ns_TESObjectARMO_Protects {
class ActorValueInfo
{
public:
    char pad00[0x170];
    int eAVType;            // 0x170
};

class TESRace
{
public:
    char pad00[0x4d8];
    const ActorValueInfo* pSlotAVs[32];     // 0x4d8
};

class BGSBipedObjectForm
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool HasPartOf(uint32_t aiSlot) const;
    char pad08[0x10 - 8];
};

class TESObjectARMO
{
public:
    char pad00[0x80];
    TESRace* pRace;                         // 0x80
    char pad88[0x1e0 - 0x88];
    BGSBipedObjectForm bipedObjectData;     // 0x1e0
    bool Protects(const ActorValueInfo& arCondition, bool abOnly) const;
};

// src: PC_PDB_2019 0x140332ea0
bool TESObjectARMO::Protects(const ActorValueInfo& arCondition, bool abOnly) const
{
    bool bFound = false;
    bool bOther = false;
    TESRace* pRaceForm = pRace;
    if (pRaceForm && arCondition.eAVType == 5)
    {
        for (int i = 0; i < 32u; ++i)
        {
            if (!abOnly)
            {
                if (bFound)
                    break;
            }
            else if (bOther)
                break;
            if (bipedObjectData.HasPartOf(i) && i < 32 && pRaceForm->pSlotAVs[i])
            {
                if (pRaceForm->pSlotAVs[i] == &arCondition)
                {
                    bFound = true;
                }
                else
                {
                    bFound = false;
                    bOther = true;
                }
            }
        }
    }
    return bFound;
}
}   // namespace ns_TESObjectARMO_Protects

// @f4 0x140332f70
namespace ns_TESObjectARMO_GetDesirability {
// src: RTTI for TESObjectARMO and public TESForm virtual slot 73,
// GetDesirability.
float GetArmorDesirability(const void *armor, void *instance,
                           const void *user) {
  if (user && *(static_cast<const uint8_t *>(user) + 0x1A) == 65) {
    typedef float (*GetDesirability)(const void *, void *, const void *);
    GetDesirability *methods = *static_cast<GetDesirability *const *>(user);
    return methods[73](user, instance, armor);
  }
  return static_cast<float>(*reinterpret_cast<const uint16_t *>(
      static_cast<const uint8_t *>(armor) + 0x2A4));
}
}   // namespace ns_TESObjectARMO_GetDesirability

// @f4 0x140332fb0
namespace ns_ModKeywords_TESObjectARMO {
void BGSKeywordForm_ModKeywords();

void ModKeywords_TESObjectARMO(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace ns_ModKeywords_TESObjectARMO

// @f4 0x140332fc0
namespace ns_ModDamageTypes {
extern "C" void BGSTypedFormValuePair_ModValues(void* self, void* a, void* b, void* c, uint8_t d);

struct Cls {
    uint8_t unk00[0x30];
};

extern "C" void ModDamageTypes(Cls* self, void* a, void* b, uint8_t c)
{
    void** vtbl = *reinterpret_cast<void***>(b);
    typedef void* (__fastcall *Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtbl[0x2b8 / 8])(b);
    void* r9 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x30);
    BGSTypedFormValuePair_ModValues(reinterpret_cast<uint8_t*>(self) + 0x30, a, b, r9, c);
}
}   // namespace ns_ModDamageTypes

// @f4 0x140333020
namespace ns_GetDamageTypes {
struct GetDamageTypes_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    void*    value; // 0x08
};

// Reasoned: reports the object at 0x30 as a kind-3 result.
struct GetDamageTypes_Object
{
    bool GetDamageTypes(GetDamageTypes_Result* result) const;

    uint8_t unk00[0x30];
    void*   value; // 0x30
};

bool GetDamageTypes_Object::GetDamageTypes(GetDamageTypes_Result* result) const
{
    void* v = value;
    result->kind = 3;
    result->value = v;
    return true;
}
}   // namespace ns_GetDamageTypes

// @f4 0x140333040
namespace ns_ModActorValues {
class Arg2;
struct Object;
struct Result0;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual Result0* V87();
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
};

struct Result0
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void BGSTypedFormValuePair_ModValues(void*, unsigned __int64, Arg2*, unsigned __int64, unsigned char);

void ModActorValues(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned char auiArg3)
{
	Result0* r0 = apArg2->V87();
	BGSTypedFormValuePair_ModValues(&apThis->k38, auiArg1, apArg2, r0->u38, (unsigned char)((unsigned char)auiArg3));
}
}   // namespace ns_ModActorValues

// @f4 0x1403330a0
namespace ns_GetActorValues {
struct GetActorValues_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    void*    value; // 0x08
};

// Reasoned: reports the object at 0x38 as a kind-3 result.
struct GetActorValues_Object
{
    bool GetActorValues(GetActorValues_Result* result) const;

    uint8_t unk00[0x38];
    void*   value; // 0x38
};

bool GetActorValues_Object::GetActorValues(GetActorValues_Result* result) const
{
    void* v = value;
    result->kind = 3;
    result->value = v;
    return true;
}
}   // namespace ns_GetActorValues

// @f4 0x1403330c0
namespace ns_ModEnchantments_TESObjectARMO {
void EnchantmentItem_ModEnchantments();

void ModEnchantments_TESObjectARMO(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}
}   // namespace ns_ModEnchantments_TESObjectARMO

// @f4 0x1403330d0
namespace ns_ModMaterialSwaps_TESObjectARMO {
void BGSMaterialSwap_ModMaterialSwaps();

void ModMaterialSwaps_TESObjectARMO(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}
}   // namespace ns_ModMaterialSwaps_TESObjectARMO

// @f4 0x1403330e0
namespace ns_ModBlockBashImpactData {
void BGSBlockBashData_ModBlockBashImpactData();

void ModBlockBashImpactData(void)
{
    BGSBlockBashData_ModBlockBashImpactData();
    return;
}
}   // namespace ns_ModBlockBashImpactData

// @f4 0x1403330f0
namespace ns_ModBlockBashMaterial {
void BGSBlockBashData_ModBlockBashMaterial();

void ModBlockBashMaterial(void)
{
    BGSBlockBashData_ModBlockBashMaterial();
    return;
}
}   // namespace ns_ModBlockBashMaterial

// @f4 0x140333100
namespace ns_ModfWeight {
extern "C" float BGSMod_Property_Mod_StepValue_float(void* a, float b, float c, uint8_t d);

struct Cls {
    uint8_t unk00[0x40];
    float unk40;
};

extern "C" void ModfWeight(Cls* self, void* a, void* b, uint8_t c)
{
    float xmm2;
    if (b != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(b);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x2b8 / 8])(b);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(b);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x2b8 / 8])(b);
            xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r2) + 0x40);
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float xmm1 = self->unk40;
    float result = BGSMod_Property_Mod_StepValue_float(a, xmm1, xmm2, c);
    self->unk40 = result;
}
}   // namespace ns_ModfWeight

// @f4 0x140333180
namespace ns_GetfWeight {
struct GetfWeight_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x40 as a kind-0 result.
struct GetfWeight_Object
{
    bool GetfWeight(GetfWeight_Result* result) const;

    uint8_t unk00[0x40];
    float   value; // 0x40
};

bool GetfWeight_Object::GetfWeight(GetfWeight_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace ns_GetfWeight

// @f4 0x1403331a0
namespace ns_ModuiValue {
struct LinkedHandleOwner {
    uint8_t unknown00[0x48];
    uint32_t handle;
};

class LinkedHandleSource
{
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual LinkedHandleOwner* GetLinkedOwner();  // slot 87
};

uint32_t BGSMod_Property_Mod_StepValue_int(void* table, uint32_t oldHandle, uint32_t newHandle, bool flag);

// src: reasoned name (replaces the owner's handle with the one the source links to, or none)
void UpdateLinkedHandle(LinkedHandleOwner* owner, void* table, LinkedHandleSource* source, bool flag)
{
    uint32_t newHandle = source && source->GetLinkedOwner() ? source->GetLinkedOwner()->handle : 0;
    owner->handle = BGSMod_Property_Mod_StepValue_int(table, owner->handle, newHandle, flag);
}
}   // namespace ns_ModuiValue

// @f4 0x140333220
namespace ns_GetuiValue {
struct GetuiValue_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports the value at 0x48 as a kind-1 result.
struct GetuiValue_Object
{
    bool GetuiValue(GetuiValue_Result* result) const;

    uint8_t  unk00[0x48];
    uint32_t value; // 0x48
};

bool GetuiValue_Object::GetuiValue(GetuiValue_Result* result) const
{
    uint32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace ns_GetuiValue

// @f4 0x140333240
namespace ns_ModuiHealth {
struct ValueData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint32_t unknown48;
    int32_t value;
};

struct ValueSource
{
    typedef ValueData* (*GetData)(ValueSource*);
    GetData* virtualFunctions;

    ValueData* GetValueData() { return virtualFunctions[87](this); }
};

struct ValueModifier;
int32_t BGSMod_Property_Mod_StepValue_int(const ValueModifier* modifier, int32_t value, int32_t sourceValue,
    uint8_t rank);

void ModuiHealth(ValueData* target, const ValueModifier* modifier, ValueSource* source,
    uint8_t rank)
{
    int32_t sourceValue = source && source->GetValueData() ? source->GetValueData()->value : 0;
    target->value = BGSMod_Property_Mod_StepValue_int(modifier, target->value, sourceValue, rank);
}
}   // namespace ns_ModuiHealth

// @f4 0x1403332c0
namespace ns_GetuiHealth {
struct GetuiHealth_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports the value at 0x4c as a kind-1 result.
struct GetuiHealth_Object
{
    bool GetuiHealth(GetuiHealth_Result* result) const;

    uint8_t  unk00[0x4c];
    uint32_t value; // 0x4c
};

bool GetuiHealth_Object::GetuiHealth(GetuiHealth_Result* result) const
{
    uint32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace ns_GetuiHealth

// @f4 0x1403332e0
namespace ns_ModusRating {
struct Data
{
    char pad00[0x54];
    uint16_t value;                 // 0x54
};

class Source
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual Data* GetData();      // 0x2b8
};

uint16_t BGSMod_Property_Mod_StepValue_int(void* a, uint32_t current, uint32_t other, uint32_t flag);

struct Holder
{
    char pad00[0x54];
    uint16_t value;                 // 0x54

    void ModusRating(void* a, Source* source, uint8_t flag);
};

void Holder::ModusRating(void* a, Source* source, uint8_t flag)
{
    uint16_t other;
    if (source && source->GetData())
        other = source->GetData()->value;
    else
        other = 0;
    value = BGSMod_Property_Mod_StepValue_int(a, value, other, flag);
}
}   // namespace ns_ModusRating

// @f4 0x140333360
namespace ns_GetusRating {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct SourceStruct
{
    uint8_t unk00[0x54];
    uint16_t unk54;
};

extern "C" uint8_t GetusRating(SourceStruct* self, TargetStruct* out)
{
    uint16_t val = self->unk54;

    out->unk00 = 1;
    out->unk08 = val;

    return 1;
}
}   // namespace ns_GetusRating

// @f4 0x140333380
namespace ns_ModusIndex {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t BGSMod_Property_Mod_StepValue_int(uint64_t, uint64_t, uint64_t, uint64_t);

void ModusIndex(int64_t argument1,uint64_t argument2,int64_t *argument3,uint8_t argument4)

{
  uint16_t value1;
  int64_t value2;

  if (argument3 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
    if (value2 != 0) {
      value2 = (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
      value1 = *(uint16_t *)(value2 + 0x56);
      goto finish;
    }
  }
  value1 = 0;
finish:
  value1 = (uint16_t)(BGSMod_Property_Mod_StepValue_int((uint64_t)(argument2),(uint64_t)(*(uint16_t *)(argument1 + 0x56)),(uint64_t)(value1),(uint64_t)(argument4)));
  *(uint16_t *)(argument1 + 0x56) = value1;
  return;
}
}   // namespace ns_ModusIndex

// @f4 0x140333400
namespace ns_GetusIndex {
struct TargetData
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct SourceData
{
    uint8_t unk00[0x56];
    uint16_t unk56;
};

extern "C" uint8_t GetusIndex(SourceData* self, TargetData* out)
{
    uint16_t val = self->unk56;

    out->unk00 = 1;
    out->unk08 = val;

    return 1;
}
}   // namespace ns_GetusIndex

// @f4 0x140333420
namespace ns_ModfColorRemappingIndex_TESObjectARMO {
// Blends one float property of the owner with the same property of the render source's loaded data.
struct LoadedData {
    char unk00[0x44];
    float alpha;               // 0x44
};

// Virtual interface of the render source: only the getter at vtable offset 0x2b8 is used here.
struct RenderSource {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual LoadedData* getData();
};

struct AlphaTarget {
    char unk00[0x44];
    float alpha;               // 0x44

    void ModfColorRemappingIndex_TESObjectARMO(void* target, RenderSource* source, bool clamp);
};

float BGSMod_Property_Mod_StepValue_float(void* target, float current, float limit, bool clamp);

void AlphaTarget::ModfColorRemappingIndex_TESObjectARMO(void* target, RenderSource* source, bool clamp)
{
    this->alpha = BGSMod_Property_Mod_StepValue_float(target, this->alpha,
                                (source != 0 && source->getData() != 0) ? source->getData()->alpha : 0.0f,
                                clamp);
}
}   // namespace ns_ModfColorRemappingIndex_TESObjectARMO

// @f4 0x1403334a0
namespace ns_GetfColorRemappingIndex_TESObjectARMO {
struct GetfColorRemappingIndex_TESObjectARMO_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x44 as a kind-0 result.
struct GetfColorRemappingIndex_TESObjectARMO_Object
{
    bool GetfColorRemappingIndex_TESObjectARMO(GetfColorRemappingIndex_TESObjectARMO_Result* result) const;

    uint8_t unk00[0x44];
    float   value; // 0x44
};

bool GetfColorRemappingIndex_TESObjectARMO_Object::GetfColorRemappingIndex_TESObjectARMO(GetfColorRemappingIndex_TESObjectARMO_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace ns_GetfColorRemappingIndex_TESObjectARMO

// @f4 0x1403334c0
namespace ns_TESObjectARMO_lambda_34395131_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectARMO_lambda_34395131_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESObjectARMO_lambda_34395131_ctor

// @f4 0x1403334d0
namespace ns_TESObjectARMO_lambda_34395131_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMO_lambda_34395131_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMO_lambda_34395131_operator_call

// @f4 0x140333550
namespace ns_TESObjectARMO_lambda_c08968f6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMO_lambda_c08968f6_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMO_lambda_c08968f6_operator_call

// @f4 0x1403335d0
namespace ns_TESObjectARMO_lambda_c7627856_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMO_lambda_c7627856_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMO_lambda_c7627856_operator_call

// @f4 0x140333660
namespace ns_TESObjectARMO_lambda_cf880af0_operator_call {
struct ObjectTarget
{
    void* unknown000;
};

struct Object
{
    ObjectTarget* unknown000;
    ObjectTarget* unknown008;
};

struct Source
{
    uint8_t unknown000[0xc2];
    uint8_t unknown0c2;
};

struct Indexed
{
    uint8_t unknown000[8];
    uint32_t index;
};

typedef void (*DispatchHandler)(void*, Indexed*, void*, void*);

struct HandlerEntry
{
    DispatchHandler handler;
    uint8_t unknown008[0x28];
};

extern HandlerEntry BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[];

int TESObjectARMO_lambda_cf880af0_operator_call(Object* object, Source* source, Indexed* indexed, void* context)
{
    if (source == NULL || source->unknown0c2 == 0 || source->unknown0c2 == 0x1d)
    {
        uint32_t selector = indexed->index & 0x7ff;
        if (selector < 0xe)
        {
            DispatchHandler handler = BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[selector].handler;
            if (handler != NULL)
            {
                handler(object->unknown000->unknown000, indexed, object->unknown008->unknown000, context);
            }
        }
    }
    return 1;
}
}   // namespace ns_TESObjectARMO_lambda_cf880af0_operator_call

// @f4 0x1403336f0
namespace ns_TESObjectARMO_lambda_ba64cfdf_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_ba64cfdf_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESObjectARMO_lambda_ba64cfdf_operator_call

// @f4 0x140333740
namespace ns_TESObjectARMO_lambda_ba64cfdf_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_ba64cfdf_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESObjectARMO_lambda_ba64cfdf_helper_func_cdecl

// @f4 0x1403337c0
namespace ns_TESObjectARMO_lambda_8a4aac9b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectARMO_lambda_8a4aac9b_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESObjectARMO_lambda_8a4aac9b_operator_call

// @f4 0x1403337e0
namespace ns_TESObjectARMO_lambda_8a4aac9b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectARMO_lambda_8a4aac9b_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESObjectARMO_lambda_8a4aac9b_helper_func_cdecl

// @f4 0x140333830
namespace ns_TESObjectARMO_lambda_174d3e14_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_174d3e14_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESObjectARMO_lambda_174d3e14_operator_call

// @f4 0x140333880
namespace ns_TESObjectARMO_lambda_174d3e14_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_174d3e14_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESObjectARMO_lambda_174d3e14_helper_func_cdecl

// @f4 0x140333910
namespace ns_TESObjectARMO_lambda_f58185c5_operator_call {
struct ConditionEntry {
    uint64_t unk00;
    uint32_t flags;
};

struct TESForm {
    uint8_t unk00[0xc2];
    uint8_t subType;
};

typedef void (*ConditionHandler)(void* first, ConditionEntry* entry, void* second, uint8_t flag);

struct HandlerInfo {
    ConditionHandler handler;
    uint8_t unk08[0x28];
};

extern HandlerInfo BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[];

struct HandlerArgs {
    void** first;
    void** second;
};

struct ConditionVisitor {
    int32_t* mode;
    bool* sawFirst;
    bool* sawSecond;
    HandlerArgs* args;
    TESForm** form;
    uint8_t* flag;
};

// Records which group the entry is in and runs its handler when it matches the mode.
uint32_t TESObjectARMO_lambda_f58185c5_operator_call(ConditionVisitor* visitor, ConditionEntry* entry) {
    if (*visitor->mode != 3) {
        uint32_t group = (entry->flags >> 11) & 3;
        if (group == 1) {
            *visitor->sawFirst = true;
        } else if (group == 2) {
            *visitor->sawSecond = true;
        }
    }
    int32_t mode = *visitor->mode;
    if (mode == 3 || static_cast<int32_t>((entry->flags >> 11) & 3) == mode) {
        uint8_t flag = *visitor->flag;
        TESForm* form = *visitor->form;
        HandlerArgs* args = visitor->args;
        if (!form || form->subType == 0 || form->subType == 0x1d) {
            uint32_t index = entry->flags & 0x7ff;
            if (index < 14) {
                ConditionHandler handler = BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[index].handler;
                if (handler) {
                    handler(*args->first, entry, *args->second, flag);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_TESObjectARMO_lambda_f58185c5_operator_call

// @f4 0x1403339e0
namespace ns_TESObjectARMO_lambda_60d6435b_operator_call {
namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }
namespace BGSMod { namespace Attachment {
    class Mod {
    public:
        char QPriority() const { return reinterpret_cast<const char*>(this)[0xc5]; }
    };
} }

template<class T>
class BSScrapArray : protected BSScrapArrayAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
    bool Insert(unsigned int i, const T& item) {
        if (!InsertUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), data, QAllocSize(), i, sizeof(T)))
            return false;
        new (static_cast<T*>(data) + i) T(item);
        return true;
    }
};

// src: PC_PDB_2019 0x1403339e0 (TESObjectARMO priority-collecting lambda)
struct ArmorModPriorityCollector {
    BSScrapArray<char>& priorities;
    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod& mod, unsigned int) const;
};

BSContainer::ForEachResult ArmorModPriorityCollector::operator()(const BGSMod::Attachment::Mod& mod, unsigned int) const
{
    const char priority = mod.QPriority();
    unsigned int i = 0;
    while (i < priorities.size) {
        char existing = priorities[i];
        if (existing == priority)
            i = UINT32_MAX;
        else if (existing > priority)
            break;
        else
            ++i;
    }
    if (i != UINT32_MAX)
        priorities.Insert(i, priority);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectARMO_lambda_60d6435b_operator_call

// @f4 0x140333ab0
namespace ns_TESObjectARMO_lambda_f59740d4_operator_call {
extern "C" void BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(void* self, void* param);

struct TESObjectARMO_lambda_f59740d4_operator_call_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t TESObjectARMO_lambda_f59740d4_operator_call(TESObjectARMO_lambda_f59740d4_operator_call_Struct* self, uint8_t* param_rdx, void* param_r8, uint8_t param_r9b)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (param_rdx[0xc5] != val)
        {
            return 1;
        }
    }

    *self->unk10 = param_rdx;
    *self->unk18 = param_r9b;
    BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(param_rdx + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return 1;
}
}   // namespace ns_TESObjectARMO_lambda_f59740d4_operator_call

// @f4 0x140333ba0
namespace ns_TESObjectARMO_lambda_42a667ec_operator_call {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(WorkSection* section, void* context);

int TESObjectARMO_lambda_42a667ec_operator_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace ns_TESObjectARMO_lambda_42a667ec_operator_call

// @f4 0x140333c40
namespace ns_TESObjectARMO_lambda_aed367fd_operator_call {
// addr: 0x140333c40
// src: reasoned

struct TESForm
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target
{
    int TESObjectARMO_lambda_60d6435b_operator_call(TESForm* form, uint8_t value);
};

struct VisitContext
{
    bool* skipFlagged;
    Target* target;

    int Visit(TESForm* form, const Entry* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->TESObjectARMO_lambda_60d6435b_operator_call(form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int TESObjectARMO_lambda_aed367fd_operator_call(const Entry* entry);
};

int EntryVisitor::TESObjectARMO_lambda_aed367fd_operator_call(const Entry* entry)
{
    int result = 1;
    TESForm* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace ns_TESObjectARMO_lambda_aed367fd_operator_call

// @f4 0x140333cc0
namespace ns_TESObjectARMO_lambda_714ba34b_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int TESObjectARMO_lambda_42a667ec_operator_call(void* object, void* found, uint32_t* source);

int TESObjectARMO_lambda_714ba34b_operator_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return TESObjectARMO_lambda_42a667ec_operator_call(*object, found, source);
    return 1;
}
}   // namespace ns_TESObjectARMO_lambda_714ba34b_operator_call

// @f4 0x140333d90
namespace ns_BGSMod_Property_Mod_Apply_unsigned_short {
extern "C" int BGSMod_Property_Mod_StepValue_int(void* object, uint32_t value, uint32_t other, bool flag);

// src: reasoned name — recomputes a 16-bit coordinate from the object grid state.
void BGSMod_Property_Mod_Apply_unsigned_short(void* object, uint16_t* value, uint16_t* other, bool flag)
{
    *value = (uint16_t)BGSMod_Property_Mod_StepValue_int(object, *value, *other, flag);
}
}   // namespace ns_BGSMod_Property_Mod_Apply_unsigned_short

// @f4 0x140333db0
namespace ns_BGSMod_Property_Mod_Apply_int {
struct Arg2;
struct Arg1;

struct Arg2
{
	unsigned int u0;
};

struct Arg1
{
	unsigned int u0;
};

unsigned int BGSMod_Property_Mod_StepValue_int(unsigned __int64, unsigned int, unsigned int);

void BGSMod_Property_Mod_Apply_int(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	unsigned int r0 = BGSMod_Property_Mod_StepValue_int(auiArg0, apArg1->u0, apArg2->u0);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned int)v0;
}
}   // namespace ns_BGSMod_Property_Mod_Apply_int

// @f4 0x140333dd0
namespace ns_BGSMod_Property_Mod_Apply_float {
float BGSMod_Property_Mod_StepValue_float(uint64_t, float, float);

float BGSMod_Property_Mod_Apply_float(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg3);
    const float value2 = *reinterpret_cast<const float*>(arg2);
    const float callResult1 = BGSMod_Property_Mod_StepValue_float(arg1, value2, value1);
    *reinterpret_cast<float*>(arg2) = callResult1;
    return callResult1;
}
}   // namespace ns_BGSMod_Property_Mod_Apply_float

// @f4 0x140333e50
namespace ns_BSTArray_CopyTo_BGSMaterialSwap {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_BGSMaterialSwap(const Unknown_Array* source, Unknown_Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_BGSMaterialSwap

// @f4 0x140333fe0
namespace ns_BSTArray_CopyTo_EnchantmentItem {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_EnchantmentItem(const Unknown_Array* source, Unknown_Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_EnchantmentItem

// @f4 0x140334170
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_60d6435b {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_60d6435b(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_60d6435b

// @f4 0x1403341a0
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f59740d4 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f59740d4(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f59740d4

// @f4 0x1403341d0
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_42a667ec {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_42a667ec(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_42a667ec

// @f4 0x1403341f0
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_818ab99c {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_818ab99c(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_818ab99c

// @f4 0x140334210
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable {
    uint8_t* payload;
    uint32_t length;
    uint32_t unk0c;
};

struct TableEntry {
    uint32_t formId;
    uint32_t unk04;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

int TESObjectARMO_lambda_42a667ec_operator_call(void* context, void* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(void* object, void* contextPtr)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)contextPtr;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (TESObjectARMO_lambda_42a667ec_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b

// @f4 0x1403342e0
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd {
struct TESForm
{
    void* methods;
    void* sourceFiles;
    uint32_t flags;

    bool IsExcluded() const { return (static_cast<uint8_t>(flags >> 7) & 1) != 0; }
};

struct SerializedForm
{
    uint32_t id;
    uint8_t kind;
    uint8_t state;
    bool skip;
};

struct BlockHeader
{
    uint32_t length : 24;
    uint32_t kind : 8;
};

struct FormBlock
{
    const uint8_t* bytes;
    uint32_t headerOffset;

    void GetForms(const SerializedForm*& forms, uint32_t& count) const
    {
        if (bytes)
        {
            const BlockHeader* header = reinterpret_cast<const BlockHeader*>(bytes + headerOffset);
            if (header)
            {
                uint32_t dataOffset = 0;
                uint32_t index = 0;
                do
                {
                    if (header->kind == 0)
                    {
                        forms = reinterpret_cast<const SerializedForm*>(bytes + dataOffset);
                        count = header->length / sizeof(SerializedForm);
                        return;
                    }
                    if (header->kind == 0xff)
                        break;
                    dataOffset += header->length;
                    ++header;
                    ++index;
                } while (index < 1);
            }
        }
        forms = 0;
        count = 0;
    }
};

struct FormFilter
{
    const bool* excludeFlagged;
    void* result;
};

struct FormData
{
    void* owner;
    void* storage;
    void* metadata;
    FormBlock* block;
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);
uint32_t TESObjectARMO_lambda_60d6435b_operator_call(void* result, TESForm* form, uint8_t kind);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(const FormData* data, FormFilter* const* filter)
{
    if (data->block)
    {
        const SerializedForm* forms;
        uint32_t count;
        data->block->GetForms(forms, count);
        for (uint32_t index = 0; index < count; ++index)
        {
            const SerializedForm& entry = forms[index];
            TESForm* form = BGSObjectInstanceExtra_GetModFromID(entry.id);
            if (form)
            {
                FormFilter* settings = *filter;
                if (!entry.skip && (!*settings->excludeFlagged || !form->IsExcluded()))
                {
                    if (TESObjectARMO_lambda_60d6435b_operator_call(settings->result, form, entry.kind) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd

// @f4 0x140334880
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_f58185c5 {
struct RecordTable {
    uint8_t* payload;
    uint32_t length;
    uint32_t unk0c;
};

struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
};

int TESObjectARMO_lambda_f58185c5_operator_call(void* context, TableEntry* entry);

int BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(RecordTable* table, void* context)
{
    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = TESObjectARMO_lambda_f58185c5_operator_call(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_f58185c5

// @f4 0x140334970
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")
namespace ns_TESForm_InitItemTT_TESObjectARMO {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectARMO_DEFINED
#define F4_FORM_REFERENCE_TESObjectARMO_DEFINED
class TESObjectARMO : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESObjectARMO(FormReference<TESObjectARMO>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectARMO*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESObjectARMO
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")

// @f4 0x140334a00
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_ctor

// @f4 0x140334a20
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ctor

// @f4 0x140334a40
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_ctor

// @f4 0x140334a90
namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_TESObjectARMO_29_vftable[];
extern unsigned char ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_vftable[];

uint64_t ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_TESObjectARMO_29_vftable);
    IFormFactory_RegisterFormFactory(0x1d, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_ctor

// @f4 0x140334ae0
namespace ns_ConcreteFormFactory_TESObjectARMO_29_ctor {
class TESForm;
class TESObjectARMO;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMO, 29>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(29, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMO_29_ctor

// @f4 0x140334bd0
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_dtor {
struct BGSMaterialSwap;  // BGSMaterialSwap
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMaterialSwapPtrArray::BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_dtor

// @f4 0x140334c10
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_dtor {
struct EnchantmentItem;  // EnchantmentItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EnchantmentItemPtrArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_dtor

// @f4 0x140334c50
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_dtor {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectARMO_ArmorAddonArray::BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_dtor

// @f4 0x140334cc0
namespace ns_ConcreteFormFactory_TESObjectARMO_29_dtor {
class TESForm;
class TESObjectARMO;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(29);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMO_29_dtor

// @f4 0x140334d20
namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESObjectARMO {
// addr: 0x140334d20
// src: reasoned name — compares a stored name with an optional name, ignoring case.

bool BGSMod_Property_Bridge_Entry_operator_eq_TESObjectARMO(const void *object, const char *name) {
  const char *stored = *reinterpret_cast<const char *const *>(
      static_cast<const uint8_t *>(object) + 0x10);
  return (stored && name) ? (_stricmp(stored, name) == 0) : false;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESObjectARMO

// @f4 0x140334dc0
namespace ns_TESForm_DefaultFormIDResolver_TESObjectARMO_operator_call {
// src: RTTI
class TESObjectARMO : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESObjectARMO.
TESObjectARMO* TESForm_DefaultFormIDResolver_TESObjectARMO_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESObjectARMO*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESObjectARMO_operator_call

// @f4 0x140334df0
namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESObjectARMO {
typedef void (*Callback)(void* a, void* b, void* c, bool d);

struct Holder {
    Callback callback;
    void BGSMod_Property_Bridge_Entry_operator_call_TESObjectARMO(void* a, void* b, void* c, bool d);
};

void Holder::BGSMod_Property_Bridge_Entry_operator_call_TESObjectARMO(void* a, void* b, void* c, bool d)
{
    if (callback)
        callback(a, b, c, d);
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESObjectARMO

// @f4 0x140334ef0
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140334f70
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_EnchantmentItem_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140334ff0
namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_scalar_deleting_dtor {
class TESObjectARMO;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

typedef ConcreteFormFactory<TESObjectARMO, 0x1d> ArmorFormFactory;

ArmorFormFactory* ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_scalar_deleting_dtor(ArmorFormFactory* factory, unsigned int flags)
{
    factory->ArmorFormFactory::~ArmorFormFactory();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_scalar_deleting_dtor

// @f4 0x140335060
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectARMO_29_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectARMO;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectARMO, 29>* ConcreteFormFactory_TESObjectARMO_29_scalar_deleting_dtor(ConcreteFormFactory<TESObjectARMO, 29>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMO_29_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403350d0
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESObjectARMO_29_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESObjectARMO; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESObjectARMO(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESObjectARMO_29_vftable;
    IFormFactory_UnregisterFormFactory(29);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_scalar_deleting_dtor

// @f4 0x140335140
namespace ns_TESObjectARMO_InstanceData_scalar_deleting_dtor {
extern const unsigned char TESObjectARMO_InstanceData_vftable[];
extern void (*TESObjectARMO_dtor_data)(void* thisPtr);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void BGSTypedFormValuePair_Clear(void* pair);                        // BGSTypedFormValuePair::Clear  // src: PDB 1.10.155
extern void TBO_InstanceData_dtor(void* instance);                    // TBO_InstanceData::~TBO_InstanceData  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* block, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

struct BGSTypedFormValuePair  // src: PDB 1.10.155
{
    void* data;
};

// TESObjectARMO::InstanceData  // src: PDB 1.10.155
struct InstanceData
{
    virtual void slot0();
    virtual void slot1();
    virtual void DeleteKeywordData();        // slot 2
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void DeleteEnchantmentArray();   // slot 8
    virtual void slot9();
    virtual void slot10();
    virtual void DeleteMaterialSwapArray();  // slot 11

    unsigned char gap[0x28];
    BGSTypedFormValuePair pDamageTypesA;     // 0x30
    BGSTypedFormValuePair pActorValuesA;     // 0x38
};

// TESObjectARMO::InstanceData::`scalar deleting destructor'  // src: PDB 1.10.155
void* TESObjectARMO_InstanceData_scalar_deleting_dtor(InstanceData* self, int flags)
{
    *reinterpret_cast<const void**>(self) = TESObjectARMO_InstanceData_vftable;
    TESObjectARMO_dtor_data(self);
    self->DeleteEnchantmentArray();
    self->DeleteMaterialSwapArray();
    self->DeleteKeywordData();
    BGSTypedFormValuePair_Clear(&self->pDamageTypesA);
    BGSTypedFormValuePair_Clear(&self->pActorValuesA);
    TBO_InstanceData_dtor(self);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_TESObjectARMO_InstanceData_scalar_deleting_dtor

// @f4 0x1403351e0
namespace ns_TESObjectARMO_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectARMO_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectARMO_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectARMO_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectARMO_scalar_deleting_dtor

// @f4 0x140335240
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add {
// TESObjectARMO::ArmorAddon
struct TESObjectARMO_ArmorAddon {
    TESObjectARMO_ArmorAddon(const TESObjectARMO_ArmorAddon& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(TESObjectARMO_ArmorAddon&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectARMO_ArmorAddonArray::Add(TESObjectARMO_ArmorAddon&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[index]) TESObjectARMO_ArmorAddon(static_cast<TESObjectARMO_ArmorAddon&&>(item));
    return index;
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add

// @f4 0x1403352a0
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add_2 {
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
uint32_t BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add_2

// @f4 0x140335310
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_AddUninitialized {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectARMO_ArmorAddonArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140335350
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_ApplyMods_BGSObjectInstanceExtra {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_cf880af0(void* context, ArgList* args, void* value, bool flag);

void BGSMod_Property_Bridge_TESObjectARMO_InstanceData_ApplyMods(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_cf880af0(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_ApplyMods_BGSObjectInstanceExtra

// @f4 0x1403353b0
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_ApplyMods_Mod {
class TESBoundObject;

struct TESObjectARMO
{
    struct InstanceData
    {
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual void vf78();
        virtual void vf80();
        virtual void vf88();
        virtual void PostApplyMods(TESBoundObject const* apObj);
    };
};

namespace BGSMod {
namespace Property {

class Mod
{
public:
    uint64_t Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    int16_t sStep;
};

struct PropertyEntry
{
    void (*pApplyFn)(TESObjectARMO::InstanceData*, Mod const*, TESBoundObject const*, bool);
    uint64_t pad08[5];
};

template <class T>
class BridgeI
{
public:
    virtual ~BridgeI();
    virtual void ApplyMods(void* apData, Mod const* aModA, TESBoundObject const* apObj, unsigned int auiCount) const;
};

template <class T>
class Bridge : public BridgeI<T>
{
public:
    virtual void ApplyMods(void* apData, Mod const* aModA, TESBoundObject const* apObj, unsigned int auiCount) const;
};

}
}

extern BGSMod::Property::PropertyEntry BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[];

// src: PC_PDB_2019 0x1403353b0
void BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::ApplyMods(
    void* apData,
    BGSMod::Property::Mod const* aModA,
    TESBoundObject const* apObj,
    unsigned int auiCount) const
{
    TESObjectARMO::InstanceData* pData = static_cast<TESObjectARMO::InstanceData*>(apData);
    for (unsigned int i = 0; i < auiCount; ++i, ++aModA)
    {
        unsigned int uiTarget = aModA->uiTarget;
        if (uiTarget < 14)
        {
            if (BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[uiTarget].pApplyFn)
            {
                BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[uiTarget].pApplyFn(pData, aModA, apObj, true);
            }
        }
    }
    if (pData)
    {
        pData->PostApplyMods(apObj);
    }
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_ApplyMods_Mod

// @f4 0x140335450
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Clear {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectARMO_ArmorAddonArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Clear

// @f4 0x1403354a0
namespace ns_ConcreteFormFactory_TESObjectARMO_29_Create {
class MemoryManager;
class TESObjectARMO;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectARMO* TESObjectARMO_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectARMO, static_cast<ENUM_FORM_ID>(29)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectARMO* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectARMO* ConcreteFormFactory<TESObjectARMO, static_cast<ENUM_FORM_ID>(29)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x2e0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectARMO_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMO_29_Create

// @f4 0x140335570
namespace ns_TESObjectARMO_GetBaseInstanceData {
struct Obj { char m_pad[1]; };
Obj* TESObjectARMO_GetBaseInstanceData(Obj* self) { return (Obj*)((char*)self + 0x250); }
}   // namespace ns_TESObjectARMO_GetBaseInstanceData

// @f4 0x140335580
namespace ns_TESObjectARMO_GetCalculatedArmorRating {
struct TESObjectARMO_GetCalculatedArmorRating_Item
{
    uint8_t unk00[0x54];
    uint16_t    value; // 0x54
};

// Reasoned: the item's value, or this object's default (0x2a4) without an item.
struct TESObjectARMO_GetCalculatedArmorRating_Owner
{
    uint16_t TESObjectARMO_GetCalculatedArmorRating(const TESObjectARMO_GetCalculatedArmorRating_Item* item) const;

    uint8_t unk000[0x2a4];
    uint16_t    defaultValue; // 0x2a4
};

uint16_t TESObjectARMO_GetCalculatedArmorRating_Owner::TESObjectARMO_GetCalculatedArmorRating(const TESObjectARMO_GetCalculatedArmorRating_Item* item) const
{
    if (item)
        return item->value;
    return defaultValue;
}
}   // namespace ns_TESObjectARMO_GetCalculatedArmorRating

// @f4 0x1403355a0
namespace ns_TESObjectARMO_GetDescriptionOwnerFile {
// The file that owns an armor's description: the file of its template armor when it has one, else its own
// (the last file that changed it).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class TESFile;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);   // src: the shared symbol map; -1 is the last file

    unsigned char unknown008[0x18];
};

// src: RTTI (TESObjectARMO)
class TESObjectARMO : public TESForm
{
public:
    TESFile* GetDescriptionOwnerFile();   // GetDescriptionOwnerFile (src: CommonLibF4 TESForms.h, slot 0x18)

    unsigned char unknown020[0x2A0];
    TESObjectARMO* armorTemplate;
};

TESFile* TESObjectARMO::GetDescriptionOwnerFile()
{
    if (armorTemplate)
        return armorTemplate->GetFile(-1);
    return GetFile(-1);
}
}   // namespace ns_TESObjectARMO_GetDescriptionOwnerFile

// @f4 0x1403355c0
namespace ns_ConcreteFormFactory_TESObjectARMO_29_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectARMOFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1d);
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMO_29_GetFormID

// @f4 0x1403355d0
namespace ns_ConcreteFormFactory_TESObjectARMO_29_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectARMO_29_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMO_29_GetFormName

// @f4 0x1403355e0
namespace ns_TESObjectARMO_GetModelArray {
// src: RTTI (TESObjectARMO); its armor-addon array (TESObjectARMO_ArmorAddonArray) sits at +0x2a8
class TESObjectARMO
{
public:
    // src: reasoned name (returns the armor-addon array member).
    BSTArrayBase* GetArmorAddons();

    char unknown[0x2a8];
    BSTArrayBase armorAddons;  // 2a8
};

BSTArrayBase* TESObjectARMO::GetArmorAddons()
{
    return &armorAddons;
}
}   // namespace ns_TESObjectARMO_GetModelArray

// @f4 0x1403355f0
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectARMOFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectCategory

// @f4 0x140335600
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectName

// @f4 0x140335610
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectARMOFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectType

// @f4 0x140335620
namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_GetPropertyBridge {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_GetPropertyBridge(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_GetPropertyBridge

// @f4 0x140335630
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyCount {
// Returns the element type of this object.
int BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyCount(void* self)
{
    return 0xe;
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyCount

// @f4 0x140335640
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyDisplayName {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class TESBoundObject;
class TBO_InstanceData;
class TESFurniture {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140335640
template <>
const char* Bridge<TESFurniture::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyDisplayName

// @f4 0x140335680
namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayNameGS_TESObjectARMO {
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pDisplayName[];
}

void* BGSMod_Property_Bridge_GetPropertyDisplayNameGS_TESObjectARMO(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pDisplayName[offset];
}
}   // namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayNameGS_TESObjectARMO

// @f4 0x1403356a0
namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectARMO {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[];

// The owner of the lookup (its members are not used here).
struct TableReader
{
	float BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectARMO(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader::BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectARMO(uint32_t a_index) const
{
	return BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[a_index].GetFloat();
}
}   // namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectARMO

// @f4 0x1403356d0
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyHigherIsBad {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_bHigherIsBad[];

uint8_t BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyHigherIsBad(void* object, uint32_t index)
{
    return BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_bHigherIsBad[index].unknown000;
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyHigherIsBad

// @f4 0x1403356f0
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyIndex {
extern uint8_t BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pName[];

uint32_t BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyIndex(uint64_t argument1,int64_t argument2)

{

  int value1;

  uint32_t value2;

  int64_t *value3;

  value2 = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pName);

  do {

    if ((*value3 != 0) && (argument2 != 0)) {

      value1 = _stricmp((const char*)(*value3), (const char*)(argument2));

      if (value1 == 0) {

        return value2;

      }

    }

    value2 = value2 + 1;

    value3 = value3 + 6;

  } while (value2 < 0xe);

  return 0xffffffff;

}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyIndex

// @f4 0x140335760
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyName {
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pName[];
}

void* BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyName(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pName[offset];
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyName

// @f4 0x140335780
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyValue {
class TESBoundObject;
class TBO_InstanceData;
class TESObjectARMO {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140335780
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[auiIndex], instance, value);
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyValue

// @f4 0x1403357b0
namespace ns_BGSMod_Property_Bridge_GetViewablePropertyName_TESObjectARMO {
struct BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result
{
    uint8_t unknown000;
};

class BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* unknown010() = 0;
};

BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* BGSMod_Property_Bridge_GetViewablePropertyName_TESObjectARMO(BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Object* object)
{
    BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}
}   // namespace ns_BGSMod_Property_Bridge_GetViewablePropertyName_TESObjectARMO

// @f4 0x1403357e0
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_MoveItems {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_MoveItems

// @f4 0x140335920
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_RemoveFast {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESObjectARMO_ArmorAddonArray::BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
    size -= count;
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1403359c0
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140335a00
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140335a50
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize

// @f4 0x140335ae0
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize

// @f4 0x1429c5120
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectARMO {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectARMO();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectARMO() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectARMO);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectARMO

// @f4 0x1429c5150
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectARMO {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectARMO(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectARMO

// @f4 0x1429c5160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO

// @f4 0x1429c5170
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO

// @f4 0x1429c5180
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO

// @f4 0x1429c5190
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO

// @f4 0x1429c51a0
namespace ns_init_ARMOregister {
extern unsigned char ARMOregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsARMO();

void init_ARMOregister()
{
    RegisterComponentAccessFunction_ctor(ARMOregister, 0x1d, GetComponentsARMO);
}
}   // namespace ns_init_ARMOregister

// @f4 0x1429c51c0
namespace ns_init_DEG_15_TESObjectARMO {
extern float DEG_1_TESObjectARMO;
extern float real_41700000;
extern float DEG_15_TESObjectARMO;

void init_DEG_15_TESObjectARMO()
{
	DEG_15_TESObjectARMO = real_41700000 * DEG_1_TESObjectARMO;
}
}   // namespace ns_init_DEG_15_TESObjectARMO

// @f4 0x1429c51e0
namespace ns_init_DEG_1_TESObjectARMO {
extern float DEG_TO_RAD_TESObjectARMO;
extern float DEG_1_TESObjectARMO;

void init_DEG_1_TESObjectARMO()
{
    DEG_1_TESObjectARMO = DEG_TO_RAD_TESObjectARMO;
}
}   // namespace ns_init_DEG_1_TESObjectARMO

// @f4 0x1429c5200
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectARMO {
extern unsigned char EmptyIdentifierSC_TESObjectARMO[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectARMO()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectARMO, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectARMO

// @f4 0x1429c5210
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMO {
extern float DEG_15_TESObjectARMO;
extern float fMaxAngleToConsiderForwardC_TESObjectARMO;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMO()
{
    fMaxAngleToConsiderForwardC_TESObjectARMO = DEG_15_TESObjectARMO;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMO

// @f4 0x1429c54d0
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectARMO {
extern float DEG_1_TESObjectARMO;
extern float fSmallAngleS_TESObjectARMO;

void init_Movement_Constants_fSmallAngleS_TESObjectARMO()
{
    fSmallAngleS_TESObjectARMO = DEG_1_TESObjectARMO;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectARMO

// @f4 0x1429c54f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMO {
extern float DEG_1_TESObjectARMO;
extern float fSmallAngleSpeedS_TESObjectARMO;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMO()
{
    fSmallAngleSpeedS_TESObjectARMO = DEG_1_TESObjectARMO;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMO

// @f4 0x1429c5510
namespace ns_init_sArmorFactory {
class TESObjectARMO;
extern void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);
extern void atexit_sArmorFactory();
extern int atexit_atonexit(void (*cleanup)());

template<class Form, int FormType, int Category, int Subcategory>
class ConcreteBoundObjectFormFactory {
public:
    virtual ~ConcreteBoundObjectFormFactory();
};

typedef ConcreteBoundObjectFormFactory<TESObjectARMO, 29, 1, 1> ArmorFactory;
extern ArmorFactory sArmorFactory;
extern char ArmorBridgeInstance;
extern void* sArmorFactory_pBridge;

// src: RTTI identifies the concrete factory for TESObjectARMO.
int InitializeArmorFormFactory() {
    IFormFactory_RegisterFormFactory(29, &sArmorFactory);
    new (&sArmorFactory) ArmorFactory;
    sArmorFactory_pBridge = &ArmorBridgeInstance;
    return atexit_atonexit(atexit_sArmorFactory);
}
}   // namespace ns_init_sArmorFactory

// @f4 0x142b64a80
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectARMO {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectARMO()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && (_InterlockedDecrement(&resource->referenceFlags) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectARMO

// @f4 0x142b64ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO

// @f4 0x142b64af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO

// @f4 0x142b64b00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO

// @f4 0x142b64b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO
