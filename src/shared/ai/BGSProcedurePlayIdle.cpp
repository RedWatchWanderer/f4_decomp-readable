// Functions of shared/ai/BGSProcedurePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140013170
namespace ns_BGSProcedurePlayIdleExecState_ctor {
// BGSProcedurePlayIdleExecState constructor  // src: PDB 1.10.155

struct BGSProcedurePlayIdleExecState {
    void* _vftable;
    void* _vftable_eventSink;
    int hActorRef_iBits;
    const void* pCurrentIdle;
    unsigned int uiIdlesPlayed;
};

extern const unsigned char BGSProcedurePlayIdleExecState_vftable[];
extern const unsigned char BGSProcedurePlayIdleExecState_vftable_2[];
extern void TESObjectREFR_Events_RegisterForPickNewIdleEvent(void* aSink);

BGSProcedurePlayIdleExecState* __fastcall BGSProcedurePlayIdleExecState_ctor(BGSProcedurePlayIdleExecState* aThis)
{
    void** pEventSink = &aThis->_vftable_eventSink;
    aThis->_vftable = (void*)BGSProcedurePlayIdleExecState_vftable;
    *pEventSink = (void*)BGSProcedurePlayIdleExecState_vftable_2;
    aThis->hActorRef_iBits = 0;
    aThis->pCurrentIdle = nullptr;
    aThis->uiIdlesPlayed = 0;
    TESObjectREFR_Events_RegisterForPickNewIdleEvent(pEventSink);
    return aThis;
}
}   // namespace ns_BGSProcedurePlayIdleExecState_ctor

// @f4 0x1400131c0
namespace ns_BGSProcedurePlayIdleExecState_dtor {
extern "C" {
extern uint8_t BGSProcedurePlayIdleExecState_vftable;
extern uint8_t BGSProcedurePlayIdleExecState_vftable_2;
extern uint8_t BSTEventSink_TESPickNewIdleEvent_vftable;
extern uint8_t IProcedureTreeExecState_vftable;
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(void* sink);
}

void TESObjectREFR_Events_UnregisterForPickNewIdleEvent_placeholder();

void BGSProcedurePlayIdleExecState_dtor(void** self)
{
    self[0] = &BGSProcedurePlayIdleExecState_vftable;
    self[1] = &BGSProcedurePlayIdleExecState_vftable_2;
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent(self + 1);
    self[1] = &BSTEventSink_TESPickNewIdleEvent_vftable;
    self[0] = &IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedurePlayIdleExecState_dtor

// @f4 0x140013220
namespace ns_BGSProcedurePlayIdleExecState_CleanUp {
extern "C" void AIProcess_StopCurrentIdle(void* p, void* inner, int zero, bool one);

struct Outer
{
    void* data;
};

struct Inner
{
    uint8_t pad[0x300];
    void* obj;
};

class Caller
{
public:
    void BGSProcedurePlayIdleExecState_CleanUp(Outer* arg2);
};

void Caller::BGSProcedurePlayIdleExecState_CleanUp(Outer* arg2)
{
    Inner* inner = reinterpret_cast<Inner*>(arg2->data);
    void* p = inner->obj;
    if (!p)
        return;
    AIProcess_StopCurrentIdle(p, inner, 0, true);
}
}   // namespace ns_BGSProcedurePlayIdleExecState_CleanUp

// @f4 0x140013250
namespace ns_BGSProcedurePlayIdleExecState_RecycleChildren {
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdleExecState_RecycleChildren()
{
}
}   // namespace ns_BGSProcedurePlayIdleExecState_RecycleChildren

// @f4 0x140013260
namespace ns_BGSProcedurePlayIdleExecState_ProcessEvent {
// BGSProcedurePlayIdleExecState::ProcessEvent  // src: PDB 1.10.155

struct TESObjectREFR;
struct TESIdleForm;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct TESPickNewIdleEvent {
    NiPointerTESObjectREFR spSubject;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRRefObject {
    char pad[0x20];
    NiRefObject handleRefObject;
};

struct BGSProcedurePlayIdleExecState {
    void* m_vtable;
    unsigned int hActorRefBits;
    unsigned int m_pad0;
    TESIdleForm* pCurrentIdle;
    unsigned int uiIdlesPlayed;
    unsigned int m_pad1;

    __int64 ProcessEvent(const TESPickNewIdleEvent* arEvt, void* formal);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned int* handle, NiPointerTESObjectREFR* out);

__int64 BGSProcedurePlayIdleExecState::ProcessEvent(const TESPickNewIdleEvent* arEvt, void* formal)
{
    NiPointerTESObjectREFR spactor;
    spactor.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hActorRefBits, &spactor);
    TESObjectREFR* actor = spactor.m_pObject;
    if (actor != nullptr)
    {
        if (actor == arEvt->spSubject.m_pObject)
        {
            ++uiIdlesPlayed;
            pCurrentIdle = nullptr;
        }
        NiRefObject* refObject = &((TESObjectREFRRefObject*)actor)->handleRefObject;
        if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
            refObject->DeleteThis();
    }
    return 0;
}
}   // namespace ns_BGSProcedurePlayIdleExecState_ProcessEvent

// @f4 0x140013370
namespace ns_BGSProcedurePlayIdleExecState_LoadGame {
// src: RTTI
class TESIdleForm : public TESForm
{
public:
    virtual ~TESIdleForm();
};

struct Reader;

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(Reader* reader, uint64_t* destination);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

static inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct IdleLoadData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESIdleForm* idle;
    uint32_t unk20;
};

void BGSProcedurePlayIdleExecState_LoadGame(IdleLoadData* data, Reader* reader)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(reader, &data->unk10);
    data->idle = dynamic_cast<TESIdleForm*>(ReadForm(reader));
    return BGSLoadGameBuffer_LoadFormID(reader, &data->unk20);
}
}   // namespace ns_BGSProcedurePlayIdleExecState_LoadGame

