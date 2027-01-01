// Functions of shared/ai/BGSProcedureWait in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "shared/BGSNamedPackageData.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/Collector.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ManagedObject.h"
#include "shared/Member8_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/BGSPackageDataList.h"
#include "ActorPackage.h"
#include "shared/Form.h"
#include "BSFixedString.h"
#include "AIProcess.h"
#include "types/IVisitProcedures.h"
#include "enums/BSContainer.h"
#include "enums/PROCESS_TYPE.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140713f50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureWait_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureWait_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSProcedureWait_lambda_3917b636_operator_call

// @f4 0x140713fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWait_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureWait_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureWait_lambda_4b841932_operator_call

// @f4 0x140713ff0  shared/ai/BGSProcedureWait.cpp:45
namespace ns_BGSProcedureWait_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureWait@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWait {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureWait_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureWait::GetNumParamsExpected()
{
    return 2;
}
}   // namespace ns_BGSProcedureWait_GetNumParamsExpected

// @f4 0x140714000  shared/ai/BGSProcedureWait.cpp:66
namespace ns_BGSProcedureWait_Process {

class Actor;
extern "C" int Actor_GetProcessLevel(const Actor* actor);

class Actor {
public:
    AIProcess* GetProcess() const { return pCurrentProcess; }
    int GetProcessLevel() const { return Actor_GetProcessLevel(this); }
    bool GetMoving() const;
    void StopMoving(float speed);

private:
    char actorFields[0x300];
    AIProcess* pCurrentProcess;
};

class TESQuest;

class BGSProcessParams {
public:
    Actor& actor;
    TESQuest* quest;
    BGSPackageDataList& packageData;
    ActorPackage& actorPackage;
    IVisitProcedures& visitor;
    float deltaTime;
};

class BGSProcedureWaitExecState : public IProcedureTreeExecState {
public:
    float remainingTime;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();

    const BGSProcessParams& rParams;
    IProcedureTreeExecState* rExecState;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData> {
public:
    float GetValue() const { return value; }

private:
    float value;
};

void* PackageDataArray_GetAt(void* parameters, unsigned int index, void* packageData);

class BGSProcedureBase : public IProcedure {
protected:
    template <class T> const T* GetParam(const BGSPackageDataList& packageData, unsigned int index) const
    {
        return static_cast<const T*>(static_cast<const IPackageData*>(PackageDataArray_GetAt(
            const_cast<ParameterArray*>(&parameters), index, const_cast<BGSPackageDataList*>(&packageData))));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool usesPackageDataIDs;
    };
    ParameterArray parameters;
};

class BGSProcedureWait : public BGSProcedureBase {
public:
    virtual void Process(BGSProcessContext& context) const;

private:
    enum { kWaitDuration, kStopMoving };
};


// src: PC_PDB_2019 0x140714000
void BGSProcedureWait::Process(BGSProcessContext& arContext) const
{
    Actor& ractor = arContext.rParams.actor;
    AIProcess* pproc = ractor.GetProcess();
    if (pproc) {
        const float felapsedTime = ractor.GetProcessLevel() == PROCESS_TYPE_HIGH ? arContext.rParams.deltaTime : pproc->GetTimeDelta();
        BGSProcedureWaitExecState& execState = static_cast<BGSProcedureWaitExecState&>(*arContext.rExecState);
        if (execState.remainingTime < 0.0f) {
            const BGSPackageDataFloat* duration =
                GetParam<BGSPackageDataFloat>(arContext.rParams.packageData, kWaitDuration);
            execState.remainingTime = duration ? duration->GetValue() : 10.0f;
        }

        const BGSPackageDataBool* stop = GetParam<BGSPackageDataBool>(arContext.rParams.packageData, kStopMoving);
        if (stop && stop->GetValue() && ractor.GetMoving())
            ractor.StopMoving(1.0f);

        if (execState.remainingTime > 0.0f) {
            execState.remainingTime -= felapsedTime;
            if (!(execState.remainingTime > 0.0f))
                arContext.SetNodeSucceeded();
        }
    }
}
}   // namespace ns_BGSProcedureWait_Process

// @f4 0x140714120  shared/ai/BGSProcedureWait.cpp:52
namespace ns_BGSProcedureWait_InitSDM {
class BGSProcedureWait; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureWait, IProcedure>         ProcedureWaitCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;
extern "C" uint64_t      autoRegBGSProcedureWait;
extern "C" uint32_t      S14_BGSProcedureWait;
extern "C" void          atexit_BGSProcedureWait_InitSDM_autoRegBGSProcedureWait();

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

void RegisterProcedureWaitFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes.Assign( "Wait" );

