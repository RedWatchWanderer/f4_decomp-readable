// Functions of shared/tesforms/objects/BGSMovableStatic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1402f0c20
namespace ns_BGSMovableStatic_ctor {
extern uint8_t BGSMovableStatic_vftable_TESBoundObject[];
extern uint8_t BGSMovableStatic_vftable_BGSModelMaterialSwap[];
extern uint8_t BGSMovableStatic_vftable_BGSPropertySheet[];
extern uint8_t BGSMovableStatic_vftable_BGSForcedLocRefType[];
extern uint8_t BGSMovableStatic_vftable[];
extern uint8_t BGSMovableStatic_vftable_BaseFormComponent[];
extern uint8_t BGSMovableStatic_vftable_IKeywordFormBase[];
void TESObjectSTAT_ctor();
void BGSDestructibleObjectForm_ctor(uint64_t);
void BGSKeywordForm_ctor(uint64_t);

uint64_t * BGSMovableStatic_ctor(uint64_t *argument1)

{
  TESObjectSTAT_ctor();
  BGSDestructibleObjectForm_ctor((uint64_t)(argument1 + 0x1d));
  BGSKeywordForm_ctor((uint64_t)(argument1 + 0x1f));
  *argument1 = (uint64_t)BGSMovableStatic_vftable_TESBoundObject;
  argument1[0xd] = (uint64_t)BGSMovableStatic_vftable_BGSModelMaterialSwap;
  argument1[0x15] = (uint64_t)BGSMovableStatic_vftable_BGSPropertySheet;
  argument1[0x17] = (uint64_t)BGSMovableStatic_vftable_BGSForcedLocRefType;
  argument1[0x1d] = (uint64_t)BGSMovableStatic_vftable;
  argument1[0x1f] = (uint64_t)BGSMovableStatic_vftable_BaseFormComponent;
  argument1[0x20] = (uint64_t)BGSMovableStatic_vftable_IKeywordFormBase;
  *(uint8_t *)(argument1 + 0x24) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x26;
  argument1[0x23] = 0;
  return argument1;
}
}   // namespace ns_BGSMovableStatic_ctor

