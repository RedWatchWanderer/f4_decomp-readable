// Functions of shared/formcomponents/BGSPreviewTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x1400549e0
namespace ns_BGSPreviewTransform_ctor {
class BGSPreviewTransform;

class BGSPreviewTransform {
public:
    BGSPreviewTransform();
    virtual ~BGSPreviewTransform();
    void* transformData;
};

// src: RTTI for BGSPreviewTransform; initializes the component state.
BGSPreviewTransform::BGSPreviewTransform()
{
    transformData = 0;
}
}   // namespace ns_BGSPreviewTransform_ctor

// @f4 0x140054a00
namespace ns_BGSPreviewTransform_InitializeDataComponent {
void BGSPreviewTransform_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace ns_BGSPreviewTransform_InitializeDataComponent

// @f4 0x140054a10
namespace ns_BGSPreviewTransform_ClearDataComponent {
// Does nothing (an empty override or callback).
void BGSPreviewTransform_ClearDataComponent()
{
}
}   // namespace ns_BGSPreviewTransform_ClearDataComponent

// @f4 0x140054a20
namespace ns_BGSPreviewTransform_Load {
extern "C" void TESFile_GetChunkData_uint(void* a, uint32_t* out, uint32_t n);

void BGSPreviewTransform_Load(char* self, void* p)
{
    if (p) {
        uint32_t out = 0;
        TESFile_GetChunkData_uint(p, &out, 4);
        *(uint64_t*)(self + 8) = out;
    }
}
}   // namespace ns_BGSPreviewTransform_Load

// @f4 0x140054a60
namespace ns_BGSPreviewTransform_InitComponent {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSTransform_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSPreviewTransform_InitComponent(uint64_t self, uint64_t apForm)
{
    uint32_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value61 == 0)) {
        if (!(apForm == 0)) {
            const uint32_t value241 = *reinterpret_cast<const uint32_t*>(self + 0x8);
            outputValue1 = value241;
            if (!(value241 == 0)) {
                const uint64_t callResult411 = TESForm_GetFile(apForm, (static_cast<uint32_t>(apForm) | 0xffffffffu));
                TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult411);
                const uint32_t value591 = outputValue1;
                const uint64_t callResult631 = TESForm_GetFormByNumericID(value591);
                const uint64_t callResult951 = RTDynamicCast(callResult631, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSTransform_RTTI_Type_Descriptor), 0);
                *reinterpret_cast<uint64_t*>(self + 0x8) = callResult951;
            }
        }
    }
}
}   // namespace ns_BGSPreviewTransform_InitComponent

// @f4 0x140054ae0
namespace ns_BGSPreviewTransform_CopyComponent_TESForm {
struct FormComponent {
    virtual void Initialize();
    virtual uint32_t GetComponentType() const;
};

struct PreviewTransform : FormComponent {
    void* transform;
    void BGSPreviewTransform_CopyComponent_TESForm(const FormComponent* source);
};

void PreviewTransform::BGSPreviewTransform_CopyComponent_TESForm(const FormComponent* source)
{
    if (source) {
        const uint32_t sourceType = source->GetComponentType();
        if (sourceType == GetComponentType())
            transform = static_cast<const PreviewTransform*>(source)->transform;
    }
}
}   // namespace ns_BGSPreviewTransform_CopyComponent_TESForm

// @f4 0x140054b40
namespace ns_BGSPreviewTransform_GetPreviewTransform {
extern "C" extern void* DefaultPreviewTransform_pForm;

struct VT { char pad[0x228]; void* (*fn)(void* self); };
struct Obj { VT* vt; };

void* BGSPreviewTransform_GetPreviewTransform(Obj* self)
{
    if (self) {
        void* r = self->vt->fn(self);
        if (r) {
            void* p = *(void**)((char*)r + 8);
            if (p)
                return p;
        }
    }
    return DefaultPreviewTransform_pForm;
}
}   // namespace ns_BGSPreviewTransform_GetPreviewTransform