    if ( ( S14_BGSProcedureWait & 1 ) == 0 )
    {
        S14_BGSProcedureWait |= 1;
        void* self = new ( &autoRegBGSProcedureWait )
            AutoRegisterFactory<ProcedureWaitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->pTable, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureWait ) AutoRegisterCreator<BGSProcedureWait, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureWait_InitSDM_autoRegBGSProcedureWait );
    }
}
}   // namespace ns_BGSProcedureWait_InitSDM

// @f4 0x140714250  shared/ai/BGSProcedureWait.cpp:169
extern void* IProcedureTreeExecState_vftable[];

void BGSProcedureWaitExecState_dtor(void** apObject)
{
	*apObject = IProcedureTreeExecState_vftable;
}

// @f4 0x140714270  shared/ai/BGSProcedureWait.cpp:176
namespace ns_BGSProcedureWaitExecState_RecycleChildren {
// src: RTTI .?AVBGSProcedureWaitExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWaitExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureWaitExecState::RecycleChildren()
{
}
}   // namespace ns_BGSProcedureWaitExecState_RecycleChildren

// @f4 0x140714280  shared/ai/BGSProcedureWait.cpp:148
struct BGSSaveFormBuffer;

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);

// Growable byte buffer that values are appended to.
struct BGSSaveFormBuffer
{
    void* header;
    uint8_t* Buffer;      // 0x08
    uint32_t iBufferSize;  // 0x10
    uint32_t iBufferPosition;      // 0x14

    template <class T>
    void Write(T value)
    {
        uint32_t newSize = iBufferPosition + sizeof(T);
        if (newSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newSize);
        *reinterpret_cast<T*>(Buffer + iBufferPosition) = value;
        iBufferPosition = newSize;
    }
};

// Execution state of a procedure's wait step.
struct WaitExecState
{
    void* vtable;
    float remainingTime;  // 0x08

    void BGSProcedureWaitExecState_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves the remaining wait time.
void WaitExecState::BGSProcedureWaitExecState_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(remainingTime);
}

// @f4 0x1407142e0  shared/ai/BGSProcedureWait.cpp:155
namespace ns_BGSProcedureWaitExecState_LoadGame {
struct BGSProcedureWaitExecState;

struct BGSProcedureWaitExecState
{
	char pad00[0x8];
	Member8_Object k8;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSProcedureWaitExecState_LoadGame(BGSProcedureWaitExecState* apThis, unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k8, 4, 4);
}
}   // namespace ns_BGSProcedureWaitExecState_LoadGame

// @f4 0x140714300  shared/ai/BGSProcedureWait.cpp:162
namespace ns_BGSProcedureWaitExecState_InitLoadGame {
// src: RTTI .?AVBGSProcedureWaitExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWaitExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureWaitExecState::InitLoadGame()
{
}
}   // namespace ns_BGSProcedureWaitExecState_InitLoadGame

// @f4 0x140714310  game/ai/AIProcess.h:1380
void* BGSProcedureWait_lambda_1366e525_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140714320  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureWait_lambda_1366e525_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t BGSProcedureWait_lambda_1366e525_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSProcedureWait_lambda_1366e525_operator_call

// @f4 0x140714350  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureWait_lambda_d02df493_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t BGSProcedureWait_lambda_d02df493_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSProcedureWait_lambda_d02df493_operator_call

// @f4 0x140714370  shared/ai/BGSProcedureWait.cpp:183
namespace ns_UnitTestBGSProcedureWait {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureWait

// @f4 0x140714430  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureWait_lambda_13f3f90c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureWait_lambda_13f3f90c_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureWait_lambda_13f3f90c_operator_call

// @f4 0x1407144b0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureWait_lambda_b426eaae_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, value->pEntry, *key);
    }
    return false;
}

