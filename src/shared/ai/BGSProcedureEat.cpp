// Functions of shared/ai/BGSProcedureEat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FactoryBase.h"
#include "shared/FixedString.h"
#include "shared/Form.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/ReadWriteLock.h"
#include "enums/BSContainer.h"
#include "types/BGSInventoryItem.h"
#include "types/TESBoundObject.h"
#include "layout/BGSProcessContext.h"
#include "layout/BGSProcessParams.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x1406cbb70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureEat_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureEat_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSProcedureEat_lambda_3917b636_operator_call

// @f4 0x1406cbbc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEat_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSProcedureEat_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSProcedureEat_lambda_4b841932_operator_call

// @f4 0x1406cbc10  shared/ai/BGSProcedureEat.cpp:82
namespace ns_BGSProcedureEat_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureEat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEat {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureEat_GetCanSucceed();  // vtable slot 21
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureEat::GetNumParamsExpected()
{
    return 2;
}
}   // namespace ns_BGSProcedureEat_GetNumParamsExpected

// @f4 0x1406cbdf0  shared/ai/BGSProcedureEat.cpp:91
namespace ns_BGSProcedureEat_InitSDM {
class BGSProcedureEat; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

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
    void*   pTable;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureEat, IProcedure>          ProcedureEatCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;
extern "C" uint64_t      autoRegBGSProcedureEat;
extern "C" uint32_t      S14_BGSProcedureEat;
extern "C" void          atexit_BGSProcedureEat_InitSDM_autoRegBGSProcedureEat();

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

void RegisterProcedureEatFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes.Assign( "Eat" );

    if ( ( S14_BGSProcedureEat & 1 ) == 0 )
    {
        S14_BGSProcedureEat |= 1;
        void* self = new ( &autoRegBGSProcedureEat )
            AutoRegisterFactory<ProcedureEatCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->pTable, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureEat ) AutoRegisterCreator<BGSProcedureEat, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureEat_InitSDM_autoRegBGSProcedureEat );
    }
}
}   // namespace ns_BGSProcedureEat_InitSDM

// @f4 0x1406cbf20  shared/ai/BGSProcedureEat.cpp:405
namespace ns_BGSProcedureEatExecState_dtor {
struct BGSProcedureEatExecState
{
	void** pVtable;
	unsigned __int64 pTargetFoodObject;
};
extern void* IProcedureTreeExecState_vftable[];

void BGSProcedureEatExecState_dtor(BGSProcedureEatExecState* apThis)
{
	apThis->pTargetFoodObject = 0;
	apThis->pVtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureEatExecState_dtor

// @f4 0x1406cbf40  shared/ai/BGSProcedureEat.cpp:413
struct Container
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

void AIProcess_StopCurrentIdle(void* item, Container* container, int index, bool flag);
void AIProcess_SetEating(void* item, int index);

void BGSProcedureEatExecState_CleanUp(void* object, Container* const& containerRef)
{
    Container* ractor = containerRef;
    void* pproc = ractor->unknown300;
    if (pproc != NULL)
    {
        AIProcess_StopCurrentIdle(pproc, ractor, 0, true);
        AIProcess_SetEating(pproc, 0);
    }
}

// @f4 0x1406cbf80  shared/ai/BGSProcedureEat.cpp:434
void BGSProcedureEatExecState_RecycleChildren(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x1406cbf90  shared/ai/BGSProcedureEat.cpp:364
namespace ns_BGSProcedureEatExecState_Init {
struct BGSProcedureEatExecState;

struct BGSProcedureEatExecState
{
	char pad00[0x8];
	unsigned __int64 pTargetFoodObject;
	unsigned int uiTargetFoodType;
	unsigned char bAteRealFood;
	unsigned char bCreateFakeFood;
    void Init(bool auiArg1);
};

void BGSProcedureEatExecState::Init(bool abCreateFakeFood)
{
	bAteRealFood = 0;
	bCreateFakeFood = (unsigned char)abCreateFakeFood;
	pTargetFoodObject = 0;
	uiTargetFoodType = 0xf;
}
}   // namespace ns_BGSProcedureEatExecState_Init

// @f4 0x1406cbfb0  shared/ai/BGSProcedureEat.cpp:198
int32_t Actor_GetProcessLevel(void *object);
void BGSProcedureEatExecState_ProcessHigh(void *object, void *input);
void BGSProcessContext_SetNodeSucceeded(void *input);

void BGSProcedureEatExecState_Process(void *object, layout::BGSProcessContext* arContext) {
  layout::BGSProcessParams* root = reinterpret_cast<layout::BGSProcessParams*>(arContext->rParams);
  void *nested = root->rProcessingActor;
  int32_t status = Actor_GetProcessLevel(nested);
  switch (status) {
  case 0:
  case 1:
    BGSProcedureEatExecState_ProcessHigh(object, arContext);
    break;
  case 2:
  case 3:
    BGSProcessContext_SetNodeSucceeded(arContext);
    break;
  default:
    break;
  }
}

// @f4 0x1406cc010  shared/ai/BGSProcedureEat.cpp:377
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* data, uint32_t a);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
};

struct Buf {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void BGSProcedureEatExecState_SaveGame(Cls* self, Buf* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, self->unk08, 0);

