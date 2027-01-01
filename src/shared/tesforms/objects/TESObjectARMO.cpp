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
#include "shared/ManagedObject.h"
#include "shared/Member38_Object.h"
#include "shared/RecordTable.h"
#include "shared/Resource.h"
#include "shared/ResourceSlot.h"
#include "SEX.h"
#include "shared/IFormFactory.h"
#include "types/TESFullName.h"
#include "types/TESRaceForm.h"
#include "types/TESEnchantableForm.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESBipedModelForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSKeywordForm.h"
#include "types/TESDescription.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/TESObjectARMA.h"
#include "types/BGSMaterialSwap.h"
#include "shared/BGSLocalizedString.h"
#include "enums/BGSMod_Filter.h"
#include "enums/BSContainer.h"
#include "types/TBO_InstanceData.h"
#include "types/TESBoundObject.h"
#include "enums/ActorValue_AVType.h"
#include "enums/OBJECT_CATEGORY_TYPE.h"
#include "enums/OBJECT_TYPE.h"
#include "layout/BSTArray_ArmorAddon.h"
#include "layout/TESObjectARMO.h"
#include "layout/TESObjectARMO_InstanceData.h"

// @f4 0x140330b60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectARMO_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMO_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMO_lambda_3917b636_operator_call

// @f4 0x140330bb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMO_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectARMO_lambda_4b841932_operator_call

// @f4 0x140330c20  bsmain/Setting.h:704
namespace ns_TESObjectARMO_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int TESObjectARMO_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_TESObjectARMO_lambda_b4f61d57_operator_call

// @f4 0x140330c80  bsmain/Setting.h:728
namespace ns_TESObjectARMO_lambda_8070c6ed_operator_call {
// TESObjectARMO_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              bres;   // 00
    Checker* __this;  // 08

    uint32_t TESObjectARMO_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESObjectARMO_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *bres &= __this->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectARMO_lambda_8070c6ed_operator_call

// @f4 0x140330cc0  shared/tesforms/objects/TESObjectARMO.cpp:56
namespace ns_GetComponentsARMO {
// The list of attach points an item offers for modifications.
class BGSAttachParentArray : public BaseFormComponent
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
    BGSAttachParentArray attachParents;   // 0x2c8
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
BaseFormComponent* GetComponentsARMO(TESForm* apForm, unsigned int auiType)
{
    TESObjectARMO* const item = static_cast<TESObjectARMO*>(apForm);
    if (auiType == COMPONENT_ID_APPA)
        return &item->attachParents;
    if (auiType == COMPONENT_ID_OBJT)
        return &item->objectTemplate;
    if (auiType == COMPONENT_ID_CINR)
        return static_cast<BGSInstanceNamingRulesForm*>(item);
    if (auiType == COMPONENT_ID_CKWD)
        return static_cast<BGSKeywordForm*>(item);
    return 0;
}
}   // namespace ns_GetComponentsARMO

// @f4 0x140330d60  shared/tesforms/objects/TESObjectARMO.cpp:549
namespace ns_TESObjectARMO_InstanceData_dtor {
extern uint64_t (*TESObjectARMO_dtor_data)();
class InstanceData {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void DeleteEnchantmentArray() = 0;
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
    virtual uint64_t DeleteMaterialSwapArray() = 0;
};
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t DeleteKeywordData() = 0;
};
uint64_t BGSTypedFormValuePair_Clear(uint64_t);
uint64_t TBO_InstanceData_dtor(uint64_t);

extern unsigned char TESObjectARMO_InstanceData_vftable[];

uint64_t TESObjectARMO_InstanceData_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESObjectARMO_InstanceData_vftable);
    TESObjectARMO_dtor_data();
    reinterpret_cast<InstanceData*>(self)->DeleteEnchantmentArray();
    reinterpret_cast<DispatchInterface_28*>(self)->DeleteMaterialSwapArray();
    reinterpret_cast<DispatchInterface_31*>(self)->DeleteKeywordData();
    BGSTypedFormValuePair_Clear(self + 0x30);
    BGSTypedFormValuePair_Clear(self + 0x38);
    return TBO_InstanceData_dtor(self);
}
}   // namespace ns_TESObjectARMO_InstanceData_dtor

