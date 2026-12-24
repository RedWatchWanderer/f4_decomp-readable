// Functions of shared/formcomponents/BGSBlockBashData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x140138df0
namespace ns_BGSBlockBashData_ctor {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7BGSBlockBashData@@6B@. Explicit ABI storage view.
extern const unsigned char BGSBlockBashData_vftable[];
struct Fields {void* first;void* second;};
struct BGSBlockBashData {const void* vtable;Fields fields;BGSBlockBashData* BGSBlockBashData_ctor();};
BGSBlockBashData* BGSBlockBashData::BGSBlockBashData_ctor(){vtable=BGSBlockBashData_vftable;memset(&fields,0,sizeof(fields));return this;}
}   // namespace ns_BGSBlockBashData_ctor

// @f4 0x140138e10
namespace ns_BGSBlockBashData_InitializeDataComponent {
// Sets a block-bash component's data to its defaults: no impact data set, no alternate block material.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class BGSImpactDataSet;
class BGSMaterialType;

// src: RTTI (BGSBlockBashData)
class BGSBlockBashData
{
public:
    virtual ~BGSBlockBashData();

    void InitializeDataComponent();

    BGSImpactDataSet* blockBashImpactDataSet;
    BGSMaterialType* altBlockMaterialType;
};

void BGSBlockBashData::InitializeDataComponent()
{
    blockBashImpactDataSet = 0;
    altBlockMaterialType = 0;
}
}   // namespace ns_BGSBlockBashData_InitializeDataComponent

// @f4 0x140138e30
namespace ns_BGSBlockBashData_ClearDataComponent {
// Does nothing (an empty override or callback).
void BGSBlockBashData_ClearDataComponent()
{
}
}   // namespace ns_BGSBlockBashData_ClearDataComponent

// @f4 0x140138e40
namespace ns_BGSBlockBashData_InitComponent {
extern "C" void* TESForm_GetFile(void* self, int index);
extern "C" void TESForm_AddCompileIndex(uint32_t* index, void* file);
extern "C" void* TESForm_GetFormByNumericID(uint32_t index);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BGSBlockBashData_InitComponent(Cls* self, void* form)
{
    if (form == nullptr) {
        return;
    }
    if (self->unk08 != nullptr) {
        uint32_t idx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->unk08));
        void* file = TESForm_GetFile(form, -1);
        TESForm_AddCompileIndex(&idx, file);
        void* result = TESForm_GetFormByNumericID(idx);
        if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x68) {
            self->unk08 = result;
        } else {
            self->unk08 = nullptr;
        }
    }
    if (self->unk10 != nullptr) {
        uint32_t idx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self->unk10));
        void* file = TESForm_GetFile(form, -1);
        TESForm_AddCompileIndex(&idx, file);
        void* result = TESForm_GetFormByNumericID(idx);
        if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x66) {
            self->unk10 = result;
        } else {
            self->unk10 = nullptr;
        }
    }
}
}   // namespace ns_BGSBlockBashData_InitComponent

// @f4 0x140138f10
namespace ns_BGSBlockBashData_CopyComponent {
class BGSImpactDataSet;
class BGSSoundDescriptorForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    void CopyComponent(BaseFormComponent* source);

    BGSImpactDataSet* bashImpact;
    BGSSoundDescriptorForm* blockSound;
};

void BGSBlockBashData::CopyComponent(BaseFormComponent* source)
{
    if (const BGSBlockBashData* data = dynamic_cast<BGSBlockBashData*>(source))
    {
        bashImpact = data->bashImpact;
        blockSound = data->blockSound;
    }
}
}   // namespace ns_BGSBlockBashData_CopyComponent

