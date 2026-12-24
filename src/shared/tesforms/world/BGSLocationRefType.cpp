// Functions of shared/tesforms/world/BGSLocationRefType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14038d330
namespace ns_BGSLocationRefType_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* BGSLocationRefType_vftable[];
void BGSKeyword_ctor(Object* apThis);

Object* BGSLocationRefType_ctor(Object* apThis)
{
	BGSKeyword_ctor(apThis);
	apThis->pVtable = BGSLocationRefType_vftable;
	apThis->uiValue = 5;
	return apThis;
}
}   // namespace ns_BGSLocationRefType_ctor

// @f4 0x14038d360
namespace ns_BGSLocationRefType_dtor {
extern void* BGSLocationRefType_vftable[];
void BGSKeyword_ClearData(void* apThis);
void BGSKeyword_dtor(void* apThis);

void BGSLocationRefType_dtor(void** apThis)
{
	*apThis = BGSLocationRefType_vftable;
	BGSKeyword_ClearData(apThis);
	BGSKeyword_dtor(apThis);
}
}   // namespace ns_BGSLocationRefType_dtor

// @f4 0x14038d390
namespace ns_ConcreteFormFactory_BGSLocationRefType_5_ctor {
class TESForm;
class BGSLocationRefType;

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
ConcreteFormFactory<BGSLocationRefType, 5>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(5, this);
}
}   // namespace ns_ConcreteFormFactory_BGSLocationRefType_5_ctor

// @f4 0x14038d400
namespace ns_ConcreteFormFactory_BGSLocationRefType_5_dtor {
class TESForm;
class BGSLocationRefType;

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
ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(5);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSLocationRefType_5_dtor

// @f4 0x14038d460
namespace ns_ConcreteFormFactory_BGSLocationRefType_5_scalar_deleting_dtor {
struct MemoryManager;

struct FormFactory
{
    const void* const* vtable;
};

extern const void* const ConcreteFormFactory_BGSLocationRefType_5_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(FormFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

FormFactory* ConcreteFormFactory_BGSLocationRefType_5_scalar_deleting_dtor(FormFactory* factory, uint32_t deletionFlags)
{
    factory->vtable = ConcreteFormFactory_BGSLocationRefType_5_vftable;
    const uint8_t locationReferenceType = 5;
    IFormFactory_UnregisterFormFactory(locationReferenceType);
    IFormFactory_dtor(factory);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSLocationRefType_5_scalar_deleting_dtor

// @f4 0x14038d4d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLocationRefType;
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

ConcreteFormFactory<BGSLocationRefType, 5>* ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_scalar_deleting_dtor(ConcreteFormFactory<BGSLocationRefType, 5>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038d540
namespace ns_BGSLocationRefType_scalar_deleting_dtor {
void BGSKeyword_ClearData(void* object);
extern const void* const BGSLocationRefType_vftable[];
void BGSKeyword_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSLocationRefType; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSLocationRefType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSLocationRefType_vftable;
    BGSKeyword_ClearData(object);
    BGSKeyword_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSLocationRefType_scalar_deleting_dtor

// @f4 0x14038d5b0
namespace ns_ConcreteFormFactory_BGSLocationRefType_5_Create {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for BGSKeyword (src: base of BGSLocationRefType); its constructor is BGSKeyword_ctor.
class BGSKeyword_ctor_
{
public:
    BGSKeyword_ctor_() throw();
    virtual ~BGSKeyword_ctor_();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x28 - 0x1B];
};

// src: RTTI (class name)
class BGSLocationRefType : public BGSKeyword_ctor_
{
public:
    BGSLocationRefType() throw()
    {
        formType = 5;
    }
    virtual ~BGSLocationRefType();
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual BGSKeyword_ctor_* Create();
};

template <>
BGSKeyword_ctor_* ConcreteFormFactory<BGSLocationRefType, 5>::Create()
{
    return new BGSLocationRefType;
}
}   // namespace ns_ConcreteFormFactory_BGSLocationRefType_5_Create

// @f4 0x14038d620
namespace ns_BGSKeyword_GetFormEditorID {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void* BSFixedString_QString(void*);

void BGSKeyword_GetFormEditorID(Object* apArg1)
{
    BSFixedString_QString(&apArg1->m20);
}
}   // namespace ns_BGSKeyword_GetFormEditorID

// @f4 0x14038d630
namespace ns_ConcreteFormFactory_BGSLocationRefType_5_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLocationRefTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x5);
}
}   // namespace ns_ConcreteFormFactory_BGSLocationRefType_5_GetFormID

// @f4 0x14038d640
namespace ns_ConcreteFormFactory_BGSLocationRefType_5_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSLocationRefType_5_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSLocationRefType_5_GetFormName

// @f4 0x14038d650
namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLocationRefTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_GetObjectCategory

// @f4 0x14038d660
namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_GetObjectName

// @f4 0x14038d670
namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSLocationRefType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSLocationRefTypeFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x48);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_GetObjectType

// @f4 0x1429cb000
namespace ns_init_sLocationRefTypeFactory {
extern void* sLocationRefTypeFactory;
extern void* ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLocationRefTypeFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLocationRefTypeFactory()
{
	IFormFactory_RegisterFormFactory(5, &sLocationRefTypeFactory);
	sLocationRefTypeFactory = ConcreteObjectFormFactory_BGSLocationRefType_5_72_7_vftable;
	atexit_atonexit(atexit_sLocationRefTypeFactory);
}
}   // namespace ns_init_sLocationRefTypeFactory

// @f4 0x142b68580
namespace ns_atexit_sLocationRefTypeFactory {
class BGSLocationRefType;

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

extern ConcreteFormFactory<BGSLocationRefType, 5> sLocationRefTypeFactory;

// At-exit destructor of the location ref type factory: unregisters form type 5.
void atexit_sLocationRefTypeFactory()
{
    sLocationRefTypeFactory.ConcreteFormFactory<BGSLocationRefType, 5>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sLocationRefTypeFactory
