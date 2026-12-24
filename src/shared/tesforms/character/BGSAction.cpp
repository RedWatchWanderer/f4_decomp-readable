// Functions of shared/tesforms/character/BGSAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x14055aca0
namespace ns_BGSAction_ctor {
uint64_t BGSKeyword_ctor();
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);

extern unsigned char BGSAction_vftable[];
extern uint32_t BGSAction_uiActionCount;

uint64_t BGSAction_ctor(uint64_t arg1)
{
    BGSKeyword_ctor();
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 6;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BGSAction_vftable);
    TESForm_SetInitialized(arg1, 1);
    const uint32_t value5 = BGSAction_uiActionCount;
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value5;
    BGSAction_uiActionCount = (BGSAction_uiActionCount + 1);
    return arg1;
}
}   // namespace ns_BGSAction_ctor

// @f4 0x14055acf0
namespace ns_BGSAction_dtor {
extern void* BGSAction_vftable[];
void BGSKeyword_ClearData(void* apThis);
void BGSKeyword_dtor(void* apThis);

void BGSAction_dtor(void** apThis)
{
	*apThis = BGSAction_vftable;
	BGSKeyword_ClearData(apThis);
	BGSKeyword_dtor(apThis);
}
}   // namespace ns_BGSAction_dtor

// @f4 0x14055ad20
namespace ns_ConcreteFormFactory_BGSAction_6_ctor {
class TESForm;
class BGSAction;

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
ConcreteFormFactory<BGSAction, 6>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(6, this);
}
}   // namespace ns_ConcreteFormFactory_BGSAction_6_ctor

// @f4 0x14055ad90
namespace ns_ConcreteFormFactory_BGSAction_6_dtor {
class TESForm;
class BGSAction;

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
ConcreteFormFactory<BGSAction, 6>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(6);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSAction_6_dtor

// @f4 0x14055ae60
namespace ns_ConcreteObjectFormFactory_BGSAction_6_76_0_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSAction (form type 0x6).
struct BGSActionFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSAction_6_vftable; // ConcreteFormFactory<BGSAction, 6> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSActionFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSAction, 6, 76, 0> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSActionFormFactory* ConcreteObjectFormFactory_BGSAction_ScalarDeletingDestructor(BGSActionFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSAction_6_vftable;
    IFormFactory_UnregisterFormFactory(0x6);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAction_6_76_0_scalar_deleting_dtor

// @f4 0x14055aed0
namespace ns_BGSAction_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* BGSAction_vftable[];
void BGSKeyword_ClearData(Object* apThis);
void BGSKeyword_dtor(Object* apThis);

Object* BGSAction_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BGSAction_vftable;
	BGSKeyword_ClearData(apThis);
	BGSKeyword_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSAction_scalar_deleting_dtor

// @f4 0x14055af40
namespace ns_ConcreteFormFactory_BGSAction_6_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class BGSKeyword;
extern void BGSKeyword_ctor(BGSKeyword*) throw();
extern void TESForm_SetInitialized(TESForm*, bool) throw();
extern unsigned BGSAction_uiActionCount;

class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class __declspec(novtable) BGSKeyword : public TESForm {
    const char* formEditorID;
public:
    BGSKeyword() { BGSKeyword_ctor(this); }
};

class BGSAction : public BGSKeyword {
    unsigned index;
public:
    BGSAction() {
        formType = 6;
        TESForm_SetInitialized(this, true);
        index = BGSAction_uiActionCount++;
    }
    virtual ~BGSAction();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x14055af40
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSAction, 6>::Create();
}   // namespace ns_ConcreteFormFactory_BGSAction_6_Create

// @f4 0x14055afc0
namespace ns_ConcreteFormFactory_BGSAction_6_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSAction;

const ENUM_FORM_ID kAACT = static_cast<ENUM_FORM_ID>(0x06);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSAction, kAACT>*)
{
    return kAACT;
}
}   // namespace ns_ConcreteFormFactory_BGSAction_6_GetFormID

// @f4 0x14055afd0
namespace ns_ConcreteFormFactory_BGSAction_6_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSAction_6_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSAction_6_GetFormName

// @f4 0x14055afe0
namespace ns_ConcreteObjectFormFactory_BGSAction_6_76_0_GetObjectCategory {
int ConcreteObjectFormFactory_BGSAction_6_76_0_GetObjectCategory(void* self)
{
    return 0;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAction_6_76_0_GetObjectCategory

// @f4 0x14055aff0
namespace ns_ConcreteObjectFormFactory_BGSAction_6_76_0_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSAction_6_76_0_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAction_6_76_0_GetObjectName

// @f4 0x14055b000
namespace ns_ConcreteObjectFormFactory_BGSAction_6_76_0_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSAction;

const OBJECT_TYPE kBGSActionObjectType = static_cast<OBJECT_TYPE>(76);
typedef ConcreteObjectFormFactory<
    BGSAction, static_cast<ENUM_FORM_ID>(0x06),
    kBGSActionObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> BGSActionObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSActionObjectFactory*)
{
    return kBGSActionObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAction_6_76_0_GetObjectType

// @f4 0x1429d2a70
namespace ns_init_sActorActionFactory {
extern void* sActorActionFactory;
extern void* ConcreteObjectFormFactory_BGSAction_6_76_0_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sActorActionFactory();
int atexit_atonexit(void (*apFunc)());

void init_sActorActionFactory()
{
	IFormFactory_RegisterFormFactory(6, &sActorActionFactory);
	sActorActionFactory = ConcreteObjectFormFactory_BGSAction_6_76_0_vftable;
	atexit_atonexit(atexit_sActorActionFactory);
}
}   // namespace ns_init_sActorActionFactory