// @f4 0x140714560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWait_lambda_0689f71b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureWait_lambda_0689f71b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureWait_lambda_0689f71b_operator_call

// @f4 0x140714580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWait_lambda_0689f71b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureWait_lambda_0689f71b_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureWait_lambda_0689f71b_helper_func_cdecl

// @f4 0x1407145d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWait_lambda_c60015e1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureWait_lambda_c60015e1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureWait_lambda_c60015e1_operator_call

// @f4 0x140714620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureWait_lambda_c60015e1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureWait_lambda_c60015e1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureWait_lambda_c60015e1_helper_func_cdecl

// @f4 0x1407146a0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureWait_lambda_bee8ed7b_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t BGSProcedureWait_lambda_bee8ed7b_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureWait_lambda_bee8ed7b_operator_call

// @f4 0x1407146e0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureWait_lambda_d9b91817_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureWait_lambda_d9b91817_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureWait_lambda_d9b91817_operator_call

// @f4 0x140714720  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureWait_lambda_3b8562a6_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSProcedureWait_lambda_3b8562a6_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSProcedureWait_lambda_3b8562a6_operator_call

// @f4 0x140714750  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureWait {
class BGSProcedureWait;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureWait, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureWait, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureWait

// @f4 0x1407147a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureWait {
class BGSProcedureWait;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWait, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IProcedure>* creator = this;
    BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureWait

// @f4 0x1407147f0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWaitParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureWaitParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWaitParamTypes_ctor

// @f4 0x140714850  shared/ai/BGSProcedureWait.h:47
namespace ns_BGSProcedureWait_ctor {
struct SpinLock { uint32_t owner; uint32_t depth; };
struct ConditionList { void* pBuffer; uint32_t iAllocSize; };
ConditionList* BSTArrayHeapAllocator_ctor(ConditionList* conditions);
SpinLock* BSTArrayBase_ctor(SpinLock* lock);
struct ParameterArray
{
    ConditionList ParametersA;
    SpinLock lock;
    bool bPointerMode;
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&ParametersA);
        BSTArrayBase_ctor(&lock);
        bPointerMode = false;
    }
};
class BGSPackageFlagOverrides;
class BGSProcedureBase
{
public:
    virtual void Execute();
    BGSProcedureBase() : elapsed(0), target(0) {}

private:
    ParameterArray conditions;
    uint32_t elapsed;
    BGSPackageFlagOverrides* target;
};

class BGSProcedureWait : public BGSProcedureBase
{
public:
    virtual void Execute();
    BGSProcedureWait() {}
    BGSProcedureWait* BGSProcedureWait_ctor();
};

BGSProcedureWait* BGSProcedureWait::BGSProcedureWait_ctor()
{
    this->BGSProcedureWait::BGSProcedureWait();
    return this;
}
}   // namespace ns_BGSProcedureWait_ctor

// @f4 0x1407148f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureWait {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureWait(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureWait

// @f4 0x140714940
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureWait {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureWait(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureWait

// @f4 0x140714990
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureWaitParamTypes(void* apArg1, int apArg2)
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

// @f4 0x1407149f0
namespace ns_BSTDerivedCreator_BGSProcedureWait_IProcedure_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_BGSProcedureWait_IProcedure_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureWait_IProcedure_scalar_deleting_dtor

// @f4 0x140714a40
namespace ns_BGSProcedureWait_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureWait, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureWait
{
public:
	virtual ~BGSProcedureWait() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureWait_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureWait::BGSProcedureWait_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureWait::~BGSProcedureWait();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureWait_scalar_deleting_dtor

// @f4 0x140714b40  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureWait_IProcedure_Destroy(void*, IProcedure* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140714b60  shared/ai/BGSProcedureWait.h:54
namespace ns_BGSProcedureWait_GetMentalOnly {
class BGSProcedureWait;

bool BGSProcedureWait_GetMentalOnly(const BGSProcedureWait*)
{
    return true;
}
}   // namespace ns_BGSProcedureWait_GetMentalOnly

// @f4 0x140714b70  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureWaitParamTypes {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b kProcedureWaitParamTypes_0_bRequired[];

unsigned char BGSProcedureTyped_GetParamRequired_kProcedureWaitParamTypes(void* apThis, unsigned int iparamIndex)
{
	return kProcedureWaitParamTypes_0_bRequired[iparamIndex].ucValue;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureWaitParamTypes

// @f4 0x140714b90  shared/ai/BGSProcedure.h:342
extern "C" char kProcedureWaitParamTypes[];

void* BGSProcedureTyped_QExpectedParamName_kProcedureWaitParamTypes(void* self, unsigned i) { return *(void**)(kProcedureWaitParamTypes + (unsigned __int64)i * 24); }

// @f4 0x140714bb0  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureWaitParamTypes {
extern "C" char kProcedureWaitParamTypes_0_pTypeCheck[];

void* BGSProcedureTyped_QExpectedParamType_kProcedureWaitParamTypes(void* self, unsigned iparamIndex) { return *(void**)(kProcedureWaitParamTypes_0_pTypeCheck + (unsigned __int64)iparamIndex * 24); }
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureWaitParamTypes

// @f4 0x140714bd0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureWaitParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureWaitParamTypes: calls GetTypeName of the object in entry a_index of the table kProcedureWaitParamTypes_0_pTypeCheck.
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

extern Entry kProcedureWaitParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureWaitParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureWaitParamTypes(uint32_t iparamIndex)
{
    kProcedureWaitParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureWaitParamTypes

// @f4 0x140714bf0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWaitParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureWaitParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWaitParamTypes_QType

// @f4 0x140714c00  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWaitParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureWaitParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureWaitParamTypes_QTypeS

// @f4 0x142a61bb0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWait();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWait() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureWait);
}

// @f4 0x142a61be0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureWait()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a61bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWait {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWait();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWait()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWait);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWait

// @f4 0x142a61c00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWait {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWait();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWait()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWait);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWait

// @f4 0x142a61c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWait {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWait();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWait()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWait);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWait

// @f4 0x142a61c20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWait {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWait();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWait()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWait);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWait

// @f4 0x142a61c30  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWait);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWait

// @f4 0x142a61c50  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSProcedureWait);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSProcedureWait

// @f4 0x142a61c70  shared/ai/BGSTypedItem.h:57
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWait);
}

// @f4 0x142a61c90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWait);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWait

// @f4 0x142a61cb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWait);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWait

// @f4 0x142a61cd0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWait);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWait

// @f4 0x142a61cf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWait);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWait

// @f4 0x142a61d10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWait);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWait

// @f4 0x142a61d30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWait);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWait

// @f4 0x142a61d50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWait);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWait

// @f4 0x142a61d70  shared/ai/BGSTypedItem.h:57
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWait);
}

// @f4 0x142a61d90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWait {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWait();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWait()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWait);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWait

// @f4 0x142a61db0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName

// @f4 0x142a61dd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureWait {
extern float DEG_1_BGSProcedureWait;
extern float DEG_15_BGSProcedureWait;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureWait()
{
    DEG_15_BGSProcedureWait = DEG_1_BGSProcedureWait * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureWait

// @f4 0x142a61df0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureWait {
extern float DEG_TO_RAD_BGSProcedureWait;
extern float DEG_1_BGSProcedureWait;

void init_DEG_1_BGSProcedureWait()
{
    DEG_1_BGSProcedureWait = DEG_TO_RAD_BGSProcedureWait;
}
}   // namespace ns_init_DEG_1_BGSProcedureWait

// @f4 0x142a61e10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureWait[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureWait()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureWait, 0);
}

