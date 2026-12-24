// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14000f410
namespace ns_lambda_3917b636_operator_call_BGSProcedureHeadtrack {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSProcedureHeadtrack(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSProcedureHeadtrack

// @f4 0x14000f460
namespace ns_lambda_4b841932_operator_call_BGSProcedureHeadtrack {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSProcedureHeadtrack(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSProcedureHeadtrack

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
extern "C" void           BSFixedString_operator_assign_BSFixedString_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_u_int_u_int64_u_int( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_BGSProcedureHeadtrack( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_BSFixedString_2( this, BSFixedString_ctor_char( &temp, text ) );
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

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_2;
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
    BGSProcedureTyped_ProcedureTypeName_2.Assign( "Headtrack" );

    if ( ( S14_BGSProcedureHeadtrack & 1 ) == 0 )
    {
        S14_BGSProcedureHeadtrack |= 1;
        void* self = new ( &autoRegBGSProcedureHeadtrack )
            AutoRegisterFactory<ProcedureHeadtrackCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int( &crc, BGSProcedureTyped_ProcedureTypeName_2.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_2, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_BGSProcedureHeadtrack( table );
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
namespace ns_lambda_f0ccfaf5_ctor {
void* lambda_f0ccfaf5_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_f0ccfaf5_ctor

// @f4 0x14000faf0
namespace ns_lambda_f0ccfaf5_operator_call {
extern "C" void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void*);
uint32_t lambda_f0ccfaf5_operator_call(void** p)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*p);
    return 1;
}
}   // namespace ns_lambda_f0ccfaf5_operator_call

// @f4 0x14000fb20
namespace ns_lambda_e688dbfb_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);
uint32_t lambda_e688dbfb_operator_call(void** p)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*p);
    return 1;
}
}   // namespace ns_lambda_e688dbfb_operator_call

// @f4 0x14000fb40
namespace ns_UnitTestBGSProcedureHeadtrack {
struct BSFixedString {
    const char* data;
};

struct _Obj_14000fb40 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_14000fb40 {
    void** vtbl;
    _Obj_14000fb40* GetObj() {
        typedef _Obj_14000fb40* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_14000fb40 {
    const char* key;
    _Val_14000fb40* val;
    _Entry_14000fb40* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_2;
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_14000fb40 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_14000fb40* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_14000fb40* entries;

    _Entry_14000fb40* Find(uint32_t h, const BSFixedString& key) {
        _Entry_14000fb40* res = 0;
        if (entries) {
            _Entry_14000fb40* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_14000fb40* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    _Table_14000fb40* tbl = BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_2;
    uint32_t h;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, k.data, 0);
    _Entry_14000fb40* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_14000fb40* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureHeadtrack

// @f4 0x14000fc00
namespace ns_lambda_1d99b1bc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1d99b1bc_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_1d99b1bc_operator_call

// @f4 0x14000fc80
namespace ns_lambda_b8d25e57_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b8d25e57_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_b8d25e57_operator_call

// @f4 0x14000fd30
namespace ns_lambda_7f2560cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_7f2560cd_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_7f2560cd_operator_call

// @f4 0x14000fd50
namespace ns_lambda_7f2560cd_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_7f2560cd_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_7f2560cd_helper_func_cdecl

// @f4 0x14000fda0
namespace ns_lambda_de05d200_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de05d200_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_de05d200_operator_call

// @f4 0x14000fdf0
namespace ns_lambda_de05d200_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de05d200_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_de05d200_helper_func_cdecl

// @f4 0x14000fe70
namespace ns_lambda_dc5ef6a7_operator_call {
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
    uint32_t lambda_dc5ef6a7_operator_call(TESForm* const& form);

    const uint8_t* wantedType;
    FormList** list;
};

uint32_t FormTypeCollector::lambda_dc5ef6a7_operator_call(TESForm* const& form)
{
    if (form->formType == *wantedType)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*list, form);
    return 1;
}
}   // namespace ns_lambda_dc5ef6a7_operator_call

// @f4 0x14000feb0
namespace ns_lambda_813de76c_operator_call {
struct Node
{
    Node* next;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Node* node);

int lambda_813de76c_operator_call(Node* node)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(node->next->next);
    return 1;
}
}   // namespace ns_lambda_813de76c_operator_call

// @f4 0x14000fef0
namespace ns_lambda_38ec6f9a_operator_call {
struct Form {
    char pad00[0x1a];
    uint8_t formType;  // 1A
};
// Handle a form of the wanted type.
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target, Form* const* form);

// Visitor functor: pass every form of the wanted type to the target; always continue.
struct Visitor14000fef0 {
    const uint8_t* formType;  // 00
    void** const* target;     // 08

    uint32_t lambda_38ec6f9a_operator_call(Form* const* form);
};

uint32_t Visitor14000fef0::lambda_38ec6f9a_operator_call(Form* const* form)
{
    if ((*form)->formType == *formType)
    {
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**target, form);
    }
    return 1;
}
}   // namespace ns_lambda_38ec6f9a_operator_call

// @f4 0x14000ff60
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructItems_EquippedItem {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor_BGSObjectInstance(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor_BGSObjectInstance(this, other); }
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
namespace ns_BSTArray_ConstructItems_u_int_u_int_EquippedWeapon {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor_BGSObjectInstance(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor_BGSObjectInstance(this, other); }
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
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_EquippedWeapon

// @f4 0x140010060
namespace ns_BSTScatterTableKernel_GetAt_BGSProcedureHeadtrack {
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

bool BSTScatterTableKernel_GetAt_BGSProcedureHeadtrack(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSProcedureHeadtrack

// @f4 0x1400100d0
namespace ns_BGSProcedureBase_GetParam_BGSPackageDataBool_bool {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(void*, uint32_t, void*);

struct Inner_100d0 { char pad[0x10]; void* f10; };
struct Holder_100d0 { Inner_100d0* p; };
struct Flags_100d0 { uint8_t b0 : 1; uint8_t b1 : 1; uint8_t rest : 6; };

bool BGSProcedureBase_GetParam_BGSPackageDataBool_bool(void* a1, Holder_100d0* a2, uint32_t count, bool def)
{
    void* p10 = a2->p->f10;
    void* r = BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2((char*)a1 + 8, count, p10);
    if (r)
        return ((Flags_100d0*)((char*)r + 8))->b1;
    return def;
}
}   // namespace ns_BGSProcedureBase_GetParam_BGSPackageDataBool_bool

// @f4 0x140010110
namespace ns_BGSProcedureBase_GetParam_BGSPackageDataFloat_float {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(void*, int, void*);

struct A_140010110 { char pad[8]; char field8; };
struct B_140010110 { char pad[0x10]; void* field10; };
struct C_140010110 { char pad[0x10]; float field10; };

inline void* getField10(B_140010110* b)
{
    return b->field10;
}

float BGSProcedureBase_GetParam_BGSPackageDataFloat_float(A_140010110* a1, B_140010110** a2, int a3, float f4)
{
    void* p = BGSProcedureBase_ParameterArray_GetParam_BGSProcedure_2(&a1->field8, a3, getField10(*a2));
    return p ? ((C_140010110*)p)->field10 : f4;
}
}   // namespace ns_BGSProcedureBase_GetParam_BGSPackageDataFloat_float

// @f4 0x140010160
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedure_bool {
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

void BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedure_bool(Self* self, void (*cb)(Item*, void*), bool clear)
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_IBSTCreator_IProcedure_bool

// @f4 0x140010200
namespace ns_BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack {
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
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BGSProcedureHeadtrack(ScatterEntry10200* a_entry, ScatterEntry10200* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable10200
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry10200* m_eolPtr;   // 10

	ScatterEntry10200* BSTScatterTableKernel_GetNewEntry_BGSProcedureHeadtrack(ScatterEntry10200* a_entries);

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
	bool BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(ScatterEntry10200* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable10200::BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(ScatterEntry10200* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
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
				ScatterEntry10200* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSProcedureHeadtrack(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry10200* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BGSProcedureHeadtrack(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry10200* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry10200), entry, sizeof(ScatterEntry10200));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BGSProcedureHeadtrack(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack

// @f4 0x140010370
namespace ns_BSTScatterTableBase_SetAtImpl_BGSProcedureHeadtrack {
struct MapEntry;

// Hash map whose entry block sits at 0x1818.
struct LargeHashMap
{
    uint8_t headerData[0x1818];
    MapEntry* entries;  // 0x1818
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(LargeHashMap* map, MapEntry* entries, uint32_t hash, const uint64_t* key, void* value, void* extra);
void BSTScatterTableBase_Rehash_BGSProcedureHeadtrack(LargeHashMap* map);

// Hashes a 64-bit key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

// Inserts key, growing the map until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSProcedureHeadtrack(LargeHashMap* map, const uint64_t* key, void* value, void* extra)
{
    uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(map, map->entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash_BGSProcedureHeadtrack(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSProcedureHeadtrack

// @f4 0x140010530
namespace ns_AutoRegisterCreator_ctor_BGSProcedureHeadtrack {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>,
// BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable;
// vtable of AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterCreator_vftable;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureHeadtrack, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its name with the procedure factory
// manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureHeadtrack(const void** creator, const BSFixedString& name)
{
    *creator = &AutoRegisterFactory_vftable;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack()) + 8, name, &self);
    *creator = &AutoRegisterCreator_vftable;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureHeadtrack

// @f4 0x140010580
namespace ns_AutoRegisterFactory_ctor_BGSProcedureHeadtrack {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureHeadtrack(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack()) + 8, key, &self);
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
namespace ns_BSTArray_ctor_BGSProcedureHeadtrack {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSProcedureHeadtrack(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSProcedureHeadtrack

// @f4 0x140010750
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedure {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint64_t unknown000;
};

void BSFixedString_ctor_BSFixedString(Object* object, void* context, Source* source);

Object* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedure(Object* object, void* context, Source* source)
{
    BSFixedString_ctor_BSFixedString(object, context, source);
    object->unknown008 = source->unknown000;
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_IBSTCreator_IProcedure

// @f4 0x140010780
namespace ns_BSTScatterTableEntry_ctor_BGSProcedureHeadtrack {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor_BSFixedString(Object* object, uint64_t source);

Object* BSTScatterTableEntry_ctor_BGSProcedureHeadtrack(Object* object, uint64_t value, uint64_t source, uint64_t* result)
{
    BSFixedString_ctor_BSFixedString(object, source);
    object->unknown008 = *result;
    object->unknown010 = value;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSProcedureHeadtrack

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
namespace ns_EquippedItem_ctor_EquippedItem {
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

extern "C" void BGSObjectInstance_ctor_BGSObjectInstance(CopyState* destination, const CopyState* source);

// src: target disassembly
CopyState* CopyStateAndRetain(CopyState* destination, const CopyState* source)
{
    BGSObjectInstance_ctor_BGSObjectInstance(destination, source);
    destination->value = source->value;
    destination->flags = source->flags;
    destination->object = source->object;

    RefCountedObject* object = source->object;
    if (object)
        _InterlockedIncrement(&object->refCount);

    destination->object = object;
    return destination;
}
}   // namespace ns_EquippedItem_ctor_EquippedItem

// @f4 0x140010970
namespace ns_EquippedWeapon_ctor_EquippedWeapon {
extern "C" void BGSObjectInstance_ctor_BGSObjectInstance(void*);

struct S_140010920 {
    char pad0[0x10];
    void* f10;
    int f18;
    char pad1c[4];
    void* f20;
};

S_140010920* EquippedWeapon_ctor_EquippedWeapon(S_140010920* self, S_140010920* src)
{
    BGSObjectInstance_ctor_BGSObjectInstance(self);
    self->f10 = src->f10;
    self->f18 = src->f18;
    self->f20 = src->f20;
    void* p = src->f20;
    if (p)
        _InterlockedIncrement((long*)((char*)p + 8));
    self->f20 = p;
    return self;
}
}   // namespace ns_EquippedWeapon_ctor_EquippedWeapon

// @f4 0x140010a00
namespace ns_BGSProcedureBase_ParameterArray_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

struct S_140010a00 { char pad[0x10]; char field10; char pad2[7]; char field18; };

S_140010a00* BGSProcedureBase_ParameterArray_ctor(S_140010a00* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->field10);
    self->field18 = 0;
    return self;
}
}   // namespace ns_BGSProcedureBase_ParameterArray_ctor

// @f4 0x140010ad0
namespace ns_BSTArray_dtor_BGSProcedureHeadtrack {
struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSProcedureHeadtrack();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor_BGSProcedureHeadtrack()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSProcedureHeadtrack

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
namespace ns_BSTFactoryManager_dtor_BGSProcedureHeadtrack {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSProcedureHeadtrack(void*);

void BSTFactoryManager_dtor_BGSProcedureHeadtrack(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSProcedureHeadtrack(&apArg1->m8);
}
}   // namespace ns_BSTFactoryManager_dtor_BGSProcedureHeadtrack

// @f4 0x140010b40
namespace ns_BSTHashMap_dtor_BGSProcedureHeadtrack {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSProcedureHeadtrack(void*);

void BSTHashMap_dtor_BGSProcedureHeadtrack(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSProcedureHeadtrack(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_BGSProcedureHeadtrack

// @f4 0x140010b50
namespace ns_BSTHashMapBase_dtor_BGSProcedureHeadtrack {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BGSProcedureHeadtrack(void*);

void BSTHashMapBase_dtor_BGSProcedureHeadtrack(Object* apArg1)
{
    BSTScatterTableBase_dtor_BGSProcedureHeadtrack(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_BGSProcedureHeadtrack

// @f4 0x140010b60
namespace ns_BSTScatterTable_dtor_BGSProcedureHeadtrack {
extern "C" void BSTScatterTableBase_dtor_BGSProcedureHeadtrack(void* self);
// src: PC_PDB_2019 0x140010b60
void BSTScatterTable_dtor_BGSProcedureHeadtrack(void* self) { BSTScatterTableBase_dtor_BGSProcedureHeadtrack(self); }
}   // namespace ns_BSTScatterTable_dtor_BGSProcedureHeadtrack

// @f4 0x140010b70
namespace ns_BSTScatterTableBase_dtor_BGSProcedureHeadtrack {
// BSTScatterTableBase_dtor_BGSProcedureHeadtrack: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table and lets go of the block: each entry in use (its key and value) goes to BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedure, is marked free and has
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
    void BSTScatterTableBase_dtor_BGSProcedureHeadtrack();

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

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedure(BSFixedString* key, void** value);   // releases one entry

void ScatterTable::BSTScatterTableBase_dtor_BGSProcedureHeadtrack()
{
    Clear(BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedure, true);
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSProcedureHeadtrack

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
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureHeadtrack {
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
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureHeadtrack(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureHeadtrack

// @f4 0x140010fa0
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureHeadtrack_2 {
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

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureHeadtrack_2(IPackageDataTypeCheck* typeCheck, unsigned int flags)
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
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureHeadtrack_2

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
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack

// @f4 0x1429a0200
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_2

// @f4 0x1429a0210
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_3();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_3()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_3

// @f4 0x1429a0220
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_4();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_4()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_4

// @f4 0x1429a0230
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack

// @f4 0x1429a0250
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack_2 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack_2() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack_2);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack_2

// @f4 0x1429a0270
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a0290
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_7);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a02b0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_2 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_2();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_2() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_2);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_2

// @f4 0x1429a02d0
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a02f0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_3 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_3();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_3() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_6);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_3);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_3

// @f4 0x1429a0310
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a0330
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_4 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_4();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_4() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_2);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_4);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_4

// @f4 0x1429a0350
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_5 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_5();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_5() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_4);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_5);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_5

// @f4 0x1429a0370
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_6 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_6();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_6() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_5);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_6);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_6

// @f4 0x1429a0390
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x1429a03b0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_7 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_7();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_7() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_3);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_7);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrack_7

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
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureHeadtrack()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSProcedureHeadtrack, 0);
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
extern int BGSPackageDataTypeCheck_local_static_guard;
extern int BGSPackageDataTypeCheck_local_static_guard_2;
extern int BGSPackageDataTypeCheck_local_static_guard_3;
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
extern void* BGSPackageDataTypeCheck_Instance;
extern void* BGSPackageDataTypeCheck_Instance_2;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack();
void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_2();
void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3();

void init_kProcedureHeadtrackParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard = BGSPackageDataTypeCheck_local_static_guard | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3);
    }
    kProcedureHeadtrackParamTypes_0_bRequired = 1;
    kProcedureHeadtrackParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureHeadtrackParamTypes_1_pParamName = "RotateToTrack";
    if ((BGSPackageDataTypeCheck_local_static_guard_2 & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_2 = BGSPackageDataTypeCheck_local_static_guard_2 | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack);
    }
    kProcedureHeadtrackParamTypes_1_bRequired = 0;
    kProcedureHeadtrackParamTypes_2_pParamName = "MinTime";
    kProcedureHeadtrackParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance;
    if ((BGSPackageDataTypeCheck_local_static_guard_3 & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_2 = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_3 = BGSPackageDataTypeCheck_local_static_guard_3 | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_2);
    }
    kProcedureHeadtrackParamTypes_2_bRequired = 0;
    kProcedureHeadtrackParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_2;
    kProcedureHeadtrackParamTypes_3_pParamName = "MaxTime";
    if ((BGSPackageDataTypeCheck_local_static_guard_3 & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_2 = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_3 = BGSPackageDataTypeCheck_local_static_guard_3 | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_2);
    }
    kProcedureHeadtrackParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_2;
    kProcedureHeadtrackParamTypes_3_bRequired = 0;
    kProcedureHeadtrackParamTypes_4_pParamName = "FullBodyTurn";
    if ((BGSPackageDataTypeCheck_local_static_guard_2 & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_2 = BGSPackageDataTypeCheck_local_static_guard_2 | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack);
    }
    kProcedureHeadtrackParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance;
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack

// @f4 0x142b518d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_2

// @f4 0x142b518e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_3

// @f4 0x142b518f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureHeadtrack_4

// @f4 0x142b51900
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack

// @f4 0x142b51910
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureHeadtrack_2

// @f4 0x142b51920
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHeadtrack

// @f4 0x142b51930
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack

// @f4 0x142b51940
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_2

// @f4 0x142b51950
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x142b51960
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_3

// @f4 0x142b51970
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x142b51980
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_4

// @f4 0x142b51990
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_5

// @f4 0x142b519a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_6

// @f4 0x142b519b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHeadtrack

// @f4 0x142b519c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrack_7

// @f4 0x142b519d0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance;

void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack()
{
    BGSPackageDataTypeCheck_Instance = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack

// @f4 0x142b519e0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_2 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_2;

void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_2()
{
    BGSPackageDataTypeCheck_Instance_2 = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_2

// @f4 0x142b519f0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;

void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3()
{
    BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3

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
namespace ns_atexit_BSTSingletonImplicit_instance_BGSProcedureHeadtrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSProcedureHeadtrack;
void BSTScatterTableBase_dtor_BGSProcedureHeadtrack(void *object);

void atexit_BSTSingletonImplicit_instance_BGSProcedureHeadtrack() { BSTScatterTableBase_dtor_BGSProcedureHeadtrack(&instance_at_8_BGSProcedureHeadtrack); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSProcedureHeadtrack

// @f4 0x142b51a20
namespace ns_atexit_IAITarget_QTypeS_str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IAITarget_QTypeS_str;
void BSFixedString_dtor(void *object);

void atexit_IAITarget_QTypeS_str() { BSFixedString_dtor(&IAITarget_QTypeS_str); }
}   // namespace ns_atexit_IAITarget_QTypeS_str
