// Functions of shared/radiant story/BGSStoryManagerEventNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x1407f1890
namespace ns_BGSStoryManagerEventNode_InitializeData {
// Sets a story manager event node's data to its defaults: the node's own defaults, then no event.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSStoryManagerTreeForm.h.
class BGSRegisteredStoryEvent;

class BGSStoryManagerNodeBase
{
public:
    void InitializeData();                // BGSStoryManagerNodeBase::InitializeData
};

// src: RTTI (BGSStoryManagerEventNode)
class BGSStoryManagerEventNode : public BGSStoryManagerNodeBase
{
public:
    void InitializeData();

    unsigned char unknown000[0x60];
    const BGSRegisteredStoryEvent* event;
};

void BGSStoryManagerEventNode::InitializeData()
{
    BGSStoryManagerNodeBase::InitializeData();
    event = 0;
}
}   // namespace ns_BGSStoryManagerEventNode_InitializeData

// @f4 0x1407f18c0
namespace ns_BGSStoryManagerEventNode_ClearData {
void BGSStoryManagerNodeBase_ClearData();

void BGSStoryManagerEventNode_ClearData(void)
{
    BGSStoryManagerNodeBase_ClearData();
    return;
}
}   // namespace ns_BGSStoryManagerEventNode_ClearData

// @f4 0x1407f18d0
namespace ns_BGSStoryManagerEventNode_Load {
struct Local18;
struct Object;

struct Local18
{
	unsigned int u0;
	char pad04[0x4];
};

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

unsigned char BGSStoryManagerNodeBase_Load();
unsigned int TESFile_GetTESChunk(unsigned __int64);
void TESFile_GetChunkData_uint(unsigned __int64, void*, unsigned int);
void TESFile_NextChunk(unsigned __int64);

unsigned char BGSStoryManagerEventNode_Load(Object* apThis, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	unsigned char r0 = BGSStoryManagerNodeBase_Load();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	unsigned int r1 = TESFile_GetTESChunk(auiArg1);
	if ((unsigned int)r1 == 0x4d414e45)
	{
	kLocal18.u0 = 0;
	TESFile_GetChunkData_uint(auiArg1, &kLocal18, 4);
	TESFile_NextChunk(auiArg1);
	unsigned int v0 = kLocal18.u0;
	apThis->u60 = (unsigned __int64)v0;
	}
	return 1;
}
}   // namespace ns_BGSStoryManagerEventNode_Load

// @f4 0x1407f1950
namespace ns_BGSStoryManagerEventNode_InitItemImpl {
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

class BGSRegisteredStoryEvent;
class BGSStoryManagerEventNode;

class BGSStoryEventManager
{
public:
    uint32_t GetEventIndex(uint32_t id) const throw();
    const BGSRegisteredStoryEvent* GetEventData(uint32_t index) const throw();
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class BGSStoryManager
{
public:
    void AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode) throw();
};

extern BGSStoryManager* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;     // BGSStoryManager::pinstanceS

class BGSStoryManagerNodeBase
{
public:
    virtual ~BGSStoryManagerNodeBase();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void InitItemImpl();

    bool IsInitialized() const { return (flags >> 3) & 1; }

    char pad08[0x10 - 0x08];
    uint32_t flags;                 // 0x10
    char pad14[0x60 - 0x14];
};

// src: RTTI (class name), virtual function slot 22
class BGSStoryManagerEventNode : public BGSStoryManagerNodeBase
{
public:
    virtual void InitItemImpl();

