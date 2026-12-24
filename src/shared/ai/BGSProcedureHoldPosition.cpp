// Functions of shared/ai/BGSProcedureHoldPosition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <atomic>

// @f4 0x1406e3dd0
namespace ns_BGSProcedureHoldPosition_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureHoldPosition_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_3763db3e_ctor

// @f4 0x1406e3df0
namespace ns_BGSProcedureHoldPosition_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureHoldPosition_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureHoldPosition_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_3763db3e_operator_call

// @f4 0x1406e3e30
namespace ns_BGSProcedureHoldPosition_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureHoldPosition_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_3917b636_ctor

// @f4 0x1406e3e40
namespace ns_BGSProcedureHoldPosition_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureHoldPosition_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_3917b636_operator_call

// @f4 0x1406e3e90
namespace ns_BGSProcedureHoldPosition_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureHoldPosition_lambda_4b841932_operator_call(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_4b841932_operator_call

// @f4 0x1406e3ee0
namespace ns_BGSProcedureHoldPosition_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureHoldPosition_GetCombatProcedure();  // vtable slot 25
    virtual bool BGSProcedureHoldPosition_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureHoldPosition::GetNumParamsExpected()
{
    return 3;
}
}   // namespace ns_BGSProcedureHoldPosition_GetNumParamsExpected

// @f4 0x1406e3ef0
namespace ns_BGSProcedureHoldPosition_Process {
class BGSProcedureBase;
class BGSProcedureHoldPosition;
class BGSProcessContext;
class CombatController;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class TESPackage;
class BGSProcedureBase {
public:
    IPackageDataAIWorldLocationHandle * AllocateLocation(BGSProcessContext &, unsigned int, IAIWorldLocation const *&) const;
};
class BGSProcedureHoldPosition {
public:
    virtual void Process(BGSProcessContext & arContext) const;
};
class BGSProcessContext {
public:
    void SetNodeFailed();
};
class CombatController {
public:
    void StartHoldPosition(TESPackage *, IAIWorldLocation const *, IAIWorldLocation const *, IAIWorldLocation const *);
};

// src: PC_PDB_2019 0x1406e3ef0
void BGSProcedureHoldPosition::Process(BGSProcessContext & arContext) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arContext;
    int64_t v1;
    int64_t *v2;
    int64_t v3;
    uint64_t v4;

    v1 = *(int64_t *)(a1 + 8);
    v2 = *(int64_t **)(v1 + 8);
    v3 = **(int64_t **)a1;
    if ((((v2 == (int64_t *)0x0) || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && ((v2 = *(int64_t **)(v1 + 0x10), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))) && ((v2 = *(int64_t **)(v1 + 0x18), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))) {
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 0, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 8)));
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 1, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 0x10)));
        ((BGSProcedureBase *)((uint8_t *)self))->AllocateLocation(*(BGSProcessContext *)(a1), 2, *(IAIWorldLocation const * *)((uint8_t **)(v1 + 0x18)));
        v2 = *(int64_t **)(v1 + 8);
        if (((v2 == (int64_t *)0x0) || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && (((v2 = *(int64_t **)(v1 + 0x10), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')) && ((v2 = *(int64_t **)(v1 + 0x18), v2 == (int64_t *)0x0 || (v4 = (*(uint64_t (**)(int64_t *))(*v2 + 0x98))(v2), (char)v4 == '\0')))))) {
            ((BGSProcessContext *)(a1))->SetNodeFailed();
        }
        else if (*(uint8_t **)(v3 + 0x328) != (uint8_t *)0x0) {
            ((CombatController *)(*(uint8_t **)(v3 + 0x328)))->StartHoldPosition((TESPackage *)(*(uint8_t **)(*(int64_t *)(*(int64_t *)a1 + 0x18) + 8)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 8)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 0x10)), (IAIWorldLocation const *)(*(uint8_t **)(v1 + 0x18)));
        }
    }
    return;
}
}   // namespace ns_BGSProcedureHoldPosition_Process

