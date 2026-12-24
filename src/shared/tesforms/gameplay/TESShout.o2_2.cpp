// Functions of shared/tesforms/gameplay/TESShout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140559020
namespace ns_lambda_641f8fb8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_641f8fb8_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_641f8fb8_operator_call

// @f4 0x140559040
namespace ns_lambda_641f8fb8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_641f8fb8_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_641f8fb8_helper_func_cdecl

// @f4 0x140559070
namespace ns_lambda_dd80361e_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_dd80361e_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_dd80361e_operator_call

// @f4 0x1405590c0
namespace ns_lambda_dd80361e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dd80361e_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_dd80361e_helper_func_cdecl

// @f4 0x1405591b0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_30eb5cf8 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904(void* element, void* first, void* second);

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
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_30eb5cf8(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_30eb5cf8

// @f4 0x140559230
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904 {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904

// @f4 0x140559300
namespace ns_TESFile_GetChunkDataStructStream_TESShout_Variation {
// A record's raw bytes are slurped into a scratch buffer first, so the loader can
// pick the fields it knows out of the front of the record and still let the buffer
// release consume whatever the record actually held.

struct RecordStream
{
    uint8_t pad000[0x2b0];
    uint16_t field2b0;
    uint8_t pad2B2[0x6];
    uint32_t field2b8;
};

struct ScratchBuffer
{
    uint8_t* buffer;
    uint32_t size;
    uint8_t* pos;
    uint16_t field18;
};

struct RecordEntry
{
    uint64_t field00;
    uint64_t field08;
    uint8_t field10[4];
    uint8_t pad14[4];
};

extern "C" {
void BSStreamer_ScrapAllocator_Allocate(ScratchBuffer* self);
void BSStreamer_ScrapAllocator_Free(ScratchBuffer* self);
bool TESFile_GetChunkData_void_u_int(RecordStream* stream, void* dest, uint32_t size);
}

static inline void ReadBytes(ScratchBuffer& self, void* dest, uint32_t size)
{
    uint8_t* out = static_cast<uint8_t*>(dest);
    for (uint32_t i = 0; i < size; ++i)
        out[i] = *self.pos++;
}

bool TESFile_GetChunkDataStructStream_TESShout_Variation(RecordStream* stream, RecordEntry* entry)
{
    ScratchBuffer scratch;
    scratch.size = stream->field2b8;
    BSStreamer_ScrapAllocator_Allocate(&scratch);
    scratch.pos = scratch.buffer;
    scratch.field18 = stream->field2b0;

    bool result = TESFile_GetChunkData_void_u_int(stream, scratch.pos, scratch.size);
    if (result)
    {
        uint32_t first = 0;
        uint32_t second = 0;
        ReadBytes(scratch, &first, 4);
        ReadBytes(scratch, &second, 4);
        ReadBytes(scratch, entry->field10, 4);
        entry->field00 = first;
        entry->field08 = second;
    }

    BSStreamer_ScrapAllocator_Free(&scratch);
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_TESShout_Variation

// @f4 0x140559430
namespace ns_ConcreteFormFactory_TESShout_123_ctor {
class TESForm;
class TESShout;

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
ConcreteFormFactory<TESShout, 123>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(123, this);
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_ctor

// @f4 0x140559560
namespace ns_ConcreteFormFactory_TESShout_123_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESShout (form type 0x7b).
struct TESShoutFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESShout_123_vftable; // ConcreteFormFactory<TESShout, 123> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESShoutFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESShout,123> (scalar deleting destructor)
TESShoutFormFactory* TESShoutFormFactory_DeletingDestructor(TESShoutFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESShout_123_vftable;
    IFormFactory_UnregisterFormFactory(0x7b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_scalar_deleting_dtor

// @f4 0x1405595d0
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESShout (form type 0x7b).
struct TESShoutFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESShout_123_vftable; // ConcreteFormFactory<TESShout, 123> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESShoutFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESShout, 123, 79, 9> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESShoutFormFactory* ConcreteObjectFormFactory_TESShout_ScalarDeletingDestructor(TESShoutFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESShout_123_vftable;
    IFormFactory_UnregisterFormFactory(0x7b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_scalar_deleting_dtor

// @f4 0x140559640
namespace ns_TESShout_scalar_deleting_dtor {
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

// Prepares the memory manager before its first use.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

// The vtables the shout's subobjects point at.  src: RTTI
extern "C" char TESShout_vftable[];  // ??_7TESShout@@6B@
extern "C" char TESShout_vftable_2[];  // ??_7TESShout@@6BTESFullName@@@
extern "C" char TESShout_vftable_3[];  // ??_7TESShout@@6BBGSMenuDisplayObject@@@
extern "C" char BaseFormComponent_vftable[];  // ??_7BaseFormComponent@@6B@

// Destroys the menu-display part.  src: reasoned name
extern "C" void BGSMenuDisplayObject_dtor(void* part);

// Destroys the component at 0x28.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void* part);

// Destroys the form part.  src: RTTI (TESForm)
extern "C" void TESForm_dtor(void* self);

// A shout form with the four component subobjects this destructor touches.
// src: RTTI (TESShout)
struct TESShout {
    void** vtable;        // +0x00
    char pad08[0x18];
    void** fullNameVtbl;  // +0x20
    void* component28;    // +0x28
    void** menuVtbl;      // +0x30
    char pad38[8];
    void** component40;   // +0x40
    char pad48[8];
    void** component50;   // +0x50
};

// Destroys the shout and frees its storage when the deleting flag is set.
// src: RTTI (TESShout scalar deleting destructor)
void* TESShout_scalar_deleting_dtor(TESShout* self, unsigned int flags)
{
    self->vtable = reinterpret_cast<void**>(TESShout_vftable);
    self->fullNameVtbl = reinterpret_cast<void**>(TESShout_vftable_2);
    self->menuVtbl = reinterpret_cast<void**>(TESShout_vftable_3);
    self->component50 = reinterpret_cast<void**>(BaseFormComponent_vftable);
    self->component40 = reinterpret_cast<void**>(BaseFormComponent_vftable);

    BGSMenuDisplayObject_dtor(&self->menuVtbl);
    BSFixedStringCS_dtor(&self->component28);
    self->fullNameVtbl = reinterpret_cast<void**>(BaseFormComponent_vftable);

    TESForm_dtor(self);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_TESShout_scalar_deleting_dtor

// @f4 0x1405596f0
namespace ns_ConcreteFormFactory_TESShout_123_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

class TESForm;

// TESShout: a form class (0xB0 bytes).
class TESShout {
public:
    // TESShout::TESShout  // src: modding community (Buffout 4 PDB)
    TESForm* TESShout_ctor();
};

// ConcreteFormFactory<TESShout, 123>: makes the forms of type 123.
class TESShoutFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESShout.
TESForm* TESShoutFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0xB0, 0, false);  // sizeof(TESShout)
    if (memory) {
        return static_cast<TESShout*>(memory)->TESShout_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_Create

// @f4 0x140559740
namespace ns_ConcreteFormFactory_TESShout_123_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESShout;

const ENUM_FORM_ID kSHOU = static_cast<ENUM_FORM_ID>(0x7B);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESShout, kSHOU>*)
{
    return kSHOU;
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_GetFormID

// @f4 0x140559750
namespace ns_ConcreteFormFactory_TESShout_123_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESShout_123_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_GetFormName

// @f4 0x140559760
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESShout;

const OBJECT_CATEGORY_TYPE kTESShoutObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESShout, static_cast<ENUM_FORM_ID>(0x7B),
    static_cast<OBJECT_TYPE>(79), kTESShoutObjectCategory> TESShoutObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESShoutObjectFactory*)
{
    return kTESShoutObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectCategory

// @f4 0x140559770
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectName

// @f4 0x140559780
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESShout;

const OBJECT_TYPE kTESShoutObjectType = static_cast<OBJECT_TYPE>(79);
typedef ConcreteObjectFormFactory<
    TESShout, static_cast<ENUM_FORM_ID>(0x7B),
    kTESShoutObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESShoutObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESShoutObjectFactory*)
{
    return kTESShoutObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectType

// @f4 0x140559790
namespace ns_TESWordOfPower_GetTranslation {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BGSLocalizedString_QString(void*);

void TESWordOfPower_GetTranslation(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m30);
}
}   // namespace ns_TESWordOfPower_GetTranslation

// @f4 0x1405597a0
namespace ns_TESWordOfPower_GetTranslationLength {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

extern "C" uint32_t BGSLocalizedString_QLength(void*);

void TESWordOfPower_GetTranslationLength(Object* apArg1)
{
    BGSLocalizedString_QLength(&apArg1->m30);
}
}   // namespace ns_TESWordOfPower_GetTranslationLength

// @f4 0x1405597b0
namespace ns_TESForm_GetUnlocked {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    bool flag : 1;
};
bool TESForm_GetUnlocked(const Record* record)
{
    return record->flag;
}
}   // namespace ns_TESForm_GetUnlocked

// @f4 0x1405597c0
namespace ns_TESShout_Variation_IsValid {
// True when both pointers of the pair are set.

struct PointerPair
{
	bool TESShout_Variation_IsValid() const;

	void* first;   // 00
	void* second;  // 08
};

bool PointerPair::TESShout_Variation_IsValid() const
{
	return first && second;
}
}   // namespace ns_TESShout_Variation_IsValid

// @f4 0x1405597e0
namespace ns_TESShout_QSpell {
// src: reasoned - reads a 64-bit slot from records spaced three slots apart after fourteen leading slots.
unsigned __int64 GetStridedRecordValue(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) * 3 + 14];
}
}   // namespace ns_TESShout_QSpell