    union
    {
        uint32_t eventId;                       // 0x60
        const BGSRegisteredStoryEvent* pEvent;
    };
};

// src: PC_PDB_2019 0x1407f1950
void BGSStoryManagerEventNode::InitItemImpl()
{
    if (IsInitialized())
        return;
    BGSStoryManagerNodeBase::InitItemImpl();
    uint32_t uiEventID = eventId;
    uint32_t index = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventIndex(uiEventID);
    if (index != 0xFFFFFFFF)
    {
        pEvent = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(index);
        BSTSingletonSDMBase_pinstanceS_BGSStoryManager->AddEventNode(pEvent, this);
    }
    else
    {
        pEvent = 0;
    }
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace ns_BGSStoryManagerEventNode_InitItemImpl

// @f4 0x1407f19d0
namespace ns_BGSStoryManagerEventNode_GetFormEditorID {
// The node's editor ID: its event's name, or a fixed text when it has no event or is not initialized (form flag bit 3).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSRegisteredStoryEvent)
class BGSRegisteredStoryEvent
{
public:
    const char* QName() const;   // the event's name
};

// src: RTTI (TESForm); formFlags after CommonLibF4 TESForms.h, with a bit test of our own
class TESForm
{
public:
    virtual ~TESForm();

    bool IsFlagSet(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }

    unsigned char unknown008[0x8];
    uint32_t formFlags;   // 010
};

// src: RTTI (BGSStoryManagerEventNode; bases BGSStoryManagerBranchNode ... TESForm); event after CommonLibF4
// BGSStoryManagerTreeForm.h
class BGSStoryManagerEventNode : public TESForm
{
public:
    const char* GetFormEditorID() const;

    unsigned char unknown018[0x48];
    const BGSRegisteredStoryEvent* event;   // 060
};

const char* BGSStoryManagerEventNode::GetFormEditorID() const
{
    if (IsFlagSet(3))
    {
        if (event)
            return event->QName();
        return "(No event)";
    }
    return "(Uninitialized event node)";
}
}   // namespace ns_BGSStoryManagerEventNode_GetFormEditorID

// @f4 0x1407f1a00
namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_ctor {
class TESForm;
class BGSStoryManagerEventNode;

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
ConcreteFormFactory<BGSStoryManagerEventNode, 118>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(118, this);
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_ctor

// @f4 0x1407f1af0
namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_dtor {
class TESForm;
class BGSStoryManagerEventNode;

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
ConcreteFormFactory<BGSStoryManagerEventNode, 118>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(118);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_dtor

// @f4 0x1407f1b50
namespace ns_BGSStoryManagerEventNode_dtor {
extern void* BGSStoryManagerEventNode_vftable[];
void BGSStoryManagerNodeBase_ClearData(void* apThis);
void BGSStoryManagerBranchNode_dtor(void* apThis);

void BGSStoryManagerEventNode_dtor(void** apThis)
{
	*apThis = BGSStoryManagerEventNode_vftable;
	BGSStoryManagerNodeBase_ClearData(apThis);
	BGSStoryManagerBranchNode_dtor(apThis);
}
}   // namespace ns_BGSStoryManagerEventNode_dtor

// @f4 0x1407f1b80
namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSStoryManagerEventNode_118_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSStoryManagerEventNode; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSStoryManagerEventNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSStoryManagerEventNode_118_vftable;
    IFormFactory_UnregisterFormFactory(118);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_scalar_deleting_dtor

// @f4 0x1407f1bf0
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSStoryManagerEventNode {
extern "C" void IFormFactory_UnregisterFormFactory(unsigned char formType);
extern "C" void IFormFactory_dtor(void *obj);
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];
extern "C" char ConcreteFormFactory_BGSStoryManagerEventNode_118_vftable;

// src: RTTI vtable ??_7?$ConcreteFormFactory@VBGSStoryManagerEventNode@@struct FactoryStubHG@@@6B@ (form type 0x76).
struct FactoryStub
{
    void *ConstructStoryManagerEventNodeFactory(unsigned int mode);
};

void *FactoryStub::ConstructStoryManagerEventNodeFactory(unsigned int mode)
{
    *(void **)this = &ConcreteFormFactory_BGSStoryManagerEventNode_118_vftable;
    IFormFactory_UnregisterFormFactory(0x76);
    IFormFactory_dtor(this);

    if (mode & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }

    return this;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSStoryManagerEventNode

// @f4 0x1407f1c60
namespace ns_BGSStoryManagerEventNode_scalar_deleting_dtor {
void BGSStoryManagerNodeBase_ClearData(void* object);
extern const void* const BGSStoryManagerEventNode_vftable[];
void BGSStoryManagerBranchNode_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSStoryManagerEventNode; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSStoryManagerEventNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSStoryManagerEventNode_vftable;
    BGSStoryManagerNodeBase_ClearData(object);
    BGSStoryManagerBranchNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSStoryManagerEventNode_scalar_deleting_dtor

// @f4 0x1407f1cd0
namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void BGSStoryManagerEventNode_ctor(void* object);

void ConcreteFormFactory_BGSStoryManagerEventNode_118_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x68, 0, false);
    if (memory != NULL)
        BGSStoryManagerEventNode_ctor(memory);
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_Create

// @f4 0x1407f1d20
namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSStoryManagerEventNode;

const ENUM_FORM_ID kSMEN = static_cast<ENUM_FORM_ID>(0x76);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSStoryManagerEventNode, kSMEN>*)
{
    return kSMEN;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_GetFormID

// @f4 0x1407f1d30
namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSStoryManagerEventNode_118_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerEventNode_118_GetFormName

// @f4 0x1407f1d40
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSStoryManagerEventNode {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSStoryManagerEventNode;

const OBJECT_CATEGORY_TYPE kBGSStoryManagerEventNodeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSStoryManagerEventNode, static_cast<ENUM_FORM_ID>(0x76),
    static_cast<OBJECT_TYPE>(93), kBGSStoryManagerEventNodeObjectCategory> BGSStoryManagerEventNodeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSStoryManagerEventNodeObjectFactory*)
{
    return kBGSStoryManagerEventNodeObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSStoryManagerEventNode

// @f4 0x1407f1d50
namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSStoryManagerEventNode {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName_BGSStoryManagerEventNode(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSStoryManagerEventNode

// @f4 0x1407f1d60
namespace ns_ConcreteObjectFormFactory_GetObjectType_BGSStoryManagerEventNode {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSStoryManagerEventNode;

const OBJECT_TYPE kBGSStoryManagerEventNodeObjectType = static_cast<OBJECT_TYPE>(93);
typedef ConcreteObjectFormFactory<
    BGSStoryManagerEventNode, static_cast<ENUM_FORM_ID>(0x76),
    kBGSStoryManagerEventNodeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSStoryManagerEventNodeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSStoryManagerEventNodeObjectFactory*)
{
    return kBGSStoryManagerEventNodeObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectType_BGSStoryManagerEventNode

// @f4 0x1407f1d70
namespace ns_BGSStoryManagerEventNode_QEvent {
struct UnkObject {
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
    void* unk60;
};

void* BGSStoryManagerEventNode_QEvent(UnkObject* self) {
    return self->unk60;
}
}   // namespace ns_BGSStoryManagerEventNode_QEvent

// @f4 0x142a6b220
namespace ns_init_sStoryEventNodeFactory {
extern void* sStoryEventNodeFactory;
extern void* ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sStoryEventNodeFactory();
int atexit_atonexit(void (*apFunc)());

void init_sStoryEventNodeFactory()
{
	IFormFactory_RegisterFormFactory(0x76, &sStoryEventNodeFactory);
	sStoryEventNodeFactory = ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_vftable;
	atexit_atonexit(atexit_sStoryEventNodeFactory);
}
}   // namespace ns_init_sStoryEventNodeFactory