    uint32_t edi = apSaveGameBuffer->iBufferPosition + 4;
    uint32_t ebp = self->unk10;
    if (edi > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = ebp;
    apSaveGameBuffer->iBufferPosition = edi;

    uint8_t b1 = self->unk14;
    ++edi;
    if (edi > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = b1;
    apSaveGameBuffer->iBufferPosition = edi;

    uint8_t b2 = self->unk15;
    ++edi;
    if (edi > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
    }
    apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = b2;
    apSaveGameBuffer->iBufferPosition = edi;
}

// @f4 0x1406cc0c0  shared/ai/BGSProcedureEat.cpp:387
namespace ns_BGSProcedureEatExecState_LoadGame {
class BGSLoadFormBuffer;

class TESBoundObject : public TESForm
{
};

struct BGSProcedureEatExecState {
    void* vtable;
    TESBoundObject* food;
    uint32_t count;
    bool started;
    bool finished;

    void LoadGame(BGSLoadFormBuffer* buffer);
};

void BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);

inline TESForm* ReadFormFromBuffer(BGSLoadFormBuffer* buffer)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    return TESForm_GetFormByNumericID(formID);
}

// src: RTTI (BGSProcedureEatExecState vtable slot 7; reads the saved food form and state fields)
void BGSProcedureEatExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    food = dynamic_cast<TESBoundObject*>(ReadFormFromBuffer(apLoadGameBuffer));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &count, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &started, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &finished, 1, 1);
}
}   // namespace ns_BGSProcedureEatExecState_LoadGame

// @f4 0x1406cc170  shared/ai/BGSProcedureEat.cpp:397
// src: RTTI .?AVBGSProcedureEatExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEatExecState {
public:
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureEatExecState::InitLoadGame()
{
}

// @f4 0x1406cc4e0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureEat_lambda_a9777aed_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureEat_lambda_a9777aed_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEat_lambda_a9777aed_operator_call

// @f4 0x1406cc510  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureEat_lambda_1472332c_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureEat_lambda_1472332c_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEat_lambda_1472332c_operator_call

// @f4 0x1406cc530  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSProcedureEat_lambda_ab951320_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1406cc560  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSProcedureEat_lambda_ab951320_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1406cc5b0  shared/ai/BGSProcedureEat.cpp:312
namespace ns_BGSProcedureEat_lambda_1f523da6_operator_call {
struct Inner {
    void* unk00;
    uint64_t key;
};

struct Outer {
    Inner* __this;
    uint8_t* bfoundItem;
};

uint8_t TESPackage_FormMatchesPackageObjectType(uint64_t value, int kind);

bool BGSProcedureEat_lambda_1f523da6_operator_call(Outer* obj, BGSInventoryItem* arItem)
{
    Inner* inner = obj->__this;
    if (inner->key && reinterpret_cast<uint64_t>(arItem->pObject) == inner->key || !inner->key && TESPackage_FormMatchesPackageObjectType(reinterpret_cast<uint64_t>(arItem->pObject), *(int*)((uint8_t*)inner + 0x10)))
        *obj->bfoundItem = 1;
    return *obj->bfoundItem == 0;
}
}   // namespace ns_BGSProcedureEat_lambda_1f523da6_operator_call

