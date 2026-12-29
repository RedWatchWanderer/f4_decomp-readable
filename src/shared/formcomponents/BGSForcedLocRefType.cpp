// Functions of shared/formcomponents/BGSForcedLocRefType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>
#include "MemoryManager.h"

// @f4 0x140049d80
namespace ns_BGSForcedLocRefType_ctor {
class BGSForcedLocRefType {
public:
    virtual ~BGSForcedLocRefType() {}
    uint64_t pForcedType;
    BGSForcedLocRefType();
};

BGSForcedLocRefType::BGSForcedLocRefType() : pForcedType(0) {}

BGSForcedLocRefType* BGSForcedLocRefType_ctor(BGSForcedLocRefType* self)
{
    self->BGSForcedLocRefType::BGSForcedLocRefType();
    return self;
}
}   // namespace ns_BGSForcedLocRefType_ctor

// @f4 0x140049da0
void BGSForcedLocRefType_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x140049db0
// Does nothing (an empty override or callback).
void BGSForcedLocRefType_ClearDataComponent()
{
}

// @f4 0x140049dc0
namespace ns_BGSForcedLocRefType_InitComponent {
extern "C" uint64_t TESForm_GetFile(void*, int32_t);
extern "C" void TESForm_AddCompileIndex(uint32_t*, uint64_t);
class BGSLocationRefType : public TESForm { public: virtual ~BGSLocationRefType() {} };
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
struct S { char pad[8]; void* f8; };
void BGSForcedLocRefType_InitComponent(S* self, void* p)
{
    uint32_t v = *(uint32_t*)((uint8_t*)self + 8);
    if (!v || !p)
        return;
    uint64_t a = TESForm_GetFile(p, -1);
    TESForm_AddCompileIndex(&v, a);
    TESForm* f = TESForm_GetFormByNumericID(v);
    self->f8 = dynamic_cast<BGSLocationRefType*>(f);
}
}   // namespace ns_BGSForcedLocRefType_InitComponent

// @f4 0x140049e30
void BGSForcedLocRefType_CopyComponent_TESForm(void* self, void* arg)
{
    void** vt = *(void***)arg;
    uint32_t r = ((uint32_t (*)(void*))vt[1])(arg);
    if (r == 0x524c4643) {
        *(void**)((char*)self + 8) = *(void**)((char*)arg + 8);
    }
}

// @f4 0x140049e90
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLocationRefType_DEFINED")
namespace ns_TESForm_InitItemTT_BGSLocationRefType {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLocationRefType_DEFINED
#define F4_FORM_REFERENCE_BGSLocationRefType_DEFINED
class BGSLocationRefType : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSLocationRefType(FormReference<BGSLocationRefType>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSLocationRefType*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSLocationRefType
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLocationRefType_DEFINED")

// @f4 0x140049f20
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" char TESForm_RTTI_Type_Descriptor[];
extern "C" char BGSLocationRefType_RTTI_Type_Descriptor[];
void* TESForm_DefaultFormIDResolver_BGSLocationRefType_operator_call(void* a, uint32_t* b) {
    void* p = TESForm_GetFormByNumericID(*b);
    return __RTDynamicCast(p, 0, TESForm_RTTI_Type_Descriptor, BGSLocationRefType_RTTI_Type_Descriptor, 0);
}

// @f4 0x140049f50
namespace ns_BGSForcedLocRefType_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
    virtual void InitializeData();
    virtual void ClearData();
    virtual void CopyFrom(const BaseFormComponent* source);
};

BaseFormComponent* BGSForcedLocRefType_scalar_deleting_dtor(BaseFormComponent* component, uint32_t flags)
{
    component->BaseFormComponent::~BaseFormComponent();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, component, false);
    }
    return component;
}
}   // namespace ns_BGSForcedLocRefType_scalar_deleting_dtor

// @f4 0x140049fa0
// Does nothing (an empty override or callback).
void BGSForcedLocRefType_CopyComponent()
{
}

// @f4 0x140049fb0
class BGSForcedLocRefType;

unsigned int BGSForcedLocRefType_GetFormComponentType(const BGSForcedLocRefType*)
{
    return 0x524c4643u;
}
