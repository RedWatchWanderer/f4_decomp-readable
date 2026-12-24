// Functions of shared/tesforms/world/TESImageSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1403995e0
namespace ns_TESImageSpace_ctor {
// addr: 0x1403995e0
// src: PC_PDB_2019 0x1403995e0
// src: RTTI class TESImageSpace (TESImageSpace constructor; member names follow the image space data layout)

extern void TESForm_ctor(void* self);   // TESForm constructor
extern void ImageSpaceBaseData_ctor(void* self);   // ImageSpaceBaseData constructor
extern void TESTexture_ctor(void* self);   // TESTexture constructor
extern void* TESImageSpace_vftable[];            // TESImageSpace vftable

struct NiColor
{
    float r;
    float g;
    float b;
};

struct ImageSpaceHDR
{
    float eyeAdaptSpeed;
    float bloomBlurRadius;
    float bloomThreshold;
    float bloomScale;
    float receiveBloomThreshold;
    float white;
    float sunlightScale;
    float skyScale;
    float eyeAdaptStrength;
};

struct ImageSpaceCinematic
{
    float saturation;
    float brightness;
    float contrast;
};

struct ImageSpaceTint
{
    float amount;
    NiColor color;
};

struct ImageSpaceDepthOfField
{
    float strength;
    float distance;
    float range;
    float vignetteRadius;
    float vignetteStrength;
    uint32_t mode;
};

struct ImageSpaceBaseData_1403995e0
{
    ImageSpaceHDR hdr;
    ImageSpaceCinematic cinematic;
    ImageSpaceTint tint;
    ImageSpaceDepthOfField dof;
};

struct TESImageSpace_1403995e0
{
    void** vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x05];
    ImageSpaceBaseData_1403995e0 data;   // 20
    uint8_t lutTexture[0x10];            // 78 TESTexture
    void* spLutTexture;                  // 88 NiPointer<NiTexture>
};

TESImageSpace_1403995e0* TESImageSpace_ctor(TESImageSpace_1403995e0* self)
{
    TESForm_ctor(self);
    self->vtable = TESImageSpace_vftable;
    ImageSpaceBaseData_ctor(&self->data);
    TESTexture_ctor(self->lutTexture);
    self->spLutTexture = 0;
    self->formType = 0x5c;
    NiColor* tintColor = &self->data.tint.color;
    tintColor->r = 0.0f;
    tintColor->g = 0.0f;
    tintColor->b = 0.0f;
    self->data.hdr.eyeAdaptSpeed = 3.0f;
    self->data.hdr.bloomBlurRadius = 7.0f;
    self->data.hdr.bloomThreshold = 0.6f;
    self->data.hdr.bloomScale = 0.5f;
    self->data.hdr.receiveBloomThreshold = 0.15f;
    self->data.hdr.white = 0.15f;
    self->data.hdr.skyScale = 1.5f;
    self->data.hdr.sunlightScale = 1.8f;
    self->data.hdr.eyeAdaptStrength = 3.0f;
    self->data.cinematic.saturation = 0.9f;
    self->data.cinematic.brightness = 1.5f;
    self->data.cinematic.contrast = 1.1f;
    self->data.tint.amount = 0.0f;
    self->data.dof.strength = 0.0f;
    self->data.dof.distance = 0.0f;
    self->data.dof.range = 0.0f;
    self->data.dof.vignetteStrength = 0.0f;
    self->data.dof.mode = 0;
    return self;
}
}   // namespace ns_TESImageSpace_ctor

// @f4 0x1403996a0
namespace ns_TESImageSpace_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    unsigned char m78; // +0x78
    uint8_t pad79[0xf];
    Object2* m88; // +0x88
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char TESImageSpace_vftable[];
void TESForm_dtor(void*);
void TESForm_ClearData(void*);
void TESTexture_dtor(void*);