// @f4 0x1406cc600  shared/ai/BGSProcedureEat.cpp:442
namespace ns_UnitTestBGSProcedureEat {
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

struct BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr {
    const char* Key;
    Val* Value;
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* pNext;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct BSTFactoryManager {
    uint8_t unk00[0x0c];
    uint32_t Factories_uiSize;
    uint32_t Factories_uiFree;
    uint32_t Factories_uiLastFree;
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* Factories_pTerminator;
    uint8_t unk20[0x1820 - 0x20];
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* Factories_pTable;

    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* Find(uint32_t h, const BSFixedString& key) {
        BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* res = 0;
        if (Factories_pTable) {
            BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* cur = &Factories_pTable[h & (Factories_uiSize - 1)];
            if (cur && cur->pNext) {
                do {
                    if (cur->Key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->pNext;
                } while (cur && cur != Factories_pTerminator);
            }
        }
        return res;
    }
};

extern "C" BSTFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    BSTFactoryManager* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* found = tbl->Find(h, k);
    if (found && found->Value) {
        Obj* obj = found->Value->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureEat

// @f4 0x1406cc6c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureEat_lambda_7a471d4e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureEat_lambda_7a471d4e_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureEat_lambda_7a471d4e_operator_call

// @f4 0x1406cc740  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureEat_lambda_fc9b0d25_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureEat_lambda_fc9b0d25_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureEat_lambda_fc9b0d25_operator_call

// @f4 0x1406cc7c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureEat_lambda_7cc675f7_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureEat_lambda_7cc675f7_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureEat_lambda_7cc675f7_operator_call

// @f4 0x1406cc870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEat_lambda_850d2132_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureEat_lambda_850d2132_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureEat_lambda_850d2132_operator_call

// @f4 0x1406cc890  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEat_lambda_850d2132_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureEat_lambda_850d2132_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureEat_lambda_850d2132_helper_func_cdecl

// @f4 0x1406cc8e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEat_lambda_a4078916_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSProcedureEat_lambda_a4078916_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSProcedureEat_lambda_a4078916_operator_call

// @f4 0x1406cc930  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEat_lambda_a4078916_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureEat_lambda_a4078916_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureEat_lambda_a4078916_helper_func_cdecl

// @f4 0x1406cc990  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEat_lambda_150bdeea_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};



extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureEat_lambda_150bdeea_operator_call(void* unused, Record** aHandle)
{
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSProcedureEat_lambda_150bdeea_operator_call

// @f4 0x1406cc9e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEat_lambda_150bdeea_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureEat_lambda_150bdeea_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureEat_lambda_150bdeea_helper_func_cdecl

// @f4 0x1406cca60  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureEat_lambda_cedc862b_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureEat_lambda_cedc862b_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEat_lambda_cedc862b_operator_call

// @f4 0x1406ccaa0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureEat_lambda_e5bbe01a_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureEat_lambda_e5bbe01a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEat_lambda_e5bbe01a_operator_call

// @f4 0x1406ccae0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_BGSProcedureEat_lambda_c57f90ee_operator_call {
// addr: 0x1406ccae0
// src: public symbols, PC_PDB_2019 0x1406ccae0

class TESForm;

enum PACKAGE_OBJECT_TYPE
{
    PACKAGE_OBJECT_TYPE_NONE = 0
};

bool TESPackage_FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);

struct BGSInventoryItem_Stack
{
    char pad00[0x20];
    unsigned int uiCount;
};

struct BGSInventoryItem
{
    TESForm* pObject;
    BGSInventoryItem_Stack* spStackData;
};

struct BGSProcedureEatExecState
{
    void* pUnk00;
    TESForm* pTargetFoodObject;
    PACKAGE_OBJECT_TYPE uiTargetFoodType;
};

struct ContainerObject
{
    unsigned int i_count;
    TESForm* pObj;
};

struct EatMatchFunctor
{
    BGSProcedureEatExecState* __this;
    bool* bfoundItem;
};

struct EatContainerFunctor
{
    BGSInventoryItem* ritem;
    EatMatchFunctor* arFunctor;
};

unsigned int BGSProcedureEat_lambda_c57f90ee_operator_call(EatContainerFunctor* apThis, ContainerObject* apContObj)
{
    unsigned int uiResult = 1;
    if (apContObj) {
        BGSInventoryItem* pItem = apThis->ritem;
        unsigned int uiCount = apContObj->i_count;
        pItem->pObject = apContObj->pObj;
        if (pItem->spStackData)
            pItem->spStackData->uiCount = uiCount < uiResult ? uiResult : uiCount;
        BGSInventoryItem* pItem2 = apThis->ritem;
        EatMatchFunctor* pMatch = apThis->arFunctor;
        BGSProcedureEatExecState* pTarget = pMatch->__this;
        if ((pTarget->pTargetFoodObject && pItem2->pObject == pTarget->pTargetFoodObject) || (!pTarget->pTargetFoodObject && TESPackage_FormMatchesPackageObjectType(pItem2->pObject, pTarget->uiTargetFoodType)))
            *pMatch->bfoundItem = true;
        uiResult = !*pMatch->bfoundItem;
    }
    return uiResult;
}
}   // namespace ns_BGSProcedureEat_lambda_c57f90ee_operator_call

// @f4 0x1406ccb90  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureEat_lambda_75fb3ff4_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureEat_lambda_75fb3ff4_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEat_lambda_75fb3ff4_operator_call

// @f4 0x1406ccbc0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6 {
class TESForm;
bool TESPackage_FormMatchesPackageObjectType(TESForm* form, uint32_t id);

struct Entry {
    TESForm* form;
    uint64_t unk08;
};

struct BGSProcedureEatExecState {
    uint64_t unk00;
    TESForm* form;
    uint32_t id;
};

struct FindVisitor {
    __forceinline uint32_t operator()(const Entry& entry) const {
        BGSProcedureEatExecState* current = target;
        if ((current->form && entry.form == current->form) || (!current->form && TESPackage_FormMatchesPackageObjectType(entry.form, current->id))) {
            *found = true;
        }
        return *found == false;
    }

    BGSProcedureEatExecState* target;
    bool* found;
};

struct EntryArray {
    __forceinline Entry* begin() {
        return size == 0 ? 0 : data;
    }
    __forceinline Entry* end() {
        return size == 0 ? 0 : data + size;
    }

    uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6(FindVisitor& visitor);

    Entry* data;
    uint64_t capacity;
    uint32_t size;
};

// Visits every entry until the visitor stops.
uint32_t EntryArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6(FindVisitor& functor) {
    uint32_t result = 1;
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6

// @f4 0x1406ccc70  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_1f523da6 {

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLocker
{
    explicit ReadLocker(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    ReadWriteLock* lock;
};

struct EntryVisitor;

// Table of entries guarded by a read/write lock.
struct BGSInventoryList
{
    uint8_t headerData[0x58];
    uint8_t entries[0x20];  // 0x58
    ReadWriteLock RWLock;     // 0x78

    void BGSInventoryList_ForEach_lambda_1f523da6(EntryVisitor* visitor);
};

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6(void* entries, EntryVisitor* visitor) throw();

// Visits the entries while holding the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_1f523da6(EntryVisitor* arFunctor)
{
    ReadLocker locker(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f523da6(entries, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_1f523da6

// @f4 0x1406cccc0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_c57f90ee {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

enum PACKAGE_OBJECT_TYPE {};

class TESPackage {
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
};

struct ContainerObject {
    unsigned int i_count;
    TESForm* pObj;
};


class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);
};

struct PackageObjectData {
    uint64_t pad0;
    TESForm* pForm;
    PACKAGE_OBJECT_TYPE eObjectType;
};

struct InventoryEntryStack {
    uint8_t pad0[0x20];
    unsigned int uiCount;
};

struct InventoryItemEntry {
    TESForm* pObject;
    InventoryEntryStack* pStack;
};

struct EatObjectMatchFunc {
    PackageObjectData* pData;
    bool* pbFound;

    BSContainer::ForEachResult operator()(const InventoryItemEntry& arItem) const {
        if ((pData->pForm && arItem.pObject == pData->pForm) ||
            (!pData->pForm && TESPackage::FormMatchesPackageObjectType(arItem.pObject, pData->eObjectType))) {
            *pbFound = true;
        }
        return *pbFound ? BSContainer::Stop : BSContainer::Continue;
    }
};

struct EatContainerObjectFunc {
    InventoryItemEntry* pItem;
    const EatObjectMatchFunc* pInnerFunc;

    BSContainer::ForEachResult operator()(ContainerObject* apObj) const {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObj) {
            unsigned int uiCount = apObj->i_count;
            InventoryItemEntry* pEntry = pItem;
            pEntry->pObject = apObj->pObj;
            if (pEntry->pStack) {
                pEntry->pStack->uiCount = (uiCount < 1u) ? 1u : uiCount;
            }
            eResult = (*pInnerFunc)(*pItem);
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x1406cccc0
template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        eresult = arFunc(pContainerObjectsA[i]);
        if (eresult != BSContainer::Continue) {
            i = uiNumContainerObjects;
        }
    }
    return eresult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<EatContainerObjectFunc>(
    const EatContainerObjectFunc& arFunc);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c57f90ee

// @f4 0x1406cce20  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureEat {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BGSProcedureEat[];
extern const void* const AutoRegisterCreator_vftable_BGSProcedureEat[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_BGSProcedureEat(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_BGSProcedureEat(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BGSProcedureEat;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSTSingletonImplicit_QInstance_IProcedure()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_BGSProcedureEat;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureEat

// @f4 0x1406cce70  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureEat {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureEat;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureEat(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureEat;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureEat

// @f4 0x1406ccec0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEatParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureEatParamTypes[];  // src: RTTI (the template argument)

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
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  Parameters;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEatParamTypes_ctor

// @f4 0x1406ccf20  shared/ai/BGSProcedureEat.h:50
namespace ns_BGSProcedureEat_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureEat)



void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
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
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureEat : public BGSProcedureBase
{
public:
    BGSProcedureEat();
};

BGSProcedureEat::BGSProcedureEat()
{
}
}   // namespace ns_BGSProcedureEat_ctor

// @f4 0x1406ccfc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureEat {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* IBSTCreator_IProcedure_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ProcedureCreator
{
    const void* const* dispatchTable;
};

ProcedureCreator* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureEat(ProcedureCreator* creator, uint32_t deletionFlags)
{
    creator->dispatchTable = IBSTCreator_IProcedure_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureEat

// @f4 0x1406cd010
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureEat {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureEat(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureEat

// @f4 0x1406cd060
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureEatParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureEatParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureEatParamTypes

// @f4 0x1406cd0c0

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
//   BSTDerivedCreator<BGSProcedureEat, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureEat_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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

// @f4 0x1406cd110
namespace ns_BGSProcedureEat_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureEat, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureEat
{
public:
	virtual ~BGSProcedureEat() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureEat_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureEat::BGSProcedureEat_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureEat::~BGSProcedureEat();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureEat_scalar_deleting_dtor

// @f4 0x1406cd210  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureEat_IProcedure_Destroy(void*, IProcedure* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406cd230  shared/ai/BGSProcedureEat.h:54
namespace ns_BGSProcedureEat_GetCanSucceed {
// src: RTTI .?AVBGSProcedureEat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEat {
public:
    virtual uint32_t BGSProcedureEat_GetNumParamsExpected();  // vtable slot 17
    virtual bool GetCanSucceed();  // vtable slot 21
};

// Always answers false for this class.
bool BGSProcedureEat::GetCanSucceed()
{
    return false;
}
}   // namespace ns_BGSProcedureEat_GetCanSucceed

// @f4 0x1406cd240  game/ai/AIProcess.h:767
namespace ns_AIProcess_GetItemBeingUsed {
class TESBoundObject;
struct AIProcess {
    char m_pad_0x0[0xa8];
    TESBoundObject* pItemBeingUsed;
    TESBoundObject* GetItemBeingUsed();
};

TESBoundObject* AIProcess::GetItemBeingUsed() { return pItemBeingUsed; }
}   // namespace ns_AIProcess_GetItemBeingUsed

// @f4 0x1406cd250  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureEatParamTypes {
extern const BGSProcedureParamInfo kProcedureEatParamTypes[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureEatParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureEatParamTypes[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureEatParamTypes

// @f4 0x1406cd270  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureEatParamTypes {
extern const BGSProcedureParamInfo kProcedureEatParamTypes[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureEatParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureEatParamTypes[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureEatParamTypes

// @f4 0x1406cd290  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureEatParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureEatParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureEatParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406cd2b0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureEatParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureEatParamTypes: calls GetTypeName of the object in entry a_index of the table kProcedureEatParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureEatParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureEatParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureEatParamTypes(uint32_t iparamIndex)
{
    kProcedureEatParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureEatParamTypes

// @f4 0x1406cd2d0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEatParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureEatParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEatParamTypes_QType

// @f4 0x1406cd2e0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEatParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureEatParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEatParamTypes_QTypeS

// @f4 0x142a59060  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEat();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEat() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEat);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEat

// @f4 0x142a59090  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureEat(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a590a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEat {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEat;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEat(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEat

// @f4 0x142a590b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEat {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEat;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEat(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEat

// @f4 0x142a590c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEat {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEat;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEat(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEat

// @f4 0x142a590d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEat {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEat;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEat(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEat

// @f4 0x142a590e0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureEat {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureEat();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureEat() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureEat);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureEat

// @f4 0x142a59100  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEat {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEat();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEat() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEat);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEat

// @f4 0x142a59120  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureEat {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureEat();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureEat() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureEat);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureEat

// @f4 0x142a59140  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureEat {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureEat();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureEat() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureEat

// @f4 0x142a59160  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureEat {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureEat();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureActivateExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureEat() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureEat

// @f4 0x142a59180  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEat {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEat();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEat() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEat

// @f4 0x142a591a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName();
extern uint64_t BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName

// @f4 0x142a591c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEat {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEat();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEat() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEat

// @f4 0x142a591e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEat {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEat();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEat()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEat

// @f4 0x142a59200  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEat {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEat();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEat()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEat

// @f4 0x142a59220  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEat {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEat();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEat()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEat

// @f4 0x142a59240  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEat {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEat();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEat()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEat

// @f4 0x142a59260  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEat {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEat();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEat()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEat

// @f4 0x142a59280  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEat {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEat();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEat()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEat

// @f4 0x142a592a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEat {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEat();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEat()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEat

// @f4 0x142a592c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEat {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEat();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEat()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEat);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEat

// @f4 0x142a592e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureEat {
extern float DEG_1_BGSProcedureEat;
extern float DEG_15_BGSProcedureEat;

void init_DEG_15_BGSProcedureEat()
{
	DEG_15_BGSProcedureEat = 15.0f * DEG_1_BGSProcedureEat;
}
}   // namespace ns_init_DEG_15_BGSProcedureEat

// @f4 0x142a59300  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureEat {
extern float DEG_TO_RAD_BGSProcedureEat;
extern float DEG_1_BGSProcedureEat;

void init_DEG_1_BGSProcedureEat()
{
    DEG_1_BGSProcedureEat = DEG_TO_RAD_BGSProcedureEat;
}
}   // namespace ns_init_DEG_1_BGSProcedureEat

// @f4 0x142a59320  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureEat[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureEat()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureEat, 0);
}

// @f4 0x142a59330  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSProcedureEat;
extern float fBS2HkScaleSC_BGSProcedureEat;

void init_bhkConvert_fBS2HkScaleSC_BGSProcedureEat()
{
    fBS2HkScaleSC_BGSProcedureEat = 1.0f / fHk2BSScaleSC_BGSProcedureEat;
}

// @f4 0x142a59350  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureEat {
extern float DEG_15_BGSProcedureEat;
extern float fMaxAngleToConsiderForwardC_BGSProcedureEat;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureEat()
{
    fMaxAngleToConsiderForwardC_BGSProcedureEat = DEG_15_BGSProcedureEat;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureEat

// @f4 0x142a59370  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEat {
extern float DEG_15_BGSProcedureEat;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEat;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEat()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEat = DEG_15_BGSProcedureEat;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEat

// @f4 0x142a59390  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureEat {
extern float DEG_1_BGSProcedureEat;
extern float fSmallAngleS_BGSProcedureEat;

void init_Movement_Constants_fSmallAngleS_BGSProcedureEat()
{
    fSmallAngleS_BGSProcedureEat = DEG_1_BGSProcedureEat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureEat

// @f4 0x142a593b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureEat {
extern float DEG_1_BGSProcedureEat;
extern float fSmallAngleSpeedS_BGSProcedureEat;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureEat()
{
    fSmallAngleSpeedS_BGSProcedureEat = DEG_1_BGSProcedureEat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureEat

// @f4 0x142a593d0  shared/ai/BGSProcedureEat.cpp:74
namespace ns_init_kProcedureEatParamTypes {
extern const char* kProcedureEatParamTypes_1_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector[];
extern unsigned char kProcedureEatParamTypes_0_bRequired;
extern unsigned char kProcedureEatParamTypes_1_bRequired;
extern void* kProcedureEatParamTypes_0_pTypeCheck;
extern void* kProcedureEatParamTypes_1_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector();

void init_kProcedureEatParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    kProcedureEatParamTypes_0_bRequired = 0;
    kProcedureEatParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
    kProcedureEatParamTypes_1_pParamName = "CreateFakeFood";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureEatParamTypes_1_bRequired = 0;
    kProcedureEatParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_init_kProcedureEatParamTypes

// @f4 0x142a59470  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureEat {
extern float fBS2HkScaleSC_BGSProcedureEat;
extern float vBS2HkScaleSC_BGSProcedureEat;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureEat;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureEat;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureEat()
{
	vBS2HkScaleSC_BGSProcedureEat = fBS2HkScaleSC_BGSProcedureEat;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureEat = fBS2HkScaleSC_BGSProcedureEat;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureEat = fBS2HkScaleSC_BGSProcedureEat;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureEat

// @f4 0x142a594a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureEat {
extern float fHk2BSScaleSC_BGSProcedureEat;
extern float vHk2BSScaleSC_BGSProcedureEat;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureEat;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureEat;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureEat()
{
	vHk2BSScaleSC_BGSProcedureEat = fHk2BSScaleSC_BGSProcedureEat;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureEat = fHk2BSScaleSC_BGSProcedureEat;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureEat = fHk2BSScaleSC_BGSProcedureEat;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureEat

// @f4 0x142bb9890
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bb98f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEat {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEat

// @f4 0x142bb9900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEat {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEat

// @f4 0x142bb9910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEat {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEat

// @f4 0x142bb9920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEat {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEat

// @f4 0x142bb9930
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureActivateParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureEat() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureEat

// @f4 0x142bb9940
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEat() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEat

// @f4 0x142bb9950
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEatParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureEat() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureEat

// @f4 0x142bb9960
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName'

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureEat

// @f4 0x142bb9970
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureEat

// @f4 0x142bb9980
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEat

// @f4 0x142bb9990
namespace ns_atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bb99a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEat

// @f4 0x142bb99b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEat

// @f4 0x142bb99c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEat

// @f4 0x142bb99d0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEat

// @f4 0x142bb99e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEat

// @f4 0x142bb99f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEat

// @f4 0x142bb9a00
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEat

// @f4 0x142bb9a10
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEat

// @f4 0x142bb9a20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEat {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEat() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEat

// @f4 0x142bb9a30
namespace ns_atexit_BGSProcedureEat_InitSDM_autoRegBGSProcedureEat {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'BGSProcedureEat::InitSDM::autoRegBGSProcedureEat'

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureEat;

void atexit_BGSProcedureEat_InitSDM_autoRegBGSProcedureEat()
{
    autoRegBGSProcedureEat = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureEat_InitSDM_autoRegBGSProcedureEat