// @f4 0x1400133f0
namespace ns_BGSProcedurePlayIdleExecState_InitLoadGame {
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdleExecState_InitLoadGame()
{
}
}   // namespace ns_BGSProcedurePlayIdleExecState_InitLoadGame

// @f4 0x140013400
namespace ns_lambda_45e52a22_ctor {
void* lambda_45e52a22_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_45e52a22_ctor

// @f4 0x140013410
namespace ns_lambda_45e52a22_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void*);

int lambda_45e52a22_operator_call(void** p)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*p);
    return 1;
}
}   // namespace ns_lambda_45e52a22_operator_call

// @f4 0x140013440
namespace ns_lambda_89704493_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);

int lambda_89704493_operator_call(void** p)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*p);
    return 1;
}
}   // namespace ns_lambda_89704493_operator_call

// @f4 0x140013490
namespace ns_UnitTestBGSProcedurePlayIdle {
struct BSFixedString {
    const char* data;
};

struct _Obj_140013490 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140013490 {
    void** vtbl;
    _Obj_140013490* GetObj() {
        typedef _Obj_140013490* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140013490 {
    const char* key;
    _Val_140013490* val;
    _Entry_140013490* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_3;
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140013490 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140013490* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140013490* entries;

    _Entry_140013490* Find(uint32_t h, const BSFixedString& key) {
        _Entry_140013490* res = 0;
        if (entries) {
            _Entry_140013490* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_140013490* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    _Table_140013490* tbl = BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_3;
    uint32_t h;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, k.data, 0);
    _Entry_140013490* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140013490* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedurePlayIdle

// @f4 0x140013550
namespace ns_lambda_68dd891b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_68dd891b_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_68dd891b_operator_call

// @f4 0x1400135d0
namespace ns_lambda_ea5d2950_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ea5d2950_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_ea5d2950_operator_call

// @f4 0x140013680
namespace ns_lambda_e169c451_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e169c451_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_e169c451_operator_call

// @f4 0x1400136d0
namespace ns_lambda_e169c451_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e169c451_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_e169c451_helper_func_cdecl

// @f4 0x140013750
namespace ns_lambda_efb08c9a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_efb08c9a_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_efb08c9a_operator_call

// @f4 0x140013770
namespace ns_lambda_efb08c9a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_efb08c9a_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_efb08c9a_helper_func_cdecl

// @f4 0x1400137c0
namespace ns_lambda_f2020ac5_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_lambda_f2020ac5_operator_call

// @f4 0x140013800
namespace ns_lambda_40ae34ec_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_40ae34ec_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_40ae34ec_operator_call

// @f4 0x140013840
namespace ns_lambda_11361579_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*, void*, uint8_t, void*);
struct C { void* f0; void* f8; };
int lambda_11361579_operator_call(C* self, void** ppB)
{
    uint8_t x = *(uint8_t*)self->f0;
    uint8_t* b = (uint8_t*)*ppB;
    if (b[0x1a] == x) {
        void* p = **(void***)self->f8;
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(p, ppB, x, b);
    }
    return 1;
}
}   // namespace ns_lambda_11361579_operator_call

// @f4 0x140013900
namespace ns_BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedurePlayIdle {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
class TESIdleForm : public TESForm { public: virtual ~TESIdleForm() {} };
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
bool BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedurePlayIdle(void* self, TESIdleForm** out)
{
    uint32_t v = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &v);
    TESForm* form = TESForm_GetFormByNumericID(v);
    *out = dynamic_cast<TESIdleForm*>(form);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedurePlayIdle

// @f4 0x140013960
namespace ns_Shuffle_unsigned_int_BSScrapArrayAllocator {
namespace BSRandom {
    uint32_t UnsignedInt(uint32_t max);
}

struct Array18 {
    uint64_t pad00;
    uint32_t* data;
    uint64_t pad10;
    uint32_t size;
};

extern "C" void Shuffle_unsigned_int_BSScrapArrayAllocator(Array18* self) {
    if (self->size > 1) {
        for (uint32_t i = self->size - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            uint32_t* a = &self->data[i];
            uint32_t* b = &self->data[j];
            uint32_t tmp = *a;
            *a = *b;
            *b = tmp;
        }
    }
}
}   // namespace ns_Shuffle_unsigned_int_BSScrapArrayAllocator

// @f4 0x1400139c0
namespace ns_AutoRegisterCreator_ctor_BGSProcedurePlayIdle {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_2;
// vtable of AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterCreator_vftable_2;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePlayIdle(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_2;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_2;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedurePlayIdle

// @f4 0x140013a10
namespace ns_AutoRegisterFactory_ctor_BGSProcedurePlayIdle {
class BSFixedString;
struct ProcedureFactoryTable;

struct PlayIdleFactory
{
    const void* dispatch;
};

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const uint8_t AutoRegisterFactory_vftable_2[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(ProcedureFactoryTable* registry, const BSFixedString& name,
    PlayIdleFactory* const* factory);

PlayIdleFactory* AutoRegisterFactory_ctor_BGSProcedurePlayIdle(PlayIdleFactory* factory, const BSFixedString& name)
{
    factory->dispatch = AutoRegisterFactory_vftable_2;
    PlayIdleFactory* entry = factory;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(manager->Table(), name, &entry);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedurePlayIdle

// @f4 0x140013a70
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList {
    ParamList() { flag = false; }

    ParamArray array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_ctor

// @f4 0x140013ad0
namespace ns_BSScrapArray_unsigned_int_ctor_u_int_u_int {
void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int(void* object);

void* BSScrapArray_unsigned_int_ctor_u_int_u_int(void* object)
{
    BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int(object);
    return object;
}
}   // namespace ns_BSScrapArray_unsigned_int_ctor_u_int_u_int

// @f4 0x140013af0
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int {
struct ScrapUInt32Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

extern "C" {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base,
                   BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t itemSize);
}

ScrapUInt32Array* BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int(ScrapUInt32Array* self,
                               uint32_t capacity, uint32_t size)
{
    self->allocator.heap = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);

    self->base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&self->allocator);
    if (BSTArrayBase_InitialReserve(&self->base, allocator,
                     capacity > size ? capacity : size, sizeof(uint32_t)) && size) {
        self->base.size = size;
    }

    return self;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int

// @f4 0x140013bc0
namespace ns_ActionOutput_ctor {
extern "C" void BSFixedString_ctor_void(void *obj);

// src: reasoned name - constructs the two leading sub-objects and zeroes the trailing count/pointer fields.
struct ObjStub
{
    void *member0;
    void *member8;
    unsigned int field10;
    void *field18;
    void *field20;
    unsigned int field28;

    void *InitializeMembers();
};

void *ObjStub::InitializeMembers()
{
    BSFixedString_ctor_void(this);
    BSFixedString_ctor_void(&this->member8);
    this->field10 = 0;
    this->field18 = 0;
    this->field20 = 0;
    this->field28 = 0;
    return this;
}
}   // namespace ns_ActionOutput_ctor

// @f4 0x140013ce0
namespace ns_BGSProcedurePlayIdle_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePlayIdle)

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
class BGSProcedurePlayIdle : public BGSProcedureBase
{
public:
    BGSProcedurePlayIdle();
};

BGSProcedurePlayIdle::BGSProcedurePlayIdle()
{
}
}   // namespace ns_BGSProcedurePlayIdle_ctor

// @f4 0x140013d50
namespace ns_TESActionData_ctor_BGSProcedurePlayIdle {
// addr: 0x140013d50
// src: reasoned constructor sequence with a staged subobject address

struct Sub { uint64_t data; };

struct TESActionData {
    void* vtable;
    uint64_t f08, f10, f18, f20;
    Sub sub28;
    Sub sub30;
    int f38;
    void* f40;
    void* f48;
    int f50;
    int f54;
    int f58;
};

extern void ActionInput_ctor(void*, void*, void*, void*, void*, int);
extern void BSFixedString_ctor_void(void*);
extern void* TESActionData_vftable[];

TESActionData* TESActionData_ctor_BGSProcedurePlayIdle(TESActionData* self, void* a, void* b, void* c, void* d, int e) {
    void* arr[1];
    arr[0] = (void*)((char*)self + 0x28);
    ActionInput_ctor(self, a, b, c, d, e);
    BSFixedString_ctor_void(arr[0]);
    BSFixedString_ctor_void(&self->sub30);
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f58 = 0;
    self->vtable = TESActionData_vftable;
    return self;
}
}   // namespace ns_TESActionData_ctor_BGSProcedurePlayIdle

// @f4 0x140013e10
namespace ns_BSScrapArray_unsigned_int_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UintArrayScrap::BSScrapArray_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_unsigned_int_dtor

// @f4 0x140013e40
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_dtor {
struct Holder
{
    uint8_t unknown000[0x8];
    void* resource;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSScrapArrayAllocator_Deallocate(Holder* holder);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_unsigned_int_BSScrapArrayAllocator_dtor(Holder* holder)
{
    if (holder->resource != NULL)
    {
        BSScrapArrayAllocator_Deallocate(holder);
        holder->value = 0;
    }
    BSTArrayBase_dtor(&holder->value);
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x140013eb0
namespace ns_ActionOutput_dtor {
void BSFixedString_dtor(void* object);

struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void ActionOutput_dtor(Object* object)
{
    BSFixedString_dtor(&object->unknown008);
    BSFixedString_dtor(object);
}
}   // namespace ns_ActionOutput_dtor

// @f4 0x140013f30
namespace ns_TESActionData_dtor {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString() throw();

    unsigned char m_pad_0000[8];
};

class ActionInput
{
public:
    virtual ~ActionInput();

    unsigned char m_pad_0008[0x20];                         // +0x08
};

class ActionOutput
{
public:
    BSFixedString m_first;                                  // +0x00
    BSFixedString m_second;                                 // +0x08
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData()
    {
    }

    unsigned char m_pad_0038[0x58 - 0x38];                  // +0x38
    unsigned int uiFlags;                                   // +0x58
};

namespace TESActionData_dtor
{
// src: PC_PDB_2019 0x140013f30
class TESActionData : public BGSActionData
{
public:
    ~TESActionData();
};

TESActionData::~TESActionData()
{
}
}
}   // namespace ns_TESActionData_dtor

// @f4 0x140013fd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePlayIdle {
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
//   AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedurePlayIdle_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePlayIdle

// @f4 0x1429a06c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle

// @f4 0x1429a06f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedurePlayIdle {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedurePlayIdle(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedurePlayIdle

// @f4 0x1429a0700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle

// @f4 0x1429a0710
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_2

// @f4 0x1429a0720
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_3();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_3()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_3

// @f4 0x1429a0730
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_4();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_4()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_4

// @f4 0x1429a0740
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle

// @f4 0x1429a0760
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle_2 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle_2() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName_3);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle_2);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle_2

// @f4 0x1429a0780
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a07a0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_8);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a07c0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_2 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_2();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_2() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_2);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_2

// @f4 0x1429a07e0
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a0800
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_3 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_3();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_3() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_6);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_3);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_3

// @f4 0x1429a0820
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a0840
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_4 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_4();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_4() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_2);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_4);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_4