// @f4 0x140330dc0  shared/tesforms/objects/TESObjectARMO.cpp:571
namespace ns_TESObjectARMO_InstanceData_operator_assign {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct TESObjectARMO_InstanceData;
struct Object3;
struct BGSKeywordForm;
struct BSTArray_EnchantmentItem_ptr;
struct Object6;
struct Object7;
struct BSTArray_BGSMaterialSwap_ptr;
struct Object9;
struct BGSBlockBashData;

struct Object
{
    uint8_t pad0[0x10];
    BSTArray_EnchantmentItem_ptr* pEnchantments; // +0x10
    BSTArray_BGSMaterialSwap_ptr* pMaterialSwapA; // +0x18
    void* pBlockBashData; // +0x20
    Object3* pKeywords; // +0x28
    void* pDamageTypesA; // +0x30
    void* pActorValuesA; // +0x38
    float fWeight; // +0x40
    uint8_t pad44[0x4];
    int uiValue; // +0x48
    int uiHealth; // +0x4c
    int eStaggerRating; // +0x50
    unsigned short usRating; // +0x54
    unsigned short usIndex; // +0x56
};

struct TESObjectARMO_InstanceData
{
    uint8_t pad0[0x10];
    Object7* pEnchantments; // +0x10
    Object9* pMaterialSwapA; // +0x18
    BGSBlockBashData* pBlockBashData; // +0x20
    BGSKeywordForm* pKeywords; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    float fWeight; // +0x40
    uint8_t pad44[0x4];
    int uiValue; // +0x48
    int uiHealth; // +0x4c
    int eStaggerRating; // +0x50
    unsigned short usRating; // +0x54
    unsigned short usIndex; // +0x56
};

struct Object3
{
    uint8_t pad0[0x18];
    int uiNumKeywords; // +0x18
};

struct BGSKeywordForm
{
    virtual void* vf0(int);
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void* CopyComponent(void*);
};

struct BSTArray_EnchantmentItem_ptr
{
    uint8_t pad0[0x10];
    unsigned int iSize; // +0x10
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

struct BSTArray_BGSMaterialSwap_ptr
{
    uint8_t pad0[0x10];
    unsigned int iSize; // +0x10
};

struct Object9
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct BGSBlockBashData
{
    virtual void* vf0(int);
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void* CopyComponent(void*);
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
void* TESObjectARMO_InstanceData_operator_assign(TESObjectARMO_InstanceData* apArg1, Object* arData)
{
    apArg1->fWeight = arData->fWeight;
    apArg1->uiValue = arData->uiValue;
    apArg1->uiHealth = arData->uiHealth;
    apArg1->usRating = arData->usRating;
    apArg1->usIndex = arData->usIndex;
    apArg1->eStaggerRating = arData->eStaggerRating;
    if (arData->pKeywords != 0 && arData->pKeywords->uiNumKeywords != 0)
    {
        if (apArg1->pKeywords == 0)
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
            apArg1->pKeywords = (BGSKeywordForm*)value4;
        }
        apArg1->pKeywords->CopyComponent(arData->pKeywords);
    }
    else
    {
        if (apArg1->pKeywords != 0)
        {
            apArg1->pKeywords->vf0(1);
        }
        apArg1->pKeywords = 0;
    }
    if (arData->pEnchantments != 0 && arData->pEnchantments->iSize > 0)
    {
        if (apArg1->pEnchantments == 0)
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
            apArg1->pEnchantments = (Object7*)value12;
        }
        BSTArray_CopyTo_EnchantmentItem(arData->pEnchantments, apArg1->pEnchantments);
    }
    else
    {
        void* value21 = apArg1->pEnchantments;
        if (apArg1->pEnchantments != 0)
        {
            Object7* value16 = apArg1->pEnchantments;
            if (apArg1->pEnchantments->m0 != 0)
            {
                Object7* value14 = apArg1->pEnchantments;
                BSTArrayHeapAllocator_Deallocate(apArg1->pEnchantments);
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
        apArg1->pEnchantments = 0;
    }
    if (arData->pMaterialSwapA != 0 && arData->pMaterialSwapA->iSize > 0)
    {
        if (apArg1->pMaterialSwapA == 0)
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
            apArg1->pMaterialSwapA = (Object9*)value27;
        }
        BSTArray_CopyTo_BGSMaterialSwap(arData->pMaterialSwapA, apArg1->pMaterialSwapA);
    }
    else
    {
        void* value36 = apArg1->pMaterialSwapA;
        if (apArg1->pMaterialSwapA != 0)
        {
            Object9* value31 = apArg1->pMaterialSwapA;
            if (apArg1->pMaterialSwapA->m0 != 0)
            {
                Object9* value29 = apArg1->pMaterialSwapA;
                BSTArrayHeapAllocator_Deallocate(apArg1->pMaterialSwapA);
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
        apArg1->pMaterialSwapA = 0;
    }
    if (arData->pBlockBashData != 0)
    {
        void* value41 = 0;
        if (apArg1->pBlockBashData == 0)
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
            apArg1->pBlockBashData = (BGSBlockBashData*)value40;
            value41 = value40;
        }
        apArg1->pBlockBashData->CopyComponent(arData->pBlockBashData);
    }
    else
    {
        if (apArg1->pBlockBashData != 0)
        {
            apArg1->pBlockBashData->vf0(1);
        }
        apArg1->pBlockBashData = 0;
    }
    if (arData->pDamageTypesA != 0)
    {
        BGSTypedFormValuePair_Copy(&apArg1->m30, arData->pDamageTypesA);
    }
    else
    {
        BGSTypedFormValuePair_Clear(&apArg1->m30, arData->pDamageTypesA);
    }
    if (arData->pActorValuesA != 0)
    {
        BGSTypedFormValuePair_Copy(&apArg1->m38, arData->pActorValuesA);
        return apArg1;
    }
    BGSTypedFormValuePair_Clear(&apArg1->m38, arData->pActorValuesA);
    return apArg1;
}
}   // namespace ns_TESObjectARMO_InstanceData_operator_assign

// @f4 0x140331110  shared/tesforms/objects/TESObjectARMO.cpp:555
namespace ns_TESObjectARMO_InstanceData_Clear {
extern "C" void BGSTypedFormValuePair_Clear(void* p);

struct LocalVT {
    void* s0; void* s1; void (*s2)(void* self); void* s3;
    void* s4; void (*s5)(void* self); void* s6; void* s7;
    void (*s8)(void* self); void* s9; void* s10;
    void (*s11)(void* self);
};

struct InstanceData {
    LocalVT* vt;
    void* f08; void* pEnchantments; void* pMaterialSwapA; void* pBlockBashData; void* pKeywords;
    void* pDamageTypesA; void* pActorValuesA;
    void Clear();
};

void InstanceData::Clear()
{
    vt->s5(this);
    vt->s8(this);
    vt->s11(this);
    vt->s2(this);
    BGSTypedFormValuePair_Clear(&pDamageTypesA);
    BGSTypedFormValuePair_Clear(&pActorValuesA);
}
}   // namespace ns_TESObjectARMO_InstanceData_Clear

// @f4 0x140331160  shared/tesforms/objects/TESObjectARMO.cpp:672
namespace ns_TESObjectARMO_InstanceData_Load {
// The stream the serialized bytes are read from.  src: reasoned name
struct TESFile
{
    uint8_t  pad000[0x2b0];
    uint16_t m_currentform_sFormVersion;   // +0x2b0
};

// The object receiving the eight bytes.  The first four are shared with other
// threads and are read through volatile accesses.  src: reasoned name
struct InstanceData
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
    void Load(TESFile* stream);
};

// The local read buffer, its cursor and a trailing word.  src: reasoned name
struct Reader
{
    uint8_t  buffer[0x58];   // +0x00
    uint8_t* cursor;         // +0x58
    uint16_t field;          // +0x60
};

extern "C" void TESFile_GetChunkData_uint(TESFile* stream, uint8_t* buffer, uint32_t size);

// Reads the serialized bytes into the object.  src: reasoned name
void InstanceData::Load(TESFile* apFile)
{
    Reader reader;
    reader.field = 0;
    reader.cursor = reader.buffer;
    TESFile_GetChunkData_uint(apFile, reader.buffer, 0x58);

    field54 = *reader.cursor++;
    field55 = *reader.cursor++;
    field56 = *reader.cursor++;
    field57 = *reader.cursor++;

    if (apFile->m_currentform_sFormVersion >= 0x63)
    {
        field50 = *reader.cursor++;
        field51 = *reader.cursor++;
        field52 = *reader.cursor++;
        field53 = *reader.cursor++;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_Load

// @f4 0x140331230  shared/tesforms/objects/TESObjectARMO.cpp:693
namespace ns_TESObjectARMO_InstanceData_GetKeywordData {
class BGSKeywordForm;
struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pEnchantments;
    uint64_t pMaterialSwapA;
    uint64_t pBlockBashData;
    void* pKeywords;
};

void* TESObjectARMO_InstanceData_GetKeywordData(InstanceData* self) {
    return self->pKeywords;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetKeywordData

// @f4 0x140331240  shared/tesforms/objects/TESObjectARMO.cpp:699
namespace ns_TESObjectARMO_InstanceData_CreateKeywordData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* BGSKeywordForm_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct InstanceData {
    void* vtable;
    uint64_t unk08;
    uint64_t pEnchantments;
    uint64_t pMaterialSwapA;
    uint64_t pBlockBashData;
    void* pKeywords;
};

extern "C" void TESObjectARMO_InstanceData_CreateKeywordData(InstanceData* self)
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
        self->pKeywords = BGSKeywordForm_ctor(mem);
    } else {
        self->pKeywords = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_CreateKeywordData

// @f4 0x1403312b0  shared/tesforms/objects/TESObjectARMO.cpp:706
struct RefObject {
    virtual ~RefObject();
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pEnchantments;
    uint64_t pMaterialSwapA;
    uint64_t pBlockBashData;
    RefObject* pKeywords;
};

void TESObjectARMO_InstanceData_DeleteKeywordData(Container* container) {
    if (container->pKeywords)
        delete container->pKeywords;
    container->pKeywords = 0;
}

// @f4 0x1403312e0  shared/tesforms/objects/TESObjectARMO.cpp:714
namespace ns_TESObjectARMO_InstanceData_GetBlockBashData {
class BGSBlockBashData;
struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pEnchantments;
    uint64_t pMaterialSwapA;
    void* pBlockBashData;
};

void* TESObjectARMO_InstanceData_GetBlockBashData(InstanceData* self) {
    return self->pBlockBashData;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetBlockBashData

// @f4 0x1403312f0  shared/tesforms/objects/TESObjectARMO.cpp:720
namespace ns_TESObjectARMO_InstanceData_CreateBlockBashData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* BGSBlockBashData_ctor(void* ptr);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct InstanceData {
    void* vtable;
    uint8_t unk08[0x18];
    void* pBlockBashData;
};

extern "C" void TESObjectARMO_InstanceData_CreateBlockBashData(InstanceData* self)
{
    reinterpret_cast<TBO_InstanceData*>(self)->DeleteBlockBashData();
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
    if (mem != nullptr) {
        self->pBlockBashData = BGSBlockBashData_ctor(mem);
    } else {
        self->pBlockBashData = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_CreateBlockBashData

// @f4 0x140331360  shared/tesforms/objects/TESObjectARMO.cpp:727
// src: PDB 1.10.155 name TESObjectARMO::InstanceData::DeleteBlockBashData.
class ArmorInstanceExtra {
public:
  virtual ~ArmorInstanceExtra();
};
// src: RTTI for TESObjectARMO::InstanceData, reasoned owned extra-data cleanup.
void TESObjectARMO_InstanceData_DeleteBlockBashData(void *instance) {
  ArmorInstanceExtra **extra = reinterpret_cast<ArmorInstanceExtra **>(
      static_cast<uint8_t *>(instance) + 0x20);
  if (*extra)
    delete *extra;
  *extra = 0;
}

// @f4 0x140331390  shared/tesforms/objects/TESObjectARMO.cpp:735
namespace ns_TESObjectARMO_InstanceData_GetEnchantmentArray {
struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    void* pEnchantments;
};

void* TESObjectARMO_InstanceData_GetEnchantmentArray(InstanceData* self) {
    return self->pEnchantments;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetEnchantmentArray

// @f4 0x1403313a0  shared/tesforms/objects/TESObjectARMO.cpp:741
namespace ns_TESObjectARMO_InstanceData_CreateEnchantmentArray {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct InstanceData {
    void* vtable;
    uint64_t unk08;
    void* pEnchantments;
};

extern "C" void TESObjectARMO_InstanceData_CreateEnchantmentArray(InstanceData* self)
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
        self->pEnchantments = mem;
    } else {
        self->pEnchantments = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_CreateEnchantmentArray

// @f4 0x140331430  shared/tesforms/objects/TESObjectARMO.cpp:748
namespace ns_TESObjectARMO_InstanceData_DeleteEnchantmentArray {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    void* pEnchantments;
};

struct TESObjectARMO_InstanceData_DeleteEnchantmentArray_Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t unk10;
};

extern "C" void TESObjectARMO_InstanceData_DeleteEnchantmentArray(InstanceData* self)
{
    TESObjectARMO_InstanceData_DeleteEnchantmentArray_Alloc* alloc = reinterpret_cast<TESObjectARMO_InstanceData_DeleteEnchantmentArray_Alloc*>(self->pEnchantments);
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
        self->pEnchantments = nullptr;
    } else {
        self->pEnchantments = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_DeleteEnchantmentArray

// @f4 0x1403314d0  shared/tesforms/objects/TESObjectARMO.cpp:756
namespace ns_TESObjectARMO_InstanceData_GetMaterialSwapArray {
struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pEnchantments;
    void* pMaterialSwapA;
};

void* TESObjectARMO_InstanceData_GetMaterialSwapArray(InstanceData* self) {
    return self->pMaterialSwapA;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetMaterialSwapArray

// @f4 0x1403314e0  shared/tesforms/objects/TESObjectARMO.cpp:762
namespace ns_TESObjectARMO_InstanceData_CreateMaterialSwapArray {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct InstanceData {
    void* vtable;
    uint8_t unk08[0x10];
    void* pMaterialSwapA;
};

extern "C" void TESObjectARMO_InstanceData_CreateMaterialSwapArray(InstanceData* self)
{
    reinterpret_cast<TBO_InstanceData*>(self)->DeleteMaterialSwapArray();
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->pMaterialSwapA = mem;
    } else {
        self->pMaterialSwapA = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_CreateMaterialSwapArray

// @f4 0x140331570  shared/tesforms/objects/TESObjectARMO.cpp:769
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

struct InstanceData {
    uint8_t pad0[0x18];
    BSTPointerArray* pMaterialSwapA;
};

void TESObjectARMO_InstanceData_DeleteMaterialSwapArray(InstanceData* obj)
{
    BSTPointerArray* arr = obj->pMaterialSwapA;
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
        obj->pMaterialSwapA = nullptr;
    }
    else
    {
        obj->pMaterialSwapA = nullptr;
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_DeleteMaterialSwapArray

// @f4 0x140331610  shared/tesforms/objects/TESObjectARMO.cpp:777
namespace ns_TESObjectARMO_InstanceData_GetWeight {
// Owner of a float at 0x40; the class is not identified yet.
class InstanceData {
public:
    void* unk00;
    void* unk08;
    void* pEnchantments;
    void* pMaterialSwapA;
    void* pBlockBashData;
    void* pKeywords;
    void* pDamageTypesA;
    void* pActorValuesA;
    float fWeight;

    float TESObjectARMO_InstanceData_GetWeight() const;
};

// Returns the float stored at 0x40.
float InstanceData::TESObjectARMO_InstanceData_GetWeight() const
{
    return fWeight;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetWeight

// @f4 0x140331620  shared/tesforms/objects/TESObjectARMO.cpp:784
namespace ns_TESObjectARMO_InstanceData_GetValue {
// Stand-in for the pointed-to type until include/ defines it.
struct InstanceData {
    uint8_t unknown0[72];
    int uiValue;
};

// Reads the value through argument 1.
int TESObjectARMO_InstanceData_GetValue(InstanceData* p) { return p->uiValue; }
}   // namespace ns_TESObjectARMO_InstanceData_GetValue

// @f4 0x140331630  shared/tesforms/objects/TESObjectARMO.cpp:791
namespace ns_TESObjectARMO_InstanceData_GetHealth {
// Stand-in for the pointed-to type until include/ defines it.
struct InstanceData {
    uint8_t unknown0[76];
    int uiHealth;
};

// Reads the value through argument 1.
int TESObjectARMO_InstanceData_GetHealth(InstanceData* p) { return p->uiHealth; }
}   // namespace ns_TESObjectARMO_InstanceData_GetHealth

// @f4 0x140331640  shared/tesforms/objects/TESObjectARMO.cpp:798
namespace ns_TESObjectARMO_InstanceData_GetColorRemappingIndex {
// Owner of a float at 0x44; the class is not identified yet.
class InstanceData {
public:
    void* unk00;
    void* unk08;
    void* pEnchantments;
    void* pMaterialSwapA;
    void* pBlockBashData;
    void* pKeywords;
    void* pDamageTypesA;
    void* pActorValuesA;
    float fWeight;
    float fColorRemappingIndex;

    float TESObjectARMO_InstanceData_GetColorRemappingIndex() const;
};

// Returns the float stored at 0x44.
float InstanceData::TESObjectARMO_InstanceData_GetColorRemappingIndex() const
{
    return fColorRemappingIndex;
}
}   // namespace ns_TESObjectARMO_InstanceData_GetColorRemappingIndex

// @f4 0x140331650  shared/tesforms/objects/TESObjectARMO.cpp:806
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
        void* pMaterialSwapA;
        void* pBlockBashData;
        void* pKeywords;
        void* pDamageTypesA;
        void* pActorValuesA;
        float fWeight;
        float fColorRemappingIndex;
        uint32_t uiValue;
        uint32_t uiHealth;
        uint32_t eStaggerRating;
        uint32_t uiColorRemappingIndex;

        InstanceData()
            : pEnchantments(0)
            , pMaterialSwapA(0)
            , pBlockBashData(0)
            , pKeywords(0)
            , pDamageTypesA(0)
            , pActorValuesA(0)
            , fWeight(0.0f)
            , fColorRemappingIndex(3.402823466e+38f)
            , uiValue(0)
            , uiHealth(0)
            , eStaggerRating(0)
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
    InstanceData* pretdata = new InstanceData();
    if (apCopyFrom) {
        *pretdata = *static_cast<const InstanceData*>(apCopyFrom);
    } else {
        *pretdata = data;
    }
    return pretdata;
}
}   // namespace ns_TESObjectARMO_CreateInstanceData

// @f4 0x140331950  shared/tesforms/objects/TESObjectARMO.cpp:89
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

struct BGSAttachParentArray {
    void* vftable;
};


struct InstanceData {
    void* vftable;               // 0x00
    char pad008[0x28];           // 0x08
    void* pDamageTypesA;         // 0x30
    void* pActorValuesA;         // 0x38
    char pad040[0x18];           // 0x40
};

struct TESObjectARMO {
    BGSAttachParentArray boundObject;            // 0x000
    char pad008[0x60];                // 0x008
    BGSAttachParentArray fullName;               // 0x068
    BGSLocalizedString strFullName; // 0x070
    BGSAttachParentArray raceForm;               // 0x078
    char pad080[0x8];                 // 0x080
    BGSAttachParentArray enchantableForm;        // 0x088
    char pad090[0x10];                // 0x090
    BGSAttachParentArray destructibleForm;       // 0x0a0
    char pad0a8[0x8];                 // 0x0a8
    BGSAttachParentArray pickupPutdown;          // 0x0b0
    char pad0b8[0x10];                // 0x0b8
    BGSAttachParentArray bipedModel;             // 0x0c8
    char pad0d0[0x100];               // 0x0d0
    BGSAttachParentArray equipType;              // 0x1d0
    char pad1d8[0x8];                 // 0x1d8
    BGSAttachParentArray bipedObject;            // 0x1e0
    char pad1e8[0x8];                 // 0x1e8
    BGSAttachParentArray blockBash;              // 0x1f0
    char pad1f8[0x10];                // 0x1f8
    BGSAttachParentArray keywordForm;            // 0x208
    BGSAttachParentArray keywordBase;            // 0x210
    char pad218[0x10];                // 0x218
    BGSAttachParentArray description;            // 0x228
    char pad230[0x10];                // 0x230
    BGSAttachParentArray instanceNaming;         // 0x240
    char pad248[0x8];                 // 0x248
    InstanceData instanceData;        // 0x250
    BSTArrayHeapAllocator modelArray; // 0x2a8
    BSTArrayBase modelArrayBase;      // 0x2b8
    char pad2c0[0x8];                 // 0x2c0
    BGSAttachParentArray attachParents;          // 0x2c8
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
    ((TBO_InstanceData *)data)->DeleteEnchantmentArray();
    ((TBO_InstanceData *)data)->DeleteMaterialSwapArray();
    ((TBO_InstanceData *)data)->DeleteKeywordData();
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
    BSFixedStringCS_dtor(&self->strFullName);
    self->fullName.vftable = (void*)BaseFormComponent_vftable;

    return TESBoundObject_dtor(self);
}
}   // namespace ns_TESObjectARMO_dtor

// @f4 0x140331b70  shared/tesforms/objects/TESObjectARMO.cpp:96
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
            : pEnchantments(0), pMaterialSwapA(0), pBlockBashData(0), pKeywords(0), pDamageTypesA(0), pActorValuesA(0), fWeight(0), fColorRemappingIndex(3.402823466e+38F),
              uiValue(0), uiHealth(0), eStaggerRating(0), unk54(0)
        {
        }
        virtual ~InstanceData();

        void* pEnchantments;
        void* pMaterialSwapA;
        void* pBlockBashData;
        void* pKeywords;
        void* pDamageTypesA;
        void* pActorValuesA;
        float fWeight;
        float fColorRemappingIndex;
        uint32_t uiValue;
        uint32_t uiHealth;
        uint32_t eStaggerRating;
        uint32_t unk54;
    };
};

struct Owner
{
    uint8_t unk000[0x98];
    uint16_t eCastingType;
    uint8_t unk09a[0x250 - 0x9a];
    TESObjectARMO::InstanceData data;
    uint8_t unk2a8[0x2c0 - 0x2a8];
    void* pTemplate;

    void TESObjectARMO_InitializeData();
};

void Owner::TESObjectARMO_InitializeData()
{
    if (data.refCount)
        _InterlockedDecrement(&data.refCount);
    data.~InstanceData();
    new (&data) TESObjectARMO::InstanceData();
    _InterlockedIncrement(&data.refCount);
    pTemplate = 0;
    eCastingType = 0;
}
}   // namespace ns_TESObjectARMO_InitializeData

// @f4 0x140331c10  shared/tesforms/objects/TESObjectARMO.cpp:114
namespace ns_TESObjectARMO_ClearData {
extern "C" void BGSTypedFormValuePair_Clear(void* self);

struct TESObjectARMO {
    uint8_t unk00[0x250];
    void* vtable;
    long data_uiRefCount;
};

extern "C" void TESObjectARMO_ClearData(TESObjectARMO* self)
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
    if (self->data_uiRefCount != 0) {
        _InterlockedDecrement(&self->data_uiRefCount);
    }
}
}   // namespace ns_TESObjectARMO_ClearData

// @f4 0x140332610  shared/tesforms/objects/TESObjectARMO.cpp:296
uint64_t TESForm_CopyAllComponents();
uint64_t TESObjectARMO_CopyHelper(layout::TESObjectARMO*, uint64_t);

void TESObjectARMO_Copy(layout::TESObjectARMO* self, TESForm* apCopy)
{
    if (!(apCopy == 0)) {
        const uint8_t value151 = apCopy->cFormType;
        if (!(value151 != 0x1d)) {
            TESForm_CopyAllComponents();
            TESObjectARMO_CopyHelper(self, reinterpret_cast<uint64_t>(apCopy));
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uint64_t>(apCopy) + 0x2c0);
            self->pTemplate = reinterpret_cast<layout::TESObjectARMO*>(value431);
        }
    }
}

// @f4 0x140332740  shared/tesforms/objects/TESObjectARMO.cpp:362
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
    uint64_t ItemA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};
} }

class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSMod::Template::Items* GetObjectTemplate();

    uint64_t SourceFiles_pArray;  // 08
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
    uint64_t PreviewTransform_pTransform;                         // 58
    uint64_t SoundTagComponent;                         // 60
};


class TESRaceForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t pFormRace;  // 08
};


class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t pData;  // 08
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t pPickupSound;  // 08
    uint64_t pPutdownSound;  // 10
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

    uint64_t pEquipSlot;  // 08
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

    uint64_t pBlockBashImpactDataSet;  // 08
    uint64_t pAltBlockMaterialType;  // 10
};


class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t pKeywordsA;  // 10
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