// @f4 0x140138f60
namespace ns_BGSBlockBashData_GetBlockBashDataForForm {
// addr: 0x140138f60
// src: reasoned from the virtual call at vtable slot +0x20 and the two form offsets

struct Sub { char pad[8]; };

struct Provider {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Sub* Get();
};

struct Form {
    char pad0[0x1a];
    uint8_t type;
    char pad1[0x138 - 0x1b];
    Sub sub138;
    char pad2[0x1f0 - 0x140];
    Sub sub1f0;
};

Sub* BGSBlockBashData_GetBlockBashDataForForm(Form* form, Provider* prov)
{
    Sub* result;
    if (prov) {
        result = prov->Get();
        if (result)
            return result;
    } else {
        result = 0;
    }
    if (result == 0) {
        if (form) {
            int type = form->type;
            switch (type) {
            case 0x1d:
                return &form->sub1f0;
            case 0x2b:
                return &form->sub138;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSBlockBashData_GetBlockBashDataForForm

// @f4 0x140138fc0
namespace ns_BGSBlockBashData_ModBlockBashImpactData {
// BGSBlockBashData_ModBlockBashImpactData: assigns a form (of form type 0x68) to the owner's attached data. Creates the
// data when needed, seeding it from a_source's settings for source form types 0x1d and 0x2b, and
// removes the data again when it ends up empty.

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char formType;
};

struct SourceSettings
{
    void* unk00;
};

class SourceForm : public TESForm
{
public:
    unsigned char pad01b[0x11d];
    SourceSettings typeSettings2B;
    unsigned char pad140[0xb0];
    SourceSettings typeSettings1D;
};

inline SourceSettings* GetSourceSettings(SourceForm* a_source)
{
    unsigned int formType = a_source->formType;
    switch (formType) {
    case 0x1d:
        return &a_source->typeSettings1D;
    case 0x2b:
        return &a_source->typeSettings2B;
    default:
        return 0;
    }
}

class AttachedData
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05();
    virtual void InitFrom(SourceSettings* a_settings);

    TESForm* form;
    void* unk10;
};

class DataOwner
{
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual AttachedData* GetData();
    virtual void RemoveData();
    virtual void CreateData();

    void BGSBlockBashData_ModBlockBashImpactData(TESForm** a_form, SourceForm* a_source);
};

void DataOwner::BGSBlockBashData_ModBlockBashImpactData(TESForm** a_form, SourceForm* a_source)
{
    TESForm* form = *a_form;
    if (!form || form->formType != 0x68) {
        form = 0;
    }
    AttachedData* data = GetData();
    if (form && !data) {
        CreateData();
        data = GetData();
        if (a_source) {
            SourceSettings* settings = GetSourceSettings(a_source);
            if (settings) {
                data->InitFrom(settings);
            }
        }
    }
    if (data) {
        data->form = form;
        if (!form && !data->unk10) {
            RemoveData();
        }
    }
}
}   // namespace ns_BGSBlockBashData_ModBlockBashImpactData

// @f4 0x140139080
namespace ns_BGSBlockBashData_ModBlockBashMaterial {
// Base of the game's forms; the type code is at 0x1A.
class TESForm {
public:
    virtual ~TESForm();

    uint32_t GetFormType() const { return formType; }

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

// The part that forms of type 0x1D and 0x2B have in common and that instance data is set up from.
class SharedFormPart {
public:
    uint64_t unk00;
};

// The first part of a form of type 0x1D.
class Form1DFirstPart : public TESForm {
public:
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
};
class Form1D : public Form1DFirstPart, public SharedFormPart {};

// The first part of a form of type 0x2B.
class Form2BFirstPart : public TESForm {
public:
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
};
class Form2B : public Form2BFirstPart, public SharedFormPart {};

// The shared part of a form, or null for forms that have none.
inline SharedFormPart* GetSharedPart(TESForm* form)
{
    if (form) {
        switch (form->GetFormType()) {
        case 0x1D:
            return static_cast<Form1D*>(form);
        case 0x2B:
            return static_cast<Form2B*>(form);
        }
    }
    return 0;
}

// The data an owner keeps while it has something attached.
class AttachedData {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void InitFrom(SharedFormPart* part);

    void* unk08;
    TESForm* attached;
};

// What refers to the form that is attached.
struct FormReference {
    TESForm* form;
};

// Something a form of type 0x66 can be attached to.
class AttachmentOwner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual AttachedData* GetData();
    virtual void DestroyData();
    virtual void CreateData();

    void BGSBlockBashData_ModBlockBashMaterial(const FormReference& reference, TESForm* source);
};

// Attaches the referenced form when it is of type 0x66, creating the owner's data (set up from the source form's
// shared part) when there is none yet; with any other form the attachment is cleared and data that holds nothing
// else is destroyed.
void AttachmentOwner::BGSBlockBashData_ModBlockBashMaterial(const FormReference& reference, TESForm* source)
{
    TESForm* form = reference.form;
    TESForm* attached = form && form->formType == 0x66 ? form : 0;
    AttachedData* data = GetData();
    if (attached && !data) {
        CreateData();
        data = GetData();
        SharedFormPart* part = GetSharedPart(source);
        if (part) {
            data->InitFrom(part);
        }
    }
    if (data) {
        data->attached = attached;
        if (!data->unk08 && !attached) {
            DestroyData();
        }
    }
}
}   // namespace ns_BGSBlockBashData_ModBlockBashMaterial

// @f4 0x140139150
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSBlockBashData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BGSBlockBashData_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSBlockBashData_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
