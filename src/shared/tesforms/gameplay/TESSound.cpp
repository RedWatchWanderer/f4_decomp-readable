// Functions of shared/tesforms/gameplay/TESSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>

// @f4 0x14055a020
namespace ns_lambda_f86b5dd7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f86b5dd7_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_f86b5dd7_operator_call

// @f4 0x14055a0b0
namespace ns_lambda_e8e9046b_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_e8e9046b_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_e8e9046b_operator_call

// @f4 0x14055a100
namespace ns_lambda_e8e9046b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e8e9046b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_e8e9046b_helper_func_cdecl

// @f4 0x14055a180
namespace ns_lambda_133e8229_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_133e8229_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_133e8229_operator_call

// @f4 0x14055a1a0
namespace ns_lambda_133e8229_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_133e8229_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_133e8229_helper_func_cdecl

// @f4 0x14055a1e0
namespace ns_TESFile_GetChunkDataStructStream_TESSoundDefs_RepeaterData {
namespace BSStreamer {
class ScrapAllocator {
public:
    void* data;
    uint32_t size;
protected:
    void Allocate();
    void Free();
};
}

struct ThreadSafeFileMapStandIn {
    uint64_t table[6];
};

struct FORM {
    uint32_t type;
    uint32_t size;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t unknown;
};

namespace TESSoundDefs {
struct RepeaterData {
    float MinDelay;
    float MaxDelay;
    bool Stackable;
};
}

struct StructStreamBuffer : BSStreamer::ScrapAllocator {
    void Acquire() { Allocate(); }
    void Release() { Free(); }
    const uint8_t* cursor;
    uint16_t formVersion;
    template <typename T> void Read(T& value)
    {
        uint8_t* dest = reinterpret_cast<uint8_t*>(&value);
        for (size_t i = 0; i < sizeof(T); i++)
            dest[i] = *cursor++;
    }
};

class TESFile {
public:
    template <typename T> bool GetChunkDataStructStream(T& aStruct);
    bool GetChunkData(void* buffer, uint32_t size);

    int m_lastError;
    TESFile* pThreadSafeParent;
    ThreadSafeFileMapStandIn ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: PC_PDB_2019 0x14055a1e0
template <>
bool TESFile::GetChunkDataStructStream<TESSoundDefs::RepeaterData>(TESSoundDefs::RepeaterData& aStruct)
{
    StructStreamBuffer buffer;
    buffer.size = m_actualChunkSize;
    buffer.Acquire();
    buffer.cursor = static_cast<const uint8_t*>(buffer.data);
    buffer.formVersion = m_currentform.formVersion;
    bool ok = GetChunkData(buffer.data, buffer.size);
    if (ok) {
        buffer.Read(aStruct.MinDelay);
        buffer.Read(aStruct.MaxDelay);
        if (buffer.formVersion >= 0x71)
            buffer.Read(aStruct.Stackable);
    }
    buffer.Release();
    return ok;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_TESSoundDefs_RepeaterData

// @f4 0x14055a2f0
namespace ns_ConcreteFormFactory_TESSound_18_ctor {
class TESForm;
class TESSound;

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
ConcreteFormFactory<TESSound, 18>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(18, this);
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_ctor

// @f4 0x14055a370
namespace ns_ConcreteFormFactory_TESSound_18_dtor {
class TESForm;
class TESSound;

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
ConcreteFormFactory<TESSound, 18>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(18);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_dtor

// @f4 0x14055a440
namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESSound (form type 0x12).
struct TESSoundFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESSound_18_vftable; // ConcreteFormFactory<TESSound, 18> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESSoundFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESSound, 18, 23, 8> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESSoundFormFactory* ConcreteObjectFormFactory_TESSound_ScalarDeletingDestructor(TESSoundFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESSound_18_vftable;
    IFormFactory_UnregisterFormFactory(0x12);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_scalar_deleting_dtor

// @f4 0x14055a4b0
namespace ns_TESSound_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESBoundAnimObject_dtor(void* object);

// src: RTTI (TESSound, vtable slot 0 is its scalar deleting destructor)
class TESSound
{
public:
	virtual ~TESSound() { TESBoundAnimObject_dtor(this); }

	void* TESSound_scalar_deleting_dtor(unsigned int flags);
};

void* TESSound::TESSound_scalar_deleting_dtor(unsigned int flags)
{
	this->TESSound::~TESSound();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_TESSound_scalar_deleting_dtor

// @f4 0x14055a510
namespace ns_ConcreteFormFactory_TESSound_18_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x4d];
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned char u78;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* TESSound_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESBoundAnimObject_ctor(Result1*);

Result1* ConcreteFormFactory_TESSound_18_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x80, 0, false));
	if (r1)
	{
	TESBoundAnimObject_ctor(r1);
	r1->u1a = 0x12;
	r1->pVtable = TESSound_vftable;
	r1->u68 = 0;
	r1->u70 = 0;
	r1->u78 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_Create

// @f4 0x14055a590
namespace ns_ConcreteFormFactory_TESSound_18_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESSound;

const ENUM_FORM_ID kSOUN = static_cast<ENUM_FORM_ID>(0x12);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESSound, kSOUN>*)
{
    return kSOUN;
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_GetFormID

// @f4 0x14055a5a0
namespace ns_ConcreteFormFactory_TESSound_18_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESSound_18_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESSound_18_GetFormName

// @f4 0x14055a5b0
namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESSound;

const OBJECT_CATEGORY_TYPE kTESSoundObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(8);
typedef ConcreteObjectFormFactory<
    TESSound, static_cast<ENUM_FORM_ID>(0x12),
    static_cast<OBJECT_TYPE>(23), kTESSoundObjectCategory> TESSoundObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESSoundObjectFactory*)
{
    return kTESSoundObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectCategory

// @f4 0x14055a5c0
namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectName

// @f4 0x14055a5d0
namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESSound;

const OBJECT_TYPE kTESSoundObjectType = static_cast<OBJECT_TYPE>(23);
typedef ConcreteObjectFormFactory<
    TESSound, static_cast<ENUM_FORM_ID>(0x12),
    kTESSoundObjectType, static_cast<OBJECT_CATEGORY_TYPE>(8)> TESSoundObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESSoundObjectFactory*)
{
    return kTESSoundObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSound_18_23_8_GetObjectType

// @f4 0x1429d2a00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESSound {
extern unsigned char EmptyIdentifierSC_TESSound[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESSound()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESSound, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESSound

// @f4 0x1429d2a10
namespace ns_init_sSoundFactory {
extern void* sSoundFactory;
extern void* ConcreteObjectFormFactory_TESSound_18_23_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoundFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoundFactory()
{
	IFormFactory_RegisterFormFactory(0x12, &sSoundFactory);
	sSoundFactory = ConcreteObjectFormFactory_TESSound_18_23_8_vftable;
	atexit_atonexit(atexit_sSoundFactory);
}
}   // namespace ns_init_sSoundFactory