    uint64_t pInstanceNamingRules;  // 08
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
    uint64_t data_pEnchantments;                // 260
    uint64_t data_pMaterialSwapA;                // 268
    uint64_t data_pBlockBashData;                // 270
    uint64_t data_pKeywords;                // 278
    uint64_t data_pDamageTypesA;                // 280
    uint64_t data_pActorValuesA;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2A0;                // 2A0
    uint64_t ModelArray_pBuffer;                // 2A8
    uint64_t unk2B0;                // 2B0
    uint64_t unk2B8;                // 2B8
    TESObjectARMO* pTemplate;   // 2C0
};

// Copies every component and the object template from the template armor, if this armor has one.
// src: PC_PDB_2019 0x140332740
void TESObjectARMO::CopyFromTemplate()
{
    if (pTemplate) {
        TESRaceForm::CopyComponent(static_cast<TESRaceForm*>(pTemplate));
        BGSDestructibleObjectForm::CopyComponent(static_cast<BGSDestructibleObjectForm*>(pTemplate));
        BGSPickupPutdownSounds::CopyComponent(static_cast<BGSPickupPutdownSounds*>(pTemplate));
        TESBipedModelForm::CopyComponent(static_cast<TESBipedModelForm*>(pTemplate));
        BGSEquipType::CopyComponent(static_cast<BGSEquipType*>(pTemplate));
        BGSBipedObjectForm::CopyComponent(static_cast<BGSBipedObjectForm*>(pTemplate));
        BGSBlockBashData::CopyComponent(static_cast<BGSBlockBashData*>(pTemplate));
        BGSKeywordForm::CopyComponent(static_cast<BGSKeywordForm*>(pTemplate));
        TESDescription::CopyComponent(static_cast<TESDescription*>(pTemplate));
        BGSInstanceNamingRulesForm::CopyComponent(static_cast<BGSInstanceNamingRulesForm*>(pTemplate));
        templateItems.CopyComponent(pTemplate->GetObjectTemplate(), this);
        CopyHelper(pTemplate);
    }
}
}   // namespace ns_TESObjectARMO_CopyFromTemplate

// @f4 0x140332900  shared/tesforms/objects/TESObjectARMO.cpp:123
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

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_InitItem(TESForm* form);
void TESForm_SetInitialized(TESForm* form, bool value);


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
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t pFormRace;
    uint64_t unk88;
    uint64_t pFormEnchanting;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t pData;
    uint64_t unkB0;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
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
    uint64_t ConstraintTemplate_cModel_pData;
    uint64_t ConstraintTemplate_pTexturesA;
    uint64_t ConstraintTemplate_pMaterialsA;
    uint64_t ConstraintTemplate_pAddonsA;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t pEquipSlot;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t pKeywordsA;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t pInstanceNamingRules;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t data_pEnchantments;
    uint64_t data_pMaterialSwapA;
    uint64_t data_pBlockBashData;
    uint64_t data_pKeywords;
    Unknown_Component data_pDamageTypesA;
    Unknown_Component data_pActorValuesA;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    Unknown_AddonList ModelArray;
    TESObjectARMO* pTemplate;
};