// @f4 0x1406e4040
namespace ns_BGSProcedureHoldPosition_InitSDM {
class BGSProcedureHoldPosition; // src: RTTI
class IProcedure;               // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure> ProcedureHoldPositionCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
extern "C" uint64_t      autoRegBGSProcedureHoldPosition;
extern "C" uint32_t      S14_BGSProcedureHoldPosition;
extern "C" void          atexit_BGSProcedureHoldPosition_InitSDM_autoRegBGSProcedureHoldPosition();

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

void RegisterProcedureHoldPositionFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes.Assign( "HoldPosition" );

    if ( ( S14_BGSProcedureHoldPosition & 1 ) == 0 )
    {
        S14_BGSProcedureHoldPosition |= 1;
        void* self = new ( &autoRegBGSProcedureHoldPosition )
            AutoRegisterFactory<ProcedureHoldPositionCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureHoldPosition )
            AutoRegisterCreator<BGSProcedureHoldPosition, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureHoldPosition_InitSDM_autoRegBGSProcedureHoldPosition );
    }
}
}   // namespace ns_BGSProcedureHoldPosition_InitSDM

// @f4 0x1406e4170
namespace ns_BGSProcedureHoldPositionExecState_dtor {
extern void* BGSProcedureHoldPositionExecState_vftable[];
extern void* IProcedureTreeExecState_vftable[];
void BGSProcedureHoldPositionExecState_RecycleChildren(void* apThis);

void BGSProcedureHoldPositionExecState_dtor(void** apThis)
{
	*apThis = BGSProcedureHoldPositionExecState_vftable;
	BGSProcedureHoldPositionExecState_RecycleChildren(apThis);
	*apThis = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureHoldPositionExecState_dtor

// @f4 0x1406e41a0
namespace ns_BGSProcedureHoldPositionExecState_CleanUp {
// name: vtable BGSProcedureHoldPositionExecState slot 1

void CombatController_StopHoldPosition(void* target, void* arg);

// src: reasoned name (resolves a form's 0x328 field and forwards it with a nested pointer)
void BGSProcedureHoldPositionExecState_ApplyHoldTarget(void* unused, void* param)
{
    void* obj = *static_cast<void**>(param);
    void* field = *reinterpret_cast<void**>(static_cast<char*>(obj) + 0x328);
    if (field) {
        void* outer = *reinterpret_cast<void**>(static_cast<char*>(param) + 8);
        void* inner = *reinterpret_cast<void**>(static_cast<char*>(outer) + 8);
        CombatController_StopHoldPosition(field, inner);
    }
}
}   // namespace ns_BGSProcedureHoldPositionExecState_CleanUp

// @f4 0x1406e41d0
namespace ns_BGSProcedureHoldPositionExecState_RecycleChildren {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t);
typedef void (*StoredCallback6)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_IAIWorldLocation();
uint64_t BSTFactoryManager_GetFactory_IAIWorldLocation(uint64_t, uint64_t);

void BGSProcedureHoldPositionExecState_RecycleChildren(int64_t argument1)

{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  value1 = *(int64_t **)(argument1 + 8);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x10);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback6*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)(argument1 + 8) = 0;

  *(uint64_t *)(argument1 + 0x10) = 0;

  *(uint64_t *)(argument1 + 0x18) = 0;

  return;

}
}   // namespace ns_BGSProcedureHoldPositionExecState_RecycleChildren

// @f4 0x1406e42c0
namespace ns_BGSProcedureHoldPositionExecState_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    const char* QString() const;

    const char* m_data;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (BGSProcedureHoldPositionExecState)
class BGSProcedureHoldPositionExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pHoldLocation;                      // 08
    const IAIWorldLocation* pHoldPreferredLocation;             // 10
    const IAIWorldLocation* pHoldUntilEngagedLocation;          // 18
};

// src: PC_PDB_2019 0x1406e42c0
void BGSProcedureHoldPositionExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasHoldLocation = pHoldLocation != 0;
    apSaveGameBuffer->Write(bhasHoldLocation);
    if (bhasHoldLocation) {
        apSaveGameBuffer->SaveString(pHoldLocation->GetSaveTypeName().QString(), 0);
        pHoldLocation->SaveGame(apSaveGameBuffer);
    }
    bool bhasHoldPreferredLocation = pHoldPreferredLocation != 0;
    apSaveGameBuffer->Write(bhasHoldPreferredLocation);
    if (bhasHoldPreferredLocation) {
        apSaveGameBuffer->SaveString(pHoldPreferredLocation->GetSaveTypeName().QString(), 0);
        pHoldPreferredLocation->SaveGame(apSaveGameBuffer);
    }
    bool bhasHoldUntilEngagedLocation = pHoldUntilEngagedLocation != 0;
    apSaveGameBuffer->Write(bhasHoldUntilEngagedLocation);
    if (bhasHoldUntilEngagedLocation) {
        apSaveGameBuffer->SaveString(pHoldUntilEngagedLocation->GetSaveTypeName().QString(), 0);
        pHoldUntilEngagedLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_BGSProcedureHoldPositionExecState_SaveGame

// @f4 0x1406e4430
namespace ns_BGSProcedureHoldPositionExecState_LoadGame {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class CustomActorPackageData;

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

// src: PC_PDB_2019 (BGSProcedureHoldPositionExecState)
class BGSProcedureHoldPositionExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pHoldLocation;                      // 08
    const IAIWorldLocation* pHoldPreferredLocation;             // 10
    const IAIWorldLocation* pHoldUntilEngagedLocation;          // 18
};

// src: PC_PDB_2019 0x1406e4430
void BGSProcedureHoldPositionExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasHoldLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldLocation, sizeof(bhasHoldLocation), sizeof(bhasHoldLocation));
    if (bhasHoldLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldLocation = location;
        string.BSFixedString_dtor();
    }
    bool bhasHoldPreferredLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldPreferredLocation, sizeof(bhasHoldPreferredLocation), sizeof(bhasHoldPreferredLocation));
    if (bhasHoldPreferredLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldPreferredLocation = location;
        string.BSFixedString_dtor();
    }
    bool bhasHoldUntilEngagedLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasHoldUntilEngagedLocation, sizeof(bhasHoldUntilEngagedLocation), sizeof(bhasHoldUntilEngagedLocation));
    if (bhasHoldUntilEngagedLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pHoldUntilEngagedLocation = location;
        string.BSFixedString_dtor();
    }
}
}   // namespace ns_BGSProcedureHoldPositionExecState_LoadGame

// @f4 0x1406e46e0
namespace ns_BGSProcedureHoldPositionExecState_InitLoadGame {
// A reference-like object with the virtual slot called here.  src: reasoned name
struct Ref {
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
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void SetValue(void* value);   // +0xd0
};

// The state whose three references receive the value.  src: reasoned name
struct State {
    char pad00[8];
    Ref* field8;    // +0x08
    Ref* field10;   // +0x10
    Ref* field18;   // +0x18
};

// Forwards the value to each reference that is present.  src: reasoned name
void BGSProcedureHoldPositionExecState_InitLoadGame(State* self, void* value)
{
    if (self->field8 != NULL)
        self->field8->SetValue(value);
    if (self->field10 != NULL)
        self->field10->SetValue(value);
    if (self->field18 != NULL)
        self->field18->SetValue(value);
}
}   // namespace ns_BGSProcedureHoldPositionExecState_InitLoadGame

// @f4 0x1406e4750
namespace ns_BGSProcedureHoldPosition_lambda_ad85e935_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureHoldPosition_lambda_ad85e935_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_ad85e935_operator_call

// @f4 0x1406e4780
namespace ns_BGSProcedureHoldPosition_lambda_7a4240f9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureHoldPosition_lambda_7a4240f9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_7a4240f9_operator_call

// @f4 0x1406e47a0
namespace ns_UnitTestBGSProcedureHoldPosition {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureHoldPosition

// @f4 0x1406e4860
namespace ns_BGSProcedureHoldPosition_lambda_0786649a_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureHoldPosition_lambda_0786649a_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_0786649a_operator_call

// @f4 0x1406e48e0
namespace ns_BGSProcedureHoldPosition_lambda_bcf680fe_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureHoldPosition_lambda_bcf680fe_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_bcf680fe_operator_call

// @f4 0x1406e4990
namespace ns_BGSProcedureHoldPosition_lambda_7cde405f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureHoldPosition_lambda_7cde405f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_7cde405f_operator_call

// @f4 0x1406e49b0
namespace ns_BGSProcedureHoldPosition_lambda_7cde405f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureHoldPosition_lambda_7cde405f_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_7cde405f_helper_func_cdecl

// @f4 0x1406e4a00
namespace ns_BGSProcedureHoldPosition_lambda_6600f38c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureHoldPosition_lambda_6600f38c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureHoldPosition_lambda_6600f38c_operator_call

// @f4 0x1406e4a50
namespace ns_BGSProcedureHoldPosition_lambda_6600f38c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureHoldPosition_lambda_6600f38c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureHoldPosition_lambda_6600f38c_helper_func_cdecl

// @f4 0x1406e4ad0
namespace ns_BGSProcedureHoldPosition_lambda_af11114a_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureHoldPosition_lambda_af11114a_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_af11114a_operator_call

// @f4 0x1406e4b10
namespace ns_BGSProcedureHoldPosition_lambda_a3508f48_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureHoldPosition_lambda_a3508f48_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_a3508f48_operator_call

// @f4 0x1406e4b50
namespace ns_BGSProcedureHoldPosition_lambda_33f53dbf_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureHoldPosition_lambda_33f53dbf_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureHoldPosition_lambda_33f53dbf_operator_call

// @f4 0x1406e4b80
namespace ns_AutoRegisterCreator_ctor_BGSProcedureHoldPosition {
class BGSProcedureHoldPosition;
class BSFixedString;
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

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureHoldPosition

// @f4 0x1406e4bd0
namespace ns_AutoRegisterFactory_ctor_BGSProcedureHoldPosition {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureHoldPosition;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureHoldPosition(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureHoldPosition;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureHoldPosition

// @f4 0x1406e4c20
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHoldPositionParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHoldPositionParamTypes_ctor

// @f4 0x1406e4c80
namespace ns_BGSProcedureHoldPosition_ctor {
struct ConditionList
{
    void* entries;
    uint32_t capacity;
};

struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

ConditionList* BSTArrayHeapAllocator_ctor(ConditionList* conditions);
SpinLock* BSTArrayBase_ctor(SpinLock* lock);

struct ProcedureConditions
{
    ConditionList list;
    SpinLock lock;
    bool active;

    ProcedureConditions()
    {
        BSTArrayHeapAllocator_ctor(&list);
        BSTArrayBase_ctor(&lock);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : elapsed(0), target(0) {}
    virtual void Execute();

private:
    ProcedureConditions conditions;
    uint32_t elapsed;
    void* target;
};

class BGSProcedureHoldPosition : public BGSProcedureBase
{
public:
    BGSProcedureHoldPosition() {}
    BGSProcedureHoldPosition* BGSProcedureHoldPosition_ctor();
    virtual void Execute();
};

BGSProcedureHoldPosition* BGSProcedureHoldPosition::BGSProcedureHoldPosition_ctor()
{
    this->BGSProcedureHoldPosition::BGSProcedureHoldPosition();
    return this;
}
}   // namespace ns_BGSProcedureHoldPosition_ctor

// @f4 0x1406e4d20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureHoldPosition {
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
//   AutoRegisterCreator<BGSProcedureHoldPosition, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureHoldPosition_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureHoldPosition

// @f4 0x1406e4d70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureHoldPosition {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureHoldPosition(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureHoldPosition

// @f4 0x1406e4dc0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureHoldPositionParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureHoldPositionParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureHoldPositionParamTypes

// @f4 0x1406e4e20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureHoldPosition {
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
//   BSTDerivedCreator<BGSProcedureHoldPosition, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureHoldPosition_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureHoldPosition

// @f4 0x1406e4e70
namespace ns_BGSProcedureHoldPosition_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureHoldPosition, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHoldPosition
{
public:
	virtual ~BGSProcedureHoldPosition() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureHoldPosition_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureHoldPosition::BGSProcedureHoldPosition_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureHoldPosition::~BGSProcedureHoldPosition();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureHoldPosition_scalar_deleting_dtor

// @f4 0x1406e4f70
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureHoldPosition_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureHoldPosition_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHoldPosition_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e4f90
namespace ns_BGSProcedureHoldPosition_GetCombatProcedure {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t BGSProcedureHoldPosition_GetNumParamsExpected();  // vtable slot 17
    virtual bool GetCombatProcedure();  // vtable slot 25
    virtual bool GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureHoldPosition::GetCombatProcedure()
{
    return true;
}
}   // namespace ns_BGSProcedureHoldPosition_GetCombatProcedure

// @f4 0x1406e4fa0
namespace ns_BGSProcedureHoldPosition_GetMentalOnly {
// src: RTTI .?AVBGSProcedureHoldPosition@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureHoldPosition {
public:
    virtual uint32_t BGSProcedureHoldPosition_GetNumParamsExpected();  // vtable slot 17
    virtual bool GetCombatProcedure();  // vtable slot 25
    virtual bool GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureHoldPosition::GetMentalOnly()
{
    return true;
}
}   // namespace ns_BGSProcedureHoldPosition_GetMentalOnly

// @f4 0x1406e4fb0
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureHoldPositionParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureHoldPositionParamTypes(const void*, uint32_t index)
{
    return kProcedureHoldPositionParamTypes_2[index].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureHoldPositionParamTypes

// @f4 0x1406e4fd0
namespace ns_BGSProcedureCleanUpContext_QActorPackage {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSProcedureCleanUpContext_QActorPackage(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BGSProcedureCleanUpContext_QActorPackage

// @f4 0x1406e4fe0
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureHoldPositionParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureHoldPositionParamTypes(const void*, uint32_t index)
{
    return kProcedureHoldPositionParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureHoldPositionParamTypes

// @f4 0x1406e5000
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureHoldPositionParamTypes {
extern "C" {
    extern void* kProcedureHoldPositionParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureHoldPositionParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureHoldPositionParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureHoldPositionParamTypes

// @f4 0x1406e5020
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoldPositionParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoldPositionParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureHoldPositionParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry {
    Inner* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureHoldPositionParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoldPositionParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoldPositionParamTypes(uint32_t a_index)
{
    kProcedureHoldPositionParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureHoldPositionParamTypes

// @f4 0x1406e5040
namespace ns_BGSProcedureTyped_QType_kProcedureHoldPositionParamTypes {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
}
}   // namespace ns_BGSProcedureTyped_QType_kProcedureHoldPositionParamTypes

// @f4 0x1406e5050
namespace ns_BGSProcedureTyped_QTypeS_kProcedureHoldPositionParamTypes {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;

const char* BGSProcedureTyped_QTypeS_kProcedureHoldPositionParamTypes()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
}
}   // namespace ns_BGSProcedureTyped_QTypeS_kProcedureHoldPositionParamTypes

// @f4 0x142a5c720
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHoldPosition {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHoldPosition();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHoldPosition() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHoldPosition

// @f4 0x142a5c750
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureHoldPosition {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureHoldPosition(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureHoldPosition

// @f4 0x142a5c760
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHoldPosition {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHoldPosition;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHoldPosition(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHoldPosition

// @f4 0x142a5c770
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHoldPosition {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHoldPosition;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHoldPosition(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHoldPosition

// @f4 0x142a5c780
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHoldPosition {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHoldPosition;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHoldPosition(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHoldPosition

// @f4 0x142a5c790
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHoldPosition {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHoldPosition;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHoldPosition(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHoldPosition

// @f4 0x142a5c7a0
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHoldPosition {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHoldPosition();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHoldPosition

// @f4 0x142a5c7c0
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSProcedureHoldPosition {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSProcedureHoldPosition();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSProcedureHoldPosition

// @f4 0x142a5c7e0
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHoldPosition();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHoldPosition

// @f4 0x142a5c800
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSProcedureHoldPosition();

void init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSProcedureHoldPosition

// @f4 0x142a5c820
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHoldPosition();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHoldPosition

// @f4 0x142a5c840
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition

// @f4 0x142a5c860
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHoldPosition();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHoldPosition

// @f4 0x142a5c880
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition

// @f4 0x142a5c8a0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHoldPosition();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHoldPosition

// @f4 0x142a5c8c0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHoldPosition {
// Global object built at startup; only its address is used here.
struct GlobalObject
{
    uint64_t objectData;
};

extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

void BSFixedString_ctor(GlobalObject* object);
int atexit_atonexit(void (*function)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHoldPosition();

// Startup initializer: constructs the global object and registers its teardown to run at exit.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHoldPosition

// @f4 0x142a5c8e0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHoldPosition();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHoldPosition

// @f4 0x142a5c900
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition

// @f4 0x142a5c920
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHoldPosition {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHoldPosition();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHoldPosition()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHoldPosition);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHoldPosition

// @f4 0x142a5c940
namespace ns_init_DEG_15_BGSProcedureHoldPosition {
extern float DEG_1_BGSProcedureHoldPosition;
extern float real_41700000;
extern float DEG_15_BGSProcedureHoldPosition;

void init_DEG_15_BGSProcedureHoldPosition()
{
	DEG_15_BGSProcedureHoldPosition = real_41700000 * DEG_1_BGSProcedureHoldPosition;
}
}   // namespace ns_init_DEG_15_BGSProcedureHoldPosition

// @f4 0x142a5c960
namespace ns_init_DEG_1_BGSProcedureHoldPosition {
extern float DEG_TO_RAD_BGSProcedureHoldPosition;
extern float DEG_1_BGSProcedureHoldPosition;

void init_DEG_1_BGSProcedureHoldPosition()
{
    DEG_1_BGSProcedureHoldPosition = DEG_TO_RAD_BGSProcedureHoldPosition;
}
}   // namespace ns_init_DEG_1_BGSProcedureHoldPosition

// @f4 0x142a5c980
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureHoldPosition {
extern unsigned char EmptyIdentifierSC_BGSProcedureHoldPosition[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureHoldPosition()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureHoldPosition, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureHoldPosition

// @f4 0x142a5c990
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureHoldPosition {
extern float fHk2BSScaleSC_BGSProcedureHoldPosition;
extern float fBS2HkScaleSC_BGSProcedureHoldPosition;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureHoldPosition()
{
    fBS2HkScaleSC_BGSProcedureHoldPosition = 1.0f / fHk2BSScaleSC_BGSProcedureHoldPosition;
    return 1.0f / fHk2BSScaleSC_BGSProcedureHoldPosition;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureHoldPosition

// @f4 0x142a5c9b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHoldPosition {
extern float DEG_15_BGSProcedureHoldPosition;
extern float fMaxAngleToConsiderForwardC_BGSProcedureHoldPosition;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHoldPosition()
{
    fMaxAngleToConsiderForwardC_BGSProcedureHoldPosition = DEG_15_BGSProcedureHoldPosition;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureHoldPosition

// @f4 0x142a5c9d0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHoldPosition {
extern float DEG_15_BGSProcedureHoldPosition;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHoldPosition;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHoldPosition()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHoldPosition = DEG_15_BGSProcedureHoldPosition;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureHoldPosition

// @f4 0x142a5c9f0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureHoldPosition {
extern float DEG_1_BGSProcedureHoldPosition;
extern float fSmallAngleS_BGSProcedureHoldPosition;

void init_Movement_Constants_fSmallAngleS_BGSProcedureHoldPosition()
{
    fSmallAngleS_BGSProcedureHoldPosition = DEG_1_BGSProcedureHoldPosition;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureHoldPosition

// @f4 0x142a5ca10
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHoldPosition {
extern float DEG_1_BGSProcedureHoldPosition;
extern float fSmallAngleSpeedS_BGSProcedureHoldPosition;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHoldPosition()
{
    fSmallAngleSpeedS_BGSProcedureHoldPosition = DEG_1_BGSProcedureHoldPosition;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureHoldPosition

// @f4 0x142a5ca30
namespace ns_init_kProcedureHoldPositionParamTypes {
extern const char* kProcedureHoldPositionParamTypes_1_pParamName;
extern const char* kProcedureHoldPositionParamTypes_2_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char kProcedureHoldPositionParamTypes_0_bRequired;
extern unsigned char kProcedureHoldPositionParamTypes_1_bRequired;
extern unsigned char kProcedureHoldPositionParamTypes_2_bRequired;
extern void* kProcedureHoldPositionParamTypes_0_pTypeCheck;
extern void* kProcedureHoldPositionParamTypes_1_pTypeCheck;
extern void* kProcedureHoldPositionParamTypes_2_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

void init_kProcedureHoldPositionParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureHoldPositionParamTypes_0_bRequired = 0;
    kProcedureHoldPositionParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureHoldPositionParamTypes_1_pParamName = "Hold Preferred Location";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureHoldPositionParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureHoldPositionParamTypes_1_bRequired = 0;
    kProcedureHoldPositionParamTypes_2_pParamName = "Hold Until Engaged Location";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureHoldPositionParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureHoldPositionParamTypes_2_bRequired = 0;
}
}   // namespace ns_init_kProcedureHoldPositionParamTypes

// @f4 0x142a5cb10
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureHoldPosition {
extern float fBS2HkScaleSC_BGSProcedureHoldPosition;
extern float vBS2HkScaleSC_BGSProcedureHoldPosition;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureHoldPosition;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureHoldPosition;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureHoldPosition()
{
	vBS2HkScaleSC_BGSProcedureHoldPosition = fBS2HkScaleSC_BGSProcedureHoldPosition;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureHoldPosition = fBS2HkScaleSC_BGSProcedureHoldPosition;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureHoldPosition = fBS2HkScaleSC_BGSProcedureHoldPosition;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureHoldPosition

// @f4 0x142a5cb40
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureHoldPosition {
extern float fHk2BSScaleSC_BGSProcedureHoldPosition;
extern float vHk2BSScaleSC_BGSProcedureHoldPosition;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureHoldPosition;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureHoldPosition;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureHoldPosition()
{
	vHk2BSScaleSC_BGSProcedureHoldPosition = fHk2BSScaleSC_BGSProcedureHoldPosition;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureHoldPosition = fHk2BSScaleSC_BGSProcedureHoldPosition;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureHoldPosition = fHk2BSScaleSC_BGSProcedureHoldPosition;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureHoldPosition

// @f4 0x142bba9a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHoldPosition {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHoldPosition()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureHoldPosition

// @f4 0x142bbaa00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHoldPosition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHoldPosition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureHoldPosition

// @f4 0x142bbaa10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHoldPosition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHoldPosition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureHoldPosition

// @f4 0x142bbaa20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHoldPosition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHoldPosition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureHoldPosition

// @f4 0x142bbaa30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHoldPosition {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHoldPosition()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureHoldPosition

// @f4 0x142bbaa40
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureHoldPosition

// @f4 0x142bbaa50
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSProcedureHoldPosition

// @f4 0x142bbaa60
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureHoldPosition

// @f4 0x142bbaa70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSProcedureHoldPosition

// @f4 0x142bbaa80
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureHoldPosition

// @f4 0x142bbaa90
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition

// @f4 0x142bbaaa0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureHoldPosition

// @f4 0x142bbaab0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition

// @f4 0x142bbaac0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureHoldPosition

// @f4 0x142bbaad0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureHoldPosition

// @f4 0x142bbaae0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureHoldPosition

// @f4 0x142bbaaf0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureHoldPosition

// @f4 0x142bbab00
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHoldPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHoldPosition() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureHoldPosition

// @f4 0x142bbab10
namespace ns_atexit_BGSProcedureHoldPosition_InitSDM_autoRegBGSProcedureHoldPosition {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureHoldPosition;

void atexit_BGSProcedureHoldPosition_InitSDM_autoRegBGSProcedureHoldPosition()
{
    autoRegBGSProcedureHoldPosition = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureHoldPosition_InitSDM_autoRegBGSProcedureHoldPosition
