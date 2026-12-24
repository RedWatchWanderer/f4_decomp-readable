// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdlib.h>

// @f4 0x14000f410
namespace ns_BGSProcedureHeadtrack_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureHeadtrack_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_3917b636_operator_call

// @f4 0x14000f460
namespace ns_BGSProcedureHeadtrack_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureHeadtrack_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_4b841932_operator_call

// @f4 0x14000f4b0
namespace ns_BGSProcedureHeadtrack_GetNumParamsExpected {
class BGSProcedureHeadtrack;

unsigned int BGSProcedureHeadtrack_GetNumParamsExpected(const BGSProcedureHeadtrack*)
{
    return 0x5u;
}
}   // namespace ns_BGSProcedureHeadtrack_GetNumParamsExpected

// @f4 0x14000f870
namespace ns_BGSProcedureHeadtrack_InitSDM {
class BGSProcedureHeadtrack; // src: RTTI
class IProcedure;            // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>    ProcedureHeadtrackCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;
extern "C" uint64_t      autoRegBGSProcedureHeadtrack;
extern "C" uint32_t      S14_BGSProcedureHeadtrack;
extern "C" void          atexit_BGSProcedureHeadtrack_InitSDM_autoRegBGSProcedureHeadtrack();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureHeadtrackFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes.Assign( "Headtrack" );

    if ( ( S14_BGSProcedureHeadtrack & 1 ) == 0 )
    {
        S14_BGSProcedureHeadtrack |= 1;
        void* self = new ( &autoRegBGSProcedureHeadtrack )
            AutoRegisterFactory<ProcedureHeadtrackCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureHeadtrack ) AutoRegisterCreator<BGSProcedureHeadtrack, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureHeadtrack_InitSDM_autoRegBGSProcedureHeadtrack );
    }
}
}   // namespace ns_BGSProcedureHeadtrack_InitSDM

// @f4 0x14000f9a0
namespace ns_BGSProcedureHeadtrackExecState_ctor {
extern char BGSProcedureHeadtrackExecState_vftable;
void* BGSProcedureHeadtrackExecState_ctor(void* self) {
    void** p = (void**)self;
    *p++ = &BGSProcedureHeadtrackExecState_vftable;
    *(float*)p = -3.402823466e38f;
    *((char*)p + 4) = 0;
    return self;
}
}   // namespace ns_BGSProcedureHeadtrackExecState_ctor

// @f4 0x14000f9c0
namespace ns_BGSProcedureHeadtrackExecState_dtor {
// Object whose vtable is installed here (src: RTTI IProcedureTreeExecState).
struct IProcedureTreeExecState {
    const void* const* vtable;
};

// vtable of IProcedureTreeExecState (src: RTTI .?AVIProcedureTreeExecState@@)
extern const void* const IProcedureTreeExecState_vftable[];

// src: RTTI (constructor of IProcedureTreeExecState with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIProcedureTreeExecState(IProcedureTreeExecState* object)
{
    object->vtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureHeadtrackExecState_dtor

// @f4 0x14000f9e0
namespace ns_BGSProcedureHeadtrackExecState_RecycleChildren {
// BGSProcedureHeadtrackExecState vtable slot 2 (RTTI): an empty handler that does nothing and returns.
void BGSProcedureHeadtrackExecState_RecycleChildren()
{
}
}   // namespace ns_BGSProcedureHeadtrackExecState_RecycleChildren

// @f4 0x14000f9f0
namespace ns_BGSProcedureHeadtrackExecState_CleanUp {
extern "C" void AIProcess_ClearProcedureHeadTrackTarget(void*, void*, uint32_t);
struct T_f9f0 {
    char pad[0x2d0];
    uint32_t flags;
    char pad2[0x2c];
    void* p300;
};
void BGSProcedureHeadtrackExecState_CleanUp(int a1, T_f9f0** a2)
{
    T_f9f0* t = *a2;
    if (t->p300) {
        AIProcess_ClearProcedureHeadTrackTarget(t->p300, t, 0);
        t->flags &= 0xffbfffffu;
    }
}
}   // namespace ns_BGSProcedureHeadtrackExecState_CleanUp

// @f4 0x14000fa30
namespace ns_BGSProcedureHeadtrackExecState_SaveGame {
extern "C" void AITimeStamp_SaveGame(void*);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

struct Src_fa30 { char pad[0xc]; uint8_t val; };
struct Arr_fa30 { char pad[8]; uint8_t* data; uint32_t cap; uint32_t pos; };

void BGSProcedureHeadtrackExecState_SaveGame(Src_fa30* src, Arr_fa30* arr)
{
    AITimeStamp_SaveGame((char*)src + 8);
    uint8_t v = src->val;
    uint32_t n = arr->pos + 1;
    if (n > arr->cap)
        BGSSaveGameBuffer_ExpandBuffer(arr, n);
    arr->data[arr->pos] = v;
    arr->pos = n;
}
}   // namespace ns_BGSProcedureHeadtrackExecState_SaveGame

// @f4 0x14000fa90
namespace ns_BGSProcedureHeadtrackExecState_LoadGame {
extern "C" void AITimeStamp_LoadGame(void*);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

struct Src_fa90 { char pad[0xc]; uint8_t val; };

void BGSProcedureHeadtrackExecState_LoadGame(Src_fa90* src, void* arr)
{
    AITimeStamp_LoadGame((char*)src + 8);
    BGSLoadGameBuffer_LoadDataEndian(arr, (char*)src + 0xc, 1, 1);
}
}   // namespace ns_BGSProcedureHeadtrackExecState_LoadGame

// @f4 0x14000fad0
namespace ns_BGSProcedureHeadtrackExecState_InitLoadGame {
// Does nothing (an empty override or callback).
void BGSProcedureHeadtrackExecState_InitLoadGame()
{
}
}   // namespace ns_BGSProcedureHeadtrackExecState_InitLoadGame

// @f4 0x14000fae0
namespace ns_BGSProcedureHeadtrack_lambda_f0ccfaf5_ctor {
void* BGSProcedureHeadtrack_lambda_f0ccfaf5_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BGSProcedureHeadtrack_lambda_f0ccfaf5_ctor

// @f4 0x14000faf0
namespace ns_BGSProcedureHeadtrack_lambda_f0ccfaf5_operator_call {
extern "C" void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void*);
uint32_t BGSProcedureHeadtrack_lambda_f0ccfaf5_operator_call(void** p)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*p);
    return 1;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_f0ccfaf5_operator_call

// @f4 0x14000fb20
namespace ns_BGSProcedureHeadtrack_lambda_e688dbfb_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);
uint32_t BGSProcedureHeadtrack_lambda_e688dbfb_operator_call(void** p)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*p);
    return 1;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_e688dbfb_operator_call

// @f4 0x14000fb40
namespace ns_UnitTestBGSProcedureHeadtrack {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureHeadtrack

// @f4 0x14000fc00
namespace ns_BGSProcedureHeadtrack_lambda_1d99b1bc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureHeadtrack_lambda_1d99b1bc_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_1d99b1bc_operator_call

// @f4 0x14000fc80
namespace ns_BGSProcedureHeadtrack_lambda_b8d25e57_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureHeadtrack_lambda_b8d25e57_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_b8d25e57_operator_call

// @f4 0x14000fd30
namespace ns_BGSProcedureHeadtrack_lambda_7f2560cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSProcedureHeadtrack_lambda_7f2560cd_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_7f2560cd_operator_call

// @f4 0x14000fd50
namespace ns_BGSProcedureHeadtrack_lambda_7f2560cd_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureHeadtrack_lambda_7f2560cd_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_7f2560cd_helper_func_cdecl

// @f4 0x14000fda0
namespace ns_BGSProcedureHeadtrack_lambda_de05d200_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureHeadtrack_lambda_de05d200_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_de05d200_operator_call

// @f4 0x14000fdf0
namespace ns_BGSProcedureHeadtrack_lambda_de05d200_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureHeadtrack_lambda_de05d200_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_de05d200_helper_func_cdecl

// @f4 0x14000fe70
namespace ns_BGSProcedureHeadtrack_lambda_dc5ef6a7_operator_call {
// A form visitor: adds each visited form whose form type is the wanted one to a list. Always asks to continue.

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

class TESForm  // src: RTTI; a private stand-in until include/ has the type
{
public:
    unsigned char unknown000[0x1A];
    uint8_t formType;  // src: modding community (TESForm::formType at +0x1A)
};

class FormList;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormList* list, TESForm* const& form);  // appends a form

class FormTypeCollector
{
public:
    uint32_t BGSProcedureHeadtrack_lambda_dc5ef6a7_operator_call(TESForm* const& form);