// Resolves the template armor and the armor addons from their form ids, dropping addons that do not resolve.
void TESObjectARMO::InitItemImpl()
{
    if (!IsInitialized()) {
        BGSTypedFormValuePair_InitItem(&data_pDamageTypesA, this);
        BGSTypedFormValuePair_InitItem(&data_pActorValuesA, this);
        if (pTemplate) {
            uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pTemplate));
            if (uitempint) {
                AddCompileIndex(uitempint, GetFile(-1));
                pTemplate = dynamic_cast<TESObjectARMO*>(TESForm_GetFormByNumericID(uitempint));
            }
        }
        if (pTemplate) {
            if (!pTemplate->IsInitialized()) {
                TESForm_InitItem(pTemplate);
            }
            CopyFromTemplate();
        } else {
            for (uint32_t i = 0; i < ModelArray.base.size; ++i) {
                uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(ModelArray.Data()[i].addon));
                AddCompileIndex(uitempint, GetFile(-1));
                TESObjectARMA* addon = dynamic_cast<TESObjectARMA*>(TESForm_GetFormByNumericID(uitempint));
                if (addon) {
                    ModelArray.Data()[i].addon = addon;
                } else {
                    ModelArray.RemoveFast(i);
                    --i;
                }
            }
        }
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace ns_TESObjectARMO_InitItemImpl

// @f4 0x140332ac0  shared/tesforms/objects/TESObjectARMO.cpp:390
namespace ns_TESObjectARMO_AddToBiped {
class TESRace;
struct Object;
struct Inner;
struct BGSObjectInstanceT_TESObjectARMO;

bool TESObjectARMA_UseModel(Object* object, void* context);
void TESObjectARMA_AddToBiped(Object* object, BGSObjectInstanceT_TESObjectARMO* owner, void* extra, uint32_t flags);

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
    uint64_t SourceFiles;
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

struct BGSObjectInstanceT_TESObjectARMO {
    Inner* pObject;
};

void TESObjectARMO_AddToBiped(BGSObjectInstanceT_TESObjectARMO* arArmor, TESRace* apRace, void* aspBiped, uint32_t aeSex, uint16_t auiIndex)
{
    Table* pmodelArray = &arArmor->pObject->table;
    uint16_t uihighestIndex = 0;

    for (uint32_t i = 0; i < pmodelArray->count; ++i)
    {
        const EntryView& kEntries = EntryView(arArmor->pObject->table);
        Object* object = kEntries[i].object;
        if (object && TESObjectARMA_UseModel(object, apRace))
        {
            uint16_t code = pmodelArray->items[i].code;
            if (code <= auiIndex && code > uihighestIndex)
                uihighestIndex = code;
            if (code == 0 || code == auiIndex)
                TESObjectARMA_AddToBiped(pmodelArray->items[i].object, arArmor, aspBiped, aeSex);
        }
    }

    if (uihighestIndex == 0 || uihighestIndex == auiIndex)
        return;

    for (uint32_t i = 0; i < pmodelArray->count; ++i)
    {
        const EntryView& kEntries = EntryView(arArmor->pObject->table);
        Object* object = kEntries[i].object;
        if (object && TESObjectARMA_UseModel(object, apRace) && pmodelArray->items[i].code == uihighestIndex)
            TESObjectARMA_AddToBiped(pmodelArray->items[i].object, arArmor, aspBiped, aeSex);
    }
}
}   // namespace ns_TESObjectARMO_AddToBiped

// @f4 0x140332c00  shared/tesforms/objects/TESObjectARMO.cpp:430
namespace ns_TESObjectARMO_BuildDefaultModelList {

class EnchantmentItem;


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
    std::aligned_storage<32, 8>::type ObjectTemplate;
    std::aligned_storage<16, 8>::type PreviewTransform;
    std::aligned_storage<8, 8>::type SoundTagComponent;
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
    TESObjectARMO* pTemplate;
    std::aligned_storage<24, 8>::type AttachParents;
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

// @f4 0x140332db0  shared/tesforms/objects/TESObjectARMO.cpp:464
namespace ns_TESObjectARMO_UseArmor {
class TESRace;
struct TESObjectARMO_ArmorAddon {
    uint64_t unk00;
    void* pArmorAddon;
};

struct TESObjectARMO {
    uint8_t unk00[0x2a8];
    TESObjectARMO_ArmorAddon* ModelArray_pBuffer;
    uint8_t unk2b0[0x8];
    uint32_t ModelArray_iSize;
    bool UseArmor(TESRace* arg);
};

bool TESObjectARMA_UseModel(void* item, void* arg);

bool TESObjectARMO::UseArmor(TESRace* apRace)
{
    bool bret = false;
    for (uint32_t i = 0; i < ModelArray_iSize && !bret; ++i) {
        void* item = ModelArray_pBuffer[i].pArmorAddon;
        if (item != 0 && TESObjectARMA_UseModel(item, apRace)) {
            bret = true;
        } else {
            bret = false;
        }
    }
    return bret;
}
}   // namespace ns_TESObjectARMO_UseArmor

// @f4 0x140332e20  shared/tesforms/objects/TESObjectARMO.cpp:478
namespace ns_TESObjectARMO_UseModel {
struct ArmorInstanceEntry {
  void *key;
  void *instance;
};
extern bool TESObjectARMA_UseModel(void *instance, void *context);
// src: reasoned — tests an indexed armor instance using the supplied context.
bool TestIndexedArmorInstance(const layout::TESObjectARMO* armor, void *apRace,
                              uint32_t aiIndex) {
  ArmorInstanceEntry *entries = reinterpret_cast<ArmorInstanceEntry*>(armor->ModelArray.pBuffer);
  void *instance = entries[aiIndex].instance;
  return instance && TESObjectARMA_UseModel(instance, apRace);
}
}   // namespace ns_TESObjectARMO_UseModel

// @f4 0x140332e60  shared/tesforms/objects/TESObjectARMO.cpp:486
namespace ns_TESObjectARMO_GetShield {
struct BGSBipedObjectForm {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void target();
};
struct TESObjectARMO {
    char m_pad_0[0x1e0];
    BGSBipedObjectForm m_base;
    void GetShield();
};

void TESObjectARMO::GetShield() { m_base.target(); }
}   // namespace ns_TESObjectARMO_GetShield

// @f4 0x140332e80  shared/tesforms/objects/TESObjectARMO.cpp:493
namespace ns_TESObjectARMO_GetDefaultKeyword {
// TESObjectARMO_GetDefaultKeyword: the pointer at +0x758 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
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

// @f4 0x140332ea0  shared/tesforms/objects/TESObjectARMO.cpp:821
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
    const ActorValueInfo* pBipedObjectConditionA[32];     // 0x4d8
};

class BGSBipedObjectForm
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual bool FillsBipedSlot(uint32_t aiSlot) const;
    char pad08[0x10 - 8];
};

class TESObjectARMO
{
public:
    char pad00[0x80];
    TESRace* pFormRace;                         // 0x80
    char pad88[0x1e0 - 0x88];
    BGSBipedObjectForm bipedObjectData;     // 0x1e0
    bool Protects(const ActorValueInfo& arCondition, bool abOnly) const;
};

// src: PC_PDB_2019 0x140332ea0
bool TESObjectARMO::Protects(const ActorValueInfo& arCondition, bool abOnly) const
{
    bool bresult = false;
    bool bfoundDifferent = false;
    TESRace* prace = pFormRace;
    if (prace && arCondition.eAVType == ActorValue_AVType::CONDITION)
    {
        for (int i = 0; i < 32u; ++i)
        {
            if (!abOnly)
            {
                if (bresult)
                    break;
            }
            else if (bfoundDifferent)
                break;
            if (bipedObjectData.FillsBipedSlot(i) && i < 32 && prace->pBipedObjectConditionA[i])
            {
                if (prace->pBipedObjectConditionA[i] == &arCondition)
                {
                    bresult = true;
                }
                else
                {
                    bresult = false;
                    bfoundDifferent = true;
                }
            }
        }
    }
    return bresult;
}
}   // namespace ns_TESObjectARMO_Protects

// @f4 0x140332f70  shared/tesforms/objects/TESObjectARMO.cpp:502
namespace ns_TESObjectARMO_GetDesirability {
// src: RTTI for TESObjectARMO and public TESForm virtual slot 73,
// GetDesirability.
float GetArmorDesirability(const layout::TESObjectARMO* armor, void *apInstanceData,
                           const TESForm* apUser) {
  if (apUser && apUser->cFormType == 65) {
    return ((TESForm *)apUser)->GetDesirability((TBO_InstanceData *)apInstanceData, (const TESForm *)armor);
  }
  return static_cast<float>(armor->data.usRating);
}
}   // namespace ns_TESObjectARMO_GetDesirability

// @f4 0x140332fb0  shared/tesforms/objects/tesobjectarmobridge.cxx:44
void BGSKeywordForm_ModKeywords();

void ModKeywords_TESObjectARMO(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}

// @f4 0x140332fc0  shared/tesforms/objects/tesobjectarmobridge.cxx:54
namespace ns_ModDamageTypes {
extern "C" void BGSTypedFormValuePair_ModValues(void* self, void* a, void* b, void* c, uint8_t d);

struct Cls {
    uint8_t unk00[0x30];
};

extern "C" void ModDamageTypes(Cls* arData, void* arMod, void* apObj, uint8_t acRank)
{
    void* result = (void *)((TESBoundObject *)apObj)->GetBaseInstanceData();
    void* r9 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x30);
    BGSTypedFormValuePair_ModValues(reinterpret_cast<uint8_t*>(arData) + 0x30, arMod, apObj, r9, acRank);
}
}   // namespace ns_ModDamageTypes

// @f4 0x140333020  shared/tesforms/objects/tesobjectarmobridge.cxx:60
struct GetDamageTypes_Result
{
    uint32_t eOP;  // 0x00
    uint32_t unk04;
    void*    uValue; // 0x08
};

// Reasoned: reports the object at 0x30 as a kind-3 result.
struct GetDamageTypes_Object
{
    bool GetDamageTypes(GetDamageTypes_Result* arDest) const;

    uint8_t unk00[0x30];
    void*   pDamageTypesA; // 0x30
};

bool GetDamageTypes_Object::GetDamageTypes(GetDamageTypes_Result* arDest) const
{
    void* v = pDamageTypesA;
    arDest->eOP = 3;
    arDest->uValue = v;
    return true;
}

// @f4 0x140333040  shared/tesforms/objects/tesobjectarmobridge.cxx:71
namespace ns_ModActorValues {
class TESObjectARMO;
struct TESObjectARMO_InstanceData;
struct Result0;

class TESObjectARMO
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void IsBoundAnimObject();
	virtual void GetWaterType();
	virtual void IsAutoCalc();
	virtual void SetAutoCalc();
	virtual void V78();
	virtual void UnClone3D();
	virtual void IsMarker();
	virtual void IsOcclusionMarker();
	virtual void V82();
	virtual void IncRef();
	virtual void DecRef();
	virtual void LoadGraphics();
	virtual void CreateInstanceData();
	virtual Result0* GetBaseInstanceData();
};

struct TESObjectARMO_InstanceData
{
	char pad00[0x38];
	Member38_Object pActorValuesA;
};

struct Result0
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void BGSTypedFormValuePair_ModValues(void*, unsigned __int64, TESObjectARMO*, unsigned __int64, unsigned char);