// @f4 0x1402f0ce0
namespace ns_BGSMovableStatic_dtor {
// BGSMovableStatic (src: RTTI)
struct BGSMovableStatic {
    const void* const* vtable;
    char unknown08[0x60];
    const void* const* vtableBGSModelMaterialSwap;
    char unknown70[0x38];
    const void* const* vtableBGSPropertySheet;
    char unknownb0[0x08];
    const void* const* vtableBGSForcedLocRefType;
    char unknownc0[0x28];
    const void* const* vtableBGSDestructibleObjectForm;
    char unknownf0[0x08];
    const void* const* vtableBGSKeywordForm;
    const void* const* vtableIKeywordFormBase;
};

// src: RTTI vtable ??_7BGSMovableStatic@@6B@
extern const void* const BGSMovableStatic_vftable_TESBoundObject[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSModelMaterialSwap@@@
extern const void* const BGSMovableStatic_vftable_BGSModelMaterialSwap[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSPropertySheet@@@
extern const void* const BGSMovableStatic_vftable_BGSPropertySheet[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSForcedLocRefType@@@
extern const void* const BGSMovableStatic_vftable_BGSForcedLocRefType[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSDestructibleObjectForm@@@
extern const void* const BGSMovableStatic_vftable[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BBGSKeywordForm@@@
extern const void* const BGSMovableStatic_vftable_BaseFormComponent[];
// src: RTTI vtable ??_7BGSMovableStatic@@6BIKeywordFormBase@@@
extern const void* const BGSMovableStatic_vftable_IKeywordFormBase[];
void BGSDestructibleObjectForm_dtor(void* object);
void BGSKeywordForm_dtor(void* object);
void TESObjectSTAT_dtor(void* object);

// src: RTTI (destructor of BGSMovableStatic; the scalar deleting destructor in vtable slot 0 calls it)
void BGSMovableStatic_Destructor(BGSMovableStatic* object)
{
    object->vtable = BGSMovableStatic_vftable_TESBoundObject;
    object->vtableBGSModelMaterialSwap = BGSMovableStatic_vftable_BGSModelMaterialSwap;
    object->vtableBGSPropertySheet = BGSMovableStatic_vftable_BGSPropertySheet;
    object->vtableBGSForcedLocRefType = BGSMovableStatic_vftable_BGSForcedLocRefType;
    object->vtableBGSDestructibleObjectForm = BGSMovableStatic_vftable;
    object->vtableBGSKeywordForm = BGSMovableStatic_vftable_BaseFormComponent;
    object->vtableIKeywordFormBase = BGSMovableStatic_vftable_IKeywordFormBase;
    BGSKeywordForm_dtor(&object->vtableBGSKeywordForm);
    BGSDestructibleObjectForm_dtor(&object->vtableBGSDestructibleObjectForm);
    TESObjectSTAT_dtor(object);
}
}   // namespace ns_BGSMovableStatic_dtor

// @f4 0x1402f0d80
namespace ns_BGSMovableStatic_InitializeData {
// BGSMovableStatic_InitializeData: clears the pointer at +0x118.
// src: reasoned (name unknown)
struct Object {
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
    void*    value;  // 118

    void BGSMovableStatic_InitializeData();
};

void Object::BGSMovableStatic_InitializeData()
{
    value = 0;
}
}   // namespace ns_BGSMovableStatic_InitializeData

// @f4 0x1402f1160
namespace ns_BGSMovableStatic_InitItemImpl {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t BGSAudio_GetSoundDescriptor_uint(uint32_t);

void BGSMovableStatic_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x118);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            const uint64_t callResult361 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
            const uint32_t value541 = outputValue1;
            const uint64_t callResult581 = BGSAudio_GetSoundDescriptor_uint(value541);
            *reinterpret_cast<uint64_t*>(arg1 + 0x118) = callResult581;
        }
        TESForm_SetInitialized(arg1, 1);
    }
}
}   // namespace ns_BGSMovableStatic_InitItemImpl

// @f4 0x1402f11c0
namespace ns_GetComponentsBGSMovableStatic {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSNavmeshableObject
{
public:
    virtual ~BGSNavmeshableObject();
    uint64_t unk08, unk10, unk18;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

// The first part of the class: up to the components this function returns.
class BGSMovableStatic :
    public TESBoundObject,
    public BGSModelMaterialSwap,
    public BGSPropertySheet,
    public BGSForcedLocRefType,
    public BGSNavmeshableObject,
    public BGSDestructibleObjectForm,
    public BGSKeywordForm
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CDOF = 0x464f4443,   // the destruction data
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// The components of a static.
BaseFormComponent* GetComponentsTESObjectSTAT(TESForm* form, unsigned int componentID);

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a movable static, or null.
BaseFormComponent* GetComponentsMSTT(TESForm* form, unsigned int componentID)
{
    BGSMovableStatic* const item = static_cast<BGSMovableStatic*>(form);
    BaseFormComponent* component;
    if (componentID == COMPONENT_ID_CDOF)
        component = static_cast<BGSDestructibleObjectForm*>(item);
    else if (componentID == COMPONENT_ID_CKWD)
        component = static_cast<BGSKeywordForm*>(item);
    else
        component = GetComponentsTESObjectSTAT(form, componentID);
    return component;
}
}   // namespace ns_GetComponentsBGSMovableStatic

// @f4 0x1402f1200
namespace ns_ConcreteFormFactory_BGSMovableStatic_38_ctor {
class TESForm;
class BGSMovableStatic;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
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
ConcreteFormFactory<BGSMovableStatic, 38>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(38, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMovableStatic_38_ctor

// @f4 0x1402f1280
namespace ns_ConcreteFormFactory_BGSMovableStatic_38_dtor {
class TESForm;
class BGSMovableStatic;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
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
ConcreteFormFactory<BGSMovableStatic, 38>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(38);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMovableStatic_38_dtor

// @f4 0x1402f12b0
namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_dtor {
class BGSMovableStatic;

// Creates forms of one type.  src: RTTI
class IFormFactory
{
public:
    virtual void* Create();
};

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(IFormFactory* factory);

// The factory for one form class and form type.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

// Destructor of the movable static factory: unregisters form type 0x26.
void ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_dtor(ConcreteFormFactory<BGSMovableStatic, 0x26>* factory)
{
    factory->ConcreteFormFactory<BGSMovableStatic, 0x26>::~ConcreteFormFactory();
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_dtor

// @f4 0x1402f1320
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSMovableStatic_38_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSMovableStatic;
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

ConcreteFormFactory<BGSMovableStatic, 38>* ConcreteFormFactory_BGSMovableStatic_38_scalar_deleting_dtor(ConcreteFormFactory<BGSMovableStatic, 38>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMovableStatic, 38>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSMovableStatic_38_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f1390
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSMovableStatic;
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

ConcreteFormFactory<BGSMovableStatic, 38>* ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_scalar_deleting_dtor(ConcreteFormFactory<BGSMovableStatic, 38>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSMovableStatic, 38>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f1400
namespace ns_BGSMovableStatic_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMovableStatic_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMovableStatic_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMovableStatic_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSMovableStatic_scalar_deleting_dtor

// @f4 0x1402f1460
namespace ns_ConcreteFormFactory_BGSMovableStatic_38_Create {
class MemoryManager;
class BGSMovableStatic;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMovableStatic* BGSMovableStatic_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMovableStatic, static_cast<ENUM_FORM_ID>(38)> {
public:
    virtual BGSMovableStatic* Create();
};

// src: RTTI identifies the form factory specialization.
BGSMovableStatic* ConcreteFormFactory<BGSMovableStatic, static_cast<ENUM_FORM_ID>(38)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x128;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSMovableStatic_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSMovableStatic_38_Create

// @f4 0x1402f14b0
namespace ns_ConcreteFormFactory_BGSMovableStatic_38_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMovableStatic factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMovableStaticFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x26);
}
}   // namespace ns_ConcreteFormFactory_BGSMovableStatic_38_GetFormID

// @f4 0x1402f14c0
namespace ns_ConcreteFormFactory_BGSMovableStatic_38_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMovableStatic_38_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMovableStatic_38_GetFormName

// @f4 0x1402f14d0
namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMovableStatic factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMovableStaticFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_GetObjectCategory

// @f4 0x1402f14e0
namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_GetObjectName

// @f4 0x1402f14f0
namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMovableStatic factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMovableStaticFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x2a);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_GetObjectType

// @f4 0x1402f1500
namespace ns_TESObjectSTAT_GetPlayable {
class BGSMovableStatic;

bool TESObjectSTAT_GetPlayable(const BGSMovableStatic*)
{
    return true;
}
}   // namespace ns_TESObjectSTAT_GetPlayable

// @f4 0x1402f1510
namespace ns_TESObjectSTAT_IsHeadingMarker {
// Reasoned: whether flag bit 2 (at 0x10) is set or the type (0x14) is 0x34.
struct TESObjectSTAT_IsHeadingMarker_Object
{
    bool TESObjectSTAT_IsHeadingMarker() const;
    bool IsBit2() const { return ((flags >> 2) & 1) ? true : false; }

    uint8_t  unk00[0x10];
    uint32_t flags; // 0x10
    uint32_t type;  // 0x14
};

bool TESObjectSTAT_IsHeadingMarker_Object::TESObjectSTAT_IsHeadingMarker() const
{
    if (IsBit2() || type == 0x34)
        return true;
    return false;
}
}   // namespace ns_TESObjectSTAT_IsHeadingMarker

// @f4 0x1402f1530
namespace ns_TESObjectSTAT_IsHeadtrackMarker {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t TESObjectSTAT_IsHeadtrackMarker(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace ns_TESObjectSTAT_IsHeadtrackMarker

// @f4 0x1402f1540
namespace ns_BGSMovableStatic_SetLoopingSound {
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

void BGSMovableStatic_SetLoopingSound(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_BGSMovableStatic_SetLoopingSound

// @f4 0x1429c17f0
namespace ns_init_BGSMovableStaticRegister {
extern unsigned char BGSMovableStaticRegister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsBGSMovableStatic();

void init_BGSMovableStaticRegister()
{
    RegisterComponentAccessFunction_ctor(BGSMovableStaticRegister, 0x26, GetComponentsBGSMovableStatic);
}
}   // namespace ns_init_BGSMovableStaticRegister

// @f4 0x1429c1810
namespace ns_init_ExplodableCar_DO {
extern unsigned char ExplodableCar_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ExplodableCar_DO();

void init_ExplodableCar_DO()
{
    BGSDefaultObject_ctor(ExplodableCar_DO, "ExplodableCar_DO", 4, "Keyword indicating explodable cars.");
    atexit_atonexit(atexit_ExplodableCar_DO);
}
}   // namespace ns_init_ExplodableCar_DO

// @f4 0x1429c1850
namespace ns_init_sMovableStaticFactory {
extern void* sMovableStaticFactory;
extern void* ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMovableStaticFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMovableStaticFactory()
{
	IFormFactory_RegisterFormFactory(0x26, &sMovableStaticFactory);
	sMovableStaticFactory = ConcreteObjectFormFactory_BGSMovableStatic_38_42_3_vftable;
	atexit_atonexit(atexit_sMovableStaticFactory);
}
}   // namespace ns_init_sMovableStaticFactory

// @f4 0x142b62d50
namespace ns_atexit_ExplodableCar_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExplodableCar_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ExplodableCar_DO() { BGSDefaultObject_dtor(&ExplodableCar_DO); }
}   // namespace ns_atexit_ExplodableCar_DO