void TESImageSpace_dtor(Object* apArg1)
{
    apArg1->m0 = TESImageSpace_vftable;
    if (apArg1->m88 != 0)
    {
        Object2* value = apArg1->m88;
        apArg1->m88 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    TESForm_ClearData(apArg1);
    if (apArg1->m88 != 0)
    {
        Object2* value4 = apArg1->m88;
        if (_InterlockedDecrement((long*)&apArg1->m88->m8) == 0)
        {
            value4->vf1();
        }
    }
    TESTexture_dtor(&apArg1->m78);
    TESForm_dtor(apArg1);
}
}   // namespace ns_TESImageSpace_dtor

// @f4 0x140399b20
namespace ns_TESImageSpace_InitializeData {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void TESImageSpace_InitializeData(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace ns_TESImageSpace_InitializeData

// @f4 0x140399b90
namespace ns_TESImageSpace_MakeDefaultInterior {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void TESImageSpace_MakeDefaultInterior(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace ns_TESImageSpace_MakeDefaultInterior

// @f4 0x140399c00
namespace ns_TESImageSpace_MakeDefaultExterior {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned __int64 u64;
	char pad6c[0x4];
	unsigned __int64 u70;
};
#pragma pack(pop)

void TESImageSpace_MakeDefaultExterior(Object* apThis)
{
	apThis->u20 = 0x40400000;
	apThis->u24 = 0x40e00000;
	apThis->u28 = 0x3f19999a;
	apThis->u2c = 0x3f000000;
	apThis->u30 = 0x3e19999a;
	apThis->u54 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u70 = 0;
	apThis->u34 = 0x3e19999a;
	apThis->u3c = 0x3fc00000;
	apThis->u38 = 0x3fe66666;
	apThis->u40 = 0x40400000;
	apThis->u44 = 0x3f666666;
	apThis->u48 = 0x3fc00000;
	apThis->u4c = 0x3f8ccccd;
}
}   // namespace ns_TESImageSpace_MakeDefaultExterior

// @f4 0x140399c70
namespace ns_TESImageSpace_GetImagespaceLUTTexture {
// src: PC_PDB_2019 0x140399c70 (declaration types; members are read and written at byte offsets)

extern uint8_t string_2[];
extern uint8_t string_58[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(uint8_t*, uint8_t*, uint64_t);
uint32_t BSFixedString_QLength(uint8_t*);
uint8_t* BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(uint8_t*, uint8_t*);
uint8_t* BSFixedString_QString(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSFixedString_ctor_void(uint8_t*);
void BSFixedString_ctor_char(uint8_t*, uint8_t*);

uint8_t* TESImageSpace_GetImagespaceLUTTexture(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t v0;
    uint32_t r0;
    uint8_t* r1;
    uint64_t t2;
    r0 = BSFixedString_QLength((self + 0x80));
    if ((r0 == 0)) {
        BSFixedString_ctor_void(a1);
        return a1;
    } else {
        *(uint64_t*)((uint8_t*)l18) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l18 + 0x8) = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(((uint8_t*)l18), string_58, (uint64_t)0);
        r1 = BSFixedString_QString((self + 0x80));
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(((uint8_t*)l18), r1);
        t2 = *(uint64_t*)((uint8_t*)l18);
        BSFixedString_ctor_char(a1, (uint8_t*)((t2 != (uint64_t)0) ? t2 : (uint64_t)string_2));
        if ((t2 != (uint64_t)0)) {
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t2, false);
            v0 = t2;
        } else {
            v0 = (uint64_t)0;
        }
        return a1;
    }
}
}   // namespace ns_TESImageSpace_GetImagespaceLUTTexture

// @f4 0x140399d40
namespace ns_TESImageSpace_GetImageSpaceLUTData {
extern "C" void* TESImageSpace_GetImagespaceLUTTexture(void* self, void* out);
extern "C" void BSFixedString_operator_assign_BSFixedString_2(void* self, void* p);
extern "C" void BSFixedString_dtor(void* out);

struct Local { void* a; };

struct Self {
    void* f00; void* f08; void* f10; void* f18; float f20;
};

Self* TESImageSpace_GetImageSpaceLUTData(Self* self, Self* out)
{
    Local local;
    void* p = TESImageSpace_GetImagespaceLUTTexture(self, &local);
    BSFixedString_operator_assign_BSFixedString_2(out, p);
    BSFixedString_dtor(&local);
    out->f20 = 1.0f;
    *(long long*)((char*)out + 0x24) = 0;
    *(int*)((char*)out + 0x2c) = 0;
    return out;
}
}   // namespace ns_TESImageSpace_GetImageSpaceLUTData

// @f4 0x140399d90
namespace ns_ConcreteFormFactory_TESImageSpace_92_ctor {
class TESForm;
class TESImageSpace;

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
ConcreteFormFactory<TESImageSpace, 92>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(92, this);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_ctor

// @f4 0x140399e00
namespace ns_ConcreteFormFactory_TESImageSpace_92_dtor {
class TESForm;
class TESImageSpace;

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
ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(92);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_dtor

// @f4 0x140399e60
namespace ns_ConcreteFormFactory_TESImageSpace_92_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESImageSpace (form type 0x5c).
struct TESImageSpaceFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESImageSpace_92_vftable; // ConcreteFormFactory<TESImageSpace, 92> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESImageSpaceFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESImageSpace,92> (scalar deleting destructor)
TESImageSpaceFormFactory* TESImageSpaceFormFactory_DeletingDestructor(TESImageSpaceFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESImageSpace_92_vftable;
    IFormFactory_UnregisterFormFactory(0x5c);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_scalar_deleting_dtor

// @f4 0x140399ed0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESImageSpace;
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

ConcreteFormFactory<TESImageSpace, 92>* ConcreteObjectFormFactory_TESImageSpace_92_59_6_scalar_deleting_dtor(ConcreteFormFactory<TESImageSpace, 92>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140399f40
namespace ns_TESImageSpace_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESImageSpace_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESImageSpace_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESImageSpace_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESImageSpace_scalar_deleting_dtor

// @f4 0x140399fa0
namespace ns_ConcreteFormFactory_TESImageSpace_92_Create {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void* MemoryManager_Allocate(Cache* cache, int size, int a3, int a4);
void TESImageSpace_ctor(void* entry);

// Allocates a 0xC0-byte cache entry and hands it to the initializer.
void ConcreteFormFactory_TESImageSpace_92_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* entry = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, 0);
    if (entry)
        TESImageSpace_ctor(entry);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_Create

// @f4 0x140399ff0
namespace ns_ConcreteFormFactory_TESImageSpace_92_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESImageSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5c);
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_GetFormID

// @f4 0x14039a000
namespace ns_ConcreteFormFactory_TESImageSpace_92_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESImageSpace_92_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESImageSpace_92_GetFormName

// @f4 0x14039a010
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESImageSpaceFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectCategory

// @f4 0x14039a020
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectName

// @f4 0x14039a030
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESImageSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESImageSpaceFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x3b);
}
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_GetObjectType

// @f4 0x1429cb350
namespace ns_init_sImageSpaceFactory {
extern void *sImageSpaceFactory;
extern const unsigned __int64 ConcreteObjectFormFactory_TESImageSpace_92_59_6_vftable;

void __fastcall IFormFactory_RegisterFormFactory(unsigned __int8 type, void *factory);
void __fastcall atexit_atonexit(void (*destructor)(void));
void __fastcall atexit_sImageSpaceFactory(void);

void __fastcall init_sImageSpaceFactory(void)
{
	IFormFactory_RegisterFormFactory(0x5Cu, &sImageSpaceFactory);
	sImageSpaceFactory = (void *)&ConcreteObjectFormFactory_TESImageSpace_92_59_6_vftable;
	atexit_atonexit(atexit_sImageSpaceFactory);
}
}   // namespace ns_init_sImageSpaceFactory