void ModActorValues(TESObjectARMO_InstanceData* arData, unsigned __int64 arMod, TESObjectARMO* apObj, unsigned char acRank)
{
	Result0* r0 = apObj->GetBaseInstanceData();
	BGSTypedFormValuePair_ModValues(&arData->pActorValuesA, arMod, apObj, r0->u38, (unsigned char)((unsigned char)acRank));
}
}   // namespace ns_ModActorValues

// @f4 0x1403330a0  shared/tesforms/objects/tesobjectarmobridge.cxx:80
struct GetActorValues_Result
{
    uint32_t eOP;  // 0x00
    uint32_t unk04;
    void*    uValue; // 0x08
};

// Reasoned: reports the object at 0x38 as a kind-3 result.
struct GetActorValues_Object
{
    bool GetActorValues(GetActorValues_Result* arDest) const;

    uint8_t unk00[0x38];
    void*   pActorValuesA; // 0x38
};

bool GetActorValues_Object::GetActorValues(GetActorValues_Result* arDest) const
{
    void* v = pActorValuesA;
    arDest->eOP = 3;
    arDest->uValue = v;
    return true;
}

// @f4 0x1403330c0  shared/tesforms/objects/tesobjectarmobridge.cxx:91
namespace ns_ModEnchantments_TESObjectARMO {
void EnchantmentItem_ModEnchantments();

void ModEnchantments_TESObjectARMO(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}
}   // namespace ns_ModEnchantments_TESObjectARMO

// @f4 0x1403330d0  shared/tesforms/objects/tesobjectarmobridge.cxx:101
void BGSMaterialSwap_ModMaterialSwaps();

void ModMaterialSwaps_TESObjectARMO(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}

// @f4 0x1403330e0  shared/tesforms/objects/tesobjectarmobridge.cxx:111
void BGSBlockBashData_ModBlockBashImpactData();

void ModBlockBashImpactData(void)
{
    BGSBlockBashData_ModBlockBashImpactData();
    return;
}

// @f4 0x1403330f0  shared/tesforms/objects/tesobjectarmobridge.cxx:121
void BGSBlockBashData_ModBlockBashMaterial();

void ModBlockBashMaterial(void)
{
    BGSBlockBashData_ModBlockBashMaterial();
    return;
}

// @f4 0x140333100  shared/tesforms/objects/tesobjectarmobridge.cxx:136
namespace ns_ModfWeight {
class TESBoundObject;
extern "C" float BGSMod_Property_Mod_StepValue_float(void* a, float b, float c, uint8_t d);

struct InstanceData {
    uint8_t unk00[0x40];
    float fWeight;
};

extern "C" void ModfWeight(InstanceData* arData, void* arMod, void* apObj, uint8_t acRank)
{
    float xmm2;
    if (apObj != nullptr) {
        void* r = (void *)((::TESBoundObject *)apObj)->GetBaseInstanceData();
        if (r != nullptr) {
            void* r2 = (void *)((::TESBoundObject *)apObj)->GetBaseInstanceData();
            xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r2) + 0x40);
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float xmm1 = arData->fWeight;
    float result = BGSMod_Property_Mod_StepValue_float(arMod, xmm1, xmm2, acRank);
    arData->fWeight = result;
}
}   // namespace ns_ModfWeight

// @f4 0x140333180  shared/tesforms/objects/tesobjectarmobridge.cxx:136
struct GetfWeight_Result
{
    uint32_t eOP;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x40 as a kind-0 result.
struct GetfWeight_Object
{
    bool GetfWeight(GetfWeight_Result* arDest) const;

    uint8_t unk00[0x40];
    float   fWeight; // 0x40
};

bool GetfWeight_Object::GetfWeight(GetfWeight_Result* arDest) const
{
    float v = fWeight;
    arDest->eOP = 0;
    arDest->value = v;
    return true;
}

// @f4 0x1403331a0  shared/tesforms/objects/tesobjectarmobridge.cxx:137
namespace ns_ModuiValue {
struct TESObjectARMO_InstanceData {
    uint8_t unknown00[0x48];
    uint32_t uiValue;
};

class TESBoundObject
{
public:
    virtual void Unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unknown078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unknown082();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual TESObjectARMO_InstanceData* GetBaseInstanceData();  // slot 87
};

uint32_t BGSMod_Property_Mod_StepValue_int(void* table, uint32_t oldHandle, uint32_t newHandle, bool flag);

// src: reasoned name (replaces the owner's handle with the one the source links to, or none)
void UpdateLinkedHandle(TESObjectARMO_InstanceData* arData, void* arMod, TESBoundObject* apObj, bool acRank)
{
    int ibasedata = apObj && apObj->GetBaseInstanceData() ? apObj->GetBaseInstanceData()->uiValue : 0;
    arData->uiValue = BGSMod_Property_Mod_StepValue_int(arMod, arData->uiValue, ibasedata, acRank);
}
}   // namespace ns_ModuiValue

// @f4 0x140333220  shared/tesforms/objects/tesobjectarmobridge.cxx:137
namespace ns_GetuiValue {
struct Value
{
    uint32_t eOP;  // 0x00
    uint32_t unk04;
    uint32_t uValue_f; // 0x08
};

// Reasoned: reports the value at 0x48 as a kind-1 result.
struct TESObjectARMO_InstanceData
{
    bool GetuiValue(Value* result) const;

    uint8_t  unk00[0x48];
    uint32_t uiValue; // 0x48
};

bool TESObjectARMO_InstanceData::GetuiValue(Value* arDest) const
{
    uint32_t v = uiValue;
    arDest->eOP = BGSMod::Filter::OP_INT;
    arDest->uValue_f = v;
    return true;
}
}   // namespace ns_GetuiValue

// @f4 0x140333240  shared/tesforms/objects/tesobjectarmobridge.cxx:138
namespace ns_ModuiHealth {
struct InstanceData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t pEnchantments;
    uint64_t pMaterialSwapA;
    uint64_t pBlockBashData;
    uint64_t pKeywords;
    uint64_t pDamageTypesA;
    uint64_t pActorValuesA;
    uint64_t unknown40;
    uint32_t uiValue;
    int32_t uiHealth;
};

struct TESBoundObject
{
    typedef InstanceData* (*GetData)(TESBoundObject*);
    GetData* virtualFunctions;

    InstanceData* GetValueData() { return virtualFunctions[87](this); }
};

struct ValueModifier;
int32_t BGSMod_Property_Mod_StepValue_int(const ValueModifier* modifier, int32_t value, int32_t sourceValue,
    uint8_t rank);

void ModuiHealth(InstanceData* arData, const ValueModifier* arMod, TESBoundObject* apObj,
    uint8_t acRank)
{
    int32_t ibasedata = apObj && apObj->GetValueData() ? apObj->GetValueData()->uiHealth : 0;
    arData->uiHealth = BGSMod_Property_Mod_StepValue_int(arMod, arData->uiHealth, ibasedata, acRank);
}
}   // namespace ns_ModuiHealth

// @f4 0x1403332c0  shared/tesforms/objects/tesobjectarmobridge.cxx:138
struct GetuiHealth_Result
{
    uint32_t eOP;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports the value at 0x4c as a kind-1 result.
struct GetuiHealth_Object
{
    bool GetuiHealth(GetuiHealth_Result* arDest) const;

    uint8_t  unk00[0x4c];
    uint32_t uiHealth; // 0x4c
};

bool GetuiHealth_Object::GetuiHealth(GetuiHealth_Result* arDest) const
{
    uint32_t v = uiHealth;
    arDest->eOP = 1;
    arDest->value = v;
    return true;
}

// @f4 0x1403332e0  shared/tesforms/objects/tesobjectarmobridge.cxx:139
namespace ns_ModusRating {
struct Data
{
    char pad00[0x54];
    uint16_t value;                 // 0x54
};

class TESBoundObject
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual Data* GetBaseInstanceData();      // 0x2b8
};

uint16_t BGSMod_Property_Mod_StepValue_int(void* a, uint32_t current, uint32_t other, uint32_t flag);

struct TESObjectARMO_InstanceData
{
    char pad00[0x54];
    uint16_t usRating;                 // 0x54

    void ModusRating(void* a, TESBoundObject* source, uint8_t flag);
};

void TESObjectARMO_InstanceData::ModusRating(void* arMod, TESBoundObject* apObj, uint8_t acRank)
{
    uint16_t other;
    if (apObj && apObj->GetBaseInstanceData())
        other = apObj->GetBaseInstanceData()->value;
    else
        other = 0;
    usRating = BGSMod_Property_Mod_StepValue_int(arMod, usRating, other, acRank);
}
}   // namespace ns_ModusRating

// @f4 0x140333360  shared/tesforms/objects/tesobjectarmobridge.cxx:139
namespace ns_GetusRating {
struct Value
{
    uint32_t eOP;
    uint32_t unk04;
    uint32_t uValue_f;
};

struct InstanceData
{
    uint8_t unk00[0x54];
    uint16_t usRating;
};

extern "C" uint8_t GetusRating(InstanceData* arData, Value* arDest)
{
    uint16_t val = arData->usRating;

    arDest->eOP = BGSMod::Filter::OP_INT;
    arDest->uValue_f = val;

    return 1;
}
}   // namespace ns_GetusRating

// @f4 0x140333380  shared/tesforms/objects/tesobjectarmobridge.cxx:140
namespace ns_ModusIndex {
uint64_t BGSMod_Property_Mod_StepValue_int(uint64_t, uint64_t, uint64_t, uint64_t);

void ModusIndex(layout::TESObjectARMO_InstanceData* arData,uint64_t arMod,int64_t *apObj,uint8_t acRank)

{
  uint16_t value1;
  int64_t value2;

  if (apObj != (int64_t *)0x0) {
    value2 = reinterpret_cast<uint64_t>(reinterpret_cast<TESBoundObject*>(apObj)->GetBaseInstanceData());
    if (value2 != 0) {
      value2 = reinterpret_cast<uint64_t>(reinterpret_cast<TESBoundObject*>(apObj)->GetBaseInstanceData());
      value1 = *(uint16_t *)(value2 + 0x56);
      goto finish;
    }
  }
  value1 = 0;
finish:
  value1 = (uint16_t)(BGSMod_Property_Mod_StepValue_int((uint64_t)(arMod),(uint64_t)(arData->usIndex),(uint64_t)(value1),(uint64_t)(acRank)));
  arData->usIndex = value1;
  return;
}
}   // namespace ns_ModusIndex

// @f4 0x140333400  shared/tesforms/objects/tesobjectarmobridge.cxx:140
struct TargetData
{
    uint32_t eOP;
    uint32_t unk04;
    uint32_t unk08;
};

struct SourceData
{
    uint8_t unk00[0x56];
    uint16_t usIndex;
};

extern "C" uint8_t GetusIndex(SourceData* arData, TargetData* arDest)
{
    uint16_t val = arData->usIndex;

    arDest->eOP = 1;
    arDest->unk08 = val;

    return 1;
}