// @f4 0x140054b80
namespace ns_BGSPreviewTransform_ApplyPreviewTransform {
struct Listener;
struct Event;
struct EventSource;

typedef EventSource* (*GetEventSource)(void* owner);

struct EventOwner
{
    const GetEventSource* vtable;
};

struct EventSource
{
    void* vtable;
    Listener* listener;
};

extern Listener* DefaultPreviewTransform_pForm;

void BGSTransform_ApplyTo3D(Listener* listener, Event* event);

void BGSPreviewTransform_ApplyPreviewTransform(EventOwner* owner, Event* event)
{
    if (owner && event)
    {
        EventSource* source = owner->vtable[69](owner);
        Listener* listener = source ? source->listener : 0;
        if (!listener)
        {
            listener = DefaultPreviewTransform_pForm;
        }
        if (listener)
        {
            BGSTransform_ApplyTo3D(listener, event);
        }
    }
}
}   // namespace ns_BGSPreviewTransform_ApplyPreviewTransform

// @f4 0x140054bf0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSTransform_DEFINED")
namespace ns_TESForm_InitItemTT_BGSTransform {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSTransform_DEFINED
#define F4_FORM_REFERENCE_BGSTransform_DEFINED
class BGSTransform : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSTransform(FormReference<BGSTransform>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSTransform*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSTransform
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSTransform_DEFINED")

// @f4 0x140054c80
namespace ns_TESForm_DefaultFormIDResolver_BGSTransform_operator_call {
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char BGSTransform_RTTI_Type_Descriptor;
extern char TESForm_RTTI_Type_Descriptor;

void* TESForm_DefaultFormIDResolver_BGSTransform_operator_call(void* a, uint32_t* p)
{
    void* obj = TESForm_GetFormByNumericID(*p);
    return __RTDynamicCast(obj, 0, &TESForm_RTTI_Type_Descriptor, &BGSTransform_RTTI_Type_Descriptor, 0);
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSTransform_operator_call

// @f4 0x140054cb0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSPreviewTransform_scalar_deleting_dtor {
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

BaseFormComponent* BGSPreviewTransform_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace ns_BGSPreviewTransform_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140054d00
namespace ns_BGSPreviewTransform_CopyComponent {
// Does nothing (an empty override or callback).
void BGSPreviewTransform_CopyComponent()
{
}
}   // namespace ns_BGSPreviewTransform_CopyComponent

// @f4 0x140054d10
namespace ns_BGSPreviewTransform_GetFormComponentType {
class BGSPreviewTransform;

unsigned int BGSPreviewTransform_GetFormComponentType(const BGSPreviewTransform*)
{
    return 0x4e525450u;
}
}   // namespace ns_BGSPreviewTransform_GetFormComponentType

// @f4 0x140054d20
namespace ns_BGSPreviewTransform_QTransform {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t BGSPreviewTransform_QTransform(const Object* object)
{
    return object->value;
}
}   // namespace ns_BGSPreviewTransform_QTransform

// @f4 0x1429a2a00
namespace ns_init_DefaultPreviewTransform {
extern unsigned char DefaultPreviewTransform[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DefaultPreviewTransform();

void init_DefaultPreviewTransform()
{
    BGSDefaultObject_ctor(DefaultPreviewTransform, "DefaultPreviewTransform_DO", 7, "This transform is the one used for preview on all forms which do not have a hand tagged transform.");
    atexit_atonexit(atexit_DefaultPreviewTransform);
}
}   // namespace ns_init_DefaultPreviewTransform

// @f4 0x142b52960
namespace ns_atexit_DefaultPreviewTransform {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultPreviewTransform;
void BGSDefaultObject_dtor(void *object);

void atexit_DefaultPreviewTransform() { BGSDefaultObject_dtor(&DefaultPreviewTransform); }
}   // namespace ns_atexit_DefaultPreviewTransform