    const uint8_t* wantedType;
    FormList** list;
};

uint32_t FormTypeCollector::BGSProcedureHeadtrack_lambda_dc5ef6a7_operator_call(TESForm* const& form)
{
    if (form->formType == *wantedType)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*list, form);
    return 1;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_dc5ef6a7_operator_call

// @f4 0x14000feb0
namespace ns_BGSProcedureHeadtrack_lambda_813de76c_operator_call {
struct Node
{
    Node* next;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Node* node);

int BGSProcedureHeadtrack_lambda_813de76c_operator_call(Node* node)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(node->next->next);
    return 1;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_813de76c_operator_call

// @f4 0x14000fef0
namespace ns_BGSProcedureHeadtrack_lambda_38ec6f9a_operator_call {
struct Form {
    char pad00[0x1a];
    uint8_t formType;  // 1A
};
// Handle a form of the wanted type.
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target, Form* const* form);

// Visitor functor: pass every form of the wanted type to the target; always continue.
struct LocalVisitor {
    const uint8_t* formType;  // 00
    void** const* target;     // 08

    uint32_t BGSProcedureHeadtrack_lambda_38ec6f9a_operator_call(Form* const* form);
};

uint32_t LocalVisitor::BGSProcedureHeadtrack_lambda_38ec6f9a_operator_call(Form* const* form)
{
    if ((*form)->formType == *formType)
    {
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**target, form);
    }
    return 1;
}
}   // namespace ns_BGSProcedureHeadtrack_lambda_38ec6f9a_operator_call

// @f4 0x14000ff60
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructItems_EquippedItem {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor(this, other); }
};
class EquippedItemData {
public:
    virtual ~EquippedItemData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedItemData> data;
};
class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x14000ff60
void BSTArray<EquippedItem,BSScrapArrayAllocator>::ConstructItems<const EquippedItem&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedItem& aP0)
{
    EquippedItem* next = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedItem(aP0);
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructItems_EquippedItem

// @f4 0x14000ffe0
namespace ns_BSTArray_ConstructItems_EquippedWeapon {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor(this, other); }
};
class EquippedWeaponData {
public:
    virtual ~EquippedWeaponData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedWeapon {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedWeaponData> data;
};
class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x14000ffe0
void BSTArray<EquippedWeapon,BSScrapArrayAllocator>::ConstructItems<const EquippedWeapon&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedWeapon& aP0)
{
    EquippedWeapon* next = static_cast<EquippedWeapon*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedWeapon(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_EquippedWeapon

// @f4 0x140010060
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack

// @f4 0x1400100d0
namespace ns_BGSProcedureBase_GetParam_BGSPackageDataBool_bool {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void*, uint32_t, void*);

struct Inner_100d0 { char pad[0x10]; void* f10; };
struct Holder_100d0 { Inner_100d0* p; };
struct Flags_100d0 { uint8_t b0 : 1; uint8_t b1 : 1; uint8_t rest : 6; };

bool BGSProcedureBase_GetParam_BGSPackageDataBool_bool(void* a1, Holder_100d0* a2, uint32_t count, bool def)
{
    void* p10 = a2->p->f10;
    void* r = BGSProcedureBase_ParameterArray_GetParam_2((char*)a1 + 8, count, p10);
    if (r)
        return ((Flags_100d0*)((char*)r + 8))->b1;
    return def;
}
}   // namespace ns_BGSProcedureBase_GetParam_BGSPackageDataBool_bool

// @f4 0x140010110
namespace ns_BGSProcedureBase_GetParam_BGSPackageDataFloat_float {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void*, int, void*);

struct LocalA { char pad[8]; char field8; };
struct LocalB { char pad[0x10]; void* field10; };
struct LocalC { char pad[0x10]; float field10; };

inline void* getField10(LocalB* b)
{
    return b->field10;
}

float BGSProcedureBase_GetParam_BGSPackageDataFloat_float(LocalA* a1, LocalB** a2, int a3, float f4)
{
    void* p = BGSProcedureBase_ParameterArray_GetParam_2(&a1->field8, a3, getField10(*a2));
    return p ? ((LocalC*)p)->field10 : f4;
}
}   // namespace ns_BGSProcedureBase_GetParam_BGSPackageDataFloat_float

