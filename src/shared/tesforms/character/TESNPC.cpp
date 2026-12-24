// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include <type_traits>
#include <stddef.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include "BSSpinLock.h"
#include <atomic>
#include <cstdint>

// @f4 0x1405ae4c0
namespace ns_TESNPC_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_3917b636_operator_call

// @f4 0x1405ae510
namespace ns_TESNPC_lambda_4b841932_operator_call {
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

bool TESNPC_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_4b841932_operator_call

// @f4 0x1405ae580
namespace ns_TESNPC_lambda_b4f61d57_operator_call {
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

int TESNPC_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_TESNPC_lambda_b4f61d57_operator_call

// @f4 0x1405ae5e0
namespace ns_TESNPC_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int TESNPC_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_TESNPC_lambda_8070c6ed_operator_call

// @f4 0x1405ae620
namespace ns_NPCUtils_GetFemaleKeyword {
extern char* FemaleKeyword_pForm;

char* NPCUtils_GetFemaleKeyword()
{
	char* pObject = FemaleKeyword_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace ns_NPCUtils_GetFemaleKeyword

// @f4 0x1405ae640
namespace ns_HeadPart_HideShowHair {
extern "C" uint32_t BSGeometrySegmentData_GetNumSegments(void* self);
extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentIndex(void* self, uint32_t a, uint32_t b);
extern "C" void BSGeometrySegmentData_DisableSegment(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void BSGeometrySegmentData_EnableSegment(void* self, uint32_t a, uint32_t b, uint32_t c);

extern "C" void HeadPart_HideShowHair(void* self, uint32_t index, uint8_t flag)
{
    if (self == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[8])(self);
    if (r == nullptr) {
        return;
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl2[8])(self);
    void** objVtbl = *reinterpret_cast<void***>(obj);
    void* list = reinterpret_cast<void*(*)(void*)>(objVtbl[0x3b])(obj);
    bool found = false;
    if (list != nullptr) {
        uint32_t limit = index + 0x1e;
        uint32_t i = 0;
        if (BSGeometrySegmentData_GetNumSegments(list) != 0) {
            do {
                uint32_t v = BSGeometrySegmentData_GetSubSegmentIndex(list, i, limit);
                if (v != 0xFFU) {
                    found = true;
                    if (flag != 0) {
                        BSGeometrySegmentData_DisableSegment(list, i, v, 0);
                    } else {
                        BSGeometrySegmentData_EnableSegment(list, i, v, 0);
                    }
                }
                ++i;
            } while (i < BSGeometrySegmentData_GetNumSegments(list));
        }
    }
    if (!found) {
        void** vtbl3 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl3[0x2d])(self, flag);
    }
}
}   // namespace ns_HeadPart_HideShowHair

// @f4 0x1405ae730
namespace ns_HeadPart_HideHeadPartFunctor_operator_call {
struct SceneObject;
struct MaterialNode;

struct FixedString
{
    const void* entry;
};

struct MaterialChildren
{
    MaterialNode** entries;
    uint32_t capacity;
};

struct MaterialChildArray
{
    MaterialChildren storage;
    uint32_t count;

    MaterialNode** GetIterator(uint32_t index) const
    {
        MaterialNode** entry = 0;
        if (count != 0)
            entry = storage.entries + index;
        return entry;
    }
};

struct MaterialNode
{
    const MaterialChildArray& Children() const
    {
        const size_t childrenOffset = 0x78;
        return *reinterpret_cast<const MaterialChildArray*>(
            reinterpret_cast<const uint8_t*>(this) + childrenOffset);
    }

    const FixedString& TargetName() const
    {
        const size_t targetNameOffset = 0x170;
        return *reinterpret_cast<const FixedString*>(
            reinterpret_cast<const uint8_t*>(this) + targetNameOffset);
    }
};

SceneObject* BSUtilities_GetObjectByName(SceneObject* root, const FixedString& name, bool allowFallback, bool searchRoot);
void HeadPart_HideShowHair(SceneObject* target, uint32_t materialIndex, bool enable);

struct MaterialVisitor
{
    SceneObject* root;
    uint32_t materialIndex;
    bool enable;

    int HeadPart_HideHeadPartFunctor_operator_call(MaterialNode* node);
};

int MaterialVisitor::HeadPart_HideHeadPartFunctor_operator_call(MaterialNode* node)
{
    if (node)
    {
        SceneObject* target = BSUtilities_GetObjectByName(root, node->TargetName(), true, true);
        HeadPart_HideShowHair(target, materialIndex, enable);

        MaterialVisitor visitor = { root, materialIndex, enable };
        MaterialNode** child = node->Children().GetIterator(0);
        MaterialNode** end = node->Children().GetIterator(node->Children().count);
        while (child != end)
        {
            if (visitor.HeadPart_HideHeadPartFunctor_operator_call(*child) != 1)
                break;
            ++child;
        }
    }
    return 1;
}
}   // namespace ns_HeadPart_HideHeadPartFunctor_operator_call

// @f4 0x1405aea20
namespace ns_TESNPC_dtor {
struct TESNPC;
extern BSSimpleList<TESNPC*> TESNPC_CharGenPresetFaceList;
void BSSimpleList_TESNPC_RemoveAll(BSSimpleList<TESNPC*>*,bool,bool);
struct MemoryManager{void MemoryManager_UpdateInitState(unsigned*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern unsigned MemoryManager_Instance_uiinitFence;
inline void FreeNode(BSSimpleList<TESNPC*>* node){BSSimpleList_TESNPC_RemoveAll(node,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(node,false);}
struct EventSource{void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*);};struct MenuManager{unsigned long long unk00,unk08,unk10;EventSource source;};extern MenuManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
void BSFixedStringCS_dtor(void*);void BGSAttachParentArray_dtor(void*);void BGSOverridePackCollection_dtor(void*);
extern void* TESNPC_vftable_TESBoundAnimObject[];
extern void* TESNPC_vftable_TESActorBaseData[];
extern void* TESNPC_vftable_TESContainer[];
extern void* TESNPC_vftable_TESSpellList[];
extern void* TESNPC_vftable_TESAIForm[];
extern void* TESNPC_vftable_TESFullName[];
extern void* TESNPC_vftable_ActorValueOwner[];
extern void* TESNPC_vftable_BGSDestructibleObjectForm[];
extern void* TESNPC_vftable_BGSSkinForm[];
extern void* TESNPC_vftable_BaseFormComponent[];
extern void* TESNPC_vftable_IKeywordFormBase[];
extern void* TESNPC_vftable_BGSAttackDataForm[];
extern void* TESNPC_vftable_BGSPerkRankArray[];
extern void* TESNPC_vftable_BGSPropertySheet[];
extern void* TESNPC_vftable_TESRaceForm[];
extern void* TESNPC_vftable_BGSOverridePackCollection[];
extern void* TESNPC_vftable_BGSForcedLocRefType[];
extern void* TESNPC_vftable_BGSNativeTerminalForm[];
extern void* TESNPC_vftable_BSTEventSink[];
extern void* BSTEventSink_MenuOpenCloseEvent_vftable[];
extern void* BaseFormComponent_vftable[];
// src: PC_PDB_2019 0x1405aea20
struct TESNPC{
void** field0;
unsigned long long field8;
unsigned long long field10;
unsigned long long field18;
unsigned long long field20;
unsigned long long field28;
unsigned long long field30;
unsigned long long field38;
unsigned long long field40;
unsigned long long field48;
unsigned long long field50;
unsigned long long field58;
unsigned long long field60;
void** field68;
unsigned flags70,unk74;
unsigned long long field78;
unsigned long long field80;
unsigned long long field88;
unsigned long long field90;
unsigned long long field98;
unsigned long long fielda0;
unsigned long long fielda8;
unsigned long long fieldb0;
unsigned long long fieldb8;
unsigned long long fieldc0;
unsigned long long fieldc8;
void** fieldd0;
unsigned long long fieldd8;
unsigned long long fielde0;
void** fielde8;
unsigned long long fieldf0;
void** fieldf8;
unsigned long long field100;
unsigned long long field108;
unsigned long long field110;
unsigned long long field118;
void** field120;
unsigned long long field128;
void** field130;
void** field138;
unsigned long long field140;
void** field148;
unsigned long long field150;
void** field158;
void** field160;
unsigned long long field168;
unsigned long long field170;
void** field178;
unsigned long long field180;
void** field188;
unsigned long long field190;
unsigned long long field198;
void** field1a0;
unsigned long long field1a8;
void** field1b0;
unsigned long long field1b8;
void** field1c0;
unsigned long long field1c8;
unsigned long long field1d0;
unsigned long long field1d8;
unsigned long long field1e0;
unsigned long long field1e8;
unsigned long long field1f0;
void** field1f8;
unsigned long long field200;
void** field208;
unsigned long long field210;
void** field218;
unsigned long long field220;
unsigned long long field228;
unsigned long long field230;
unsigned long long field238;
unsigned long long field240;
unsigned long long field248;
unsigned long long field250;
unsigned long long field258;
unsigned long long field260;
unsigned long long field268;
unsigned long long field270;
unsigned long long field278;
unsigned long long field280;
unsigned long long field288;
unsigned long long field290;
unsigned long long field298;
bool IsListed()const{return (flags70>>2)&1;}void ClearData();void TESActorBase_dtor();void TESNPC_dtor();};
void TESNPC::TESNPC_dtor(){
field0=TESNPC_vftable_TESBoundAnimObject;
field68=TESNPC_vftable_TESActorBaseData;
fieldd0=TESNPC_vftable_TESContainer;
fielde8=TESNPC_vftable_TESSpellList;
fieldf8=TESNPC_vftable_TESAIForm;
field120=TESNPC_vftable_TESFullName;
field130=TESNPC_vftable_ActorValueOwner;
field138=TESNPC_vftable_BGSDestructibleObjectForm;
field148=TESNPC_vftable_BGSSkinForm;
field158=TESNPC_vftable_BaseFormComponent;
field160=TESNPC_vftable_IKeywordFormBase;
field178=TESNPC_vftable_BGSAttackDataForm;
field188=TESNPC_vftable_BGSPerkRankArray;
field1a0=TESNPC_vftable_BGSPropertySheet;
field1b0=TESNPC_vftable_TESRaceForm;
field1c0=TESNPC_vftable_BGSOverridePackCollection;
field1f8=TESNPC_vftable_BGSForcedLocRefType;
field208=TESNPC_vftable_BGSNativeTerminalForm;
field218=TESNPC_vftable_BSTEventSink;
ClearData();
if(IsListed()){BSSimpleList<TESNPC*>* next=TESNPC_CharGenPresetFaceList.m_pkNext;if(next||TESNPC_CharGenPresetFaceList.m_item){BSSimpleList<TESNPC*>* current=&TESNPC_CharGenPresetFaceList;BSSimpleList<TESNPC*>* previous=current;while(current){if(current->m_item==this)break;previous=current;current=current->m_pkNext;}if(current){if(current==&TESNPC_CharGenPresetFaceList){if(next){TESNPC_CharGenPresetFaceList.m_pkNext=next->m_pkNext;TESNPC_CharGenPresetFaceList.m_item=next->m_item;next->m_pkNext=0;BSSimpleList_TESNPC_RemoveAll(next,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(next,false);}else TESNPC_CharGenPresetFaceList.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_TESNPC_RemoveAll(current,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(current,false);}}}}
if(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->source.BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&field218);
BSFixedStringCS_dtor(&field298);BGSAttachParentArray_dtor(&field220);field218=BSTEventSink_MenuOpenCloseEvent_vftable;field208=BaseFormComponent_vftable;field1f8=BaseFormComponent_vftable;BGSOverridePackCollection_dtor(&field1c0);field1b0=BaseFormComponent_vftable;TESActorBase_dtor();
}
}   // namespace ns_TESNPC_dtor

// @f4 0x1405b0ea0
namespace ns_TESNPC_Copy {
// A form component that copies itself from another form's.
class FormComponent30
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void CopyData(const void* data, void* owner);
};

// The component a form returns for a four-character type code.
class TypedFormComponent
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void CopyFrom(const TypedFormComponent* other);
};

class FormComponent220
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void CopyFrom(const FormComponent220* other, void* owner);
};

struct HeapManager
{
    void* unk00;
};

// An array of entries this form owns while bit 8 of its flags is set.
struct OwnedEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;                  // 0x10
};

struct ExtraStatRecord;

// The actor-base form whose components and settings are copied.
class ActorBaseForm
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn3a();
    virtual void vfn3b();
    virtual void vfn3c();
    virtual void vfn3d();
    virtual void vfn3e();
    virtual void vfn3f();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual const void* GetComponentData68() const;
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn4a();
    virtual void vfn4b();
    virtual void vfn4c();
    virtual void vfn4d();
    virtual void vfn4e();
    virtual void vfn4f();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn5a();
    virtual void vfn5b();
    virtual void vfn5c();
    virtual void vfn5d();
    virtual void vfn5e();
    virtual void vfn5f();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void* GetLinkedData();
    virtual void SetLinkedData(void* data);

    uint8_t unk008[0x1a - 0x08];
    uint8_t typeCode;                    // 0x1a
    uint8_t unk01b[0x30 - 0x1b];
    FormComponent30 component30;         // 0x30
    uint8_t unk038[0x68 - 0x38];
    uint64_t component68;                // 0x68
    uint32_t flags;                      // 0x70
    uint8_t unk074[0xe8 - 0x74];
    uint8_t componentE8[0x10];           // 0xe8
    uint8_t componentF8[0x28];           // 0xf8
    uint8_t component120[0x18];          // 0x120
    uint8_t component138[0x10];          // 0x138
    uint8_t component148[0x10];          // 0x148
    uint8_t component158[0x20];          // 0x158
    uint8_t component178[0x10];          // 0x178
    uint8_t component188[0x18];          // 0x188
    uint8_t component1A0[0x10];          // 0x1a0
    uint8_t component1B0[0x10];          // 0x1b0
    uint8_t component1C0[0x38];          // 0x1c0
    uint8_t component1F8[0x10];          // 0x1f8
    uint8_t component208[0x18];          // 0x208
    FormComponent220 component220;       // 0x220
    uint8_t unk228[0x238 - 0x228];
    void* unk238;                        // 0x238
    void* unk240;                        // 0x240
    uint8_t unk248[0x250 - 0x248];
    void* unk250;                        // 0x250
    uint8_t unk258[0x278 - 0x258];
    uint32_t unk278;                     // 0x278
    uint32_t unk27c;                     // 0x27c
    uint32_t unk280;                     // 0x280
    uint32_t unk284;                     // 0x284
    uint32_t unk288;                     // 0x288
    uint8_t unk28c[0x290 - 0x28c];
    void* entries;                       // 0x290, an OwnedEntryArray* while bit 8 of flags is set
    uint8_t name298[0x08];               // 0x298
    void* unk2a0;                        // 0x2a0
    void* unk2a8;                        // 0x2a8
    void* unk2b0;                        // 0x2b0
    void* unk2b8;                        // 0x2b8
    void* unk2c0;                        // 0x2c0
    void* unk2c8;                        // 0x2c8
    uint8_t unk2d0[0x2d8 - 0x2d0];
    ExtraStatRecord* statRecord;         // 0x2d8
    uint8_t unk2e0[0x2e9 - 0x2e0];
    bool unk2e9;                         // 0x2e9

    bool OwnsEntries() const
    {
        return (flags >> 8) & 1;
    }

    OwnedEntryArray* OwnedEntries() const
    {
        return OwnsEntries() ? static_cast<OwnedEntryArray*>(entries) : NULL;
    }

    void* SharedEntries() const
    {
        return OwnsEntries() ? NULL : entries;
    }
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* object, bool aligned);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);

void TESAIForm_CopyComponent(void* component, const void* source);
void TESSpellList_CopyComponent(void* component, const void* source);
void TESRaceForm_CopyComponent(void* component, const void* source);
void TESActorBaseData_CopyComponent(void* component, const void* source);
void TESFullName_CopyComponent(void* component, const void* source);
TypedFormComponent* TESForm_GetFormComponent_2(ActorBaseForm* form, uint32_t type);
void BGSDestructibleObjectForm_CopyComponent(void* component, const void* source);
void BGSKeywordForm_CopyComponent(void* component, const void* source);
void BGSAttackDataForm_CopyComponent(void* component, const void* source);
void BGSOverridePackCollection_CopyComponent(void* component, const void* source);
void BGSPerkRankArray_CopyComponent(void* component, const void* source);
void BGSPropertySheet_CopyComponent_TESForm(void* component, const void* source, ActorBaseForm* owner);
void BGSNativeTerminalForm_CopyComponent(void* component, const void* source);
void BGSSkinForm_CopyComponent(void* component, const void* source);
void BGSForcedLocRefType_CopyComponent_TESForm(void* component, const void* source, ActorBaseForm* owner);
void BSFixedStringCS_operator_assign(void* name, const void* source);
void TESNPC_CopyHeadData(ActorBaseForm* form, ActorBaseForm* source, bool copyAll);
void* TESNPC_GetOrCreateCreatureSounds(ActorBaseForm* form);
void CreatureSounds_Copy(void* entries, OwnedEntryArray* source);
void TESNPC_SetSoundCreature(ActorBaseForm* form, void* entries);
ExtraStatRecord* BSTArray_float_BSTArrayHeapAllocator_ctor_uint(void* memory, uint32_t count);
void BSTArray_float_BSTArrayHeapAllocator_AddN(ExtraStatRecord* record, const float* value, uint32_t count);
void BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator(const ExtraStatRecord* source, ExtraStatRecord* record);
void BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor(ExtraStatRecord* record, uint32_t flags);
float TESNPC_GetFacialBoneMorphIntensity(ActorBaseForm* form);
void TESNPC_SetFacialBoneMorphIntensity(ActorBaseForm* form, float value);

// Copies another actor-base form's components and settings into this one.
void TESNPC_Copy(ActorBaseForm* form, ActorBaseForm* source)
{
    if (source->typeCode != 0x2d)
        return;

    if (OwnedEntryArray* owned = form->OwnedEntries())
    {
        if (owned->data != NULL)
        {
            owned->Deallocate();
            owned->items.size = 0;
        }
        BSTArrayBase_dtor(&owned->items);
        BSTArrayHeapAllocator_dtor(owned);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owned, false);
    }
    form->entries = NULL;

    TESAIForm_CopyComponent(form->componentF8, source->componentF8);
    TESSpellList_CopyComponent(form->componentE8, source->componentE8);
    TESRaceForm_CopyComponent(form->component1B0, source->component1B0);
    TESActorBaseData_CopyComponent(&form->component68, &source->component68);
    TESFullName_CopyComponent(form->component120, source->component120);
    TypedFormComponent* target = TESForm_GetFormComponent_2(form, 'TNCC');
    const TypedFormComponent* from = TESForm_GetFormComponent_2(source, 'TNCC');
    target->CopyFrom(from);
    BGSDestructibleObjectForm_CopyComponent(form->component138, source->component138);
    BGSKeywordForm_CopyComponent(form->component158, source->component158);
    BGSAttackDataForm_CopyComponent(form->component178, source->component178);
    BGSOverridePackCollection_CopyComponent(form->component1C0, source->component1C0);
    BGSPerkRankArray_CopyComponent(form->component188, source->component188);
    BGSPropertySheet_CopyComponent_TESForm(form->component1A0, source->component1A0, form);
    BGSNativeTerminalForm_CopyComponent(form->component208, source->component208);
    BGSSkinForm_CopyComponent(form->component148, source->component148);
    form->component30.CopyData(source->GetComponentData68(), form);
    form->component220.CopyFrom(&source->component220, form);
    BGSForcedLocRefType_CopyComponent_TESForm(form->component1F8, source->component1F8, form);
    form->unk238 = source->unk238;
    BSFixedStringCS_operator_assign(form->name298, source->name298);
    form->unk240 = source->unk240;
    form->unk2b0 = source->unk2b0;
    form->unk2b8 = source->unk2b8;
    form->unk2c0 = source->unk2c0;
    form->SetLinkedData(source->GetLinkedData());
    form->unk2c8 = source->unk2c8;
    TESNPC_CopyHeadData(form, source, true);
    form->unk2a8 = source->unk2a8;
    form->unk284 = source->unk284;
    form->unk288 = source->unk288;
    form->unk278 = source->unk278;
    form->unk27c = source->unk27c;
    form->unk280 = source->unk280;

    if (source->OwnedEntries() != NULL)
    {
        void* entries = TESNPC_GetOrCreateCreatureSounds(form);
        CreatureSounds_Copy(entries, source->OwnedEntries());
    }
    else
        TESNPC_SetSoundCreature(form, source->SharedEntries());

    form->unk2e9 = source->unk2e9;
    form->unk250 = source->unk250;
    form->unk2a0 = source->unk2a0;

    if (source->statRecord != NULL)
    {
        if (form->statRecord == NULL)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
            ExtraStatRecord* record = memory != NULL ? BSTArray_float_BSTArrayHeapAllocator_ctor_uint(memory, 5) : NULL;
            form->statRecord = record;
            const float zero = 0.0f;
            BSTArray_float_BSTArrayHeapAllocator_AddN(record, &zero, 5);
        }
        BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator(source->statRecord, form->statRecord);
    }
    else if (form->statRecord != NULL)
    {
        BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor(form->statRecord, 1);
        form->statRecord = NULL;
    }

    TESNPC_SetFacialBoneMorphIntensity(form, TESNPC_GetFacialBoneMorphIntensity(source));
}
}   // namespace ns_TESNPC_Copy

// @f4 0x1405b1810
namespace ns_TESNPC_ScaleFaceBones_NiAVObject {
struct Object;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    Object* object;
    bool* flag;
};

void BSVisit_TraverseScenegraphNodes_lambda_e90c382f(Target* target, Pack* pack);

// Runs the worker on the target with the object and flag.
void TESNPC_ScaleFaceBones_NiAVObject(Object* object, Target* target, bool flag)
{
    Pack pack = { object, &flag };
    BSVisit_TraverseScenegraphNodes_lambda_e90c382f(target, &pack);
}
}   // namespace ns_TESNPC_ScaleFaceBones_NiAVObject

// @f4 0x1405b1850
namespace ns_TESNPC_ScaleFaceBones_BSSkin {
class BSFixedString
{
public:
    const char* QString() const;

    const char* m_pData;
};

class NiAVObject : public NiObject
{
public:
    BSFixedString m_kName;
};

const char* BSstristr(const char* apStr, const char* apSubStr);

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator() : m_pCurr(0) {}
        explicit const_iterator(const T* apCurr) : m_pCurr(apCurr) {}
        const T& operator*() const { return *m_pCurr; }
        const_iterator& operator++() { ++m_pCurr; return *this; }
        bool operator!=(const const_iterator& arOther) const { return m_pCurr != arOther.m_pCurr; }
        const T* m_pCurr;
    };

    const_iterator begin() const
    {
        return const_iterator(this->size == 0 ? 0 : static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(this->size == 0 ? 0 : static_cast<const T*>(this->data) + this->size);
    }
};

namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    };
}

class TESNPC
{
public:
    void ScaleFaceBones(BSSkin::Instance* apSkin) const;

private:
    void MorphFaceBone(NiAVObject* apBone, bool abScale) const;
};

extern "C" const char str_skin_bone[];

// src: PC_PDB_2019 0x1405b1850
void TESNPC::ScaleFaceBones(BSSkin::Instance* apSkin) const
{
    for (const NiAVObject* pBone : apSkin->BoneA)
    {
        if (pBone)
        {
            const char* pName = pBone->m_kName.QString();
            if (pName && BSstristr(pName, str_skin_bone) == pName)
                MorphFaceBone(const_cast<NiAVObject*>(pBone), true);
        }
    }
}
}   // namespace ns_TESNPC_ScaleFaceBones_BSSkin

// @f4 0x1405b2990
namespace ns_TESNPC_InstanceData_PostAttach3D {
struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct Form
{
    uint8_t unk00[0x1a];
    uint8_t type;
    uint8_t unk1b[0x418 - 0x1b];
    void* unk418;
};

void TBO_InstanceData_PostAttach3D(void* a, void* b, void* c);
void NiNode_ForEachChild_lambda_20415c28(void* target, void** handle);

void TESNPC_InstanceData_PostAttach3D(void* a, Object* obj, Form* form)
{
    TBO_InstanceData_PostAttach3D(a, obj, form);

    if (obj == 0)
        return;

    void* result = obj->unk20();
    if (result == 0)
        return;

    void* value = 0;
    if (form != 0)
    {
        Form* selected = (form->type == 0x41) ? form : 0;
        if (selected != 0)
            value = selected->unk418;
    }

    void* local = value;
    if (local == 0)
        return;

    void* handle = &local;
    NiNode_ForEachChild_lambda_20415c28(result, &handle);
}
}   // namespace ns_TESNPC_InstanceData_PostAttach3D

// @f4 0x1405b2a10
namespace ns_TESNPC_InstanceData_GetKeywordData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* TESNPC_InstanceData_GetKeywordData(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_TESNPC_InstanceData_GetKeywordData

// @f4 0x1405b2a20
namespace ns_TESNPC_InstanceData_CreateKeywordData {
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

extern "C" void TESNPC_InstanceData_CreateKeywordData(TESObjectARMO_InstanceData_CreateKeywordData_Struct* self)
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
}   // namespace ns_TESNPC_InstanceData_CreateKeywordData

// @f4 0x1405b2a90
namespace ns_TESNPC_InstanceData_DeleteKeywordData {
class NPCInstanceExtra {
public:
  virtual ~NPCInstanceExtra();
};
// src: RTTI for TESNPC::InstanceData, reasoned owned extra-data cleanup.
void ClearNPCInstanceExtra(void *instance) {
  NPCInstanceExtra **extra = reinterpret_cast<NPCInstanceExtra **>(
      static_cast<uint8_t *>(instance) + 0x28);
  if (*extra)
    delete *extra;
  *extra = 0;
}
}   // namespace ns_TESNPC_InstanceData_DeleteKeywordData

// @f4 0x1405b2ac0
namespace ns_TESNPC_InstanceData_GetEnchantmentArray {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* TESNPC_InstanceData_GetEnchantmentArray(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_TESNPC_InstanceData_GetEnchantmentArray

// @f4 0x1405b2ad0
namespace ns_TESNPC_InstanceData_CreateEnchantmentArray {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x18];
    void* field18;
};

extern "C" void TESNPC_InstanceData_CreateEnchantmentArray(Cls* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls*)>(vtable[8])(self);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(static_cast<uint8_t*>(mem) + 0x10);
        self->field18 = mem;
    } else {
        self->field18 = nullptr;
    }
}
}   // namespace ns_TESNPC_InstanceData_CreateEnchantmentArray

// @f4 0x1405b2b60
namespace ns_TESNPC_InstanceData_DeleteEnchantmentArray {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Array : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Array() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void TESNPC_InstanceData_DeleteEnchantmentArray();

    char pad[0x18];
    Array* items;     // 0x18
};

void Holder::TESNPC_InstanceData_DeleteEnchantmentArray()
{
    Array* array = items;
    if (array)
    {
        array->~Array();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, array, false);
    }
    items = 0;
}
}   // namespace ns_TESNPC_InstanceData_DeleteEnchantmentArray

// @f4 0x1405b2c00
namespace ns_TESNPC_InstanceData_GetMaterialSwapArray {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* TESNPC_InstanceData_GetMaterialSwapArray(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_TESNPC_InstanceData_GetMaterialSwapArray

// @f4 0x1405b2c10
namespace ns_TESNPC_InstanceData_CreateMaterialSwapArray {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void TESNPC_InstanceData_CreateMaterialSwapArray(Cls* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*)>(vtbl[0xb])(self);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk20 = mem;
        return;
    }
    self->unk20 = nullptr;
}
}   // namespace ns_TESNPC_InstanceData_CreateMaterialSwapArray

// @f4 0x1405b2ca0
namespace ns_TESNPC_InstanceData_DeleteMaterialSwapArray {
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
    uint8_t pad0[0x20];
    BSTPointerArray* array;
};

void TESNPC_InstanceData_DeleteMaterialSwapArray(Holder* holder)
{
    BSTPointerArray* arr = holder->array;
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
        holder->array = nullptr;
    }
    else
    {
        holder->array = nullptr;
    }
}
}   // namespace ns_TESNPC_InstanceData_DeleteMaterialSwapArray

// @f4 0x1405b2d40
namespace ns_TESNPC_InstanceData_GetColorRemappingIndex {
// src: reasoned name - one instance's data block whose scale field this accessor returns.
class InstanceDataBlock
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float unk30;
};

float TESNPC_InstanceData_GetColorRemappingIndex(InstanceDataBlock* instance)
{
    return instance->unk30;
}
}   // namespace ns_TESNPC_InstanceData_GetColorRemappingIndex

// @f4 0x1405b2d50
namespace ns_TESNPC_CreateInstanceData {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    TBO_InstanceData() throw() {}
    virtual ~TBO_InstanceData();
};

class TESNPC
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apCopyFrom) const;

    char pad8[0x74 - 8];
    uint16_t wField74;

    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData(const TESNPC* npc) throw() : p0(0), p1(0), p2(0), p3(0), fMax(FLT_MAX), wValue(npc->wField74) {}
        virtual ~InstanceData();
        const InstanceData& operator=(const InstanceData& other);

        static void* operator new(size_t size) throw()
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
        }

        void* p0;
        void* p1;
        void* p2;
        void* p3;
        float fMax;
        uint16_t wValue;
    };
};

// src: PC_PDB_2019 0x1405b2d50
TBO_InstanceData* TESNPC::CreateInstanceData(const TBO_InstanceData* apCopyFrom) const
{
    InstanceData* data = new InstanceData(this);
    if (apCopyFrom)
        *data = *(const InstanceData*)apCopyFrom;
    return data;
}
}   // namespace ns_TESNPC_CreateInstanceData

// @f4 0x1405b2e00
namespace ns_TESNPC_HasKeyword {
// addr: 0x1405b2e00
// src: reasoned name -- TESNPC::HasKeyword, PC_PDB_2019 0x1405b2e00

extern "C" bool BGSKeywordForm_HasKeyword(const void* self, const void* kw, const void* data);
extern "C" int TESActorBase_GetSex(void* npc);
extern "C" void* FemaleKeyword_pForm;

struct TemplateData { char pad[0x1d8]; unsigned int flags; };
struct KeywordForm { char pad[0x58]; TemplateData* tmpl; };

bool TESNPC_HasKeyword(KeywordForm* self, const void* kw, const void* data)
{
    bool result = BGSKeywordForm_HasKeyword(self, kw, data);
    if (!result) {
        char* b = (char*)self;
        bool usesTemplate = (bool)((*(unsigned int*)(b - 0x150) >> 3) & 1);
        if (!(usesTemplate && self->tmpl && (bool)((self->tmpl->flags >> 9) & 1))) {
            if (FemaleKeyword_pForm && FemaleKeyword_pForm == kw) {
                bool female = (bool)((*(unsigned int*)(b - 0xf0) >> 19) & 1);
                result = (TESActorBase_GetSex(b - 0x160) == 1) == !female;
            }
        }
    }
    return result;
}
}   // namespace ns_TESNPC_HasKeyword

// @f4 0x1405b2e90
namespace ns_TESNPC_GetSoundForTag {
// Looks up an entry in the member container at +0x60 and returns it, or null.
// src: reasoned name
extern "C" void* BGSSoundTagComponent_LookupTag(void* container);

// Dispatches the argument to the object's handler.  src: reasoned name
extern "C" void TESRace_GetSoundForTag(void* object, void* argument);

// The host: an entry table at +0x60 and the handler object at +0x1b8.
// src: reasoned name
struct Host {
    uint8_t m_pad00[0x60];    // 0x000
    uint8_t m_table[0x158];   // 0x060
    void* m_object;           // 0x1b8
};

// Runs the handler stored on the host unless the table already has an entry.
// src: reasoned name
void Host_Dispatch(Host* self, void* argument)
{
    if (BGSSoundTagComponent_LookupTag(self->m_table) != 0)
        return;

    void* object = self->m_object;
    if (!object)
        return;

    TESRace_GetSoundForTag(object, argument);
}
}   // namespace ns_TESNPC_GetSoundForTag

// @f4 0x1405b2ee0
namespace ns_TESNPC_GetModel {
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

struct FaceData;
extern const char str_empty[];
const char* TESRace_GetModel(FaceData* data, SEX sex, bool full);

class TESNPC {
public:
    SEX GetSex();
    const char* GetModel(bool full);

    uint8_t unk000[0x1b8];
    FaceData* faceData;
};

// The name from the NPC's face data for its sex, or an empty string.
const char* TESNPC::GetModel(bool full) {
    FaceData* data = faceData;
    if (data) {
        return TESRace_GetModel(data, GetSex(), full);
    }
    return str_empty;
}
}   // namespace ns_TESNPC_GetModel

// @f4 0x1405b2f30
namespace ns_TESNPC_GetBehaviorGraphName {
enum SEX { SEX_MALE, SEX_FEMALE };

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& other) throw();

    const char* pData;
};

class TESModel
{
public:
    virtual ~TESModel();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual const char* GetModel();         // slot 7

    char pad08[0x28];
};

class TESRace
{
public:
    char pad00[0x2e8];
    TESModel behaviorGraph[2];      // 0x2e8, stride 0x30
};

class TESNPC
{
public:
    SEX GetSex();
    void GetBehaviorGraphName(BSFixedString& aOutFileName) const;

    char pad00[0x1b8];
    TESRace* pRace;                 // 0x1b8
};

// src: PC_PDB_2019 0x1405b2f30
void TESNPC::GetBehaviorGraphName(BSFixedString& aOutFileName) const
{
    TESRace* race = pRace;
    if (race)
    {
        SEX sex = ((TESNPC*)this)->GetSex();
        aOutFileName = BSFixedString(race->behaviorGraph[sex].GetModel());
    }
}
}   // namespace ns_TESNPC_GetBehaviorGraphName

// @f4 0x1405b2fa0
namespace ns_TESNPC_GetRootBehaviorGraphName {
extern "C" uint32_t TESActorBase_GetSex(void* self);
extern "C" bool TESNPC_GetRootBehaviorGraphName_TESRace(void* self, uint32_t a, void* b, uint32_t c);

struct Cls {
    uint8_t unk00[0x1b8];
    void* ptr1b8;
};

extern "C" bool TESNPC_GetRootBehaviorGraphName(Cls* self, void* arg)
{
    void* p = self->ptr1b8;
    if (p != nullptr) {
        uint32_t v = TESActorBase_GetSex(self);
        if (TESNPC_GetRootBehaviorGraphName_TESRace(p, v, arg, 0)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESNPC_GetRootBehaviorGraphName

// @f4 0x1405b31a0
namespace ns_TESNPC_GetChargenModelName {
// TESNPC_GetChargenModelName: builds a face-bones model path from a model path by dropping its 4-character
// extension and appending "_female" (when asked) and "_faceBones.nif".

void TESNPC_GetChargenModelName(char* a_out, unsigned int a_size, const char* a_model, bool a_female)
{
    if (a_model) {
        size_t len = strlen(a_model);
        if (len > 4) {
            size_t baseLen = len - 4;
            if (a_size > baseLen) {
                strncpy_s(a_out, baseLen + 1, a_model, baseLen);
                a_out[len - 4] = 0;
                if (a_female) {
                    strcat_s(a_out, a_size, "_female");
                }
                strcat_s(a_out, a_size, "_faceBones.nif");
            }
        }
    }
}
}   // namespace ns_TESNPC_GetChargenModelName

// @f4 0x1405b3240
namespace ns_TESNPC_GetXPValue {
class TESRace {
public:
    unsigned short GetBaseXPValue() const
    {
        // RACE_DATA starts at 0x180; its XP value is at 0x84.
        return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x204);
    }
};

class TESNPC {
public:
    class InstanceData {
    public:
        unsigned short GetXPValueOffset() const
        {
            return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x34);
        }
    };

    short GetXPValue(const InstanceData* instance) const;

private:
    const TESRace* GetFormRace() const
    {
        // TESRaceForm starts at 0x1b0; its race pointer is at 0x08.
        return *reinterpret_cast<TESRace* const*>(reinterpret_cast<const char*>(this) + 0x1b8);
    }

    unsigned short GetXPValueOffset() const
    {
        // TESActorBaseData starts at 0x68; actorData.xpValueOffset is at 0x0c.
        return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x74);
    }
};

// src: PC_PDB_2019 0x1405b3240
short TESNPC::GetXPValue(const InstanceData* instance) const
{
    const TESRace* race = GetFormRace();
    unsigned short raceXP = race ? race->GetBaseXPValue() : 0;
    return static_cast<short>(raceXP + (instance ? instance->GetXPValueOffset() : GetXPValueOffset()));
}
}   // namespace ns_TESNPC_GetXPValue

// @f4 0x1405b36e0
namespace ns_TESNPC_CopyMorphAndHeadDataFromNPC {
// addr: 0x1405b36e0
// src: PC_PDB_2019 0x1405b36e0
// src: public symbol name TESNPC::CopyMorphAndHeadDataFromNPC(apSource), copies the morph weight and body morph region values, then the head data

struct LocalNiPoint3
{
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
};

// A heap array of floats: the block pointer first, the element count at 0x10.
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline const float& operator[](uint32_t aiIndex) const { return ((const float*)data)[aiIndex]; }
};

class BGSCharacterMorph
{
public:
    enum BODY_MORPH_REGION
    {
        BMR_TORSO = 0,
        BMR_COUNT = 5
    };
};

class LocalTESNPC
{
public:
    void TESNPC_CopyMorphAndHeadDataFromNPC(const LocalTESNPC* apSource);
    __forceinline float GetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion) const
    {
        float fValue = 0.0f;
        if (pMorphRegionSliderValuesA && aeRegion != BGSCharacterMorph::BMR_COUNT)
            fValue = (*pMorphRegionSliderValuesA)[aeRegion];
        return fValue;
    }
    void TESNPC_SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue);
    void TESNPC_CopyHeadData(const LocalTESNPC* apSource, bool abCopyHeadParts);

    uint64_t m_unk000, m_unk008, m_unk010, m_unk018;
    uint64_t m_unk020, m_unk028, m_unk030, m_unk038;
    uint64_t m_unk040, m_unk048, m_unk050, m_unk058;
    uint64_t m_unk060, m_unk068, m_unk070, m_unk078;
    uint64_t m_unk080, m_unk088, m_unk090, m_unk098;
    uint64_t m_unk0A0, m_unk0A8, m_unk0B0, m_unk0B8;
    uint64_t m_unk0C0, m_unk0C8, m_unk0D0, m_unk0D8;
    uint64_t m_unk0E0, m_unk0E8, m_unk0F0, m_unk0F8;
    uint64_t m_unk100, m_unk108, m_unk110, m_unk118;
    uint64_t m_unk120, m_unk128, m_unk130, m_unk138;
    uint64_t m_unk140, m_unk148, m_unk150, m_unk158;
    uint64_t m_unk160, m_unk168, m_unk170, m_unk178;
    uint64_t m_unk180, m_unk188, m_unk190, m_unk198;
    uint64_t m_unk1A0, m_unk1A8, m_unk1B0, m_unk1B8;
    uint64_t m_unk1C0, m_unk1C8, m_unk1D0, m_unk1D8;
    uint64_t m_unk1E0, m_unk1E8, m_unk1F0, m_unk1F8;
    uint64_t m_unk200, m_unk208, m_unk210, m_unk218;

    uint64_t AttachParents[3];          // +0x220
    uint64_t data;                      // +0x238
    void* pCl;                          // +0x240
    void* pHeadRelatedData;             // +0x248
    void* pGiftFilter;                  // +0x250
    void* pCombatStyle;                 // +0x258
    uint32_t iFileOffset;               // +0x260
    uint32_t unk264;                    // +0x264
    void* pOriginalRace;                // +0x268
    LocalTESNPC* pFaceNPC;                   // +0x270
    LocalNiPoint3 MorphWeight;               // +0x278
    float fHeight;                      // +0x284
    float fHeightMax;                   // +0x288
    void* pSoundCreature;               // +0x290
    uint64_t ShortName;                 // +0x298
    void* pFarSkin;                     // +0x2A0
    void* pPowerArmorFurn;              // +0x2A8
    void* pDefOutfit;                   // +0x2B0
    void* pSleepOutfit;                 // +0x2B8
    void* pDefaultPackList;             // +0x2C0
    void* pCrimeFaction;                // +0x2C8
    void* pHeadPartsA;                  // +0x2D0
    FloatArray* pMorphRegionSliderValuesA;  // +0x2D8
};

void LocalTESNPC::TESNPC_CopyMorphAndHeadDataFromNPC(const LocalTESNPC* apSource)
{
    MorphWeight = apSource->MorphWeight;

    for (uint32_t i = 0; i < BGSCharacterMorph::BMR_COUNT; ++i)
    {
        BGSCharacterMorph::BODY_MORPH_REGION eRegion = (BGSCharacterMorph::BODY_MORPH_REGION)i;
        TESNPC_SetBodyMorphRegionValue(eRegion, apSource->GetBodyMorphRegionValue(eRegion));
    }

    TESNPC_CopyHeadData(apSource, false);
}
}   // namespace ns_TESNPC_CopyMorphAndHeadDataFromNPC

// @f4 0x1405b3770
namespace ns_TESNPC_GetRootFaceNPC {
struct LinkedNode {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    LinkedNode* next;
};

LinkedNode* TESNPC_GetRootFaceNPC(LinkedNode* node)
{
    while (node->next != 0)
        node = node->next;
    return node;
}
}   // namespace ns_TESNPC_GetRootFaceNPC

// @f4 0x1405b37a0
namespace ns_TESNPC_GetRootFaceNPC_2 {
struct LinkedNode {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    LinkedNode* next;
};

LinkedNode* TESNPC_GetRootFaceNPC_2(LinkedNode* node)
{
    while (node->next != 0)
        node = node->next;
    return node;
}
}   // namespace ns_TESNPC_GetRootFaceNPC_2

// @f4 0x1405b37d0
namespace ns_TESNPC_ComputeSpectatorOverrideInteruptPackage {
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindSpectatorOverrideInteruptPackage(void* extraData, void* ref);
extern "C" void* TESNPC_ComputePackage(void* self, void* ref, void* extra);

extern "C" void* TESNPC_ComputeSpectatorOverrideInteruptPackage(void* self, void* ref)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ref) + 0x100));
    if (extra != nullptr) {
        void* result = ExtraAliasInstanceArray_FindSpectatorOverrideInteruptPackage(extra, ref);
        if (result != nullptr) {
            return result;
        }
    }
    return TESNPC_ComputePackage(self, ref, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x1c8));
}
}   // namespace ns_TESNPC_ComputeSpectatorOverrideInteruptPackage

// @f4 0x1405b3830
namespace ns_TESNPC_ComputeCorpseOverrideInteruptPackage {
uint64_t ExtraDataList_GetExtraAliasInstanceArray(uint64_t);
uint64_t ExtraAliasInstanceArray_FindCorpseOverrideInteruptPackage(uint64_t, uint64_t);
void TESNPC_ComputePackage(uint64_t, uint64_t, uint64_t);

void TESNPC_ComputeCorpseOverrideInteruptPackage(int64_t argument1,int64_t argument2)

{
  int64_t value1;

  value1 = ExtraDataList_GetExtraAliasInstanceArray((uint64_t)(*(uint64_t *)(argument2 + 0x100)));
  if ((value1 != 0) && (value1 = ExtraAliasInstanceArray_FindCorpseOverrideInteruptPackage((uint64_t)(value1),(uint64_t)(argument2)), value1 != 0)) {
    return;
  }
  TESNPC_ComputePackage((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(*(uint64_t *)(argument1 + 0x1d0)));
  return;
}
}   // namespace ns_TESNPC_ComputeCorpseOverrideInteruptPackage

// @f4 0x1405b3890
namespace ns_TESNPC_ComputeGuardWarnOverrideInteruptPackage {
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindGuardWarnOverrideInteruptPackage(void* extraData, void* ref);
extern "C" void TESNPC_ComputePackage(void* self, void* ref, void* arg);

struct Cls {
    uint8_t unk00[0x1d8];
    void* unk1d8;
};

extern "C" void TESNPC_ComputeGuardWarnOverrideInteruptPackage(Cls* self, void* ref)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ref) + 0x100));
    if (extra != nullptr) {
        if (ExtraAliasInstanceArray_FindGuardWarnOverrideInteruptPackage(extra, ref) != nullptr) {
            return;
        }
    }
    TESNPC_ComputePackage(self, ref, self->unk1d8);
}
}   // namespace ns_TESNPC_ComputeGuardWarnOverrideInteruptPackage

// @f4 0x1405b38f0
namespace ns_TESNPC_ComputeEnterCombatOverrideInteruptPackage {
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(void* extraData, void* obj);
extern "C" void TESNPC_ComputePackage(void* self, void* obj, void* arg);

struct Cls {
    uint8_t unk00[0x1e0];
    void* unk1e0;
};

struct Cls_arg {
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" void TESNPC_ComputeEnterCombatOverrideInteruptPackage(Cls* self, Cls_arg* obj)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(obj->unk100);
    if (extra != nullptr) {
        if (ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(extra, obj) != nullptr) {
            return;
        }
    }
    TESNPC_ComputePackage(self, obj, self->unk1e0);
}
}   // namespace ns_TESNPC_ComputeEnterCombatOverrideInteruptPackage

// @f4 0x1405b3950
namespace ns_TESNPC_ComputeFollowerCommandPackage {
struct Object;

void TESNPC_ComputePackage(Object* object, void* argument, void* member);

struct Object
{
    void TESNPC_ComputeFollowerCommandPackage(void* argument);

    uint8_t unk00[0x1E8];
    void* member; // 0x1E8
};

// Forwards with the member.
void Object::TESNPC_ComputeFollowerCommandPackage(void* argument)
{
    TESNPC_ComputePackage(this, argument, member);
}
}   // namespace ns_TESNPC_ComputeFollowerCommandPackage

// @f4 0x1405b3970
namespace ns_TESNPC_ComputePlayerOnElevatorOverridePackage {
struct Object;

void TESNPC_ComputePackage(Object* object, void* argument, void* member);

struct Object
{
    void TESNPC_ComputePlayerOnElevatorOverridePackage(void* argument);

    uint8_t unk00[0x1F0];
    void* member; // 0x1F0
};

// Forwards with the member.
void Object::TESNPC_ComputePlayerOnElevatorOverridePackage(void* argument)
{
    TESNPC_ComputePackage(this, argument, member);
}
}   // namespace ns_TESNPC_ComputePlayerOnElevatorOverridePackage

// @f4 0x1405b3a30
namespace ns_TESNPC_RemoveRelationship {
struct Target;

struct TargetList {
    Target** data;
    uint64_t capacity;
    uint32_t size;
};

struct Owner {
    uint8_t unk00[0x2f0];
    TargetList* list;
};

void BSTArray_BGSRelationship_BSTArrayHeapAllocator_Remove(TargetList* list, uint32_t index, uint32_t count);
void BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor(TargetList* list, int flags);

void TESNPC_RemoveRelationship(Owner* owner, Target* target)
{
    TargetList* list = owner->list;
    if (list) {
        uint32_t found = 0xFFFFFFFF;
        uint32_t size = list->size;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (list->data[i] == target)
                found = i;
        }
        if (found != 0xFFFFFFFF) {
            BSTArray_BGSRelationship_BSTArrayHeapAllocator_Remove(list, found, 1);
            if (owner->list->size == 0) {
                if (owner->list)
                    BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor(owner->list, 1);
                owner->list = 0;
            }
        }
    }
}
}   // namespace ns_TESNPC_RemoveRelationship

// @f4 0x1405b3ac0
namespace ns_TESNPC_HasAssociationType {
class BGSAssociationType;
class TESNPC;

class BGSRelationship {
public:
    // TESForm, not yet present in the shared headers.
    unsigned char formData[0x20];
    TESNPC* pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
    unsigned int uiPackedData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct FindAssociationType {
    BGSAssociationType* pSearchType;
    bool bFound;

    explicit FindAssociationType(BGSAssociationType* apType)
        : pSearchType(apType), bFound(false) {}

    BSContainer::ForEachResult operator()(const BGSRelationship* apRel) {
        if (apRel && apRel->pAssocType == pSearchType) {
            bFound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

template <class T>
class BSTArrayConstIterator {
protected:
    T* pCurrent;
public:
    explicit BSTArrayConstIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    T& operator*() const { return *this->pCurrent; }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::Continue)
                return result;
        }
        return BSContainer::Continue;
    }
};

class TESNPC {
public:
    unsigned char npcDataBeforeRelationships[0x2f0];
    BSTArray<BGSRelationship*>* pRelationshipA;
    bool HasAssociationType(BGSAssociationType* apType) const;
};

// src: PC_PDB_2019 0x1405b3ac0, character/TESNPC.cpp:5597-5609.
bool TESNPC::HasAssociationType(BGSAssociationType* apType) const
{
    if (pRelationshipA) {
        FindAssociationType visitor(apType);
        pRelationshipA->ForEach(visitor);
        return visitor.bFound;
    }
    return false;
}
}   // namespace ns_TESNPC_HasAssociationType

// @f4 0x1405b3b20
namespace ns_TESNPC_HasFamilyRelationship {
class BGSAssociationType {
public:
    unsigned char formAndLabelData[0x40];
    enum FLAGS { FAMILY = 1 };
    unsigned int uiFlags;

    bool QFamilyAssociation() const { return (uiFlags & FAMILY) != 0; }
};
class TESNPC;

class BGSRelationship {
public:
    // TESForm, not yet present in the shared headers.
    unsigned char formData[0x20];
    TESNPC* pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
    unsigned int uiPackedData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct FindFamilyType {

    bool bFound;

    FindFamilyType()
        : bFound(false) {}

    BSContainer::ForEachResult operator()(const BGSRelationship* apRel) {
        if (apRel && apRel->pAssocType && apRel->pAssocType->QFamilyAssociation()) {
            bFound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

template <class T>
class BSTArrayConstIterator {
protected:
    T* pCurrent;
public:
    explicit BSTArrayConstIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    T& operator*() const { return *this->pCurrent; }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::Continue)
                return result;
        }
        return BSContainer::Continue;
    }
};

class TESNPC {
public:
    unsigned char npcDataBeforeRelationships[0x2f0];
    BSTArray<BGSRelationship*>* pRelationshipA;
    bool HasFamilyRelationship() const;
};

// src: PC_PDB_2019 0x1405b3b20, character/TESNPC.cpp:5640-5652.
bool TESNPC::HasFamilyRelationship() const
{
    bool found = false;
    if (pRelationshipA) {
        FindFamilyType visitor;
        pRelationshipA->ForEach(visitor);
        found = visitor.bFound;
    }
    return found;
}
}   // namespace ns_TESNPC_HasFamilyRelationship

// @f4 0x1405b3b80
namespace ns_TESNPC_GetBestRelationship {
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL { RL_ENEMY };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

template <class T>
struct BSTArrayConstIterator {
    T const* pCurr;
};

template<class T, class A> class LocalBSTArray : public A, public BSTArrayBase {
public:
    T const* begin() const { if (!size) return 0; return static_cast<T const*>(data); }
    T const* end() const { if (!size) return 0; return static_cast<T const*>(data) + size; }
};

class TESNPC {
public:
    uint64_t unk000[0x2f0 / 8];
    LocalBSTArray<BGSRelationship*, BSTArrayHeapAllocator>* pRelationships;

    const BGSRelationship* GetBestRelationship() const;
};

// src: PC_PDB_2019 0x1405b3b80
const BGSRelationship* TESNPC::GetBestRelationship() const
{
    const BGSRelationship* result = 0;
    if (pRelationships) {
        const BGSRelationship* best = 0;
        int highest = -2147483647 - 1;
        int lowest = 2147483647;
        LocalBSTArray<BGSRelationship*, BSTArrayHeapAllocator> const& arr = *pRelationships; BSTArrayConstIterator<BGSRelationship*> it = { arr.begin() }; BGSRelationship* const* end = arr.end();
        for (; it.pCurr != end; ++it.pCurr) {
            const BGSRelationship* relationship = *it.pCurr;
            if (relationship) {
                int value = BGSRelationship::GetRelationshipValue(relationship->GetRelationshipLevel());
                if (value > highest) {
                    highest = value;
                    best = relationship;
                }
                if (value < lowest)
                    lowest = value;
            }
        }
        result = best;
    }
    return result;
}
}   // namespace ns_TESNPC_GetBestRelationship

// @f4 0x1405b3c40
namespace ns_TESNPC_GetWorstRelationship {
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL { RL_ENEMY };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

template <class T>
struct BSTArrayConstIterator {
    T const* pCurr;
};

template<class T, class A> class LocalBSTArray : public A, public BSTArrayBase {
public:
    T const* begin() const { if (!size) return 0; return static_cast<T const*>(data); }
    T const* end() const { if (!size) return 0; return static_cast<T const*>(data) + size; }
};

class TESNPC {
public:
    uint64_t unk000[0x2f0 / 8];
    LocalBSTArray<BGSRelationship*, BSTArrayHeapAllocator>* pRelationships;

    const BGSRelationship* GetWorstRelationship() const;
};

// src: PC_PDB_2019 0x1405b3c40
const BGSRelationship* TESNPC::GetWorstRelationship() const
{
    const BGSRelationship* result = 0;
    if (pRelationships) {
        const BGSRelationship* worst = 0;
        int highest = -2147483647 - 1;
        int lowest = 2147483647;
        LocalBSTArray<BGSRelationship*, BSTArrayHeapAllocator> const& arr = *pRelationships; BSTArrayConstIterator<BGSRelationship*> it = { arr.begin() }; BGSRelationship* const* end = arr.end();
        for (; it.pCurr != end; ++it.pCurr) {
            const BGSRelationship* relationship = *it.pCurr;
            if (relationship) {
                int value = BGSRelationship::GetRelationshipValue(relationship->GetRelationshipLevel());
                if (value > highest)
                    highest = value;
                if (value < lowest) {
                    lowest = value;
                    worst = relationship;
                }
            }
        }
        result = worst;
    }
    return result;
}
}   // namespace ns_TESNPC_GetWorstRelationship

// @f4 0x1405b3d00
namespace ns_TESNPC_MakeFriendIntoEnemyofPlayer {
struct Actor;
struct ActorBase;

// The other side of a relationship.
struct RelationshipOwner {
    void BGSRelationship_SetRelationshipLevel_TESNPC(ActorBase* other, uint32_t level);
};

// A relationship between two characters.
struct Relationship {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RelationshipOwner* owner;
};

int32_t BGSRelationship_GetRelationshipLevel(Relationship* relationship);
ActorBase* Actor_GetNPC(Actor* actor);

// The player.
extern Actor* pPlayer_2;

struct RelationshipArray : BSTArrayHeapAllocator, BSTArrayBase {
    Relationship** begin()
    {
        Relationship** result = 0;
        if (size) {
            result = static_cast<Relationship**>(data);
        }
        return result;
    }
    Relationship** end()
    {
        Relationship** result = 0;
        if (size) {
            result = static_cast<Relationship**>(data) + size;
        }
        return result;
    }
};

struct Character {
    void TESNPC_MakeFriendIntoEnemyofPlayer();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    RelationshipArray* relationships;
};

// Sets every relationship of level 3 or lower to level 6 toward the player.
void Character::TESNPC_MakeFriendIntoEnemyofPlayer()
{
    RelationshipArray* list = relationships;
    if (list) {
        Relationship** it = list->begin();
        Relationship** last = list->end();
        for (; it != last; ++it) {
            Relationship* relationship = *it;
            if (relationship && BGSRelationship_GetRelationshipLevel(relationship) <= 3) {
                RelationshipOwner* owner = relationship->owner;
                owner->BGSRelationship_SetRelationshipLevel_TESNPC(Actor_GetNPC(pPlayer_2), 6);
            }
        }
    }
}
}   // namespace ns_TESNPC_MakeFriendIntoEnemyofPlayer

// @f4 0x1405b3da0
namespace ns_TESNPC_ProcessEvent {
class BSFixedString {
public:
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

namespace InterfaceStrings {
const BSFixedString& QContainerMenu();
}

enum BSEventNotifyControl {
    kContinue = 0
};

class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

template <typename T>
class BSTEventSource;

template <typename T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* a_source) = 0;
};

template <typename T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

class BGSSoundDescriptorForm;
class NiAVObject;

namespace BGSAudio {
void PlayOneShot(const BGSSoundDescriptorForm* apSound, uint32_t auiFlags, const NiPoint3* apPosition, NiAVObject* apObject);
}

class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> menuOpenCloseEventSource;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class PlayerPosHolder {
public:
    uint8_t pad00[0xD0];
    NiPoint3 pos;
};

extern PlayerPosHolder* pPlayer_2;

class TESRace {
public:
    uint8_t pad00[0x3D0];
    BGSSoundDescriptorForm* pCloseLootSound;
};

class TESActorBase {
public:
    virtual ~TESActorBase();
    uint8_t pad08[0x1A8];
};

class TESRaceForm {
public:
    virtual ~TESRaceForm();
    TESRace* pFormRace;
};

class BGSOverridePackCollection {
public:
    virtual ~BGSOverridePackCollection();
    uint8_t pad08[0x30];
};

class BGSForcedLocRefType {
public:
    virtual ~BGSForcedLocRefType();
    uint8_t pad08[0x08];
};

class BGSNativeTerminalForm {
public:
    virtual ~BGSNativeTerminalForm();
    uint8_t pad08[0x08];
};

class TESNPC
    : public TESActorBase
    , public TESRaceForm
    , public BGSOverridePackCollection
    , public BGSForcedLocRefType
    , public BGSNativeTerminalForm
    , public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* __formal);
};

// src: PC_PDB_2019 0x1405b3da0
BSEventNotifyControl TESNPC::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* __formal) {
    (void)__formal;
    if (arEvent.MenuName == InterfaceStrings::QContainerMenu() && !arEvent.bOpening) {
        if (pFormRace && pFormRace->pCloseLootSound) {
            BGSAudio::PlayOneShot(pFormRace->pCloseLootSound, 0, &pPlayer_2->pos, nullptr);
        }
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuOpenCloseEventSource.UnregisterSink(this);
    }
    return kContinue;
}
}   // namespace ns_TESNPC_ProcessEvent

// @f4 0x1405b3e30
namespace ns_TESNPC_StoreUniqueActor {
extern unsigned char UniqueActorMap_at_8[];
extern unsigned char UniqueActorMap_pTable[];
extern unsigned char UniqueActorLock[];
__int64 TESObjectREFR_GetOriginalObjectReference();
__declspec(noalias) __int64 BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(__int64, __int64, int, void* __restrict, void* __restrict, void* __restrict);
void BSTScatterTableBase_Rehash_TESNPC_Actor(__int64);
__declspec(noalias) void BSCRC32_GenerateCRC_uint64(void* __restrict, __int64, int);
void BSReadWriteLock_LockForWrite(__int64);
void BSReadWriteLock_UnlockWrite(__int64);

void TESNPC_StoreUniqueActor(__int64 a0)
{
    __int64 v1006;
    __int64 v1015;
    __int64 v1016;
    __int64 v_lh2;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    unsigned int v1046;
    int v_lh1;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1057;
    __int64 v1066;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    unsigned int v1085;
    unsigned char v1090;
    __int64 v1099;
    __int64 v_lh3;
    v1006 = (__int64)TESObjectREFR_GetOriginalObjectReference();
    v1015 = (__int64)((__int64)UniqueActorLock);
    v1016 = (__int64)(v1006);
    v_lh2 = (__int64)(v1006);
    BSReadWriteLock_LockForWrite((__int64)(v1015));
    v1030 = (__int64)((__int64)&v_lh1);
    v1031 = (unsigned int)((unsigned int)0);
    v1032 = (__int64)(v1016);
    BSCRC32_GenerateCRC_uint64((void*)((__int64)(v1030)), (__int64)(v1032), (int)((int)(v1031)));
    v1046 = (unsigned int)(v_lh1);
    v1047 = (__int64)((__int64)(*(__int64*)UniqueActorMap_pTable));
    v1048 = (__int64)((__int64)&v_lh3);
    v1049 = (__int64)((__int64)&v_lh2);
    v1050 = (__int64)((__int64)UniqueActorMap_at_8);
    v1051 = (__int64)((__int64)&a0);
    v1052 = (unsigned int)(v1046);
    v1057 = (__int64)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC((__int64)(v1050), (__int64)(v1047), (int)((int)(v1052)), (void*)((__int64)(v1049)), (void*)((__int64)(v1051)), (void*)((__int64)(v1048)));
    if ((unsigned char)(v1057) == (unsigned char)0) {
        do {
            v1066 = (__int64)((__int64)UniqueActorMap_at_8);
            BSTScatterTableBase_Rehash_TESNPC_Actor((__int64)(v1066));
            v1080 = (__int64)((__int64)(*(__int64*)UniqueActorMap_pTable));
            v1081 = (__int64)((__int64)&v_lh3);
            v1082 = (__int64)((__int64)&a0);
            v1083 = (__int64)((__int64)&v_lh2);
            v1084 = (__int64)((__int64)UniqueActorMap_at_8);
            v1085 = (unsigned int)(v1046);
            v1090 = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC((__int64)(v1084), (__int64)(v1080), (int)((int)(v1085)), (void*)((__int64)(v1083)), (void*)((__int64)(v1082)), (void*)((__int64)(v1081)));
        } while (v1090 == (unsigned char)0);
    }
    v1099 = (__int64)((__int64)UniqueActorLock);
    BSReadWriteLock_UnlockWrite((__int64)(v1099));
    return;
}
}   // namespace ns_TESNPC_StoreUniqueActor

// @f4 0x1405b40b0
namespace ns_TESNPC_GetShortName {
uint64_t BGSLocalizedString_QString(uint64_t);
class DispatchInterface_2e {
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

uint64_t TESNPC_GetShortName(uint64_t arg1)
{
    const uint64_t callResult1 = BGSLocalizedString_QString((arg1 + 0x298));
    if (callResult1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x120);
        return reinterpret_cast<DispatchInterface_2e*>(arg1 + 0x120)->Invoke();
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1);
    if (value2 != 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface_2e*>(arg1 + 0x120)->Invoke();
}
}   // namespace ns_TESNPC_GetShortName

// @f4 0x1405b40f0
namespace ns_TESNPC_AddMorphPreset {
extern unsigned char BSTScatterTableKernel_deadbeef_uint_float[];
__int64 operator_new(int);
void BSTScatterTableBase_ForEachImpl_lambda_515a81c7(__int64, __int64);
unsigned char BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_uint_float(__int64);
__int64 TESRace_GetOwnerMorphGroupForPreset(__int64, int);
__int64 TESRace_GetMorphPreset(__int64);
void BSCRC32_GenerateCRC_2(__int64, int, int);

unsigned char TESNPC_AddMorphPreset(__int64 a0, int a1, float a2)
{
    struct { __int64 q[5]; } lframe;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned char v_lh0;
    __int64 v1011;
    __int64 v1020;
    unsigned int v1021;
    __int64 v1026;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1053;
    unsigned int v1054;
    __int64 v1059;
    __int64 v1068;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    unsigned int v1072;
    unsigned int v1073;
    __int64 v1074;
    unsigned int v1088;
    __int64 v1089;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    __int64 v1094;
    unsigned char v1099;
    __int64 v1108;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    __int64 v1125;
    unsigned int v1126;
    __int64 v1127;
    unsigned char v1132;
    unsigned int v1141;
    __int64 v_lh3;
    a2 = (float)((float)(a2));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 440));
    v1006 = (unsigned int)((unsigned int)(a1));
    v_lh0 = (unsigned char)((unsigned char)0);
    if (v1005 != (__int64)0) {
        v1011 = (__int64)TESRace_GetMorphPreset((__int64)(v1005));
        if (v1011 != (__int64)0) {
            v1020 = (__int64)(*(__int64*)((char*)(v1004) + 440));
            v1021 = (unsigned int)(v1006);
            v1026 = (__int64)TESRace_GetOwnerMorphGroupForPreset((__int64)(v1020), (int)((int)(v1021)));
            v1035 = (__int64)(*(__int64*)((char*)(v1004) + 760));
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1026);
            if (v1035 != (__int64)0) {
                v1036 = (__int64)((__int64)&lframe + (__int64)8);
                v1037 = (__int64)((__int64)&lframe + (__int64)16);
                v1038 = (__int64)(v1035 + (__int64)8);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1036);
                v1039 = (__int64)((__int64)&v_lh0);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1004);
                *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1039);
                BSTScatterTableBase_ForEachImpl_lambda_515a81c7((__int64)(v1038), (__int64)(v1037));
            }
            v1053 = (unsigned int)(v_lh0);
            if ((unsigned char)(v1053) == (unsigned char)0) {
                return (unsigned char)(v1053 & 0xff);
            }
            if ((__int64)*(__int64*)((char*)(v1004) + 760) == (__int64)0) {
                v1054 = (unsigned int)((int)48);
                v1059 = (__int64)operator_new((int)((int)(v1054)));
                v1068 = (unsigned int)((unsigned int)0);
                if (v1059 != (__int64)0) {
                    v1069 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_uint_float);
                    *(__int64*)((char*)(v1059) + 12) = (__int64)(v1068);
                    *(int*)((char*)(v1059) + 20) = (int)((unsigned int)(v1068));
                    *(__int64*)((char*)(v1059) + 24) = (__int64)(v1069);
                    *(__int64*)((char*)(v1059) + 40) = (__int64)(v1068);
                } else {
                    v1059 = (__int64)(v1068);
                }
                *(__int64*)((char*)(v1004) + 760) = (__int64)(v1059);
            }
            v1070 = (__int64)(*(__int64*)((char*)(v1004) + 760));
            v1071 = (__int64)((__int64)&lframe);
            v1072 = (unsigned int)((unsigned int)0);
            v1073 = (unsigned int)(v1006);
            v1074 = (__int64)(v1070 + (__int64)8);
            BSCRC32_GenerateCRC_2((__int64)(v1071), (int)((int)(v1073)), (int)((int)(v1072)));
            v1088 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            v1089 = (__int64)(*(__int64*)((char*)(v1074) + 32));
            v1090 = (__int64)((__int64)&v_lh3);
            v1091 = (__int64)((__int64)&a1);
            v1092 = (unsigned int)(v1088);
            v1093 = (__int64)((__int64)&a2);
            v1094 = (__int64)(v1074);
            v1099 = (unsigned char)BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor((__int64)(v1094), (__int64)(v1089), (int)((int)(v1092)), (__int64)(v1091), (__int64)(v1093), (__int64)(v1090));
            if (v1099 == (unsigned char)0) {
                do {
                    v1108 = (__int64)(v1074);
                    BSTScatterTableBase_Rehash_uint_float((__int64)(v1108));
                    v1122 = (__int64)(*(__int64*)((char*)(v1074) + 32));
                    v1123 = (__int64)((__int64)&v_lh3);
                    v1124 = (__int64)((__int64)&a2);
                    v1125 = (__int64)((__int64)&a1);
                    v1126 = (unsigned int)(v1088);
                    v1127 = (__int64)(v1074);
                    v1132 = (unsigned char)BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor((__int64)(v1127), (__int64)(v1122), (int)((int)(v1126)), (__int64)(v1125), (__int64)(v1124), (__int64)(v1123));
                } while (v1132 == (unsigned char)0);
            }
        }
        v1141 = (unsigned int)(v_lh0);
        return (unsigned char)(v1141);
    }
    v1053 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1053);
}
}   // namespace ns_TESNPC_AddMorphPreset

// @f4 0x1405b4270
namespace ns_TESNPC_GetMorphPreset {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

enum SEX {
    SEX_MALE,
    SEX_FEMALE
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        iterator(const iterator& o) : item(o.item) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }
        T* operator->() const { return item; }
        operator T*() const { return item; }

        T* item;
    };

    T* begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
    bool IsEmpty() const { return size == 0; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class BGSCharacterMorph {
public:
    struct Preset {
        uint64_t Name;
        uint64_t cMorph;
        void* pTextureSet;
        uint8_t cFlags;
        unsigned int uiID;

        unsigned int GetID() const { return uiID; }
    };
    struct Group {
        uint64_t Name;
        BSTArray<Preset, BSTArrayHeapAllocator> Presets;
    };
};

class TESRace {
public:
    BGSCharacterMorph::Group* GetMorphGroup(SEX aeSex, const BSFixedString& arcGroupName, bool abCreate);
};

class TESActorBase {
public:
    SEX GetSex() const;
};

class TESNPC : public TESActorBase {
public:

    BGSCharacterMorph::Preset* GetMorphPreset(const BSFixedString& arcGroupName, bool abUseDefaultIfNone) const;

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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    TESRace* pFormRace;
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
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pMorphMap;
};

// src: PC_PDB_2019 0x1405b4270
BGSCharacterMorph::Preset* TESNPC::GetMorphPreset(const BSFixedString& arcGroupName, bool abUseDefaultIfNone) const
{
    BGSCharacterMorph::Preset* ppreset = 0;
    TESRace* prace = pFormRace;
    if (prace) {
        BGSCharacterMorph::Group* pgroup = prace->GetMorphGroup(GetSex(), arcGroupName, false);
        if (pgroup) {
            if (pMorphMap) {
                BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::iterator iter = pgroup->Presets.begin();
                BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::iterator iterEnd = pgroup->Presets.end();
                for (; iter != iterEnd; ++iter) {
                    float fvalue;
                    if (pMorphMap->GetAt(iter->GetID(), fvalue) && fvalue > 0.0f) {
                        ppreset = &*iter;
                        break;
                    }
                }
            }
            if (abUseDefaultIfNone && !ppreset && !pgroup->Presets.IsEmpty())
                ppreset = &pgroup->Presets[0];
        }
    }
    return ppreset;
}
}   // namespace ns_TESNPC_GetMorphPreset

// @f4 0x1405b43e0
namespace ns_TESNPC_ResetMorphSliderValues {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableBase_dtor_uint_float(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void TESNPC_ResetMorphSliderValues(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[95]);
    if (ptr != nullptr) {
        BSTScatterTableBase_dtor_uint_float(ptr + 8);
        HeapFree(ptr);
        self[95] = nullptr;
        return;
    }
    self[95] = nullptr;
}
}   // namespace ns_TESNPC_ResetMorphSliderValues

// @f4 0x1405b4470
namespace ns_TESNPC_GetMorphSliderValue {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Bucket
{
    uint32_t key;
    float value;
    Bucket* next;
};

struct Table
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t mask;
    uint64_t unk10;
    Bucket* end;
    uint64_t unk20;
    Bucket* buckets;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    Table* table;
};

float TESNPC_GetMorphSliderValue(Object* object, uint32_t key)
{
    Table* table = object->table;
    if (table == nullptr)
        return 0.0f;

    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Bucket* buckets = table->buckets;
    if (buckets == nullptr)
        return 0.0f;

    Bucket* found = nullptr;
    Bucket* bucket = &buckets[hash & (table->mask - 1)];
    if (bucket != nullptr && bucket->next != nullptr)
    {
        do
        {
            if (bucket->key == key)
            {
                found = bucket;
                break;
            }
            bucket = bucket->next;
        } while (bucket != nullptr && bucket != table->end);
    }

    uintptr_t foundBits = (uintptr_t)found;
    if (foundBits != 0)
        return reinterpret_cast<Bucket*>(foundBits)->value;
    return 0.0f;
}
}   // namespace ns_TESNPC_GetMorphSliderValue

// @f4 0x1405b4790
namespace ns_TESNPC_GetFacialBoneRegionTransform {
extern unsigned char NiPoint3_ZERO[];
extern unsigned char NiPoint3_ZERO_y[];
extern unsigned char NiPoint3_ZERO_z[];
__declspec(noalias) void BGSCharacterMorph_Transform_operator_assign(__int64, __int64);
unsigned char BSTScatterTableBase_GetAtImpl_Transform(__int64, __int64);
__int64 TESRace_GetFacialBoneRegion_uint(__int64, int);

void TESNPC_GetFacialBoneRegionTransform(__int64 a0, int a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned char v1014;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1029;
    __int64 v1038;
    __int64 v1039;
    float v1043;
    float v1044;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1050;
    float v1051;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 736));
    v1006 = (__int64)((__int64)(a2));
    v1007 = (unsigned int)((unsigned int)(a1));
    if (v1005 != (__int64)0) {
        v1008 = (__int64)((__int64)&a1);
        v1009 = (__int64)(v1005 + (__int64)8);
        v1014 = (unsigned char)BSTScatterTableBase_GetAtImpl_Transform((__int64)(v1009), (__int64)(v1008));
        if (v1014 != (unsigned char)0) goto LocalL;
    }
    v1023 = (__int64)(*(__int64*)((char*)(v1004) + 440));
    if (v1023 != (__int64)0) {
        v1024 = (unsigned int)(v1007);
        v1029 = (__int64)TESRace_GetFacialBoneRegion_uint((__int64)(v1023), (int)((int)(v1024)));
        if (v1029 != (__int64)0) {
            v1038 = (__int64)(v1029);
            v1039 = (__int64)(v1006);
            BGSCharacterMorph_Transform_operator_assign((__int64)(v1039), (__int64)(v1038));
            return;
        }
    }
    v1043 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006)) = (float)(v1043);
    v1044 = (float)((float)(*(float*)NiPoint3_ZERO_y));
    *(float*)((char*)(v1006) + 4) = (float)(v1044);
    v1045 = (float)((float)(*(float*)NiPoint3_ZERO_z));
    *(float*)((char*)(v1006) + 8) = (float)(v1045);
    v1046 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006) + 12) = (float)(v1046);
    v1047 = (float)((float)(*(float*)NiPoint3_ZERO_y));
    *(float*)((char*)(v1006) + 16) = (float)(v1047);
    v1048 = (float)((float)(*(float*)NiPoint3_ZERO_z));
    *(float*)((char*)(v1006) + 20) = (float)(v1048);
    v1049 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006) + 24) = (float)(v1049);
    v1050 = (float)((float)(*(float*)NiPoint3_ZERO_y));
    *(float*)((char*)(v1006) + 28) = (float)(v1050);
    v1051 = (float)((float)(*(float*)NiPoint3_ZERO_z));
    *(float*)((char*)(v1006) + 32) = (float)(v1051);
    LocalL:;
    return;
}
}   // namespace ns_TESNPC_GetFacialBoneRegionTransform

// @f4 0x1405b4890
namespace ns_TESNPC_SetFacialBoneRegionTransform {
namespace BGSCharacterMorph {
    // src: PC_PDB_2019 0x1405b4890
    struct Transform {
        NiPoint3 kPosition;
        NiPoint3 kRotation;
        NiPoint3 kScale;

        bool operator==(const Transform& other) const;
    };

    // src: PC_PDB_2019 0x140604930
    class FacialBoneRegion {
    public:
        Transform defaultTransform; // src: reasoned from the comparison with the race default
    };
}

// src: PC_PDB_2019 0x140604930
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int regionID) const;
};

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    friend class TESNPC;
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x1405c9bc0
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

typedef BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage>
    FacialBoneRegionEntry;
extern FacialBoneRegionEntry BSTScatterTableKernel_deadbeef_Transform;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Entry Entry;

    BSTScatterTableBase()
        : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_Transform), entries(0)
    {
    }

    unsigned int Size() const { return capacity - freeCount; }

    __forceinline void SetAtImpl(const typename Traits::KeyType& key, const typename Traits::ValueType& value, typename Traits::KeyType hashKey)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = Traits::Hash::Hash(hashKey);
        while (!this->SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    std::aligned_storage<8, 8>::type allocatorStorage;
    Entry* entries;

protected:
    ~BSTScatterTableBase();

private:
    friend class TESNPC;
    void Rehash();
};

// src: PC_PDB_2019 0x1405b4890
template <class Key, class Value>
class BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>>, 8>> {
};

template <class Key, class Value, class ScatterTable = BSTDefaultScatterTable<Key, Value>>
class BSTHashMap {
public:
    bool Empty() const { return table.Size() == 0; }

    std::aligned_storage<8, 8>::type mapStorage;
    ScatterTable table;
};

// src: PC_PDB_2019 0x1405b4890
class TESNPC {
public:
    void SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform);

private:
    std::aligned_storage<432, 8>::type actorBaseStorage;
    const void* raceFormVtable;
    TESRace* pRace; // src: PC_PDB_2019 0x140164ce0
    std::aligned_storage<56, 8>::type overridePackCollectionStorage;
    std::aligned_storage<16, 8>::type forcedLocRefTypeStorage;
    std::aligned_storage<16, 8>::type nativeTerminalFormStorage;
    std::aligned_storage<8, 8>::type menuOpenCloseEventSinkStorage;
    std::aligned_storage<24, 8>::type attachParentsStorage;
    std::aligned_storage<8, 8>::type npcDataStorage;
    class TESClass* pCl;
    struct HeadRelatedData* pHeadRelatedData;
    class BGSListForm* pGiftFilter;
    class TESCombatStyle* pCombatStyle;
    unsigned int iFileOffset;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
    union {
        TESNPC* pSoundCreature;
        struct CreatureSounds* pCreatureSounds;
    };
    const char* ShortName;
    class TESObjectARMO* pFarSkin;
    class TESFurniture* pPowerArmorFurn;
    class BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    class BGSListForm* pDefaultPackList;
    class TESFaction* pCrimeFaction;
    class BGSHeadPart** pHeadPartsA;
    class MorphRegionSliderArray* pMorphRegionSliderValuesA;
    typedef BSTHashMap<unsigned int, BGSCharacterMorph::Transform> FacialBoneRegionMap;
    FacialBoneRegionMap* pFacialBoneRegionSliderValues;
};

// src: PC_PDB_2019 0x1405b4890
void TESNPC::SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform)
{
    const unsigned int regionID = auiRegionID;
    if (!pRace)
        return;
    BGSCharacterMorph::FacialBoneRegion* region = pRace->GetFacialBoneRegion(regionID);
    if (!region)
        return;

    typedef BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Transform> Table;
    typedef BSTScatterTableDefaultHashPolicy<unsigned int> HashPolicy;
    typedef Table::Entry Entry;
    if (arTransform == region->defaultTransform) {
        FacialBoneRegionMap* overrides = pFacialBoneRegionSliderValues;
        if (!overrides)
            return;

        Table& table = overrides->table;
        const unsigned int hash = HashPolicy::Hash(regionID);
        Entry* entries = table.entries;
        if (entries) {
            Entry* entry = &entries[(table.capacity - 1) & hash];
            if (entry->next) {
                Entry* previous = 0;
                do {
                    if (entry->key == regionID) {
                        Entry* next = entry->next;
                        Entry* sentinel = table.sentinel;
                        if (next == sentinel) {
                            if (previous)
                                previous->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++table.freeCount;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
            }
        }

        if (pFacialBoneRegionSliderValues->Empty()) {
            overrides = pFacialBoneRegionSliderValues;
            if (overrides) {
                overrides->~FacialBoneRegionMap();
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(overrides, false);
            }
            pFacialBoneRegionSliderValues = 0;
        }
        return;
    }

    if (!pFacialBoneRegionSliderValues) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(sizeof(FacialBoneRegionMap), 0, false);
        pFacialBoneRegionSliderValues = memory ? new (memory) FacialBoneRegionMap : 0;
    }

    Table& table = pFacialBoneRegionSliderValues->table;
    table.SetAtImpl(auiRegionID, arTransform, regionID);
}
}   // namespace ns_TESNPC_SetFacialBoneRegionTransform

// @f4 0x1405b4ad0
namespace ns_TESNPC_CalcFacialBoneTransform {
struct Pt3 {
    float x, y, z;
    Pt3() {}
    Pt3(const Pt3& o) : x(o.x), y(o.y), z(o.z) {}
    Pt3& operator=(const Pt3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

extern Pt3 NiPoint3_ZERO;

struct MorphXform {
    Pt3 pos;
    Pt3 rot;
    Pt3 scale;

    MorphXform() : pos(NiPoint3_ZERO), rot(NiPoint3_ZERO), scale(NiPoint3_ZERO) {}
};

struct MorphMap {
    uint64_t unk00;
    uint8_t mapData[8]; // +0x08
};

struct NPC {
    uint8_t pad000[0x1B8];
    void* race;                  // +0x1B8
    uint8_t pad1C0[0x120];
    MorphMap* morphs;  // +0x2E0

    void CalcFacialBoneTransform(MorphXform& outXform, const void* boneName) const;
};

struct Capture {
    void** race;
    MorphXform* localXform;
    const void* boneName;
    float* weight;
    int32_t* count;
    MorphXform* outXform;
};

float TESNPC_GetFacialBoneMorphIntensity(const NPC* npc);
void BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf(void* map, Capture* cap);

void NPC::CalcFacialBoneTransform(MorphXform& outXform, const void* boneName) const
{
    int32_t count = 0;
    MorphXform localXform;
    outXform.pos = NiPoint3_ZERO;
    outXform.rot = NiPoint3_ZERO;
    outXform.scale = NiPoint3_ZERO;

    void* r = race;
    if (r && morphs) {
        float w = TESNPC_GetFacialBoneMorphIntensity(this);
        Capture cap;
        cap.race = &r;
        cap.localXform = &localXform;
        cap.boneName = boneName;
        cap.weight = &w;
        cap.count = &count;
        cap.outXform = &outXform;
        BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf(&morphs->mapData, &cap);
    }
}
}   // namespace ns_TESNPC_CalcFacialBoneTransform

// @f4 0x1405b4da0
namespace ns_TESNPC_GetFacialBoneMorphIntensity {
// src: RTTI (class key)
class TESNPC;


// The value returned when the table has no entry.  src: reasoned (a constant the game keeps in its data)
extern const float real_3f800000;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the facial-bone-morph-intensity hash table.  src: reasoned (key, value, next: 24 bytes)
struct FacialBoneMorphIntensityEntry {
    const TESNPC* key;
    float value;
    FacialBoneMorphIntensityEntry* next;
};

// A hash table from n p c to facial bone morph intensity.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct FacialBoneMorphIntensityMap {
    FacialBoneMorphIntensityEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        FacialBoneMorphIntensityEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FacialBoneMorphIntensityEntry* sentinel;
    uint64_t pad20;
    FacialBoneMorphIntensityEntry* entries;
};

// The facial bone morph intensity of each n p c.  src: reasoned (read by GetFacialBoneMorphIntensity)
extern FacialBoneMorphIntensityMap FacialBoneMorphIntensityMap_2;

// src: RTTI
class TESNPC {
public:
    float GetFacialBoneMorphIntensity() const;
};

// How strongly the facial bone morphs of this actor base apply, or the default.  src: modding community (Buffout 4 PDB)
float TESNPC::GetFacialBoneMorphIntensity() const
{
    float result = real_3f800000;
    FacialBoneMorphIntensityEntry* entry = FacialBoneMorphIntensityMap_2.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESNPC_GetFacialBoneMorphIntensity

// @f4 0x1405b4e40
namespace ns_TESNPC_ResetFacialBoneValues {
struct Entry { uint32_t field00; uint32_t key; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; void* object; };
struct Table { void* field00; uint32_t field08; uint32_t count; uint32_t size; uint32_t occupied; void* field18; void* field20; Entry* entries; };
struct Owner {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0A0;
    void* field0A8;
    void* field0B0;
    void* field0B8;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* field0D8;
    void* field0E0;
    void* field0E8;
    void* field0F0;
    void* field0F8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1A0;
    void* field1A8;
    void* field1B0;
    void* field1B8;
    void* field1C0;
    void* field1C8;
    void* field1D0;
    void* field1D8;
    void* field1E0;
    void* field1E8;
    void* field1F0;
    void* field1F8;
    void* field200;
    void* field208;
    void* field210;
    void* field218;
    void* field220;
    void* field228;
    void* field230;
    void* field238;
    void* field240;
    void* field248;
    void* field250;
    void* field258;
    void* field260;
    void* field268;
    void* field270;
    void* field278;
    void* field280;
    void* field288;
    void* field290;
    void* field298;
    void* field2A0;
    void* field2A8;
    void* field2B0;
    void* field2B8;
    void* field2C0;
    void* field2C8;
    void* field2D0;
    void* field2D8;
    Table* table;
};
void BSTScatterTableKernel_NoOpFunctor_Transform(Entry*, uint32_t*);
void TESNPC_ResetFacialBoneValues(Owner* owner)
{
    Table* table = owner->table;
    if (table) {
        Entry* entry = table->entries;
        if (entry) {
            uint32_t count = table->count;
            while (count) {
                --count;
                if (entry->object) {
                    BSTScatterTableKernel_NoOpFunctor_Transform(entry, &entry->key);
                    entry->object = 0;
                }
                ++entry;
            }
        } else {
            table->count = 0;
        }
        table->size = table->count;
        table->occupied = table->count;
    }
}
}   // namespace ns_TESNPC_ResetFacialBoneValues

// @f4 0x1405b4ec0
namespace ns_TESNPC_SetDefaultOutfit {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0x2a8];
	unsigned __int64 u2b0;
};

void TESNPC_SetDefaultOutfit(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u2b0 = auiArg1;
	apThis->V13(0x1000);
}
}   // namespace ns_TESNPC_SetDefaultOutfit

// @f4 0x1405b4ee0
namespace ns_TESNPC_SetSleepOutfit {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0x2b0];
	unsigned __int64 u2b8;
};

void TESNPC_SetSleepOutfit(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u2b8 = auiArg1;
	apThis->V13(0x2000);
}
}   // namespace ns_TESNPC_SetSleepOutfit

// @f4 0x1405b4f00
namespace ns_TESNPC_GetDefaultPackList {
// src: reasoned name
struct Defaults {
    char unknown000[0xf0];
    void* value;
};

Defaults* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

// src: reasoned name
struct Object {
    char unknown000[0x2c0];
    void* value;

    void* TESNPC_GetDefaultPackList() const;
};

// The object's own value, or the default one.
void* Object::TESNPC_GetDefaultPackList() const
{
    void* result = value;
    if (!result)
        result = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
    return result;
}
}   // namespace ns_TESNPC_GetDefaultPackList

// @f4 0x1405b4f30
namespace ns_TESNPC_SetClass {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0x238];
	unsigned __int64 u240;
};

void TESNPC_SetClass(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u240 = auiArg1;
	apThis->V13(0x400);
}
}   // namespace ns_TESNPC_SetClass

// @f4 0x1405b4f50
namespace ns_TESNPC_GetSkin {
struct TESNPC_GetSkin_Target
{
    uint8_t unk00[0x150];
    void* ptr_150;
    uint8_t unk158[0x60];
    void* ptr_1b8;
};

extern "C" void* TESNPC_GetSkin(TESNPC_GetSkin_Target* self)
{
    void* rax_val = self->ptr_150;
    if (rax_val == nullptr)
    {
        void* rcx_val = self->ptr_1b8;
        if (rcx_val != nullptr)
        {
            struct TESNPC_GetSkin_SubTarget
            {
                uint8_t unk00[0x60];
                void* ptr_60;
            };
            TESNPC_GetSkin_SubTarget* sub_target = (TESNPC_GetSkin_SubTarget*)rcx_val;
            rax_val = sub_target->ptr_60;
        }
    }
    return rax_val;
}
}   // namespace ns_TESNPC_GetSkin

// @f4 0x1405b4f80
namespace ns_TESNPC_GetSexFaceOffset {
// -2.0 for an NPC whose sex is 0, 2.0 otherwise.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: the f4decomp symbol map (TESNPC::GetSex returns the enum SEX)
enum SEX
{
};

// src: RTTI (TESNPC)
class TESNPC
{
public:
    virtual ~TESNPC();

    SEX GetSex();   // src: the f4decomp symbol map
    float GetSexFaceOffset();
};

float TESNPC::GetSexFaceOffset()
{
    if (GetSex() == 0)
        return -2.0f;
    return 2.0f;
}
}   // namespace ns_TESNPC_GetSexFaceOffset

// @f4 0x1405b4fb0
namespace ns_TESNPC_GetHeadPart {
extern uint64_t pPlayer_2;
uint32_t TESActorBase_GetSex(void);
uint64_t TESRace_GetDefaultHeadPart(int64_t a1, int a2, int a3);

uint64_t TESNPC_GetHeadPart(int64_t a1, int a2)
{
    uint64_t u1;
    uint64_t u2;
    uint32_t u3;
    uint64_t u4;
    uint32_t u5;

    u4 = 0;
    u5 = 0;
    do {
        if (u5 >= (uint32_t)*(uint8_t*)(a1 + 0x2e8)) break;
        u1 = *(uint64_t*)(*(int64_t*)(a1 + 0x2d0) + (uint64_t)u5 * 8);
        if (*(int*)(u1 + 0x74) == a2) {
            u4 = u1;
        }
        u5 = u5 + 1;
    } while (u4 == 0);
    if ((*(int64_t*)(a1 + 0x268) != 0) && (a1 != *(int64_t*)(pPlayer_2 + 0xe0))) {
        u2 = *(uint64_t*)(a1 + 0x1b8);
        u3 = TESActorBase_GetSex();
        return TESRace_GetDefaultHeadPart(u2, u3, a2);
    }
    return u4;
}
}   // namespace ns_TESNPC_GetHeadPart

// @f4 0x1405b5040
namespace ns_TESNPC_GetHairColor {
// src: PC_PDB_2019 0x1405b5040 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, bases, layouts)

class BGSColorForm;
class TESRace;

// src: PDB 1.10.155
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

// src: PDB 1.10.155 (GetSex); a private stand-in until include/ has it
class TESActorBase
{
public:
    virtual ~TESActorBase();

    SEX GetSex() const;

private:
    uint8_t unknown008[0x1A8];
};

// src: PDB 1.10.155 (member, GetRace)
class TESRaceForm
{
public:
    virtual ~TESRaceForm();

    TESRace* GetRace() const { return pFormRace; }

private:
    TESRace* pFormRace;
};

// src: PDB 1.10.155 (members)
class TESRace
{
public:
    struct FaceRelatedData
    {
        uint8_t unknown000[0x28];
        BGSColorForm* pDefaultHairColor;
    };

    uint8_t unknown000[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

// src: PDB 1.10.155 (bases, members, GetHairColor)
class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    struct HeadRelatedData
    {
        BGSColorForm* pHairColor;
    };

    const BGSColorForm* GetHairColor() const;

private:
    uint8_t unknown1c0[0x88];
    HeadRelatedData* pHeadRelatedData;
};

// The NPC's own hair colour when its head data has one, else the default hair colour of its race for its sex.
const BGSColorForm* TESNPC::GetHairColor() const
{
    const BGSColorForm* hairColor = pHeadRelatedData ? pHeadRelatedData->pHairColor : 0;
    if (!hairColor)
    {
        TESRace* race = GetRace();
        if (race)
        {
            TESRace::FaceRelatedData* faceData = race->pFaceRelatedData[GetSex()];
            hairColor = faceData ? faceData->pDefaultHairColor : 0;
        }
    }
    return hairColor;
}
}   // namespace ns_TESNPC_GetHairColor

// @f4 0x1405b50b0
namespace ns_TESNPC_SetHairColor {
struct Object;
struct Type1_248;
struct Result1;

struct Object
{
	char pad00[0x248];
	Type1_248* p248;
};

struct Type1_248
{
	unsigned __int64 u0;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

Type1_248* TESNPC_SetHairColor(Object* apThis, unsigned __int64 auiArg1)
{
	if (!apThis->p248)
	{
	if (auiArg1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false));
	Result1* v0;
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	r1->u10 = 0;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	apThis->p248 = (Type1_248*)v0;
	}
	}
	Type1_248* v1 = apThis->p248;
	if (v1)
	{
	v1->u0 = auiArg1;
	}
	return v1;
}
}   // namespace ns_TESNPC_SetHairColor

// @f4 0x1405b5140
namespace ns_TESNPC_GetFacialHairColor {
// src: PC_PDB_2019 0x1405b5140

enum SEX
{
    MALE = 0,
    FEMALE = 1
};

struct BGSColorForm;

struct HeadRelatedData
{
    BGSColorForm* pHairColor;
    BGSColorForm* pFacialHairColor;
};

struct RaceHairDefaults
{
    char unknown00[0x28];
    BGSColorForm* pHairColor;
};

struct TESRace
{
    char unknown000[0x698];
    RaceHairDefaults* pHairDefaults[2];
};

struct TESNPC
{
    char unknown000[0x1b8];
    TESRace* pRace;
    char unknown1c0[0x248 - 0x1c0];
    HeadRelatedData* pHeadRelatedData;

    SEX GetSex();

    const BGSColorForm* GetFacialHairColorOnly() const
    {
        return pHeadRelatedData ? pHeadRelatedData->pFacialHairColor : 0;
    }

    const BGSColorForm* GetHairColor() const
    {
        const BGSColorForm* color = pHeadRelatedData ? pHeadRelatedData->pHairColor : 0;
        if (!color)
        {
            TESRace* race = pRace;
            if (race)
            {
                RaceHairDefaults* defaults = race->pHairDefaults[const_cast<TESNPC*>(this)->GetSex()];
                color = defaults ? defaults->pHairColor : 0;
            }
        }
        return color;
    }

    const BGSColorForm* GetFacialHairColor() const;
};

const BGSColorForm* TESNPC::GetFacialHairColor() const
{
    const BGSColorForm* facialColor = GetFacialHairColorOnly();
    if (facialColor)
        return facialColor;
    return GetHairColor();
}
}   // namespace ns_TESNPC_GetFacialHairColor

// @f4 0x1405b51c0
namespace ns_TESNPC_SetFacialHairColor {
// The object owning the lazily allocated record.  src: reasoned name
struct Object
{
    uint8_t pad000[0x248];
    void*   field248;   // +0x248
};

// The lazily allocated record.  src: reasoned name
struct Entry
{
    void* field0;    // +0x00
    void* field8;    // +0x08
    void* field10;   // +0x10
};

// The heap and its file/line info.  src: reasoned name
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint8_t MemoryManager_Instance_uiinitFence[];

extern "C" void MemoryManager_UpdateInitState(void* heap, void* info);
extern "C" void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t flags, uint32_t align);

// Allocates the record on first use and stores the argument.  src: reasoned name
void TESNPC_SetFacialHairColor(Object* self, void* argument)
{
    if (self->field248 == NULL && argument != NULL)
    {
        if (*(int32_t*)MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);

        Entry* entry = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, 0);
        if (entry != NULL)
        {
            entry->field0 = 0;
            entry->field8 = 0;
            entry->field10 = 0;
        }
        else
        {
            entry = NULL;
        }
        self->field248 = entry;
    }

    Entry* entry = (Entry*)self->field248;
    if (entry != NULL)
        entry->field8 = argument;
}
}   // namespace ns_TESNPC_SetFacialHairColor

// @f4 0x1405b5250
namespace ns_TESNPC_SetFaceDetails {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned *initState);
extern void *MemoryManager_Allocate(void *cbuffer, unsigned size, unsigned alignment, bool clear);

struct HeadRelatedData
{
    void *pHairColor;
    void *pFacialHairColor;
    void *pFaceDetails;
};

struct TESNPC
{
    char pad0[0x248];
    HeadRelatedData *pHeadRelatedData;

    // src: PDB 1.10.155
    void SetFaceDetails(void *apFaceDetails);
};

void TESNPC::SetFaceDetails(void *apFaceDetails)
{
    if (pHeadRelatedData == nullptr && apFaceDetails != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        HeadRelatedData *data = (HeadRelatedData *)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
        if (data != nullptr)
        {
            data->pHairColor = nullptr;
            data->pFacialHairColor = nullptr;
            data->pFaceDetails = nullptr;
        }
        else
        {
            data = nullptr;
        }
        pHeadRelatedData = data;
    }

    HeadRelatedData *headData = pHeadRelatedData;
    if (headData != nullptr)
        headData->pFaceDetails = apFaceDetails;
}
}   // namespace ns_TESNPC_SetFaceDetails

// @f4 0x1405b5730
namespace ns_TESNPC_GetHeadPart_2 {
// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    // The kind of a head part.  src: PC_PDB_2019 BGSHeadPart::HeadPartType
    enum HeadPartType {
        HPT_MISC = 0
    };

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
    char cFlags;
    HeadPartType eType;
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType aeType);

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
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Returns the character's head part of a type, or null.  src: PC_PDB_2019 0x1405b5730
BGSHeadPart* TESNPC::GetHeadPart(BGSHeadPart::HeadPartType aeType)
{
    BGSHeadPart* pPart = nullptr;
    for (uint32_t i = 0; !pPart && i < uiNumHeadParts; ++i) {
        BGSHeadPart* pHeadPart = pHeadPartsA[i];
        if (pHeadPart && pHeadPart->eType == aeType) {
            pPart = pHeadPart;
        }
    }
    return pPart;
}
}   // namespace ns_TESNPC_GetHeadPart_2

// @f4 0x1405b5780
namespace ns_TESNPC_CanUseHeadPart {
enum SEX { SEX_MALE, SEX_FEMALE };

struct Other
{
    char pad00[0x70];
    signed char flags;      // 0x70
};

class TESNPC
{
public:
    SEX GetSex();

    bool CanUseHeadPart(Other* other);

    char pad00[0x1b8];
    void* unknown1b8;       // 0x1b8
};

bool BGSHeadPart_GetIsValidForRace(Other* other, void* arg);

bool TESNPC::CanUseHeadPart(Other* other)
{
    if (other && BGSHeadPart_GetIsValidForRace(other, unknown1b8))
    {
        bool result;
        if (GetSex() == SEX_MALE)
            result = ((~((uint32_t)other->flags >> 2)) & 1) != 0;
        else
            result = ((~((uint32_t)other->flags >> 1)) & 1) != 0;
        if (result)
            return true;
    }
    return false;
}
}   // namespace ns_TESNPC_CanUseHeadPart

// @f4 0x1405b57f0
namespace ns_TESNPC_GetFaceCustomizationTextureFileName {
struct SourceFile
{
    const char* Filename() const
    {
        const size_t filenameOffset = 0x70;
        return reinterpret_cast<const char*>(this) + filenameOffset;
    }
};

struct FaceTemplate
{
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;

    FaceTemplate* Parent() const
    {
        const size_t parentOffset = 0x270;
        return *reinterpret_cast<FaceTemplate* const*>(reinterpret_cast<const char*>(this) + parentOffset);
    }

    FaceTemplate* Root()
    {
        FaceTemplate* root = this;
        while (FaceTemplate* parent = root->Parent())
            root = parent;
        return root;
    }
};

SourceFile* TESForm_GetFile(FaceTemplate* form, uint32_t fileIndex);
bool TESFile_GetSmallFile(SourceFile* file);
int BSsprintf_char_uint64(char* output, size_t capacity, const char* format, ...);

bool TESNPC_GetFaceCustomizationTextureFileName(FaceTemplate* face, char* output, uint32_t capacity, uint32_t textureType)
{
    while (face->Parent())
        face = face->Root();

    SourceFile* file = TESForm_GetFile(face, 0);
    if (file)
    {
        const char* filename = file->Filename();
        const uint32_t formMask = TESFile_GetSmallFile(file) ? 0xfff : 0xffffff;
        switch (textureType)
        {
        case 0:
            BSsprintf_char_uint64(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_d.dds", filename, face->formId & formMask);
            break;
        case 1:
            BSsprintf_char_uint64(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_msn.dds", filename, face->formId & formMask);
            break;
        case 7:
            BSsprintf_char_uint64(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_s.dds", filename, face->formId & formMask);
            break;
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESNPC_GetFaceCustomizationTextureFileName

// @f4 0x1405b5bb0
namespace ns_TESNPC_GetBodyTextureSet {
class BGSTextureSet;
class TESForm;
enum SEX : int;
enum BIPED_OBJECT : int;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
    virtual void UnknownComponentOperation();
    virtual void CopyComponent(BaseFormComponent* source);
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool ContainsBipedObject(BIPED_OBJECT) const;

    unsigned int bipedModelData;
};

class TESObjectARMA {
    unsigned char formAndRace[48];
public:
    BGSBipedObjectForm bipedObjectForm;
    unsigned char modelState[400];
    BGSTextureSet* pSkinTexturesA[2];
};

template<class T>
class BSTArrayConstIterator {
    const T* pCurrent;
public:
    BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data);
    }
    BSTArrayConstIterator<T> end() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data) + size;
    }
};

class TESObjectARMO {
    unsigned char armorState[680];
public:
    struct ArmorAddon {
        unsigned short usIndex;
        TESObjectARMA* pArmorAddon;
    };

    BSTArray<ArmorAddon> ModelArray;
};

class TESRace {
    unsigned char formState[96];
public:
    TESObjectARMO* pFormSkin;
    unsigned char raceState[348];
    BIPED_OBJECT eBodyObject;
};

class TESNPC {
    unsigned char actorState[336];
public:
    TESObjectARMO* pFormSkin;
    unsigned char actorStateAfterSkin[96];
    TESRace* pRace;

    // src: PC_PDB_2019 0x1405b4f50
    TESObjectARMO* GetSkin() const {
        TESObjectARMO* skin = pFormSkin;
        if (!skin && pRace)
            skin = pRace->pFormSkin;
        return skin;
    }

    SEX GetSex();
    BGSTextureSet* GetBodyTextureSet() const;
};

// src: PC_PDB_2019 0x1405b5bb0
BGSTextureSet* TESNPC::GetBodyTextureSet() const
{
    BGSTextureSet* result = nullptr;
    if (const TESObjectARMO* skin = GetSkin()) {
        for (const auto addon : skin->ModelArray) {
            TESObjectARMA* armorAddon = addon.pArmorAddon;
            if (armorAddon && armorAddon->bipedObjectForm.ContainsBipedObject(pRace->eBodyObject)) {
                BGSTextureSet* texture = armorAddon->pSkinTexturesA[const_cast<TESNPC*>(this)->GetSex()];
                // Q14: A direct return here uses a different epilogue.
                result = texture ? texture : armorAddon->pSkinTexturesA[0];
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetBodyTextureSet

// @f4 0x1405b5cb0
namespace ns_TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode {
// Does nothing (an empty override or callback).
void TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode()
{
}
}   // namespace ns_TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode

// @f4 0x1405b5cc0
namespace ns_TESNPC_ApplyWeightFaceMorph_BSTriShape {
// Does nothing (an empty override or callback).
void TESNPC_ApplyWeightFaceMorph_BSTriShape()
{
}
}   // namespace ns_TESNPC_ApplyWeightFaceMorph_BSTriShape

// @f4 0x1405b5cd0
namespace ns_TESNPC_ApplyAllCustomizationMorphs_BSScrapArray {
class BGSHeadPart;
class BSFaceGenNiNode;
class TESRace;
class TESNPC;
template <class T> class BSScrapArray;

struct MorphEntry {
    unsigned morphID;
    float weight;
    MorphEntry* next;
};

static inline bool IsOccupiedOrEnd(MorphEntry* entry, MorphEntry* end)
{
    return entry >= end || entry->next != 0;
}

struct MorphSliderMap {
    char pad00[0xC];
    unsigned capacity;
    char pad10[0x18];
    MorphEntry* entries;
};

struct ApplyMorph {
    TESRace** race;
    const TESNPC* npc;
    const BSScrapArray<BGSHeadPart*>* headParts;
    BSFaceGenNiNode** node;
};

extern "C" int TESNPC_lambda_7372973e_operator_call(ApplyMorph*, unsigned, float);

class TESNPC {
public:
    char pad00[0x1B8];
    TESRace* race;
    char pad1C0[0x138];
    MorphSliderMap* pMorphSliderValues;

    void ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apHeadNode) const;
};

// src: PC_PDB_2019 0x1405b5cd0
void TESNPC::ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apHeadNode) const
{
    TESRace* prace = race;
    if (!prace || !pMorphSliderValues)
        return;

    ApplyMorph apply;
    MorphSliderMap* map = pMorphSliderValues;
    // Q14: Preserve the order of the visitor captures and the first entry lookup.
    apply.npc = this;
    apply.node = &apHeadNode;
    MorphEntry* first = map->entries;
    apply.race = &prace;
    apply.headParts = &arHeadPartA;

    MorphEntry* current = 0;
    MorphEntry* limit = 0;
    if (first) {
        current = first;
        limit = current + map->capacity;
        while (!IsOccupiedOrEnd(current, limit))
            ++current;
    }
    MorphEntry* end = 0;
    if (first)
        end = first + map->capacity;

    int result = 1;
    while (current != end && result == 1) {
        result = TESNPC_lambda_7372973e_operator_call(&apply, current->morphID, current->weight);
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace ns_TESNPC_ApplyAllCustomizationMorphs_BSScrapArray

// @f4 0x1405b6f40
namespace ns_TESNPC_GetActivateOverrideText {
struct HashEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    HashEntry* next;
};

extern HashEntry* AltActivateTextMap_pTable_TESNPC;
extern uint32_t AltActivateTextMap_uiSize_TESNPC;
extern HashEntry* AltActivateTextMap_pTerminator_TESNPC;

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, int seed);
void BSFixedStringCS_operator_assign(void* dst, void* src);

struct Source {
    uint8_t pad0[0x14];
    uint32_t id;
};

bool TESNPC_GetActivateOverrideText(Source* src, void* dst)
{
    uint32_t key = src->id;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    HashEntry* found = 0;
    HashEntry* table = AltActivateTextMap_pTable_TESNPC;
    if (table) {
        HashEntry* e = (HashEntry*)((uint8_t*)table + (uint64_t)((AltActivateTextMap_uiSize_TESNPC - 1) & hash) * 24);
        if (e && e->next) {
            HashEntry* end = AltActivateTextMap_pTerminator_TESNPC;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedStringCS_operator_assign(dst, (uint8_t*)found + 8);
    }
    return ok;
}
}   // namespace ns_TESNPC_GetActivateOverrideText

// @f4 0x1405b74a0
namespace ns_TESNPC_CalculateDoFavor {
class Actor;
class BGSDialogueBranch;
class TESFaction;
class TESObjectREFR;

enum COMMAND_REFUSAL_TYPE { kAllowCommand = 0, kRefuseActorTarget = 1, kRefuseCrime = 3 };
enum FIGHT_REACTION { kAlly = 2, kFriend = 3 };
enum DIALOGUE_TYPE { kFavor = 4 };
enum DIALOGUE_SUBTYPE { kFavorRefusal = 0x14, kFavorMoralRefusal = 0x16 };

class AIProcess {
public:
    bool ProcessGreet(Actor* actor, DIALOGUE_TYPE type, DIALOGUE_SUBTYPE subtype, TESObjectREFR* target,
                      BGSDialogueBranch* branch, bool force, bool allowCombat, bool command, bool forceSubtitle);
    void SetPCapLineFired(bool fired);
};

class TESObjectREFR {
public:
    bool IsDead(bool includeDying) const { return vtable->isDead(this, includeDying); }

private:
    struct VTable {
        const void* precedingEntries[0x600 / sizeof(void*)];
        bool (*isDead)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
    unsigned char referenceData[0x110 - sizeof(void*)];
};

class Actor : public TESObjectREFR {
public:
    FIGHT_REACTION GetFactionFightReaction(Actor* target);
    TESFaction* GetCrimeTrackingFaction() const;
    bool IsMount() const { return (uiFlags >> 1 & 1) != 0; }

private:
    unsigned char beforeCurrentProcess[0x300 - 0x110];

public:
    AIProcess* pCurrentProcess;

private:
    unsigned char beforeFlags[0x43c - 0x308];
    uint32_t uiFlags;
};

class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* pPlayer_2;

class TESNPC {
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* commandedActor, bool crime, TESObjectREFR* target,
                                                 float crimeAmount) const;
};

// src: PC_PDB_2019 0x1405b74a0
COMMAND_REFUSAL_TYPE TESNPC::CalculateDoFavor(Actor* commandedActor, bool, TESObjectREFR* target,
                                             float crimeAmount) const {
    if (target && !target->IsDead(true) && !static_cast<Actor*>(target)->IsMount()) {
        Actor* targetActor = static_cast<Actor*>(target);
        const FIGHT_REACTION reaction = commandedActor->GetFactionFightReaction(targetActor);
        if (reaction == kAlly || reaction == kFriend) {
            commandedActor->pCurrentProcess->ProcessGreet(commandedActor, kFavor, kFavorRefusal, pPlayer_2,
                                                          nullptr, false, false, true, false);
            commandedActor->pCurrentProcess->SetPCapLineFired(false);
            return kRefuseActorTarget;
        }
        if (targetActor->GetCrimeTrackingFaction() && crimeAmount > 0.0f) {
            commandedActor->pCurrentProcess->ProcessGreet(commandedActor, kFavor, kFavorMoralRefusal, pPlayer_2,
                                                          nullptr, false, false, true, false);
            return kRefuseCrime;
        }
    }
    return kAllowCommand;
}
}   // namespace ns_TESNPC_CalculateDoFavor

// @f4 0x1405b75e0
namespace ns_TESNPC_ClearStaticData {
// addr: 0x1405b75e0
// src: public symbol PC_PDB_2019 0x1405b75e0

struct BSFixedStringCS {
    const char* data;
};

struct Entry {
    uint64_t key;
    BSFixedStringCS value;
    Entry* next;
};

struct ValueSlot {
    BSFixedStringCS value;
    Entry* next;
    uint64_t key;
};

extern Entry* AltActivateTextMap_pTable_TESNPC;
extern uint64_t AltActivateTextMap_uiSize_TESNPC;
extern uint32_t AltActivateTextMap_uiLastFree;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString(const void* key, void* value);
extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, bool aligned);
extern "C" void BSFixedStringCS_dtor(BSFixedStringCS* str);

void TESNPC_ClearStaticData()
{
    Entry* entries = AltActivateTextMap_pTable_TESNPC;
    if (entries) {
        uint32_t count = (uint32_t)AltActivateTextMap_uiSize_TESNPC;
        if (count) {
            ValueSlot* slot = (ValueSlot*)&entries->value;
            do {
                --count;
                if (slot->next) {
                    BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString(entries, slot);
                    slot->next = 0;
                    BSFixedStringCS_dtor(&slot->value);
                }
                ++entries;
                ++slot;
            } while (count);
            entries = AltActivateTextMap_pTable_TESNPC;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entries, false);
        AltActivateTextMap_pTable_TESNPC = 0;
    }
    AltActivateTextMap_uiSize_TESNPC = 0;
    AltActivateTextMap_uiLastFree = 0;
}
}   // namespace ns_TESNPC_ClearStaticData

// @f4 0x1405b80d0
namespace ns_TESNPC_UpdateAttachPointsFromRace {
struct Source {
    uint8_t unk000[0x390];
    uint16_t* entries;
    uint32_t count;
};

struct Target {
    uint8_t unk000[0x1b8];
    Source* source;
    uint8_t unk1c0[0x68];
    uint8_t list228;
};

void* BGSKeyword_GetTypedKeywordByIndex(int kind, uint16_t id);
void BGSTypedKeywordValueArray_2_RemoveKeyword(void* list, void* item);
void BGSTypedKeywordValueArray_2_AddKeyword(void* list, void* item);

void TESNPC_UpdateAttachPointsFromRace(Target* target, Source* source)
{
    Source* previous = target->source;
    if (previous == source)
        return;

    if (source != 0) {
        for (uint32_t i = 0; i < source->count; ++i) {
            void* item = BGSKeyword_GetTypedKeywordByIndex(2, source->entries[i]);
            BGSTypedKeywordValueArray_2_RemoveKeyword(&target->list228, item);
        }
    }

    if (previous != 0) {
        for (uint32_t i = 0; i < previous->count; ++i) {
            void* item = BGSKeyword_GetTypedKeywordByIndex(2, previous->entries[i]);
            BGSTypedKeywordValueArray_2_AddKeyword(&target->list228, item);
        }
    }
}
}   // namespace ns_TESNPC_UpdateAttachPointsFromRace

// @f4 0x1405b8d20
namespace ns_TESNPC_UnClone3D {
void TESObject_UnClone3D();

void TESNPC_UnClone3D(void)
{
    TESObject_UnClone3D();
    return;
}
}   // namespace ns_TESNPC_UnClone3D

// @f4 0x1405b8d30
namespace ns_TESNPC_InitValues {
extern "C" void TESNPC_AutoCalcSkillsAttributes(void* self);

struct Cls {
    void** vtable;
    uint8_t unk08[0x1b0];
    void* ptr1b8;
    uint8_t unk1c0[0x80];
    void* ptr240;
};

extern "C" void TESNPC_InitValues(Cls* self)
{
    if (self->ptr1b8 == nullptr) {
        return;
    }
    if (self->ptr240 == nullptr) {
        return;
    }
    typedef bool (*Fn260)(Cls*);
    if ((reinterpret_cast<Fn260>(self->vtable[0x260 / 8]))(self)) {
        TESNPC_AutoCalcSkillsAttributes(self);
    }
    typedef void (*Fn68)(Cls*, uint32_t);
    reinterpret_cast<Fn68>(self->vtable[0x68 / 8])(self, 0x208);
}
}   // namespace ns_TESNPC_InitValues

// @f4 0x1405b8d90
namespace ns_TESNPC_InitParts {
class NiAVObject;
class BSFaceGenNiNode;
class TESForm;
class TESObjectARMO;
class TESRace {
public:
  char raceData[0x60];
  TESObjectARMO *pSkin;
};
enum SEX { SEX_MALE, SEX_FEMALE };
enum ENUM_FORM_ID { kNONE = 0, kALCH = 0x2b };
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1, RESET_3D_HEAD = 0x800 };
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_TORSO, LIMB_HEAD1 };
}

struct BIPOBJECT {
  TESForm *parent;
  char objectData[0x50];
};
class BipedAnim {
public:
  char animHeader[0xf30];
  BIPOBJECT object[44];
  void InitNaked(TESRace *apRace, TESObjectARMO *apSkin, SEX aeSex);
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  T *pObject;
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedAnimPtr;

class DismemberedLimb;
class ExtraDismemberedLimbs {
public:
  char extraHeader[0x30];
  unsigned int uiLimbCount;
  DismemberedLimb *GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};
class ExtraDataList {
public:
  ExtraDismemberedLimbs *GetDismembermentExtra();
};

struct ProcessCachedValues {
  char cachedHeader[0x24];
  unsigned int uiFlags;
  bool IsNoWeapon() const { return (uiFlags >> 21) & 1; }
};
class AIProcess {
public:
  char processHeader[0x18];
  ProcessCachedValues *GetCachedValues() {
    return middleHigh ? reinterpret_cast<ProcessCachedValues *>(&cachedBase) : 0;
  }
  char cachedBase[8];
  void *middleHigh;
  void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
  bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char formData[0x12];
  unsigned char formType;
  char refrData[0x100 - 0x1b];
  ExtraDataList *extraList;
  char refrData2[0x300 - 0x108];
  virtual NiAVObject *Get3D() const;
  void InitDefaultWorn(bool abWeapon, bool abAllowChanges);
  void InitWorn(const BipedAnimPtr &aspBipedAnim);
  void InitFavorites(const BipedAnimPtr &aspBipedAnim, ENUM_FORM_ID aeFormType);
  void FixDisplayedHeadParts(BSFaceGenNiNode *apFaceNode, bool abAllowDismembered,
                             bool abEnableAllSegments);
};
class Actor : public TESObjectREFR {
public:
  AIProcess *currentProcess;
  AIProcess *GetCurrentProcess() const { return currentProcess; }
};
class PlayerCharacter {
public:
  virtual ~PlayerCharacter();
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual void vpad23();
  virtual void vpad24();
  virtual void vpad25();
  virtual void vpad26();
  virtual void vpad27();
  virtual void vpad28();
  virtual void vpad29();
  virtual void vpad30();
  virtual void vpad31();
  virtual void vpad32();
  virtual void vpad33();
  virtual void vpad34();
  virtual void vpad35();
  virtual void vpad36();
  virtual void vpad37();
  virtual void vpad38();
  virtual void vpad39();
  virtual void vpad40();
  virtual void vpad41();
  virtual void vpad42();
  virtual void vpad43();
  virtual void vpad44();
  virtual void vpad45();
  virtual void vpad46();
  virtual void vpad47();
  virtual void vpad48();
  virtual void vpad49();
  virtual void vpad50();
  virtual void vpad51();
  virtual void vpad52();
  virtual void vpad53();
  virtual void vpad54();
  virtual void vpad55();
  virtual void vpad56();
  virtual void vpad57();
  virtual void vpad58();
  virtual void vpad59();
  virtual void vpad60();
  virtual void vpad61();
  virtual void vpad62();
  virtual void vpad63();
  virtual void vpad64();
  virtual void vpad65();
  virtual void vpad66();
  virtual void vpad67();
  virtual void vpad68();
  virtual void vpad69();
  virtual void vpad70();
  virtual void vpad71();
  virtual void vpad72();
  virtual void vpad73();
  virtual void vpad74();
  virtual void vpad75();
  virtual void vpad76();
  virtual void vpad77();
  virtual void vpad78();
  virtual void vpad79();
  virtual void vpad80();
  virtual void vpad81();
  virtual void vpad82();
  virtual void vpad83();
  virtual void vpad84();
  virtual void vpad85();
  virtual void vpad86();
  virtual void vpad87();
  virtual void vpad88();
  virtual void vpad89();
  virtual void vpad90();
  virtual void vpad91();
  virtual void vpad92();
  virtual void vpad93();
  virtual void vpad94();
  virtual void vpad95();
  virtual void vpad96();
  virtual void vpad97();
  virtual void vpad98();
  virtual void vpad99();
  virtual void vpad100();
  virtual void vpad101();
  virtual void vpad102();
  virtual void vpad103();
  virtual void vpad104();
  virtual void vpad105();
  virtual void vpad106();
  virtual void vpad107();
  virtual void vpad108();
  virtual void vpad109();
  virtual void vpad110();
  virtual void vpad111();
  virtual void vpad112();
  virtual void vpad113();
  virtual void vpad114();
  virtual void vpad115();
  virtual void vpad116();
  virtual void vpad117();
  virtual void vpad118();
  virtual void vpad119();
  virtual void vpad120();
  virtual void vpad121();
  virtual void vpad122();
  virtual void vpad123();
  virtual void vpad124();
  virtual void vpad125();
  virtual void vpad126();
  virtual void vpad127();
  virtual void vpad128();
  virtual void vpad129();
  virtual void vpad130();
  virtual void vpad131();
  virtual void vpad132();
  virtual void vpad133();
  virtual void vpad134();
  virtual void vpad135();
  virtual void vpad136();
  virtual void vpad137();
  virtual void vpad138();
  virtual void vpad139();
  virtual void vpad140();
  virtual void vpad141();
  virtual void vpad142();
  virtual void vpad143();
  virtual void vpad144();
  virtual void vpad145();
  virtual void vpad146();
  virtual void vpad147();
  virtual void vpad148();
  virtual void vpad149();
  virtual void vpad150();
  virtual void vpad151();
  virtual void vpad152();
  virtual void vpad153();
  virtual void vpad154();
  virtual void vpad155();
  virtual void vpad156();
  virtual void vpad157();
  virtual void vpad158();
  virtual void vpad159();
  virtual const BipedAnimPtr &GetBiped(bool abFirstPerson);
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern bool bDisableGearedUp_uValue_str;
extern PlayerCharacter *pPlayer_2;

class TESActorBase {
public:
  virtual ~TESActorBase();
  char actorBaseData[0x68];
  union { unsigned int uiActorFlags; struct { unsigned int bFemale : 1; } actorFlags; };
  char actorBaseData2[0x150 - 0x74];
  TESObjectARMO *pSkin;
  char actorBaseData3[0x1b8 - 0x158];
  TESRace *pRace;
  bool ShouldRunInitDefaultWorn(TESObjectREFR *apRef);
  bool IsFemale() const { return (uiActorFlags & 1) != 0; }
  SEX GetSex() const { return static_cast<SEX>(IsFemale()); }
};

class TESNPC : public TESActorBase {
public:
  TESObjectARMO *GetSkin() const {
    TESObjectARMO *pskin = pSkin;
    if (!pskin && pRace)
      pskin = pRace->pSkin;
    return pskin;
  }
  void InitParts(TESObjectREFR *apRef, const BipedAnimPtr &aspBipedAnim,
                 bool abForceInitDefaultWorn);
};

// src: PC_PDB_2019 0x1405b8d90
void TESNPC::InitParts(TESObjectREFR *apRef, const BipedAnimPtr &aspBipedAnim,
                       bool abForceInitDefaultWorn) {
  if (aspBipedAnim && !abForceInitDefaultWorn) {
    for (unsigned int i = 0; i < 44; ++i) {
      if (aspBipedAnim->object[i].parent)
        return;
    }
  }
  Actor *pactor = apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
  AIProcess *pprocess = pactor ? pactor->GetCurrentProcess() : 0;
  if (pprocess) {
    pprocess->Set3DUpdateFlag(RESET_3D_MODEL);
    if (pactor) {
      ExtraDismemberedLimbs *plimbs = pactor->extraList->GetDismembermentExtra();
      if (plimbs && plimbs->uiLimbCount > 0)
        pprocess->Set3DUpdateFlag(RESET_3D_HEAD);
    }
  }
  if ((!apRef->TESObjectREFR::Get3D() || abForceInitDefaultWorn) &&
      (ShouldRunInitDefaultWorn(apRef) || abForceInitDefaultWorn)) {
    bool bweapon = true;
    if (pprocess) {
      ProcessCachedValues *pcached = pprocess->GetCachedValues();
      if (pcached && pcached->IsNoWeapon())
        bweapon = false;
    }
    apRef->InitDefaultWorn(bweapon, false);
  }
  if (aspBipedAnim)
    aspBipedAnim->InitNaked(pRace, GetSkin(), GetSex());
  apRef->InitWorn(aspBipedAnim);
  if (apRef == TESObjectREFR_pPlayerRefr && !bDisableGearedUp_uValue_str)
    apRef->InitFavorites(aspBipedAnim, kALCH);
  if (pprocess && pprocess->Get3DUpdateFlag(RESET_3D_HEAD)) {
    ExtraDismemberedLimbs *plimbs = pactor->extraList->GetDismembermentExtra();
    if (plimbs && plimbs->GetDismemberedLimb(BGSBodyPartDefs::LIMB_HEAD1))
      return;
  }
  if (aspBipedAnim.pObject != pPlayer_2->GetBiped(true).pObject)
    apRef->FixDisplayedHeadParts(0, false, true);
}
}   // namespace ns_TESNPC_InitParts

// @f4 0x1405b8f90
namespace ns_TESNPC_GetFaceGenGeomFileName {
struct TESFile;
struct TESForm;
struct TESNPC;

extern char str_Meshes_Actors_Character_FaceGenData_Face[];

TESFile* TESForm_GetFile(TESForm* form, int mode);
bool TESFile_GetSmallFile(TESFile* file);
int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);

struct TESNPC
{
    uint8_t pad0[0x14];
    uint32_t flags;
    uint8_t pad18[0x258];
    TESNPC* faceNPC;
    uint8_t pad278[0x30];

    bool GetFaceGenGeomFileName(char* apFileName) const;
};

// src: PC_PDB_2019 0x1405b8f90
bool TESNPC::GetFaceGenGeomFileName(char* apFileName) const
{
    const TESNPC* npc = this;
    while (npc->faceNPC != 0)
    {
        const TESNPC* next = npc;
        while (next->faceNPC != 0)
            next = next->faceNPC;
        npc = next;
    }

    TESFile* file = TESForm_GetFile((TESForm*)npc, 0);
    if (file == 0)
        return false;

    uint32_t flags = npc->flags;
    bool ok = TESFile_GetSmallFile(file);
    uint32_t mask = (ok ? 0xFFFu : 0xFFFFFFu) & flags;
    BSsprintf_char_uint64(apFileName, 0x104, str_Meshes_Actors_Character_FaceGenData_Face, (char*)file + 0x70, mask);
    return true;
}
}   // namespace ns_TESNPC_GetFaceGenGeomFileName

// @f4 0x1405b9050
namespace ns_TESNPC_GenerateFlattenedHeadPartArray {
class BGSHeadPart;
template <class T>
class BSScrapArray;

// src: PC_PDB_2019 0x1405cd410
namespace BSContainer {
enum ForEachResult {
    Stop,
    Continue
};
}

// src: PC_PDB_2019 0x1405cd410
namespace TESNPCHelper {
struct MergeHeadPartsFunctor {
    BSScrapArray<BGSHeadPart*>& headParts; // src: reasoned, destination of the merge
    unsigned int& usedFlags; // src: reasoned, head part types already merged

    BSContainer::ForEachResult operator()(BGSHeadPart* headPart) const;
};
}

enum SEX : int;

// src: reasoned, array of default head parts in race face data
template <class T>
class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;
};

// src: PC_PDB_2019 0x140602bf0
class TESRace {
public:
    // src: PC_PDB_2019 0x140607030
    struct FaceRelatedData {
        std::aligned_storage<0x30, 8>::type faceMorphData; // src: reasoned, preceding face data
        BSTArray<BGSHeadPart*>* headParts; // src: reasoned, default head parts
    };

    std::aligned_storage<0x698, 8>::type raceFormData; // src: reasoned, preceding race data
    FaceRelatedData* faceRelatedData[2]; // src: reasoned, face data for each sex
};

// src: PC_PDB_2019 0x1405b9050
class TESNPC {
public:
    SEX GetSex(); // src: PC_PDB_2019 0x1405a2560
    bool QUsingAlternateHeadPartList() const; // src: PC_PDB_2019 0x1405c0110
    static BGSHeadPart** GetAlternateHeadPartList(const TESNPC* npc); // src: PC_PDB_2019 0x1405c0230
    static unsigned int GetAlternateHeadPartListSize(const TESNPC* npc); // src: PC_PDB_2019 0x1405c02e0
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arScrapHeadPartA) const;

    std::aligned_storage<432, 8>::type actorBase;
    const void* raceFormVtable;
    TESRace* pRace;
    std::aligned_storage<56, 8>::type overridePackCollection;
    std::aligned_storage<16, 8>::type forcedLocRefType;
    std::aligned_storage<16, 8>::type nativeTerminalForm;
    std::aligned_storage<8, 8>::type menuOpenCloseEventSink;
    std::aligned_storage<176, 8>::type npcDataBeforeHeadParts;
    BGSHeadPart** pHeadPartsA;
    std::aligned_storage<16, 8>::type sliderData;
    unsigned char uiNumHeadParts;
};

// src: PC_PDB_2019 0x1405b9050
void TESNPC::GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arScrapHeadPartA) const
{
    BGSHeadPart** headParts = pHeadPartsA;
    unsigned int numHeadParts = uiNumHeadParts;
    unsigned int uiusedFlags = 0;
    TESNPCHelper::MergeHeadPartsFunctor doMergeHeadParts = { arScrapHeadPartA, uiusedFlags };

    if (QUsingAlternateHeadPartList()) {
        headParts = GetAlternateHeadPartList(this);
        numHeadParts = GetAlternateHeadPartListSize(this);
    }

    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int index = 0; index < numHeadParts && result == BSContainer::Continue; ++index) {
        result = doMergeHeadParts(*headParts);
        ++headParts;
    }

    const TESRace* race = pRace;
    if (race) {
        const TESRace::FaceRelatedData* faceData = race->faceRelatedData[const_cast<TESNPC*>(this)->GetSex()];
        if (faceData && faceData->headParts) {
            const BSTArray<BGSHeadPart*>& defaultHeadParts = *faceData->headParts;
            const unsigned int count = defaultHeadParts.arrayBase.size;
            BGSHeadPart** part = nullptr;
            if (count)
                part = static_cast<BGSHeadPart**>(defaultHeadParts.allocator.data);
            BGSHeadPart** end = nullptr;
            if (count)
                end = static_cast<BGSHeadPart**>(defaultHeadParts.allocator.data) + count;
            for (; part != end; ++part) {
                if (doMergeHeadParts(*part) != BSContainer::Continue)
                    break;
            }
        }
    }
}
}   // namespace ns_TESNPC_GenerateFlattenedHeadPartArray

// @f4 0x1405b97c0
namespace ns_TESNPC_ClearHeadParts {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
__int64 MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 TESNPC_ClearHeadParts(__int64 obj)
{
    __int64 result;
    __int64 value = *(__int64*)((char*)obj + 0x2d0);
    unsigned int value2 = *(unsigned char*)((char*)obj + 0x2e8);
    if (value != 0) {
        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
        }
        result = MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value, 0);
        *(__int64*)((char*)obj + 0x2d0) = 0;
        *(unsigned char*)((char*)obj + 0x2e8) = 0;
        return result;
    }
    *(unsigned char*)((char*)obj + 0x2e8) = (unsigned char)value2;
    return (int)value2;
}
}   // namespace ns_TESNPC_ClearHeadParts

// @f4 0x1405b9850
namespace ns_TESNPC_ClearHeadParts_BGSHeadPart {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: reasoned
struct Owner
{
    void TESNPC_ClearHeadParts_BGSHeadPart(void** block, uint32_t* size);
};

// Frees the block (if any) and clears it and its size.
void Owner::TESNPC_ClearHeadParts_BGSHeadPart(void** block, uint32_t* size)
{
    void* b = *block;
    if (b)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), b, false);
        *block = NULL;
        *size = 0;
    }
}
}   // namespace ns_TESNPC_ClearHeadParts_BGSHeadPart

// @f4 0x1405b9a60
namespace ns_TESNPC_CopyHeadPartsFrom_BSScrapArray_uint {
uint64_t TESNPC_CopyHeadPartsFrom_uint(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

void TESNPC_CopyHeadPartsFrom_BSScrapArray_uint(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    TESNPC_CopyHeadPartsFrom_uint(arg1, value2, value1, arg3, arg4);
    return;
}
}   // namespace ns_TESNPC_CopyHeadPartsFrom_BSScrapArray_uint

// @f4 0x1405b9a90
namespace ns_TESNPC_CopyHeadPartsFrom_uint_2 {
// Passes the given head parts, with the NPC's head-part array and its count, to the callee, which may replace the
// array and changes the count; then stores the new count.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSHeadPart;   // src: RTTI

// src: RTTI (TESNPC); fields after CommonLibF4 TESBoundAnimObjects.h
class TESNPC
{
public:
    void CopyHeadPartsFrom(BGSHeadPart* const* parts, uint32_t count);

    uint8_t unknown000[0x2D0];
    BGSHeadPart** headParts;   // 2D0
    uint8_t unknown2D8[0x10];
    uint8_t numHeadParts;      // 2E8
};

void TESNPC_CopyHeadPartsFrom_uint(TESNPC* npc, BGSHeadPart* const* parts, uint32_t count, BGSHeadPart**& list, uint32_t& size);

void TESNPC::CopyHeadPartsFrom(BGSHeadPart* const* parts, uint32_t count)
{
    uint32_t size = numHeadParts;
    TESNPC_CopyHeadPartsFrom_uint(this, parts, count, headParts, size);
    numHeadParts = static_cast<uint8_t>(size);
}
}   // namespace ns_TESNPC_CopyHeadPartsFrom_uint_2

// @f4 0x1405b9ae0
namespace ns_TESNPC_CopyHeadPartsFrom_BSScrapArray {
struct Source
{
    char pad00[0x8];
    void* data08;
    char pad10[0x8];
    uint32_t count18;
};

struct Owner
{
    char pad000[0x2d0];
    char payload2d0[0x18];
    uint8_t flag2e8;
};

void TESNPC_CopyHeadPartsFrom_uint(void* owner, void* data, uint32_t count, void* target, uint32_t* flag);

void TESNPC_CopyHeadPartsFrom_BSScrapArray(Owner* owner, Source* source)
{
    if (source->count18 == 0)
        return;

    uint32_t flag = owner->flag2e8;
    TESNPC_CopyHeadPartsFrom_uint(owner, source->data08, source->count18, &owner->payload2d0, &flag);
    owner->flag2e8 = (uint8_t)flag;
}
}   // namespace ns_TESNPC_CopyHeadPartsFrom_BSScrapArray

// @f4 0x1405ba130
namespace ns_TESNPC_GetCombatStyle {
struct Obj {
    char m_pad_0x0[0x258];
    void* m_value;
};

void* TESNPC_GetCombatStyle(Obj* self) { return self->m_value; }
}   // namespace ns_TESNPC_GetCombatStyle

// @f4 0x1405ba140
namespace ns_TESNPC_GetSoundLevelValue {
struct Object;

struct Object
{
	char pad00[0x2e9];
	unsigned char u2e9;
};

void AiFormulas_GetSoundLevelValue(unsigned int, float);

void TESNPC_GetSoundLevelValue(Object* apThis)
{
	AiFormulas_GetSoundLevelValue(apThis->u2e9, 1.0f);
}
}   // namespace ns_TESNPC_GetSoundLevelValue

// @f4 0x1405ba160
namespace ns_TESNPC_GetEffectiveCreatureSounds {
struct LinkedObject
{
    uint8_t objectState[0x70];
    uint32_t flags;
    uint8_t objectData[0x21c];
    LinkedObject* linkedObject;

    bool HasDirectLink() const { return (flags & 0x100) ? true : false; }
    LinkedObject* GetDirectLink() const { return HasDirectLink() ? linkedObject : 0; }
};

LinkedObject* TESNPC_GetEffectiveCreatureSounds(LinkedObject* object)
{
    LinkedObject* result = object->GetDirectLink();
    if (result)
        return result;
    if (!object->HasDirectLink())
    {
        object = object->linkedObject;
        if (object)
            result = object->GetDirectLink();
    }
    return result;
}
}   // namespace ns_TESNPC_GetEffectiveCreatureSounds

// @f4 0x1405ba1b0
namespace ns_TESNPC_RemoveInvalidHeadParts {
enum SEX { kMale, kFemale };

class BGSHeadPart {
public:
    enum HeadPartType : int;

    bool SupportsFemale() const { return (~(static_cast<unsigned int>(flags) >> 1) & 1) != 0; }
    bool SupportsMale() const { return (~(static_cast<unsigned int>(flags) >> 2) & 1) != 0; }
    HeadPartType GetType() const { return type; }

private:
    uint8_t formAndModels[0x70];
    int8_t flags;
    HeadPartType type;
};

class TESRace {
public:
    BGSHeadPart* GetDefaultHeadPart(SEX sex, BGSHeadPart::HeadPartType type) const;
};

// src: reasoned; recognizes head parts with race defaults.
bool IsSelectedValue(int type);

class TESNPC {
public:
    void RemoveInvalidHeadParts(bool checkRace, bool addDefaults, bool includeExtraParts);
    SEX GetSex();
    void RemoveHeadPart(BGSHeadPart* part, bool includeExtraParts);
    bool AddHeadPart(BGSHeadPart* part, bool replaceSameType, bool rejectDefault, bool includeExtraParts);

private:
    BGSHeadPart* GetHeadPart(int index) const { return headParts ? headParts[index] : nullptr; }

    uint8_t actorBaseAndRaceComponent[0x1B8];
    TESRace* race;
    uint8_t npcAppearance[0x110];
    BGSHeadPart** headParts;
    uint8_t faceData[0x10];
    uint8_t numHeadParts;
};

// src: PC_PDB_2019 0x1405ba1b0
void TESNPC::RemoveInvalidHeadParts(bool, bool addDefaults, bool includeExtraParts) {
    for (int index = 0; index < numHeadParts; ++index) {
        BGSHeadPart* headPart = GetHeadPart(index);
        if (!headPart)
            continue;

        SEX sex = GetSex();
        if ((sex != kFemale || headPart->SupportsFemale()) && (sex != kMale || headPart->SupportsMale()))
            continue;

        RemoveHeadPart(headPart, includeExtraParts);
        --index;
        if (addDefaults && race && IsSelectedValue(headPart->GetType())) {
            BGSHeadPart::HeadPartType type = headPart->GetType();
            TESRace* npcRace = race;
            BGSHeadPart* defaultPart = npcRace->GetDefaultHeadPart(GetSex(), type);
            AddHeadPart(defaultPart, true, false, includeExtraParts);
        }
    }
}
}   // namespace ns_TESNPC_RemoveInvalidHeadParts

// @f4 0x1405ba430
namespace ns_TESNPC_RemoveInvalidSliderValues {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class TESRace
{
public:
    bool IsFlagSet() const { return (flags >> 1) & 1; }

    char pad00[0x1a0];
    uint32_t flags;                 // 0x1a0
};

// Stand-in for the scatter table base; its destructor is BSTScatterTableBase_dtor_uint_float.
class Table_BSTScatterTableBase_dtor_uint_float
{
public:
    ~Table_BSTScatterTableBase_dtor_uint_float() throw();
    void* data[4];
};

struct RemoveInvalidFunctor
{
    TESRace*& prace;
    bool& abWarn;
};

void BSTScatterTableBase_ConditionalRemoveImpl_float(Table_BSTScatterTableBase_dtor_uint_float* table, const RemoveInvalidFunctor& functor);

class SliderMap
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    char pad00[8];
    Table_BSTScatterTableBase_dtor_uint_float table;      // 0x08
};

class TESNPC
{
public:
    void RemoveInvalidSliderValues(bool abWarn);

    char pad000[0x1b8];
    TESRace* pRace;                 // 0x1b8
    char pad1c0[0x2f8 - 0x1c0];
    SliderMap* pMorphSliderValues;    // 0x2f8
};

// src: PC_PDB_2019 0x1405ba430
void TESNPC::RemoveInvalidSliderValues(bool abWarn)
{
    if (pMorphSliderValues)
    {
        TESRace* prace = pRace;
        if (prace)
        {
            if (prace->IsFlagSet())
            {
                RemoveInvalidFunctor functor = { prace, abWarn };
                BSTScatterTableBase_ConditionalRemoveImpl_float(&pMorphSliderValues->table, functor);
            }
            else
            {
                delete pMorphSliderValues;
                pMorphSliderValues = 0;
            }
        }
    }
}
}   // namespace ns_TESNPC_RemoveInvalidSliderValues

// @f4 0x1405ba690
namespace ns_TESNPC_GetRaceHeight {
// src: PC_PDB_2019 0x1405ba690
extern "C" float real_3f800000;
extern "C" int TESActorBase_GetSex(void* npc);
struct Race { char pad[0x180]; float heights[2]; };
struct NPC { char pad[0x14]; int kind; char pad2[0x102]; Race* race; };
float TESNPC_GetRaceHeight(NPC* self, Race* overrideRace) {
    float result = real_3f800000;
    if (self->kind != 7) {
        Race* race = overrideRace ? overrideRace : *(Race**)((char*)self + 0x1b8);
        if (race) {
            int sex = TESActorBase_GetSex(self);
            if ((unsigned int)sex <= 1) result = race->heights[sex];
            else result = 0.0f;
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetRaceHeight

// @f4 0x1405bac40
namespace ns_TESNPC_SetMorphWeight {
// src: REASONED copies the observed fields in order.
void CopyDword0To278And4To27CAnd8To280(uint32_t* dest, const uint32_t* src) {
    dest[158] = src[0];
    dest[159] = src[1];
    dest[160] = src[2];
}
}   // namespace ns_TESNPC_SetMorphWeight

// @f4 0x1405bac70
namespace ns_TESNPC_ConvertFloatToMorphWeight {
// addr: 0x1405bac70
// src: PC_PDB_2019 0x1405bac70
// src: reasoned from the name TESNPC::ConvertFloatToMorphWeight(afWeight, arkWeight), blends the three body morph corners over a weight of 0 to 100

struct NiPoint3
{
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3& operator=(const NiPoint3& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arPt) const { return NiPoint3(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
};

extern NiPoint3 NiPoint3_UNIT_X;     // morph weight at 0
extern NiPoint3 NiPoint3_UNIT_Y;     // morph weight at 100
extern NiPoint3 NiPoint3_UNIT_Z;     // morph weight at 50

class LocalTESNPC
{
public:
    static void TESNPC_ConvertFloatToMorphWeight(float afWeight, NiPoint3& arkWeight);
};

void LocalTESNPC::TESNPC_ConvertFloatToMorphWeight(float afWeight, NiPoint3& arkWeight)
{
    if (!(afWeight >= 50.0f))
    {
        float t = afWeight * 0.02f;
        arkWeight = NiPoint3_UNIT_X * (1.0f - t) + NiPoint3_UNIT_Z * t;
    }
    else
    {
        float t = (afWeight - 50.0f) * 0.02f;
        arkWeight = NiPoint3_UNIT_Z * (1.0f - t) + NiPoint3_UNIT_Y * t;
    }
}
}   // namespace ns_TESNPC_ConvertFloatToMorphWeight

// @f4 0x1405bad50
namespace ns_TESNPC_QDefaultMorphWeight {
extern void* kDefaultMorphWeight;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143715478.
void* TESNPC_QDefaultMorphWeight()
{
    return &kDefaultMorphWeight;
}
}   // namespace ns_TESNPC_QDefaultMorphWeight

// @f4 0x1405bad60
namespace ns_TESNPC_GetObjectVoiceType {
extern "C" int TESActorBase_GetSex(void* self);
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct Cls {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x78];
    void* unk90;
    uint8_t unk98[0x120];
    void* unk1b8;
};

extern "C" void* TESNPC_GetObjectVoiceType(Cls* self)
{
    void* result = nullptr;
    if (self->unk14 == 7) {
        if (TESActorBase_GetSex(self) == 1) {
            BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            void* p = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
            result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x88);
            if (result != nullptr) {
                return result;
            }
        }
        BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        void* p = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x78);
        if (result != nullptr) {
            return result;
        }
    }
    result = self->unk90;
    if (result != nullptr) {
        return result;
    }
    void* rdi = self->unk1b8;
    if (rdi != nullptr) {
        int sex = TESActorBase_GetSex(self);
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + static_cast<int64_t>(sex) * 8 + 0x368);
    }
    return result;
}
}   // namespace ns_TESNPC_GetObjectVoiceType

// @f4 0x1405badf0
namespace ns_TESNPC_AutoCalcSkillsAttributes {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ActorValueInfo;
class TESClass;

class ActorValue
{
public:
    void* pad00;
    ActorValueInfo* pActionPoints;      // +0x08
    char pad10[0xd8 - 0x10];
    ActorValueInfo* pHealth;            // +0xd8
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class BGSPropertySheet
{
public:
    float GetPropertyValue(const ActorValueInfo& arActorValue) const throw();

    void* vfptr;
    void* pProperties;
};

class TESRace
{
public:
    char pad00[0xa8];
    BGSPropertySheet PropertySheet;
};

class TESActorBaseData
{
public:
    unsigned short GetLevel() const throw();

    char pad00[0x1a0 - 0x68];
};

namespace NPCAutoCalc
{
    class AVWeightPairPool
    {
    public:
        char Attributes[0x20];
        char Skills[0x20];
    };
    AVWeightPairPool* GetAVWeightPairPool() throw();
}

struct NPC_DATA
{
    short sHealth;
    short sActionPoints;
};

struct WeightedAttributeList
{
    void* pHead;
};

extern int NPCAutoCalc_Initialize(WeightedAttributeList* apList, void* apPool, ActorValueInfo* apActorValue, TESClass* apClass) throw();
extern void NPCAutoCalc_DistributePoints(void* apNPC, int aiLevel, WeightedAttributeList* apList, int aiCount, int aiTotal, int aiValue) throw();

extern int iAVDAutoCalcSkillMaxCache, iAVDSkillStartCache, iAVDAutoCalcSkillMax_uValue_str, iAVDSkillStart_uValue_str, iAVDhmsLevelUp_uValue_str;
extern float fPCHealthLevelBonus_uValue_str, fNPCHealthLevelBonus_uValue_str;

class TESNPC
{
public:
    virtual ~TESNPC();
    void AutoCalcSkillsAttributes();

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    char pad18[0x68 - 0x18];
    TESActorBaseData ActorData;         // +0x068
    BGSPropertySheet PropertySheet;     // +0x1a0
    void* pRaceFormVtable;              // +0x1b0
    TESRace* pFormRace;                 // +0x1b8
    char pad1c0[0x238 - 0x1c0];
    NPC_DATA data;                      // +0x238
    TESClass* pCl;                      // +0x240
};

// src: PC_PDB_2019 0x1405badf0
void TESNPC::AutoCalcSkillsAttributes()
{
    ScopedMemoryContext scope(0x65);
    NPCAutoCalc::AVWeightPairPool* pool = NPCAutoCalc::GetAVWeightPairPool();
    TESRace* race = pFormRace;
    TESClass* npcClass = pCl;
    iAVDAutoCalcSkillMaxCache = iAVDAutoCalcSkillMaxCache < 0 ? iAVDAutoCalcSkillMax_uValue_str : iAVDAutoCalcSkillMaxCache;
    iAVDSkillStartCache = iAVDSkillStartCache < 0 ? iAVDSkillStart_uValue_str : iAVDSkillStartCache;
    int level = ActorData.GetLevel() - 1;
    int levelHealth = (int)(level * (uiFormID == 7 ? fPCHealthLevelBonus_uValue_str : fNPCHealthLevelBonus_uValue_str));

    int raceHealth = race ? (short)race->PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) : 0;
    data.sHealth = (short)PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) + raceHealth + levelHealth;

    int raceActionPoints = race ? (short)race->PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints) : 0;
    data.sActionPoints = (short)PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints) + raceActionPoints;

    WeightedAttributeList weightedAttributeList;
    weightedAttributeList.pHead = 0;
    int total = NPCAutoCalc_Initialize(&weightedAttributeList, pool->Attributes, BSTSingletonImplicit<ActorValue>::QInstance().pHealth, npcClass);
    total += NPCAutoCalc_Initialize(&weightedAttributeList, pool->Skills, BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints, npcClass);
    NPCAutoCalc_DistributePoints(this, level, &weightedAttributeList, 3, total, iAVDhmsLevelUp_uValue_str);
}
}   // namespace ns_TESNPC_AutoCalcSkillsAttributes

// @f4 0x1405bafe0
namespace ns_TESNPC_ModAutoCalcActorValue {
struct ActorValueInfo;

// Singleton of actor values returned by BSTSingletonImplicit<ActorValue>::QInstance.
struct ActorValueSingleton {
    char reserved0[8];
    const ActorValueInfo* pACTION_POINTS; // +0x08
    char reserved1[0xC8];
    const ActorValueInfo* pHEALTH; // +0xD8
};

// src: PDB 1.10.155
// Auto-calculated actor value fields in the NPC record.
struct TESNPCData {
    char reserved0[0x238];
    short sAutoCalcHealth; // +0x238
    short sAutoCalcActionPoints; // +0x23A
};

struct TESNPC {
    TESNPCData data;
};

// src: PDB 1.10.155
extern "C" ActorValueSingleton* BSTSingletonImplicit_ActorValue_QInstance();

// src: PDB 1.10.155 - TESNPC::ModAutoCalcActorValue
__int64 TESNPC_ModAutoCalcActorValue(TESNPC* pNpc, const ActorValueInfo* arInfo, int aiAmount, bool* abCapped)
{
    *abCapped = false;
    if (aiAmount > 0)
    {
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pHEALTH)
        {
            pNpc->data.sAutoCalcHealth += aiAmount;
            return 0;
        }
        if (arInfo == BSTSingletonImplicit_ActorValue_QInstance()->pACTION_POINTS)
            pNpc->data.sAutoCalcActionPoints += aiAmount;
    }
    return 0;
}
}   // namespace ns_TESNPC_ModAutoCalcActorValue

// @f4 0x1405bb060
namespace ns_TESNPC_GetActorValue {
struct Actor
{
    char pad00[0x16e];
    uint8_t flags;                  // 0x16e
};

struct Globals
{
    char pad00[8];
    Actor* second;        // 0x08
    char pad10[0xd8 - 0x10];
    Actor* first;         // 0xd8
};

class Base
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual bool Check();           // 0x260
};

struct Flags
{
    bool IsSet() const { return (flags >> 3) & 1; }
    uint32_t flags;
};

Globals* BSTSingletonImplicit_ActorValue_QInstance();
float BGSPropertySheet_GetPropertyValue(void* part, Actor* actor);

class Sub
{
public:
    float TESNPC_GetActorValue(Actor* actor);
    float TESActorBase_GetActorValue(Actor* actor);

    char pad00[0x88];
    char* part88;                   // 0x88
    char pad90[0x108 - 0x90];
    int16_t value108;               // 0x108
    int16_t value10a;               // 0x10a
    char pad10c[4];
    char* part110;                  // 0x110
};

float Sub::TESNPC_GetActorValue(Actor* actor)
{
    Base* base = (Base*)((char*)this - 0x130);
    if (base->Check() && (actor->flags & 1))
    {
        if (actor == BSTSingletonImplicit_ActorValue_QInstance()->first)
            return (float)value108;
        if (actor == BSTSingletonImplicit_ActorValue_QInstance()->second)
            return (float)value10a;
        return 0.0f;
    }
    float result = TESActorBase_GetActorValue(actor);
    Flags* f = (Flags*)((char*)this - 0x120);
    if (f->IsSet())
    {
        if (part88)
            result += BGSPropertySheet_GetPropertyValue(part88 + 0xa8, actor);
        if (part110)
            result += BGSPropertySheet_GetPropertyValue(part110 + 0x58, actor);
    }
    return result;
}
}   // namespace ns_TESNPC_GetActorValue

// @f4 0x1405bb160
namespace ns_TESNPC_SetActorValue {
struct Cls {
    void* vtable;
};

extern "C" void TESNPC_SetActorValue(Cls* self, uint8_t* arg)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn20)(Cls*);
    reinterpret_cast<Fn20>(vt[4])(self);
    if (*reinterpret_cast<uint32_t*>(arg + 0x170) != 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x130;
        void** vt2 = *reinterpret_cast<void***>(p);
        typedef void (*Fn68)(uint8_t*, int);
        reinterpret_cast<Fn68>(vt2[13])(p, 0x200);
    }
}
}   // namespace ns_TESNPC_SetActorValue

// @f4 0x1405bb1b0
namespace ns_TESNPC_GetTextForParsedSubTag {
uint64_t TESForm_GetTextForParsedSubTag();
uint64_t TESNPC_GetShortName();
uint64_t TESActorBase_GetSex();
uint64_t TESFullName_GetFullName_TESForm(uint64_t);

extern uint64_t PronounSubTag;
extern uint64_t PronounObjSubTag;
extern uint64_t PronounPosSubTag;
extern uint64_t PronounPosObjSubTag;
extern uint64_t PronounRefSubTag;
extern uint64_t PronounIntSubTag;
extern uint64_t RaceSubTag;
extern uint64_t GenderSubTag;
extern uint64_t ShortNameSubTag;
extern uint64_t sGenderFemale_uValue_str;
extern uint64_t sGenderMale_uValue_str;
extern uint64_t sPronounIntFemale_uValue_str;
extern uint64_t sPronounIntMale_uValue_str;
extern uint64_t sPronounRefFemale_uValue_str;
extern uint64_t sPronounRefMale_uValue_str;
extern uint64_t sPronounPosObjFemale_uValue_str;
extern uint64_t sPronounPosObjMale_uValue_str;
extern uint64_t sPronounPosFemale_uValue_str;
extern uint64_t sPronounPosMale_uValue_str;
extern uint64_t sPronounObjFemale_uValue_str;
extern uint64_t sPronounObjMale_uValue_str;
extern uint64_t sPronounFemale_uValue_str;
extern uint64_t sPronounMale_uValue_str;

uint64_t TESNPC_GetTextForParsedSubTag(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value71 = PronounSubTag;
    if (!(value41 != value71)) {
        const uint64_t callResult161 = TESActorBase_GetSex();
        const uint64_t value211 = sPronounFemale_uValue_str;
        const uint64_t value301 = sPronounMale_uValue_str;
        result = (static_cast<uint32_t>(callResult161) == 0) ? value301 : value211;
    } else {
        const uint64_t value461 = PronounObjSubTag;
        if (!(value41 != value461)) {
            const uint64_t callResult551 = TESActorBase_GetSex();
            const uint64_t value601 = sPronounObjFemale_uValue_str;
            const uint64_t value691 = sPronounObjMale_uValue_str;
            result = (static_cast<uint32_t>(callResult551) == 0) ? value691 : value601;
        } else {
            const uint64_t value851 = PronounPosSubTag;
            if (!(value41 != value851)) {
                const uint64_t callResult941 = TESActorBase_GetSex();
                const uint64_t value991 = sPronounPosFemale_uValue_str;
                const uint64_t value1081 = sPronounPosMale_uValue_str;
                result = (static_cast<uint32_t>(callResult941) == 0) ? value1081 : value991;
            } else {
                const uint64_t value1241 = PronounPosObjSubTag;
                if (!(value41 != value1241)) {
                    const uint64_t callResult1331 = TESActorBase_GetSex();
                    const uint64_t value1381 = sPronounPosObjFemale_uValue_str;
                    const uint64_t value1471 = sPronounPosObjMale_uValue_str;
                    result = (static_cast<uint32_t>(callResult1331) == 0) ? value1471 : value1381;
                } else {
                    const uint64_t value1631 = PronounRefSubTag;
                    if (!(value41 != value1631)) {
                        const uint64_t callResult1721 = TESActorBase_GetSex();
                        const uint64_t value1771 = sPronounRefFemale_uValue_str;
                        const uint64_t value1861 = sPronounRefMale_uValue_str;
                        result = (static_cast<uint32_t>(callResult1721) == 0) ? value1861 : value1771;
                    } else {
                        const uint64_t value2021 = PronounIntSubTag;
                        if (!(value41 != value2021)) {
                            const uint64_t callResult2111 = TESActorBase_GetSex();
                            const uint64_t value2161 = sPronounIntFemale_uValue_str;
                            const uint64_t value2251 = sPronounIntMale_uValue_str;
                            result = (static_cast<uint32_t>(callResult2111) == 0) ? value2251 : value2161;
                        } else {
                            const uint64_t value2411 = RaceSubTag;
                            if (!(value41 != value2411)) {
                                const uint64_t value2501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1b8);
                                const uint64_t callResult2571 = TESFullName_GetFullName_TESForm(value2501);
                                result = callResult2571;
                            } else {
                                const uint64_t value2701 = GenderSubTag;
                                if (!(value41 != value2701)) {
                                    const uint64_t callResult2791 = TESActorBase_GetSex();
                                    const uint64_t value2841 = sGenderFemale_uValue_str;
                                    const uint64_t value2931 = sGenderMale_uValue_str;
                                    result = (static_cast<uint32_t>(callResult2791) == 0) ? value2931 : value2841;
                                } else {
                                    const uint64_t value3091 = ShortNameSubTag;
                                    if (!(value41 != value3091)) {
                                        const uint64_t callResult3181 = TESNPC_GetShortName();
                                        result = callResult3181;
                                    } else {
                                        const uint64_t callResult3311 = TESForm_GetTextForParsedSubTag();
                                        result = callResult3311;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetTextForParsedSubTag

// @f4 0x1405bb310
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESNPC_SaveGame {
// src: PC_PDB_2019 0x1405bb310
#define NIPOINT3COPY_SPECIAL_MEMBERS

enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;

    void ExpandBuffer(uint32_t auiNewSize);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiStartPos);
    void SaveFormID(const TESForm* apForm, uint32_t auiStartPos = 0);
    void SaveVariableSizedValue(uint32_t auiValue);

    template <typename T>
    void SaveData(const T* apData, uint32_t auiSize = sizeof(T), uint32_t auiStartPos = 0) {
        if (auiSize == sizeof(T) && auiStartPos == 0) {
            T kData = *apData;
            uint32_t uiNewPos = uiBufferPosition + sizeof(T);
            if (uiNewPos > uiBufferSize) {
                ExpandBuffer(uiNewPos);
            }
            *reinterpret_cast<T*>(pBuffer + uiBufferPosition) = kData;
            uiBufferPosition = uiNewPos;
        } else {
            SaveDataEndian(apData, auiSize, sizeof(T), auiStartPos);
        }
    }
};

#pragma pack(push, 1)
struct BGSSaveFormHeader {
    uint8_t cFormID[3];
    uint32_t uiChangeFlags;
    uint8_t cType;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormHeader kHeader;

    bool HasChangeFlag(uint32_t auiBit) const {
        return ((kHeader.uiChangeFlags >> auiBit) & 1u) != 0;
    }
};

struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

namespace BGSCharacterTint {
    namespace Template {
        class Groups;
    }

    class Entries {
    public:
        uint8_t cPad00[0x10];
        uint32_t uiSize;

        void SaveGame(const Template::Groups& arGroups, BGSSaveFormBuffer* apBuffer) const;
    };
}

class TESRace : public TESForm {
public:
    struct FaceRelatedData {
        BGSCharacterTint::Template::Groups* pTintGroups;
    };

    uint8_t cPad20[0x698 - sizeof(TESForm)];
    FaceRelatedData* pFaceRelatedData[2];
};

struct MorphSliderMap {
    struct Entry {
        uint32_t uiKey;
        float fVal;
        Entry* pNext;
    };

    struct iterator {
        Entry* pCur;
        Entry* pEnd;

        iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd) {}

        iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        const Entry& operator*() const {
            return *pCur;
        }

        bool operator!=(const iterator& arOther) const {
            return pCur != arOther.pCur;
        }
        void SkipEmpty() {
            while (pCur < pEnd && !pCur->pNext && Step(pCur)) {}
        }
    };

    uint8_t cPad00[0x0c];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint8_t cPad14[0x14];
    Entry* pEntries;

        static bool Step(Entry*& rpCur) { ++rpCur; return true; }
    iterator begin() const {
        Entry* pCur = 0;
        Entry* pEnd = 0;
        if (pEntries) {
            pCur = pEntries;
            pEnd = pEntries + uiSize;
            while (pCur < pEnd && !pCur->pNext && Step(pCur)) {}
        }
        return iterator(pCur, pEnd);
    }

    iterator end() const {
        if (pEntries) {
            return iterator(pEntries + uiSize, pEntries + uiSize);
        }
        return iterator(0, 0);
    }
};

struct MorphRegionMap {
    struct SaveMorphFunctor {
        BGSSaveFormBuffer** ppBuffer;
    };

    struct TableKernel {
        uint32_t uiPad0;
        uint32_t uiSize;
        uint32_t uiFreeCount;

        void BSTScatterTableBase_ForEachImpl_lambda_4623e97c(const SaveMorphFunctor& arFunc) const;
    };

    uint64_t ullPad00;
    TableKernel kTable;
};

class TESActorBase : public TESForm {
public:
    uint8_t cPad20[0x70 - sizeof(TESForm)];
    uint8_t cActorBaseFlags;
    uint8_t cPad71[0x1b8 - 0x71];

    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
    SEX GetSex() const;
};

struct FloatConstIterator {
    const float* pCur;
    FloatConstIterator(const float* apCur) : pCur(apCur) {}
    const float& operator*() const { return *pCur; }
    FloatConstIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const FloatConstIterator& arOther) const { return pCur != arOther.pCur; }
};

struct FloatArray : BSTArray<float, BSTArrayHeapAllocator> {
        FloatConstIterator begin() const {
        const float* p = 0;
        if (size != 0) {
            p = static_cast<const float*>(data);
        }
        return FloatConstIterator(p);
    }
    FloatConstIterator end() const {
        const float* p = 0;
        if (size != 0) {
            p = static_cast<const float*>(data) + size;
        }
        return FloatConstIterator(p);
    }
};

class TESNPC : public TESActorBase {
public:
    struct HeadRelatedData {
        TESForm* pHairColor;
        TESForm* pFaceDetails;
        TESForm* pFaceTextureSet;
    };

    TESRace* pRace;
    uint8_t cPad1c0[0x238 - 0x1c0];
    uint8_t cUnk238[8];
    TESForm* pClass;
    HeadRelatedData* pHeadRelatedData;
    uint8_t cPad250[0x268 - 0x250];
    TESRace* pOriginalRace;
    uint8_t cPad270[0x278 - 0x270];
    NiPoint3 kMorphWeight;
    uint8_t cPad284[0x2b0 - 0x284];
    TESForm* pDefaultOutfit;
    TESForm* pSleepOutfit;
    uint8_t cPad2c0[0x2d0 - 0x2c0];
    TESForm** ppHeadParts;
    FloatArray* pFaceMorphs;
    MorphRegionMap* pMorphRegionData;
    uint8_t cNumHeadParts;
    uint8_t cPad2e9;
    uint8_t cTintR;
    uint8_t cTintG;
    uint8_t cTintB;
    uint8_t cTintA;
    uint8_t cPad2ee[0x2f8 - 0x2ee];
    MorphSliderMap* pMorphSliderValues;
    BGSCharacterTint::Entries* pTintEntries;

    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
};

void TESNPC::SaveGame(BGSSaveFormBuffer* apBuffer) {
    TESActorBase::SaveGame(apBuffer);

    if (apBuffer->HasChangeFlag(24)) {
        uint8_t cFemale = cActorBaseFlags & 1;
        apBuffer->SaveData(&cFemale);
    }

    if (apBuffer->HasChangeFlag(9)) {
        apBuffer->SaveData(cUnk238, 8, 0);
    }

    if (apBuffer->HasChangeFlag(10)) {
        apBuffer->SaveFormID(pClass, 0);
    }

    if (apBuffer->HasChangeFlag(25)) {
        apBuffer->SaveFormID(pRace, 0);
        apBuffer->SaveFormID(pOriginalRace, 0);
    }

    if (apBuffer->HasChangeFlag(11)) {
        if (pHeadRelatedData) {
            bool bHas = true;
            apBuffer->SaveData(&bHas);
            apBuffer->SaveFormID(pHeadRelatedData->pHairColor, 0);
            apBuffer->SaveFormID(pHeadRelatedData->pFaceDetails, 0);

            NiColorA kColor;
            kColor.r = static_cast<float>(cTintR) * (1.0f / 255.0f);
            kColor.g = static_cast<float>(cTintG) * (1.0f / 255.0f);
            kColor.b = static_cast<float>(cTintB) * (1.0f / 255.0f);
            kColor.a = static_cast<float>(cTintA) * (1.0f / 255.0f);

            uint32_t uiColor =
                (static_cast<uint8_t>(static_cast<uint32_t>(kColor.b * 255.0f)) |
                (static_cast<uint32_t>(kColor.a * 255.0f) << 8));
            uiColor = (uiColor << 8) | static_cast<uint8_t>(static_cast<uint32_t>(kColor.g * 255.0f));
            uiColor = (uiColor << 8) | static_cast<uint8_t>(static_cast<uint32_t>(kColor.r * 255.0f));
            apBuffer->SaveData(&uiColor);

            apBuffer->SaveFormID(pHeadRelatedData->pFaceTextureSet, 0);
        } else {
            bool bHas = false;
            apBuffer->SaveData(&bHas);
        }

        apBuffer->SaveVariableSizedValue(cNumHeadParts);
        for (uint32_t i = 0; i < cNumHeadParts; ++i) {
            apBuffer->SaveFormID(ppHeadParts[i], 0);
        }

        bool bHasMorphs = (pMorphSliderValues != 0 && (pMorphSliderValues->uiSize - pMorphSliderValues->uiFreeCount) != 0);
        apBuffer->SaveData(&bHasMorphs);
        if (bHasMorphs) {
            uint32_t uiCount = pMorphSliderValues->uiSize - pMorphSliderValues->uiFreeCount;
            apBuffer->SaveData(&uiCount);
                        for (MorphSliderMap::iterator kIt = pMorphSliderValues->begin(), kEnd = pMorphSliderValues->end(); kIt != kEnd; ++kIt) {
                uint32_t uiKey = kIt.pCur->uiKey;
                float fVal = kIt.pCur->fVal;
                apBuffer->SaveData(&uiKey);
                apBuffer->SaveData(&fVal);
            }
        }

        uint32_t uiRegionCount = pMorphRegionData ? (pMorphRegionData->kTable.uiSize - pMorphRegionData->kTable.uiFreeCount) : 0;
        apBuffer->SaveData(&uiRegionCount);
        if (uiRegionCount) {
            MorphRegionMap::SaveMorphFunctor kFunc = { &apBuffer };
            pMorphRegionData->kTable.BSTScatterTableBase_ForEachImpl_lambda_4623e97c(kFunc);
        }

                BGSCharacterTint::Template::Groups* pGroups = 0;
        if (pTintEntries && pTintEntries->uiSize != 0) {
            TESRace* pCurRace = pRace;
            if (pCurRace) {
                TESRace::FaceRelatedData* pFace = pCurRace->pFaceRelatedData[GetSex()];
                if (pFace) {
                    pGroups = pFace->pTintGroups;
                }
            }
        }
        if (pGroups) {
            pTintEntries->SaveGame(*pGroups, apBuffer);
        } else {
            uint32_t uiZero = 0;
            apBuffer->SaveData(&uiZero);
        }
    }

    if (apBuffer->HasChangeFlag(14)) {
        uint32_t uiTmp = pFaceMorphs ? pFaceMorphs->size : 0;
        uint32_t uiCount = uiTmp;
        apBuffer->SaveData(&uiCount);
        if (uiCount) {
                        for (float fVal : *pFaceMorphs) {
                apBuffer->SaveData(&fVal);
            }
        }
        apBuffer->SaveData(&kMorphWeight);
    }

    if (apBuffer->HasChangeFlag(12)) {
        apBuffer->SaveFormID(pDefaultOutfit, 0);
    }

    if (apBuffer->HasChangeFlag(13)) {
        apBuffer->SaveFormID(pSleepOutfit, 0);
    }
}
}   // namespace ns_TESNPC_SaveGame
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1405bcb90
namespace ns_TESNPC_SaveSharedPlayerData {
class TESForm;
namespace BSStreamer {
class ScrapStreamer {
public:
  char storage[0x10];
  unsigned char *cursor;
  template<class T> void Write(T value) {
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(T); ++i) {
      *cursor = *bytes++;
      ++cursor;
    }
  }
};
class BGSFormStreamer : public ScrapStreamer {
public:
  void WriteForm(const TESForm *apForm);
};
}

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct ScatterTable {
  unsigned indexMask, capacity, freeCount;
  unsigned size() const { return capacity - freeCount; }
};
struct SliderMap {
  void *allocator;
  ScatterTable table;
};

struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned uiSize() const { return size; }
  struct iterator {
    float *ptr;
    explicit iterator(float *p) : ptr(p) {}
    float &operator*() const { return *ptr; }
    bool operator!=(const iterator &other) const { return ptr != other.ptr; }
    iterator &operator++() { ++ptr; return *this; }
  };
  iterator begin() const { float *r = 0; if (size) r = static_cast<float *>(data); return iterator(r); }
  iterator end() const { float *r = 0; if (size) r = static_cast<float *>(data) + size; return iterator(r); }

};

class TESNPC;
class BGSCharacterTint {
public:
  class Template {
  public:
    class Groups;
  };
  class Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    void SaveToBuffer(const Template::Groups &arTemplate, BSStreamer::ScrapStreamer &arStreamer) const;
  };
};

struct TintTemplate {
  BGSCharacterTint::Template::Groups *groups;
};
class TESRace {
public:
  char pad[0x698];
  TintTemplate *tintTemplates[2];
};

struct HeadRelatedData {
  TESForm *pHairColor;
  TESForm *pFaceTexture;
  TESForm *pHeadTexture;
};

struct SaveClosure { BSStreamer::BGSFormStreamer &streamer; explicit SaveClosure(BSStreamer::BGSFormStreamer &s) : streamer(s) {} };
extern void BSTScatterTableBase_ForEachImpl_lambda_14cb63bb(ScatterTable *, const SaveClosure &);
extern void BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88(ScatterTable *, const SaveClosure &);
enum SEX { MALE = 0, FEMALE = 1 };

class TESActorBase {
public:
  char actorComponents[0x70];
  unsigned actorFlags;
  char pad74[0x1b8 - 0x74];
};
struct ColorF {
  float r, g, b, a;
};
static __forceinline unsigned PackColor(float r, float g, float b, float a) {
  return (((((unsigned)(a * 255.0f) << 8) | (unsigned char)(unsigned)(b * 255.0f)) << 8) | (unsigned char)(unsigned)(g * 255.0f)) << 8 | (unsigned char)(unsigned)(r * 255.0f);
}

class TESNPC : public TESActorBase {
public:
  void SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const;
  SEX GetSex();
  TESRace *pRace;
  char pad1c0[0x238 - 0x1c0];
  unsigned char data[8];
  TESForm *pCl;
  HeadRelatedData *pHeadRelatedData;
  char pad250[0x268 - 0x250];
  TESForm *pOriginalRace;
  char pad270[8];
  NiPoint3 MorphWeight;
  char pad284[0x2b0 - 0x284];
  TESForm *pDefOutfit;
  TESForm *pSleepOutfit;
  char pad2c0[0x2d0 - 0x2c0];
  TESForm **pHeadPartsA;
  FloatArray *pMorphRegionSliderValuesA;
  SliderMap *pFacialBoneRegionSliderValues;
  unsigned char uiNumHeadParts;
  unsigned char ucSoundLevel;
  unsigned char uiBodyTintColorR;
  unsigned char uiBodyTintColorG;
  unsigned char uiBodyTintColorB;
  unsigned char uiBodyTintColorA;
  char pad2ee[2];
  char pad2f0[8];
  SliderMap *pMorphSliderValues;
  BGSCharacterTint::Entries *pTintingData;
};

// src: PC_PDB_2019 0x1405bcb90
void TESNPC::SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const {
  arStreamer.Write(bool(actorFlags & 1));
  if (pHeadRelatedData) {
    arStreamer.Write(true);
    arStreamer.WriteForm(pHeadRelatedData->pHairColor);
    ColorF color = {uiBodyTintColorR * 0.003921569f, uiBodyTintColorG * 0.003921569f,
                    uiBodyTintColorB * 0.003921569f, uiBodyTintColorA * 0.003921569f};
    arStreamer.Write(PackColor(color.r, color.g, color.b, color.a));
    arStreamer.WriteForm(pHeadRelatedData->pHeadTexture);
  } else {
    arStreamer.Write(false);
  }
  arStreamer.Write(uiNumHeadParts);
  for (unsigned i = 0; i < uiNumHeadParts; ++i)
    arStreamer.WriteForm(pHeadPartsA[i]);

  bool hasSliders = pMorphSliderValues && pMorphSliderValues->table.size() != 0;
  arStreamer.Write(hasSliders);
  if (hasSliders) {
    arStreamer.Write(pMorphSliderValues->table.size());
    BSTScatterTableBase_ForEachImpl_lambda_14cb63bb(&pMorphSliderValues->table, SaveClosure(arStreamer));
  }
  unsigned uifacialBoneRegionDataCount = pFacialBoneRegionSliderValues ? pFacialBoneRegionSliderValues->table.size() : 0;
  arStreamer.Write(uifacialBoneRegionDataCount);
  if (uifacialBoneRegionDataCount) {
    BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88(&pFacialBoneRegionSliderValues->table, SaveClosure(arStreamer));
  }
  TESRace *race;
  if (pTintingData && pTintingData->size && (race = pRace)) {
    TintTemplate *tint = race->tintTemplates[const_cast<TESNPC *>(this)->GetSex()];
    if (tint && tint->groups) {
      pTintingData->SaveToBuffer(*tint->groups, arStreamer);
      goto afterTint;
    }
  }
  arStreamer.Write(0u);
afterTint:
  unsigned uinumScales = pMorphRegionSliderValuesA ? pMorphRegionSliderValuesA->size : 0;
  arStreamer.Write(uinumScales);
  if (uinumScales)
    for (float scale : *pMorphRegionSliderValuesA)
      arStreamer.Write(scale);
  arStreamer.Write(MorphWeight);
}
}   // namespace ns_TESNPC_SaveSharedPlayerData

// @f4 0x1405bda10
namespace ns_TESNPC_FindInFileFast {
class Actor;

bool TESFile_OpenTES(Actor* actor, void* arg1, void* arg2);
bool TESFile_SetOffset(Actor* actor, uint32_t value);
uint32_t TESFile_GetTESForm(Actor* actor);

extern uint8_t formEnumString_45_cFormID;

class Actor
{
public:
    char unk000[0x2a8];
    uint32_t ownerFormID;  // 2A8
};

class Owner
{
public:
    bool IsEligibleActor(Actor* actor);

    char unk000[0x14];
    uint32_t formID;     // 014
    char unk018[0x248];
    uint32_t required;   // 260
};

// src: reasoned name (checks that the actor passes every requirement and belongs to this form)
bool Owner::IsEligibleActor(Actor* actor)
{
    if (actor && required && TESFile_OpenTES(actor, 0, 0) && TESFile_SetOffset(actor, required) &&
        TESFile_GetTESForm(actor) == formEnumString_45_cFormID && actor->ownerFormID == formID)
        return true;
    return false;
}
}   // namespace ns_TESNPC_FindInFileFast

// @f4 0x1405bda90
namespace ns_TESNPC_ApplyChangesToTemplatedNPCs {
uint64_t TESDataHandler_ForEachFormOfType_lambda_3e80dd2d(uint64_t, uint32_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;

uint64_t TESNPC_ApplyChangesToTemplatedNPCs(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    const uint64_t callResult1 = TESDataHandler_ForEachFormOfType_lambda_3e80dd2d(value2, 0x2d, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_TESNPC_ApplyChangesToTemplatedNPCs

// @f4 0x1405bdac0
namespace ns_TESNPC_ComputePackage {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

class Actor;

// src: PC_PDB_2019 (TESPackage, 200 bytes)
class TESPackage : public TESForm
{
public:
    bool QualifyAsCurrentPackage(Actor* apActor);
};

// src: PC_PDB_2019 (BGSListForm, 72 bytes: ArrayOfForms at 0x20)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> ArrayOfForms;
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC
{
public:
    TESPackage* ComputePackage(Actor* apActor, BGSListForm* apFormList);
};

// Finds the first package in a list that qualifies as the actor's current package.
struct FindCurrentPackageFunctor
{
    Actor* pActor;
    TESPackage* pPackage;

    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        TESPackage* pCurrent = static_cast<TESPackage*>(apForm);
        if (pCurrent && pCurrent->QualifyAsCurrentPackage(pActor))
        {
            pPackage = pCurrent;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1405bdac0
TESPackage* TESNPC::ComputePackage(Actor* apActor, BGSListForm* apFormList)
{
    TESPackage* pPackage = 0;
    if (apFormList)
    {
        FindCurrentPackageFunctor kFunctor = { apActor, 0 };
        apFormList->ArrayOfForms.ForEach(kFunctor);
        pPackage = kFunctor.pPackage;
    }
    return pPackage;
}
}   // namespace ns_TESNPC_ComputePackage

// @f4 0x1405bdb50
namespace ns_TESNPC_FreeTintingData {
// src: PC_PDB_2019 0x1405bdb50 (declaration types; members are read and written at byte offsets)

extern uint8_t BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(uint8_t*);
int32_t TESActorBase_GetSex(uint8_t*);
uint8_t TESFile_GetCompileIndex(uint8_t*);
uint8_t* TESForm_GetFile(uint8_t*, int32_t);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void BGSCharacterTint_Entries_MakeContiguous(uint8_t*, uint8_t*);
void BGSCharacterTint_Entries_Clear(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSTArrayBase_ctor(uint8_t*);
void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_ctor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);

void TESNPC_FreeTintingData(uint8_t* self, bool a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint8_t* v8;
    uint64_t v9;
    uint64_t v10;
    uint8_t* v11;
    uint64_t v12;
    uint8_t* v13;
    uint64_t v14;
    uint8_t* v15;
    uint64_t v16;
    uint64_t v17;
    uint8_t* v18;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint8_t r4;
    bool r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0xe) & (uint8_t)0x1) != (uint8_t)0x0)) {
        if ((*(uint64_t*)(self + 0x300) != (uint64_t)0)) {
            BGSCharacterTint_Entries_Clear((uint8_t*)*(uint64_t*)(self + 0x300));
            v1 = (uint8_t*)(uint32_t)(uint8_t)a1;
        } else {
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            r0 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)(0 + 0x18), 0, false);
            if (((uint64_t)r0 != (uint64_t)0)) {
                BSTArrayHeapAllocator_ctor(r0);
                BSTArrayBase_ctor((r0 + 0x10));
                if ((*(uint64_t*)(r0) != (uint64_t)0)) {
                    *(uint32_t*)(r0 + 0x10) = 0;
                }
                *(uint32_t*)(r0 + 0x10) = 0;
                v0 = r0;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(self + 0x300) = (uint64_t)v0;
            v1 = v0;
        }
        t1 = *(uint64_t*)(self + 0x1b8);
        if ((t1 != (uint64_t)0)) {
            r2 = TESActorBase_GetSex(self);
            if ((*(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698) != (uint64_t)0)) {
                v2 = *(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698);
                v3 = *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698));
            } else {
                v2 = (uint64_t)0;
                v3 = 0;
            }
            v4 = t1;
            v5 = v3;
        } else {
            v4 = (uint64_t)0;
            v5 = 0;
        }
        BGSCharacterTint_Entries_MakeContiguous((uint8_t*)*(uint64_t*)(self + 0x300), (uint8_t*)v5);
        return;
    } else {
        r3 = TESForm_GetFile(self, (int32_t)((uint32_t)a1 | 0xffffffffu));
        if (((uint8_t)(uint8_t)a1 != (uint8_t)0x0)) {
            if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x70) >> (uint8_t)0x2) & (uint8_t)0x1) == (uint8_t)0x0)) {
                if ((BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str != (uint8_t)0x0)) {
                    r4 = TESFile_GetCompileIndex(r3);
                    if ((r4 != (uint8_t)0x0)) {
                        r5 = BSGameDataSystemUtility_IsDLCMasterOrCCFile((r3 + 0x70));
                        if (((uint8_t)r5 != (uint8_t)0x0)) {
                            t6 = *(uint64_t*)(self + 0x300);
                            if ((t6 != (uint64_t)0)) {
                                BGSCharacterTint_Entries_Clear((uint8_t*)t6);
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t6) != (uint64_t)0)) {
                                    BSTArrayHeapAllocator_Deallocate((uint8_t*)t6);
                                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x10) = 0;
                                }
                                BSTArrayBase_dtor((uint8_t*)(t6 + (uint64_t)0x10));
                                BSTArrayHeapAllocator_dtor((uint8_t*)t6);
                                if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                                }
                                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t6, false);
                                v6 = t6;
                            } else {
                                v6 = (uint64_t)0;
                            }
                            *(uint64_t*)(self + 0x300) = (uint64_t)0;
                            v7 = v6;
                            v8 = 0;
                        } else {
                            v7 = (uint64_t)(uint32_t)(uint8_t)a1;
                            v8 = r3;
                        }
                        v10 = v7;
                        v11 = v8;
                    } else {
                        t7 = *(uint64_t*)(self + 0x300);
                        if ((t7 != (uint64_t)0)) {
                            BGSCharacterTint_Entries_Clear((uint8_t*)t7);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t7) != (uint64_t)0)) {
                                BSTArrayHeapAllocator_Deallocate((uint8_t*)t7);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t7 + 0x10) = 0;
                            }
                            BSTArrayBase_dtor((uint8_t*)(t7 + (uint64_t)0x10));
                            BSTArrayHeapAllocator_dtor((uint8_t*)t7);
                            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t7, false);
                            v9 = t7;
                        } else {
                            v9 = (uint64_t)0;
                        }
                        *(uint64_t*)(self + 0x300) = (uint64_t)0;
                        v10 = v9;
                        v11 = 0;
                    }
                    v12 = v10;
                    v13 = v11;
                } else {
                    v12 = (uint64_t)(uint32_t)(uint8_t)a1;
                    v13 = r3;
                }
                v14 = v12;
                v15 = v13;
            } else {
                v14 = (uint64_t)(uint32_t)(uint8_t)a1;
                v15 = r3;
            }
            v17 = v14;
            v18 = v15;
        } else {
            t8 = *(uint64_t*)(self + 0x300);
            if ((t8 != (uint64_t)0)) {
                BGSCharacterTint_Entries_Clear((uint8_t*)t8);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t8) != (uint64_t)0)) {
                    BSTArrayHeapAllocator_Deallocate((uint8_t*)t8);
                    *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x10) = 0;
                }
                BSTArrayBase_dtor((uint8_t*)(t8 + (uint64_t)0x10));
                BSTArrayHeapAllocator_dtor((uint8_t*)t8);
                if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t8, false);
                v16 = t8;
            } else {
                v16 = (uint64_t)0;
            }
            *(uint64_t*)(self + 0x300) = (uint64_t)0;
            v17 = v16;
            v18 = 0;
        }
        return;
    }
}
}   // namespace ns_TESNPC_FreeTintingData

// @f4 0x1405bdd00
namespace ns_TESNPC_SetTintingData {
class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_ctor(void* allocator) throw();   // the heap allocator's constructor
void BSTArrayBase_ctor(uint32_t* size) throw();    // the array base's constructor

// A list built for a reference (0x18 bytes).
struct DD00List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    __forceinline DD00List()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base.size);
        if (allocator.data) {
            base.size = 0;
        }
        base.size = 0;
    }
};

// What a kind's holder holds first.
struct DD00Holder {
    void* first;   // 00
};

// The owner of the holders: one per kind at +0x698.
struct DD00Owner {
    char unk000[0x698];        // 000
    DD00Holder* holders[1];    // 698
};

// The reference: its owner at +0x1B8 and its list at +0x300.
struct DD00Reference {
    char unk000[0x1B8];        // 000
    DD00Owner* owner;          // 1B8
    char unk1C0[0x140];        // 1C0
    DD00List* list;            // 300
};

int32_t TESActorBase_GetSex(DD00Reference* reference);                                     // the reference's kind
void BGSCharacterTint_Entries_SetEntryData(DD00List* list, void* source, uint16_t unk1, float unk2, uint32_t unk3);  // fills the list
void BGSCharacterTint_Entries_scalar_deleting_dtor(DD00List* list, uint32_t flags);                                  // deletes the list

// src: reasoned name (rebuilds a reference's list; the real name is not known yet).
// When the owner has a holder for the reference's kind: makes the reference's list on first use, fills it from the
// holder's first entry, and deletes it again when it stays empty.
void TESNPC_SetTintingData(DD00Reference* reference, uint16_t unk1, float unk2, uint32_t unk3)
{
    DD00Owner* owner = reference->owner;
    if (!owner) {
        return;
    }
    DD00Holder* holder = owner->holders[TESActorBase_GetSex(reference)];
    if (!holder) {
        return;
    }
    void* first = holder->first;
    if (!first) {
        return;
    }
    if (!reference->list) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(DD00List), 0, false);
        reference->list = memory ? new (memory) DD00List : NULL;
    }
    if (reference->list) {
        BGSCharacterTint_Entries_SetEntryData(reference->list, first, unk1, unk2, unk3);
    }
    if (reference->list && !reference->list->base.size) {
        BGSCharacterTint_Entries_scalar_deleting_dtor(reference->list, 1);
        reference->list = NULL;
    }
}
}   // namespace ns_TESNPC_SetTintingData

// @f4 0x1405bde40
namespace ns_TESNPC_GetTintingTemplate {
extern "C" int32_t TESActorBase_GetSex(void* self);

struct TESNPC {
    uint8_t unk000[0x1b8];
    void* unk1b8;
};

extern "C" void* TESNPC_GetTintingTemplate(TESNPC* self)
{
    void* obj = self->unk1b8;
    if (obj != nullptr) {
        int32_t sex = TESActorBase_GetSex(self);
        void** slot = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + static_cast<int64_t>(sex) * 8 + 0x698);
        void* result = *slot;
        if (result != nullptr) {
            return *reinterpret_cast<void**>(result);
        }
    }
    return nullptr;
}
}   // namespace ns_TESNPC_GetTintingTemplate

// @f4 0x1405bde80
namespace ns_TESNPC_CopyMorphSlidersFrom {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTScatterTableKernel_deadbeef_uint_float[];

extern "C" {
    void MemoryManager_UpdateInitState(void* apBuffer, uint32_t* apFence);
    void* MemoryManager_Allocate(void* apThis, uint64_t aSize, uint32_t aAlign, bool abAligned);
    void MemoryManager_Deallocate(void* apThis, void* apMemory, bool abAligned);
    void BSTScatterTableBase_dtor_uint_float(void* apTable);
    void BSTHashMapBase_CopyTo_float(void* apSource, void* apDest);
}

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

struct Map
{
    char pad0[0xc];
    volatile uint32_t size;
    uint32_t capacity;
    uint32_t f14;
    void* f18;
    char pad20[0x10];
    void* f28;

    Map(void* apInit)
    {
        *(uint64_t*)((char*)this + 0xc) = 0;
        *(uint32_t*)((char*)this + 0x14) = 0;
        *(void**)((char*)this + 0x18) = apInit;
        *(uint64_t*)((char*)this + 0x28) = 0;
    }
};

struct NPC
{
    char pad[0x2f8];
    Map* morphMap;
};

// src: PC_PDB_2019 0x1405bde80
void CopyMorphSlidersFrom(NPC* apThis, const Map* apSource)
{
    if (apSource->size != apSource->capacity)
    {
        void* zero = 0;
        if (!apThis->morphMap)
        {
            MemoryManager& mgr = MemoryManager::GetSingleton();
            void* memory = MemoryManager_Allocate(&mgr, 0x30, 0, false);
            Map* map = memory ? new (memory) Map(BSTScatterTableKernel_deadbeef_uint_float) : (Map*)zero;
            apThis->morphMap = map;
        }
        BSTHashMapBase_CopyTo_float((void*)apSource, apThis->morphMap);
        return;
    }
    Map* old = apThis->morphMap;
    if (old)
    {
        BSTScatterTableBase_dtor_uint_float((char*)old + 8);
        MemoryManager::GetSingleton();
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
        apThis->morphMap = 0;
    }
}
}   // namespace ns_TESNPC_CopyMorphSlidersFrom

// @f4 0x1405bdf80
namespace ns_TESNPC_InitMorphRegionDefinitions {
enum class SkinRegion : uint32_t {
    Head = 0,
    Chest = 1,
    Arm = 2,
    Abdomen = 3,
    LowerBody = 4
};

struct SkinNodeName {
    const char* text;
};

struct SkinRegionEntry {
    SkinNodeName name;
    SkinRegion region;
    SkinRegionEntry* next;
};

struct SkinRegionMap {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const SkinRegionEntry* chainEnd;
    size_t allocatorState;
    SkinRegionEntry* entries;
};

struct SkinNodeKeyPolicy {};

extern SkinRegionMap MorphRegionMap_at_8;

SkinNodeName* BSFixedString_ctor_char(SkinNodeName* name, const char* text);
void BSFixedString_dtor(SkinNodeName* name);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* text, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESNPC(SkinRegionMap* lookup, SkinRegionEntry* entries, uint32_t hash,
                   const SkinNodeName& name, const SkinRegion& region, const SkinNodeKeyPolicy& policy);
void BSTScatterTableBase_Rehash_BODY_MORPH_REGION(SkinRegionMap* lookup);

void TESNPC_InitMorphRegionDefinitions()
{
    SkinNodeName name;

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Head_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Face_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Neck1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Neck_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "chest_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LBreast_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RBreast_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Chest_Rear_Skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Chest_Upper_Skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Neck_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Spine2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "UpperBelly_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Spine2_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Spine1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Belly_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Spine1_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_ForeArm3_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_ForeArm2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_ForeArm1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_UpperTwist2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_UpperFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_UpperTwist1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_UpperArm_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_CollarBone_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LArm_ShoulderFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_ForeArm3_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_ForeArm2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_ForeArm1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_UpperTwist2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_UpperFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_UpperTwist1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_UpperArm_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_CollarBone_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RArm_ShoulderFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LLeg_Calf_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LLeg_Calf_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LLeg_Thigh_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LLeg_Thigh_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LLeg_Thigh_Fat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RLeg_Calf_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RLeg_Calf_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RLeg_Thigh_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "RLeg_Thigh_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = BSFixedString_ctor_char(&detailName, "RLeg_Thigh_Fat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&detailName);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "Pelvis_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = BSFixedString_ctor_char(&detailName, "RButtFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&detailName);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor_char(&name, "LButtFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = BSFixedString_ctor_char(&detailName, "Pelvis_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_TESNPC(&MorphRegionMap_at_8, MorphRegionMap_at_8.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_BODY_MORPH_REGION(&MorphRegionMap_at_8);

        BSFixedString_dtor(&detailName);
    }
}
}   // namespace ns_TESNPC_InitMorphRegionDefinitions

// @f4 0x1405bfdb0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESNPC_GetBodyMorphRegionValue_BSFixedString {
// TESNPC::GetBodyMorphRegionValue (0x1405bfdb0): the NPC's slider value for a named body morph region.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    __forceinline entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey, typename Traits::hash_policy()(kKey)); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// The body regions a morph slider can shape; kCount marks an unknown bone.
enum BODY_MORPH_REGION
{
    kCount = 5
};

class TESNPC
{
public:
    float GetBodyMorphRegionValue(const BSFixedString& arcBoneName) const;

    static void InitMorphRegionDefinitions();

    char cPad000[0x2d8];
    BSTArray<float, BSTArrayHeapAllocator>* pMorphRegionSliderValuesA;   // 2d8
};

// the bone names of the body morph regions
extern BSTHashMap<BSFixedString, BODY_MORPH_REGION> MorphRegionMap;

// src: PC_PDB_2019 0x1405bfdb0
float TESNPC::GetBodyMorphRegionValue(const BSFixedString& arcBoneName) const
{
    const BSFixedString* const& rpBoneName = &arcBoneName;
    if (!MorphRegionMap.QSize())
        InitMorphRegionDefinitions();
    float fValue = 0.0f;
    BSTHashMap<BSFixedString, BODY_MORPH_REGION>::entry_type* pEntry = MorphRegionMap.GetEntry(*rpBoneName);
    if (pEntry)
    {
        BODY_MORPH_REGION eRegion = pEntry->kValue;
        if (eRegion != kCount && pMorphRegionSliderValuesA)
            fValue = (*pMorphRegionSliderValuesA)[eRegion];
    }
    return fValue;
}
}   // namespace ns_TESNPC_GetBodyMorphRegionValue_BSFixedString
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405bfe90
namespace ns_TESNPC_GetBodyMorphRegionValue_BGSCharacterMorph {
struct TargetObject {
    uint8_t unk00[0x2d8];
    float** data_array;
};

extern "C" float TESNPC_GetBodyMorphRegionValue_BGSCharacterMorph(TargetObject* self, uint32_t index)
{
    if (self->data_array != nullptr)
    {
        if (index != 5)
        {
            float* array = self->data_array[0];
            return array[index];
        }
    }

    return 0.0f;
}
}   // namespace ns_TESNPC_GetBodyMorphRegionValue_BGSCharacterMorph

// @f4 0x1405c00e0
namespace ns_TESNPC_FreeDefaultNPC {
struct Releaseable0e0 {
    virtual void unk00(int flags) = 0;
};

extern Releaseable0e0* TESNPC_pDefaultNPC;

void TESNPC_FreeDefaultNPC()
{
    if (TESNPC_pDefaultNPC != 0) {
        TESNPC_pDefaultNPC->unk00(1);
        TESNPC_pDefaultNPC = 0;
    }
}
}   // namespace ns_TESNPC_FreeDefaultNPC

// @f4 0x1405c0110
namespace ns_TESNPC_QUsingAlternateHeadPartList {
class BGSHeadPart;
class TESRace;
class TESNPC;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Key, class Value> class BSTDefaultScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* terminator;
    void* allocator;
    Entry* entries;

public:
    const Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    bool GetAt(const Key& key, Value& value) const
    {
        const Entry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

class TESActorBase {
protected:
    virtual ~TESActorBase();
    unsigned char opaqueFormData[0xc];
    uint32_t formID;
    unsigned char opaqueActorData[0x198];
};

class TESRaceForm {
protected:
    virtual ~TESRaceForm();
    TESRace* pRace;
};

class TESNPC : public TESActorBase, public TESRaceForm {
    unsigned char opaqueNPCData[0xa8];
    TESRace* pOriginalRace;

public:
    bool QUsingAlternateHeadPartList() const;
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor {
    unsigned char opaquePlayerData[0xd10];

public:
    TESRace* pCharacterGenRace;
};

extern PlayerCharacter* pPlayer_2;
extern BSTDefaultScatterTable<const TESNPC*, BSTArray<BGSHeadPart*>*> TESNPC_AlternateHeadPartListMap_at_8;

// src: PC_PDB_2019 0x1405c0110
bool TESNPC::QUsingAlternateHeadPartList() const
{
    if (formID == 7 && pPlayer_2) {
        BSTArray<BGSHeadPart*>* headParts = 0;
        TESNPC_AlternateHeadPartListMap_at_8.GetAt(pPlayer_2->GetNPC(), headParts);
        const TESRace* race = pPlayer_2->pCharacterGenRace;
        return race && race != pRace && headParts;
    }
    return pOriginalRace && pOriginalRace != pRace;
}
}   // namespace ns_TESNPC_QUsingAlternateHeadPartList

// @f4 0x1405c0230
namespace ns_TESNPC_GetAlternateHeadPartList {
struct Target {
    void* first;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t active;
};

struct Entry {
    void* key;
    Target* value;
    Entry* next;
};

extern Entry* TESNPC_AlternateHeadPartListMap_pTable;
extern uint32_t TESNPC_AlternateHeadPartListMap_uiSize;
extern Entry* TESNPC_AlternateHeadPartListMap_pTerminator;

void BSCRC32_GenerateCRC_uint64(uint32_t* out, void* key, uint32_t seed);

void* TESNPC_GetAlternateHeadPartList(void* key)
{
    void* result = 0;
    if (key) {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* table = TESNPC_AlternateHeadPartListMap_pTable;
        if (table) {
            Entry* e = table + ((TESNPC_AlternateHeadPartListMap_uiSize - 1) & (uint64_t)hash);
            if (e && e->next) {
                Entry* sentinel = TESNPC_AlternateHeadPartListMap_pTerminator;
                Entry* found = 0;
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
                Target* t = 0;
                if (found) t = found->value;
                {
                    if (t && t->active)
                        result = t->first;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetAlternateHeadPartList

// @f4 0x1405c02e0
namespace ns_TESNPC_GetAlternateHeadPartListSize {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);  // CRC32 of the key

struct FormInfo
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t id;     // 10
};

struct MapEntry
{
	void*     key;    // 00
	FormInfo* value;  // 08
	MapEntry* next;   // 10
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct FormInfoMap
{
	MapIterator find(void* a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(void* a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint64_t  unk00;     // 00
	uint32_t  unk08;     // 08
	uint32_t  capacity;  // 0C
	uint32_t  unk10;     // 10
	uint32_t  unk14;     // 14
	MapEntry* sentinel;  // 18
	uint64_t  unk20;     // 20
	MapEntry* entries;   // 28
};

extern FormInfoMap TESNPC_AlternateHeadPartListMap;  // the global info map

// src: reasoned - id registered for a_key in the global map, or 0.
uint32_t TESNPC_GetAlternateHeadPartListSize(void* a_key)
{
	uint32_t result = 0;
	if (a_key) {
		MapIterator it = TESNPC_AlternateHeadPartListMap.find(a_key);
		if (it.entry && it.entry->value)
			result = it.entry->value->id;
	}
	return result;
}
}   // namespace ns_TESNPC_GetAlternateHeadPartListSize

// @f4 0x1405c0690
namespace ns_TESNPC_ClearThreadLocalStorage {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* NPCAutoCalc_pThreadLocalStorage;

struct Node {
    Node* next;
};

extern "C" void TESNPC_ClearThreadLocalStorage()
{
    Node* node = static_cast<Node*>(NPCAutoCalc_pThreadLocalStorage);
    if (node != nullptr) {
        do {
            Node* cur = node;
            node = node->next;
            NPCAutoCalc_pThreadLocalStorage = node;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cur, false);
            node = static_cast<Node*>(NPCAutoCalc_pThreadLocalStorage);
        } while (node != nullptr);
    }
}
}   // namespace ns_TESNPC_ClearThreadLocalStorage

// @f4 0x1405c0700
namespace ns_TESNPC_BakeChargenMorphs {
// src: PC_PDB_2019 0x1405c0700 (declaration types; members are read and written at byte offsets)

void NiNode_ForEachChild_lambda_eff6b177(uint8_t*, uint8_t*);
void NiAVObject_Update(uint8_t*, uint8_t*);

void TESNPC_BakeChargenMorphs(uint8_t* self, uint8_t* a1, uint64_t a2, uint64_t a3)
{
    uint8_t* a2_in = (uint8_t*)a2;
    uint8_t* a3_in = (uint8_t*)a3;
    uint64_t l48[3];
    uint64_t l30[5];
    if (((uint64_t)a1 != (uint64_t)0)) {
        a3 = (uint64_t)a3_in;
        a2 = (uint64_t)a2_in;
        *(uint64_t*)((uint8_t*)l30 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)l30 + 0x10) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l30 + 0x18) = 0;
        *(float*)((uint8_t*)l30) = 0.0f;
        NiAVObject_Update(a1, ((uint8_t*)l30));
        NiAVObject_Update((uint8_t*)a2, ((uint8_t*)l30));
        *(uint64_t*)((uint8_t*)l48) = (uint64_t)(uint8_t*)&a2;
        *(uint64_t*)((uint8_t*)l48 + 0x10) = (uint64_t)(uint8_t*)&a3;
        *(uint64_t*)((uint8_t*)l48 + 0x8) = (uint64_t)self;
        NiNode_ForEachChild_lambda_eff6b177(a1, ((uint8_t*)l48));
        return;
    } else {
        return;
    }
}
}   // namespace ns_TESNPC_BakeChargenMorphs

// @f4 0x1405c07a0
namespace ns_TESNPC_SetCombatStyle {
struct Obj {
    char m_pad_0x0[0x258];
    void* m_value;
};

void TESNPC_SetCombatStyle(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_TESNPC_SetCombatStyle

// @f4 0x1405c07b0
namespace ns_TESNPC_GetDefaultNPC {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D(int);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern __int64 TESNPC_pDefaultNPC;
__int64 TESDataHandler_GetFormOfTypeAtIndex(__int64, unsigned char, int);
void TESForm_SetTemporary(__int64);
__int64 TESNPC_ctor(__int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 TESNPC_GetDefaultNPC(void)
{
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 result = TESNPC_pDefaultNPC;
    if (result == 0) {
        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
        }
        value = MemoryManager_Allocate((__int64)MemoryManager_Instance_cbuffer, 776, 0, 0);
        if (value != 0) {
            value = TESNPC_ctor(value);
        }
        value2 = value;
        TESNPC_pDefaultNPC = value;
        TESForm_SetTemporary(value2);
        *(__int64*)((char*)TESNPC_pDefaultNPC + 0x1b8) = TESDataHandler_GetFormOfTypeAtIndex(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 17, 0);
        value3 = TESDataHandler_GetFormOfTypeAtIndex(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 13, 0);
        ptr = TESNPC_pDefaultNPC;
        *(__int64*)((char*)ptr + 0x240) = value3;
        ((VObject*)ptr)->Unk_0D(1024);
        result = TESNPC_pDefaultNPC;
    }
    return result;
}
}   // namespace ns_TESNPC_GetDefaultNPC

// @f4 0x1405c0950
namespace ns_TESNPC_IntegrityCheckForPackFormLists {
extern "C" void* TESForm_GetFile(void* self, int32_t id);
extern "C" void* TESForm_AddCompileIndex(void* out, void* arg);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

extern "C" void TESNPC_IntegrityCheckForPackFormLists(void* self, void** out, void* arg)
{
    if (*out == nullptr || arg == nullptr) {
        return;
    }
    uint32_t id = *reinterpret_cast<uint32_t*>(out);
    int32_t local = static_cast<int32_t>(id);
    void* a = TESForm_GetFile(self, -1);
    TESForm_AddCompileIndex(&local, a);
    void* result = TESForm_GetFormByNumericID(static_cast<uint32_t>(local));
    if (result != nullptr && *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(result) + 0x1A) == 0x5E) {
        *out = result;
        return;
    }
    *out = nullptr;
}
}   // namespace ns_TESNPC_IntegrityCheckForPackFormLists

// @f4 0x1405c0ef0
namespace ns_TESNPC_SetSoundCreature {
struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;
};

struct Object {
    uint8_t unk00[0x68];
    void* unk68;
    uint32_t flags;
    uint8_t unk74[0x21c];
    ItemArray* array;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void TESActorBaseData_SetFlagBit(void* target, uint32_t size, uint32_t count, bool flag);

void TESNPC_SetSoundCreature(Object* object, ItemArray* newArray)
{
    uint32_t flags = object->flags;
    if (((uint8_t)(flags >> 8) & 1) != 0) {
        ItemArray* array = object->array;
        if (array) {
            if (array->data) {
                array->Deallocate();
                array->items.size = 0;
            }
            BSTArrayBase_dtor(&array->items);
            BSTArrayHeapAllocator_dtor(array);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(array, false);
        }
        TESActorBaseData_SetFlagBit(&object->unk68, 0x100, 0, true);
        object->array = newArray;
        return;
    }
    object->array = newArray;
}
}   // namespace ns_TESNPC_SetSoundCreature

// @f4 0x1405c10b0
namespace ns_TESNPC_lambda_aca36f50_operator_call {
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
int TESNPC_lambda_aca36f50_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_aca36f50_operator_call

// @f4 0x1405c10e0
namespace ns_TESNPC_lambda_aca36f50_helper_func_cdecl {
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
int TESNPC_lambda_aca36f50_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_aca36f50_helper_func_cdecl

// @f4 0x1405c1160
namespace ns_TESNPC_lambda_abcb7d41_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESNPC_lambda_abcb7d41_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESNPC_lambda_abcb7d41_operator_call

// @f4 0x1405c1190
namespace ns_TESNPC_lambda_98d7f784_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESNPC_lambda_98d7f784_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESNPC_lambda_98d7f784_operator_call

// @f4 0x1405c11b0
namespace ns_ModKeywords_TESNPC {
void BGSKeywordForm_ModKeywords();

void ModKeywords_TESNPC(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace ns_ModKeywords_TESNPC

// @f4 0x1405c11c0
namespace ns_ModForcedInventory {
// The constructors, destructors and InitialReserve of the BSTArray parts are not declared in BSTArray.h yet; they are
// called by placeholder with the address of the part.
void BSTArrayBase_ctor(void* apArray);                       // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(void* apArray);                       // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
bool BSTArrayBase_InitialReserve(void* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity,
                   uint32_t auiItemSize);  // BSTArrayBase::InitialReserve

void MemoryManager_UpdateInitState(char* buffer, uint32_t* fence); // MemoryManager::UpdateInitState

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(nullptr), data(nullptr), capacity(0) {}

    void Deallocate();

    ScrapHeap* pHeap;
    void* data;
    uint32_t capacity;
};

inline void ConstructAllocator(BSTArrayHeapAllocator* apAllocator) {
    BSTArrayHeapAllocator_ctor(apAllocator);
}
inline void ConstructAllocator(BSScrapArrayAllocator*) {
}
inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator) {
    BSTArrayHeapAllocator_dtor(apAllocator);
}
inline void DestroyAllocator(BSScrapArrayAllocator*) {
}

struct CALCED_OBJECT;

template <class T>
inline void DestroyArrayItem(T& item) {
    item.~T();
}

inline void DestroyArrayItem(CALCED_OBJECT& item);

// src: PC_PDB_2019 array iterator symbols.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

    T& operator*() const { return *item; }

private:
    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Initialize() {
        ConstructAllocator(this);
        BSTArrayBase_ctor(&size);
    }
    void Destroy() {
        Clear();
        BSTArrayBase_dtor(&size);
        DestroyAllocator(this);
    }

    BSTArrayIterator<T> begin() {
        T* items = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(size == 0 ? nullptr : items);
    }

    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
    }

    void Clear() {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                DestroyArrayItem(items[i]);
            }
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem);

    uint32_t Add(T&& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != static_cast<uint32_t>(-1)) {
            new (&static_cast<T*>(this->data)[index]) T(arItem);
        }
        return index;
    }
};

// A BSTArray that allocates from the thread's scrap heap.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiInitialCapacity) {
        this->Initialize();
        BSTArrayBase_InitialReserve(&this->size, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialCapacity, sizeof(T));
    }
};

template <class T, class Allocator, class Key>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const Key& arItem);

class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t ucFormType;
};

// src: PC_PDB_2019 component layouts.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

namespace BGSMod {
namespace Template {

class Item;

class Items : public BaseFormComponent {
public:
    BSTArray<Item*, BSTArrayHeapAllocator> items;
};

} // namespace Template
} // namespace BGSMod

class BGSTransform;

class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* transform;
};

class BGSSoundTagComponent : public BaseFormComponent {};

class TESObject : public TESForm {};

class TESBoundObject : public TESObject {
public:
    struct BOUND_POINT {
        int16_t x;
        int16_t y;
        int16_t z;
    };

    struct BOUND_DATA {
        BOUND_POINT minimum;
        BOUND_POINT maximum;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

static_assert(sizeof(TESBoundObject) == 104, "TESBoundObject size");

class TESGlobal;
struct INSTANCE_FILTER;

// src: reasoned from the ownership and condition data on leveled entries.
class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm* owner;
    union {
        TESGlobal* global;
        int32_t requiredRank;
    } ownershipCondition;
    float healthMultiplier;
    const char* displayName;
};

// One object a leveled list resolved to.
struct CALCED_OBJECT {
    TESBoundObject* pForm;
    int32_t count;
    uint16_t level;
    const INSTANCE_FILTER* filter;
    ContainerItemExtra itemExtra;
    BSScrapArray<TESForm*> forms;
};

static_assert(sizeof(CALCED_OBJECT) == 88, "CALCED_OBJECT size");

inline void DestroyArrayItem(CALCED_OBJECT& item) {
    item.forms.Destroy();
    item.itemExtra.~ContainerItemExtra();
}

enum LeveledListAllBelowForce {
    LEVELED_LIST_ALL_BELOW_FORCE_NONE
};

class TESLeveledList {
public:
    void CalculateCurrentFormList(uint16_t ausLevel, uint16_t ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedObjects,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abUseFilters,
                                  INSTANCE_FILTER* apFilter, const char* apOverrideName);

    virtual ~TESLeveledList();
};

class TESLevItem : public TESBoundObject, public TESLeveledList {};

class Actor {
public:
    uint16_t GetLevel() const;
};

class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t uiRefCount;
};

class TESNPC {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        BSTArray<TESBoundObject*, BSTArrayHeapAllocator>* pForcedInventory;
    };
};

namespace BGSMod {
namespace Property {

enum OP {
    OP_SET,
    OP_REM,
    OP_ADD
};

class Mod {
public:
    union DATATYPE {
        TESForm* pForm;
    };

    DATATYPE Data;
    uint32_t uiTarget : 11;
    uint32_t eOp : 2;
    uint32_t eType : 3;
    int16_t sStep;
};

}  // namespace Property
}  // namespace BGSMod

enum {
    FORM_TYPE_LVLI = 0x38
};

namespace {

// src: PC_PDB_2019 0x1405c11c0
void ModForcedInventory(TESNPC::InstanceData& arData, const BGSMod::Property::Mod& arMod, const TESBoundObject*,
                        unsigned char) {
    TESForm* form = arMod.Data.pForm;
    if (form && form->IsBoundObject()) {
        TESBoundObject* pobject = static_cast<TESBoundObject*>(form);
        if (!arData.pForcedInventory && arMod.eOp != BGSMod::Property::OP_REM) {
            typedef BSTArray<TESBoundObject*, BSTArrayHeapAllocator> InventoryArray;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            auto* manager = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
            void* memory = manager->Allocate(sizeof(InventoryArray), 0, false);
            InventoryArray* inventory;
            if (memory) {
                inventory = new (memory) InventoryArray;
                inventory->Initialize();
            } else {
                inventory = nullptr;
            }
            arData.pForcedInventory = inventory;
        }
        if (arData.pForcedInventory) {
            switch (static_cast<int>(arMod.eOp)) {
            case BGSMod::Property::OP_REM:
                RemoveFirstEqual(*arData.pForcedInventory, pobject);
                break;
            case BGSMod::Property::OP_SET:
                arData.pForcedInventory->Clear();
                // A replacement clears the inventory before adding its new entries.
            case BGSMod::Property::OP_ADD:
                if (form->ucFormType == FORM_TYPE_LVLI) {
                    BSScrapArray<CALCED_OBJECT> calcobjA(16);
                    const uint16_t level = pPlayer_2->GetLevel();
                    static_cast<TESLevItem*>(form)->CalculateCurrentFormList(
                        level, 1, calcobjA, LEVELED_LIST_ALL_BELOW_FORCE_NONE, true, nullptr, nullptr);
                    for (const auto& calced : calcobjA) {
                        arData.pForcedInventory->Add(calced.pForm);
                    }
                    calcobjA.Destroy();
                } else {
                    arData.pForcedInventory->Add(static_cast<TESBoundObject*>(form));
                }
                break;
            }
            if (arData.pForcedInventory->size == 0) {
                auto* inventory = arData.pForcedInventory;
                if (inventory) {
                    inventory->Clear();
                    BSTArrayBase_dtor(&inventory->size);
                    BSTArrayHeapAllocator_dtor(inventory);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(inventory, false);
                }
                arData.pForcedInventory = nullptr;
            }
        }
    }
}

}  // namespace
}   // namespace ns_ModForcedInventory

// @f4 0x1405c14b0
namespace ns_ModEnchantments_TESNPC {
void EnchantmentItem_ModEnchantments();

void ModEnchantments_TESNPC(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}
}   // namespace ns_ModEnchantments_TESNPC

// @f4 0x1405c14c0
namespace ns_ModMaterialSwaps_TESNPC {
void BGSMaterialSwap_ModMaterialSwaps();

void ModMaterialSwaps_TESNPC(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}
}   // namespace ns_ModMaterialSwaps_TESNPC

// @f4 0x1405c14d0
namespace ns_ModsXPOffset {
extern "C" uint16_t BGSMod_Property_Mod_StepValue_int(void* a, int32_t b, int32_t c, uint8_t d);

struct Cls {
    uint8_t unk00[0x34];
    int16_t unk34;
};

struct Vtbl {
    uint8_t unk00[0x2b8];
    void* (*fn2b8)(void* self);
};

extern "C" void ModsXPOffset(Cls* self, void* a2, void* a3, uint8_t a4)
{
    int16_t cx;
    if (a3 != nullptr) {
        Vtbl* vtbl = *reinterpret_cast<Vtbl**>(a3);
        void* r = vtbl->fn2b8(a3);
        if (r != nullptr) {
            Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(a3);
            void* r2 = vtbl2->fn2b8(a3);
            cx = *reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(r2) + 0x34);
        } else {
            cx = 0;
        }
    } else {
        cx = 0;
    }
    uint16_t result = BGSMod_Property_Mod_StepValue_int(a2, self->unk34, cx, a4);
    self->unk34 = static_cast<int16_t>(result);
}
}   // namespace ns_ModsXPOffset

// @f4 0x1405c1550
namespace ns_GetsXPOffset {
struct GetsXPOffset_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    int32_t  value; // 0x08
};

// Reasoned: reports the 16-bit value at 0x34 as a kind-1 result.
struct GetsXPOffset_Object
{
    bool GetsXPOffset(GetsXPOffset_Result* result) const;

    uint8_t unk00[0x34];
    int16_t value; // 0x34
};

bool GetsXPOffset_Object::GetsXPOffset(GetsXPOffset_Result* result) const
{
    int32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace ns_GetsXPOffset

// @f4 0x1405c1570
namespace ns_ModfColorRemappingIndex_TESNPC {
// A small record whose interesting member is a float at +0x30.
struct ValueHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float value;
};

// Provider of a ValueHolder through vtable slot 0x2B8.
struct ValueProvider
{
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
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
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
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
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
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual ValueHolder* GetValueHolder();
};

float BGSMod_Property_Mod_StepValue_float(void* source, float current, float delta, bool flag);

// Recomputes the holder's value from the source and the provider's entry.
void ModfColorRemappingIndex_TESNPC(ValueHolder* holder, void* source, ValueProvider* provider, bool flag)
{
    float delta = provider && provider->GetValueHolder() ? provider->GetValueHolder()->value : 0.0f;
    holder->value = BGSMod_Property_Mod_StepValue_float(source, holder->value, delta, flag);
}
}   // namespace ns_ModfColorRemappingIndex_TESNPC

// @f4 0x1405c15f0
namespace ns_GetfColorRemappingIndex_TESNPC {
struct GetfColorRemappingIndex_TESNPC_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x30 as a kind-0 result.
struct GetfColorRemappingIndex_TESNPC_Object
{
    bool GetfColorRemappingIndex_TESNPC(GetfColorRemappingIndex_TESNPC_Result* result) const;

    uint8_t unk00[0x30];
    float   value; // 0x30
};

bool GetfColorRemappingIndex_TESNPC_Object::GetfColorRemappingIndex_TESNPC(GetfColorRemappingIndex_TESNPC_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace ns_GetfColorRemappingIndex_TESNPC

// @f4 0x1405c1610
namespace ns_GetComponentsNPC {
struct Subsystem;

struct QueryableObject {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
    virtual void* unka0();
    virtual void* unka8();
    virtual void* unkb0();
    virtual void* unkb8();
    virtual void* unkc0();
    virtual void* unkc8();
    virtual void* unkd0();
    virtual void* unkd8();
    virtual void* unke0();
    virtual void* unke8();
    virtual void* unkf0();
    virtual void* unkf8();
    virtual void* unk100();
    virtual void* unk108();
    virtual void* unk110();
    virtual void* unk118();
    virtual void* unk120();
    virtual void* unk128();
    virtual void* unk130();
    virtual void* unk138();
    virtual void* unk140();
    virtual void* unk148();
    virtual void* unk150();
    virtual void* unk158();
    virtual void* unk160();
    virtual void* unk168();
    virtual void* unk170();
    virtual void* unk178();
    virtual void* unk180();
    virtual void* unk188();
    virtual void* unk190();
    virtual void* unk198();
    virtual void* unk1a0();
    virtual void* unk1a8();
    virtual void* unk1b0();
    virtual void* unk1b8();
    virtual void* unk1c0();
    virtual void* unk1c8();
    virtual void* unk1d0();
    virtual void* unk1d8();
    virtual void* unk1e0();
    virtual void* unk1e8();
    virtual void* unk1f0();
    virtual void* unk1f8();
    virtual void* unk200();
    virtual void* unk208();
    virtual void* unk210();
    virtual void* unk218();
    virtual void* unk220();
};

void* GetComponentsNPC(QueryableObject* object, uint32_t kind)
{
    void* result = 0;
    if (kind == 0x544e4343) {
        if (object != 0)
            result = (char*)object + 0xd0;
    }
    else if (kind == 0x544a424f) {
        return object->unk220();
    }
    else if (kind == 0x41505041) {
        result = (char*)object + 0x220;
    }
    else if (kind == 0x53525043) {
        if (object != 0)
            result = (char*)object + 0x1a0;
    }
    else if (kind == 0x524c4643) {
        if (object != 0)
            result = (char*)object + 0x1f8;
    }
    else if (kind == 0x52544e43) {
        if (object != 0)
            result = (char*)object + 0x208;
    }
    return result;
}
}   // namespace ns_GetComponentsNPC

// @f4 0x1405c1690
namespace ns_TESNPC_lambda_52269e97_ctor {
void* TESNPC_lambda_52269e97_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_TESNPC_lambda_52269e97_ctor

// @f4 0x1405c16a0
namespace ns_TESNPC_lambda_52269e97_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BGSPropertySheet_SetPropertyValue(unsigned __int64, unsigned __int64, float);

unsigned int TESNPC_lambda_52269e97_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	BGSPropertySheet_SetPropertyValue(apThis->u0 + 0x1a0, auiArg1, 0.0f);
	return 1;
}
}   // namespace ns_TESNPC_lambda_52269e97_operator_call

// @f4 0x1405c16f0
namespace ns_TESNPC_lambda_6cba09bc_operator_call {
void BGSPropertySheet_SetPropertyValue(void* target, void* key, float value);

struct Owner
{
    uint8_t unk000[0x1a0];
    uint8_t target[8]; // 0x1a0
};

struct Values
{
    uint8_t unk00[0x12];
    uint8_t values[1]; // 0x12
};

// Reads the next byte value and applies it as a float.
struct Reader
{
    int TESNPC_lambda_6cba09bc_operator_call(void* key);

    Owner*  owner;  // 0x00
    Values* values; // 0x08
    uint32_t*         index;  // 0x10
};

int Reader::TESNPC_lambda_6cba09bc_operator_call(void* key)
{
    int value = values->values[(*index)++];
    BGSPropertySheet_SetPropertyValue(owner->target, key, (float)value);
    return 1;
}
}   // namespace ns_TESNPC_lambda_6cba09bc_operator_call

// @f4 0x1405c1740
namespace ns_PresetIndexSortFunction {
class BGSLocalizedStringBase {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual const char* GetString();   // 0x30? placeholder
    virtual const char* GetName();     // 0x40
};

class TESNPC {
public:
    char pad000[0x120];
    BGSLocalizedStringBase fullName;   // 0x120
};

// src: PC_PDB_2019 0x1405c1740
int PresetIndexSortFunction(TESNPC* const& apPtr1, TESNPC* const& apPtr2)
{
    if (!apPtr1 || !apPtr2)
        return 0;
    const char* name2 = apPtr2->fullName.GetName();
    const char* name1 = apPtr1->fullName.GetName();
    return strcmp(name1, name2);
}
}   // namespace ns_PresetIndexSortFunction

// @f4 0x1405c17c0
namespace ns_NPCAutoCalc_Initialize {
struct Actor;

struct Node
{
    Actor* actor;     // 0x00
    int32_t priority;           // 0x08
    Node* prev;       // 0x10
    Node* next;       // 0x18
};

struct Source
{
    char pad00[0x58];
    char part[8];               // 0x58
};

float BGSPropertySheet_GetPropertyValue(void* part, Actor* actor) throw();

class List
{
public:
    Node* head;       // 0x00

    int32_t NPCAutoCalc_Initialize(Node* node, Actor* actor, Source* source);
};

int32_t List::NPCAutoCalc_Initialize(Node* node, Actor* actor, Source* source)
{
    node->actor = actor;
    node->priority = source ? (int64_t)BGSPropertySheet_GetPropertyValue(source->part, actor) : 0;
    Node* current = head;
    if (!current)
    {
        node->next = current;
        node->prev = current;
        head = node;
        return node->priority;
    }

    bool pending = true;
    Node* last = 0;
    bool done = false;
    while (!done)
    {
        if (!pending)
            done = true;
        else
        {
            Node* next = current->next;
            last = current;
            if (current->priority <= node->priority)
            {
                if (current == head)
                    head = node;
                node->prev = current->prev;
                node->next = current;
                if (current->prev)
                    current->prev->next = node;
                current->prev = node;
                pending = false;
            }
            current = next;
            if (!current)
                done = true;
        }
    }
    if (pending && last)
    {
        last->next = node;
        node->prev = last;
        node->next = current;
    }
    return node->priority;
}
}   // namespace ns_NPCAutoCalc_Initialize

// @f4 0x1405c1b20
namespace ns_NPCAutoCalc_ClearThreadLocalStorage {
// One node of the global pending list.  src: reasoned name
struct PendingNode {
    PendingNode* m_pNext;       // 0x00
};

// The head of the global pending list.  src: reasoned name
extern "C" PendingNode* NPCAutoCalc_pThreadLocalStorage;

// The memory manager and its thread mode word.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* mode);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool flag);

// Releases every pending node through the memory manager.  src: reasoned name
void NPCAutoCalc_ClearThreadLocalStorage()
{
    while (NPCAutoCalc_pThreadLocalStorage != 0) {
        PendingNode* node = NPCAutoCalc_pThreadLocalStorage;
        NPCAutoCalc_pThreadLocalStorage = node->m_pNext;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_NPCAutoCalc_ClearThreadLocalStorage

// @f4 0x1405c1ba0
namespace ns_TESNPC_lambda_3816f566_operator_call {
extern "C" {
    void BGSTypedKeywordValueArray_2_RemoveKeyword(void* param_rcx);
}

int32_t TESNPC_lambda_3816f566_operator_call(void* param_rcx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rcx_offset = (uint8_t*)param_rcx_deref + 0x228;

    BGSTypedKeywordValueArray_2_RemoveKeyword(param_rcx_offset);

    return 1;
}
}   // namespace ns_TESNPC_lambda_3816f566_operator_call

// @f4 0x1405c1be0
namespace ns_TESNPC_lambda_82f0185d_operator_call {
extern "C" {
    void BGSTypedKeywordValueArray_2_AddKeyword(void* param_rcx);
}

int32_t TESNPC_lambda_82f0185d_operator_call(void* param_rcx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rcx_offset = (uint8_t*)param_rcx_deref + 0x228;

    BGSTypedKeywordValueArray_2_AddKeyword(param_rcx_offset);

    return 1;
}
}   // namespace ns_TESNPC_lambda_82f0185d_operator_call

// @f4 0x1405c1c30
namespace ns_TESNPC_lambda_7de9b697_operator_call {
struct Part
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Reset(int arg);        // 0x38
};

struct Entry
{
    char pad00[0x1a];
    uint8_t type;                       // 0x1a
    char pad1b[0x4d];
    Part part;                // 0x68
};

struct Owner
{
    char pad00[0x68];
    Part part;                // 0x68
};

struct EntryList
{
    Entry** entries;          // 0x00
};

Entry* TESActorBaseData_GetTemplateForm(Part* part, int index) throw();
bool TESActorBaseData_GetUsesTemplate(Part* part) throw();
Entry* TESNPC_GetDefaultNPC() throw();
unsigned int ShiftRightWordAt16ByF(const unsigned short* word) throw();

struct Closure
{
    Owner* owner;             // 0x00
    Entry** result;           // 0x08
    EntryList* list;          // 0x10

    Entry* TESNPC_lambda_7de9b697_operator_call(int index);
};

// src: PC_PDB_2019 0x1405c1c30 (TESNPC.cpp lambda operator(); callees TESActorBaseData::GetTemplateForm/GetUsesTemplate, TESNPC::GetDefaultNPC)
Entry* Closure::TESNPC_lambda_7de9b697_operator_call(int index)
{
    Entry* found = TESActorBaseData_GetTemplateForm(&owner->part, index);
    if (found && found->type == 0x2d)
        *result = found;
    Entry** entries = list->entries;
    if (entries)
    {
        Entry* e = entries[index];
        if (e && e->type == 0x2d)
            *result = e;
    }
    if (!*result)
    {
        *result = TESNPC_GetDefaultNPC();
    }
    else
    {
        uint8_t shifted = ShiftRightWordAt16ByF((const unsigned short*)&(*result)->part);
        if (!shifted && TESActorBaseData_GetUsesTemplate(&(*result)->part))
            (*result)->part.Reset(0);
    }
    return *result;
}
}   // namespace ns_TESNPC_lambda_7de9b697_operator_call

// @f4 0x1405c1d10
namespace ns_TESNPC_lambda_5638f28c_operator_call {
// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    // src: PC_PDB_2019, SaveData overloads
    template <class T>
    void SaveData(const T* source, uint32_t count)
    {
        if (count != 1)
        {
            SaveDataToBuffer(source, count * sizeof(T), 0, false);
            return;
        }

        const T value = *source;
        const uint32_t end = position + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

protected:
    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(uint32_t size);
    void SaveDataToBuffer(const void* source, uint32_t size, uint32_t version, bool swapBytes);

    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

// src: reasoned name for the callback that writes an ID and its value
struct SaveValueCallback
{
    BGSSaveGameBuffer*& buffer;
};

// src: PC_PDB_2019 0x1405c1d10
int TESNPC_lambda_5638f28c_operator_call(const SaveValueCallback& callback, uint32_t auiID, float afValue)
{
    callback.buffer->SaveData(&auiID, 1);
    callback.buffer->SaveData(&afValue, 1);
    return 1;
}
}   // namespace ns_TESNPC_lambda_5638f28c_operator_call

// @f4 0x1405c1dd0
namespace ns_TESNPC_lambda_4623e97c_operator_call {
// addr: 0x1405c1dd0
// src: reasoned name, PC_PDB_2019 0x1405c1dd0, save game transform writer lambda

struct NiTransformData
{
    float m_afData[9];    // +0x00
};

struct SaveBufferLayout
{
    void* m_pUnk00;                 // +0x00
    unsigned char* m_pData;         // +0x08
    unsigned int m_uiCapacity;      // +0x10
    unsigned int m_uiPosition;      // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout
{
public:
    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = m_uiPosition + auiSize;
        if (uiNewPosition > m_uiCapacity)
            ExpandBuffer(uiNewPosition);
        *(T*)(m_pData + m_uiPosition) = aValue;
        m_uiPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*(const unsigned int*)apData, auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);

protected:
    void ExpandBuffer(unsigned int auiSize);
};

struct SaveTransformClosure
{
    BGSSaveGameBuffer** m_ppBuffer;    // +0x00

    int TESNPC_lambda_4623e97c_operator_call(unsigned int auiID, const NiTransformData& akTransform) const;
};

int SaveTransformClosure::TESNPC_lambda_4623e97c_operator_call(unsigned int auiID, const NiTransformData& akTransform) const
{
    (*m_ppBuffer)->SaveData(&auiID, 4, 1, 0);
    (*m_ppBuffer)->SaveData(&akTransform, sizeof(akTransform), 1, 0);
    return 1;
}
}   // namespace ns_TESNPC_lambda_4623e97c_operator_call

// @f4 0x1405c1f20
namespace ns_TESNPC_lambda_e2fb1b88_operator_call {
namespace BSStreamer {
class ScrapStreamer
{
public:
    char pad0[0x10];
    uint8_t* pCurrent;

    template <class T> void Write(const T& aValue)
    {
        const uint8_t* p = (const uint8_t*)&aValue;
        for (int i = 0; i < (int)sizeof(T); ++i)
        {
            *pCurrent = p[i];
            ++pCurrent;
        }
    }
};
}

class BGSCharacterMorph
{
public:
    class Transform
    {
    public:
        void SaveTo(BSStreamer::ScrapStreamer& arStream) const;
    };
};

struct SaveTransformFunctor
{
    BSStreamer::ScrapStreamer* pStream;

    int operator()(uint32_t auiID, const BGSCharacterMorph::Transform& akTransform) const;
};

// src: PC_PDB_2019 0x1405c1f20
int SaveTransformFunctor::operator()(uint32_t auiID, const BGSCharacterMorph::Transform& akTransform) const
{
    pStream->Write(auiID);
    akTransform.SaveTo(*pStream);
    return 1;
}
}   // namespace ns_TESNPC_lambda_e2fb1b88_operator_call

// @f4 0x1405c21b0
namespace ns_TESNPC_lambda_eff6b177_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf3();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object2* vf10();
};

struct Object2
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
};

struct Object3
{
    Object4* volatile m0; // +0x0
    char pad8[8];
    Object5* m10; // +0x10
    int TESNPC_lambda_eff6b177_operator_call(Object* apArg2);
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
    Object5& operator=(const Object5& rhs_) { m0 = rhs_.m0; return *this; }
};

struct Object6
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
};

struct Object7
{
    uint8_t pad0[0x164];
    unsigned short m164; // +0x164
};

struct StackObj20
{
    void* volatile m0; // +0x0
    void* m8; // +0x8
};

extern bool BSFaceGenBaseMorphExtraData_sTag[];
void* TESNPC_ScaleSkinBones_BSSkin(void*, void*, int, int);
extern "C" void* NiNode_ForEachChild_lambda_3566300a(void*, void*);
void* BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(void*, void*);
void* MemoryManager_AutoScrapBuffer_ctor_uint64(void*, int32_t, uint32_t) throw();
void* MemoryManager_AutoScrapBuffer_dtor(void*);
void* NiObjectNET_GetExtraData(void*, void*);
void* BSGraphics_Utility_GetCustomizationRemapExtraData(void*);
uint8_t BSGraphics_Utility_ApplyExtraDataRemapBones(void*, void*);
void* BSGraphics_Utility_BakeSkinningToSkinnedGeometry(void*, void*, void*);
unsigned char BSGraphics_Utility_CreateCustomizationRemapData(void*, void*, void*) throw();
int Object3::TESNPC_lambda_eff6b177_operator_call(Object* apArg2)
{
    Object7* tmp;

    StackObj20 tmp3;
    unsigned char tmp4;
    Object2* result;

    void* value3;
    void* result2;
    void* result3;
    unsigned char result4;
    void* result5;
    void* result6;
    void* result7;
    void* value10;
    unsigned char result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    result = (Object2*)apArg2->vf10();
    tmp = (Object7*)result;
    Object4* __restrict value2;
    if (result && result->m140 != 0)
    {
        Object6* tmp2;
        value2 = this->m0;
        tmp2 = 0;
        tmp3.m0 = &tmp;
        value3 = value2->m0;
        tmp3.m8 = &tmp2;
        result2 = NiNode_ForEachChild_lambda_3566300a(value3, &tmp3);
        if (tmp2 != 0)
        {
            result3 = BSGraphics_Utility_GetCustomizationRemapExtraData(tmp2);
            void* value15;
            if (result3 != 0)
            {
                tmp4 = 0;
                result4 = BSGraphics_Utility_ApplyExtraDataRemapBones(tmp2, &tmp4);
                if (result4 == 0)
                {
                    goto L_116;
                }
                if (tmp4 != 0)
                {
                    auto t1 = tmp2->m140;
                    result5 = TESNPC_ScaleSkinBones_BSSkin(t1, this->m10->m0, 0, 0);
                }
                result6 = BSGraphics_Utility_BakeSkinningToSkinnedGeometry(tmp, tmp2, result3);
                value15 = result3;
            }
            else
            {
                result7 = MemoryManager_AutoScrapBuffer_ctor_uint64(&tmp4, (tmp->m164 + tmp->m164 * 2) << 2, 8);
                value10 = (*(void**)&tmp4);
                result8 = BSGraphics_Utility_CreateCustomizationRemapData(tmp, tmp2, (*(void**)&tmp4));
                if (result8 != 0)
                {
                    result9 = BSGraphics_Utility_BakeSkinningToSkinnedGeometry(tmp, tmp2, value10);
                }
                result10 = MemoryManager_AutoScrapBuffer_dtor(&tmp4);
                value15 = value10;
            }
            L_116: ;
        }
        if (tmp)
        {
            result11 = NiObjectNET_GetExtraData(tmp, BSFaceGenBaseMorphExtraData_sTag);
            if (result11 != 0)
            {
                result12 = BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(result11, tmp);
            }
        }
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_eff6b177_operator_call

// @f4 0x1405c2330
namespace ns_TESNPC_lambda_3566300a_operator_call {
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
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

bool TESNPC_lambda_3566300a_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value121 + 0x10);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value191 != value151)) {
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult311 = reinterpret_cast<DispatchInterface_1f*>(arg2)->Invoke(arg2, value121);
        if (!(callResult311 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value391);
            const uint16_t value451 = *reinterpret_cast<const uint16_t*>(value421 + 0x164);
            const uint16_t value521 = *reinterpret_cast<const uint16_t*>(callResult311 + 0x164);
            if (!(value521 != static_cast<uint16_t>(static_cast<uint32_t>(value451)))) {
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                *reinterpret_cast<uint64_t*>(value611) = callResult311;
            }
        }
    }
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value681);
    return value741 == static_cast<uint64_t>(0);
}
}   // namespace ns_TESNPC_lambda_3566300a_operator_call

// @f4 0x1405c23f0
namespace ns_TESNPC_lambda_515a81c7_operator_call {
// src: PC_PDB_2019 0x1405c23f0 (declaration types; members are read and written at byte offsets)

uint8_t* TESRace_GetOwnerMorphGroupForPreset(uint8_t*, uint32_t);
uint8_t* TESRace_GetMorphPreset(uint8_t*, uint32_t);

bool TESNPC_lambda_515a81c7_operator_call(uint8_t* a0, uint32_t a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    t0 = *(uint64_t*)(a0);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1b8);
    r2 = TESRace_GetMorphPreset((uint8_t*)t1, a1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x1b8);
        r5 = TESRace_GetOwnerMorphGroupForPreset((uint8_t*)t4, a1);
        if (((uint64_t)r5 == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x8)))) {
            t6 = *(uint64_t*)(a0 + 0x10);
            *(uint8_t*)((uint8_t*)(uint8_t*)t6) = (uint8_t)0x0;
            v0 = (uint8_t*)t6;
        } else {
            v0 = r5;
        }
        v1 = v0;
    } else {
        v1 = 0;
    }
    return (*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) != (uint8_t)0x0);
}
}   // namespace ns_TESNPC_lambda_515a81c7_operator_call

// @f4 0x1405c2460
namespace ns_TESNPC_lambda_b294399e_operator_call {
void TESNPC_RemoveHeadPart(void* object, void* context, bool flag);

int TESNPC_lambda_b294399e_operator_call(void** object, void* context)
{
    TESNPC_RemoveHeadPart(*object, context, true);
    return 1;
}
}   // namespace ns_TESNPC_lambda_b294399e_operator_call

// @f4 0x1405c2490
namespace ns_TESNPC_lambda_fdc2ba58_operator_call {
uint64_t TESNPC_AddHeadPart(uint64_t, uint64_t, uint8_t, uint32_t, uint8_t);

uint32_t TESNPC_lambda_fdc2ba58_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    TESNPC_AddHeadPart(value1, arg2, 1, 0, 1);
    return 1;
}
}   // namespace ns_TESNPC_lambda_fdc2ba58_operator_call

// @f4 0x1405c2980
namespace ns_TESNPC_lambda_f273d939_operator_call {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct TESNPC {
    SEX GetSex();  // src: PC_PDB_2019 TESActorBase::GetSex
};

// Template record holding one record per sex.
struct TemplateForm {
    char unknown0[0x218];
    void* bySex[2];
};

struct TemplateEntry {
    void* key;
    TemplateForm* form;
};

struct TemplateArray {
    TemplateEntry* entries;
    unsigned int capacity;
    unsigned int padding;
    unsigned int count;

    unsigned int GetSize() const { return count; }
    TemplateEntry& operator[](unsigned int idx) { return entries[idx]; }
};

struct ActorForm {
    char unknown0[0x1a];
    unsigned char formType;
    char unknown1[0x2a8 - 0x1b];
    TemplateArray templates;
};

struct TemplateLambda {
    void** result;
    TESNPC* npc;
    TemplateForm** found;

    int operator()(ActorForm*& arItem) const;
};

// src: PC_PDB_2019 0x1405c2980
int TemplateLambda::operator()(ActorForm*& arItem) const
{
        int keepGoing = 1;
        if (arItem && arItem->formType == 0x1d) {
            TemplateArray* list = &arItem->templates;
            unsigned int n = list ? list->GetSize() : 0;
            if (n != 0) {
                for (unsigned int i = 0; keepGoing == 1 && i < n; ++i) {
                    TemplateForm* form = list->entries[i].form;
                    *result = form->bySex[npc->GetSex()];
                    if (*result) {
                        *found = form;
                        keepGoing = 0;
                    }
                }
            }
        }
        return keepGoing;
}
}   // namespace ns_TESNPC_lambda_f273d939_operator_call

// @f4 0x1405c2a80
namespace ns_TESNPC_lambda_b806f3b0_operator_call {
class Payload {
public:
    virtual ~Payload();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Target {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Source {
    uint8_t pad[0x18];
    Target* target;
    uint8_t pad2[0x30 - 0x20];
    Payload* payload;
};

struct Holder {
    Target* current;
};

struct Context {
    Holder* holder;
    Payload** slot;
    void* table;
};

Payload** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(void* table);

bool TESNPC_lambda_b806f3b0_operator_call(Context* context, void* unused, Source* source)
{
    Target* target = source->target;
    if (!target)
        return true;
    Target* current = context->holder->current;
    if (current && target == current) {
        Payload** slot = context->slot;
        if (!*slot)
            *slot = source->payload;
        return true;
    }
    if ((bool)((target->flags >> 6) & 1))
        return true;
    Payload* payload = source->payload;
    if (payload)
        _InterlockedIncrement((long*)&payload->refCount);
    Payload** found = BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(context->table);
    if (found)
        *found = payload;
    if (payload) {
        if (_InterlockedDecrement((long*)&payload->refCount) == 0)
            payload->DeleteThis();
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_b806f3b0_operator_call

// @f4 0x1405c2b50
namespace ns_TESNPC_lambda_58b78af5_operator_call {
class NiPoint3;
class BSFixedString;
struct BSTDefaultScatterTable;
template <class K, class V, class T> class BSTHashMap;
namespace BSSkin { class Instance; }

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apTargetSkin, const BoneScaleMap* apBoneScaleMap,
                               const BoneScaleMap* apScaleModifiers, const NiPoint3* apNeckFatAdjustment);
};

class NiAVObject
{
public:
    char pad0[0x28];
    NiAVObject* m_pkParent;   // 0x28
};

class BSGeometry : public NiAVObject
{
public:
    char pad30[0x140 - 0x30];
    BSSkin::Instance* spSkinInstance;   // 0x140
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
};

template <class T, class A, int N>
class BSTObjectArena : public A
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bool operator!=(const iterator& arOther) const { return pPos != arOther.pPos; }
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= pPage->cBuffer + sizeof(T) * N) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + sizeof(T) * N && pCurr->pNext) {
            pPos = pCurr->pNext->cBuffer;
        }
        return iterator(pPos, 0);
    }

    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

typedef BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6> ObjectArena;

__forceinline unsigned int FindIndex(const ObjectArena& arArena, const NiAVObject* apObject)
{
    unsigned int uiIndex = 0;
    for (ObjectArena::iterator it = arArena.begin(), itEnd = arArena.end(); it != itEnd; ++uiIndex, ++it) {
        if (*it == apObject) {
            return uiIndex;
        }
    }
    return 0xffffffff;
}

__forceinline bool Contains(const ObjectArena& arArena, const NiAVObject* apObject)
{
    return FindIndex(arArena, apObject) < 0xffffffff;
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };
}

struct ScaleSkinClosure
{
    NiAVObject*& rpFaceNode;                 // 0x00
    ObjectArena& rModifiedObjects;           // 0x08
    void* pUnreferenced;                     // 0x10
    const BoneScaleMap*& rpBoneScaleMap;     // 0x18
    const BoneScaleMap*& rpScaleModifiers;   // 0x20
    bool& rbAdjustNeck;                      // 0x28
    NiPoint3& rNeckFatAdjustment;            // 0x30
};

// Visitor lambda of TESNPC.cpp, written as a plain function over its closure.
// src: PC_PDB_2019 0x1405c2b50
BSVisit::BSVisitControl TESNPC_lambda_58b78af5_operator_call(ScaleSkinClosure* apClosure, BSGeometry* apGeom)
{
    BSSkin::Instance* pSkin = apGeom->spSkinInstance;
    if (pSkin) {
        bool bFace = apClosure->rpFaceNode == apGeom || apClosure->rpFaceNode == apGeom->m_pkParent;
        bool bModified = Contains(apClosure->rModifiedObjects, apGeom) ||
                         Contains(apClosure->rModifiedObjects, apGeom->m_pkParent);
        TESNPC::ScaleSkinBones(pSkin, apClosure->rpBoneScaleMap,
                               bModified ? apClosure->rpScaleModifiers : 0,
                               apClosure->rbAdjustNeck && (bModified || bFace) ? &apClosure->rNeckFatAdjustment : 0);
    }
    return BSVisit::kContinue;
}
}   // namespace ns_TESNPC_lambda_58b78af5_operator_call

// @f4 0x1405c2d60
namespace ns_GetIsFaceBone {
struct FixedString
{
    const char* entry;
};

struct SceneObject
{
    void** dispatch;
    uint32_t references;
    FixedString name;
};

const char* BSFixedString_QString(const FixedString* name);
const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* pattern);

bool GetIsFaceBone(const SceneObject* object)
{
    if (object)
    {
        const char* name = BSFixedString_QString(&object->name);
        if (name && BSstristr_BGSModelMaterialSwap(name, "skin_bone") == name)
            return true;
    }
    return false;
}
}   // namespace ns_GetIsFaceBone

// @f4 0x1405c2db0
namespace ns_ResetFaceBones {
// The owner the value is looked up from.  src: reasoned name
struct Owner {
    char pad00[0x10];
};

extern "C" void BSVisit_TraverseScenegraphNodes_lambda_989850a1(Owner* self, uint32_t* value);

// Looks up a value into a local scratch slot.  src: reasoned name
void ResetFaceBones(Owner* self)
{
    uint32_t value;
    BSVisit_TraverseScenegraphNodes_lambda_989850a1(self, &value);
}
}   // namespace ns_ResetFaceBones

// @f4 0x1405c2dd0
namespace ns_TESNPC_lambda_989850a1_operator_call {
struct StringHandle
{
    void* entry;
};

struct SceneObject
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    StringHandle name;
};

struct SceneVisitor;
extern StringHandle BSTransformExtra_TagS;
const char* BSFixedString_QString(const StringHandle* name);
const char* BSstristr_BGSModelMaterialSwap(const char* string, const char* substring);
void NiObjectNET_RemoveExtraData(SceneObject* object, const StringHandle* tag);

uint32_t TESNPC_lambda_989850a1_operator_call(SceneVisitor*, SceneObject* object)
{
    if (object)
    {
        const char* name = BSFixedString_QString(&object->name);
        if (name && BSstristr_BGSModelMaterialSwap(name, "skin_bone") == name)
            NiObjectNET_RemoveExtraData(object, &BSTransformExtra_TagS);
    }
    return 0;
}
}   // namespace ns_TESNPC_lambda_989850a1_operator_call

// @f4 0x1405c2e40
namespace ns_TESNPC_lambda_989850a1_helper_func_cdecl {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSstristr_BGSModelMaterialSwap(uint64_t, uint64_t);
uint64_t NiObjectNET_RemoveExtraData(uint64_t, uint64_t);

extern unsigned char str_skin_bone[];
extern unsigned char BSTransformExtra_TagS[];

uint32_t TESNPC_lambda_989850a1_helper_func_cdecl(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t callResult231 = BSFixedString_QString((arg1 + 16));
        if (!(callResult231 == 0)) {
            const uint64_t callResult461 = BSstristr_BGSModelMaterialSwap(callResult231, reinterpret_cast<uintptr_t>(str_skin_bone));
            if (!(callResult461 != callResult231)) {
                NiObjectNET_RemoveExtraData(arg1, reinterpret_cast<uintptr_t>(BSTransformExtra_TagS));
            }
        }
    }
    return 0;
}
}   // namespace ns_TESNPC_lambda_989850a1_helper_func_cdecl

// @f4 0x1405c2ee0
namespace ns_TESNPC_lambda_e90c382f_operator_call {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSstristr_BGSModelMaterialSwap(uint64_t, uint64_t);
uint64_t TESNPC_MorphFaceBone(uint64_t, uint64_t, uint32_t);

extern unsigned char str_skin_bone[];

uint32_t TESNPC_lambda_e90c382f_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult301 = BSFixedString_QString(arg2 + 0x10);
        if (!(callResult301 == 0)) {
            const uint64_t callResult531 = BSstristr_BGSModelMaterialSwap(callResult301, reinterpret_cast<uintptr_t>(str_skin_bone));
            if (!(callResult531 != callResult301)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint8_t value731 = *reinterpret_cast<const uint8_t*>(value631);
                TESNPC_MorphFaceBone(value671, arg2, static_cast<uint32_t>(value731));
            }
        }
    }
    return 0;
}
}   // namespace ns_TESNPC_lambda_e90c382f_operator_call

// @f4 0x1405c2f90
namespace ns_TESNPC_lambda_5c4cb3bf_operator_call {
bool TESRace_CalcFacialBoneTransform(void* source, void* delta, void* key, int32_t eventType, void* eventData, float scale);
void BGSCharacterMorph_Transform_operator_add_assign(void* accumulator, void* delta);

// Holds the source, the transform delta and the running totals for one
// transform event being dispatched.
struct TransformEventSink {
    void** sourceList;      // 0x00
    void* delta;            // 0x08
    void* key;              // 0x10
    float* scale;           // 0x18
    int32_t* appliedCount;  // 0x20
    void* accumulator;      // 0x28
};

// src: reasoned name
int32_t TESNPC_lambda_5c4cb3bf_operator_call(TransformEventSink* sink, int32_t eventType, void* eventData)
{
    if (TESRace_CalcFacialBoneTransform(*sink->sourceList, sink->delta, sink->key, eventType, eventData, *sink->scale)) {
        ++*sink->appliedCount;
        BGSCharacterMorph_Transform_operator_add_assign(sink->accumulator, sink->delta);
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_5c4cb3bf_operator_call

// @f4 0x1405c3020
namespace ns_TESNPC_lambda_0ff3e5d8_operator_call {
// src: PC_PDB_2019 0x1405c3020

struct TreeNode {
    uint64_t key[6];
    TreeNode* child[7];
    uint32_t count;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    TreeNode* root;
};

struct NPC {
};

struct Context {
    void** root;
    uint32_t* valuePtr;
    uint64_t unk10;
    Holder* holder18;
    NPC* npc20;
};

struct LookupResult {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t field1c;
};

LookupResult* TESRace_GetMorphPreset(void* root, uint32_t id, uint32_t type, bool* out);
uint64_t TESRace_GetOwnerMorphGroupForPreset_SEX(void* root, uint32_t value, uint32_t subType);
void* TESRace_GetMorphSlider(void* root, uint32_t id);
void* TESRace_GetOwnerMorphGroupForSlider(void* root, uint32_t sex, uint32_t id);
void BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_BSTScrapSet(Holder* holder, uint64_t* keyA, uint64_t* keyB);
extern "C" unsigned int TESActorBase_GetSex(void* npc);


int TESNPC_lambda_0ff3e5d8_operator_call(Context* self, uint32_t id, uint32_t type, bool* out)
{
    LookupResult* lookup = TESRace_GetMorphPreset(*self->root, id, type, out);
    if (lookup != nullptr)
    {
        LookupResult* found = lookup;
        uint32_t field = found->field1c;
        uint64_t key = TESRace_GetOwnerMorphGroupForPreset_SEX(*self->root, *self->valuePtr, field);
        if (key == 0)
        {
            *out = true;
            return 1;
        }

        Holder* holder = self->holder18;
        TreeNode* node = holder->root;
        if (node != nullptr)
        {
            do
            {
                uint32_t count = node->count;
                uint32_t low = 0;
                uint32_t high = count;
                if (count > 0)
                {
                    while (low < high)
                    {
                        uint32_t mid = (low + high) >> 1;
                        if (key <= node->key[mid])
                            high = mid;
                        else
                            low = mid + 1;
                    }
                    if (high < count && node->key[high] == key)
                    {
                        *out = true;
                        return 1;
                    }
                }
                node = node->child[high];
            } while (node != nullptr);
        }
        BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_BSTScrapSet(holder, &key, &key);
    }
    else
    {
        if (TESRace_GetMorphSlider(*self->root, id) != nullptr)
        {
            uint32_t sex = TESActorBase_GetSex(self->npc20);
            if (TESRace_GetOwnerMorphGroupForSlider(*self->root, sex, id) != nullptr)
                return 1;
            *out = true;
            return 1;
        }
        *out = true;
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_0ff3e5d8_operator_call

// @f4 0x1405c3160
namespace ns_TESNPC_lambda_c93269ff_operator_call {
struct Inner;

void* TESRace_GetMorphSlider(Inner* inner, uint32_t key);
void* TESRace_GetMorphPreset(Inner* inner, uint32_t key);

struct Outer
{
    Inner* inner;
};

int TESNPC_lambda_c93269ff_operator_call(Outer** self, uint32_t key, void* unused, uint8_t* out)
{
    if (!TESRace_GetMorphSlider((*self)->inner, key))
    {
        if (!TESRace_GetMorphPreset((*self)->inner, key))
            *out = 1;
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_c93269ff_operator_call

// @f4 0x1405c31e0
namespace ns_TESNPC_lambda_3e80dd2d_operator_call {
extern "C" void* TESActorBaseData_GetTemplateForm(void* self, uint32_t index);
extern "C" void TESActorBaseData_SetCopiedTemplate(void* self, uint32_t index);

struct Cls {
    void* unk00;
};

struct Cls_rdx {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct Cls_rdi {
    void* vtable;
};

extern "C" uint32_t TESNPC_lambda_3e80dd2d_operator_call(Cls* self, Cls_rdx* arg)
{
    uint32_t ebx = 0;
    Cls_rdx* rdx = arg;
    if (rdx == nullptr || rdx->unk1a != 0x2d) {
        rdx = nullptr;
    }
    Cls_rdi* rdi = reinterpret_cast<Cls_rdi*>(reinterpret_cast<uint8_t*>(rdx) + 0x68);
    while (ebx < 0xd) {
        void* rax = TESActorBaseData_GetTemplateForm(rdi, ebx);
        if (rax == self->unk00) {
            TESActorBaseData_SetCopiedTemplate(rdi, 0);
            void** vtbl = *reinterpret_cast<void***>(rdi);
            reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[7])(rdi, 0);
            break;
        }
        ++ebx;
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_3e80dd2d_operator_call

// @f4 0x1405c3260
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace ns_TESNPC_lambda_20415c28_operator_call {
#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

class BSGeometry;
class NiExtraData;
class BGSBodyPartData;

// Stand-ins at the PDB offsets; virtual slots from the listing.
class BSGeometrySegmentData {
public:
    unsigned int GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    char m_object[0x38];
    unsigned int uiSegToZeroMap;   // 0x38
};
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};
class NiAVObject : public NiObjectNET {
public:
    VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
    unsigned int m_uiRefCount;
    BSFixedString m_name;      // 0x10
    char m_objectNET[0x28 - 0x18];
    NiAVObject* m_pkParent;    // 0x28
};
class BSGeometry : public NiAVObject {
public:
    VPAD(9) VPAD10(1) VPAD10(2) VPAD10(3) VPAD10(4) VPAD(50) VPAD(51) VPAD(52) VPAD(53) VPAD(54) VPAD(55) VPAD(56) VPAD(57) VPAD(58)
    virtual BSGeometrySegmentData* GetSegmentData();   // slot 59 (+0x1d8); the facts do not name it
};
class NiExtraData {
public:
    char m_extraData[0x20];
    NiAVObject* pNode;   // 0x20: the node the segment data belongs to (the facts do not name the class)
};
class BGSBodyPart {
public:
    BSFixedString NodeName;   // 0x0
    char partHead[0x80 + 0xa0 - 0x8];
    unsigned char cGeometrySegmentIndex;   // 0x120: Data.cGeometrySegmentIndex
};
class BGSBodyPartData {
public:
    char formHead[0x58];
    BGSBodyPart* pPartArray[26];   // 0x58
};
class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

namespace BSVisit {
enum BSVisitControl { kContinue = 1 };
}

// The nested lambda's captures (the race by reference, isegment by reference); its body is the out-of-line
// CheckUpSceneGraph<lambda_9a560339...> instance, called by address.
struct SegmentFinder {
    TESRace* const* ppRace;
    int* pisegment;
};
extern const NiAVObject* CheckUpSceneGraph_lambda_9a560339(const NiAVObject* apObject, const SegmentFinder& arFunctor);

// The lambda's captures: the race by reference.
struct SegmentVisitor {
    TESRace* const* ppRace;
};

// External functions (bound by address via FUN_ names)
extern unsigned int BSGeometrySegmentData_GetNumPrimitives(BSGeometrySegmentData const* self, unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex);
extern NiExtraData* NiObjectNET_GetExtraData(NiObjectNET const* self, const BSFixedString& kKey);
extern BGSBodyPartData* TESRace_GetBodyPartData(TESRace const* self);

// src: PC_PDB_2019 0x1405c3260 (<lambda_20415c28efd257cda1f07110c9b9b5d8>::operator(), written as a plain function)
BSVisit::BSVisitControl TESNPC_lambda_20415c28_operator_call(const SegmentVisitor* self, NiAVObject* apChild)
{
    if (apChild) {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData && BSGeometrySegmentData_GetNumPrimitives(pSegmentData, 0, 0xff)) {
                NiExtraData* pExtra = NiObjectNET_GetExtraData(pGeometry, BSConnectPoint_ChildOrigin_TagS);
                if (pExtra) {
                    int isegment = -1;
                    SegmentFinder finder = { self->ppRace, &isegment };
                    NiAVObject* pNode = pExtra->pNode;
                    if (pNode) {
                        bool isBodyPartRoot = true;
                        BGSBodyPartData* pBodyPartData = TESRace_GetBodyPartData(*self->ppRace);
                        bool bContinue = isBodyPartRoot;
                        for (unsigned int i = 0; i < 26 && bContinue; ++i) {
                            if (pBodyPartData->pPartArray[i]) {
                                isBodyPartRoot = pBodyPartData->pPartArray[i]->NodeName.pData != pNode->m_name.pData;
                                if (!isBodyPartRoot)
                                    isegment = pBodyPartData->pPartArray[i]->cGeometrySegmentIndex;
                                bContinue = isBodyPartRoot;
                            }
                        }
                        if (isBodyPartRoot)
                            CheckUpSceneGraph_lambda_9a560339(pNode->m_pkParent, finder);
                        if (isegment >= 0)
                            pSegmentData->uiSegToZeroMap = isegment > 0 ? isegment : 0;
                    }
                }
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace ns_TESNPC_lambda_20415c28_operator_call
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")

// @f4 0x1405c33f0
namespace ns_TESNPC_lambda_9a560339_operator_call {
// src: PDB 1.10.155 (BGSHeadPart::GetHeadPartForRace)
class BGSBodyPartData;

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

struct BGSBodyPart {
    uint64_t name;
    uint8_t pad[0x118];
    uint8_t type;
};

class BGSBodyPartData {
public:
    uint8_t pad[0x58];
    BGSBodyPart* parts[0x1a];

    template <class Func>
    void ForEachPart(Func fn) const {
        bool cont = true;
        for (uint32_t i = 0; i < 0x1a && cont; ++i) {
            if (parts[i] != nullptr)
                cont = fn(parts[i]);
        }
    }
};

struct HeadPartContext {
    uint64_t pad0;
    uint64_t pad1;
    uint64_t name;
};

struct BodyPartOwner {
    TESRace** race;
    uint32_t* valueOut;
};

bool TESNPC_lambda_9a560339_operator_call(BodyPartOwner* owner, HeadPartContext* context) {
    bool result = true;
    uint32_t* valueOut = owner->valueOut;
    BGSBodyPartData* list = owner->race[0]->GetBodyPartData();
    list->ForEachPart([&](BGSBodyPart* data) -> bool {
        result = data->name != context->name;
        if (!result)
            *valueOut = data->type;
        return result;
    });
    return result;
}
}   // namespace ns_TESNPC_lambda_9a560339_operator_call

// @f4 0x1405c34e0
namespace ns_TESNPC_lambda_9048c390_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESNPC_lambda_9048c390_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_9048c390_operator_call

// @f4 0x1405c3560
namespace ns_TESNPC_lambda_a2aed6b5_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_a2aed6b5_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_a2aed6b5_operator_call

// @f4 0x1405c35e0
namespace ns_TESNPC_lambda_d9cfe4d5_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_d9cfe4d5_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_d9cfe4d5_operator_call

// @f4 0x1405c3660
namespace ns_TESNPC_lambda_703fb4a3_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_703fb4a3_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_703fb4a3_operator_call

// @f4 0x1405c36e0
namespace ns_TESNPC_lambda_af4f023f_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_af4f023f_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_af4f023f_operator_call

// @f4 0x1405c3760
namespace ns_TESNPC_lambda_1e85a525_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESNPC_lambda_1e85a525_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESNPC_lambda_1e85a525_operator_call

// @f4 0x1405c37f0
namespace ns_TESNPC_lambda_01f69bba_operator_call {
struct ContainerSlot {
    void* value;
};

struct HandlerContainer {
    ContainerSlot* first;
    ContainerSlot* second;
};

struct StatusObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    uint16_t unkC0;
    uint8_t unkC2;
};

struct IndexObject {
    uint64_t unk00;
    uint32_t index;
    uint32_t unk0c;
};

typedef void (*HandlerFunc)(void* first, IndexObject* context, void* second);
typedef void (*HandlerCallFunc)(void* first, IndexObject* context, void* second, void* extra);

extern HandlerFunc BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[];

int TESNPC_lambda_01f69bba_operator_call(HandlerContainer* container, StatusObject* status, IndexObject* context, void* extra)
{
    if (status != 0) {
        uint8_t flag = status->unkC2;
        if (flag != 0 && flag != 0x2d)
            return 1;
    }

    uint32_t index = context->index & 0x7ff;
    if (index >= 6)
        return 1;

    HandlerFunc handler = BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[(uint64_t)index * 6];
    if (handler == 0)
        return 1;

    ((HandlerCallFunc)handler)(container->first->value, context, container->second->value, extra);
    return 1;
}
}   // namespace ns_TESNPC_lambda_01f69bba_operator_call

// @f4 0x1405c3880
namespace ns_TESNPC_lambda_1d7565dc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESNPC_lambda_1d7565dc_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESNPC_lambda_1d7565dc_operator_call

// @f4 0x1405c38a0
namespace ns_TESNPC_lambda_1d7565dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESNPC_lambda_1d7565dc_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESNPC_lambda_1d7565dc_helper_func_cdecl

// @f4 0x1405c38f0
namespace ns_TESNPC_lambda_5ae331fd_operator_call {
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

bool TESNPC_lambda_5ae331fd_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_5ae331fd_operator_call

// @f4 0x1405c3940
namespace ns_TESNPC_lambda_5ae331fd_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESNPC_lambda_5ae331fd_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESNPC_lambda_5ae331fd_helper_func_cdecl

// @f4 0x1405c39e0
namespace ns_TESNPC_lambda_ccff83c5_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool TESNPC_lambda_ccff83c5_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_ccff83c5_operator_call

// @f4 0x1405c3a30
namespace ns_TESNPC_lambda_ccff83c5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESNPC_lambda_ccff83c5_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_ccff83c5_helper_func_cdecl

// @f4 0x1405c3af0
namespace ns_TESNPC_lambda_c47771f7_operator_call {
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

bool TESNPC_lambda_c47771f7_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESNPC_lambda_c47771f7_operator_call

// @f4 0x1405c3b40
namespace ns_TESNPC_lambda_c47771f7_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESNPC_lambda_c47771f7_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESNPC_lambda_c47771f7_helper_func_cdecl

// @f4 0x1405c3ba0
namespace ns_TESNPC_lambda_47654ae8_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESNPC_lambda_47654ae8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_TESNPC_lambda_47654ae8_operator_call

// @f4 0x1405c3bc0
namespace ns_TESNPC_lambda_47654ae8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESNPC_lambda_47654ae8_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object);
    return true;
}
}   // namespace ns_TESNPC_lambda_47654ae8_helper_func_cdecl

// @f4 0x1405c3bf0
namespace ns_TESNPC_lambda_f76362ca_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESNPC_lambda_f76362ca_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_TESNPC_lambda_f76362ca_operator_call

// @f4 0x1405c3c10
namespace ns_TESNPC_lambda_f76362ca_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESNPC_lambda_f76362ca_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, object);
    return true;
}
}   // namespace ns_TESNPC_lambda_f76362ca_helper_func_cdecl

// @f4 0x1405c3cb0
namespace ns_TESNPC_lambda_ed01a8b5_operator_call {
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
}   // namespace ns_TESNPC_lambda_ed01a8b5_operator_call

// @f4 0x1405c3cf0
namespace ns_TESNPC_lambda_161bbcd6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESNPC_lambda_161bbcd6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TESNPC_lambda_161bbcd6_operator_call

// @f4 0x1405c3d30
namespace ns_TESNPC_lambda_2b5e59b9_operator_call {
// src: PC_PDB_2019 0x1405c3d30 (declaration types; members are read and written at byte offsets)

void BGSPropertySheet_SetPropertyValue(uint8_t*, uint8_t*, float);

uint32_t TESNPC_lambda_2b5e59b9_operator_call(uint8_t* a0, uint8_t* a1)
{
    uint32_t t0;
    uint64_t t1;
    uint64_t t2;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)) != 0xa)) {
            if ((*(uint32_t*)(a1 + 0x170) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)))) {
                if (((uint8_t)((uint8_t)(*(uint32_t*)(a1 + 0x16c) >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
                    BGSPropertySheet_SetPropertyValue((uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x8)) + (uint64_t)0x1a0), a1, 0.0f);
                }
            }
        } else {
            t0 = *(uint32_t*)(a1 + 0x16c);
            if (((uint8_t)((uint8_t)(t0 >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
                t1 = *(uint64_t*)(a0 + 0x8);
                t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
                BGSPropertySheet_SetPropertyValue((uint8_t*)(t2 + (uint64_t)0x1a0), a1, 0.0f);
            }
        }
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_2b5e59b9_operator_call

// @f4 0x1405c3da0
namespace ns_TESNPC_lambda_42c641d7_operator_call {
class ActorValueInfo {
public:
    uint8_t unk000[0x16c];
    uint32_t uiFlags;           // 0x16c
    uint32_t eSkillType;        // 0x170

    bool IsHidden() const { return ((uiFlags >> 1) & 1) != 0; }
};

class BGSPropertySheet {
public:
    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);
};

struct NPCSkillData {
    uint8_t unk00[0x12];
    uint8_t ucSkillValues[1];   // 0x12
};

class TESNPC {
public:
    uint8_t unk000[0x1a0];
    BGSPropertySheet PropertySheet; // 0x1a0
};

// The values the skill loader walks through.
struct SkillLoadState {
    TESNPC* pNPC;               // 0x00
    NPCSkillData* pData;        // 0x08
    uint32_t* pIndex;           // 0x10
};

enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

// Closure of the per-actor-value lambda in the NPC skill loader.
struct LoadSkillFunctor {
    const uint32_t* pSkillType;     // 0x00
    SkillLoadState* pState;         // 0x08

    ForEachResult TESNPC_lambda_42c641d7_operator_call(ActorValueInfo* apForm);
};

// Sets one skill value from the loaded data for each matching actor value.
ForEachResult LoadSkillFunctor::TESNPC_lambda_42c641d7_operator_call(ActorValueInfo* apForm)
{
    if (apForm) {
        uint32_t skillType = *pSkillType;
        if ((skillType == 10 || apForm->eSkillType == skillType) && !apForm->IsHidden()) {
            SkillLoadState* state = pState;
            float value = state->pData->ucSkillValues[(*state->pIndex)++];
            state->pNPC->PropertySheet.SetPropertyValue(*apForm, value);
        }
    }
    return FOR_EACH_CONTINUE;
}
}   // namespace ns_TESNPC_lambda_42c641d7_operator_call

// @f4 0x1405c3e20
namespace ns_TESNPC_lambda_0af681fb_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int TESNPC_lambda_f273d939_operator_call(void*, void*);
int TESNPC_lambda_0af681fb_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_uint(arg2, 0)) {
        return TESNPC_lambda_f273d939_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_0af681fb_operator_call

// @f4 0x1405c3ea0
namespace ns_TESNPC_lambda_fee5c5e4_operator_call {
// src: reasoned. A lambda body from TESNPC.cpp, written as a plain function over its by-reference captures:
// for each entry it notes which of the two entry kinds it has seen, and for entries of the wanted kind
// (3 = any) it runs the handler registered for the entry's type, unless the form is of the wrong kind.

class TESForm;

// One entry: the low 11 bits of the packed word are its type, the next two bits its kind.
struct PackedEntry
{
    enum
    {
        kTypeMask = 0x7FF,
        kKindShift = 11,
        kKindMask = 3,
        kKindAny = 3
    };

    unsigned int GetType() const { return uiPacked & kTypeMask; }
    unsigned int GetKind() const { return (uiPacked >> kKindShift) & kKindMask; }

    void* pData;            // 00
    unsigned int uiPacked;  // 08
};

// The handler table, one 0x30-byte record per entry type.
typedef void (*EntryHandler)(void* apTarget, PackedEntry* apEntry, void* apSource, bool abFlag);
struct EntryHandlerRecord
{
    EntryHandler pHandler;  // 00
    void* pUnused[5];
};
extern EntryHandlerRecord BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[6];

// The form whose kind byte (+0xc2) filters the handlers.
class TESForm
{
public:
    char unk00[0xc2];
    unsigned char ucKind;   // c2
};

// The captures of the enclosing lambda that this one reaches through.
struct OuterCaptures
{
    void** ppTarget;    // 00
    void** ppSource;    // 08
};

struct Captures
{
    unsigned int* puiWantedKind;    // 00
    bool* pbSawKind1;               // 08
    bool* pbSawKind2;               // 10
    OuterCaptures* pOuter;          // 18
    TESForm** ppForm;               // 20
    bool* pbFlag;                   // 28
};

int TESNPC_lambda_fee5c5e4_operator_call(Captures* apCaptures, PackedEntry* apEntry)
{
    if (*apCaptures->puiWantedKind != PackedEntry::kKindAny)
    {
        unsigned int uiKind = apEntry->GetKind();
        if (uiKind == 1)
            *apCaptures->pbSawKind1 = true;
        else if (uiKind == 2)
            *apCaptures->pbSawKind2 = true;
    }

    unsigned int uiWanted = *apCaptures->puiWantedKind;
    if (uiWanted == PackedEntry::kKindAny || apEntry->GetKind() == uiWanted)
    {
        bool bFlag = *apCaptures->pbFlag;
        TESForm* pForm = *apCaptures->ppForm;
        OuterCaptures* pOuter = apCaptures->pOuter;
        if (!pForm || !pForm->ucKind || pForm->ucKind == 0x2d)
        {
            unsigned int uiType = apEntry->GetType();
            if (uiType < 6)
            {
                EntryHandler pHandler = BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[uiType].pHandler;
                if (pHandler)
                    pHandler(*pOuter->ppTarget, apEntry, *pOuter->ppSource, bFlag);
            }
        }
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_fee5c5e4_operator_call

// @f4 0x1405c4040
namespace ns_TESNPC_lambda_3fd26022_operator_call {
struct VisitContext;

// Visited item; its list lives at 0x88 and its category at 0xc5.
struct VisitedItem
{
    uint8_t headerData[0x88];
    uint8_t list[0x3d];  // 0x88
    uint8_t category;    // 0xc5
};

// Captured state of the visitor: an optional category filter plus the slots it reports through.
struct CategoryVisitor
{
    const bool* filterEnabled;
    const uint8_t* category;      // 0x08
    VisitedItem** current;        // 0x10
    bool* currentFlag;            // 0x18
    VisitContext* context;        // 0x20
};

void BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(void* list, VisitContext* context);

// Visits one item: when it passes the filter, publishes it, processes its list, then clears the current item.
uint32_t TESNPC_lambda_3fd26022_operator_call(CategoryVisitor* visitor, VisitedItem* item, uint32_t index, bool flag)
{
    if (!*visitor->filterEnabled || item->category == *visitor->category)
    {
        *visitor->current = item;
        *visitor->currentFlag = flag;
        BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(item->list, visitor->context);
        *visitor->current = 0;
        *visitor->currentFlag = true;
    }
    return 1;
}
}   // namespace ns_TESNPC_lambda_3fd26022_operator_call

// @f4 0x1405c4110
namespace ns_TESNPC_lambda_caa849f6_operator_call {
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
int TESNPC_lambda_caa849f6_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_TESNPC_lambda_caa849f6_operator_call

// @f4 0x1405c41d0
namespace ns_TESNPC_lambda_31775d25_operator_call {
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

extern void BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(WorkSection* section, void* context);

int TESNPC_lambda_31775d25_operator_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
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
    BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace ns_TESNPC_lambda_31775d25_operator_call

// @f4 0x1405c4270
namespace ns_TESNPC_lambda_b05b8bcf_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t TESNPC_lambda_14c9fea1_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = TESNPC_lambda_14c9fea1_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t TESNPC_lambda_b05b8bcf_operator_call(const Entry* entry);
};

int32_t EntryVisitor::TESNPC_lambda_b05b8bcf_operator_call(const Entry* entry)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace ns_TESNPC_lambda_b05b8bcf_operator_call

// @f4 0x1405c42f0
namespace ns_TESNPC_lambda_2a6cbed1_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int TESNPC_lambda_31775d25_operator_call(void* object, void* found, uint32_t* source);

int TESNPC_lambda_2a6cbed1_operator_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return TESNPC_lambda_31775d25_operator_call(*object, found, source);
    return 1;
}
}   // namespace ns_TESNPC_lambda_2a6cbed1_operator_call

// @f4 0x1405c4340
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3 {
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3(BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct* self, const uint8_t* src)
{
    const uint8_t* p = src + 2;
    uint64_t count = 2;
    do
    {
        self->unk10[0] = p[-2];
        ++self->unk10;
        self->unk10[0] = p[-1];
        ++self->unk10;
        self->unk10[0] = p[0];
        ++self->unk10;
        self->unk10[0] = p[1];
        ++self->unk10;
        self->unk10[0] = p[2];
        ++self->unk10;
        self->unk10[0] = p[3];
        ++self->unk10;
        p += 6;
        --count;
    } while (count != 0);
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3

// @f4 0x1405c43c0
namespace ns_BSTObjectArena_Add_NiAVObject_6 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object2* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(void*, void*);

int BSTObjectArena_Add_NiAVObject_6(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        Object4* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value3->vf1();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace ns_BSTObjectArena_Add_NiAVObject_6

// @f4 0x1405c4410
namespace ns_AddUnique_BGSHeadPart_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace ns_AddUnique_BGSHeadPart_BSScrapArrayAllocator

// @f4 0x1405c44c0
namespace ns_AddUnique_BGSRelationship_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BGSRelationship_BSTArrayHeapAllocator(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_BGSRelationship_BSTArrayHeapAllocator

// @f4 0x1405c4570
namespace ns_BGSMod_Property_Mod_Apply_short {
struct Arg2;
struct Arg1;

struct Arg2
{
	short u0;
};

struct Arg1
{
	short u0;
};

unsigned short BGSMod_Property_Mod_StepValue_int(unsigned __int64, unsigned int, unsigned int);

void BGSMod_Property_Mod_Apply_short(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	unsigned short r0 = BGSMod_Property_Mod_StepValue_int(auiArg0, apArg1->u0, apArg2->u0);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned short)v0;
}
}   // namespace ns_BGSMod_Property_Mod_Apply_short

// @f4 0x1405c4590
namespace ns_ArrayPartitionRecursive_TESNPC {
struct SortItem;

typedef int (*ItemCompare)(SortItem* const* a, SortItem* const* b);

struct SortArray
{
    void* allocator;            // 0x00
    SortItem** data;  // 0x08
};

static inline void SwapItems(SortItem** a, SortItem** b)
{
    SortItem* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t ArrayPartitionRecursive_TESNPC(SortArray* self, ItemCompare compare, uint32_t low, uint32_t high)
{
    SortItem** pivot = &self->data[low];
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem** items = self->data;
            if (compare(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem** items = self->data;
            if (compare(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems(&self->data[j], &self->data[i]);
    }
    SwapItems(&self->data[j], &self->data[low]);
    return j;
}
}   // namespace ns_ArrayPartitionRecursive_TESNPC

// @f4 0x1405c4660
namespace ns_ArrayQuickSortRecursive_TESNPC {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_TESNPC(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_TESNPC(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_TESNPC(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESNPC(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_TESNPC

// @f4 0x1405c4710
namespace ns_CheckUpSceneGraph_lambda_9a560339 {
struct SceneObject
{
    void* vtable;
    uint32_t referenceCount;
    const char* name;
    void* controller;
    void* extraData;
    SceneObject* parent;
};

struct NodeSearch;

bool TESNPC_lambda_9a560339_operator_call(NodeSearch* search, const SceneObject* node);

SceneObject* CheckUpSceneGraph_lambda_9a560339(SceneObject* node, NodeSearch* search)
{
    SceneObject* result = 0;
    if (node)
    {
        result = TESNPC_lambda_9a560339_operator_call(search, node) ? CheckUpSceneGraph_lambda_9a560339(node->parent, search) : node;
    }
    return result;
}
}   // namespace ns_CheckUpSceneGraph_lambda_9a560339

// @f4 0x1405c4770
namespace ns_BSTBTreePolicy_ClearEachImpl_BGSCharacterMorph {
// A node in the managed list; its successor link sits at offset 0x30.
struct ListNode {
    char pad[0x30];
    ListNode* next;
};

// The owning container: a lock word, a held block, and the list head.
struct Owner {
    char pad0[8];
    uint32_t field8;
    uint32_t padC;
    void* field10;
    ListNode* head;
};

void BSTBTreePolicy_ClearNode_BGSCharacterMorph(Owner* self, void* block, void* arg, bool flag);
void BSTObjectArenaScrapAlloc_Deallocate(Owner* self, ListNode* node);

void BSTBTreePolicy_ClearEachImpl_BGSCharacterMorph(Owner* self, void* arg, bool flag) {
    BSTBTreePolicy_ClearNode_BGSCharacterMorph(self, &self->field10, arg, flag);
    if (flag) {
        ListNode* node = self->head;
        while (node) {
            ListNode* old = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(self, old);
        }
    }
    self->field8 = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BGSCharacterMorph

// @f4 0x1405c47d0
namespace ns_BSTBTreePolicy_ClearNode_BGSCharacterMorph {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BGSCharacterMorph(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BGSCharacterMorph(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BGSCharacterMorph(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BGSCharacterMorph

// @f4 0x1405c48d0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor {
struct ScatterEntry
{
    unsigned int key;
    float value;
    ScatterEntry* next;
};

struct ExtractValueFunctor
{
    float* pValue;
    bool operator()(const float& v) { *pValue = v; return true; }
};

struct ScatterKernel
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    bool BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(ScatterEntry* apTable, unsigned int auiHashValue,
                       const unsigned int& arKey, ExtractValueFunctor& arFunctor);
};

// addr: 0x1405c48d0
// src: PC_PDB_2019 0x1405c48d0
// src: public symbol name, PC_PDB_2019 0x1405c48d0
bool ScatterKernel::BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor(ScatterEntry* apTable, unsigned int auiHashValue,
                                            const unsigned int& arKey, ExtractValueFunctor& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        ScatterEntry* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->next) {
            ScatterEntry* pPrev = 0;
            do {
                if (pEntry->key == arKey) {
                    bRemoved = arFunctor(pEntry->value);
                    if (bRemoved) {
                        ScatterEntry* pNext = pEntry->next;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->next = pTerminator;
                            pEntry->next = 0;
                        } else {
                            pEntry->next = 0;
                            memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                            pNext->next = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->next;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_float_AlwaysMatchExtractValueFunctor

// @f4 0x1405c49b0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSHeadPart

// @f4 0x1405c4a90
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_Actor

// @f4 0x1405c4b70
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph {
struct ScatterEntry {
    uint32_t key;
    uint32_t val;
    uint8_t padVal[32];
    ScatterEntry* next;
};

struct OutFunctor {
    uint32_t* outVal;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x1405c4b70
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    (void)out;
                    ScatterEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSCharacterMorph

// @f4 0x1405c4c40
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float {
struct ScatterEntry {
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float(ScatterTable* table, ScatterEntry* entries, uint32_t hash,
                   const void* const& key)
{
    bool removed = false;
    if (entries) {
        ScatterEntry* entry = &entries[size_t(table->capacity - 1) & size_t(hash)];
        if (entry->next) {
            const void* wanted = key;
            ScatterEntry* previous = 0;
            do {
                if (entry->key == wanted) {
                    ScatterEntry* successor = entry->next;
                    removed = true;
                    if (successor == table->chainEnd) {
                        if (previous)
                            previous->next = table->chainEnd;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), successor, sizeof(*entry));
                        successor->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_float

// @f4 0x1405c4d10
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_0ff3e5d8 {
extern "C" {
    int __fastcall TESNPC_lambda_0ff3e5d8_operator_call(void* ctx, uint32_t key, float val, bool* removeFlag);
    void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct Entry {
    uint32_t key;
    float val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;
    void ForEachRemovable(void* ctx);
};

// Iterates scatter-table float entries with a visitor callback and erases flagged items.
// src: PC_PDB_2019 0x1405c4d10
void Table::ForEachRemovable(void* ctx) {
    Entry* cur = 0;
    Entry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : 0;
    int cont = 1;
    while (cur != end2 && cont == 1) {
        bool removeItem = false;
        cont = TESNPC_lambda_0ff3e5d8_operator_call(ctx, cur->key, cur->val, &removeItem);
        if (removeItem) {
            Entry* next = cur->next;
            if (next) {
                Entry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    Entry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_0ff3e5d8

// @f4 0x1405c4e80
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_c93269ff {
extern "C" {
void* __fastcall TESRace_GetMorphSlider(void* owner, uint32_t key);
void* __fastcall TESRace_GetMorphPreset(void* owner, uint32_t key);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x1405c4e80
    void PruneMissingMorphs(void*** ctx);
};
void IterTable::PruneMissingMorphs(void*** ctx) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        uint32_t k = cur->key;
        if (!TESRace_GetMorphSlider(**ctx, k) && !TESRace_GetMorphPreset(**ctx, k)) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) { bucket = bucket->next; }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_c93269ff

// @f4 0x1405c5110
namespace ns_BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(float* item) : item(item) {}
    float& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    float* item;
};

class Unknown_Array;

// FloatArray::SetSize.  src: f4decomp_symbols.json
bool BSTArray_float_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);

// A BSTArray<float> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        float* first = nullptr;
        if (size) {
            first = static_cast<float*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        float* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<float*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    float& operator[](uint32_t index) { return static_cast<float*>(data)[index]; }

    // Copies every value of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator(Unknown_Array& arDestArray);
};

bool Unknown_Array::BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_float_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(float))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(float));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) float(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_CopyTo_float_BSTArrayHeapAllocator

// @f4 0x1405c5290
namespace ns_BSTArray_CopyTo_TESBoundObject {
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

    void BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_TESBoundObject(const Unknown_Array* source, Unknown_Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_TESBoundObject_BSTArrayHeapAllocator_SetSize(source->size);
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
}   // namespace ns_BSTArray_CopyTo_TESBoundObject

// @f4 0x1405c5420
namespace ns_BSTHashMapBase_CopyTo_float {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor_uint_float(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl_float_BSTDefaultScatterTable(Inner* inner, Container** source);

void BSTHashMapBase_CopyTo_float(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                BSTScatterTableKernel_NoOpFunctor_uint_float(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    BSTScatterTableBase_ForEachImpl_float_BSTDefaultScatterTable(&self->inner, &temp);
}
}   // namespace ns_BSTHashMapBase_CopyTo_float

// @f4 0x1405c54c0
namespace ns_BSTHashMapBase_CopyTo_BGSCharacterMorph {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc];
    int mc;
    int m10;
    int m14;
    uint8_t pad18[0x10];
    void* m28;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct StackObj40
{
    void* m0;
};

void BSTScatterTableKernel_NoOpFunctor_Transform(void*, void*);
void BSTScatterTableBase_ForEachImpl_BGSCharacterMorph_Transform(void*, void*);

void BSTHashMapBase_CopyTo_BGSCharacterMorph(Object3* arRhs, Object* apArg1)
{
    StackObj40 tmp;
    if ((void*)arRhs != (void*)apArg1)
    {
        if (apArg1->m28 != 0)
        {
            if (apArg1->mc != 0)
            {
                Object2* cur = (Object2*)apArg1->m28;
                int i = apArg1->mc;
                do
                {
                    --i;
                    if (cur->m28 != 0)
                    {
                        BSTScatterTableKernel_NoOpFunctor_Transform(cur, (uint8_t*)cur + 4);
                        cur->m28 = 0;
                    }
                    cur = (Object2*)((uint8_t*)cur + 0x30);
                } while (i != 0);
            }
        }
        else
        {
            apArg1->mc = 0;
        }
        apArg1->m10 = apArg1->mc;
        apArg1->m14 = apArg1->mc;
        tmp.m0 = apArg1;
        BSTScatterTableBase_ForEachImpl_BGSCharacterMorph_Transform((uint8_t*)arRhs + 8, &tmp);
    }
}
}   // namespace ns_BSTHashMapBase_CopyTo_BGSCharacterMorph

// @f4 0x1405c5560
namespace ns_Find_MenuOpenCloseEvent_ArrayEqualFunctor {
struct Object;

struct ObjectArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

int32_t Find_MenuOpenCloseEvent_ArrayEqualFunctor(const ObjectArray* array, Object* const& object, uint32_t first)
{
    const uint32_t count = array->count;
    int32_t found = -1;
    for (uint32_t index = first; index < count && found == -1; ++index)
    {
        if (array->entries[index] == object)
            found = static_cast<int32_t>(index);
    }
    return found;
}
}   // namespace ns_Find_MenuOpenCloseEvent_ArrayEqualFunctor

// @f4 0x1405c55b0
namespace ns_Find_BSTEventSink_MenuOpenCloseEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MenuOpenCloseEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MenuOpenCloseEvent

// @f4 0x1405c5600
namespace ns_Find_BGSHeadPart_BSScrapArrayAllocator {
int32_t Find_BGSHeadPart_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_BGSHeadPart_BSScrapArrayAllocator

// @f4 0x1405c5650
namespace ns_Find_BGSHeadPart_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSHeadPart_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSHeadPart_ArrayEqualFunctor

// @f4 0x1405c56a0
namespace ns_Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_TESNPC {
struct Entry;

struct EntryList
{
    const void* dispatchTable;
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_TESNPC(const EntryList* list, Entry* const& key)
{
    const uint32_t count = list->count;
    uint32_t found = uint32_t(-1);
    uint32_t index = 0;
    if (count)
    {
        size_t offset = 0;
        do
        {
            if (found != uint32_t(-1))
                break;
            Entry* const* entry = reinterpret_cast<Entry* const*>(
                reinterpret_cast<const uint8_t*>(list->entries) + offset);
            if (*entry == key)
                found = index;
            ++index;
            offset += sizeof(Entry*);
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_TESNPC

// @f4 0x1405c56f0
namespace ns_Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_uint {
int32_t Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_uint(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_BGSHeadPart_BSScrapArrayAllocator_BGSHeadPart_uint

// @f4 0x1405c5740
namespace ns_Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_uint {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_uint(void* const& value, uint32_t first) const;
};

uint32_t PointerArray::Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_uint(void* const& value, uint32_t first) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = first; index < count && found == uint32_t(-1); ++index)
    {
        if (entries[index] == value)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_uint

// @f4 0x1405c5790
namespace ns_Find_BGSRelationship {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSRelationship(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSRelationship

// @f4 0x1405c57e0
namespace ns_Find_BGSRelationship_BSTArrayHeapAllocator_BGSRelationship {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSRelationship_BSTArrayHeapAllocator_BGSRelationship(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSRelationship_BSTArrayHeapAllocator_BGSRelationship

// @f4 0x1405c5830
namespace ns_Find_BSGeometry_6 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    void* items[6];
    Block* next;
};

struct SegmentIterator {
    void** current;
    Block* block;

    SegmentIterator(void** position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedArray* array, const void** value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    Block* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_BSGeometry_6

// @f4 0x1405c5900
namespace ns_Find_NiNode_6 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    void* items[6];
    Block* next;
};

struct SegmentIterator {
    void** current;
    Block* block;

    SegmentIterator(void** position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedArray* array, const void** value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    Block* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_NiNode_6

// @f4 0x1405c59f0
namespace ns_Find_TESNPC {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESNPC(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESNPC

// @f4 0x1405c5b40
namespace ns_BSTArray_ForEach_FindMinMaxRelationships {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class and member names)
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL {
        RELATIONSHIP_LEVEL_LOVER = 0
    };

    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

// src: PC_PDB_2019 (class and field names)
struct FindMinMaxRelationships {
    BSContainer::ForEachResult operator()(BGSRelationship* apRelationship)
    {
        if (apRelationship) {
            const int iValue = BGSRelationship::GetRelationshipValue(apRelationship->GetRelationshipLevel());
            if (iValue > iBest) {
                iBest = iValue;
                pBest = apRelationship;
            }
            if (iValue < iWorst) {
                iWorst = iValue;
                pWorst = apRelationship;
            }
        }
        return BSContainer::Continue;
    }

    const BGSRelationship* pBest;
    int iBest;
    const BGSRelationship* pWorst;
    int iWorst;
};

// src: PC_PDB_2019 0x1405c5b40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSRelationship*, BSTArrayHeapAllocator>::ForEach(FindMinMaxRelationships&);
}   // namespace ns_BSTArray_ForEach_FindMinMaxRelationships

// @f4 0x1405c5bd0
namespace ns_BSTArray_ForEach_MakeFriendanEnemyofPlayerfunctor {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESNPC;

class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL { kLevel6 = 6 };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);

    char pad[0x28];
    TESNPC* pNPC;   // 0x28
};

class Actor
{
public:
    TESNPC* GetNPC() const;
};

extern Actor* pPlayer_2;

struct MakeFriendanEnemyofPlayerfunctor
{
    BSContainer::ForEachResult operator()(BGSRelationship* apRelationship)
    {
        if (apRelationship && apRelationship->GetRelationshipLevel() <= 3)
        {
            TESNPC* pNPC = apRelationship->pNPC;
            BGSRelationship::SetRelationshipLevel(pNPC, pPlayer_2->GetNPC(), (BGSRelationship::RELATIONSHIP_LEVEL)6);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1405c5bd0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSRelationship*, BSTArrayHeapAllocator>::ForEach<MakeFriendanEnemyofPlayerfunctor>(MakeFriendanEnemyofPlayerfunctor& functor)
{
    BGSRelationship** it = begin();
    BGSRelationship** last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_MakeFriendanEnemyofPlayerfunctor

// @f4 0x1405c5c60
namespace ns_BSTArray_ForEach_BGSHeadPart_BSScrapArrayAllocator_TESNPCHelper_MergeHeadPartsFunctor {
class Item;

class ItemVisitor
{
public:
    uint32_t TESNPCHelper_MergeHeadPartsFunctor_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_BGSHeadPart_BSScrapArrayAllocator_TESNPCHelper_MergeHeadPartsFunctor(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_BGSHeadPart_BSScrapArrayAllocator_TESNPCHelper_MergeHeadPartsFunctor(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->TESNPCHelper_MergeHeadPartsFunctor_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSHeadPart_BSScrapArrayAllocator_TESNPCHelper_MergeHeadPartsFunctor

// @f4 0x1405c5cd0
namespace ns_BSTArray_ForEach_BGSHeadPart {
struct Item;
struct Context;

uint32_t TESNPCHelper_MergeHeadPartsFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_BGSHeadPart(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESNPCHelper_MergeHeadPartsFunctor_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BGSHeadPart

// @f4 0x1405c5d40
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_RemovePartsFromList {
class Item;

class ItemVisitor
{
public:
    uint32_t RemovePartsFromList_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_RemovePartsFromList(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_RemovePartsFromList(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->RemovePartsFromList_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ForEach_RemovePartsFromList

// @f4 0x1405c5db0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int TESNPC_lambda_f273d939_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return TESNPC_lambda_f273d939_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb

// @f4 0x1405c5e40
namespace ns_BGSInventoryList_ForEach_lambda_0af681fb {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_0af681fb(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_0af681fb(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0af681fb(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_0af681fb

// @f4 0x1405c5f50
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_978094a8 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_978094a8(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_978094a8

// @f4 0x1405c5fd0
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_b294399e {
class Node;

extern "C" void TESNPC_RemoveHeadPart(void* object, Node* element, uint8_t flag);

class NodeArray
{
public:
    uint32_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_b294399e(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_b294399e(NodeArray* target)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        TESNPC_RemoveHeadPart(*(void**)target, *current, 1);
    return 1;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_b294399e

// @f4 0x1405c6040
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_fdc2ba58 {
struct Form;
struct FormVisitor;

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Form** Iterator(uint32_t index) const
    {
        Form** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

struct FormVisitorRef
{
    FormVisitor* visitor;
};

void TESNPC_AddHeadPart(FormVisitor* visitor, Form* form, bool includeChildren,
                    uint32_t depth, bool includeDisabled);

uint32_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_fdc2ba58(const FormArray* forms, const FormVisitorRef* visitor)
{
    Form** current = forms->Iterator(0);
    Form** end = forms->Iterator(forms->count);
    for (; current != end; ++current)
        TESNPC_AddHeadPart(visitor->visitor, *current, true, 0, true);

    return 1;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_ForEach_lambda_fdc2ba58

// @f4 0x1405c60b0
namespace ns_ActorValue_ForEachActorValue_lambda_52269e97 {
class TESForm {}; // Partial base declaration.
class ActorValueInfo;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(const iterator& aRhs) : pEntry(aRhs.pEntry) {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType { kType5 = 5, kAllTypes = 10 };
    template <class F> static void ForEachActorValue(const F& arFunctor, AVType aeType);

    // Partial layout: one ActorValueInfo* per named actor value, then unnamed fields up to the array.
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
    uint64_t uiUnknown3C0; // meaning unknown
    uint64_t uiUnknown3C8; // meaning unknown
    uint64_t uiUnknown3D0; // meaning unknown
    uint64_t uiUnknown3D8; // meaning unknown
    uint64_t uiUnknown3E0; // meaning unknown
    uint64_t uiUnknown3E8; // meaning unknown
    uint64_t uiUnknown3F0; // meaning unknown
    uint64_t uiUnknown3F8; // meaning unknown
    uint64_t uiUnknown400; // meaning unknown
    uint64_t uiUnknown408; // meaning unknown
    uint64_t uiUnknown410; // meaning unknown
    uint64_t uiUnknown418; // meaning unknown
    uint64_t uiUnknown420; // meaning unknown
    uint64_t uiUnknown428; // meaning unknown
    uint64_t uiUnknown430; // meaning unknown
    BSTArray<ActorValueInfo*> type5Values; // name guessed
};

class ActorValueInfo : public TESForm
{
public:
    bool HasFlag(unsigned int bit) const { return ((uFlags >> bit) & 1) != 0; } // name guessed
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    uint64_t uiUnknown68; // meaning unknown
    uint64_t uiUnknown70; // meaning unknown
    uint64_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    uint64_t uiUnknownC8; // meaning unknown
    uint64_t uiUnknownD0; // meaning unknown
    uint64_t uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    uint64_t uiUnknownE8; // meaning unknown
    uint64_t uiUnknownF0; // meaning unknown
    uint64_t uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint32_t uiUnknown168; // meaning unknown
    uint32_t uFlags;
    ActorValue::AVType eAVType;
};

class TESDataHandler
{
public:
    // Partial layout: one array per form type, starting at +0x68 in the full class.
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    BSTArray<TESForm*> formArrays[159];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // pinstanceS

class BGSPropertySheet
{
public:
    void SetPropertyValue(const ActorValueInfo&, float);
};

// Partial layout: the property sheet sub-object is at +0x1A0 in the full class.
class TESNPC
{
public:
    uint64_t uiUnknown000; // meaning unknown
    uint64_t uiUnknown008; // meaning unknown
    uint64_t uiUnknown010; // meaning unknown
    uint64_t uiUnknown018; // meaning unknown
    uint64_t uiUnknown020; // meaning unknown
    uint64_t uiUnknown028; // meaning unknown
    uint64_t uiUnknown030; // meaning unknown
    uint64_t uiUnknown038; // meaning unknown
    uint64_t uiUnknown040; // meaning unknown
    uint64_t uiUnknown048; // meaning unknown
    uint64_t uiUnknown050; // meaning unknown
    uint64_t uiUnknown058; // meaning unknown
    uint64_t uiUnknown060; // meaning unknown
    uint64_t uiUnknown068; // meaning unknown
    uint64_t uiUnknown070; // meaning unknown
    uint64_t uiUnknown078; // meaning unknown
    uint64_t uiUnknown080; // meaning unknown
    uint64_t uiUnknown088; // meaning unknown
    uint64_t uiUnknown090; // meaning unknown
    uint64_t uiUnknown098; // meaning unknown
    uint64_t uiUnknown0A0; // meaning unknown
    uint64_t uiUnknown0A8; // meaning unknown
    uint64_t uiUnknown0B0; // meaning unknown
    uint64_t uiUnknown0B8; // meaning unknown
    uint64_t uiUnknown0C0; // meaning unknown
    uint64_t uiUnknown0C8; // meaning unknown
    uint64_t uiUnknown0D0; // meaning unknown
    uint64_t uiUnknown0D8; // meaning unknown
    uint64_t uiUnknown0E0; // meaning unknown
    uint64_t uiUnknown0E8; // meaning unknown
    uint64_t uiUnknown0F0; // meaning unknown
    uint64_t uiUnknown0F8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint64_t uiUnknown168; // meaning unknown
    uint64_t uiUnknown170; // meaning unknown
    uint64_t uiUnknown178; // meaning unknown
    uint64_t uiUnknown180; // meaning unknown
    uint64_t uiUnknown188; // meaning unknown
    uint64_t uiUnknown190; // meaning unknown
    uint64_t uiUnknown198; // meaning unknown
    BGSPropertySheet kPropertySheet;
};

// The lambda in TESNPC.cpp that clears one property; it captures the TESNPC (this).
class lambda_52269e97c076955c498720647ab1a299
{
public:
    void operator()(const ActorValueInfo& arInfo) const
    {
        pThis->kPropertySheet.SetPropertyValue(arInfo, 0.0f);
    }

    TESNPC* pThis;
};

// src: PC_PDB_2019 0x1405c60b0
template <>
void ActorValue::ForEachActorValue<lambda_52269e97c076955c498720647ab1a299>(const lambda_52269e97c076955c498720647ab1a299& arFunctor, AVType aeType)
{
    if (aeType == kType5)
    {
        auto& values = QInstance().type5Values;
        for (auto it = values.begin(), end = values.end(); it != end; ++it)
        {
            if (*it)
                arFunctor(**it);
        }
    }
    else
    {
        const unsigned int actorValueInfoFormType = 98;
        auto& forms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[actorValueInfoFormType];
        for (auto it = forms.begin(), end = forms.end(); it != end; ++it)
        {
            ActorValueInfo* info = static_cast<ActorValueInfo*>(*it);
            if (info && (aeType == kAllTypes || info->eAVType == aeType) &&
                !info->HasFlag(1))
                arFunctor(*info);
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_52269e97

// @f4 0x1405c61b0
namespace ns_ActorValue_ForEachActorValue_lambda_6cba09bc {
template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Item;

struct Settings {
    uint8_t unk000[0x438];
    Array<Item*> items;
};
Settings* BSTSingletonImplicit_ActorValue_QInstance();

struct Graph {
    uint8_t unk000[0x1a0];
    uint8_t values[8];
};
void BGSPropertySheet_SetPropertyValue(void* values, Item* item, float weight);

struct ByteBuffer {
    uint8_t unk00[0x12];
    uint8_t bytes[1];
};

struct Loader;
struct LoadCallback {
    int32_t* type;
    Loader* loader;
};
struct Queue;
extern Queue* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_ForEachFormOfType_lambda_42c641d7(Queue* queue, int32_t id, LoadCallback* callback);

struct Loader {
    void ActorValue_ForEachActorValue_lambda_6cba09bc(int32_t type);

    Graph* graph;
    ByteBuffer* buffer;
    uint32_t* cursor;
};

// Reads one weight per item, or defers to the queue.
void Loader::ActorValue_ForEachActorValue_lambda_6cba09bc(int32_t type) {
    if (type == 5) {
        Settings* settings = BSTSingletonImplicit_ActorValue_QInstance();
        for (Array<Item*>::It it = settings->items.begin(), last = settings->items.end(); it != last; ++it) {
            Item* item = *it;
            if (item) {
                float weight = buffer->bytes[(*cursor)++];
                BGSPropertySheet_SetPropertyValue(graph->values, item, weight);
            }
        }
    } else {
        LoadCallback callback = { &type, this };
        TESDataHandler_ForEachFormOfType_lambda_42c641d7(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x62, &callback);
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_6cba09bc

// @f4 0x1405c6270
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_14c9fea1 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_14c9fea1(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_14c9fea1

// @f4 0x1405c62a0
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3fd26022 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3fd26022(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3fd26022

// @f4 0x1405c62d0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_fb4f32e8_lambda_af8432db

// @f4 0x1405c6450
namespace ns_NiNode_ForEachChild_lambda_20415c28 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class NiAVObject;
class NiNode;
class BSGeometry;
class BSGeometrySegmentData;
class BGSBodyPartData;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;
};

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const
    {
        for (unsigned int i = 0; i < m_kChildren.GetSize(); ++i)
        {
            NiAVObject* pChild = m_kChildren.GetAt(i);
            if (pChild && aFunctor(pChild) == BSContainer::FER_STOP)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }

    unsigned char m_aucAVObjectData[0x120 - 0x30];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometrySegmentData
{
public:
    unsigned int GetNumPrimitives(unsigned int uiStart, unsigned int uiCount) const;
    void SetSegToZeroMap(unsigned int uiSegment) { uiSegToZeroMap = uiSegment; }

    unsigned char m_aucData[0x38];
    unsigned int uiSegToZeroMap;
};

class BSGeometry : public NiAVObject
{
public:
    virtual void VirtualSlot09();
    virtual void VirtualSlot0A();
    virtual void VirtualSlot0B();
    virtual void VirtualSlot0C();
    virtual void VirtualSlot0D();
    virtual void VirtualSlot0E();
    virtual void VirtualSlot0F();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot1A();
    virtual void VirtualSlot1B();
    virtual void VirtualSlot1C();
    virtual void VirtualSlot1D();
    virtual void VirtualSlot1E();
    virtual void VirtualSlot1F();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot2A();
    virtual void VirtualSlot2B();
    virtual void VirtualSlot2C();
    virtual void VirtualSlot2D();
    virtual void VirtualSlot2E();
    virtual void VirtualSlot2F();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot3A();
    virtual BSGeometrySegmentData* GetSegmentData() const;
};

class BGSBodyPart
{
public:
    BSFixedString NodeName;
    unsigned char m_aucData[0x120 - 8];
    unsigned char cGeometrySegmentIndex;
};

class BGSBodyPartData
{
public:
    template <class T>
    void ForEachPart(T& aFunctor) const
    {
        bool bContinue = true;
        for (unsigned int i = 0; i < 26 && bContinue; ++i)
        {
            if (pPartArray[i])
                bContinue = aFunctor(pPartArray[i]);
        }
    }

    unsigned char m_aucFormData[0x58];
    BGSBodyPart* pPartArray[26];
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class BoneExtraData : public NiExtraData
{
public:
    void* m_pOwner;
    NiAVObject* m_pBone;
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

struct FindSegmentForBone
{
    TESRace*& rpRace;
    int& riSegment;

    bool operator()(const NiAVObject* apObject) const
    {
        int& iSegment = riSegment;
        bool bNotFound = true;
        const BSFixedString& kBoneName = apObject->GetName();
        rpRace->GetBodyPartData()->ForEachPart([&](BGSBodyPart* apPart) -> bool
        {
            bNotFound = apPart->NodeName.pData != kBoneName.pData;
            if (!bNotFound)
                iSegment = apPart->cGeometrySegmentIndex;
            return bNotFound;
        });
        return bNotFound;
    }
};

// CheckUpSceneGraph: walks up from apObject while the functor asks to keep going
const NiAVObject* CheckUpSceneGraph_lambda_9a560339(const NiAVObject* apObject, const FindSegmentForBone& TFunc)
{
    if (!apObject)
        return 0;
    if (TFunc(apObject))
        return CheckUpSceneGraph_lambda_9a560339(apObject->GetParent(), TFunc);
    return apObject;
}

struct SetSegmentFromBodyPart
{
    TESRace*& rpRace;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry)
        {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData && pSegmentData->GetNumPrimitives(0, 0xff))
            {
                BoneExtraData* pExtraData = (BoneExtraData*)pGeometry->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
                if (pExtraData)
                {
                    int iSegment = -1;
                    FindSegmentForBone kFindSegment = { rpRace, iSegment };
                    CheckUpSceneGraph_lambda_9a560339(pExtraData->m_pBone, kFindSegment);
                    if (iSegment >= 0)
                        pSegmentData->SetSegToZeroMap(iSegment > 0 ? iSegment : 0);
                }
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// NiNode::ForEachChild over the TESNPC body-part segment lambda
BSContainer::ForEachResult NiNode_ForEachChild_lambda_20415c28(const NiNode* apNode, const SetSegmentFromBodyPart& aFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < apNode->m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace ns_NiNode_ForEachChild_lambda_20415c28

// @f4 0x1405c65b0
namespace ns_NiNode_ForEachChild_lambda_3566300a {
struct Item
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual Item* unk50();
    uint64_t unk08Data;
    void* key;
    uint8_t unk018[0x14C];
    uint16_t typeId;
};

struct Container
{
    uint8_t unk000[0x128];
    Item** entries;
    uint8_t unk130[0x2];
    uint16_t count;
};

struct Target
{
    uint8_t unk000[0x10];
    void* key;
    uint8_t unk018[0x14C];
    uint16_t typeId;
};

struct Wrapper
{
    Target* target;
};

struct Context
{
    Wrapper* wrapper;
    Item** out;
};

uint32_t NiNode_ForEachChild_lambda_3566300a(Container* container, Context* context)
{
    uint32_t index = 0;
    uint32_t result = 1;
    do
    {
        if (index >= container->count)
            break;
        Item* item = container->entries[index];
        if (item != 0)
        {
            if (item->key == context->wrapper->target->key)
            {
                Item* match = item->unk50();
                if (match != 0)
                {
                    if (match->typeId == context->wrapper->target->typeId)
                        *context->out = match;
                }
            }
            result = (*context->out == 0);
        }
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_3566300a

// @f4 0x1405c67e0
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_f273d939 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t TESNPC_lambda_f273d939_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (TESNPC_lambda_f273d939_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_f273d939

// @f4 0x1405c68a0
namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_b294399e {
class BGSHeadPart;

class TESNPC
{
public:
    void RemoveHeadPart(BGSHeadPart* part, bool remove);
};

class HeadPartList
{
public:
    uint8_t unknown000[0x78];
    BGSHeadPart** parts;
    uint8_t unknown080[0x8];
    uint32_t count;
};

void BGSHeadPart_ForEachExtraHeadPart_lambda_b294399e(HeadPartList* object, TESNPC* const& character)
{
    BGSHeadPart** current = object->count == 0 ? 0 : object->parts;
    BGSHeadPart** end = object->count == 0 ? 0 : object->parts + object->count;
    for (; current != end; ++current)
        character->RemoveHeadPart(*current, true);
}
}   // namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_b294399e

// @f4 0x1405c6910
namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_fdc2ba58 {
struct TESForm;

struct FormProcessor {
    void TESNPC_AddHeadPart(TESForm* form, bool a, uint32_t b, bool c);
};

struct FormIterator {
    __forceinline FormIterator() : position(0) {}
    __forceinline bool operator!=(const FormIterator& other) const {
        return position != other.position;
    }
    __forceinline FormIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline TESForm*& operator*() const {
        return *position;
    }

    TESForm** position;
};

struct FormList {
    __forceinline FormIterator begin() {
        FormIterator it;
        if (count) {
            it.position = forms;
        }
        return it;
    }
    __forceinline FormIterator end() {
        FormIterator it;
        if (count) {
            it.position = forms + count;
        }
        return it;
    }

    void BGSHeadPart_ForEachExtraHeadPart_lambda_fdc2ba58(FormProcessor** processor);

    uint8_t unk00[0x78];
    TESForm** forms;
    uint64_t capacity;
    uint32_t count;
};

// Processes every form in the list.
void FormList::BGSHeadPart_ForEachExtraHeadPart_lambda_fdc2ba58(FormProcessor** processor) {
    for (TESForm* form : *this) {
        (*processor)->TESNPC_AddHeadPart(form, true, 0, true);
    }
}
}   // namespace ns_BGSHeadPart_ForEachExtraHeadPart_lambda_fdc2ba58

// @f4 0x1405c6980
namespace ns_TESDataHandler_ForEachFormOfType_AddNpcsToListFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int AddNpcsToListFunctor_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_AddNpcsToListFunctor(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && AddNpcsToListFunctor_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_AddNpcsToListFunctor

// @f4 0x1405c69f0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2b5e59b9 {
struct UpdateState;

struct SceneEntry
{
    unsigned char sceneState[0x16c];
    uint32_t flags;
    int32_t category;

    bool IsExcluded() const { return (flags >> 1) & 1; }
};

struct SceneObject
{
    unsigned char objectState[0x1a0];

    UpdateState* GetUpdateState()
    {
        return reinterpret_cast<UpdateState*>(this + 1);
    }
};

struct CategoryFilter
{
    int32_t category;
};

struct ApplyUpdate
{
    const CategoryFilter* filter;
    SceneObject* const* object;

    void Visit(SceneEntry* entry) const;
};
void BGSPropertySheet_SetPropertyValue(UpdateState* state, SceneEntry* entry, float weight);

inline void ApplyUpdate::Visit(SceneEntry* entry) const
{
    const int32_t anyCategory = 10;
    if (entry && (filter->category == anyCategory || entry->category == filter->category)
        && !entry->IsExcluded())
        BGSPropertySheet_SetPropertyValue((*object)->GetUpdateState(), entry, 0.0f);
}

struct SceneEntryArray
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    SceneEntry** IteratorAt(uint32_t index) const
    {
        SceneEntry** result = 0;
        if (count)
            result = entries + index;
        return result;
    }
};

struct SceneEntryGroups
{
    unsigned char groupState[0x68];
    SceneEntryArray groups[1];

    void TESDataHandler_ForEachFormOfType_lambda_2b5e59b9(int32_t group, const ApplyUpdate& update);
};

void SceneEntryGroups::TESDataHandler_ForEachFormOfType_lambda_2b5e59b9(int32_t group, const ApplyUpdate& update)
{
    const SceneEntryArray& entries = groups[group];
    SceneEntry** current = entries.IteratorAt(0);
    SceneEntry** end = entries.IteratorAt(entries.count);
    while (current != end)
    {
        update.Visit(*current);
        ++current;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2b5e59b9

// @f4 0x1405c6a90
namespace ns_TESDataHandler_ForEachFormOfType_lambda_3e80dd2d {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator {
        T* ptr;

        iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? nullptr : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? nullptr : static_cast<T*>(data) + size); }
};

struct TESForm {
    uint64_t vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t pad1B[5];
};

struct TESActorBaseData {
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void CopyFromTemplateForms(bool a_arg);
};

struct TESNPC : TESForm {
    uint64_t unk20[9];
    TESActorBaseData actorBaseData;
};

TESForm* TESActorBaseData_GetTemplateForm(TESActorBaseData* actorBaseData, int32_t templateFlag);
void TESActorBaseData_SetCopiedTemplate(TESActorBaseData* actorBaseData, bool flag);

class TESDataHandler {
public:
    uint64_t unk00[13];
    BSTArray<TESForm*> formArrays[159];

    // src: reasoned
    void ResetNPCTemplateForms(int32_t formType, TESForm** target);
};

// src: reasoned
void TESDataHandler::ResetNPCTemplateForms(int32_t formType, TESForm** target) {
    for (TESForm* form : formArrays[formType]) {
        if (form) {
            TESNPC* npc = (form->formType == 0x2d) ? static_cast<TESNPC*>(form) : nullptr;
            for (uint32_t i = 0; i < 13; ++i) {
                if (TESActorBaseData_GetTemplateForm(&npc->actorBaseData, i) == *target) {
                    TESActorBaseData_SetCopiedTemplate(&npc->actorBaseData, false);
                    npc->actorBaseData.CopyFromTemplateForms(false);
                    break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_3e80dd2d

// @f4 0x1405c6b60
namespace ns_TESDataHandler_ForEachFormOfType_lambda_42c641d7 {
struct Item {
    uint8_t pad[0x16c];
    uint32_t flags;
    int32_t type;
};

struct InnerCtx {
    uint8_t* target;
    uint8_t* table;
    uint32_t* index;
};

struct Context {
    int32_t* filter;
    InnerCtx* inner;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

class Holder {
public:
    void Run(int idx, Context* ctx);

    uint8_t pad[0x68];
    ItemArray arrays[1];
};

void BGSPropertySheet_SetPropertyValue(void* a, Item* b, float c);

void Holder::Run(int idx, Context* ctx)
{
    for (Item* item : arrays[idx]) {
        if (item) {
            int32_t f = *ctx->filter;
            if (f == 10 || item->type == f) {
                bool bit = (item->flags >> 1) & 1;
                if (!bit) {
                    InnerCtx* inner = ctx->inner;
                    float val = (inner->table + 0x12)[(*inner->index)++];
                    BGSPropertySheet_SetPropertyValue(inner->target + 0x1a0, item, val);
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_42c641d7

// @f4 0x1405c6c20
namespace ns_TESNPC_ForEachHeadPart_TESNPCHelper_MergeHeadPartsFunctor {
struct Container {
    uint8_t pad0[0x2d0];
    void** items;
    uint8_t pad2d8[0x10];
    uint8_t smallCount;
};

bool TESNPC_QUsingAlternateHeadPartList(Container* c);
void** TESNPC_GetAlternateHeadPartList(Container* c);
uint32_t TESNPC_GetAlternateHeadPartListSize(Container* c);
uint32_t TESNPCHelper_MergeHeadPartsFunctor_operator_call(void* target, void* item);

void TESNPC_ForEachHeadPart_TESNPCHelper_MergeHeadPartsFunctor(Container* c, void* target)
{
    void** items = c->items;
    uint32_t count = c->smallCount;
    if (TESNPC_QUsingAlternateHeadPartList(c))
    {
        items = TESNPC_GetAlternateHeadPartList(c);
        count = TESNPC_GetAlternateHeadPartListSize(c);
    }
    uint32_t ok = 1;
    uint32_t i = 0;
    while (count != 0 && ok == 1)
    {
        ok = TESNPCHelper_MergeHeadPartsFunctor_operator_call(target, *items);
        ++i;
        ++items;
        if (!(i < count))
            break;
    }
}
}   // namespace ns_TESNPC_ForEachHeadPart_TESNPCHelper_MergeHeadPartsFunctor

// @f4 0x1405c6cc0
namespace ns_BSTScatterTableBase_ForEachImpl_float_BSTDefaultScatterTable {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_uint_float(void* tbl);
}

struct Entry {
    uint32_t key;
    uint32_t val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_uint_float(this);
            } while (!BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct DstWrap {
    Outer* inner;
};


struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    // src: reasoned name
    void ScatterTable_CopyTo(DstWrap* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable::ScatterTable_CopyTo(DstWrap* dst)
{
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_float_BSTDefaultScatterTable

// @f4 0x1405c6de0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSCharacterMorph_Transform {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_Transform(void* tbl);
}

struct Val {
    uint8_t data[36];
};

struct Entry {
    uint32_t key;
    Val val;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint32_t& k, const Val& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_Transform(this);
            } while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct DstWrap {
    Outer* inner;
};

struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x1405c6de0
    void ForEachImpl(DstWrap* dst);
};

void SrcTable::ForEachImpl(DstWrap* dst)
{
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSCharacterMorph_Transform

// @f4 0x1405c6f00
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_14cb63bb {
struct ByteBufferWriter {
    uint64_t pad00;
    uint64_t pad08;
    uint8_t* pCurrent;

    template <class T>
    void Write(const T& arValue) {
        T copy = arValue;
        const uint8_t* pBytes = reinterpret_cast<const uint8_t*>(&copy);
        for (size_t i = 0; i < sizeof(T); ++i) {
            *pCurrent = pBytes[i];
            ++pCurrent;
        }
    }
};

struct WriteEntryFunctor {
    ByteBufferWriter* pWriter;

    void operator()(uint32_t auiKey, float afValue) const {
        pWriter->Write(auiKey);
        pWriter->Write(afValue);
    }
};

struct ScatterTableEntry {
    uint32_t key;
    float value;
    ScatterTableEntry* pNext;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t uiCapacity;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    ScatterTableEntry* pEntries;

    struct const_iterator {
        const ScatterTableEntry* pCur;
        const ScatterTableEntry* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator(const ScatterTableEntry* apCur, const ScatterTableEntry* apEnd)
            : pCur(apCur), pEnd(apEnd) {}

        void Start(const ScatterTableEntry* apFirst, const ScatterTableEntry* apLast) {
            pCur = apFirst;
            pEnd = apLast;
            bool bFound = false;
            while (!bFound && pCur < pEnd) {
                if (pCur->pNext) {
                    bFound = true;
                } else {
                    ++pCur;
                }
            }
        }

        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && pCur->pNext == 0);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCur != arOther.pCur;
        }
    };

    const_iterator begin() const {
        const_iterator it;
        if (pEntries) {
            it.Start(pEntries, pEntries + uiCapacity);
        }
        return it;
    }

    const_iterator end() const {
        const ScatterTableEntry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    void BSTScatterTableBase_ForEachImpl_lambda_14cb63bb(const WriteEntryFunctor& aFunctor) const;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_14cb63bb(const WriteEntryFunctor& aFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    for (; it != itEnd; ++it) {
        aFunctor(it.pCur->key, it.pCur->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_14cb63bb

// @f4 0x1405c7000
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_33965105 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_33965105ef21ca454555009f7c8a115d_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_33965105(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_33965105ef21ca454555009f7c8a115d_: the work done on each entry (its type has no name in C++).
struct Work33965105 {
    // _lambda_33965105ef21ca454555009f7c8a115d_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult TESNPC_lambda_33965105_operator_call(uint32_t key, float value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return TESNPC_lambda_33965105_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::BSTScatterTableBase_ForEachImpl_lambda_33965105<Work33965105>(Work33965105& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_33965105

// @f4 0x1405c70a0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4623e97c {
namespace BGSCharacterMorph
{

struct Transform
{
    Transform(const Transform& other)
    {
        Position.x = other.Position.x;
        Position.y = other.Position.y;
        Position.z = other.Position.z;
        Rotation.x = other.Rotation.x;
        Rotation.y = other.Rotation.y;
        Rotation.z = other.Rotation.z;
        Scale.x = other.Scale.x;
        Scale.y = other.Scale.y;
        Scale.z = other.Scale.z;
    }

    NiPoint3 Position;
    NiPoint3 Rotation;
    NiPoint3 Scale;
};

}

class BGSSaveGameBuffer
{
public:
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiUnused);

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4) {
            unsigned int uiValue = *reinterpret_cast<const unsigned int*>(apData);
            unsigned int uiNewPos = uiBufferPosition + 4;
            if (uiNewPos > uiSize)
                ExpandBuffer(uiNewPos);
            *reinterpret_cast<unsigned int*>(pBuffer + uiBufferPosition) = uiValue;
            uiBufferPosition = uiNewPos;
        } else {
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
        }
    }

    void* pVftable;
    uint8_t* pBuffer;
    unsigned int uiSize;
    unsigned int uiBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiNewSize);
};

struct MorphEntry
{
    unsigned int key;
    BGSCharacterMorph::Transform value;
    MorphEntry* pNext;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

struct MorphTable
{
    struct iterator
    {
        MorphEntry* pCur;
        MorphEntry* pEnd;
        iterator(MorphEntry* apEntries, unsigned int auiCapacity) : pCur(0), pEnd(0)
        {
            if (apEntries) {
                pCur = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCur;
            }
        }
        bool IsEmptySlot() const { return pCur < pEnd && !pCur->pNext; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& other) const
        {
            return pCur != other.pCur;
        }
    };
    iterator begin() const
    {
        return iterator(pTable, uiSize);
    }
    MorphEntry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
    uint32_t f00;
    uint32_t uiSize;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    MorphEntry* pTable;
};

// The closure of the save lambda: it captures the save buffer by reference.
struct SaveMorphFunctor
{
    BGSSaveGameBuffer** ppBuf;
    void operator()(unsigned int auiKey, BGSCharacterMorph::Transform aTransform) const
    {
        (*ppBuf)->SaveData(&auiKey, sizeof(auiKey), 1, 0);
        (*ppBuf)->SaveData(&aTransform, sizeof(aTransform), 1, 0);
    }
};

// src: PC_PDB_2019 0x1405c70a0
void BSTScatterTableBase_ForEachImpl_lambda_4623e97c(const MorphTable* apTable, const SaveMorphFunctor* apFunctor)
{
    MorphTable::iterator iter = apTable->begin();
    MorphEntry* end = apTable->end();
    while (iter.pCur != end) {
        (*apFunctor)(iter.pCur->key, iter.pCur->value);
        ++iter;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4623e97c

// @f4 0x1405c7220
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_515a81c7 {
// BSTScatterTableBase_ForEachImpl_lambda_515a81c7
// src: PC_PDB_2019 0x1405c7220


namespace BGSCharacterMorph {
    struct Preset;
    struct Group;
}

class TESRace {
public:
    BGSCharacterMorph::Preset* GetMorphPreset(uint32_t key) const;
    const BGSCharacterMorph::Group* GetOwnerMorphGroupForPreset(uint32_t key) const;
};

struct MorphRaceOwner {
    uint8_t pad00[0x1b8];
    TESRace* race;

    TESRace* GetRace() const {
        return race;
    }
};

struct MorphParam {
    MorphRaceOwner* owner;
    const BGSCharacterMorph::Group** groupRef;
    bool* out;
};

struct MorphIterEntry {
    uint32_t key;
    uint32_t pad04;
    MorphIterEntry* next;
};

struct MorphIter {
    MorphIterEntry* cur;
    MorphIterEntry* end;

    __forceinline MorphIter(MorphIterEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        ++cur;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
};

struct MorphIterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    MorphIterEntry* entries;

    void ForEachMorph(MorphParam* p);
};

void MorphIterTable::ForEachMorph(MorphParam* p) {
    MorphIter it(entries, capacity);
    MorphIterEntry* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;

    while (it.cur != endPtr && cont == 1) {
        uint32_t key = it.cur->key;
        if (p->owner->GetRace()->GetMorphPreset(key)) {
            if (p->owner->GetRace()->GetOwnerMorphGroupForPreset(key) == *p->groupRef) {
                *p->out = false;
            }
        }

        cont = (*p->out != false) ? 1 : 0;
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_515a81c7

// @f4 0x1405c7310
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5638f28c {
// BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    float value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// TESNPC::SaveGame lambda functor  // src: PDB 1.10.155
struct SaveGameFunctor
{
    void* apSaveGameBuffer;
};

// <lambda_5638f28cd1535fecfc4581d5c19b9dc0>::operator()  // src: PDB 1.10.155
int TESNPC_lambda_5638f28c_operator_call(void** saveGameBuffer, unsigned int key, float value);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_lambda_5638f28c(ScatterTable* table, SaveGameFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
    {
        end = &table->pTable[table->uiSize];
    }

    int result = 1;
    while (current != end)
    {
        if (result != 1)
            break;
        result = TESNPC_lambda_5638f28c_operator_call(&functor->apSaveGameBuffer, current->key, current->value);
        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5638f28c

// @f4 0x1405c73b0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf {
struct BSFixedString;   // src: PDB 1.10.155
struct TESRace;         // src: PDB 1.10.155

// BGSCharacterMorph::Transform  // src: PDB 1.10.155
struct Transform
{
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
};

// BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    Transform value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// TESNPC::CalcFacialBoneTransform lambda  // src: PDB 1.10.155
struct MorphFunctor
{
    TESRace** race;
    Transform* regionTransform;
    const BSFixedString* bone;
    float* intensity;
    unsigned int* regionCount;
    Transform* accumulatedTransform;
};

// TESRace::CalcFacialBoneTransform  // src: PDB 1.10.155
bool TESRace_CalcFacialBoneTransform(TESRace* race, Transform* regionTransform, const BSFixedString* bone,
                   unsigned int key, const Transform& weights, float intensity);

// BGSCharacterMorph::Transform::operator+=  // src: PDB 1.10.155
void BGSCharacterMorph_Transform_operator_add_assign(Transform* accumulated, const Transform* region);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf(ScatterTable* table, const MorphFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
    {
        end = &table->pTable[table->uiSize];
    }

    while (current != end)
    {
        Transform weights;
        weights.positionX = current->value.positionX;
        weights.positionY = current->value.positionY;
        weights.positionZ = current->value.positionZ;
        weights.rotationX = current->value.rotationX;
        weights.rotationY = current->value.rotationY;
        weights.rotationZ = current->value.rotationZ;
        weights.scaleX = current->value.scaleX;
        weights.scaleY = current->value.scaleY;
        weights.scaleZ = current->value.scaleZ;

        if (TESRace_CalcFacialBoneTransform(*functor->race, functor->regionTransform, functor->bone,
                          current->key, weights, *functor->intensity))
        {
            ++*functor->regionCount;
            BGSCharacterMorph_Transform_operator_add_assign(functor->accumulatedTransform, functor->regionTransform);
        }
        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5c4cb3bf

// @f4 0x1405c7510
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7372973e {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_7372973e9a441d4153c85177c9482501_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_7372973e(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_7372973e9a441d4153c85177c9482501_: the work done on each entry (its type has no name in C++).
struct Work7372973e {
    // _lambda_7372973e9a441d4153c85177c9482501_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult TESNPC_lambda_7372973e_operator_call(uint32_t key, float value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return TESNPC_lambda_7372973e_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::BSTScatterTableBase_ForEachImpl_lambda_7372973e<Work7372973e>(Work7372973e& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7372973e

// @f4 0x1405c75b0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88 {
// BGSCharacterMorph::Transform  // src: PDB 1.10.155
struct Transform
{
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
};

// BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    Transform value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// BSStreamer::BGSFormStreamer::Streamer  // src: PDB 1.10.155
struct SaveStream
{
    __int64 pad00;
    __int64 pad08;
    unsigned char* pLoc;
};

// TESNPC::SaveSharedPlayerData lambda  // src: PDB 1.10.155
struct SaveFunctor
{
    SaveStream* arStreamer;
};

// BGSCharacterMorph::Transform::SaveTo  // src: PDB 1.10.155
extern "C" void BGSCharacterMorph_Transform_SaveTo(const Transform* transform, SaveStream* stream);


// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
// src: PC_PDB_2019 0x1405c75b0
void BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88(ScatterTable* table, const SaveFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = &table->pTable[table->uiSize];

    while (current != end)
    {
        const unsigned int key = current->key;
        SaveStream* stream = functor->arStreamer;
        Transform transform;
        const Transform& src = current->value;
        transform.positionX = src.positionX;
        transform.positionY = src.positionY;
        transform.positionZ = src.positionZ;
        transform.rotationX = src.rotationX;
        transform.rotationY = src.rotationY;
        transform.rotationZ = src.rotationZ;
        transform.scaleX = src.scaleX;
        transform.scaleY = src.scaleY;
        transform.scaleZ = src.scaleZ;
        const unsigned char* const keyBytes = reinterpret_cast<const unsigned char*>(&key);
        *stream->pLoc++ = keyBytes[0];
        *stream->pLoc++ = keyBytes[1];
        *stream->pLoc++ = keyBytes[2];
        *stream->pLoc++ = keyBytes[3];
        BGSCharacterMorph_Transform_SaveTo(&transform, functor->arStreamer);

        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e2fb1b88

// @f4 0x1405c7700
namespace ns_BGSListForm_ForEachInList_FindPackageFunctor {
struct Entry_TESPackage_QualifyAsCurrentPackage {
    uint8_t unk00[8];
};
bool TESPackage_QualifyAsCurrentPackage(Entry_TESPackage_QualifyAsCurrentPackage* entry, void* key);

struct Query_BGSListForm_ForEachInList_FindPackageFunctor {
    Entry_TESPackage_QualifyAsCurrentPackage* result;  // +0x00
    void* key;                    // +0x08
};

struct EntryArray_BGSListForm_ForEachInList_FindPackageFunctor {
    Entry_TESPackage_QualifyAsCurrentPackage** begin() { return size == 0 ? 0 : data; }
    Entry_TESPackage_QualifyAsCurrentPackage** end() { return size == 0 ? 0 : data + size; }

    Entry_TESPackage_QualifyAsCurrentPackage** data;  // +0x00
    uint64_t capacity;
    uint32_t size;               // +0x10
};

struct List_BGSListForm_ForEachInList_FindPackageFunctor {
    uint8_t unk00[0x20];
    EntryArray_BGSListForm_ForEachInList_FindPackageFunctor array;  // +0x20

    void FindMatch(Query_BGSListForm_ForEachInList_FindPackageFunctor* query);
};

void List_BGSListForm_ForEachInList_FindPackageFunctor::FindMatch(Query_BGSListForm_ForEachInList_FindPackageFunctor* query)
{
    Entry_TESPackage_QualifyAsCurrentPackage** it = array.begin();
    Entry_TESPackage_QualifyAsCurrentPackage** last = array.end();
    for (; it != last; ++it) {
        Entry_TESPackage_QualifyAsCurrentPackage* entry = *it;
        if (entry && TESPackage_QualifyAsCurrentPackage(entry, query->key)) {
            query->result = entry;
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_FindPackageFunctor

// @f4 0x1405c7780
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_3816f566 {
struct Source
{
    uint16_t* values;
    uint32_t count;
};

struct TargetData
{
    uint8_t unknown000[0x228];
    uint8_t unknown228;
};

struct Target
{
    TargetData* unknown000;
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t mode, uint16_t value);
void BGSTypedKeywordValueArray_2_RemoveKeyword(void* destination, uint64_t value);

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_3816f566(Source* source, Target* target)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        uint64_t value = BGSKeyword_GetTypedKeywordByIndex(2, source->values[index]);
        BGSTypedKeywordValueArray_2_RemoveKeyword(&target->unknown000->unknown228, value);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_3816f566

// @f4 0x1405c77e0
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_82f0185d {
struct Source
{
    uint16_t* values;
    uint32_t count;
};

struct TargetData
{
    uint8_t unknown000[0x228];
    uint8_t unknown228;
};

struct Target
{
    TargetData* unknown000;
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t mode, uint16_t value);
void BGSTypedKeywordValueArray_2_AddKeyword(void* destination, uint64_t value);

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_82f0185d(Source* source, Target* target)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        uint64_t value = BGSKeyword_GetTypedKeywordByIndex(2, source->values[index]);
        BGSTypedKeywordValueArray_2_AddKeyword(&target->unknown000->unknown228, value);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_82f0185d

// @f4 0x1405c7840
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_31775d25 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_31775d25(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_31775d25

// @f4 0x1405c7860
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_8cc97a24 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_8cc97a24(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_8cc97a24

// @f4 0x1405c7880
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1 {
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

int TESNPC_lambda_31775d25_operator_call(void* context, void* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1(void* object, void* contextPtr)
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
            if (TESNPC_lambda_31775d25_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_2a6cbed1

// @f4 0x1405c7950
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int TESNPC_lambda_14c9fea1_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!TESNPC_lambda_14c9fea1_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf

// @f4 0x1405c7f50
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4 {
struct RecordTable {
    uint8_t* payload;
    uint32_t length;
    uint32_t unk0c;
};

struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
};

int TESNPC_lambda_fee5c5e4_operator_call(void* context, TableEntry* entry);

int BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(RecordTable* table, void* context)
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
        result = TESNPC_lambda_fee5c5e4_operator_call(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4

// @f4 0x1405c80c0
namespace ns_BSTScatterTableKernel_GetAt_TESNPC {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESNPC

// @f4 0x1405c8130
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_BSTArray_TESNPC

// @f4 0x1405c81a0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC

// @f4 0x1405c8210
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Transform_TESNPC {
struct HashBucket
{
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    HashBucket* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t mask;
    uint64_t unk08;
    HashBucket* end;
    uint64_t unk18;
    HashBucket* buckets;
};

void BGSCharacterMorph_Transform_operator_assign(void* destination, void* source);

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Transform_TESNPC(HashTable* table, HashBucket* buckets, uint32_t hash, const uint32_t* key, void* output)
{
    HashBucket* found = nullptr;
    if (buckets != nullptr)
    {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashBucket* bucket = &buckets[index];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        BGSCharacterMorph_Transform_operator_assign(output, &found->unk04);
    return any;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Transform_TESNPC

// @f4 0x1405c82f0
namespace ns_BSTScatterTableKernel_GetAt_TESNPC_2 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESNPC_2(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESNPC_2

// @f4 0x1405c8360
namespace ns_TESFile_GetChunkDataMap_unsigned_int_float {
class S8360Loader;

void MemoryManager_AutoScrapBuffer_ctor_uint64(void* buffer, size_t size, uint32_t alignment) throw();   // allocates a scrap buffer
void MemoryManager_AutoScrapBuffer_dtor(void* buffer) throw();                                    // frees a scrap buffer

// A scrap buffer that lives for a scope.
struct S8360Scrap {
    uint32_t* data;

    S8360Scrap(size_t size)
    {
        MemoryManager_AutoScrapBuffer_ctor_uint64(this, size, 8);
    }

    ~S8360Scrap()
    {
        MemoryManager_AutoScrapBuffer_dtor(this);
    }
};

// One entry of the id map (16 bytes): its key, value and chain link.
struct S8360Entry {
    uint32_t key;            // 00
    uint32_t value;          // 04
    S8360Entry* next;        // 08
};

// A map of ids to ids.
struct S8360Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t goodCount;      // 0C
    char unk10[0x10];        // 10
    S8360Entry* entries;     // 20
};

// The owner of the map (at +0x08).
struct S8360Owner {
    void* unk00;             // 00
    S8360Map map;            // 08
};

// The loader as this code reads it: the chunk size at +0x2B8.
struct S8360LoaderData {
    char unk000[0x2B8];      // 000
    uint32_t chunkSize;      // 2B8
};

void BSTScatterTableKernel_NoOpFunctor_uint_float(S8360Entry* entry, uint32_t* value) throw();                     // destroys an entry
bool TESFile_GetChunkData_uint(S8360Loader* loader, void* buffer, uint32_t size) throw();      // reads chunk data
void TESFile_NextChunk(S8360Loader* loader) throw();                                   // moves to the next chunk
uint32_t TESFile_GetTESChunk(S8360Loader* loader) throw();                               // the current chunk's type
void BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(S8360Map* map, const uint32_t* key, const uint32_t* value) throw();  // files a pair

// Empties the map.
__forceinline void S8360Clear(S8360Map* map)
{
    S8360Entry* entry = map->entries;
    if (entry) {
        uint32_t remaining = map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_uint_float(entry, &entry->value);
                entry->next = NULL;
            }
            ++entry;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->goodCount = map->capacity;
}

// src: reasoned name (loads an id map; the real name is not known yet).
// Reads the chunk's keys, then (when the next chunk has the given type) its values, and rebuilds the map from the
// pairs. Returns whether both were read.
bool TESFile_GetChunkDataMap_unsigned_int_float(S8360Loader* loader, uint32_t valueChunk, S8360Owner* owner)
{
    const uint32_t count = reinterpret_cast<S8360LoaderData*>(loader)->chunkSize >> 2;
    S8360Scrap keys(count * sizeof(uint32_t));
    S8360Scrap values(count * sizeof(uint32_t));
    uint32_t* keyData = keys.data;
    uint32_t* valueData = values.data;
    S8360Clear(&owner->map);
    bool loaded = TESFile_GetChunkData_uint(loader, keyData, count * sizeof(uint32_t));
    if (loaded) {
        TESFile_NextChunk(loader);
        if (TESFile_GetTESChunk(loader) == valueChunk && TESFile_GetChunkData_uint(loader, valueData, count * sizeof(uint32_t))) {
            loaded = true;
            for (uint32_t i = 0; i < count; ++i) {
                BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(&owner->map, &keyData[i], &valueData[i]);
            }
        } else {
            loaded = false;
        }
    }
    return loaded;
}
}   // namespace ns_TESFile_GetChunkDataMap_unsigned_int_float

// @f4 0x1405c8520
namespace ns_TESFile_GetChunkDataStructStream_FACTION_RANK {
// Stage a chunk described by its source record and pass it on to the caller's sink.
// src: reasoned name

struct ChunkSource {
    char pad0[0x2b0];
    uint16_t type;
    char pad2[6];
    uint32_t size;
};

struct ChunkStage {
    void* buffer;
    uint32_t size;
    void* extra;
    uint16_t type;
};

void BSStreamer_ScrapAllocator_Allocate(ChunkStage* stage);
void BSStreamer_ScrapAllocator_Free(ChunkStage* stage);
bool TESFile_GetChunkData_uint(ChunkSource* source, void* buffer, uint32_t size);
void FACTION_RANK_LoadFrom(void* sink, ChunkStage* stage);

bool readChunkStage(ChunkSource* source, void* sink)
{
    ChunkStage stage;
    stage.size = source->size;
    BSStreamer_ScrapAllocator_Allocate(&stage);
    stage.extra = stage.buffer;
    stage.type = source->type;
    bool ok = TESFile_GetChunkData_uint(source, stage.buffer, stage.size);
    if (ok) {
        FACTION_RANK_LoadFrom(sink, &stage);
    }
    BSStreamer_ScrapAllocator_Free(&stage);
    return ok;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_FACTION_RANK

// @f4 0x1405c86a0
namespace ns_TESFile_GetChunkFormID_TESFurniture {
extern "C" bool TESFile_GetChunkData_uint(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID_TESFurniture(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData_uint(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkFormID_TESFurniture

// @f4 0x1405c8760
namespace ns_TESForm_InitItemTT_BGSHeadPart_TESForm_DefaultFormIDResolver_BGSHeadPart {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSHeadPart : public TESForm
{
public:
    virtual ~BGSHeadPart();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSHeadPart_TESForm_DefaultFormIDResolver_BGSHeadPart(BGSHeadPart** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSHeadPart*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSHeadPart_TESForm_DefaultFormIDResolver_BGSHeadPart

// @f4 0x1405c87e0
namespace ns_TESForm_InitItemTT_TESFurniture {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESFurniture : public TESForm
{
public:
    virtual ~TESFurniture();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_TESFurniture(TESFurniture** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<TESFurniture*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_TESFurniture

// @f4 0x1405c8860
namespace ns_BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect {
namespace BGSCharacterMorph {
struct Group;
}
namespace CharacterMorphGroupSet {
typedef const BGSCharacterMorph::Group *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight_BGSCharacterMorph(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_BGSCharacterMorph(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode_BGSCharacterMorph();
  bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->BSTBTreePolicy_ShiftRight_BGSCharacterMorph(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode_BGSCharacterMorph();
  if (hi < 3) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BGSCharacterMorph(node, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BGSCharacterMorph(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode_BGSCharacterMorph(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace CharacterMorphGroupSet
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect

// @f4 0x1405c8b40
namespace ns_BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet(Cls* self, Node** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node* cur = *pp;
    LocalA a;
    a.f8 = 0;
    int status = 0;
    LocalS s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_PreviousValueInvokedDetect(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet

// @f4 0x1405c8c20
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BGSCharacterMorph_Group_BSTScrapSet(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph

// @f4 0x1405c8cc0
namespace ns_IsInArray_MenuOpenCloseEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_MenuOpenCloseEvent_ArrayEqualFunctor(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_MenuOpenCloseEvent_ArrayEqualFunctor

// @f4 0x1405c8d20
namespace ns_IsInArray_BSTEventSink_MenuOpenCloseEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_MenuOpenCloseEvent(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_MenuOpenCloseEvent

// @f4 0x1405c8d80
namespace ns_BSTScatterTableBase_KillTable_uint_float {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void ClearEntries(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::ClearEntries(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_float

// @f4 0x1405c8e40
namespace ns_BSTScatterTableBase_KillTable_Transform {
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

void BSTScatterTableBase_KillTable_Transform(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 0x28) != nullptr) {
                fn(table, table + 4);
                *reinterpret_cast<void**>(table + 0x28) = nullptr;
            }
            table += 0x30;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Transform

// @f4 0x1405c8f00
namespace ns_BSTScatterTableBase_KillTable_TESNPC_float {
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

void BSTScatterTableBase_KillTable_TESNPC_float(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_TESNPC_float

// @f4 0x1405c8fc0
namespace ns_BSTScatterTableBase_KillTable_TESNPC_BGSHeadPart {
extern "C" {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void* allocator, void* block, uint32_t flags);
void MemoryManager_UpdateInitState(void* allocator, void* state);
}

// An element holds a release callback slot at +8 and a live handle at +0x10.
struct ClearableElement {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Container whose array lives at +0x20, with a cached count at +4.
struct ClearableArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ClearableElement* elements;
};

void BSTScatterTableBase_KillTable_TESNPC_BGSHeadPart(ClearableArray* self, void (*release)(ClearableElement*, void**), bool freeStorage)
{
    ClearableElement* element = self->elements;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (element->unk10) {
                release(element, &element->unk08);
                element->unk10 = nullptr;
            }
            ++element;
        }
        if (freeStorage) {
            void* storage = self->elements;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0C = self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESNPC_BGSHeadPart

// @f4 0x1405c9080
namespace ns_BSTScatterTableBase_KillTable_TESNPC_Actor {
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

void BSTScatterTableBase_KillTable_TESNPC_Actor(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_TESNPC_Actor

// @f4 0x1405c9140
namespace ns_BSTScatterTableBase_KillTable_BODY_MORPH_REGION {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BODY_MORPH_REGION(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BODY_MORPH_REGION

// @f4 0x1405c9200
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSColorForm {
// src: RTTI
class BGSColorForm : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSColorForm; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSColorForm(Reader* reader, BGSColorForm** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSColorForm

// @f4 0x1405c9260
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSHeadPart {
// src: RTTI
class BGSHeadPart : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSHeadPart; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSHeadPart(Reader* reader, BGSHeadPart** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSHeadPart*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSHeadPart

// @f4 0x1405c92c0
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSOutfit {
// src: RTTI
class BGSOutfit : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSOutfit; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSOutfit(Reader* reader, BGSOutfit** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSOutfit*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSOutfit

// @f4 0x1405c9320
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSTextureSet {
struct LoadBuffer;

// Texture set form.  src: RTTI
class BGSTextureSet : public TESForm
{
public:
};

bool BGSLoadGameBuffer_LoadFormID(LoadBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the save and resolves it to a texture set (null when it is not one); returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSTextureSet(LoadBuffer* buffer, BGSTextureSet** textureSet)
{
    uint32_t formID = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    *textureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(formID));
    return read;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSTextureSet

// @f4 0x1405c9380
namespace ns_BGSLoadGameBuffer_LoadFormID_TESClass {
// src: RTTI
class TESClass : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESClass; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESClass(Reader* reader, TESClass** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESClass*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESClass

// @f4 0x1405c93e0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESRace {
// src: RTTI
class TESRace : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESRace; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESRace(Reader* reader, TESRace** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESRace*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESRace

// @f4 0x1405c9440
namespace ns_QuickSort_TESNPC_int_cdecl_TESNPC_TESNPC_BSScrapArrayAllocator {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_TESNPC(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_TESNPC(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_TESNPC_int_cdecl_TESNPC_TESNPC_BSScrapArrayAllocator(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_TESNPC(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESNPC(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_TESNPC(list, context, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_TESNPC_int_cdecl_TESNPC_TESNPC_BSScrapArrayAllocator

// @f4 0x1405c9590
namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSColorForm {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_BGSColorForm(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSColorForm

// @f4 0x1405c95c0
namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSHeadPart {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_BGSHeadPart(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSHeadPart

// @f4 0x1405c95f0
namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSTextureSet {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_BGSTextureSet(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace ns_BSStreamer_BGSFormStreamer_ReadForm_BGSTextureSet

// @f4 0x1405c9710
namespace ns_RemoveFirstEqual_TESBoundObject {
struct PointerArray
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

// Removes the first occurrence of the item, keeping the order; true when it was found.
bool RemoveFirstEqual_TESBoundObject(PointerArray* array, void* const* item)
{
    uint32_t count = array->base.size;
    int index = -1;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != -1)
            break;
        if (array->data[i] == *item)
            index = i;
    }
    if (index != -1)
    {
        if (count == 1)
        {
            if (array->data)
                array->base.size = 0;
        }
        else
        {
            array->base.MoveItems(array->data, index, index + 1, count - index - 1, sizeof(void*));
            --array->base.size;
        }
    }
    return index != -1;
}
}   // namespace ns_RemoveFirstEqual_TESBoundObject

// @f4 0x1405c97b0
namespace ns_RemoveFirstEqual_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESBoundObject_BSTArrayHeapAllocator_TESBoundObject

// @f4 0x1405c9850
namespace ns_BSTBTreePolicy_Search_BGSCharacterMorph {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_BGSCharacterMorph(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_Search_BGSCharacterMorph

// @f4 0x1405c98d0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC {
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_Actor(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, uint64_t* outOld);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, uint64_t* outOld) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    *outOld = cur->value;
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_Actor(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC

// @f4 0x1405c9a50
namespace ns_BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_float(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_float(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor

// @f4 0x1405c9d70
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_float(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_float(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor

// @f4 0x1405c9ee0
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_BGSHeadPart(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor

// @f4 0x1405ca050
namespace ns_BSTScatterTableKernel_SetAt_TESNPC {
struct FixedStr {
    void* pData;
};

extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1405ca050
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BODY_MORPH_REGION(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BODY_MORPH_REGION(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC

// @f4 0x1405ca1c0
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_Actor {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESNPC_Actor(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC_Actor(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESNPC_Actor_TESNPC(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESNPC_Actor(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_Actor

// @f4 0x1405ca250
namespace ns_BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_NoOpFunctor(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BGSCharacterMorph(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BGSCharacterMorph_Group_NoOpFunctor

// @f4 0x1405ca270
namespace ns_BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_float(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_float_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_uint_float(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableKernel

// @f4 0x1405ca300
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_Transform(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_Transform(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableKernel

// @f4 0x1405ca390
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESNPC_float(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_float_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESNPC_float(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_float_BSTScatterTableKernel

// @f4 0x1405ca420
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_BSTArray_BGSHeadPart_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESNPC_BGSHeadPart(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_BSTArray_BGSHeadPart_BSTScatterTableKernel

// @f4 0x1405ca4b0
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BODY_MORPH_REGION(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESNPC(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BODY_MORPH_REGION(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC

// @f4 0x1405ca540
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_58b78af5 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int TESNPC_lambda_58b78af5_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_58b78af5(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = TESNPC_lambda_58b78af5_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_58b78af5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_58b78af5

// @f4 0x1405ca600
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_989850a1 {
// BSVisit_TraverseScenegraphNodes_lambda_989850a1: walks a scene graph depth first. Each node is handed to TESNPC_lambda_989850a1_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t TESNPC_lambda_989850a1_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_989850a1(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = TESNPC_lambda_989850a1_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_989850a1(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_989850a1

// @f4 0x1405ca6c0
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_7ea81543 {
// BSVisit_TraverseScenegraphNodes_lambda_7ea81543: walks a scene graph depth first. Each node is handed to TESNPC_lambda_7ea81543_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t TESNPC_lambda_7ea81543_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_7ea81543(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = TESNPC_lambda_7ea81543_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_7ea81543(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_7ea81543

// @f4 0x1405ca780
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_e90c382f {
// BSVisit_TraverseScenegraphNodes_lambda_e90c382f: walks a scene graph depth first. Each node is handed to TESNPC_lambda_e90c382f_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t TESNPC_lambda_e90c382f_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_e90c382f(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = TESNPC_lambda_e90c382f_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_e90c382f(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_e90c382f

// @f4 0x1405ca8f0
namespace ns_BSStreamer_BGSFormStreamer_WriteData_NiPoint3 {
extern "C" void BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3(void* self, const float* vec);

extern "C" void BSStreamer_BGSFormStreamer_WriteData_NiPoint3(void* self, const float* vec)
{
    float tmp[3];
    tmp[0] = vec[0];
    tmp[1] = vec[1];
    tmp[2] = vec[2];
    BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3(self, tmp);
}
}   // namespace ns_BSStreamer_BGSFormStreamer_WriteData_NiPoint3

// @f4 0x1405ca970
namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstance {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void BGSObjectInstance_ctor_TESForm(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstance(unsigned __int64 auiArg0, Arg1* apArg1)
{
	BGSObjectInstance_ctor_TESForm(auiArg0, apArg1->u0, apArg1->u8);
	return auiArg0;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstance

// @f4 0x1405ca990
namespace ns_BSScrapArray_BGSHeadPart_ctor_uint {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSScrapArray_BGSHeadPart_ctor_uint(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace ns_BSScrapArray_BGSHeadPart_ctor_uint

// @f4 0x1405caa30
namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_TESNPC {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct LocalBSTArray {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" LocalBSTArray* BSTArray_float_BSTArrayHeapAllocator_ctor_uint(LocalBSTArray* self, uint32_t count)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, count, 4);
    return self;
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_ctor_TESNPC

// @f4 0x1405caa90
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ctor_uint {
class BGSHeadPart;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
class BGSHeadPartPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSHeadPartPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSHeadPartPtrScrapBSTArray* BGSHeadPartPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    return this;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ctor_uint

// @f4 0x1405cab00
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSRelationship_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_ctor

// @f4 0x1405cab20
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_ctor

// @f4 0x1405cab40
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_TESNPC {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_TESNPC(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ctor_TESNPC

// @f4 0x1405cab60
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_ctor

// @f4 0x1405cabe0
namespace ns_BSTBTree_ctor_BGSCharacterMorph {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BGSCharacterMorph(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BGSCharacterMorph

// @f4 0x1405cac30
namespace ns_BSTBTreePolicy_ctor_BGSCharacterMorph {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BGSCharacterMorph(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BGSCharacterMorph

// @f4 0x1405cae50
namespace ns_BSTHashMapBase_ctor_BGSCharacterMorph {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BGSCharacterMorph(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSCharacterMorph

// @f4 0x1405caf20
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_ctor

// @f4 0x1405cb190
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BODY_MORPH_REGION {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_2(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BODY_MORPH_REGION

// @f4 0x1405cb290
namespace ns_BSTScatterTableEntry_ctor_BODY_MORPH_REGION {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_2(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BODY_MORPH_REGION

// @f4 0x1405cb3f0
namespace ns_BSTScrapSet_BGSCharacterMorph_Group_ctor {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BGSCharacterMorph_Group_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_BGSCharacterMorph_Group_ctor

// @f4 0x1405cb450
namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_TESNPC_45_vftable[];
extern unsigned char ConcreteBoundObjectFormFactory_TESNPC_45_13_0_vftable[];

uint64_t ConcreteBoundObjectFormFactory_TESNPC_45_13_0_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_TESNPC_45_vftable);
    IFormFactory_RegisterFormFactory(0x2d, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteBoundObjectFormFactory_TESNPC_45_13_0_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_ctor

// @f4 0x1405cb4a0
namespace ns_ConcreteFormFactory_TESNPC_45_ctor {
class TESForm;
class TESNPC;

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
ConcreteFormFactory<TESNPC, 45>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(45, this);
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_ctor

// @f4 0x1405cb600
namespace ns_BSTransformExtra_ctor {
// src: RTTI BSTransformExtra; reasoned initialization of the named extra data.
extern const char BSTransformExtra_TagS[];
extern uint8_t    BSTransformExtra_vftable[];  // ??_7BSTransformExtra@@6B@

void NiExtraData_ctor_BSFixedString(void* self, const char* name);

struct BSTransformExtra
{
    uint64_t vptr;          // 0x00
    char     pad[0x54];     // 0x08 .. 0x5b
    float    defaultValue;  // 0x5c
};

BSTransformExtra* BSTransformExtra_ctor(BSTransformExtra* self)
{
    float* tail = &self->defaultValue;
    NiExtraData_ctor_BSFixedString(self, BSTransformExtra_TagS);
    self->vptr = (uint64_t)BSTransformExtra_vftable;
    *tail = 1.0f;
    return self;
}
}   // namespace ns_BSTransformExtra_ctor

// @f4 0x1405cb670
namespace ns_CreatureSounds_ctor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned char u18;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* CreatureSounds_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_CreatureSounds_ctor

// @f4 0x1405cb6a0
namespace ns_BGSCharacterTint_Entries_ctor {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);
void BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_SetSize(Object*, unsigned int);

Object* BGSCharacterTint_Entries_ctor(Object* apThis, unsigned int auiArg1)
{
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_SetSize(apThis, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace ns_BGSCharacterTint_Entries_ctor

// @f4 0x1405cbab0
namespace ns_BSSimpleList_TESNPC_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESNPC_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESNPC_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESNPC_dtor

// @f4 0x1405cbb50
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_dtor {
struct BGSRelationship;  // BGSRelationship
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSRelationship_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSRelationshipPtrArray::BSTArray_BGSRelationship_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_dtor

// @f4 0x1405cbb90
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_dtor {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_EntryPtrArray::BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_dtor

// @f4 0x1405cbbd0
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_TESNPC {
struct TESBoundObject;  // TESBoundObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_TESNPC();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESBoundObjectPtrArray::BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_TESNPC()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_dtor_TESNPC

// @f4 0x1405cbc10
namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_dtor {
struct CREATURE_SOUND;  // CREATURE_SOUND
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CREATURE_SOUNDArray::BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CREATURE_SOUND_BSTArrayHeapAllocator_dtor

// @f4 0x1405cbcc0
namespace ns_BSTBTreePolicy_dtor_BGSCharacterMorph {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BGSCharacterMorph(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BGSCharacterMorph();
};

void Tree::BSTBTreePolicy_dtor_BGSCharacterMorph() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BGSCharacterMorph(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BGSCharacterMorph(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BGSCharacterMorph

// @f4 0x1405cbec0
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint64_t items[6];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[6]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_dtor

// @f4 0x1405cc030
namespace ns_BSTScatterTableBase_dtor_uint_float {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_uint_float(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_uint_float(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_uint_float(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_float

// @f4 0x1405cc0f0
namespace ns_BSTScatterTableBase_dtor_Transform {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_Transform(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_Transform(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 40)) {
                BSTScatterTableKernel_NoOpFunctor_Transform(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 40) = nullptr;
            }
            entries += 48;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Transform

// @f4 0x1405cc1b0
namespace ns_BSTScatterTableBase_dtor_TESNPC_float {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TableEntry
{
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_TESNPC_float(uint64_t* key, uint64_t* value);

struct EntryTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_dtor_TESNPC_float();
};

void EntryTable::BSTScatterTableBase_dtor_TESNPC_float()
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_TESNPC_float(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        TableEntry* storage = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESNPC_float

// @f4 0x1405cc270
namespace ns_BSTScatterTableBase_dtor_TESNPC_BGSHeadPart {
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

void BSTScatterTableKernel_NoOpFunctor_TESNPC_BGSHeadPart(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESNPC_BGSHeadPart(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESNPC_BGSHeadPart(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_TESNPC_BGSHeadPart

// @f4 0x1405cc330
namespace ns_BSTScatterTableBase_dtor_TESNPC_Actor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Hash map bucket: key, value, then the chain link (null when the bucket is free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

void BSTScatterTableKernel_NoOpFunctor_TESNPC_Actor(MapEntry* keySlot, uint64_t* valueSlot);

// Hash map (BSTHashMap layout) whose entries are released and freed here.
struct OwnedMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t good;       // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_dtor_TESNPC_Actor();
};

// Destroys every used entry, frees the entry block and resets the map to empty.
void OwnedMap::BSTScatterTableBase_dtor_TESNPC_Actor()
{
    if (entries)
    {
        MapEntry* entry = entries;
        for (uint32_t count = capacity; count != 0;)
        {
            --count;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_TESNPC_Actor(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        good = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        good = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESNPC_Actor

// @f4 0x1405cc3f0
namespace ns_BSTScatterTableBase_dtor_BODY_MORPH_REGION {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BODY_MORPH_REGION(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BODY_MORPH_REGION(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BODY_MORPH_REGION(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BODY_MORPH_REGION

// @f4 0x1405cc630
namespace ns_ConcreteFormFactory_TESNPC_45_dtor {
class TESForm;
class TESNPC;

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
    static void UnregisterFormFactory(uint8_t formType);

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
ConcreteFormFactory<TESNPC, 45>::~ConcreteFormFactory()
{
    UnregisterFormFactory(45);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_dtor

// @f4 0x1405cc6c0
namespace ns_CreatureSounds_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CreatureSounds_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CreatureSounds_dtor

// @f4 0x1405cc700
namespace ns_BGSCharacterTint_Entries_dtor {
uint64_t BGSCharacterTint_Entries_Clear();
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

uint64_t BGSCharacterTint_Entries_dtor(uint64_t arg1)
{
    BGSCharacterTint_Entries_Clear();
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value141 == 0)) {
        BSTArrayHeapAllocator_Deallocate(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    BSTArrayBase_dtor(arg1 + 0x10);
    return BSTArrayHeapAllocator_dtor(arg1);
}
}   // namespace ns_BGSCharacterTint_Entries_dtor

// @f4 0x1405cc760
namespace ns_TESNPC_InstanceData_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t TESNPC_InstanceData_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void TBO_InstanceData_dtor(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void TESNPC_InstanceData_dtor(uint64_t *argument1)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = (int64_t *)argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(TESNPC_InstanceData_vftable);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  }
  value1 = (int64_t *)argument1[3];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  }
  value1 = (int64_t *)argument1[4];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  }
  value2 = (uint64_t *)argument1[5];
  if (value2 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value2))((uint64_t)(value2), (uint64_t)(1));
  }
  argument1[5] = 0;
  TBO_InstanceData_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_TESNPC_InstanceData_dtor

// @f4 0x1405cc8d0
namespace ns_TESActorBase_dtor {
extern "C" void BGSPropertySheet_dtor(void* self);
extern "C" void BGSPerkRankArray_dtor(void* self);
extern "C" void BGSAttackDataForm_dtor(void* self);
extern "C" void BGSKeywordForm_dtor(void* self);
extern "C" void BGSDestructibleObjectForm_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void TESAIForm_dtor(void* self);
extern "C" void TESSpellList_dtor(void* self);
extern "C" void TESContainer_dtor(void* self);
extern "C" void TESActorBaseData_dtor(void* self);
extern "C" void TESBoundAnimObject_dtor(void* self);
extern "C" uint8_t BaseFormComponent_vftable[];
extern "C" uint8_t ActorValueOwner_vftable[];

struct Cls {
    uint8_t unk00[0x68];
    uint8_t unk68[0x60];
    uint8_t unk_c8[0x08];
    uint8_t unk_d0[0x18];
    uint8_t unk_e8[0x10];
    uint8_t unk_f8[0x28];
    uint8_t unk_120[0x08];
    uint8_t unk_128[0x08];
    uint8_t unk_130[0x08];
    uint8_t unk_138[0x10];
    uint8_t unk_148[0x10];
    uint8_t unk_158[0x20];
    uint8_t unk_178[0x10];
    uint8_t unk_188[0x18];
    uint8_t unk_1a0[0x08];
};

extern "C" void TESActorBase_dtor(Cls* self)
{
    void* vftable = BaseFormComponent_vftable;
    BGSPropertySheet_dtor(&self->unk_1a0);
    BGSPerkRankArray_dtor(&self->unk_188);
    BGSAttackDataForm_dtor(&self->unk_178);
    BGSKeywordForm_dtor(&self->unk_158);
    *reinterpret_cast<void**>(&self->unk_148) = vftable;
    BGSDestructibleObjectForm_dtor(&self->unk_138);
    *reinterpret_cast<void**>(&self->unk_130) = ActorValueOwner_vftable;
    BSFixedStringCS_dtor(&self->unk_128);
    *reinterpret_cast<void**>(&self->unk_120) = vftable;
    TESAIForm_dtor(&self->unk_f8);
    TESSpellList_dtor(&self->unk_e8);
    TESContainer_dtor(&self->unk_d0);
    TESActorBaseData_dtor(&self->unk68);
    TESBoundAnimObject_dtor(self);
}
}   // namespace ns_TESActorBase_dtor

// @f4 0x1405cc9f0
namespace ns_TESNPC_InstanceData_operator_assign {
class MemoryManager;
uint8_t * TESNPC_InstanceData_operator_assign(uint8_t *self,uint8_t *a1);
class MemoryManager {
    friend uint8_t * TESNPC_InstanceData_operator_assign(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
uint64_t BGSKeywordForm_ctor(uint8_t *);
bool BSTArray_CopyTo_BGSMaterialSwap(uint8_t *, uint8_t *);
bool BSTArray_CopyTo_EnchantmentItem(uint8_t *, uint8_t *);
bool BSTArray_CopyTo_TESBoundObject(uint8_t *, uint8_t *);

uint8_t BSTArrayBase_ctor(uint8_t *);
void BSTArrayBase_dtor(uint8_t *);
uint8_t BSTArrayHeapAllocator_ctor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);

uint8_t * TESNPC_InstanceData_operator_assign(uint8_t *self,uint8_t *a1)
{
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *this_00;
    uint8_t *v3;

    if (!((*(int64_t *)(a1 + 0x10) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x10) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x10) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v1 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
            if (v1 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v1);
                BSTArrayBase_ctor((uint8_t *)(v1 + 0x10));
                v3 = v1;
            }
            else {
                v3 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x10) = v3;
        }
        BSTArray_CopyTo_TESBoundObject (*(uint8_t **)(a1 + 0x10), *(uint8_t **)(self + 0x10));
    }
    else {
        v3 = *(uint8_t **)(self + 0x10);
        if (v3 != (uint8_t *)0x0) {
            if (*(int64_t *)v3 != 0) {
                BSTArrayHeapAllocator_Deallocate(v3);
                *(uint32_t *)(v3 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v3 + 0x10));
            BSTArrayHeapAllocator_dtor(v3);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v3), false);
        }
        *(uint64_t *)(self + 0x10) = 0;
    }
    v3 = (uint8_t *)0x0;
    if (!((*(int64_t *)(a1 + 0x18) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x18) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x18) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v2);
                BSTArrayBase_ctor((uint8_t *)(v2 + 0x10));
                v1 = v2;
            }
            else {
                v1 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x18) = v1;
        }
        BSTArray_CopyTo_EnchantmentItem (*(uint8_t **)(a1 + 0x18), *(uint8_t **)(self + 0x18));
    }
    else {
        v1 = *(uint8_t **)(self + 0x18);
        if (v1 != (uint8_t *)0x0) {
            if (*(int64_t *)v1 != 0) {
                BSTArrayHeapAllocator_Deallocate(v1);
                *(uint32_t *)(v1 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v1 + 0x10));
            BSTArrayHeapAllocator_dtor(v1);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x18) = 0;
    }
    if (!((*(int64_t *)(a1 + 0x20) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x20) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x20) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v2);
                BSTArrayBase_ctor((uint8_t *)(v2 + 0x10));
                v1 = v2;
            }
            else {
                v1 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x20) = v1;
        }
        BSTArray_CopyTo_BGSMaterialSwap (*(uint8_t **)(a1 + 0x20), *(uint8_t **)(self + 0x20));
    }
    else {
        v1 = *(uint8_t **)(self + 0x20);
        if (v1 != (uint8_t *)0x0) {
            if (*(int64_t *)v1 != 0) {
                BSTArrayHeapAllocator_Deallocate(v1);
                *(uint32_t *)(v1 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v1 + 0x10));
            BSTArrayHeapAllocator_dtor(v1);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x20) = 0;
    }
    if (!((*(int64_t *)(a1 + 0x28) == 0) || (*(int *)(*(int64_t *)(a1 + 0x28) + 0x18) == 0))) {
        if (*(int64_t *)(self + 0x28) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v3 = (uint8_t *)BGSKeywordForm_ctor(this_00);
            }
            *(uint8_t **)(self + 0x28) = v3;
        }
        (*(void (**)(int64_t *, uint64_t))(**(int64_t **)(self + 0x28) + 0x30))(*(int64_t **)(self + 0x28),*(uint64_t *)(a1 + 0x28));
    }
    else {
        (*(void (**)(uint8_t *))(*(int64_t *)self + 0x10))(self);
    }
    *(uint16_t *)(self + 0x34) = *(uint16_t *)(a1 + 0x34);
    return self;
}
}   // namespace ns_TESNPC_InstanceData_operator_assign

// @f4 0x1405ccdc0
namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESNPC {
extern int (__cdecl *imp_stricmp)(const char*, const char*);

struct Named
{
    char pad00[0x10];
    const char* name;       // 0x10

    uint8_t BGSMod_Property_Bridge_Entry_operator_eq_TESNPC(const char* other);
};

static inline int Equals(const char* a, const char* b)
{
    if (a && b)
        return imp_stricmp(a, b) == 0;
    return 0;
}

uint8_t Named::BGSMod_Property_Bridge_Entry_operator_eq_TESNPC(const char* other)
{
    return Equals(name, other);
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESNPC

// @f4 0x1405cd0d0
namespace ns_BSTHashMapBase_CopyKV_operator_call_float {
void BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_float(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_uint_float_BSTScatterTableHeapAllocator(v1);
    return 1;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_float

// @f4 0x1405cd0f0
namespace ns_BSTHashMapBase_CopyKV_operator_call_BGSCharacterMorph {
void BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator(void*);

int BSTHashMapBase_CopyKV_operator_call_BGSCharacterMorph(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Transform_BSTScatterTableHeapAllocator(v1);
    return 1;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_BGSCharacterMorph

// @f4 0x1405cd110
namespace ns_TESForm_DefaultFormIDResolver_BGSHeadPart_operator_call {
// src: RTTI
class BGSHeadPart : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSHeadPart.
BGSHeadPart* TESForm_DefaultFormIDResolver_BGSHeadPart_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSHeadPart*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSHeadPart_operator_call

// @f4 0x1405cd140
namespace ns_TESForm_DefaultFormIDResolver_TESFurniture_operator_call {
// src: RTTI
class TESFurniture : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESFurniture.
TESFurniture* TESForm_DefaultFormIDResolver_TESFurniture_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESFurniture*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESFurniture_operator_call

// @f4 0x1405cd170
namespace ns_AddNpcsToListFunctor_operator_call {
enum SEX
{
    SEX_MALE,
    SEX_FEMALE
};

class TESNPC {
public:
    SEX GetSex();
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

extern void* pPlayer_2;

static inline void AddItem(ScrapArray* arr, TESNPC* npc)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arr);
    uint32_t index = arr->AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        TESNPC** slot = (TESNPC**)((uint8_t*)arr->data + (uint64_t)index * 8);
        if (slot) {
            *slot = npc;
        }
    }
}

class Collector {
public:
    void* race;
    SEX sex;
    bool needFlag;
    ScrapArray* out;

    int AddNpcsToListFunctor_operator_call(TESNPC* npc);
};

int Collector::AddNpcsToListFunctor_operator_call(TESNPC* npc)
{
    if (*(void**)((uint8_t*)npc + 0x1b8) == race && npc->GetSex() == sex) {
        if (!needFlag || ((uint8_t)(*(uint32_t*)((uint8_t*)npc + 0x70) >> 2) & 1)) {
            if (npc != *(TESNPC**)((uint8_t*)pPlayer_2 + 0xe0)) {
                AddItem(out, npc);
            }
        }
    }
    return 1;
}
}   // namespace ns_AddNpcsToListFunctor_operator_call

// @f4 0x1405cd280
namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESNPC {
extern "C" void BGSMod_Property_Bridge_Entry_operator_call_TESNPC(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESNPC

// @f4 0x1405cd320
namespace ns_FindMinMaxRelationships_operator_call {
extern "C" int BGSRelationship_GetRelationshipLevel(void* self);
extern "C" int BGSRelationship_GetRelationshipValue(int value);

struct Cls {
    void* ptr00;
    int maxValue;
    uint32_t pad0c;
    void* ptr10;
    int minValue;
};

extern "C" int FindMinMaxRelationships_operator_call(Cls* self, void* obj)
{
    if (obj != nullptr) {
        int value = BGSRelationship_GetRelationshipValue(BGSRelationship_GetRelationshipLevel(obj));
        if (value > self->maxValue) {
            self->maxValue = value;
            self->ptr00 = obj;
        }
        if (value < self->minValue) {
            self->minValue = value;
            self->ptr10 = obj;
        }
    }
    return 1;
}
}   // namespace ns_FindMinMaxRelationships_operator_call

// @f4 0x1405cd370
namespace ns_FindPackageFunctor_operator_call {
extern "C" bool TESPackage_QualifyAsCurrentPackage(void* self, void* arg);

struct FindPackageFunctor_operator_call_Struct {
    void* unk00;
    void* unk08;
};

extern "C" int FindPackageFunctor_operator_call(FindPackageFunctor_operator_call_Struct* self, void* ptr)
{
    if (ptr != nullptr) {
        if (TESPackage_QualifyAsCurrentPackage(ptr, self->unk08)) {
            self->unk00 = ptr;
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_FindPackageFunctor_operator_call

// @f4 0x1405cd3c0
namespace ns_MakeFriendanEnemyofPlayerfunctor_operator_call {
extern "C" int BGSRelationship_GetRelationshipLevel(void* self);
extern "C" void* Actor_GetNPC(void* self);
extern "C" void BGSRelationship_SetRelationshipLevel_TESNPC(void* self, void* a, int b);
extern "C" void* pPlayer_2;

extern "C" int MakeFriendanEnemyofPlayerfunctor_operator_call(void* self, void* obj)
{
    if (obj != nullptr) {
        if (BGSRelationship_GetRelationshipLevel(obj) <= 3) {
            void* global = pPlayer_2;
            void* field = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x28);
            void* result = Actor_GetNPC(global);
            BGSRelationship_SetRelationshipLevel_TESNPC(field, result, 6);
        }
    }
    return 1;
}
}   // namespace ns_MakeFriendanEnemyofPlayerfunctor_operator_call

// @f4 0x1405cd410
namespace ns_TESNPCHelper_MergeHeadPartsFunctor_operator_call {
bool IsSelectedValue(int value);

class BSScrapArrayOfPointers
{
public:
    uint32_t AddUnique(void* const& item);
};

struct Part
{
    char pad00[0x74];
    int index;              // 0x74
    void** children;        // 0x78
    char pad80[8];
    uint32_t childCount;    // 0x88

    void** begin() const { return childCount == 0 ? 0 : children; }
    void** end() const { return childCount == 0 ? 0 : children + childCount; }
};

struct Collector
{
    BSScrapArrayOfPointers* array;    // 0x00
    uint32_t* usedFlags;                        // 0x08

    int TESNPCHelper_MergeHeadPartsFunctor_operator_call(void* apPart);
};

int Collector::TESNPCHelper_MergeHeadPartsFunctor_operator_call(void* apPart)
{
    Part* part = (Part*)apPart;
    if (part)
    {
        bool used = (*usedFlags & (1 << part->index)) != 0;
        bool unselected = !IsSelectedValue(part->index);
        if (!used || unselected)
        {
            array->AddUnique(apPart);
            *usedFlags |= 1 << part->index;
            Collector child = *this;
            void** it = part->begin();
            void** last = part->end();
            for (; it != last; ++it)
            {
                if (child.TESNPCHelper_MergeHeadPartsFunctor_operator_call(*it) != 1)
                    break;
            }
        }
    }
    return 1;
}
}   // namespace ns_TESNPCHelper_MergeHeadPartsFunctor_operator_call

// @f4 0x1405cd510
namespace ns_RemovePartsFromList_operator_call {
class BGSHeadPart;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
            if (GetData()[i] == aItem) uiFound = i;
        return uiFound;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiAfter = size - auiIndex - auiCount;
        uint32_t uiMove = uiAfter < auiCount ? uiAfter : auiCount;
        MoveItems(GetData(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

namespace
{
    // Removes each visited head part from a scrap list; stops and records a failure when one is missing.
    struct RemovePartsFromList
    {
        BSTArray<BGSHeadPart*, BSScrapArrayAllocator>* pList;
        bool bFailed;

        BSContainer::ForEachResult operator()(BGSHeadPart* apPart);
    };

    // src: PC_PDB_2019 0x1405cd510
    BSContainer::ForEachResult RemovePartsFromList::operator()(BGSHeadPart* apPart)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apPart)
        {
            uint32_t uiIndex = pList->Find(apPart);
            if (uiIndex == 0xFFFFFFFF)
            {
                bFailed = true;
                eResult = BSContainer::Stop;
            }
            else
                pList->Remove(uiIndex);
        }
        return eResult;
    }
}
}   // namespace ns_RemovePartsFromList_operator_call

// @f4 0x1405cd750
namespace ns_BSSimpleList_TESNPC_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESNPC_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESNPC_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESNPC_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESNPC_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESNPC_scalar_deleting_dtor

// @f4 0x1405cd7b0
namespace ns_BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor {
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
void* BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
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
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405cd830
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor {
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
void* BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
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
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405cd8b0
namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor {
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
void* BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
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
}   // namespace ns_BSTArray_BGSRelationship_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405cd930
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_scalar_deleting_dtor {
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
void* BSTArray_TESBoundObject_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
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
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405cd9b0
namespace ns_BSTEventSink_MenuOpenCloseEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_MenuOpenCloseEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_MenuOpenCloseEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_MenuOpenCloseEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_MenuOpenCloseEvent_scalar_deleting_dtor

// @f4 0x1405cda00
namespace ns_BSTHashMap_scalar_deleting_dtor_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_uint_float(void*, int);

void* BSTHashMap_scalar_deleting_dtor_float(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_uint_float((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_float

// @f4 0x1405cda60
namespace ns_BSTHashMap_scalar_deleting_dtor_BGSCharacterMorph {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_Transform(void*, int);

void* BSTHashMap_scalar_deleting_dtor_BGSCharacterMorph(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_Transform((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_BGSCharacterMorph

// @f4 0x1405cdac0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_float_BSTScatterTableDefaultKVStorage {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_float_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_float_BSTScatterTableDefaultKVStorage

// @f4 0x1405cdb10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Transform {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_Transform(void** self, uint32_t flags) {
    self[5] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Transform

// @f4 0x1405cdb60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_float {
struct MemoryManager;
struct Stream;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StreamBinding
{
    virtual ~StreamBinding();
    Stream* source;
    Stream* boundStream;

    StreamBinding* BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_float(uint32_t destructionFlags);
};

StreamBinding* StreamBinding::BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_float(uint32_t destructionFlags)
{
    boundStream = 0;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_float

// @f4 0x1405cdbb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BGSHeadPart {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BGSHeadPart(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BGSHeadPart

// @f4 0x1405cdc00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_Actor {
struct MemoryManager;
struct Stream;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StreamBinding
{
    virtual ~StreamBinding();
    Stream* source;
    Stream* boundStream;

    StreamBinding* BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_Actor(uint32_t destructionFlags);
};

StreamBinding* StreamBinding::BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_Actor(uint32_t destructionFlags)
{
    boundStream = 0;
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_Actor

// @f4 0x1405cdc50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BODY_MORPH_REGION {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BODY_MORPH_REGION(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BODY_MORPH_REGION

// @f4 0x1405cdcb0
namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESNPC_45_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteBoundObjectFormFactoryOfTESNPC; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteBoundObjectFormFactoryOfTESNPC(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESNPC_45_vftable;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_scalar_deleting_dtor

// @f4 0x1405cdd20
namespace ns_ConcreteFormFactory_TESNPC_45_scalar_deleting_dtor {
extern const void* ConcreteFormFactory_TESNPC_45_vftable[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void IFormFactory_UnregisterFormFactory(unsigned char type);
extern void IFormFactory_dtor(void* factory);
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
// src: RTTI ConcreteFormFactory<TESNPC,45>; reasoned deleting destructor name.
void* DeleteTESNPCFormFactory(void* factory, unsigned int flags)
{
    *static_cast<const void**>(factory) = ConcreteFormFactory_TESNPC_45_vftable;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESNPC_45_scalar_deleting_dtor

// @f4 0x1405cdd90
namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESNPC_45_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESNPC; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESNPC(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESNPC_45_vftable;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_scalar_deleting_dtor

// @f4 0x1405cde00
namespace ns_BSTransformExtra_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiExtraData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTransformExtra_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiExtraData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTransformExtra_scalar_deleting_dtor

// @f4 0x1405cde60
namespace ns_CreatureSounds_scalar_deleting_dtor {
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
void* CreatureSounds_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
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
}   // namespace ns_CreatureSounds_scalar_deleting_dtor

// @f4 0x1405cdee0
namespace ns_BGSCharacterTint_Entries_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSCharacterTint_Entries_Clear(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSCharacterTint_Entries_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BGSCharacterTint_Entries_Clear(apArg1, apArg2);
    if (apArg1->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace ns_BGSCharacterTint_Entries_scalar_deleting_dtor

// @f4 0x1405cdf60
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSCharacterMorph {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BGSCharacterMorph(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BGSCharacterMorph