// @f4 0x142a61e20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureWait {
extern float fHk2BSScaleSC_BGSProcedureWait;
extern float fBS2HkScaleSC_BGSProcedureWait;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureWait()
{
    fBS2HkScaleSC_BGSProcedureWait = 1.0f / fHk2BSScaleSC_BGSProcedureWait;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureWait

// @f4 0x142a61e40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureWait {
extern float DEG_15_BGSProcedureWait;
extern float fMaxAngleToConsiderForwardC_BGSProcedureWait;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureWait()
{
    fMaxAngleToConsiderForwardC_BGSProcedureWait = DEG_15_BGSProcedureWait;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureWait

// @f4 0x142a61e60  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BGSProcedureWait;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureWait;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureWait()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureWait = DEG_15_BGSProcedureWait;
}

// @f4 0x142a61e80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureWait {
extern float DEG_1_BGSProcedureWait;
extern float fSmallAngleS_BGSProcedureWait;

void init_Movement_Constants_fSmallAngleS_BGSProcedureWait()
{
    fSmallAngleS_BGSProcedureWait = DEG_1_BGSProcedureWait;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureWait

// @f4 0x142a61ea0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureWait {
extern float DEG_1_BGSProcedureWait;
extern float fSmallAngleSpeedS_BGSProcedureWait;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureWait()
{
    fSmallAngleSpeedS_BGSProcedureWait = DEG_1_BGSProcedureWait;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureWait

// @f4 0x142a61ec0  shared/ai/BGSProcedureWait.cpp:38
namespace ns_init_kProcedureWaitParamTypes {
extern const char* kProcedureWaitParamTypes_1_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
extern unsigned char kProcedureWaitParamTypes_0_bRequired;
extern unsigned char kProcedureWaitParamTypes_1_bRequired;
extern void* kProcedureWaitParamTypes_0_pTypeCheck;
extern void* kProcedureWaitParamTypes_1_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();

void init_kProcedureWaitParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureWaitParamTypes_0_bRequired = 1;
    kProcedureWaitParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureWaitParamTypes_1_pParamName = "StopMovement";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureWaitParamTypes_1_bRequired = 1;
    kProcedureWaitParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_init_kProcedureWaitParamTypes

// @f4 0x142a61f60  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureWait {
extern float fBS2HkScaleSC_BGSProcedureWait;
extern float vBS2HkScaleSC_BGSProcedureWait;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureWait;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureWait;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureWait()
{
    vBS2HkScaleSC_BGSProcedureWait = fBS2HkScaleSC_BGSProcedureWait;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureWait = fBS2HkScaleSC_BGSProcedureWait;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureWait = fBS2HkScaleSC_BGSProcedureWait;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureWait

// @f4 0x142a61f90  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureWait {
extern float fHk2BSScaleSC_BGSProcedureWait;
extern float vHk2BSScaleSC_BGSProcedureWait;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureWait;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureWait;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureWait()
{
    vHk2BSScaleSC_BGSProcedureWait = fHk2BSScaleSC_BGSProcedureWait;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureWait = fHk2BSScaleSC_BGSProcedureWait;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureWait = fHk2BSScaleSC_BGSProcedureWait;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureWait

// @f4 0x142bbc3b0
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

// @f4 0x142bbc410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWait {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWait()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureWait

// @f4 0x142bbc420
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureWait()
{
}

// @f4 0x142bbc430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWait {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWait()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureWait

// @f4 0x142bbc440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWait {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWait()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureWait

// @f4 0x142bbc450
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWait() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureWait

// @f4 0x142bbc460
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureWaitParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSProcedureWait() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSProcedureWait

// @f4 0x142bbc470
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureWait

// @f4 0x142bbc480
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureWait

// @f4 0x142bbc490
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureWait

// @f4 0x142bbc4a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }

// @f4 0x142bbc4b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureWait

// @f4 0x142bbc4c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureWait

// @f4 0x142bbc4d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureWait

// @f4 0x142bbc4e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureWait

// @f4 0x142bbc4f0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureWait

// @f4 0x142bbc500
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWait {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWait() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureWait

// @f4 0x142bbc510
namespace ns_atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureWaitExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bbc520
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'BGSProcedureWait::InitSDM::autoRegBGSProcedureWait'

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureWait;

void atexit_BGSProcedureWait_InitSDM_autoRegBGSProcedureWait()
{
    autoRegBGSProcedureWait = &IBSTCreator_IProcedure_vftable;
}