// @f4 0x140010160
namespace ns_BSTScatterTableBase_KillTable_IProcedure {
extern "C" void BSFixedString_dtor(void*);

struct Item { char pad0[8]; void* f8; void* f10; };
struct Self {
    char pad0[4];
    int f4;
    int f8;
    int fc;
    char pad10[0x1804];
    Item* f1818;
};

void BSTScatterTableBase_KillTable_IProcedure(Self* self, void (*cb)(Item*, void*), bool clear)
{
    Item* p = self->f1818;
    if (p) {
        int n = self->f4;
        while (n--) {
            if (p->f10) {
                cb(p, &p->f8);
                p->f10 = 0;
                BSFixedString_dtor(p);
            }
            p = (Item*)((char*)p + 0x18);
        }
        if (clear) {
            self->f4 = 0;
            self->f1818 = 0;
        }
    } else {
        self->f4 = 0;
    }
    int v = self->f4;
    self->f8 = v;
    self->fc = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_IProcedure

// @f4 0x140010200
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry10200
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry10200* m_next;     // 10

	ScatterEntry10200(const BSFixedString& a_key, void* const& a_value, ScatterEntry10200* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_IProcedure(ScatterEntry10200* a_entry, ScatterEntry10200* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable10200
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry10200* m_eolPtr;   // 10

	ScatterEntry10200* BSTScatterTableKernel_GetNewEntry_IProcedure(ScatterEntry10200* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry10200* Find(ScatterEntry10200* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry10200* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(ScatterEntry10200* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable10200::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(ScatterEntry10200* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry10200* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry10200(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry10200* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry10200* freeEntry = BSTScatterTableKernel_GetNewEntry_IProcedure(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry10200* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_IProcedure(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry10200* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry10200), entry, sizeof(ScatterEntry10200));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_IProcedure(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack

// @f4 0x140010370
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack {
struct MapEntry;

// Hash map whose entry block sits at 0x1818.
struct LargeHashMap
{
    uint8_t headerData[0x1818];
    MapEntry* entries;  // 0x1818
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(LargeHashMap* map, MapEntry* entries, uint32_t hash, const uint64_t* key, void* value, void* extra);
void BSTScatterTableBase_Rehash_IProcedure(LargeHashMap* map);

// Hashes a 64-bit key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// Inserts key, growing the map until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(LargeHashMap* map, const uint64_t* key, void* value, void* extra)
{
    uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(map, map->entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash_IProcedure(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack

// @f4 0x140010530
namespace ns_AutoRegisterCreator_ctor_BGSProcedureHeadtrack {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>,
// BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureHeadtrack;
// vtable of AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSProcedureHeadtrack;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its name with the procedure factory
// manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHeadtrack(const void** creator, const BSFixedString& name)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureHeadtrack;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, name, &self);
    *creator = &AutoRegisterCreator_vftable_BGSProcedureHeadtrack;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureHeadtrack

// @f4 0x140010580
namespace ns_AutoRegisterFactory_ctor_BGSProcedureHeadtrack {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedureHeadtrack;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureHeadtrack(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedureHeadtrack;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureHeadtrack

// @f4 0x140010600
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};

extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

template <class Base, const BGSProcedureParamInfo* ParamTypes>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
};

template BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_ctor

// @f4 0x140010660
namespace ns_BSTArray_ctor_BGSProcedureBase {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSProcedureBase(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSProcedureBase

// @f4 0x140010750
namespace ns_BSTScatterTableDefaultKVStorage_ctor_IProcedure {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint64_t unknown000;
};

void BSFixedString_ctor_2(Object* object, void* context, Source* source);

Object* BSTScatterTableDefaultKVStorage_ctor_IProcedure(Object* object, void* context, Source* source)
{
    BSFixedString_ctor_2(object, context, source);
    object->unknown008 = source->unknown000;
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_IProcedure

// @f4 0x140010780
namespace ns_BSTScatterTableEntry_ctor_IProcedure {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor_2(Object* object, uint64_t source);

Object* BSTScatterTableEntry_ctor_IProcedure(Object* object, uint64_t value, uint64_t source, uint64_t* result)
{
    BSFixedString_ctor_2(object, source);
    object->unknown008 = *result;
    object->unknown010 = value;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_ctor_IProcedure

// @f4 0x140010880
namespace ns_BGSProcedureBase_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *allocator);
extern void BSTArrayBase_ctor(BSTArrayBase *array);

struct ProcedureArrayStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;

  ProcedureArrayStorage() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&elements);
  }
};

struct ProcedureRuntimeState {
  ProcedureRuntimeState() : state(0), target(nullptr) {}
  uint32_t state;
  void *target;
};

class BGSProcedureBase {
public:
  BGSProcedureBase();
  virtual ~BGSProcedureBase();
  ProcedureArrayStorage storage;
  bool enabled;
  ProcedureRuntimeState runtime;
};

// src: RTTI
BGSProcedureBase::BGSProcedureBase() : enabled(false) {}
}   // namespace ns_BGSProcedureBase_ctor

// @f4 0x1400108d0
namespace ns_BGSProcedureHeadtrack_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureHeadtrack)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureHeadtrack : public BGSProcedureBase
{
public:
    BGSProcedureHeadtrack();
};

BGSProcedureHeadtrack::BGSProcedureHeadtrack()
{
}
}   // namespace ns_BGSProcedureHeadtrack_ctor

// @f4 0x140010920
namespace ns_EquippedItem_ctor_BGSProcedureHeadtrack {
struct RefCountedObject {
    void* vtable;
    long refCount;
};

struct CopyState {
    uint8_t base[0x10];
    uint64_t value;
    uint32_t flags;
    RefCountedObject* object;
};

extern "C" void BGSObjectInstance_ctor(CopyState* destination, const CopyState* source);

// src: target disassembly
CopyState* CopyStateAndRetain(CopyState* destination, const CopyState* source)
{
    BGSObjectInstance_ctor(destination, source);
    destination->value = source->value;
    destination->flags = source->flags;
    destination->object = source->object;

    RefCountedObject* object = source->object;
    if (object)
        _InterlockedIncrement(&object->refCount);

    destination->object = object;
    return destination;
}
}   // namespace ns_EquippedItem_ctor_BGSProcedureHeadtrack

// @f4 0x140010970
namespace ns_EquippedWeapon_ctor_BGSProcedureHeadtrack {
extern "C" void BGSObjectInstance_ctor(void*);

struct LocalS {
    char pad0[0x10];
    void* f10;
    int f18;
    char pad1c[4];
    void* f20;
};

LocalS* EquippedWeapon_ctor_BGSProcedureHeadtrack(LocalS* self, LocalS* src)
{
    BGSObjectInstance_ctor(self);
    self->f10 = src->f10;
    self->f18 = src->f18;
    self->f20 = src->f20;
    void* p = src->f20;
    if (p)
        _InterlockedIncrement((long*)((char*)p + 8));
    self->f20 = p;
    return self;
}
}   // namespace ns_EquippedWeapon_ctor_BGSProcedureHeadtrack

// @f4 0x140010a00
namespace ns_BGSProcedureBase_ParameterArray_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

struct LocalS { char pad[0x10]; char field10; char pad2[7]; char field18; };

LocalS* BGSProcedureBase_ParameterArray_ctor(LocalS* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->field10);
    self->field18 = 0;
    return self;
}
}   // namespace ns_BGSProcedureBase_ParameterArray_ctor

// @f4 0x140010ad0
namespace ns_BSTArray_dtor_BGSProcedureBase {
struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureBase();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor_BGSProcedureBase()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureBase

// @f4 0x140010b10
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSTArrayBase_IAllocatorFunctor_vftable[];
}

void BSTArrayBase_IAllocatorFunctor_Ctor(void* self)
{
    *(void**)self = BSTArrayBase_IAllocatorFunctor_vftable;
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_dtor

// @f4 0x140010b20
namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_dtor {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const IBSTCreator_IProcedure_vftable[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure(IBSTCreator_IProcedure* object)
{
    object->vtable = IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_dtor

// @f4 0x140010b30
namespace ns_BSTFactoryManager_dtor_IProcedure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_IProcedure(void*);

void BSTFactoryManager_dtor_IProcedure(Object* apArg1)
{
    BSTScatterTableBase_dtor_IProcedure(&apArg1->m8);
}
}   // namespace ns_BSTFactoryManager_dtor_IProcedure

// @f4 0x140010b40
namespace ns_BSTHashMap_dtor_IProcedure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_IProcedure(void*);

void BSTHashMap_dtor_IProcedure(Object* apArg1)
{
    BSTScatterTableBase_dtor_IProcedure(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_IProcedure

// @f4 0x140010b50
namespace ns_BSTHashMapBase_dtor_IProcedure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_IProcedure(void*);

void BSTHashMapBase_dtor_IProcedure(Object* apArg1)
{
    BSTScatterTableBase_dtor_IProcedure(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_IProcedure

// @f4 0x140010b60
namespace ns_BSTScatterTable_dtor_IProcedure {
extern "C" void BSTScatterTableBase_dtor_IProcedure(void* self);
// src: PC_PDB_2019 0x140010b60
void BSTScatterTable_dtor_IProcedure(void* self) { BSTScatterTableBase_dtor_IProcedure(self); }
}   // namespace ns_BSTScatterTable_dtor_IProcedure

// @f4 0x140010b70
namespace ns_BSTScatterTableBase_dtor_IProcedure {
// BSTScatterTableBase_dtor_IProcedure: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table and lets go of the block: each entry in use (its key and value) goes to BSTScatterTableKernel_NoOpFunctor_IProcedure, is marked free and has
// its key destroyed. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void Clear(EntryCallback callback, bool release);
    void BSTScatterTableBase_dtor_IProcedure();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x1808];
    Entry* entries;
};

inline void ScatterTable::Clear(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}

void BSTScatterTableKernel_NoOpFunctor_IProcedure(BSFixedString* key, void** value);   // releases one entry

void ScatterTable::BSTScatterTableBase_dtor_IProcedure()
{
    Clear(BSTScatterTableKernel_NoOpFunctor_IProcedure, true);
}
}   // namespace ns_BSTScatterTableBase_dtor_IProcedure

// @f4 0x140010d90
namespace ns_EquippedItem_dtor {
// Objects with an atomic reference count keep their dispatch table at offset 0
// and the count itself at offset 8.
struct RefCountVtableA {
    void* reserved;
    void (*release)(void* object);
};

struct RefCountedA {
    RefCountVtableA* vtable;
    volatile long refCount;
};

struct RefCountVtableB {
    void (*release)(void* object, int mode);
};

struct RefCountedB {
    RefCountVtableB* vtable;
    volatile long refCount;
};

// The owning object keeps two independently reference counted members.
class Owner {
public:
    void* field0;
    RefCountedB* field8;
    void* field10;
    void* field18;
    RefCountedA* field20;

    void EquippedItem_dtor();
};

extern "C" long _InterlockedDecrement(volatile long* value);

void Owner::EquippedItem_dtor() {
    RefCountedA* first = field20;
    if (first) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (!remaining)
            first->vtable->release(first);
    }

    RefCountedB* second = field8;
    if (second) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (!remaining)
            second->vtable->release(second, 1);
    }
}
}   // namespace ns_EquippedItem_dtor

// @f4 0x140010e20
namespace ns_BGSProcedureBase_ParameterArray_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSProcedureBase_ParameterArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BGSProcedureBase_ParameterArray_dtor

// @f4 0x140010eb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureHeadtrack {
class IProcedure;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<IProcedure>* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureHeadtrack(IBSTCreator<IProcedure>* creator, unsigned int flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureHeadtrack

// @f4 0x140010f00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureHeadtrack {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureHeadtrack

// @f4 0x140010f50
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataBool {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataBool(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataBool

// @f4 0x140010fa0
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataFloat {
class IPackageDataTypeCheck
{
public:
    virtual ~IPackageDataTypeCheck() {}
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataFloat(IPackageDataTypeCheck* typeCheck, unsigned int flags)
{
    typeCheck->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, typeCheck, false);
    }
    return typeCheck;
}
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataFloat

// @f4 0x140010ff0
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_scalar_deleting_dtor

// @f4 0x140011040
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureHeadtrackParamTypes {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureHeadtrackParamTypes(void* object, uint32_t flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureHeadtrackParamTypes

// @f4 0x1400110a0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureHeadtrackExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureHeadtrackExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureHeadtrackExecState

// @f4 0x1400110f0
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_scalar_deleting_dtor

// @f4 0x140011140
namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_scalar_deleting_dtor {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureHeadtrack_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_scalar_deleting_dtor

// @f4 0x140011190
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IProcedure {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_IProcedure(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IProcedure

// @f4 0x1400111f0
namespace ns_BSResource_Entry_scalar_deleting_dtor_LipSynchAnim {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_Entry_scalar_deleting_dtor_LipSynchAnim(void* object, uint32_t flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_LipSynchAnim

// @f4 0x140011250
namespace ns_IBSTCreator_IProcedure_scalar_deleting_dtor {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<IProcedure> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IProcedure>* IBSTCreator_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_IProcedure_scalar_deleting_dtor

// @f4 0x1400112a0
namespace ns_BGSProcedureBase_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureBase_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSProcedureBase_scalar_deleting_dtor

// @f4 0x140011300
namespace ns_BGSProcedureHeadtrack_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureHeadtrack, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHeadtrack
{
public:
	virtual ~BGSProcedureHeadtrack() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureHeadtrack_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureHeadtrack::BGSProcedureHeadtrack_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureHeadtrack::~BGSProcedureHeadtrack();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureHeadtrack_scalar_deleting_dtor

// @f4 0x140011360
namespace ns_BGSProcedureHeadtrackExecState_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSProcedureHeadtrackExecState_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSProcedureHeadtrackExecState_scalar_deleting_dtor

// @f4 0x1400113b0
namespace ns_BSTArrayBase_IAllocatorFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayBase_IAllocatorFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayBase_IAllocatorFunctor_scalar_deleting_dtor

// @f4 0x140011400
namespace ns_IPackageDataTypeCheck_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IPackageDataTypeCheck_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IPackageDataTypeCheck_scalar_deleting_dtor

// @f4 0x140011450
namespace ns_IProcedure_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IProcedure_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IProcedure_scalar_deleting_dtor

// @f4 0x1400114a0
namespace ns_IProcedureTreeExecState_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IProcedureTreeExecState_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IProcedureTreeExecState_scalar_deleting_dtor

// @f4 0x140011500
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Add {
class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
    public:
        virtual ~IAllocatorFunctor() throw() {}
    };
    uint32_t AddUninitialized(IAllocatorFunctor&, uint32_t, uint32_t) throw();
    uint32_t size;
};

class BSScrapArrayAllocator {};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

struct Item {
    void* p0;
    void* p1;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad;
    void* p20;
};

struct Outer {
    void* f0;
    Item* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

void BGSObjectInstance_ctor(Item*, Item*) throw();

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Outer* self, Item* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 0x28);
    functor.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xffffffff) {
        Item* dst = self->data + idx;
        if (dst) {
            BGSObjectInstance_ctor(dst, src);
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            void* p = src->p20;
            dst->p20 = p;
            p = src->p20;
            if (p)
                _InterlockedIncrement((long*)((char*)p + 8));
            dst->p20 = p;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Add

// @f4 0x1400115b0
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add {
class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
    public:
        virtual ~IAllocatorFunctor() throw() {}
    };
    uint32_t AddUninitialized(IAllocatorFunctor&, uint32_t, uint32_t) throw();
    uint32_t size;
};

class BSScrapArrayAllocator {};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

struct Item {
    void* p0;
    void* p1;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad;
    void* p20;
};

struct Outer {
    void* f0;
    Item* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

void BGSObjectInstance_ctor(Item*, Item*) throw();

uint32_t BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Outer* self, Item* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 0x28);
    functor.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xffffffff) {
        Item* dst = self->data + idx;
        if (dst) {
            BGSObjectInstance_ctor(dst, src);
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            void* p = src->p20;
            dst->p20 = p;
            p = src->p20;
            if (p)
                _InterlockedIncrement((long*)((char*)p + 8));
            dst->p20 = p;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add

// @f4 0x140011660
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_AddUninitialized {
struct EquippedItem;  // EquippedItem
class ScrapHeap;

// BSTArray<EquippedItem, BSScrapArrayAllocator>
struct EquippedItemArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedItemArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedItem) */);
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1400116a0
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_AddUninitialized {
struct EquippedWeapon;  // EquippedWeapon
class ScrapHeap;

// BSTArray<EquippedWeapon, BSScrapArrayAllocator>
struct EquippedWeaponArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedWeaponArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedWeapon) */);
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1400116e0
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Allocate {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Allocate()
{
    BSScrapArrayAllocator_Allocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Allocate

// @f4 0x1400116f0
namespace ns_StaticAllocator_Allocate {
// Hands the object pointer straight back.
void* StaticAllocator_Allocate(void* object)
{
    return object;
}
}   // namespace ns_StaticAllocator_Allocate

// @f4 0x140011700
namespace ns_BSGetCurrentThreadID {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x140011700
unsigned int BSGetCurrentThreadID()
{
    return GetCurrentThreadId();
}
}   // namespace ns_BSGetCurrentThreadID

// @f4 0x140011710
namespace ns_BSmemcpy {
extern void (*imp_memcpy_s)(void);

void BSmemcpy(void)
{
    imp_memcpy_s();
    return;
}
}   // namespace ns_BSmemcpy

// @f4 0x140011720
namespace ns_BGSProcedureBase_CanHaveFlagOverrides {
// BGSProcedureBase vtable slot 33 (RTTI): always answers true.
bool BGSProcedureBase_CanHaveFlagOverrides()
{
    return true;
}
}   // namespace ns_BGSProcedureBase_CanHaveFlagOverrides

// @f4 0x140011730
namespace ns_BGSProcedureBase_CheckGuardWarnTargets {
// src: RTTI (BGSProcedureBase, virtual slot 15)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool CheckGuardWarnTargets();
};

// Base procedures answer false; procedure types that support this override it.
bool BGSProcedureBase::CheckGuardWarnTargets()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_CheckGuardWarnTargets

// @f4 0x140011740
namespace ns_IProcedureTreeExecState_CleanUp {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_CleanUp()
{
}
}   // namespace ns_IProcedureTreeExecState_CleanUp

// @f4 0x140011750
namespace ns_BSTArray_Clear_BGSProcedureBase {
struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureBase_ParameterArray_ParameterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSProcedureBase

// @f4 0x140011780
namespace ns_IProcedure_Compare {
// Always true (a trivial override).
bool IProcedure_Compare()
{
    return true;
}
}   // namespace ns_IProcedure_Compare

// @f4 0x140011790
namespace ns_BSTScatterTableKernel_ConstructEntry_IProcedure {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

void BSTScatterTableKernel_ConstructEntry_IProcedure(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_2(object, context);
    void* stored = *source;
    object->unknown010 = value;
    object->unknown008 = stored;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_IProcedure

// @f4 0x1400117e0
namespace ns_IProcedure_Copy {
// Does nothing (an empty override or callback).
void IProcedure_Copy()
{
}
}   // namespace ns_IProcedure_Copy

// @f4 0x1400117f0
namespace ns_BSTCreateFactoryManager_BSFixedString_IProcedure_256_Create {
class BSFixedString;
class FactoryManager;

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};

FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
FactoryCreator* BSTFactoryManager_GetFactory_IProcedure(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_IProcedure(BSTSingletonImplicit_QInstance_IProcedure(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_IProcedure_256_Create

// @f4 0x140011830
namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Create {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage) throw();
void BSTArrayBase_ctor(uint32_t* count) throw();

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t flags;
    bool active;

    __forceinline ConditionArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
        active = false;
    }
};

struct ProcedureVTable;
extern ProcedureVTable BGSProcedureBase_vftable;
extern ProcedureVTable BGSProcedureHeadtrack_vftable;

struct BGSProcedureBase
{
    ProcedureVTable* vtable;
    ConditionArray conditions;

    __forceinline BGSProcedureBase() throw() : vtable(&BGSProcedureBase_vftable) {}
};

struct BGSProcedureHeadtrack : BGSProcedureBase
{
    struct Target
    {
        uint32_t id;
        void* object;

        __forceinline Target() : id(0), object(0) {}
    };

    Target target;

    __forceinline BGSProcedureHeadtrack() throw() { vtable = &BGSProcedureHeadtrack_vftable; }
};

BGSProcedureHeadtrack* BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Create(void*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSProcedureHeadtrack), 0, false);
    return storage ? new (storage) BGSProcedureHeadtrack : 0;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Create

// @f4 0x1400118d0
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Deallocate {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Deallocate()
{
    BSScrapArrayAllocator_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Deallocate

// @f4 0x1400118e0
namespace ns_StaticAllocator_Deallocate_IBSTCreator {
// Empty function: does nothing and returns.
void StaticAllocator_Deallocate_IBSTCreator()
{
}
}   // namespace ns_StaticAllocator_Deallocate_IBSTCreator

// @f4 0x1400118f0
namespace ns_NiRefObject_DecRefCount {
struct RefObj {
    void** vtbl;
    long ref;
};

long NiRefObject_DecRefCount(RefObj* self)
{
    long old = _InterlockedExchangeAdd(&self->ref, -1);
    long r = old - 1;
    if (r == 0) {
        typedef void (*Fn)(RefObj*);
        ((Fn)self->vtbl[1])(self);
    }
    return r;
}
}   // namespace ns_NiRefObject_DecRefCount

// @f4 0x140011910
namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Destroy {
class BGSProcedureHeadtrack;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHeadtrack* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Destroy

// @f4 0x140011930
namespace ns_BSResource_REntryCache_Destroy_LipSynchAnim {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_LipSynchAnim(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_LipSynchAnim

// @f4 0x1400119a0
namespace ns_BGSProcedureBase_GetAllowPreferredSpeed {
class BGSProcedureBase {
public:
    virtual bool GetAllowPreferredSpeed() const;
};

bool BGSProcedureBase::GetAllowPreferredSpeed() const
{
    return true;
}
}   // namespace ns_BGSProcedureBase_GetAllowPreferredSpeed

// @f4 0x140011a20
namespace ns_BSTHashMapBase_GetAt_IProcedure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_IProcedure(void*);

void BSTHashMapBase_GetAt_IProcedure(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_IProcedure(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_IProcedure

// @f4 0x140011a30
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2 {
struct HashEntry {
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_0;
    uint32_t bucketCount;
    uint64_t field_8;
    HashEntry* end;
};

// Walks the bucket chain selected by the hash and returns the entry whose key matches.
HashEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(HashTable* table, HashEntry* buckets, uint32_t hash, uint64_t* key)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            HashEntry* node = entry;
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2

// @f4 0x140011a90
namespace ns_BSTScatterTableBase_GetAtImpl_IProcedure {
struct EntryValue;
struct Bucket
{
    uint64_t key;
    EntryValue* value;
    Bucket* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct InlineHashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    Bucket inlineBuckets[256];
    Bucket* buckets;

    bool BSTScatterTableBase_GetAtImpl_IProcedure(const uint64_t& key, EntryValue*& output) const;
};

bool InlineHashTable::BSTScatterTableBase_GetAtImpl_IProcedure(const uint64_t& key, EntryValue*& output) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    Bucket* storage = buckets;
    Bucket* result = 0;
    if (storage)
    {
        const size_t index = static_cast<size_t>(capacity - 1) & hash;
        Bucket* entry = storage + index;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != endOfChain);
        }
    }
    const bool found = result != 0;
    if (found)
        output = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IProcedure

// @f4 0x140011b30
namespace ns_BGSProcedureBase_GetCanSucceed {
// src: RTTI (BGSProcedureBase, virtual slot 21)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool GetCanSucceed();
};

// Base procedures answer true; procedure types that differ override it.
bool BGSProcedureBase::GetCanSucceed()
{
    return true;
}
}   // namespace ns_BGSProcedureBase_GetCanSucceed

// @f4 0x140011b40
namespace ns_BGSProcedureBase_GetCombatProcedure {
// Always false (a trivial override).
bool BGSProcedureBase_GetCombatProcedure()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetCombatProcedure

// @f4 0x140011b50
namespace ns_BGSProcedureBase_GetContinueWhenDone {
// BGSProcedureBase vtable slot 23 (RTTI): always answers false.
bool BGSProcedureBase_GetContinueWhenDone()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetContinueWhenDone

// @f4 0x140011b60
namespace ns_Actor_GetCurrentAIProcess {
// Object with a pointer member at offset 0x300.
struct Owner {
    uint8_t unk000[0x300];
    void* unk300;

    void* Actor_GetCurrentAIProcess();
};

// Returns the pointer stored at offset 0x300.
void* Owner::Actor_GetCurrentAIProcess()
{
    return unk300;
}
}   // namespace ns_Actor_GetCurrentAIProcess

// @f4 0x140011b70
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataBool {
// Shared type-check object for bool package data.
extern uint8_t kPackageDataBoolTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataBool,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckBool {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataBool();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckBool::BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataBool()
{
    return kPackageDataBoolTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataBool

// @f4 0x140011b80
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataFloat {
// Shared type-check object for float package data.
extern uint8_t kPackageDataFloatTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataFloat,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckFloat {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataFloat();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckFloat::BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataFloat()
{
    return kPackageDataFloatTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataFloat

// @f4 0x140011b90
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetDefaultTypeName {
// Shared type-check object for AI target reference package data.
extern uint8_t kPackageDataRef2TypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>, virtual function slot 2)
struct BGSPackageDataTypeCheckTargetRef {
    virtual void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetDefaultTypeName();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetRef::BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetDefaultTypeName()
{
    return kPackageDataRef2TypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetDefaultTypeName

// @f4 0x140011ba0
namespace ns_IProcedureTreeExecState_GetDialogueTopicSelection {
// IProcedureTreeExecState vtable slot 3 (RTTI): returns no object.
void* IProcedureTreeExecState_GetDialogueTopicSelection()
{
    return 0;
}
}   // namespace ns_IProcedureTreeExecState_GetDialogueTopicSelection

// @f4 0x140011bb0
namespace ns_BGSProcedureBase_GetEscortTargets {
// src: RTTI (BGSProcedureBase, virtual slot 14)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    uint32_t GetEscortTargets();
};

// Base procedures report zero here; procedure types with a value override it.
uint32_t BGSProcedureBase::GetEscortTargets()
{
    return 0;
}
}   // namespace ns_BGSProcedureBase_GetEscortTargets

// @f4 0x140011bc0
namespace ns_BSTFactoryManager_GetFactory_IProcedure {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x1800];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& key)
{
    void* value = 0;
    Entry* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_IProcedure

// @f4 0x140011c50
namespace ns_BGSProcedureBase_GetFlagOverrides {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BGSProcedureBase_GetFlagOverrides(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BGSProcedureBase_GetFlagOverrides

// @f4 0x140011c60
namespace ns_BGSProcedureBase_GetFollowTarget {
// Returns an invalid reference handle: this procedure has no target.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;           // the invalid handle value

// A reference handle (after CommonLibF4 BSPointerHandle.h); a default handle is the invalid one.
class ObjectRefHandle
{
public:
    ObjectRefHandle() : _handle(BSUntypedPointerHandle_21_5_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// src: RTTI (BGSProcedureBase)
class BGSProcedureBase
{
public:
    ObjectRefHandle GetFollowTarget() const;
};

ObjectRefHandle BGSProcedureBase::GetFollowTarget() const
{
    return ObjectRefHandle();
}
}   // namespace ns_BGSProcedureBase_GetFollowTarget

// @f4 0x140011c70
namespace ns_IProcedureTreeExecState_GetHoldPositionLocation {
// IProcedureTreeExecState vtable slot 4 (RTTI): returns no object.
void* IProcedureTreeExecState_GetHoldPositionLocation()
{
    return 0;
}
}   // namespace ns_IProcedureTreeExecState_GetHoldPositionLocation

// @f4 0x140011c80
namespace ns_BGSProcedureBase_GetMentalOnly {
// src: RTTI (BGSProcedureBase, virtual slot 32)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool GetMentalOnly();
};

// Base procedures answer false; procedure types that support this override it.
bool BGSProcedureBase::GetMentalOnly()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetMentalOnly

// @f4 0x140011c90
namespace ns_BGSProcedureHeadtrack_GetMentalOnly {
// Always true (a trivial override).
bool BGSProcedureHeadtrack_GetMentalOnly()
{
    return true;
}
}   // namespace ns_BGSProcedureHeadtrack_GetMentalOnly

// @f4 0x140011ca0
namespace ns_BSTScatterTableKernel_GetNewEntry_IProcedure {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_IProcedure(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_IProcedure(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_IProcedure

// @f4 0x140011d00
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureHeadtrackParamTypes {
struct Record24 {
    uint8_t first;
    char pad[23];
};

extern Record24 kProcedureHeadtrackParamTypes_0_bRequired[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureHeadtrackParamTypes(uint32_t unused, uint32_t index) {
    return kProcedureHeadtrackParamTypes_0_bRequired[index].first;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureHeadtrackParamTypes

// @f4 0x140011d20
namespace ns_BGSProcedureBase_GetSandbox {
// Always false (a trivial override).
bool BGSProcedureBase_GetSandbox()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetSandbox

// @f4 0x140011d30
namespace ns_BGSProcedureBase_GetSuccessCompletesPackage {
struct BGSProcedureBase_GetSuccessCompletesPackage_Object {
    uint8_t base[0x28];
    uint32_t flags;
};

// Returns the lowest flag bit of the object.
uint32_t BGSProcedureBase_GetSuccessCompletesPackage(BGSProcedureBase_GetSuccessCompletesPackage_Object* object)
{
    return object->flags & 1;
}
}   // namespace ns_BGSProcedureBase_GetSuccessCompletesPackage

// @f4 0x140011d40
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataBool {
// Shared type-check object for bool package data.
extern uint8_t kPackageDataBoolTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataBool,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckBool {
    virtual void* BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataBool();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckBool::BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataBool()
{
    return kPackageDataBoolTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataBool

// @f4 0x140011d50
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataFloat {
// Shared type-check object for float package data.
extern uint8_t kPackageDataFloatTypeName[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataFloat,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckFloat {
    virtual void* BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataFloat();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckFloat::BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataFloat()
{
    return kPackageDataFloatTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataFloat

// @f4 0x140011d60
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetTypeName {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern unsigned char IAITarget_QTypeS_str[];
extern uint32_t IAITarget_QTypeS_local_static_guard;
extern unsigned char atexit_IAITarget_QTypeS_str[];

void BSFixedString_ctor_char(unsigned char* object, const char* name);
int atexit_atonexit(void* destructor);

unsigned char* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetTypeName()
{
    uint32_t state = IAITarget_QTypeS_local_static_guard;
    if ((state & 1) == 0)
    {
        IAITarget_QTypeS_local_static_guard = state | 1;
        BSFixedString_ctor_char(IAITarget_QTypeS_str, "Target");
        atexit_atonexit(atexit_IAITarget_QTypeS_str);
    }
    return IAITarget_QTypeS_str;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetTypeName

// @f4 0x140011dc0
namespace ns_BGSProcedureBase_GetWarningToLeave {
class BGSProcedureBase;

bool BGSProcedureBase_GetWarningToLeave(const BGSProcedureBase*)
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetWarningToLeave

// @f4 0x140011dd0
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack {
struct Header {
    char pad[4];
    uint32_t count;
};

struct Entry {
    char data[24];
};

Entry* BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(Header* header, Entry* base, uint32_t mask) {
    uint32_t index = (header->count - 1) & mask;
    return &base[index];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack

// @f4 0x140011df0
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2 {
struct Header {
    char pad[4];
    uint32_t count;
};

struct Entry {
    char data[24];
};

Entry* BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(Header* header, Entry* base, uint32_t mask) {
    uint32_t index = (header->count - 1) & mask;
    return &base[index];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2

// @f4 0x140011e10
namespace ns_BSTScatterTableKernel_HashToIndex_IProcedure {
// Hash table with a power-of-two bucket count.
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;

    uint32_t BSTScatterTableKernel_HashToIndex_IProcedure(uint32_t hash);
};

// Maps a hash value to its bucket index (capacity is a power of two).
uint32_t HashTable::BSTScatterTableKernel_HashToIndex_IProcedure(uint32_t hash)
{
    return (capacity - 1) & hash;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_IProcedure

// @f4 0x140011e20
namespace ns_BGSProcedureBase_InitActorAnimPose {
// Does nothing (an empty override or callback).
void BGSProcedureBase_InitActorAnimPose()
{
}
}   // namespace ns_BGSProcedureBase_InitActorAnimPose

// @f4 0x140011e30
namespace ns_BGSProcedureBase_InitActorLocation {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void BGSProcedureBase_InitActorLocation(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace ns_BGSProcedureBase_InitActorLocation

// @f4 0x140011e40
namespace ns_BGSProcedureBase_InitExecState {
// src: RTTI (BGSProcedureBase, virtual slot 9)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    void InitExecState();
};

// Empty override: base procedures have nothing to do here.
void BGSProcedureBase::InitExecState()
{
}
}   // namespace ns_BGSProcedureBase_InitExecState

// @f4 0x140011e50
namespace ns_IProcedure_InitExecState {
// Does nothing (an empty override or callback).
void IProcedure_InitExecState()
{
}
}   // namespace ns_IProcedure_InitExecState

// @f4 0x140011e60
namespace ns_IProcedureTreeExecState_InitLoadGame {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_InitLoadGame()
{
}
}   // namespace ns_IProcedureTreeExecState_InitLoadGame

// @f4 0x140011e70
namespace ns_BSTScatterTableKernel_InitializeTable_IProcedure {
struct Link
{
    void* ptr;
    uint64_t pad[2];
};

class C
{
public:
    void BSTScatterTableKernel_InitializeTable_IProcedure(void* items);
    uint32_t flags;
    uint32_t count;
};

void C::BSTScatterTableKernel_InitializeTable_IProcedure(void* items)
{
    if (!items)
        return;
    int n = count;
    if (!n)
        return;
    Link* p = (Link*)((uint8_t*)items + 16);
    while (n--)
    {
        p->ptr = nullptr;
        ++p;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_IProcedure

// @f4 0x140011e90
namespace ns_BGSProcedureBase_IsForceGreet {
// Always false (a trivial override).
bool BGSProcedureBase_IsForceGreet()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_IsForceGreet

// @f4 0x140011ea0
namespace ns_IProcedure_Load {
// Does nothing (an empty override or callback).
void IProcedure_Load()
{
}
}   // namespace ns_IProcedure_Load

// @f4 0x140011eb0
namespace ns_IProcedureTreeExecState_LoadGame {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_LoadGame()
{
}
}   // namespace ns_IProcedureTreeExecState_LoadGame

// @f4 0x140011ec0
namespace ns_BSTScatterTableKernel_NoOpFunctor_IProcedure {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IProcedure()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_IProcedure

// @f4 0x140011ed0
namespace ns_BSResource_EntryQueue_Push_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_LipSynchAnim(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_LipSynchAnim

// @f4 0x140011fe0
namespace ns_BSTArrayHeapAllocator_QBuffer_BGSProcedureHeadtrack {
// Reads the primary link of the block.
void* BSTArrayHeapAllocator_QBuffer_BGSProcedureHeadtrack(void** block)
{
    return *block;
}
}   // namespace ns_BSTArrayHeapAllocator_QBuffer_BGSProcedureHeadtrack

// @f4 0x140011ff0
namespace ns_BGSPackageDataBasicTemplate_QData_IPackageData {
// BGSPackageDataBasicTemplate_QData_IPackageData: float getter at offset 0x10.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00; void* f08;
    float value;
};
float BGSPackageDataBasicTemplate_QData_IPackageData(Self* self) { return self->value; }
}   // namespace ns_BGSPackageDataBasicTemplate_QData_IPackageData

// @f4 0x140012000
namespace ns_BGSPackageDataBool_QData {
struct Flags
{
	char pad00[0x8];
	unsigned int uiFlags;
};

unsigned int BGSPackageDataBool_QData(const Flags* apThis)
{
	return static_cast<unsigned int>((static_cast<unsigned __int64>(apThis->uiFlags) >> 1) & 0x1);
}
}   // namespace ns_BGSPackageDataBool_QData

// @f4 0x140012010
namespace ns_BGSProcessContext_QExecState {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSProcessContext_QExecState(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BGSProcessContext_QExecState

// @f4 0x140012020
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureHeadtrackParamTypes {
extern "C" void* kProcedureHeadtrackParamTypes_2[];

class TableAccess
{
public:
    void* BGSProcedureTyped_QExpectedParamName_kProcedureHeadtrackParamTypes(uint32_t index);
};

void* TableAccess::BGSProcedureTyped_QExpectedParamName_kProcedureHeadtrackParamTypes(uint32_t index)
{
    return kProcedureHeadtrackParamTypes_2[(uint64_t)index * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureHeadtrackParamTypes

// @f4 0x140012040
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureHeadtrackParamTypes {
extern "C" void* kProcedureHeadtrackParamTypes_0_pTypeCheck[];

class TableAccess
{
public:
    void* BGSProcedureTyped_QExpectedParamType_kProcedureHeadtrackParamTypes(uint32_t index);
};

void* TableAccess::BGSProcedureTyped_QExpectedParamType_kProcedureHeadtrackParamTypes(uint32_t index)
{
    return kProcedureHeadtrackParamTypes_0_pTypeCheck[(uint64_t)index * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureHeadtrackParamTypes

// @f4 0x140012060
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureHeadtrackParamTypes {
struct VTable
{
    void* reserved;
    void (*call)(void* self, uint32_t index);
};

struct Entry
{
    VTable* vtable;
};

extern "C" Entry* kProcedureHeadtrackParamTypes_0_pTypeCheck[];

class Dispatcher
{
public:
    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureHeadtrackParamTypes(uint32_t index);
};

void Dispatcher::BGSProcedureTyped_QExpectedParamTypeName_kProcedureHeadtrackParamTypes(uint32_t index)
{
    Entry* e = kProcedureHeadtrackParamTypes_0_pTypeCheck[(uint64_t)index * 3];
    e->vtable->call(e, index);
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureHeadtrackParamTypes

// @f4 0x140012080
namespace ns_BSTSingletonImplicit_QInstance_IProcedure {
// src: PC_PDB_2019 0x140012080
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedure>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedure;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IProcedure;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IProcedure), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;

extern unsigned int BSTSingletonImplicit_initBarrier_IProcedure;
extern uint32_t BSTSingletonImplicit_local_static_guard_IProcedure;
extern ProcedureFactory BSTSingletonImplicit_instance_IProcedure;
void atexit_BSTSingletonImplicit_instance_IProcedure();

template <>
ProcedureFactory& BSTSingletonImplicit<ProcedureFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_IProcedure;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IProcedure, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_IProcedure;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IProcedure & 1))
    {
        BSTSingletonImplicit_local_static_guard_IProcedure |= 1;
        new (&BSTSingletonImplicit_instance_IProcedure) ProcedureFactory;
        atexit(atexit_BSTSingletonImplicit_instance_IProcedure);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IProcedure = 2;
    }
    return BSTSingletonImplicit_instance_IProcedure;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_IProcedure

// @f4 0x140012160
namespace ns_BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_QInstanceS {
extern "C" {
    extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
    extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    extern char atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    extern char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
    void atexit_atonexit(void*);
}

void* BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_QInstanceS()
{
    int g = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
    if ((g & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = g | 1;
        void* atexit_arg = &atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_arg);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_QInstanceS

// @f4 0x1400121a0
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataFloat {
extern "C" {
    extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
    extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    extern char atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    extern char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
    void atexit_atonexit(void*);
}

void* BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataFloat()
{
    int g = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
    if ((g & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = g | 1;
        void* atexit_arg = &atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_arg);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataFloat

// @f4 0x1400121e0
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS {
extern "C" {
    extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
    extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    extern char atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef;
    extern char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
    void atexit_atonexit(void*);
}

void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS()
{
    int g = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
    if ((g & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = g | 1;
        void* atexit_arg = &atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_arg);
    }
    return &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS

// @f4 0x1400122b0
namespace ns_AITimer_QTimer {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float AITimer_fTimer;

float AITimer_QTimer()
{
    return AITimer_fTimer;
}
}   // namespace ns_AITimer_QTimer

// @f4 0x1400122d0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QType

// @f4 0x1400122e0
namespace ns_BGSTypedItem_QType_BGSProcedureHeadtrackExecState {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState;

class BGSProcedureHeadtrackExecState;
class IProcedureTreeExecState;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState> {
public:
    virtual const void* QType() const;
};

const void* BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>::QType() const
{
    return &BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureHeadtrackExecState

// @f4 0x1400122f0
namespace ns_BGSPackageDataBasicTemplate_QTypeS_float {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataFloatTypeName[];

// Returns the address of the global object.
void* BGSPackageDataBasicTemplate_QTypeS_float()
{
    return kPackageDataFloatTypeName;
}
}   // namespace ns_BGSPackageDataBasicTemplate_QTypeS_float

// @f4 0x140012300
namespace ns_BGSPackageDataPointerTemplate_QTypeS_IAITarget {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataRef2TypeName_2[];

// Returns the address of the global object.
void* BGSPackageDataPointerTemplate_QTypeS_IAITarget()
{
    return kPackageDataRef2TypeName_2;
}
}   // namespace ns_BGSPackageDataPointerTemplate_QTypeS_IAITarget

// @f4 0x140012310
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QTypeS {
// Global object whose address this accessor hands out.
extern uint8_t BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes[];

// Returns the address of the global object.
void* BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QTypeS

// @f4 0x140012320
namespace ns_BGSPackageDataBool_QTypeS {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataBoolTypeName[];

// Returns the address of the global object.
void* BGSPackageDataBool_QTypeS()
{
    return kPackageDataBoolTypeName;
}
}   // namespace ns_BGSPackageDataBool_QTypeS

// @f4 0x140012330
namespace ns_IAITarget_QTypeS {
extern int IAITarget_QTypeS_local_static_guard;
extern unsigned char IAITarget_QTypeS_str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_IAITarget_QTypeS_str();

void* IAITarget_QTypeS()
{
    if ((IAITarget_QTypeS_local_static_guard & 1) == 0)
    {
        IAITarget_QTypeS_local_static_guard = IAITarget_QTypeS_local_static_guard | 1;
        BSFixedString_ctor_char(IAITarget_QTypeS_str, "Target");
        atexit_atonexit(atexit_IAITarget_QTypeS_str);
    }
    return IAITarget_QTypeS_str;
}
}   // namespace ns_IAITarget_QTypeS

// @f4 0x1400123d0
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Reallocate {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Reallocate()
{
    BSScrapArrayAllocator_Reallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Reallocate

// @f4 0x1400123e0
namespace ns_BSTFactoryManager_RegisterFactory_IProcedure {
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory_IProcedure(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(object + 1, source, &count);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IProcedure

// @f4 0x140012400
namespace ns_BSTScatterTableBase_Rehash_IProcedure {
// src: PC_PDB_2019 0x140012400

class BSFixedString
{
public:
    const char* data;  // +0x00
};

class IProcedure;

template <class T>
struct IBSTCreator
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                     // +0x00
    Value value;                 // +0x08
    BSTScatterTableEntry* next;  // +0x10
};

template <class Key, class Value, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class Entry>
    struct Allocator
    {
    };
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::entry_type entry_type;

    bool SetAt(entry_type* apTable, unsigned int aHashValue, entry_type* apEntry);

    unsigned int m_uiUnk00;       // +0x0000
    unsigned int m_uiCapacity;    // +0x0004
    unsigned int m_uiUnk08;       // +0x0008
    unsigned int m_uiUnk0C;       // +0x000C
    entry_type* m_pSentinel;      // +0x0010
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::entry_type entry_type;

private:
    void Rehash();

public:
    entry_type m_pInlineTable[256];  // +0x0018
    entry_type* m_pTable;            // +0x1818
};

typedef BSTStaticHashMapBase<BSFixedString, const IBSTCreator<IProcedure>*, 256,
                             BSTScatterTableDefaultHashPolicy>
    ProcedureStorage;

typedef ProcedureStorage::Allocator<BSTScatterTableEntry<BSFixedString, const IBSTCreator<IProcedure>*,
                                                         BSTScatterTableDefaultKVStorage> >
    ProcedureAllocator;

typedef BSTScatterTableTraits<BSFixedString, const IBSTCreator<IProcedure>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>, ProcedureAllocator, 256>
    ProcedureTraits;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int oldCapacity = m_uiCapacity;
    entry_type* pOldTable = m_pTable;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 256;
    entry_type* pNewTable = m_pInlineTable;
    m_uiCapacity = newCapacity;
    m_uiUnk08 = newCapacity;
    m_pTable = pNewTable;
    m_uiUnk0C = newCapacity;

    if (pNewTable != nullptr)
    {
        entry_type* pEntry = pNewTable;
        while (newCapacity--)
            (pEntry++)->next = nullptr;
    }

    if (pOldTable != nullptr && oldCapacity != 0)
    {
        do
        {
            --oldCapacity;
            if (pOldTable->next != nullptr)
            {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, (unsigned __int64)pOldTable->key.data, 0);
                this->SetAt(m_pTable, hash, pOldTable);
            }
            ++pOldTable;
        } while (oldCapacity != 0);
    }
}

template void BSTScatterTableBase<ProcedureTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_IProcedure

// @f4 0x1400124f0
namespace ns_BSResource_EntryDBBase_ReleaseEntry_LipSynchAnimDB {
extern "C" {
extern char BSResource_REntryCache_deadbeef_LipSynchAnim;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall LipSynchAnimDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall LipSynchAnimDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_LipSynchAnim(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue aQueues[0x2];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400124f0
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiSlot) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (LipSynchAnimDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_LipSynchAnim);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        LipSynchAnimDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_LipSynchAnim(&aQueues[(auiSlot - 1) & 0x1], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_LipSynchAnimDB

// @f4 0x1400126a0
namespace ns_IProcedure_Save {
// Does nothing (an empty override or callback).
void IProcedure_Save()
{
}
}   // namespace ns_IProcedure_Save

// @f4 0x1400126b0
namespace ns_IProcedureTreeExecState_SaveGame {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_SaveGame()
{
}
}   // namespace ns_IProcedureTreeExecState_SaveGame

// @f4 0x1400126c0
namespace ns_BSTHashMapBase_SetAt_IProcedure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void*);

void BSTHashMapBase_SetAt_IProcedure(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_IProcedure

// @f4 0x1400126d0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2 {
class BSTScatterTable {
public:
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_IProcedure(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_IProcedure(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2

// @f4 0x140012820
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2 {
class Table
{
public:
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void** const* key, void* value);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(void* buckets, uint32_t hash, void** const* key, void* value, bool* existed);
    void BSTScatterTableBase_Rehash_IProcedure();

    char pad00[0x1818];
    void* buckets;              // 0x1818
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);

void Table::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void** const* key, void* value)
{
    bool existed;
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(buckets, hash, key, value, &existed))
        BSTScatterTableBase_Rehash_IProcedure();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2

// @f4 0x140012920
namespace ns_BGSProcedureBase_SetSuccessCompletesPackage {
void BGSProcedureBase_SetSuccessCompletesPackage(void* procedure, bool enabled)
{
    char* record = static_cast<char*>(procedure);
    uint32_t& flags = *reinterpret_cast<uint32_t*>(record + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1u;
}
}   // namespace ns_BGSProcedureBase_SetSuccessCompletesPackage

// @f4 0x140012930
namespace ns_BSTScatterTableKernel_SetTableCounters_IProcedure {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_IProcedure(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_IProcedure

// @f4 0x140012940
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IProcedure {
// Copies the given 64-bit value into the second 8-byte slot of the object.
void BSTScatterTableDefaultKVStorage_SetValue_IProcedure(uint64_t* object, const uint64_t* newValue)
{
    object[1] = *newValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IProcedure

// @f4 0x140012950
namespace ns_BSTScatterTableEntry_SetValue_IProcedure {
// Copies the given 64-bit value into the second 8-byte slot of the object.
void BSTScatterTableEntry_SetValue_IProcedure(uint64_t* object, const uint64_t* newValue)
{
    object[1] = *newValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_IProcedure

// @f4 0x140012960
namespace ns_DirectX_XMVectorSubtract {
__m128 DirectX_XMVectorSubtract(const __m128* left, const __m128* right)
{
    return _mm_sub_ps(*left, *right);
}
}   // namespace ns_DirectX_XMVectorSubtract

// @f4 0x1429a01b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHeadtrack {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHeadtrack();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHeadtrack() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHeadtrack

// @f4 0x1429a01e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureHeadtrack {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureHeadtrack(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureHeadtrack

// @f4 0x1429a01f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHeadtrack {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHeadtrack();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHeadtrack()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHeadtrack

// @f4 0x1429a0200
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHeadtrack {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHeadtrack();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHeadtrack()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHeadtrack

// @f4 0x1429a0210
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHeadtrack {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHeadtrack();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHeadtrack()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHeadtrack

// @f4 0x1429a0220
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHeadtrack {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHeadtrack();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHeadtrack()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHeadtrack

// @f4 0x1429a0230
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHeadtrack();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHeadtrack

// @f4 0x1429a0250
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSProcedureHeadtrack();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSProcedureHeadtrack

// @f4 0x1429a0270
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a0290
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSProcedureHeadtrack

// @f4 0x1429a02b0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHeadtrack

// @f4 0x1429a02d0
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a02f0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHeadtrack

// @f4 0x1429a0310
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a0330
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHeadtrack

// @f4 0x1429a0350
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHeadtrack

// @f4 0x1429a0370
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHeadtrack

// @f4 0x1429a0390
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a03b0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHeadtrack {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHeadtrack() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHeadtrack

// @f4 0x1429a03d0
namespace ns_init_DEG_15_BGSProcedureHeadtrack {
extern float DEG_1_BGSProcedureHeadtrack;
extern float DEG_15_BGSProcedureHeadtrack;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureHeadtrack()
{
    DEG_15_BGSProcedureHeadtrack = DEG_1_BGSProcedureHeadtrack * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureHeadtrack

// @f4 0x1429a03f0
namespace ns_init_DEG_1_BGSProcedureHeadtrack {
extern float DEG_TO_RAD_BGSProcedureHeadtrack;
extern float DEG_1_BGSProcedureHeadtrack;

void init_DEG_1_BGSProcedureHeadtrack()
{
    DEG_1_BGSProcedureHeadtrack = DEG_TO_RAD_BGSProcedureHeadtrack;
}
}   // namespace ns_init_DEG_1_BGSProcedureHeadtrack

// @f4 0x1429a0410
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureHeadtrack {
extern unsigned char EmptyIdentifierSC_BGSProcedureHeadtrack[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureHeadtrack()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureHeadtrack, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureHeadtrack

// @f4 0x1429a0420
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureHeadtrack {
extern float fHk2BSScaleSC_BGSProcedureHeadtrack;
extern float fBS2HkScaleSC_BGSProcedureHeadtrack;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureHeadtrack()
{
    fBS2HkScaleSC_BGSProcedureHeadtrack = 1.0f / fHk2BSScaleSC_BGSProcedureHeadtrack;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureHeadtrack

// @f4 0x1429a0440
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHeadtrack {
extern float DEG_15_BGSProcedureHeadtrack;
extern float fMaxAngleToConsiderForwardC_BGSProcedureHeadtrack;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHeadtrack()
{
    fMaxAngleToConsiderForwardC_BGSProcedureHeadtrack = DEG_15_BGSProcedureHeadtrack;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHeadtrack

// @f4 0x1429a0460
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHeadtrack {
extern float DEG_15_BGSProcedureHeadtrack;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHeadtrack;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHeadtrack()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHeadtrack = DEG_15_BGSProcedureHeadtrack;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHeadtrack

// @f4 0x1429a0480
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureHeadtrack {
extern float DEG_1_BGSProcedureHeadtrack;
extern float fSmallAngleS_BGSProcedureHeadtrack;

void init_Movement_Constants_fSmallAngleS_BGSProcedureHeadtrack()
{
    fSmallAngleS_BGSProcedureHeadtrack = DEG_1_BGSProcedureHeadtrack;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureHeadtrack

// @f4 0x1429a04a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHeadtrack {
extern float DEG_1_BGSProcedureHeadtrack;
extern float fSmallAngleSpeedS_BGSProcedureHeadtrack;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHeadtrack()
{
    fSmallAngleSpeedS_BGSProcedureHeadtrack = DEG_1_BGSProcedureHeadtrack;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHeadtrack

// @f4 0x1429a04c0
namespace ns_init_kProcedureHeadtrackParamTypes {
extern const char* kProcedureHeadtrackParamTypes_1_pParamName;
extern const char* kProcedureHeadtrackParamTypes_2_pParamName;
extern const char* kProcedureHeadtrackParamTypes_3_pParamName;
extern const char* kProcedureHeadtrackParamTypes_4_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
extern unsigned char kProcedureHeadtrackParamTypes_0_bRequired;
extern unsigned char kProcedureHeadtrackParamTypes_1_bRequired;
extern unsigned char kProcedureHeadtrackParamTypes_2_bRequired;
extern unsigned char kProcedureHeadtrackParamTypes_3_bRequired;
extern unsigned char kProcedureHeadtrackParamTypes_4_bRequired;
extern void* kProcedureHeadtrackParamTypes_0_pTypeCheck;
extern void* kProcedureHeadtrackParamTypes_1_pTypeCheck;
extern void* kProcedureHeadtrackParamTypes_2_pTypeCheck;
extern void* kProcedureHeadtrackParamTypes_3_pTypeCheck;
extern void* kProcedureHeadtrackParamTypes_4_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void init_kProcedureHeadtrackParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureHeadtrackParamTypes_0_bRequired = 1;
    kProcedureHeadtrackParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureHeadtrackParamTypes_1_pParamName = "RotateToTrack";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureHeadtrackParamTypes_1_bRequired = 0;
    kProcedureHeadtrackParamTypes_2_pParamName = "MinTime";
    kProcedureHeadtrackParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureHeadtrackParamTypes_2_bRequired = 0;
    kProcedureHeadtrackParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureHeadtrackParamTypes_3_pParamName = "MaxTime";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureHeadtrackParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureHeadtrackParamTypes_3_bRequired = 0;
    kProcedureHeadtrackParamTypes_4_pParamName = "FullBodyTurn";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureHeadtrackParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureHeadtrackParamTypes_4_bRequired = 0;
}
}   // namespace ns_init_kProcedureHeadtrackParamTypes

// @f4 0x1429a0660
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureHeadtrack {
extern "C" float fBS2HkScaleSC_BGSProcedureHeadtrack;
extern "C" float vBS2HkScaleSC_BGSProcedureHeadtrack;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSProcedureHeadtrack;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSProcedureHeadtrack;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureHeadtrack()
{
    float v = fBS2HkScaleSC_BGSProcedureHeadtrack;
    vBS2HkScaleSC_BGSProcedureHeadtrack = v;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureHeadtrack = v;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureHeadtrack = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureHeadtrack

// @f4 0x1429a0690
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureHeadtrack {
extern "C" float fHk2BSScaleSC_BGSProcedureHeadtrack;
extern "C" float vHk2BSScaleSC_BGSProcedureHeadtrack;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSProcedureHeadtrack;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSProcedureHeadtrack;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureHeadtrack()
{
    float v = fHk2BSScaleSC_BGSProcedureHeadtrack;
    vHk2BSScaleSC_BGSProcedureHeadtrack = v;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureHeadtrack = v;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureHeadtrack = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureHeadtrack

// @f4 0x142b51860
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHeadtrack {
struct HandleObject
{
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long referencesAndIndex;

    void Release()
    {
        if ((_InterlockedDecrement(&referencesAndIndex) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    uint32_t state;
    HandleObject* object;
};

const int entryCount = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[entryCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHeadtrack()
{
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + entryCount;
    for (int index = entryCount - 1; index >= 0; --index)
    {
        HandleObject* object = (--entry)->object;
        if (object)
            object->Release();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHeadtrack

// @f4 0x142b518c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHeadtrack {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHeadtrack()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHeadtrack

// @f4 0x142b518d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHeadtrack {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHeadtrack()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHeadtrack

// @f4 0x142b518e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHeadtrack {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHeadtrack()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHeadtrack

// @f4 0x142b518f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHeadtrack {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHeadtrack()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHeadtrack

// @f4 0x142b51900
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHeadtrack

// @f4 0x142b51910
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSProcedureHeadtrack

// @f4 0x142b51920
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack

// @f4 0x142b51930
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSProcedureHeadtrack

// @f4 0x142b51940
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHeadtrack

// @f4 0x142b51950
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x142b51960
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHeadtrack

// @f4 0x142b51970
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x142b51980
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHeadtrack

// @f4 0x142b51990
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHeadtrack

// @f4 0x142b519a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHeadtrack

// @f4 0x142b519b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x142b519c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHeadtrack

// @f4 0x142b519d0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;

void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool

// @f4 0x142b519e0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;

void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat

// @f4 0x142b519f0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;

void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef()
{
    BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef

// @f4 0x142b51a00
namespace ns_atexit_BGSProcedureHeadtrack_InitSDM_autoRegBGSProcedureHeadtrack {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureHeadtrack;

void atexit_BGSProcedureHeadtrack_InitSDM_autoRegBGSProcedureHeadtrack()
{
    autoRegBGSProcedureHeadtrack = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureHeadtrack_InitSDM_autoRegBGSProcedureHeadtrack

// @f4 0x142b51a10
namespace ns_atexit_BSTSingletonImplicit_instance_IProcedure {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSProcedureHeadtrack;
void BSTScatterTableBase_dtor_IProcedure(void *object);

void atexit_BSTSingletonImplicit_instance_IProcedure() { BSTScatterTableBase_dtor_IProcedure(&instance_at_8_BGSProcedureHeadtrack); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IProcedure

// @f4 0x142b51a20
namespace ns_atexit_IAITarget_QTypeS_str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IAITarget_QTypeS_str;
void BSFixedString_dtor(void *object);

void atexit_IAITarget_QTypeS_str() { BSFixedString_dtor(&IAITarget_QTypeS_str); }
}   // namespace ns_atexit_IAITarget_QTypeS_str