// @f4 0x140333420  shared/tesforms/objects/tesobjectarmobridge.cxx:141
namespace ns_ModfColorRemappingIndex_TESObjectARMO {
// Blends one float property of the owner with the same property of the render source's loaded data.
struct LoadedData {
    char unk00[0x44];
    float alpha;               // 0x44
};

// Virtual interface of the render source: only the getter at vtable offset 0x2b8 is used here.
struct TESBoundObject {
    virtual void unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk028();
    virtual void unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual LoadedData* GetBaseInstanceData();
};

struct TESObjectARMO_InstanceData {
    char unk00[0x44];
    float fColorRemappingIndex;               // 0x44

    void ModfColorRemappingIndex_TESObjectARMO(void* target, TESBoundObject* source, bool clamp);
};

float BGSMod_Property_Mod_StepValue_float(void* target, float current, float limit, bool clamp);

void TESObjectARMO_InstanceData::ModfColorRemappingIndex_TESObjectARMO(void* arMod, TESBoundObject* apObj, bool acRank)
{
    this->fColorRemappingIndex = BGSMod_Property_Mod_StepValue_float(arMod, this->fColorRemappingIndex,
                                (apObj != 0 && apObj->GetBaseInstanceData() != 0) ? apObj->GetBaseInstanceData()->alpha : 0.0f,
                                acRank);
}
}   // namespace ns_ModfColorRemappingIndex_TESObjectARMO

// @f4 0x1403334a0  shared/tesforms/objects/tesobjectarmobridge.cxx:141
namespace ns_GetfColorRemappingIndex_TESObjectARMO {
struct Value
{
    uint32_t eOP;  // 0x00
    uint32_t unk04;
    float    uValue_f; // 0x08
};

// Reasoned: reports the float at 0x44 as a kind-0 result.
struct TESObjectARMO_InstanceData
{
    bool GetfColorRemappingIndex_TESObjectARMO(Value* result) const;

    uint8_t unk00[0x44];
    float   fColorRemappingIndex; // 0x44
};

bool TESObjectARMO_InstanceData::GetfColorRemappingIndex_TESObjectARMO(Value* arDest) const
{
    float v = fColorRemappingIndex;
    arDest->eOP = BGSMod::Filter::OP_FLOAT;
    arDest->uValue_f = v;
    return true;
}
}   // namespace ns_GetfColorRemappingIndex_TESObjectARMO

// @f4 0x1403334c0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESObjectARMO_lambda_34395131_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1403334d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectARMO_lambda_34395131_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMO_lambda_34395131_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMO_lambda_34395131_operator_call

// @f4 0x140333550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectARMO_lambda_c08968f6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMO_lambda_c08968f6_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMO_lambda_c08968f6_operator_call

// @f4 0x1403335d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectARMO_lambda_c7627856_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectARMO_lambda_c7627856_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectARMO_lambda_c7627856_operator_call