// @f4 0x1429a0860
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_5 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_5();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_5() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_4);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_5);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_5

// @f4 0x1429a0880
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_6 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_6();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_6() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_5);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_6);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_6

// @f4 0x1429a08a0
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a08c0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_7 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_7();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_7() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_3);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_7);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdle_7

// @f4 0x1429a08e0
namespace ns_init_DEG_15_BGSProcedurePlayIdle {
extern float DEG_1_BGSProcedurePlayIdle;
extern float DEG_15_BGSProcedurePlayIdle;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedurePlayIdle()
{
    DEG_15_BGSProcedurePlayIdle = DEG_1_BGSProcedurePlayIdle * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedurePlayIdle

// @f4 0x1429a0900
namespace ns_init_DEG_1_BGSProcedurePlayIdle {
extern float DEG_TO_RAD_BGSProcedurePlayIdle;
extern float DEG_1_BGSProcedurePlayIdle;

void init_DEG_1_BGSProcedurePlayIdle()
{
    DEG_1_BGSProcedurePlayIdle = DEG_TO_RAD_BGSProcedurePlayIdle;
}
}   // namespace ns_init_DEG_1_BGSProcedurePlayIdle

// @f4 0x1429a0920
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedurePlayIdle {
extern unsigned char EmptyIdentifierSC_BGSProcedurePlayIdle[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedurePlayIdle()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSProcedurePlayIdle, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedurePlayIdle

// @f4 0x1429a0930
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedurePlayIdle {
extern float fHk2BSScaleSC_BGSProcedurePlayIdle;
extern float fBS2HkScaleSC_BGSProcedurePlayIdle;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedurePlayIdle()
{
    fBS2HkScaleSC_BGSProcedurePlayIdle = 1.0f / fHk2BSScaleSC_BGSProcedurePlayIdle;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedurePlayIdle

// @f4 0x1429a0950
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle {
extern float DEG_15_BGSProcedurePlayIdle;
extern float fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle()
{
    fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle = DEG_15_BGSProcedurePlayIdle;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle

// @f4 0x1429a0970
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle {
extern float DEG_15_BGSProcedurePlayIdle;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle = DEG_15_BGSProcedurePlayIdle;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle

// @f4 0x1429a0990
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePlayIdle {
extern float DEG_1_BGSProcedurePlayIdle;
extern float fSmallAngleS_BGSProcedurePlayIdle;

void init_Movement_Constants_fSmallAngleS_BGSProcedurePlayIdle()
{
    fSmallAngleS_BGSProcedurePlayIdle = DEG_1_BGSProcedurePlayIdle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePlayIdle

// @f4 0x1429a09b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePlayIdle {
extern float DEG_1_BGSProcedurePlayIdle;
extern float fSmallAngleSpeedS_BGSProcedurePlayIdle;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePlayIdle()
{
    fSmallAngleSpeedS_BGSProcedurePlayIdle = DEG_1_BGSProcedurePlayIdle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePlayIdle

// @f4 0x1429a09d0
namespace ns_init_kProcedurePlayIdleParamTypes {
extern int BGSPackageDataTypeCheck_local_static_guard_4;
extern unsigned char BGSPackageDataTypeCheck_vftable[];
extern unsigned char kProcedurePlayIdleParamTypes_0_bRequired;
extern void* kProcedurePlayIdleParamTypes_0_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_3;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedurePlayIdle();

void* init_kProcedurePlayIdleParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_4 & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_4 = BGSPackageDataTypeCheck_local_static_guard_4 | 1;
        BGSPackageDataTypeCheck_Instance_3 = BGSPackageDataTypeCheck_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedurePlayIdle);
    }
    kProcedurePlayIdleParamTypes_0_bRequired = 0;
    kProcedurePlayIdleParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_3;
    return &BGSPackageDataTypeCheck_Instance_3;
}
}   // namespace ns_init_kProcedurePlayIdleParamTypes

// @f4 0x1429a0a20
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePlayIdle {
extern "C" float fBS2HkScaleSC_BGSProcedurePlayIdle;
extern "C" float vBS2HkScaleSC_BGSProcedurePlayIdle;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSProcedurePlayIdle;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSProcedurePlayIdle;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedurePlayIdle()
{
    float v = fBS2HkScaleSC_BGSProcedurePlayIdle;
    vBS2HkScaleSC_BGSProcedurePlayIdle = v;
    vBS2HkScaleSC_m128_f32_1_BGSProcedurePlayIdle = v;
    vBS2HkScaleSC_m128_f32_2_BGSProcedurePlayIdle = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePlayIdle

// @f4 0x1429a0a50
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedurePlayIdle {
extern "C" float fHk2BSScaleSC_BGSProcedurePlayIdle;
extern "C" float vHk2BSScaleSC_BGSProcedurePlayIdle;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSProcedurePlayIdle;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSProcedurePlayIdle;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedurePlayIdle()
{
    float v = fHk2BSScaleSC_BGSProcedurePlayIdle;
    vHk2BSScaleSC_BGSProcedurePlayIdle = v;
    vHk2BSScaleSC_m128_f32_1_BGSProcedurePlayIdle = v;
    vHk2BSScaleSC_m128_f32_2_BGSProcedurePlayIdle = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedurePlayIdle

// @f4 0x142b51a30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_3;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_3;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle

// @f4 0x142b51a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle

// @f4 0x142b51aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_2

// @f4 0x142b51ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_3

// @f4 0x142b51ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedurePlayIdle_4

// @f4 0x142b51ad0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle

// @f4 0x142b51ae0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_3;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_3); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedurePlayIdle_2

// @f4 0x142b51af0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b00
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b10
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_2

// @f4 0x142b51b20
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b30
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_3

// @f4 0x142b51b40
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_4

// @f4 0x142b51b60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_5

// @f4 0x142b51b70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_6

// @f4 0x142b51b80
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdle_7

// @f4 0x142b51ba0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedurePlayIdle {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_3;

void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedurePlayIdle()
{
    BGSPackageDataTypeCheck_Instance_3 = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedurePlayIdle

// @f4 0x142b51bb0
namespace ns_atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedurePlayIdle;

void atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle()
{
    autoRegBGSProcedurePlayIdle = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle
