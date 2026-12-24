// Functions of shared/ai/BGSProcedureFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <float.h>

// @f4 0x1406da3c0
namespace ns_BGSProcedureFollow_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureFollow_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProcedureFollow_lambda_3763db3e_ctor

// @f4 0x1406da3e0
namespace ns_BGSProcedureFollow_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureFollow_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureFollow_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSProcedureFollow_lambda_3763db3e_operator_call

// @f4 0x1406da420
namespace ns_BGSProcedureFollow_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureFollow_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSProcedureFollow_lambda_3917b636_ctor

// @f4 0x1406da430
namespace ns_BGSProcedureFollow_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFollow_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFollow_lambda_3917b636_operator_call

// @f4 0x1406da480
namespace ns_BGSProcedureFollow_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureFollow_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureFollow_lambda_4b841932_operator_call

// @f4 0x1406da4d0
namespace ns_BGSProcedureFollow_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureFollow_GetCanSucceed();  // vtable slot 21
    virtual bool BGSProcedureFollow_GetAllowPreferredSpeed();  // vtable slot 27
};

// Returns the constant 6 for this class.
uint32_t BGSProcedureFollow::GetNumParamsExpected()
{
    return 6;
}
}   // namespace ns_BGSProcedureFollow_GetNumParamsExpected

// @f4 0x1406da4e0
namespace ns_BGSProcedureFollow_CreateExecState {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class LocalIProcedureTreeExecState;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA_BSFixedString(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class LocalBSFixedString
{
public:
    LocalBSFixedString() { BSFixedString_ctor(this); }
    ~LocalBSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class LocalIProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual LocalIProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    LocalBSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const LocalBSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

extern LocalBSFixedString BGSTypedItem_TypeName_BGSProcedureFollowExecState;

struct LocalBGSProcedureLock { void* pad[7]; LocalIProcedureTreeExecState* BGSProcedureFollow_CreateExecState(); };
LocalIProcedureTreeExecState* LocalBGSProcedureLock::BGSProcedureFollow_CreateExecState()
{
    unsigned int uiHash;
    LocalIProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureFollowExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureFollow_CreateExecState

// @f4 0x1406da580
namespace ns_BGSProcedureFollow_ValidateExecState {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* BGSTypedItem_TypeName_BGSProcedureFollowExecState;

bool BGSProcedureFollow_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName_BGSProcedureFollowExecState;
}
}   // namespace ns_BGSProcedureFollow_ValidateExecState

// @f4 0x1406da5b0
namespace ns_BGSProcedureFollow_InitActorLocation {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureFollow_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}
}   // namespace ns_BGSProcedureFollow_InitActorLocation

// @f4 0x1406da7c0
namespace ns_BGSProcedureFollow_InitActorAnimPose {
class Actor {
public:
    bool CanUseMount() const;
    void FindHorsetoRideOnLoad();
};

class BGSPackageDataList;
class TESQuest;
class ActorPackage;
class IVisitProcedures;
class IProcedureTreeExecState;

class BGSProcessParams {
public:
    Actor& actor;
    TESQuest* quest;
    BGSPackageDataList& packageData;
    ActorPackage& actorPackage;
    IVisitProcedures& visitor;
};

class BGSProcessContext {
public:
    const BGSProcessParams& params;
    IProcedureTreeExecState* execState;
};

class IPackageData {
public:
    virtual ~IPackageData();
};

template <class Base>
class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

void* PackageDataArray_GetAt(void* parameters, unsigned int index, void* packageData);

class IProcedure {
public:
    virtual ~IProcedure();
};

class BGSProcedureBase : public IProcedure {
protected:
    template <class T>
    T* GetParam(const BGSPackageDataList& packageData, unsigned int index) const
    {
        return static_cast<T*>(static_cast<IPackageData*>(PackageDataArray_GetAt(
            const_cast<ParameterArray*>(&parameters), index, const_cast<BGSPackageDataList*>(&packageData))));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool directlyStoresPackageData;
    };
    ParameterArray parameters;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];

template <class Base, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Base {};

class BGSProcedureFollow : public BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes> {
public:
    virtual void InitActorAnimPose(BGSProcessContext& context) const;

private:
    enum { kUseMount = 4 };
};

// src: PC_PDB_2019 0x1406da7c0
void BGSProcedureFollow::InitActorAnimPose(BGSProcessContext& context) const
{
    const BGSProcessParams& params = context.params;
    const BGSPackageDataBool* useMount = GetParam<BGSPackageDataBool>(params.packageData, kUseMount);
    const bool shouldRide = useMount ? useMount->GetValue() : false;
    if (shouldRide) {
        Actor& actor = context.params.actor;
        if (actor.CanUseMount())
            actor.FindHorsetoRideOnLoad();
    }
}
}   // namespace ns_BGSProcedureFollow_InitActorAnimPose

// @f4 0x1406da970
namespace ns_BGSProcedureFollow_GetFollowTarget {
// addr: 0x1406da970
// src: reasoned name, follow target getter from PC_PDB_2019 0x1406da970

struct HandleObject {
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry {
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct ObjectRefHandle {
    unsigned int uiHandle;
    ObjectRefHandle(const ObjectRefHandle& a) : uiHandle(a.uiHandle) {}
    bool IsValid() const {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry& e = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((bits ^ uiHandle) & 0x3e00000)) {
            return (e.pObject->uiHandleBits >> 11) == idx;
        }
        return false;
    }
};

struct FollowData {
    void* vtbl;
    ObjectRefHandle hTarget;
};

struct ProcedureContext {
    void* vtbl;
    FollowData* pData;
};

class BGSProcedureFollow {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void UpdateTarget(ProcedureContext& arContext);
    ObjectRefHandle BGSProcedureFollow_GetFollowTarget(ProcedureContext& arContext);
};

ObjectRefHandle BGSProcedureFollow::BGSProcedureFollow_GetFollowTarget(ProcedureContext& arContext) {
    FollowData* pData = arContext.pData;
    if (!pData->hTarget.IsValid()) {
        UpdateTarget(arContext);
    }
    return pData->hTarget;
}
}   // namespace ns_BGSProcedureFollow_GetFollowTarget

// @f4 0x1406da9f0
namespace ns_BGSProcedureFollow_GetWarningToLeave {
struct Data
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    unsigned short field68;
    unsigned char field6a;
    unsigned char value;
};
struct Record
{
    unsigned __int64 field00;
    Data* data;
};

// src: reasoned - reads the byte value from the record's data object.
unsigned char GetDataByteValue(const void*, const Record* record)
{
    return record->data->value;
}
}   // namespace ns_BGSProcedureFollow_GetWarningToLeave

// @f4 0x1406daa00
namespace ns_BGSProcedureFollow_InitSDM {
class BGSProcedureFollow; // src: RTTI
class IProcedure;         // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureFollow, IProcedure>       ProcedureFollowCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;
extern "C" uint64_t      autoRegBGSProcedureFollow;
extern "C" uint32_t      S17_BGSProcedureFollow;
extern "C" void          atexit_BGSProcedureFollow_InitSDM_autoRegBGSProcedureFollow();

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

void RegisterProcedureFollowFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes.Assign( "Follow" );

    if ( ( S17_BGSProcedureFollow & 1 ) == 0 )
    {
        S17_BGSProcedureFollow |= 1;
        void* self = new ( &autoRegBGSProcedureFollow )
            AutoRegisterFactory<ProcedureFollowCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureFollow ) AutoRegisterCreator<BGSProcedureFollow, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureFollow_InitSDM_autoRegBGSProcedureFollow );
    }
}
}   // namespace ns_BGSProcedureFollow_InitSDM

// @f4 0x1406dab30
namespace ns_BGSProcedureFollowTo_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureFollowTo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollowTo {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 7 for this class.
uint32_t BGSProcedureFollowTo::GetNumParamsExpected()
{
    return 7;
}
}   // namespace ns_BGSProcedureFollowTo_GetNumParamsExpected

// @f4 0x1406dab40
namespace ns_BGSProcedureFollowTo_CreateExecState {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class LocalIProcedureTreeExecState;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA_BSFixedString(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class LocalBSFixedString
{
public:
    LocalBSFixedString() { BSFixedString_ctor(this); }
    ~LocalBSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class LocalIProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual LocalIProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    LocalBSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const LocalBSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

extern LocalBSFixedString BGSTypedItem_TypeName_BGSProcedureFollowExecState;

struct LocalBGSProcedureLock { void* pad[7]; LocalIProcedureTreeExecState* BGSProcedureFollowTo_CreateExecState(); };
LocalIProcedureTreeExecState* LocalBGSProcedureLock::BGSProcedureFollowTo_CreateExecState()
{
    unsigned int uiHash;
    LocalIProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureFollowExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureFollowTo_CreateExecState

// @f4 0x1406dabe0
namespace ns_BGSProcedureFollowTo_ValidateExecState {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* BGSTypedItem_TypeName_BGSProcedureFollowExecState;

bool BGSProcedureFollowTo_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName_BGSProcedureFollowExecState;
}
}   // namespace ns_BGSProcedureFollowTo_ValidateExecState

// @f4 0x1406dac10
namespace ns_BGSProcedureFollowTo_InitActorLocation {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureFollowTo_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}
}   // namespace ns_BGSProcedureFollowTo_InitActorLocation

// @f4 0x1406daf80
namespace ns_BGSProcedureFollowTo_GetFollowTarget {
// addr: 0x1406da970
// src: reasoned name, follow target getter from PC_PDB_2019 0x1406da970

struct HandleObject {
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry {
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct ObjectRefHandle {
    unsigned int uiHandle;
    ObjectRefHandle(const ObjectRefHandle& a) : uiHandle(a.uiHandle) {}
    bool IsValid() const {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry& e = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((bits ^ uiHandle) & 0x3e00000)) {
            return (e.pObject->uiHandleBits >> 11) == idx;
        }
        return false;
    }
};

struct FollowData {
    void* vtbl;
    ObjectRefHandle hTarget;
};

struct ProcedureContext {
    void* vtbl;
    FollowData* pData;
};

class BGSProcedureFollow {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void UpdateTarget(ProcedureContext& arContext);
    ObjectRefHandle BGSProcedureFollowTo_GetFollowTarget(ProcedureContext& arContext);
};

ObjectRefHandle BGSProcedureFollow::BGSProcedureFollowTo_GetFollowTarget(ProcedureContext& arContext) {
    FollowData* pData = arContext.pData;
    if (!pData->hTarget.IsValid()) {
        UpdateTarget(arContext);
    }
    return pData->hTarget;
}
}   // namespace ns_BGSProcedureFollowTo_GetFollowTarget

// @f4 0x1406db000
namespace ns_BGSProcedureFollowTo_InitSDM {
class BGSProcedureFollowTo; // src: RTTI
class IProcedure;           // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>     ProcedureFollowToCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;
extern "C" uint64_t      autoRegBGSProcedureFollowTo;
extern "C" uint32_t      S18_BGSProcedureFollow;
extern "C" void          atexit_BGSProcedureFollowTo_InitSDM_autoRegBGSProcedureFollowTo();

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

void RegisterProcedureFollowToFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes.Assign( "FollowTo" );

    if ( ( S18_BGSProcedureFollow & 1 ) == 0 )
    {
        S18_BGSProcedureFollow |= 1;
        void* self = new ( &autoRegBGSProcedureFollowTo )
            AutoRegisterFactory<ProcedureFollowToCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureFollowTo ) AutoRegisterCreator<BGSProcedureFollowTo, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureFollowTo_InitSDM_autoRegBGSProcedureFollowTo );
    }
}
}   // namespace ns_BGSProcedureFollowTo_InitSDM

// @f4 0x1406db130
namespace ns_BGSProcedureFollowExecState_ctor {
uint64_t CompanionWarpUtil_ctor(uint64_t);
uint64_t CompanionWarpUtil_Initialize(uint64_t, uint32_t, float, uint32_t, uint8_t);

extern unsigned char BGSProcedureFollowExecState_vftable[];
extern uint32_t uFollowingCompanionFailsBeforeWarpAttempt_uValue_str;
extern float fFollowingCompanionFailsAtDistanceRatio_uValue_str;

uint64_t BGSProcedureFollowExecState_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BGSProcedureFollowExecState_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    CompanionWarpUtil_ctor((arg1 + 0x48));
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x5c) = 0x43000000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x43800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x64) = 0x7f7fffff;
    *reinterpret_cast<uint16_t*>(arg1 + 0x6c) = static_cast<uint16_t>(0);
    const uint32_t value17 = uFollowingCompanionFailsBeforeWarpAttempt_uValue_str;
    const float value18 = fFollowingCompanionFailsAtDistanceRatio_uValue_str;
    CompanionWarpUtil_Initialize(arg1 + 0x48, value17, value18, 0x96, 1);
    return arg1;
}
}   // namespace ns_BGSProcedureFollowExecState_ctor

// @f4 0x1406db1e0
namespace ns_BGSProcedureFollowExecState_dtor {
struct Object;
struct Type1_40;
class Type2_38;
struct Type3_30;
class Type4_28;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Type4_28* p28;
	Type3_30* p30;
	Type2_38* p38;
	Type1_40* p40;
};

struct Type1_40
{
	volatile long u0;
};

class Type2_38
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type3_30
{
	volatile long u0;
};

class Type4_28
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSProcedureFollowExecState_vftable[];
extern void* IProcedureTreeExecState_vftable[];
void BGSProcedureFollowExecState_RecycleChildren();
void BSPathingSolution_dtor(Type1_40*);
void MemoryManager_UpdateInitState(void*, void*);
void BSActorPathingMessageQueue_scalar_deleting_dtor(Type3_30*, unsigned int);

void BGSProcedureFollowExecState_dtor(Object* apThis)
{
	apThis->pVtable = BGSProcedureFollowExecState_vftable;
	BGSProcedureFollowExecState_RecycleChildren();
	Type1_40* v0 = apThis->p40;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	BSPathingSolution_dtor(v0);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v0, false);
	}
	}
	Type2_38* v1 = apThis->p38;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type3_30* v2 = apThis->p30;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u0))
	{
	BSActorPathingMessageQueue_scalar_deleting_dtor(v2, 1);
	}
	}
	Type4_28* v3 = apThis->p28;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0(1);
	}
	}
	apThis->pVtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureFollowExecState_dtor

// @f4 0x1406db2b0
namespace ns_BGSProcedureFollowExecState_CleanUp {
struct Object_6db2b0;
struct Object2_6db2b0;
struct Object3_6db2b0;
struct Object4_6db2b0;
struct Object5_6db2b0;
struct Object6_6db2b0;
struct Object7_6db2b0;

struct Object_6db2b0
{
    Object5_6db2b0* m0;
};

struct Object2_6db2b0
{
    Object3_6db2b0* m0;
};

struct Object3_6db2b0
{
    virtual void* vf0(int);
    int m8;
};

struct Object4_6db2b0
{
    uint8_t pad0[0x6b];
    unsigned char m6b;
};

struct Object5_6db2b0
{
    uint8_t pad0[0xb8];
    void* mb8;
    uint8_t padc0[0x240];
    void* m300;
};

struct Object6_6db2b0
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7_6db2b0
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj48_6db2b0
{
    Object6_6db2b0* m0;
};

extern "C" int BSUntypedPointerHandle_21_5_hNull;
extern "C" void TESObjectCELL_SetWarnToLeave(void*, int);
extern "C" Object2_6db2b0* Actor_QMovementControllerNPC(void*);
extern "C" void* Actor_GetMount(void*, void*);
extern "C" void AIProcess_SetFollowTarget(void*, void*);
extern "C" void MovementControllerNPC_SetSprinting(void*, int);

void BGSProcedureFollowExecState_CleanUp(Object4_6db2b0* apArg1, Object_6db2b0* apArg2)
{
    StackObj48_6db2b0 tmp;
    int tmp2;
    Object5_6db2b0* value = apArg2->m0;
    tmp.m0 = 0;
    Actor_GetMount(value, &tmp);
    Object2_6db2b0* result2 = (Object2_6db2b0*)Actor_QMovementControllerNPC(value);
    Object3_6db2b0* value6 = result2->m0;
    if (result2->m0 != 0)
    {
        void* value4 = result2->m0;
        _InterlockedIncrement((long*)&result2->m0->m8);
        if (value4 != 0)
        {
            MovementControllerNPC_SetSprinting(value4, 0);
        }
        value6 = (Object3_6db2b0*)value4;
    }
    if (tmp.m0 != 0)
    {
        Object2_6db2b0* result4 = (Object2_6db2b0*)Actor_QMovementControllerNPC(tmp.m0);
        void* value11 = result4->m0;
        if (result4->m0 != 0)
        {
            Object3_6db2b0* value8 = result4->m0;
            _InterlockedIncrement((long*)&result4->m0->m8);
            if (value8 != 0)
            {
                MovementControllerNPC_SetSprinting(value8, 0);
                if (_InterlockedDecrement((long*)&value8->m8) == 0)
                {
                    value8->vf0(-1 + 2);
                }
            }
            value11 = value8;
        }
    }
    if (apArg1->m6b != 0 && value->mb8 != 0)
    {
        TESObjectCELL_SetWarnToLeave(value->mb8, 0);
    }
    if (value->m300 != 0)
    {
        void* value13 = value->m300;
        tmp2 = BSUntypedPointerHandle_21_5_hNull;
        AIProcess_SetFollowTarget(value13, &tmp2);
    }
    if (value6 != 0)
    {
        if (_InterlockedDecrement((long*)&value6->m8) == 0)
        {
            value6->vf0(1);
        }
    }
    int value19 = -1;
    if (tmp.m0 != 0)
    {
        Object7_6db2b0* sub = (Object7_6db2b0*)&tmp.m0->m20;
        value19 = _InterlockedExchangeAdd((long*)&sub->m8, -1) - 1;
        if ((value19 & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace ns_BGSProcedureFollowExecState_CleanUp

// @f4 0x1406db3e0
namespace ns_BGSProcedureFollowExecState_RecycleChildren {
// An object the follow procedure holds: virtual slot 23 (vtable offset 0xB8) gives the key its handler is filed under.
class FollowExecObjectVirtuals23 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void* GetHandlerKey();  // 23
};

// A handler for such objects: virtual slot 2 releases one.
class FollowExecHandler {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(FollowExecObjectVirtuals23* object);  // 2
};

// The follow procedure's running state.
struct FollowExecState {
    void* vtable;                           // 00
    uint32_t targetHandle;                  // 08
    FollowExecObjectVirtuals23* object10;   // 10
    FollowExecObjectVirtuals23* object18;   // 18
    FollowExecObjectVirtuals23* object20;   // 20
    char unk28[0x20];                       // 28
    char timer[0x08];                       // 48
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the invalid reference handle
extern uint32_t uFollowingCompanionFailsBeforeWarpAttempt_uValue_str;  // the follow timer's interval setting value
extern float fFollowingCompanionFailsAtDistanceRatio_uValue_str;     // the follow timer's duration setting value

void* BSTSingletonImplicit_QInstance_IAIWorldLocation();                                          // the handler registry
FollowExecHandler* BSTFactoryManager_GetFactory_IAIWorldLocation(void* registry, void* key);    // the handler for a key, or NULL
void CompanionWarpUtil_Initialize(void* timer, uint32_t interval, float duration, uint32_t unk1, bool unk2);  // restarts a timer

// Hands an object back to its handler.
inline void FollowExecRelease(FollowExecObjectVirtuals23* object)
{
    if (object) {
        FollowExecHandler* handler = BSTFactoryManager_GetFactory_IAIWorldLocation(BSTSingletonImplicit_QInstance_IAIWorldLocation(), object->GetHandlerKey());
        if (handler) {
            handler->Release(object);
        }
    }
}

// src: RTTI .?AVBGSProcedureFollowExecState@@, virtual function slot 2; the real name is not known yet.
// Clears the state: hands its three objects back to their handlers, forgets them and the target, and restarts its
// timer from the follow settings.
void BGSProcedureFollowExecState_RecycleChildren(FollowExecState* state)
{
    FollowExecRelease(state->object10);
    FollowExecRelease(state->object18);
    FollowExecRelease(state->object20);
    state->object10 = NULL;
    state->object18 = NULL;
    state->object20 = NULL;
    state->targetHandle = BSUntypedPointerHandle_21_5_hNull;
    CompanionWarpUtil_Initialize(state->timer, uFollowingCompanionFailsBeforeWarpAttempt_uValue_str, fFollowingCompanionFailsAtDistanceRatio_uValue_str, 0x96, true);
}
}   // namespace ns_BGSProcedureFollowExecState_RecycleChildren

// @f4 0x1406db4f0
namespace ns_BGSProcedureFollowExecState_Process {
struct Arg1;
struct Type1_0;
struct Type2_0;
struct Object;
struct Local10;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned int hPlayer_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
void AIProcess_SetFollowTarget(unsigned __int64, void*);
unsigned int Actor_GetProcessLevel(Type2_0*);
void BGSProcedureFollowExecState_ProcessLow(Object*, Arg1*, unsigned int);
void BGSProcedureFollowExecState_ProcessHigh(Object*, Arg1*, unsigned int);
float Calendar_GetHour(unsigned __int64);
void AIProcess_SetLastTimeProcessed(unsigned __int64, float, unsigned char);

void BGSProcedureFollowExecState_Process(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	Local10 kLocal10;
	Type2_0* v0 = (Type2_0*)apArg1->p0->p0;
	unsigned __int64 v1 = apArg1->p0->p0->u300;
	if (v1)
	{
	kLocal10.u0 = apThis->u8;
	AIProcess_SetFollowTarget(v1, &kLocal10);
	unsigned int r1 = Actor_GetProcessLevel(v0);
	if ((unsigned int)r1)
	{
	if ((unsigned int)r1 != 1)
	{
	if (((unsigned int)r1 + 0xfffffffe) <= 1)
	{
	BGSProcedureFollowExecState_ProcessLow(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	}
	return;
	}
	BGSProcedureFollowExecState_ProcessHigh(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	if (apThis->u8 == hPlayer_2)
	{
	float r4 = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
	AIProcess_SetLastTimeProcessed(v1, r4 - 1.0f, 1);
	}
	}
	else
	{
	BGSProcedureFollowExecState_ProcessHigh(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	}
	}
}
}   // namespace ns_BGSProcedureFollowExecState_Process

// @f4 0x1406db5d0
namespace ns_BGSProcedureFollowExecState_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct TESForm {
  char formData[0x20];
};
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *, TESForm *, bool);
extern void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer *, const char *, bool);
struct TypeName;
extern const char *BSFixedString_QString(const TypeName *);
struct ProcedureItem {
  struct Methods {
    void (*baseMethods[23])();
    const TypeName *(*type)(ProcedureItem *);
    void (*save)(ProcedureItem *, BGSSaveFormBuffer *);
  } *methods;
};
struct ProcedureState {
  struct Methods {
    void (*baseMethods[6])();
    void (*save)(ProcedureState *, BGSSaveFormBuffer *, void *);
  } *methods;
};
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long referenceCount;
  void release() {
    if (!(_InterlockedDecrement(&referenceCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  HandleRef handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
struct ReferenceHandle {
  unsigned value;
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle &, ObjectReference *&);

struct SavedPath {
  virtual ~SavedPath();
  long references;
  static void release(SavedPath *p) {
    if (p && !_InterlockedDecrement(&p->references))
      delete p;
  }
};
struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[12];
    void (*writePath)(PathingStreamSaveGame *, SavedPath **);
    void (*writeLocation)(PathingStreamSaveGame *, const void *);
  } *methods;
  BGSSaveFormBuffer *buffer;
};
extern void PathingStreamSaveGame_ctor(PathingStreamSaveGame *, BGSSaveFormBuffer *);
extern void PathingStreamSaveGame_dtor(PathingStreamSaveGame *);

struct BGSProcedureFollowExecState {
  void *methods;
  ReferenceHandle followHandle;
  ProcedureItem *target, *location, *destination;
  SavedPath *path;
  void *followData;
  SavedPath *previousPath;
  char savedLocation[0x14];
  float delay, distance, speed, timer;
  char followState[4];
  bool flags[6];
  void SaveGame(BGSSaveFormBuffer *out, void *context) const;
};
// src: RTTI BGSProcedureFollowExecState, save virtual
void BGSProcedureFollowExecState::SaveGame(BGSSaveFormBuffer *out,
                                           void *) const {
  bool hasTarget = target != 0, hasLocation = location != 0,
       hasDestination = destination != 0;
  {
    ReferenceHandle handle = followHandle;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID_TESForm(out, resolved.value, false);
    resolved.release();
  }
  out->SaveData(&hasTarget, sizeof(hasTarget));
  if (hasTarget) {
    BGSSaveGameBuffer_SaveString(out, BSFixedString_QString(target->methods->type(target)), false);
    target->methods->save(target, out);
  }
  out->SaveData(&hasLocation, sizeof(hasLocation));
  if (hasLocation) {
    BGSSaveGameBuffer_SaveString(out, BSFixedString_QString(location->methods->type(location)), false);
    location->methods->save(location, out);
  }
  out->SaveData(&hasDestination, sizeof(hasDestination));
  if (hasDestination) {
    BGSSaveGameBuffer_SaveString(out, BSFixedString_QString(destination->methods->type(destination)),
                  false);
    destination->methods->save(destination, out);
  }
  out->SaveData(&distance, sizeof(distance));
  out->SaveData(&speed, sizeof(speed));
  out->SaveData(&timer, sizeof(timer));
  PathingStreamSaveGame archive;
  PathingStreamSaveGame_ctor(&archive, out);
  SavedPath *first = path;
  if (first)
    _InterlockedIncrement(&first->references);
  archive.methods->writePath(&archive, &first);
  out->SaveData(&flags[0], sizeof(flags[0]));
  out->SaveData(&flags[1], sizeof(flags[1]));
  out->SaveData(&flags[2], sizeof(flags[2]));
  out->SaveData(&flags[3], sizeof(flags[3]));
  out->SaveData(&flags[4], sizeof(flags[4]));
  SavedPath *previous = previousPath;
  if (previous)
    _InterlockedIncrement(&previous->references);
  archive.methods->writePath(&archive, &previous);
  SavedPath::release(previous);
  archive.methods->writeLocation(&archive, &savedLocation);
  out->SaveData(&delay, sizeof(delay));
  out->SaveData(&flags[5], sizeof(flags[5]));
  SavedPath::release(first);
  PathingStreamSaveGame_dtor(&archive);
}
}   // namespace ns_BGSProcedureFollowExecState_SaveGame

// @f4 0x1406db9b0
namespace ns_BGSProcedureFollowExecState_LoadGame {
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

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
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

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};

// src: RTTI (BSPathingSolution)
class BSPathingSolution
{
public:
    virtual ~BSPathingSolution();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSActorPathingMessageQueue)
class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue* BSActorPathingMessageQueue_ctor();                 // constructor
    void* BSActorPathingMessageQueue_scalar_deleting_dtor(uint32_t flags);                          // scalar deleting destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { BSActorPathingMessageQueue_scalar_deleting_dtor(1); }

    volatile long m_refCount;   // 00
    uint8_t pad04[0x38 - 0x04];
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    __forceinline BSTSmartPointer& operator=(T* pointer)
    {
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                old->Destroy();
        }
        return *this;
    }

    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U>& other)
    {
        return *this = static_cast<T*>(other.m_pointer);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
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

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathManager)
class BSPathManager
{
public:
    static BSPathManager* QInstance();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool async);
};

extern bool bUseTargetNotFollowingPathBehaviorS_uValue_str;      // allows the target-not-following path

// src: PC_PDB_2019 (CompanionWarpUtil)
struct CompanionWarpUtil
{
    uint8_t pad00[0x0c];
};

// src: PC_PDB_2019 (BGSProcedureFollowExecState)
class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*);

    // src: reasoned name (sets TargetNotFollowingPath and starts the path build)
    __forceinline void SetTargetNotFollowingPath(bool value)
    {
        bool& current = TargetNotFollowingPath;
        if (current != value && current) {
            ClearTargetNotFollowingPathData();
            fDelayUntilMove = FLT_MAX;
        }
        current = value;
        if (value && spTargetNotFollowingPathRequest.m_pointer && !spTargetNotFollowingPathNextPath.m_pointer) {
            void* memory = GetMemoryManager().Allocate(sizeof(BSActorPathingMessageQueue), 0, false);
            BSActorPathingMessageQueue* queue = 0;
            if (memory)
                queue = static_cast<BSActorPathingMessageQueue*>(memory)->BSActorPathingMessageQueue_ctor();
            spTargetNotFollowingPathBuildingQueue = queue;
            BSTSmartPointer<BSPathingRequest> request(spTargetNotFollowingPathRequest);
            BSPathManager::QInstance()->BuildPath(request, spTargetNotFollowingPathBuildingQueue, true);
            request.Release();
        }
    }

protected:
    void ClearTargetNotFollowingPathData();

public:
    BSPointerHandle<TESObjectREFR> hTarget;                                             // 08
    const IAIWorldLocation* pEndWhenFollowerAtLocation;                                 // 10
    const IAIWorldLocation* pEndWhenLeaderAtLocation;                                   // 18
    const IAIWorldLocation* pEndWhenLeaderLeavesLocation;                               // 20
    BSTSmartPointer<PathingRequest> spRequest;                                          // 28
    BSTSmartPointer<BSActorPathingMessageQueue> spTargetNotFollowingPathBuildingQueue;  // 30
    BSTSmartPointer<PathingRequest> spTargetNotFollowingPathRequest;                    // 38
    BSTSmartPointer<BSPathingSolution> spTargetNotFollowingPathNextPath;                // 40
    CompanionWarpUtil WarpUtil;                                                         // 48
    float SpliceParameter;                                                              // 54
    float fPursueTimer;                                                                 // 58
    float fFollowRadiusMin;                                                             // 5c
    float fFollowRadiusMax;                                                             // 60
    float fDelayUntilMove;                                                              // 64
    bool bNeedLOS;                                                                      // 68
    bool bAccompany;                                                                    // 69
    bool bOnlyNeedLOS;                                                                  // 6a
    bool bWarnToLeave;                                                                  // 6b
    bool bProtectLeader;                                                                // 6c
    bool TargetNotFollowingPath;                                                        // 6d
};

// src: reasoned name (exchanges two values)
template <class T>
inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// src: PC_PDB_2019 0x1406db9b0
void BGSProcedureFollowExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasEndWhenFollowerAtLocation = false;
    bool bhasEndWhenLeaderAtLocation = false;
    bool bhasEndWhenLeaderLeavesLocation = false;
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenFollowerAtLocation, sizeof(bhasEndWhenFollowerAtLocation), sizeof(bhasEndWhenFollowerAtLocation));
    if (bhasEndWhenFollowerAtLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenFollowerAtLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenLeaderAtLocation, sizeof(bhasEndWhenLeaderAtLocation), sizeof(bhasEndWhenLeaderAtLocation));
    if (bhasEndWhenLeaderAtLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenLeaderAtLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenLeaderLeavesLocation, sizeof(bhasEndWhenLeaderLeavesLocation), sizeof(bhasEndWhenLeaderLeavesLocation));
    if (bhasEndWhenLeaderLeavesLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenLeaderLeavesLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&fPursueTimer, sizeof(fPursueTimer), sizeof(fPursueTimer));
    apLoadGameBuffer->LoadDataEndian(&fFollowRadiusMin, sizeof(fFollowRadiusMin), sizeof(fFollowRadiusMin));
    apLoadGameBuffer->LoadDataEndian(&fFollowRadiusMax, sizeof(fFollowRadiusMax), sizeof(fFollowRadiusMax));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spRequest = sprequest;
    apLoadGameBuffer->LoadDataEndian(&bNeedLOS, sizeof(bNeedLOS), sizeof(bNeedLOS));
    apLoadGameBuffer->LoadDataEndian(&bAccompany, sizeof(bAccompany), sizeof(bAccompany));
    apLoadGameBuffer->LoadDataEndian(&bOnlyNeedLOS, sizeof(bOnlyNeedLOS), sizeof(bOnlyNeedLOS));
    apLoadGameBuffer->LoadDataEndian(&bWarnToLeave, sizeof(bWarnToLeave), sizeof(bWarnToLeave));
    apLoadGameBuffer->LoadDataEndian(&bProtectLeader, sizeof(bProtectLeader), sizeof(bProtectLeader));
    stream.Stream().ReadRequest(sprequest);
    spTargetNotFollowingPathRequest = sprequest;
    stream.Stream().ReadSolution(spTargetNotFollowingPathNextPath);
    apLoadGameBuffer->LoadDataEndian(&SpliceParameter, sizeof(SpliceParameter), sizeof(SpliceParameter));
    apLoadGameBuffer->LoadDataEndian(&TargetNotFollowingPath, sizeof(TargetNotFollowingPath), sizeof(TargetNotFollowingPath));
    SetTargetNotFollowingPath(TargetNotFollowingPath && bUseTargetNotFollowingPathBehaviorS_uValue_str);
    if (fFollowRadiusMin > fFollowRadiusMax)
        Swap(fFollowRadiusMin, fFollowRadiusMax);
    sprequest.Release();
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace ns_BGSProcedureFollowExecState_LoadGame

// @f4 0x1406dbf10
namespace ns_BGSProcedureFollowExecState_InitLoadGame {
class ActorProcess;
class Actor
{
public:
    unsigned char actorState[0x300];
    ActorProcess* currentProcess;
};
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
private:
    unsigned char loadState[0x20];
};
class BGSLoadFormData
{
public:
    Actor* GetActor();
    unsigned char formState[0x20];
    uint16_t flags;
    bool SkipActorInitialization() const { return ((flags >> 5) & 1) != 0; }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};
class IAIWorldLocation
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void InitLoadGame(BGSLoadFormBuffer*) const;
};
class CompanionWarpUtil
{
public:
    void Initialize(unsigned int, float, unsigned int, bool);
    unsigned char state[12];
};
class TESObjectREFR;
template<unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle
{
public:
    unsigned int value;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

extern void AIProcess_SetFollowTarget(ActorProcess*, const ReferenceHandle&);
extern unsigned int uFollowingCompanionFailsBeforeWarpAttempt_uValue_str;
extern float fFollowingCompanionFailsAtDistanceRatio_uValue_str;

class IProcedureTreeExecState
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void InitLoadGame(BGSLoadFormBuffer*);
};
template<class Item, class Base> class BGSTypedItem : public Base {};

class BGSProcedureFollowExecState : public BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    ReferenceHandle hTarget;
    const IAIWorldLocation* pEndWhenFollowerAtLocation;
    const IAIWorldLocation* pEndWhenLeaderAtLocation;
    const IAIWorldLocation* pEndWhenLeaderLeavesLocation;
    void* spRequest;
    void* spTargetNotFollowingPathBuildingQueue;
    void* spTargetNotFollowingPathRequest;
    void* spTargetNotFollowingPathNextPath;
    CompanionWarpUtil WarpUtil;
};

// src: PC_PDB_2019 0x1406dbf10
void BGSProcedureFollowExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!apLoadGameBuffer->SkipActorInitialization())
    {
        Actor* actor = apLoadGameBuffer->GetActor();
        if (actor && actor->currentProcess)
        {
            ReferenceHandle target = hTarget;
            AIProcess_SetFollowTarget(actor->currentProcess, target);
        }
    }
    WarpUtil.Initialize(uFollowingCompanionFailsBeforeWarpAttempt_uValue_str, fFollowingCompanionFailsAtDistanceRatio_uValue_str, 150, true);
    if (pEndWhenFollowerAtLocation)
        pEndWhenFollowerAtLocation->InitLoadGame(apLoadGameBuffer);
    if (pEndWhenLeaderAtLocation)
        pEndWhenLeaderAtLocation->InitLoadGame(apLoadGameBuffer);
    if (pEndWhenLeaderLeavesLocation)
        pEndWhenLeaderLeavesLocation->InitLoadGame(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureFollowExecState_InitLoadGame

// @f4 0x1406deb00
namespace ns_BGSProcedureFollowExecState_SetTargetNotFollowingPath {
extern "C" void BGSProcedureFollowExecState_ClearTargetNotFollowingPathData(void* self);

extern "C" void BGSProcedureFollowExecState_SetTargetNotFollowingPath(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t old = p[0x6D];
    if (old != value && old != 0) {
        BGSProcedureFollowExecState_ClearTargetNotFollowingPathData(self);
        *reinterpret_cast<uint32_t*>(p + 0x64) = 0x7F7FFFFF;
        p[0x6D] = value;
        return;
    }
    p[0x6D] = value;
}
}   // namespace ns_BGSProcedureFollowExecState_SetTargetNotFollowingPath

// @f4 0x1406deb50
namespace ns_BGSProcedureFollowExecState_ClearTargetNotFollowingPathData {
extern "C" void BSActorPathingMessageQueue_scalar_deleting_dtor(void* self, uint32_t flag);
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct RefCounted8 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x28];
    uint8_t* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint8_t unk48[0xc];
    uint32_t unk54;
};

extern "C" void BGSProcedureFollowExecState_ClearTargetNotFollowingPathData(Cls* self)
{
    void* p30 = self->unk30;
    if (p30 != nullptr) {
        self->unk30 = nullptr;
        RefCounted* rc = static_cast<RefCounted*>(p30);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_dtor(p30, 1);
        }
    }

    void* p38 = self->unk38;
    if (p38 != nullptr) {
        self->unk38 = nullptr;
        RefCounted8* rc = static_cast<RefCounted8*>(p38);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p38);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p38, 1);
        }
    }

    void* p40 = self->unk40;
    if (p40 != nullptr) {
        self->unk40 = nullptr;
        RefCounted* rc = static_cast<RefCounted*>(p40);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingSolution_dtor(p40);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p40, false);
        }
    }

    uint8_t* p28 = self->unk28;
    self->unk54 = 0xff7fffffU;
    if (p28 != nullptr) {
        *reinterpret_cast<uint32_t*>(p28 + 0x90) = 0;
        uint8_t* p28b = self->unk28;
        *(p28b + 0x13a) = 0;
    }
}
}   // namespace ns_BGSProcedureFollowExecState_ClearTargetNotFollowingPathData

// @f4 0x1406defc0
namespace ns_BGSProcedureFollowExecState_CheckForPlayerFollowerWarping {
extern "C" bool CompanionWarpUtil_UpdateTrackerAndCheckIfReadyToRun(void* self);
extern "C" void CompanionWarpUtil_Initialize(void* self, int a, float b, int c, uint8_t d);
extern "C" bool CompanionWarpUtil_CheckDistancesWarpRequest(void* self, void* a, void* b, int c);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" int uFollowingCompanionFailsBeforeWarpAttempt_uValue_str;
extern "C" float fFollowingCompanionFailsAtDistanceRatio_uValue_str;

struct Cls {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x18];
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BGSProcedureFollowExecState_CheckForPlayerFollowerWarping(Cls* self, void* a, void* b)
{
    if (b == TESObjectREFR_pPlayerRefr) {
        if (CompanionWarpUtil_UpdateTrackerAndCheckIfReadyToRun(&self->unk30[0x18])) {
            CompanionWarpUtil_Initialize(&self->unk30[0x18], uFollowingCompanionFailsBeforeWarpAttempt_uValue_str, fFollowingCompanionFailsAtDistanceRatio_uValue_str, 0x96, 0);
            if (CompanionWarpUtil_CheckDistancesWarpRequest(&self->unk30[0x18], a, b, 0)) {
                void* ptr = self->unk28;
                if (ptr != nullptr) {
                    self->unk28 = nullptr;
                    RefCounted* rc = static_cast<RefCounted*>(ptr);
                    if (_InterlockedDecrement(&rc->refCount) == 0) {
                        void** vtbl = *reinterpret_cast<void***>(rc);
                        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
                    }
                }
            }
        }
    }
}
}   // namespace ns_BGSProcedureFollowExecState_CheckForPlayerFollowerWarping

// @f4 0x1406df080
namespace ns_BGSProcedureFollow_lambda_097edaa3_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFollow_lambda_097edaa3_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureFollow_lambda_097edaa3_operator_call

// @f4 0x1406df0b0
namespace ns_BGSProcedureFollow_lambda_6c11690d_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFollow_lambda_6c11690d_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureFollow_lambda_6c11690d_operator_call

// @f4 0x1406df700
namespace ns_UnitTestBGSProcedureFollow {
// A string as the registry keys it (a pointer to pooled text).
struct DF700Name {
    void* data;
};

// An object made by a factory (deleted through its virtual destructor).
class DF700Object {
public:
    virtual ~DF700Object();
};

// A factory filed in the registry: slot 1 makes an object.
class DF700Factory {
public:
    virtual void Unk00();
    virtual DF700Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct DF700Entry {
    const void* key;            // 00
    DF700Factory* factory;      // 08
    DF700Entry* next;           // 10
};

// The factory registry.
struct DF700Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    DF700Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    DF700Entry* entries;         // 1820
};

extern DF700Name BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;   // the first registered type name
extern DF700Name BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;   // the second registered type name

DF700Registry* BSTSingletonImplicit_QInstance_IProcedure();                                        // the factory registry
void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline DF700Entry* DF700Find(DF700Registry* registry, const DF700Name& key)
{
    DF700Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
    DF700Entry* entries = registry->entries;
    if (entries) {
        DF700Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline DF700Object* DF700Make(DF700Registry* registry, const DF700Name& name)
{
    DF700Object* object = NULL;
    DF700Entry* entry = DF700Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (touches two registered types; the real name is not known yet).
// Makes and at once deletes one object of each of the two registered types.
void UnitTestBGSProcedureFollow()
{
    delete DF700Make(BSTSingletonImplicit_QInstance_IProcedure(), BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes);
    delete DF700Make(BSTSingletonImplicit_QInstance_IProcedure(), BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes);
}
}   // namespace ns_UnitTestBGSProcedureFollow

// @f4 0x1406df840
namespace ns_BGSProcedureFollow_lambda_928e0092_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFollow_lambda_928e0092_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFollow_lambda_928e0092_operator_call

// @f4 0x1406df8c0
namespace ns_BGSProcedureFollow_lambda_4de2c0dd_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFollow_lambda_4de2c0dd_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFollow_lambda_4de2c0dd_operator_call

// @f4 0x1406df9b0
namespace ns_BGSProcedureFollow_lambda_5b5aa13d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureFollow_lambda_5b5aa13d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProcedureFollow_lambda_5b5aa13d_operator_call

// @f4 0x1406df9d0
namespace ns_BGSProcedureFollow_lambda_5b5aa13d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureFollow_lambda_5b5aa13d_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureFollow_lambda_5b5aa13d_helper_func_cdecl

// @f4 0x1406dfa20
namespace ns_BGSProcedureFollow_lambda_aa7cdf15_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFollow_lambda_aa7cdf15_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureFollow_lambda_aa7cdf15_operator_call

// @f4 0x1406dfa70
namespace ns_BGSProcedureFollow_lambda_aa7cdf15_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFollow_lambda_aa7cdf15_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureFollow_lambda_aa7cdf15_helper_func_cdecl

// @f4 0x1406dfaf0
namespace ns_BGSProcedureFollow_lambda_158cdf1c_operator_call {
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
int BGSProcedureFollow_lambda_158cdf1c_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureFollow_lambda_158cdf1c_operator_call

// @f4 0x1406dfb30
namespace ns_BGSProcedureFollow_lambda_59cf5207_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureFollow_lambda_59cf5207_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSProcedureFollow_lambda_59cf5207_operator_call

// @f4 0x1406dfb70
namespace ns_BGSProcedureFollow_lambda_c556db2e_operator_call {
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
int BGSProcedureFollow_lambda_c556db2e_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureFollow_lambda_c556db2e_operator_call

// @f4 0x1406dfc10
namespace ns_CombatManager_ForEachCombatGroupTargetingActor_EnterIntoCombatToProtectLeaderFunctor {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool CombatGroup_IsTarget(Item* item, void* arg);
int EnterIntoCombatToProtectLeaderFunctor_operator_call(void* visitor, Item* item);

int CombatManager_ForEachCombatGroupTargetingActor_EnterIntoCombatToProtectLeaderFunctor(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && CombatGroup_IsTarget(item, arg))
        {
            result = EnterIntoCombatToProtectLeaderFunctor_operator_call(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_CombatManager_ForEachCombatGroupTargetingActor_EnterIntoCombatToProtectLeaderFunctor

// @f4 0x1406dfce0
namespace ns_AutoRegisterCreator_ctor_BGSProcedureFollow {
class BGSProcedureFollow;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureFollow, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureFollow

// @f4 0x1406dfd30
namespace ns_AutoRegisterCreator_ctor_BGSProcedureFollowTo {
class BGSProcedureFollowTo;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureFollowTo, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureFollowTo

// @f4 0x1406dfd80
namespace ns_AutoRegisterFactory_ctor_BGSProcedureFollow {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureFollow;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureFollow(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureFollow;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureFollow

// @f4 0x1406dfdd0
namespace ns_AutoRegisterFactory_ctor_BGSProcedureFollowTo {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureFollowTo;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureFollowTo(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureFollowTo;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureFollowTo

// @f4 0x1406dfe30
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowParamTypes_ctor

// @f4 0x1406dfe80
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_ctor {
struct ProcedureCondition;
struct ProcedureParameter;

struct ConditionList
{
    ProcedureCondition* entries;
    uint32_t count;

    ConditionList() throw();
};

struct ConditionLock
{
    uint32_t state;
    uint32_t ownerThread;

    ConditionLock() throw();
};

void BSTArrayHeapAllocator_ctor(ConditionList* conditions) throw();
void BSTArrayBase_ctor(ConditionLock* lock) throw();

inline ConditionList::ConditionList() throw()
{
    BSTArrayHeapAllocator_ctor(this);
}

inline ConditionLock::ConditionLock() throw()
{
    BSTArrayBase_ctor(this);
}

struct ProcedureConditions
{
    ConditionList list;
    ConditionLock lock;
    bool enabled;

    ProcedureConditions() throw() : enabled(false) {}
};

class BGSProcedureBase
{
public:
    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t parameterCount;
    ProcedureParameter* parameters;

    BGSProcedureBase() throw() : parameterCount(0), parameters(0) {}
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowToParamTypes[];

template <class Base, const BGSProcedureParamInfo* ParameterTypes>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() throw() {}
    BGSProcedureTyped* BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_ctor();
};

template <>
BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_ctor()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_ctor

// @f4 0x1406dff40
namespace ns_BGSProcedureFollow_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFollow)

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
class BGSProcedureFollow : public BGSProcedureBase
{
public:
    BGSProcedureFollow();
};

BGSProcedureFollow::BGSProcedureFollow()
{
}
}   // namespace ns_BGSProcedureFollow_ctor

// @f4 0x1406dff90
namespace ns_BGSProcedureFollowTo_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);

struct ProcedureParamsArray
{
    BSTArrayHeapAllocator kAlloc;
    BSTArrayBase kBase;

    ProcedureParamsArray()
    {
        BSTArrayHeapAllocator_ctor(&kAlloc);
        BSTArrayBase_ctor(&kBase);
    }
};

struct ProcedureSub28
{
    uint32_t uiField28;
    void* pField30;
    ProcedureSub28() : uiField28(0), pField30(nullptr) {}
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : bFlag20(false) {}
    virtual ~BGSProcedureBase();

    ProcedureParamsArray kParams;
    bool bFlag20;
    uint32_t uiUnk24;
    ProcedureSub28 kSub28;
};

class BGSProcedureFollowTo : public BGSProcedureBase
{
public:
    BGSProcedureFollowTo();
    virtual ~BGSProcedureFollowTo();

    bool bProtectLeader;
};

// src: PC_PDB_2019 0x1406dff90
BGSProcedureFollowTo::BGSProcedureFollowTo()
    : bProtectLeader(false)
{
}
}   // namespace ns_BGSProcedureFollowTo_ctor

// @f4 0x1406e01a0
namespace ns_EnterIntoCombatToProtectLeaderFunctor_operator_call {
// src: PC_PDB_2019 0x1406e01a0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class NiRefObject
{
public:
	virtual ~NiRefObject();       // 0x00
	virtual void DeleteThis();    // 0x08
	long m_uiRefCount;            // 0x08

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

class BSHandleRefObject : public NiRefObject
{
};

// The handle-carrying base subobject sits at 0x20.
class ActorBaseObject
{
public:
	virtual void Unk_00();
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
};

class Actor : public ActorBaseObject, public BSHandleRefObject
{
public:
	bool IsInCombatantFaction() const;
	bool AreCombatTargetsInCombatantFaction() const;
};

template <class T> class NiPointer
{
public:
	T* m_pObject;
};

template <unsigned int Index, unsigned int Age> class BSUntypedPointerHandle
{
public:
	unsigned int iBits;
};

template <class T, class Untyped> class BSPointerHandle
{
public:
	unsigned int iBits;
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
	static bool __declspec(noalias) GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class AIProcess
{
public:
	bool EnterCombat(Actor* apTarget, Actor* apCombatant, Actor* apOther);
};

struct CombatMember
{
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle;   // 0x00
	unsigned int unk04;                                              // 0x04
	unsigned long long unk08;                                        // 0x08
	unsigned long long unk10;                                        // 0x10
};

class CombatMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class CombatGroup
{
public:
	unsigned int uiGroupID;                                          // 0x00
	unsigned int uiGroupNum;                                         // 0x04
	unsigned long long unk08;                                        // 0x08
	unsigned long long unk10;                                        // 0x10
	unsigned long long unk18;                                        // 0x18
	CombatMemberArray MemberArray;                                   // 0x20
};

// PROCESS_TYPE_HIGH is the low value.
int Actor_GetProcessLevel(Actor* apActor);

namespace
{
	class EnterIntoCombatToProtectLeaderFunctor
	{
	public:
		BSContainer::ForEachResult operator()(CombatGroup* apGroup);

		Actor* pActor;        // 0x00
		AIProcess* pProc;     // 0x08
		bool bEntered;        // 0x10
	};
}

BSContainer::ForEachResult EnterIntoCombatToProtectLeaderFunctor::operator()(CombatGroup* apGroup)
{
	for (unsigned int i = 0; i < apGroup->MemberArray.size; ++i)
	{
		NiPointer<Actor> spActor;
		spActor.m_pObject = nullptr;
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle =
			static_cast<CombatMember*>(apGroup->MemberArray.data)[i].handle;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spActor);
		Actor* pActor = spActor.m_pObject;
		if (pActor != nullptr)
		{
			if (Actor_GetProcessLevel(pActor) == 0
				&& (!pActor->IsInCombatantFaction() || !pActor->AreCombatTargetsInCombatantFaction())
				&& pProc->EnterCombat(this->pActor, pActor, nullptr))
			{
				bEntered = true;
				i = apGroup->MemberArray.size;
			}
			pActor->DecRefCount();
		}
	}
	return BSContainer::kContinue;
}
}   // namespace ns_EnterIntoCombatToProtectLeaderFunctor_operator_call

// @f4 0x1406e0280
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFollow {
struct ProcedureCreator
{
    const void* dispatch;

    ProcedureCreator* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFollow(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const IBSTCreator_IProcedure_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ProcedureCreator* ProcedureCreator::AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFollow(uint32_t flags)
{
    dispatch = IBSTCreator_IProcedure_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFollow

// @f4 0x1406e02d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFollowTo {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureFollowTo_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFollowTo

// @f4 0x1406e0320
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFollow {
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
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFollow(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFollow

// @f4 0x1406e0370
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFollowTo {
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
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFollowTo(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFollowTo

// @f4 0x1406e03c0
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataRef {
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
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataRef(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataRef

// @f4 0x1406e0410
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFollowParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureFollowParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFollowParamTypes

// @f4 0x1406e0470
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFollowToParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureFollowToParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFollowToParamTypes

// @f4 0x1406e04d0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureFollowExecState {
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
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureFollowExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureFollowExecState

// @f4 0x1406e0520
namespace ns_BSTDerivedCreator_BGSProcedureFollow_IProcedure_scalar_deleting_dtor {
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
//   BSTDerivedCreator<BGSProcedureFollow, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFollow_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureFollow_IProcedure_scalar_deleting_dtor

// @f4 0x1406e0570
namespace ns_BSTDerivedCreator_BGSProcedureFollowTo_IProcedure_scalar_deleting_dtor {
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
//   BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFollowTo_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureFollowTo_IProcedure_scalar_deleting_dtor

// @f4 0x1406e05c0
namespace ns_BGSProcedureFollow_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFollow, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFollow
{
public:
	virtual ~BGSProcedureFollow() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFollow_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureFollow::BGSProcedureFollow_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureFollow::~BGSProcedureFollow();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureFollow_scalar_deleting_dtor

// @f4 0x1406e0620
namespace ns_BGSProcedureFollowExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureFollowExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureFollowExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureFollowExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureFollowExecState_scalar_deleting_dtor

// @f4 0x1406e0680
namespace ns_BGSProcedureFollowTo_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFollowTo, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFollowTo
{
public:
	virtual ~BGSProcedureFollowTo() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFollowTo_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureFollowTo::BGSProcedureFollowTo_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureFollowTo::~BGSProcedureFollowTo();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureFollowTo_scalar_deleting_dtor

// @f4 0x1406e0820
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureFollow_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureFollow_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFollow_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e0840
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureFollowTo_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureFollowTo_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFollowTo_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e0860
namespace ns_BGSProcedureFollow_GetAllowPreferredSpeed {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t BGSProcedureFollow_GetNumParamsExpected();  // vtable slot 17
    virtual bool GetCanSucceed();  // vtable slot 21
    virtual bool GetAllowPreferredSpeed();  // vtable slot 27
};

// Always answers false for this class.
bool BGSProcedureFollow::GetAllowPreferredSpeed()
{
    return false;
}
}   // namespace ns_BGSProcedureFollow_GetAllowPreferredSpeed

// @f4 0x1406e0870
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_GetAt {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_GetAt

// @f4 0x1406e0880
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_GetAt {
struct Object
{
    uint64_t* NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_GetAt(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object::NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_GetAt(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_GetAt

// @f4 0x1406e0890
namespace ns_BGSProcedureFollow_GetCanSucceed {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t BGSProcedureFollow_GetNumParamsExpected();  // vtable slot 17
    virtual bool GetCanSucceed();  // vtable slot 21
    virtual bool GetAllowPreferredSpeed();  // vtable slot 27
};

// Always answers false for this class.
bool BGSProcedureFollow::GetCanSucceed()
{
    return false;
}
}   // namespace ns_BGSProcedureFollow_GetCanSucceed

// @f4 0x1406e08a0
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataRef {
// src: reasoned name

extern unsigned char kPackageDataRef2TypeName_2[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataRef()
{
    return kPackageDataRef2TypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataRef

// @f4 0x1406e08b0
namespace ns_BSPathingRequest_GetFaceTargetAtGoal {
bool BSPathingRequest_GetFaceTargetAtGoal(const void* self)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x83) & 0xcu) != 0;
}
}   // namespace ns_BSPathingRequest_GetFaceTargetAtGoal

// @f4 0x1406e08c0
namespace ns_BSPathingGoal_GetGoalAngleToFace {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void BSPathingGoal_GetZAngle(Object*, void*, float);

void BSPathingGoal_GetGoalAngleToFace(Object* apThis, float afArg1)
{
	BSPathingGoal_GetZAngle(apThis, &apThis->k10, afArg1);
}
}   // namespace ns_BSPathingGoal_GetGoalAngleToFace

// @f4 0x1406e08d0
namespace ns_BSPathingRequest_GetGoalAngleToFace {
struct BSPathingRequest_GetGoalAngleToFace_Target
{
    uint8_t data[0x10];
};

struct BSPathingRequest_GetGoalAngleToFace_Part
{
    void BSPathingGoal_GetZAngle(BSPathingRequest_GetGoalAngleToFace_Target* target, float amount);
    void Update(float amount) { BSPathingGoal_GetZAngle(&target, amount); }
    uint8_t              data[0x10];
    BSPathingRequest_GetGoalAngleToFace_Target target; // 0x10
};

// Reasoned: updates the part at 0x48 toward the target at 0x58.
struct BSPathingRequest_GetGoalAngleToFace_Owner
{
    void BSPathingRequest_GetGoalAngleToFace(float amount);

    uint8_t              unk00[0x48];
    BSPathingRequest_GetGoalAngleToFace_Part   part;   // 0x48 (its target at 0x58)
};

void BSPathingRequest_GetGoalAngleToFace_Owner::BSPathingRequest_GetGoalAngleToFace(float amount)
{
    part.Update(amount);
}
}   // namespace ns_BSPathingRequest_GetGoalAngleToFace

// @f4 0x1406e08e0
namespace ns_CombatGroup_GetMember {
// A 32-bit id (copied by its own constructor, so it is returned through memory).
struct CombatGroup_GetMember_Id
{
    CombatGroup_GetMember_Id(const CombatGroup_GetMember_Id& o) : value(o.value) {}
    uint32_t value;
};

struct CombatGroup_GetMember_Entry
{
    CombatGroup_GetMember_Id id;
    uint8_t          unk04[0x14];
};

// Reasoned: the id of entry i (24-byte entries at 0x20).
struct CombatGroup_GetMember_Table
{
    CombatGroup_GetMember_Id CombatGroup_GetMember(uint32_t index) const;

    uint8_t              unk00[0x20];
    CombatGroup_GetMember_Entry* entries; // 0x20
};

CombatGroup_GetMember_Id CombatGroup_GetMember_Table::CombatGroup_GetMember(uint32_t index) const
{
    return entries[index].id;
}
}   // namespace ns_CombatGroup_GetMember

// @f4 0x1406e0900
namespace ns_ActorState_GetMoveMode {
void ActorState_DoGetMoveMode();

void ActorState_GetMoveMode(void)
{
    ActorState_DoGetMoveMode();
    return;
}
}   // namespace ns_ActorState_GetMoveMode

// @f4 0x1406e0910
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFollowParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFollowParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureFollowParamTypes(const void*, uint32_t index)
{
    return kProcedureFollowParamTypes_2[index].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFollowParamTypes

// @f4 0x1406e0930
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFollowToParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFollowToParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureFollowToParamTypes(const void*, uint32_t index)
{
    return kProcedureFollowToParamTypes_2[index].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFollowToParamTypes

// @f4 0x1406e0950
namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_GetSize {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_GetSize(UnkObject* self) {
    return self->unk12;
}
}   // namespace ns_NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_GetSize

// @f4 0x1406e0960
namespace ns_BSPathingRequest_GetSoftGoalRadius {
extern "C" uint8_t BSPathingRequest_GetSoftGoalRadius(void* param_rcx);

uint8_t BSPathingRequest_GetSoftGoalRadius(void* param_rcx) {
    struct UnkStruct {
        uint8_t unk00[0x83];
        uint8_t field_83;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint8_t val = self->field_83;
    bool result = ((val & 0x3) == 1);

    return (uint8_t)result;
}
}   // namespace ns_BSPathingRequest_GetSoftGoalRadius

// @f4 0x1406e0980
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataRef {
extern int IAIWorldLocationHandle_QTypeS_local_static_guard;
extern unsigned char IAIWorldLocationHandle_QTypeS_str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_IAIWorldLocationHandle_QTypeS_str();

void* BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataRef()
{
    if ((IAIWorldLocationHandle_QTypeS_local_static_guard & 1) == 0)
    {
        IAIWorldLocationHandle_QTypeS_local_static_guard = IAIWorldLocationHandle_QTypeS_local_static_guard | 1;
        BSFixedString_ctor_char(IAIWorldLocationHandle_QTypeS_str, "Location");
        atexit_atonexit(atexit_IAIWorldLocationHandle_QTypeS_str);
    }
    return IAIWorldLocationHandle_QTypeS_str;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataRef

// @f4 0x1406e0a30
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFollowParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFollowParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureFollowParamTypes(const void*, uint32_t index)
{
    return kProcedureFollowParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFollowParamTypes

// @f4 0x1406e0a50
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFollowToParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFollowToParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureFollowToParamTypes(const void*, uint32_t index)
{
    return kProcedureFollowToParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFollowToParamTypes

// @f4 0x1406e0a70
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureFollowParamTypes {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo kProcedureFollowParamTypes_0_pTypeCheck[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamType_kProcedureFollowParamTypes(const void* object, uint32_t index)
{
    return kProcedureFollowParamTypes_0_pTypeCheck[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureFollowParamTypes

// @f4 0x1406e0a90
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureFollowToParamTypes {
extern "C" {
    extern void* kProcedureFollowToParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureFollowToParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureFollowToParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureFollowToParamTypes

// @f4 0x1406e0ab0
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureFollowParamTypes_0_pTypeCheck.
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

extern Entry kProcedureFollowParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowParamTypes(uint32_t a_index)
{
    kProcedureFollowParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowParamTypes

// @f4 0x1406e0ad0
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowToParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowToParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureFollowToParamTypes_0_pTypeCheck.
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

extern Entry kProcedureFollowToParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowToParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowToParamTypes(uint32_t a_index)
{
    kProcedureFollowToParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFollowToParamTypes

// @f4 0x1406e0af0
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataRef {
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataRef;

// src: RTTI
class IPackageDataTypeCheck
{
public:
    virtual ~IPackageDataTypeCheck();
};

// src: RTTI
template <class Interface, class Data>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck
{
public:
    BGSPackageDataTypeCheck() {}
    virtual ~BGSPackageDataTypeCheck();
};

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef> LocationRefCheck;

// The function's static checker and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern LocationRefCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
extern uint32_t         BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef;

void atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef();                       // destroys the checker at exit
int  atexit_atonexit(void (*function)());     // atexit

// Returns the type check for world-location packages given a reference (built on first use).
IPackageDataTypeCheck* BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataRef()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataRef.BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef>::BGSPackageDataTypeCheck();
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataRef

// @f4 0x1406e0b60
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowParamTypes_QType

// @f4 0x1406e0b70
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowToParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_QType

// @f4 0x1406e0b80
namespace ns_BGSTypedItem_BGSProcedureFollowExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureFollowExecState;

class BGSProcedureFollowExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureFollowExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureFollowExecState_IProcedureTreeExecState_QType

// @f4 0x1406e0b90
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureFollowParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowParamTypes_QTypeS

// @f4 0x1406e0ba0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFollowToParamTypes_QTypeS

// @f4 0x1406e0bb0
namespace ns_BSPathingStream_Trait_Read_BSPathingSolution {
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
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
};


void BSPathingStream_Trait_Read_BSPathingSolution(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s14();
    return;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingSolution

// @f4 0x1406e0bc0
namespace ns_MovementParameters_SetParameters {
struct Point3
{
    float x;
    float y;
    float z;
};

struct Transform
{
    char pad00[0x10];
    Point3 position;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scale;
};

void MovementParameters_SetParameters(Transform* transform, float rotX, float rotY, float rotZ, const Point3* position, float scale)
{
    transform->rotationX = rotX;
    transform->rotationY = rotY;
    transform->rotationZ = rotZ;
    transform->position = *position;
    transform->scale = scale;
}
}   // namespace ns_MovementParameters_SetParameters

// @f4 0x1406e0c00
namespace ns_BSPathingStream_Trait_Write_BSPathingSolution {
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
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSPathingStream_Trait_Write_BSPathingSolution(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSPathingSolution

// @f4 0x142a5ae80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFollow {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFollow();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFollow() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFollow);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFollow

// @f4 0x142a5aeb0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFollow {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFollow(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFollow

// @f4 0x142a5aec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFollow {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFollow;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFollow(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFollow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFollow

// @f4 0x142a5aed0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFollow {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFollow;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFollow(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFollow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFollow

// @f4 0x142a5aee0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFollow {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFollow;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFollow(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFollow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFollow

// @f4 0x142a5aef0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFollow {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFollow;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFollow(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFollow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFollow

// @f4 0x142a5af00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFollow {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFollow;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFollow(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFollow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFollow

// @f4 0x142a5af10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFollow {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFollow;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFollow(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFollow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFollow

// @f4 0x142a5af20
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFollow {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFollow();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFollow);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFollow

// @f4 0x142a5af40
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedureFollow {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedureFollow();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedureFollow);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedureFollow

// @f4 0x142a5af60
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedureFollow {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedureFollow();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedureFollow);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedureFollow

// @f4 0x142a5af80
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFollow {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFollow();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFollow

// @f4 0x142a5afa0
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFollow {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFollow();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFollow

// @f4 0x142a5afc0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedureFollow {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureFollowExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedureFollow();

void init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureFollowExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedureFollow

// @f4 0x142a5afe0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFollow {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFollow();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFollow

// @f4 0x142a5b000
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow

// @f4 0x142a5b020
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFollow {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFollow();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFollow

// @f4 0x142a5b040
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow

// @f4 0x142a5b060
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFollow {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFollow();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFollow

// @f4 0x142a5b080
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFollow {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFollow();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFollow

// @f4 0x142a5b0a0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFollow {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFollow();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFollow

// @f4 0x142a5b0c0
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow

// @f4 0x142a5b0e0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFollow {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFollow();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFollow()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFollow);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFollow

// @f4 0x142a5b100
namespace ns_init_DEG_15_BGSProcedureFollow {
extern float DEG_1_BGSProcedureFollow;
extern float real_41700000;
extern float DEG_15_BGSProcedureFollow;

void init_DEG_15_BGSProcedureFollow()
{
	DEG_15_BGSProcedureFollow = real_41700000 * DEG_1_BGSProcedureFollow;
}
}   // namespace ns_init_DEG_15_BGSProcedureFollow

// @f4 0x142a5b120
namespace ns_init_DEG_1_BGSProcedureFollow {
extern float DEG_TO_RAD_BGSProcedureFollow;
extern float DEG_1_BGSProcedureFollow;

void init_DEG_1_BGSProcedureFollow()
{
    DEG_1_BGSProcedureFollow = DEG_TO_RAD_BGSProcedureFollow;
}
}   // namespace ns_init_DEG_1_BGSProcedureFollow

// @f4 0x142a5b140
namespace ns_init_DEG_45_BGSProcedureFollow {
extern float DEG_1_BGSProcedureFollow;
extern float real_42340000;
extern float DEG_45_BGSProcedureFollow;

void init_DEG_45_BGSProcedureFollow()
{
	DEG_45_BGSProcedureFollow = real_42340000 * DEG_1_BGSProcedureFollow;
}
}   // namespace ns_init_DEG_45_BGSProcedureFollow

// @f4 0x142a5b160
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFollow {
extern unsigned char EmptyIdentifierSC_BGSProcedureFollow[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFollow()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureFollow, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFollow

// @f4 0x142a5b230
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFollow {
extern float fHk2BSScaleSC_BGSProcedureFollow;
extern float fBS2HkScaleSC_BGSProcedureFollow;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureFollow()
{
    fBS2HkScaleSC_BGSProcedureFollow = 1.0f / fHk2BSScaleSC_BGSProcedureFollow;
    return 1.0f / fHk2BSScaleSC_BGSProcedureFollow;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFollow

// @f4 0x142a5b410
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFollow {
extern float DEG_15_BGSProcedureFollow;
extern float fMaxAngleToConsiderForwardC_BGSProcedureFollow;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFollow()
{
    fMaxAngleToConsiderForwardC_BGSProcedureFollow = DEG_15_BGSProcedureFollow;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFollow

// @f4 0x142a5b430
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFollow {
extern float DEG_15_BGSProcedureFollow;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFollow;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFollow()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFollow = DEG_15_BGSProcedureFollow;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFollow

// @f4 0x142a5b6f0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFollow {
extern float DEG_1_BGSProcedureFollow;
extern float fSmallAngleS_BGSProcedureFollow;

void init_Movement_Constants_fSmallAngleS_BGSProcedureFollow()
{
    fSmallAngleS_BGSProcedureFollow = DEG_1_BGSProcedureFollow;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFollow

// @f4 0x142a5b710
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFollow {
extern float DEG_1_BGSProcedureFollow;
extern float fSmallAngleSpeedS_BGSProcedureFollow;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFollow()
{
    fSmallAngleSpeedS_BGSProcedureFollow = DEG_1_BGSProcedureFollow;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFollow

// @f4 0x142a5b730
namespace ns_init_kProcedureFollowParamTypes {
extern const char* kProcedureFollowParamTypes_1_pParamName;
extern const char* kProcedureFollowParamTypes_2_pParamName;
extern const char* kProcedureFollowParamTypes_3_pParamName;
extern const char* kProcedureFollowParamTypes_4_pParamName;
extern const char* kProcedureFollowParamTypes_5_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
extern unsigned char kProcedureFollowParamTypes_0_bRequired;
extern unsigned char kProcedureFollowParamTypes_1_bRequired;
extern unsigned char kProcedureFollowParamTypes_2_bRequired;
extern unsigned char kProcedureFollowParamTypes_3_bRequired;
extern unsigned char kProcedureFollowParamTypes_4_bRequired;
extern unsigned char kProcedureFollowParamTypes_5_bRequired;
extern void* kProcedureFollowParamTypes_0_pTypeCheck;
extern void* kProcedureFollowParamTypes_1_pTypeCheck;
extern void* kProcedureFollowParamTypes_2_pTypeCheck;
extern void* kProcedureFollowParamTypes_3_pTypeCheck;
extern void* kProcedureFollowParamTypes_4_pTypeCheck;
extern void* kProcedureFollowParamTypes_5_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void init_kProcedureFollowParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureFollowParamTypes_0_bRequired = 1;
    kProcedureFollowParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureFollowParamTypes_1_pParamName = "MinRadius";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureFollowParamTypes_1_bRequired = 1;
    kProcedureFollowParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureFollowParamTypes_2_pParamName = "MaxRadius";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureFollowParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureFollowParamTypes_2_bRequired = 1;
    kProcedureFollowParamTypes_3_pParamName = "GoToLeadersGoal";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFollowParamTypes_3_bRequired = 0;
    kProcedureFollowParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFollowParamTypes_4_pParamName = "RideHorseIfPossible";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFollowParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFollowParamTypes_4_bRequired = 0;
    kProcedureFollowParamTypes_5_pParamName = "NeedLOS";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFollowParamTypes_5_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFollowParamTypes_5_bRequired = 0;
}
}   // namespace ns_init_kProcedureFollowParamTypes

// @f4 0x142a5b8f0
namespace ns_init_kProcedureFollowToParamTypes {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataRef;
class IAITarget;
class IPackageDataAIWorldLocationHandle;


class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int atexit_atonexit(void (*cleanup)());
extern PackageParameter kProcedureFollowToParamTypes_2[];

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> AITargetRefTypeCheck;
extern AITargetRefTypeCheck BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef> AIWorldLocationHandleRefTypeCheck;
extern AIWorldLocationHandleRefTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef;
extern void atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

void init_kProcedureFollowToParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        new (&BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance) AITargetRefTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureFollowToParamTypes_2[0].checker = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureFollowToParamTypes_2[0].required = true;

    kProcedureFollowToParamTypes_2[1].name = "EndLocation";
    if (!(BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataRef) AIWorldLocationHandleRefTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef);
    }
    kProcedureFollowToParamTypes_2[1].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
    kProcedureFollowToParamTypes_2[1].required = false;

    kProcedureFollowToParamTypes_2[2].name = "MinRadius";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat) FloatTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureFollowToParamTypes_2[2].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureFollowToParamTypes_2[2].required = true;

    kProcedureFollowToParamTypes_2[3].name = "MaxRadius";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat) FloatTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureFollowToParamTypes_2[3].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureFollowToParamTypes_2[3].required = true;

    kProcedureFollowToParamTypes_2[4].name = "GoToLeadersGoal";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFollowToParamTypes_2[4].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFollowToParamTypes_2[4].required = true;

    kProcedureFollowToParamTypes_2[5].name = "RideHorseIfPossible";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFollowToParamTypes_2[5].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFollowToParamTypes_2[5].required = false;

    kProcedureFollowToParamTypes_2[6].name = "NeedLOS";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFollowToParamTypes_2[6].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFollowToParamTypes_2[6].required = false;
}
}   // namespace ns_init_kProcedureFollowToParamTypes

// @f4 0x142a5bb60
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFollow {
extern float fBS2HkScaleSC_BGSProcedureFollow;
extern float vBS2HkScaleSC_BGSProcedureFollow;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureFollow;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureFollow;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureFollow()
{
	vBS2HkScaleSC_BGSProcedureFollow = fBS2HkScaleSC_BGSProcedureFollow;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureFollow = fBS2HkScaleSC_BGSProcedureFollow;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureFollow = fBS2HkScaleSC_BGSProcedureFollow;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFollow

// @f4 0x142a5bb90
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFollow {
extern float fHk2BSScaleSC_BGSProcedureFollow;
extern float vHk2BSScaleSC_BGSProcedureFollow;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureFollow;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureFollow;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureFollow()
{
	vHk2BSScaleSC_BGSProcedureFollow = fHk2BSScaleSC_BGSProcedureFollow;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureFollow = fHk2BSScaleSC_BGSProcedureFollow;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureFollow = fHk2BSScaleSC_BGSProcedureFollow;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFollow

// @f4 0x142bba120
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFollow {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFollow

// @f4 0x142bba180
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFollow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFollow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFollow

// @f4 0x142bba190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFollow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFollow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFollow

// @f4 0x142bba1a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFollow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFollow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFollow

// @f4 0x142bba1b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFollow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFollow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFollow

// @f4 0x142bba1c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFollow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFollow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFollow

// @f4 0x142bba1d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFollow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFollow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFollow

// @f4 0x142bba1e0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFollow() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFollow

// @f4 0x142bba1f0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedureFollow() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedureFollow

// @f4 0x142bba200
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedureFollow() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedureFollow

// @f4 0x142bba210
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFollow

// @f4 0x142bba220
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFollow

// @f4 0x142bba230
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureFollowExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureFollowExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedureFollow

// @f4 0x142bba240
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFollow

// @f4 0x142bba250
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow

// @f4 0x142bba260
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFollow

// @f4 0x142bba270
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow

// @f4 0x142bba280
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFollow

// @f4 0x142bba290
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFollow

// @f4 0x142bba2a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFollow

// @f4 0x142bba2b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFollow

// @f4 0x142bba2c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFollow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFollow() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFollow

// @f4 0x142bba2d0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;

void atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataRef = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef

// @f4 0x142bba2e0
namespace ns_atexit_BGSProcedureFollow_InitSDM_autoRegBGSProcedureFollow {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureFollow;

void atexit_BGSProcedureFollow_InitSDM_autoRegBGSProcedureFollow()
{
    autoRegBGSProcedureFollow = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureFollow_InitSDM_autoRegBGSProcedureFollow

// @f4 0x142bba2f0
namespace ns_atexit_BGSProcedureFollowTo_InitSDM_autoRegBGSProcedureFollowTo {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureFollowTo;

void atexit_BGSProcedureFollowTo_InitSDM_autoRegBGSProcedureFollowTo()
{
    autoRegBGSProcedureFollowTo = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureFollowTo_InitSDM_autoRegBGSProcedureFollowTo