// @f4 0x140333660  shared/tesforms/objects/BGSMod_Bridge.h:107
namespace ns_TESObjectARMO_lambda_cf880af0_operator_call {
struct ObjectTarget
{
    void* unknown000;
};

struct Object
{
    ObjectTarget* apData;
    ObjectTarget* apObj;
};

struct BGSMod_Attachment_Mod
{
    uint8_t unknown000[0xc2];
    uint8_t cTargetFormType;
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

int TESObjectARMO_lambda_cf880af0_operator_call(Object* object, BGSMod_Attachment_Mod* apMod, Indexed* arProp, void* acRank)
{
    if (apMod == NULL || apMod->cTargetFormType == 0 || apMod->cTargetFormType == 0x1d)
    {
        uint32_t selector = arProp->index & 0x7ff;
        if (selector < 0xe)
        {
            DispatchHandler handler = BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[selector].handler;
            if (handler != NULL)
            {
                handler(object->apData->unknown000, arProp, object->apObj->unknown000, acRank);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectARMO_lambda_cf880af0_operator_call

// @f4 0x1403336f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMO_lambda_ba64cfdf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_ba64cfdf_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectARMO_lambda_ba64cfdf_operator_call

// @f4 0x140333740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMO_lambda_ba64cfdf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_ba64cfdf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectARMO_lambda_ba64cfdf_helper_func_cdecl

// @f4 0x1403337c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMO_lambda_8a4aac9b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectARMO_lambda_8a4aac9b_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectARMO_lambda_8a4aac9b_operator_call

// @f4 0x1403337e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMO_lambda_8a4aac9b_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectARMO_lambda_8a4aac9b_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectARMO_lambda_8a4aac9b_helper_func_cdecl

// @f4 0x140333830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectARMO_lambda_174d3e14_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectARMO_lambda_174d3e14_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESObjectARMO_lambda_174d3e14_operator_call

// @f4 0x140333880  bsmain/BSQueuedResourceCollection.h:251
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

// @f4 0x140333910  shared/extradata/BGSObjectInstanceExtra.h:212
namespace ns_TESObjectARMO_lambda_f58185c5_operator_call {
struct ConditionEntry {
    uint64_t Data;
    uint32_t flags;
};

struct TESForm {
    uint8_t unk00[0xc2];
    uint8_t cTargetFormType;
};

typedef void (*ConditionHandler)(void* first, ConditionEntry* entry, void* second, uint8_t flag);

struct HandlerInfo {
    ConditionHandler handler;
    uint8_t unk08[0x28];
};

extern HandlerInfo BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[];

struct HandlerArgs {
    void** apData;
    void** apObj;
};

struct ConditionVisitor {
    int32_t* efilter;
    bool* bfoundmul;
    bool* bfoundadd;
    HandlerArgs* arFunctor;
    TESForm** pcurrentmod;
    uint8_t* ccurrentrank;
};

// Records which group the entry is in and runs its handler when it matches the mode.
uint32_t TESObjectARMO_lambda_f58185c5_operator_call(ConditionVisitor* visitor, ConditionEntry* arProp) {
    if (*visitor->efilter != 3) {
        uint32_t group = (arProp->flags >> 11) & 3;
        if (group == 1) {
            *visitor->bfoundmul = true;
        } else if (group == 2) {
            *visitor->bfoundadd = true;
        }
    }
    int32_t mode = *visitor->efilter;
    if (mode == 3 || static_cast<int32_t>((arProp->flags >> 11) & 3) == mode) {
        uint8_t flag = *visitor->ccurrentrank;
        TESForm* form = *visitor->pcurrentmod;
        HandlerArgs* args = visitor->arFunctor;
        if (!form || form->cTargetFormType == 0 || form->cTargetFormType == 0x1d) {
            uint32_t index = arProp->flags & 0x7ff;
            if (index < 14) {
                ConditionHandler handler = BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[index].handler;
                if (handler) {
                    handler(*args->apData, arProp, *args->apObj, flag);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectARMO_lambda_f58185c5_operator_call

// @f4 0x1403339e0  shared/extradata/BGSObjectInstanceExtra.h:237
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
    const char cnewpri = mod.QPriority();
    unsigned int uiindex = 0;
    while (uiindex < priorities.size) {
        char existing = priorities[uiindex];
        if (existing == cnewpri)
            uiindex = UINT32_MAX;
        else if (existing > cnewpri)
            break;
        else
            ++uiindex;
    }
    if (uiindex != UINT32_MAX)
        priorities.Insert(uiindex, cnewpri);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectARMO_lambda_60d6435b_operator_call

// @f4 0x140333ab0  shared/extradata/BGSObjectInstanceExtra.h:289
namespace ns_TESObjectARMO_lambda_f59740d4_operator_call {
extern "C" void BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(void* self, void* param);

struct TESObjectARMO_lambda_f59740d4_operator_call_Struct
{
    uint8_t* abInOpOrder;
    uint8_t* cpri;
    void** pcurrentmod;
    uint8_t* ccurrentrank;
    void* propvisitor;
};

extern "C" int32_t TESObjectARMO_lambda_f59740d4_operator_call(TESObjectARMO_lambda_f59740d4_operator_call_Struct* self, uint8_t* arMod, void* param_r8, uint8_t acRank)
{
    if (*self->abInOpOrder != 0)
    {
        uint8_t val = *self->cpri;
        if (arMod[0xc5] != val)
        {
            return BSContainer::Continue;
        }
    }

    *self->pcurrentmod = arMod;
    *self->ccurrentrank = acRank;
    BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(arMod + 0x88, self->propvisitor);
    *self->pcurrentmod = nullptr;
    *self->ccurrentrank = 1;
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectARMO_lambda_f59740d4_operator_call

// @f4 0x140333ba0  shared/extradata/BGSObjectInstanceExtra.h:190
namespace ns_TESObjectARMO_lambda_42a667ec_operator_call {
struct BGSMod_Attachment_Mod;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* abInOpOrder;            // 0x00
    uint8_t* cpri;       // 0x08
    BGSMod_Attachment_Mod** pcurrentmod;     // 0x10
    uint8_t* ccurrentrank;         // 0x18
    void* propvisitor;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* abIgnoreCollections;           // 0x00
    WorkState* arFunctor;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct BGSMod_Attachment_Mod
{
    uint8_t unknown00[0x10];
    uint32_t iFormFlags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t cPriority;        // 0xC5
};

// The request that describes the work to perform.
struct BGSMod_ObjectIndexData
{
    uint8_t unknown0[5];
    uint8_t ucRank;       // 0x05
    bool bDisabled;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(WorkSection* section, void* context);

int TESObjectARMO_lambda_42a667ec_operator_call(WorkerContext* context, BGSMod_Attachment_Mod* arMod, BGSMod_ObjectIndexData* arData)
{
    if (arData->bDisabled)
        return BSContainer::Continue;

    if (*context->abIgnoreCollections)
    {
        const bool selected = ((arMod->iFormFlags >> 7) & 1) != 0;
        if (selected)
            return BSContainer::Continue;
    }

    uint8_t priority = arData->ucRank;
    WorkState* state = context->arFunctor;
    if (*state->abInOpOrder && arMod->cPriority != *state->cpri)
        return BSContainer::Continue;

    *state->pcurrentmod = arMod;
    *state->ccurrentrank = priority;
    BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(&arMod->section, state->propvisitor);
    *state->pcurrentmod = 0;
    *state->ccurrentrank = 1;
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectARMO_lambda_42a667ec_operator_call

// @f4 0x140333c40  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_TESObjectARMO_lambda_aed367fd_operator_call {
// addr: 0x140333c40
// src: reasoned

struct TESForm
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t iFormFlags;
    uint32_t iFormID;

    bool IsFlagged() const { return (iFormFlags >> 7) & 1; }
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct BGSMod_ObjectIndexData
{
    uint32_t uiObjectID;
    uint8_t ucIndex;
    uint8_t ucRank;
    uint8_t bDisabled;
};

struct Target
{
    int TESObjectARMO_lambda_60d6435b_operator_call(TESForm* form, uint8_t value);
};

struct VisitContext
{
    bool* abIgnoreCollections;
    Target* arFunctor;

    int Visit(TESForm* form, const BGSMod_ObjectIndexData* entry)
    {
        int result = 1;
        if (!entry->bDisabled && (!*abIgnoreCollections || !form->IsFlagged()))
            result = arFunctor->TESObjectARMO_lambda_60d6435b_operator_call(form, entry->ucIndex);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* arFunctor;

    int TESObjectARMO_lambda_aed367fd_operator_call(const BGSMod_ObjectIndexData* entry);
};

int EntryVisitor::TESObjectARMO_lambda_aed367fd_operator_call(const BGSMod_ObjectIndexData* arData)
{
    int eres = BSContainer::Continue;
    TESForm* pmod = BGSObjectInstanceExtra_GetModFromID(arData->uiObjectID);
    if (pmod)
        eres = arFunctor->Visit(pmod, arData);
    return eres;
}
}   // namespace ns_TESObjectARMO_lambda_aed367fd_operator_call

// @f4 0x140333cc0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_TESObjectARMO_lambda_714ba34b_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int TESObjectARMO_lambda_42a667ec_operator_call(void* object, void* found, uint32_t* source);

int TESObjectARMO_lambda_714ba34b_operator_call(void** object, uint32_t* arData)
{
    void* pmod = BGSObjectInstanceExtra_GetModFromID(*arData);
    if (pmod != NULL)
        return TESObjectARMO_lambda_42a667ec_operator_call(*object, pmod, arData);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectARMO_lambda_714ba34b_operator_call

// @f4 0x140333d90  shared/tesforms/objects/BGSMod_Property.h:176
namespace ns_BGSMod_Property_Mod_Apply_unsigned_short {
extern "C" int BGSMod_Property_Mod_StepValue_int(void* object, uint32_t value, uint32_t other, bool flag);

// src: reasoned name — recomputes a 16-bit coordinate from the object grid state.
void BGSMod_Property_Mod_Apply_unsigned_short(void* object, uint16_t* arData, uint16_t* arBaseData, bool acRank)
{
    *arData = (uint16_t)BGSMod_Property_Mod_StepValue_int(object, *arData, *arBaseData, acRank);
}
}   // namespace ns_BGSMod_Property_Mod_Apply_unsigned_short

// @f4 0x140333db0  shared/tesforms/objects/BGSMod_Property.h:176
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

void BGSMod_Property_Mod_Apply_int(unsigned __int64 auiArg0, Arg1* arData, Arg2* arBaseData)
{
	unsigned int r0 = BGSMod_Property_Mod_StepValue_int(auiArg0, arData->u0, arBaseData->u0);
	unsigned __int64 v0 = r0;
	arData->u0 = (unsigned int)v0;
}
}   // namespace ns_BGSMod_Property_Mod_Apply_int

// @f4 0x140333dd0  shared/tesforms/objects/BGSMod_Property.h:176
namespace ns_BGSMod_Property_Mod_Apply_float {
float BGSMod_Property_Mod_StepValue_float(uint64_t, float, float);

float BGSMod_Property_Mod_Apply_float(uint64_t self, uint64_t arData, uint64_t arBaseData)
{
    const float value1 = *reinterpret_cast<const float*>(arBaseData);
    const float value2 = *reinterpret_cast<const float*>(arData);
    const float callResult1 = BGSMod_Property_Mod_StepValue_float(self, value2, value1);
    *reinterpret_cast<float*>(arData) = callResult1;
    return callResult1;
}
}   // namespace ns_BGSMod_Property_Mod_Apply_float

// @f4 0x140333e50  bscore/BSTArray.inl:166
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
bool BSTArray_CopyTo_BGSMaterialSwap(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t originalSize = arDestArray->size;
        for (auto& item : *source) {
            if (i < originalSize) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_BGSMaterialSwap

// @f4 0x140333fe0  bscore/BSTArray.inl:166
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
bool BSTArray_CopyTo_EnchantmentItem(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t originalSize = arDestArray->size;
        for (auto& item : *source) {
            if (i < originalSize) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_EnchantmentItem

// @f4 0x140334170  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_60d6435b {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_60d6435b(void* object, void* arFunctor, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = arFunctor;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_60d6435b

// @f4 0x1403341a0  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f59740d4 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f59740d4(void* object, void* arFunctor, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = arFunctor;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_f59740d4

// @f4 0x1403341d0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_42a667ec {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_42a667ec(void* owner, void* arFunctor)
{
    void* saved = arFunctor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_42a667ec

// @f4 0x1403341f0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_818ab99c {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_818ab99c(void* owner, void* arFunctor)
{
    void* saved = arFunctor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_818ab99c

// @f4 0x140334210  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct BGSMod_ObjectIndexData {
    uint32_t uiObjectID;
    uint32_t unk04;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

int TESObjectARMO_lambda_42a667ec_operator_call(void* context, void* record, BGSMod_ObjectIndexData* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    BGSMod_ObjectIndexData* entries = 0;
    uint32_t i;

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
                    entries = (BGSMod_ObjectIndexData*)(table->payload + offset);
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
    for (i = 0; i < count; ++i)
    {
        BGSMod_ObjectIndexData* entry = &entries[i];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->uiObjectID);
        if (record != 0)
        {
            if (TESObjectARMO_lambda_42a667ec_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_714ba34b

// @f4 0x1403342e0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd {
class TESFileArray;
struct TESForm
{
    void* methods;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;

    bool IsExcluded() const { return (static_cast<uint8_t>(iFormFlags >> 7) & 1) != 0; }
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

struct BSTDataBuffer_1_BSDataBufferHeapAllocator
{
    const uint8_t* pBuffer;
    uint32_t uiSize;

    void GetForms(const SerializedForm*& forms, uint32_t& count) const
    {
        if (pBuffer)
        {
            const BlockHeader* header = reinterpret_cast<const BlockHeader*>(pBuffer + uiSize);
            if (header)
            {
                uint32_t dataOffset = 0;
                uint32_t index = 0;
                do
                {
                    if (header->kind == 0)
                    {
                        forms = reinterpret_cast<const SerializedForm*>(pBuffer + dataOffset);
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
    const bool* abIgnoreCollections;
    void* arFunctor;
};

class BSExtraData;
struct BGSObjectInstanceExtra
{
    void* owner;
    BSExtraData* pNext;
    void* metadata;
    BSTDataBuffer_1_BSDataBufferHeapAllocator* pValues;
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);
uint32_t TESObjectARMO_lambda_60d6435b_operator_call(void* result, TESForm* form, uint8_t kind);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd(const BGSObjectInstanceExtra* data, FormFilter* const* arFunctor)
{
    if (data->pValues)
    {
        const SerializedForm* forms;
        uint32_t uimodcount;
        data->pValues->GetForms(forms, uimodcount);
        for (uint32_t i = 0; i < uimodcount; ++i)
        {
            const SerializedForm& entry = forms[i];
            TESForm* form = BGSObjectInstanceExtra_GetModFromID(entry.id);
            if (form)
            {
                FormFilter* settings = *arFunctor;
                if (!entry.skip && (!*settings->abIgnoreCollections || !form->IsExcluded()))
                {
                    if (TESObjectARMO_lambda_60d6435b_operator_call(settings->arFunctor, form, entry.kind) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_aed367fd

// @f4 0x140334880  shared/formcomponents/BGSMod_Container.h:312
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_f58185c5 {
struct TableEntry {
    uint64_t Data;
    uint64_t unk08;
};

int TESObjectARMO_lambda_f58185c5_operator_call(void* context, TableEntry* entry);

int BGSMod_Container_ForEachPropertyMod_lambda_f58185c5(RecordTable* table, void* arFunctor)
{
    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t i = 0;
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
        if (i >= count)
            break;
        result = TESObjectARMO_lambda_f58185c5_operator_call(arFunctor, &entries[i]);
        ++i;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_f58185c5

// @f4 0x140334970  shared/formcomponents/TESForm.h:1165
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

bool TESForm_InitItemTT_TESObjectARMO(FormReference<TESObjectARMO>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESObjectARMO*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_TESObjectARMO
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")

// @f4 0x140334a00  bscore/BSTArray.inl:43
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

// @f4 0x140334a20  bscore/BSTArray.inl:43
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

// @f4 0x140334a40  bscore/BSTArray.inl:43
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

// @f4 0x140334a90  shared/tesforms/objects/TESObject.h:147
namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_TESObjectARMO_29_vftable[];
extern unsigned char ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_vftable[];

uint64_t ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_ctor(uint64_t self, uint64_t apName, uint64_t apBridge)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_TESObjectARMO_29_vftable);
    IFormFactory_RegisterFormFactory(0x1d, self);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x10) = apBridge;
    return self;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_ctor

// @f4 0x140334ae0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectARMO_29_ctor {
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

// @f4 0x140334bd0  bscore/BSTArray.inl:155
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

// @f4 0x140334c10  bscore/BSTArray.inl:155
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

// @f4 0x140334c50  bscore/BSTArray.inl:155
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

// @f4 0x140334cc0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectARMO_29_dtor {
class TESObjectARMO;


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

// @f4 0x140334d20  shared/tesforms/objects/BGSMod_Bridge.h:326
namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESObjectARMO {
struct Entry { char pad00[0x10]; const char* pName; };   // the members used here

// addr: 0x140334d20
// src: reasoned name — compares a stored name with an optional name, ignoring case.

bool BGSMod_Property_Bridge_Entry_operator_eq_TESObjectARMO(const Entry* object, const char *apName) {
  const char *stored = object->pName;
  return (stored && apName) ? (_stricmp(stored, apName) == 0) : false;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESObjectARMO

// @f4 0x140334dc0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESObjectARMO_operator_call {
// src: RTTI
class TESObjectARMO : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESObjectARMO.
TESObjectARMO* TESForm_DefaultFormIDResolver_TESObjectARMO_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESObjectARMO*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESObjectARMO_operator_call

// @f4 0x140334df0  shared/tesforms/objects/BGSMod_Bridge.h:298
namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESObjectARMO {
typedef void (*Callback)(void* a, void* b, void* c, bool d);

struct BGSMod_Property_Bridge_TESObjectARMO_InstanceData_Entry {
    Callback pSetFunc;
    void BGSMod_Property_Bridge_Entry_operator_call_TESObjectARMO(void* a, void* b, void* c, bool d);
};

void BGSMod_Property_Bridge_TESObjectARMO_InstanceData_Entry::BGSMod_Property_Bridge_Entry_operator_call_TESObjectARMO(void* arData, void* arMod, void* apObj, bool acRank)
{
    if (pSetFunc)
        pSetFunc(arData, arMod, apObj, acRank);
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
struct BSTArray_BGSMaterialSwap_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_scalar_deleting_dtor(BSTArray_BGSMaterialSwap_ptr* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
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
struct BSTArray_EnchantmentItem_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_EnchantmentItem_BSTArrayHeapAllocator_scalar_deleting_dtor(BSTArray_EnchantmentItem_ptr* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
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

// @f4 0x140335240  bscore/BSTArray.inl:602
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
uint32_t TESObjectARMO_ArmorAddonArray::Add(TESObjectARMO_ArmorAddon&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[iindex]) TESObjectARMO_ArmorAddon(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add

// @f4 0x1403352a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add_2 {
// One element of the array: two words.  src: reasoned name
struct ArmorAddon
{
    void* first;
    void* pArmorAddon;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add(PairEntryArray* array, const ArmorAddon& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t iindex = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (iindex != uint32_t(-1))
        ::new (static_cast<ArmorAddon*>(array->data) + iindex) ArmorAddon(aValue);
    return iindex;
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Add_2

// @f4 0x140335310  bscore/BSTArray.inl:731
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

// @f4 0x140335350  shared/tesforms/objects/BGSMod_Bridge.h:105
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_ApplyMods_BGSObjectInstanceExtra {
struct TBO_InstanceData
{
    virtual void unknown000();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void GetMaterialSwapArray();
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual void GetValue();
    virtual void GetHealth();
    virtual void GetColorRemappingIndex();
    virtual void PostAttach3D();
    virtual void PostApplyMods(void* value);
};

struct ArgList
{
    void* apData;
    void* apObj;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_cf880af0(void* context, ArgList* args, void* value, bool flag);

void BGSMod_Property_Bridge_TESObjectARMO_InstanceData_ApplyMods(void* owner, TBO_InstanceData* apData, void* arExtra, void* apObj)
{
    ArgList args;
    args.apData = &apData;
    args.apObj = &apObj;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_cf880af0(arExtra, &args, apObj, true);
    if (apData != 0)
        apData->PostApplyMods(apObj);
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_ApplyMods_BGSObjectInstanceExtra

// @f4 0x1403353b0  shared/tesforms/objects/BGSMod_Bridge.h:127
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

// @f4 0x140335450  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Clear {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectARMO_ArmorAddonArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_Clear

// @f4 0x1403354a0  shared/formcomponents/TESForm.h:210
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

// @f4 0x140335570  shared/tesforms/objects/TESObjectARMO.h:193
namespace ns_TESObjectARMO_GetBaseInstanceData {
struct TESObjectARMO { char m_pad[1]; };
TESObjectARMO* TESObjectARMO_GetBaseInstanceData(const TESObjectARMO* self) { return (TESObjectARMO*)(self + 0x250); }
}   // namespace ns_TESObjectARMO_GetBaseInstanceData

// @f4 0x140335580  shared/tesforms/objects/TESObjectARMO.h:278
struct TESObjectARMO_GetCalculatedArmorRating_Item
{
    uint8_t unk00[0x54];
    uint16_t    usRating; // 0x54
};

// Reasoned: the item's value, or this object's default (0x2a4) without an item.
struct TESObjectARMO_GetCalculatedArmorRating_Owner
{
    uint16_t TESObjectARMO_GetCalculatedArmorRating(const TESObjectARMO_GetCalculatedArmorRating_Item* item) const;

    uint8_t unk000[0x2a4];
    uint16_t    data_usRating; // 0x2a4
};

uint16_t TESObjectARMO_GetCalculatedArmorRating_Owner::TESObjectARMO_GetCalculatedArmorRating(const TESObjectARMO_GetCalculatedArmorRating_Item* item) const
{
    if (item)
        return item->usRating;
    return data_usRating;
}

// @f4 0x1403355a0  shared/tesforms/objects/TESObjectARMO.h:257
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
    TESObjectARMO* pTemplate;
};

TESFile* TESObjectARMO::GetDescriptionOwnerFile()
{
    if (pTemplate)
        return pTemplate->GetFile(-1);
    return GetFile(-1);
}
}   // namespace ns_TESObjectARMO_GetDescriptionOwnerFile

// @f4 0x1403355c0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectARMO_29_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectARMOFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(ARMO_ID);
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMO_29_GetFormID

// @f4 0x1403355d0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectARMO_29_GetFormName {
struct ConcreteFormFactory_TESObjectARMO_29 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_TESObjectARMO_29_GetFormName(ConcreteFormFactory_TESObjectARMO_29* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_TESObjectARMO_29_GetFormName

// @f4 0x1403355e0  shared/tesforms/objects/TESObjectARMO.h:262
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

// @f4 0x1403355f0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectARMOFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(CATEGORY_ITEM);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectCategory

// @f4 0x140335600  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectName {
struct ConcreteObjectFormFactory_TESObjectARMO_29_1_1 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectName(ConcreteObjectFormFactory_TESObjectARMO_29_1_1* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectName

// @f4 0x140335610  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectARMOFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(OBJECT_ARMOR);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_GetObjectType

// @f4 0x140335620  shared/tesforms/objects/TESObject.h:149
namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_GetPropertyBridge {
struct ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1 {
    uint64_t unk00;
    uint64_t pName;
    void* pBridge;
};

void* ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_GetPropertyBridge(ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1* self) {
    return self->pBridge;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_GetPropertyBridge

// @f4 0x140335630  shared/tesforms/objects/BGSMod_Bridge.h:139
// Returns the element type of this object.
int BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyCount(void* self)
{
    return 0xe;
}

// @f4 0x140335640  shared/tesforms/objects/BGSMod_Bridge.h:178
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
    const char* pdisplayname = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = pdisplayname;
    if (pdisplayname) {
        if (!pdisplayname[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyDisplayName

// @f4 0x140335680  shared/tesforms/objects/BGSMod_Bridge.h:194
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pDisplayName[];
}

void* BGSMod_Property_Bridge_GetPropertyDisplayNameGS_TESObjectARMO(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pDisplayName[offset];
}

// @f4 0x1403356a0  shared/tesforms/objects/BGSMod_Bridge.h:206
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
float TableReader::BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectARMO(uint32_t auiIndex) const
{
	return BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[auiIndex].GetFloat();
}
}   // namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayScale_TESObjectARMO

// @f4 0x1403356d0  shared/tesforms/objects/BGSMod_Bridge.h:218
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyHigherIsBad {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_bHigherIsBad[];

uint8_t BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyHigherIsBad(void* object, uint32_t auiIndex)
{
    return BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_bHigherIsBad[auiIndex].unknown000;
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyHigherIsBad

// @f4 0x1403356f0  shared/tesforms/objects/BGSMod_Bridge.h:148
extern uint8_t BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pName[];

uint32_t BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyIndex(uint64_t self,int64_t apProperty)

{

  int stricmp;

  uint32_t index;

  int64_t *value3;

  index = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pName);

  do {

    if ((*value3 != 0) && (apProperty != 0)) {

      stricmp = _stricmp((const char*)(*value3), (const char*)(apProperty));

      if (stricmp == 0) {

        return index;

      }

    }

    index = index + 1;

    value3 = value3 + 6;

  } while (index < 0xe);

  return 0xffffffff;

}

// @f4 0x140335760  shared/tesforms/objects/BGSMod_Bridge.h:167
namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyName {
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pName[];
}

void* BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyName(void* unused_rcx, uint32_t auiIndex) {
    uint64_t offset = (uint64_t)auiIndex * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA_0_pName[offset];
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyName

// @f4 0x140335780  shared/tesforms/objects/BGSMod_Bridge.h:259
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
    unsigned int auiIndex, const TBO_InstanceData& arData, Filter::Value& arDest) const
{
    return ReadProperty<&PropertyEntry::get>(BGSMod_Property_Bridge_TESObjectARMO_InstanceData_PropertyA[auiIndex], arData, arDest);
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectARMO_InstanceData_GetPropertyValue

// @f4 0x1403357b0  shared/tesforms/objects/BGSMod_Bridge.h:229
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

// @f4 0x1403357e0  bscore/BSTArray.inl:1478
// src: PDB 1.10.155 name BSTArray::MoveItems; description (ours): moves the requested elements in the array’s allocated storage.
void BSTArray_ArmorAddon_BSTArrayHeapAllocator_MoveItems(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}

// @f4 0x140335920  bscore/BSTArray.inl:1146
namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_RemoveFast {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESObjectARMO_ArmorAddonArray::BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_TESObjectARMO_ArmorAddon_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1403359c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140335a00  bscore/BSTArray.inl:451
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140335a50  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_BGSMaterialSwap_BSTArrayHeapAllocator_SetSize

// @f4 0x140335ae0  bscore/BSTArray.inl:380
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_SetSize

// @f4 0x1429c5120  bsmain/bspointerhandlemanager.h:615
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

// @f4 0x1429c5150  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectARMO(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c5160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectARMO

// @f4 0x1429c5170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectARMO

// @f4 0x1429c5180  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectARMO

// @f4 0x1429c5190  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectARMO);
}

// @f4 0x1429c51a0  shared/tesforms/objects/TESObjectARMO.cpp:75
namespace ns_init_ARMOregister {
extern unsigned char ARMOregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsARMO();

void init_ARMOregister()
{
    RegisterComponentAccessFunction_ctor(ARMOregister, 0x1d, GetComponentsARMO);
}
}   // namespace ns_init_ARMOregister

// @f4 0x1429c51c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObjectARMO {
extern float DEG_1_TESObjectARMO;
extern float DEG_15_TESObjectARMO;

void init_DEG_15_TESObjectARMO()
{
	DEG_15_TESObjectARMO = 15.0f * DEG_1_TESObjectARMO;
}
}   // namespace ns_init_DEG_15_TESObjectARMO

// @f4 0x1429c51e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESObjectARMO {
extern float DEG_TO_RAD_TESObjectARMO;
extern float DEG_1_TESObjectARMO;

void init_DEG_1_TESObjectARMO()
{
    DEG_1_TESObjectARMO = DEG_TO_RAD_TESObjectARMO;
}
}   // namespace ns_init_DEG_1_TESObjectARMO

// @f4 0x1429c5200  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectARMO {
extern unsigned char EmptyIdentifierSC_TESObjectARMO[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectARMO()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectARMO, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectARMO

// @f4 0x1429c5210  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMO {
extern float DEG_15_TESObjectARMO;
extern float fMaxAngleToConsiderForwardC_TESObjectARMO;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMO()
{
    fMaxAngleToConsiderForwardC_TESObjectARMO = DEG_15_TESObjectARMO;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectARMO

// @f4 0x1429c54d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectARMO {
extern float DEG_1_TESObjectARMO;
extern float fSmallAngleS_TESObjectARMO;

void init_Movement_Constants_fSmallAngleS_TESObjectARMO()
{
    fSmallAngleS_TESObjectARMO = DEG_1_TESObjectARMO;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectARMO

// @f4 0x1429c54f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMO {
extern float DEG_1_TESObjectARMO;
extern float fSmallAngleSpeedS_TESObjectARMO;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMO()
{
    fSmallAngleSpeedS_TESObjectARMO = DEG_1_TESObjectARMO;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectARMO

// @f4 0x1429c5510  shared/tesforms/objects/TESObjectARMO.cpp:73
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
