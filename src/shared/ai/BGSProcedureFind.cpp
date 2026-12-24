// Functions of shared/ai/BGSProcedureFind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406d1a50
namespace ns_BGSProcedureFind_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureFind_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProcedureFind_lambda_3763db3e_ctor

// @f4 0x1406d1a70
namespace ns_BGSProcedureFind_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureFind_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureFind_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSProcedureFind_lambda_3763db3e_operator_call

// @f4 0x1406d1ab0
namespace ns_BGSProcedureFind_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureFind_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSProcedureFind_lambda_3917b636_ctor

// @f4 0x1406d1ac0
namespace ns_BGSProcedureFind_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFind_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFind_lambda_3917b636_operator_call

// @f4 0x1406d1b10
namespace ns_BGSProcedureFind_lambda_4b841932_operator_call {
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
bool BGSProcedureFind_lambda_4b841932_operator_call(void* unused, Record** recordSlot)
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
}   // namespace ns_BGSProcedureFind_lambda_4b841932_operator_call

// @f4 0x1406d1b60
namespace ns_BGSProcedureFind_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureFind@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFind {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureFind_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 6 for this class.
uint32_t BGSProcedureFind::GetNumParamsExpected()
{
    return 6;
}
}   // namespace ns_BGSProcedureFind_GetNumParamsExpected

// @f4 0x1406d1b70
namespace ns_BGSProcedureFind_InitExecState {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void BGSProcedureBase_AllocateLocation(unsigned __int64, Arg1*, unsigned int, unsigned __int64);

void BGSProcedureFind_InitExecState(unsigned __int64 auiArg0, Arg1* apArg1)
{
	BGSProcedureBase_AllocateLocation(auiArg0, apArg1, 0, apArg1->u8 + 8);
}
}   // namespace ns_BGSProcedureFind_InitExecState

// @f4 0x1406d1b90
namespace ns_BGSProcedureFind_InitActorLocation {
struct Settings
{
    char pad000[0x1e0];
    uint32_t count;
};

struct Source
{
    char pad00[0x30];
    uint8_t blocked;
};

struct Result
{
    char pad00[8];
    void* target;
    char pad10[4];
    uint8_t found;
};

struct Context
{
    Source* source;
    Result* result;
};

extern Settings* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class BGSProcedureBase
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09(Context* ctx);
    virtual void InitActorLocation(Context* ctx);
    virtual void Slot11();
    virtual void Slot12(Context* ctx);
};

// src: RTTI (class name)
class BGSProcedureFind : public BGSProcedureBase
{
public:
    virtual void InitActorLocation(Context* ctx);
};

void BGSProcedureFind::InitActorLocation(Context* ctx)
{
    Result* result = ctx->result;
    bool empty = result->target == 0;
    Slot09(ctx);
    if (empty && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->count > 0 && !ctx->source->blocked)
    {
        result->found = 1;
        Slot12(ctx);
    }
}
}   // namespace ns_BGSProcedureFind_InitActorLocation

// @f4 0x1406d1c10
namespace ns_BGSProcedureFind_InitActorAnimPose {
struct Cls {
    void* vtable;
};

extern "C" void BGSProcedureFind_InitActorAnimPose(Cls* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 8);
    void (*fn48)(Cls*, void*) = reinterpret_cast<void (*)(Cls*, void*)>(vtbl[9]);
    fn48(self, arg);
    void** argVtbl = *reinterpret_cast<void***>(arg);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(argVtbl) + 0x30) == 0) {
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rsi) + 0x14) = 1;
        void** vtbl2 = *reinterpret_cast<void***>(self);
        void (*fn60)(Cls*, void*) = reinterpret_cast<void (*)(Cls*, void*)>(vtbl2[12]);
        fn60(self, arg);
    }
}
}   // namespace ns_BGSProcedureFind_InitActorAnimPose

// @f4 0x1406d2260
namespace ns_BGSProcedureFind_InitSDM {
class BGSProcedureFind; // src: RTTI
class IProcedure;       // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureFind, IProcedure>         ProcedureFindCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
extern "C" uint64_t      autoRegBGSProcedureFind;
extern "C" uint32_t      S32_BGSProcedureFind;
extern "C" void          atexit_BGSProcedureFind_InitSDM_autoRegBGSProcedureFind();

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

void RegisterProcedureFindFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes.Assign( "Find" );

    if ( ( S32_BGSProcedureFind & 1 ) == 0 )
    {
        S32_BGSProcedureFind |= 1;
        void* self = new ( &autoRegBGSProcedureFind )
            AutoRegisterFactory<ProcedureFindCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureFind ) AutoRegisterCreator<BGSProcedureFind, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureFind_InitSDM_autoRegBGSProcedureFind );
    }
}
}   // namespace ns_BGSProcedureFind_InitSDM

// @f4 0x1406d2820
namespace ns_BGSProcedureFindExecState_dtor {
// The execution state of a procedure tree node.  src: RTTI
struct ProcedureExecState {
    void* vtbl;  // 0x00
};

extern "C" void* BGSProcedureFindExecState_vftable;  // ??_7BGSProcedureFindExecState@@6B@
extern "C" void* IProcedureTreeExecState_vftable;  // ??_7IProcedureTreeExecState@@6B@
extern "C" void BGSProcedureFindExecState_RecycleChildren(void* state);

// Releases the derived state and restores the base vtable.  src: RTTI
void BGSProcedureFindExecState_dtor(ProcedureExecState* state)
{
    state->vtbl = &BGSProcedureFindExecState_vftable;
    BGSProcedureFindExecState_RecycleChildren(state);
    state->vtbl = &IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureFindExecState_dtor

// @f4 0x1406d2850
namespace ns_BGSProcedureFindExecState_RecycleChildren {
extern "C" {
void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
void* BSTFactoryManager_GetFactory_IAIWorldLocation(void* a, void* b);
}

struct State {
    void* unk00;
    void* held;
};

// src: RTTI
void BGSProcedureFindExecState_Unk2(State* self)
{
    void* obj = self->held;
    if (obj) {
        void** vt = *(void***)obj;
        void* result = ((void*(__fastcall*)(void*))vt[23])(obj);
        void* a = BSTSingletonImplicit_QInstance_IAIWorldLocation();
        void* b = BSTFactoryManager_GetFactory_IAIWorldLocation(a, result);
        if (b) {
            void** vt2 = *(void***)b;
            ((void(__fastcall*)(void*, void*))vt2[2])(b, obj);
        }
        self->held = nullptr;
    } else {
        self->held = nullptr;
    }
}
}   // namespace ns_BGSProcedureFindExecState_RecycleChildren

// @f4 0x1406d28d0
namespace ns_BGSProcedureFindExecState_SaveGame {
class BSFixedString {
public:
    const char* QString() const;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveString(const char* string, unsigned int length = 0);

    void SaveData(const unsigned char* source, unsigned int count, unsigned int elementCount = 1) {
        if (count != 1) {
            SaveDataEndian(source, count, 1, elementCount);
            return;
        }
        const unsigned char value = *source;
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

    template <class T>
    void SaveData(const T* source) {
        const T value = *source;
        const unsigned int end = position + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(buffer + position) = value;
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadFormBuffer;
class CustomActorPackageData;
class NiPoint3;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR*) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const;
    virtual bool IsRefAt(TESObjectREFR*) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual void LocationSlot14();
    virtual void LocationSlot15();
    virtual void LocationSlot16();
    virtual void LocationSlot17();
    virtual void LocationSlot18();
    virtual void LocationSlot19();
    virtual void LocationSlot20();
    virtual void LocationSlot21();
    virtual void LocationSlot22();
    virtual const BSFixedString& QType() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base>
class BGSTypedItem : public Base {};

class BGSProcedureFindExecState : public BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

private:
    const IAIWorldLocation* pLocation;
    float fRepeatSearchDelay;
    bool bInitializing;
};

// src: PC_PDB_2019 0x1406d28d0
void BGSProcedureFindExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*) {
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->SaveData(reinterpret_cast<const unsigned char*>(&bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->QType().QString());
        pLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveData(&fRepeatSearchDelay);
}
}   // namespace ns_BGSProcedureFindExecState_SaveGame

// @f4 0x1406d29b0
namespace ns_BGSProcedureFindExecState_LoadGame {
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

// src: PC_PDB_2019 (BGSProcedureFindExecState)
class BGSProcedureFindExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*);

    const IAIWorldLocation* pLocation;      // 08
    float fRepeatSearchDelay;               // 10
    bool bInitializing;                     // 14
};

// src: PC_PDB_2019 0x1406d29b0
void BGSProcedureFindExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&fRepeatSearchDelay, sizeof(fRepeatSearchDelay), sizeof(fRepeatSearchDelay));
}
}   // namespace ns_BGSProcedureFindExecState_LoadGame

// @f4 0x1406d2ad0
namespace ns_BGSProcedureFindExecState_InitLoadGame {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void BGSProcedureFindExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureFindExecState_InitLoadGame(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_BGSProcedureFindExecState_InitLoadGame

// @f4 0x1406d2af0
namespace ns_BGSProcedureFind_lambda_7b1fdf4f_ctor {
void* BGSProcedureFind_lambda_7b1fdf4f_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BGSProcedureFind_lambda_7b1fdf4f_ctor

// @f4 0x1406d2b00
namespace ns_BGSProcedureFind_lambda_7b1fdf4f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFind_lambda_7b1fdf4f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureFind_lambda_7b1fdf4f_operator_call

// @f4 0x1406d2b30
namespace ns_BGSProcedureFind_lambda_f52d1584_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFind_lambda_f52d1584_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureFind_lambda_f52d1584_operator_call

// @f4 0x1406d2b50
namespace ns_BGSProcedureFind_lambda_86440b62_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSProcedureFind_lambda_86440b62_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSProcedureFind_lambda_86440b62_operator_call

// @f4 0x1406d2b80
namespace ns_BGSProcedureFind_lambda_86440b62_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSProcedureFind_lambda_86440b62_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSProcedureFind_lambda_86440b62_helper_func_cdecl

// @f4 0x1406d2df0
namespace ns_UnitTestBGSProcedureFind {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureFind

// @f4 0x1406d2eb0
namespace ns_BGSProcedureFind_lambda_7dbdabbf_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFind_lambda_7dbdabbf_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFind_lambda_7dbdabbf_operator_call

// @f4 0x1406d2f30
namespace ns_BGSProcedureFind_lambda_96c65b3d_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFind_lambda_96c65b3d_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFind_lambda_96c65b3d_operator_call

// @f4 0x1406d2fe0
namespace ns_BGSProcedureFind_lambda_422804a4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureFind_lambda_422804a4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProcedureFind_lambda_422804a4_operator_call

// @f4 0x1406d3000
namespace ns_BGSProcedureFind_lambda_422804a4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureFind_lambda_422804a4_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureFind_lambda_422804a4_helper_func_cdecl

// @f4 0x1406d3090
namespace ns_BGSProcedureFind_lambda_e11e2232_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFind_lambda_e11e2232_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureFind_lambda_e11e2232_operator_call

// @f4 0x1406d30e0
namespace ns_BGSProcedureFind_lambda_e11e2232_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFind_lambda_e11e2232_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureFind_lambda_e11e2232_helper_func_cdecl

// @f4 0x1406d3160
namespace ns_BGSProcedureFind_lambda_79474cfa_operator_call {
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
int BGSProcedureFind_lambda_79474cfa_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureFind_lambda_79474cfa_operator_call

// @f4 0x1406d31a0
namespace ns_BGSProcedureFind_lambda_47a98072_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureFind_lambda_47a98072_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSProcedureFind_lambda_47a98072_operator_call

// @f4 0x1406d31e0
namespace ns_BGSProcedureFind_lambda_c4051fff_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool BGSInventoryItem_IsEquipped_uint(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Collects the objects a procedure may pick.  src: PC_PDB_2019 (ValidateAndAddToObjectListFunctor; its done flag at 0x20)
class ValidateAndAddToObjectListFunctor
{
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObject, bool abEquipped);

    // Adds the item's object; stops once the list is complete.
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        TESBoundObject* pObject = arItem.pObject;
        const bool bEquipped = arItem.BGSInventoryItem_IsEquipped_uint(0);
        if (ValidateAndAddToObjectList(pObject, bEquipped) && bDone)
            return BSContainer::Stop;
        return BSContainer::Continue;
    }

    char cData[0x20];
    bool bDone;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// The lambda of TESContainer::ForEachContainerObject used in BGSProcedureFind.cpp: loads a base container entry into
// the scratch item and hands it to the functor.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult BGSProcedureFind_lambda_c4051fff_operator_call(const ContainerObject* apObject) const;

    BGSInventoryItem& rScratchItem;
    ValidateAndAddToObjectListFunctor& rFunctor;
};

// src: PC_PDB_2019 0x1406d31e0
BSContainer::ForEachResult ContainerObjectLambda::BGSProcedureFind_lambda_c4051fff_operator_call(const ContainerObject* apObject) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apObject)
    {
        BGSInventoryItem& rItem = rScratchItem;
        const unsigned int uiCount = apObject->uiCount;
        rItem.pObject = apObject->pObject;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        eResult = rFunctor(rScratchItem);
    }
    return eResult;
}
}   // namespace ns_BGSProcedureFind_lambda_c4051fff_operator_call

// @f4 0x1406d32a0
namespace ns_BGSProcedureFind_lambda_0ed7e322_operator_call {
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
int BGSProcedureFind_lambda_0ed7e322_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureFind_lambda_0ed7e322_operator_call

// @f4 0x1406d32f0
namespace ns_BSTArray_ForEach_ValidateAndAddToObjectListFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {

    TESBoundObject* object;
    void* stacks;
};

// src: modding community (Buffout 4 PDB)
bool HasIndexedStackActivity(const void* item, uint32_t stackIndex);

// Adds valid inventory objects to a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ValidateAndAddToObjectListFunctor {
    // ValidateAndAddToObjectListFunctor::ValidateAndAddToObjectList  // src: modding community (Buffout 4 PDB)
    bool ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(TESBoundObject* object, bool active);

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.object;
        if (ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(object, HasIndexedStackActivity(&item, 0)) && stopAtFirst) {
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x20];
    bool stopAtFirst;  // src: reasoned (+0x20)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ValidateAndAddToObjectListFunctor>(ValidateAndAddToObjectListFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ValidateAndAddToObjectListFunctor

// @f4 0x1406d33a0
namespace ns_BGSInventoryList_ForEach_ValidateAndAddToObjectListFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_ValidateAndAddToObjectListFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_ValidateAndAddToObjectListFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_ValidateAndAddToObjectListFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_ValidateAndAddToObjectListFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_ValidateAndAddToObjectListFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_ValidateAndAddToObjectListFunctor

// @f4 0x1406d33f0
namespace ns_TESContainer_ForEachContainerObject_lambda_c4051fff {
class TESBoundObject;

struct Element {
    uint32_t value;
    TESBoundObject* pointer;
};

struct LimitHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t limit;
};

struct Context {
    TESBoundObject* current;
    LimitHolder* holder;
};

class ValidateAndAddToObjectListFunctor {
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObject, bool abFlag);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t flag;
};

struct Array {
    void* unk00;
    Element** items;
    uint32_t count;
};

struct Wrapper {
    Context* context;
    ValidateAndAddToObjectListFunctor* state;
};

bool HasIndexedStackActivity(const void* apContext, unsigned int auiFlags);

struct Visitor {
    Wrapper* captures;

    uint32_t operator()(Element* element) const
    {
        uint32_t result = 1;
        if (element != 0) {
            Context* ctx = captures->context;
            TESBoundObject* pointer = element->pointer;
            uint32_t value = element->value;
            ctx->current = pointer;
            LimitHolder* holder = ctx->holder;
            if (holder != 0) {
                uint32_t limited = value < 1u ? 1u : value;
                holder->limit = limited;
            }
            Context* ctx2 = captures->context;
            ValidateAndAddToObjectListFunctor* state = captures->state;
            TESBoundObject* current = ctx2->current;
            bool check = HasIndexedStackActivity(ctx2, 0);
            if (!state->ValidateAndAddToObjectList(current, check) || state->flag == 0)
                result = 1;
            else
                result = 0;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x1406d33f0
uint32_t TESContainer_ForEachContainerObject_lambda_c4051fff(Array* array, Wrapper* wrapper)
{
    Visitor visitor = { wrapper };
    uint32_t result = 1;
    uint32_t i = 0;
    for (; i < array->count; ++i) {
        result = visitor(array->items[i]);
        if (result != 1u)
            i = array->count;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c4051fff

// @f4 0x1406d3550
namespace ns_AutoRegisterCreator_ctor_BGSProcedureFind {
// src: RTTI (the vtables this constructor stores, from the shared symbol map)
class BGSProcedureFind;
class BSFixedString;
class IProcedure;

struct FactoryMap
{
    uint8_t unknown000[8];
};

template <class T, class U, unsigned int N>
class BSTCreateFactoryManager
{
public:
    uint8_t unknown000[8];
    FactoryMap creators;
};

template <class T, class U>
struct BSTDerivedCreator
{
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    explicit AutoRegisterFactory(const BSFixedString& name);
    virtual ~AutoRegisterFactory();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, IProcedure>, Manager>
{
public:
    explicit AutoRegisterCreator(const BSFixedString& name);
    virtual ~AutoRegisterCreator();
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> Manager;
typedef AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind, IProcedure>, Manager> Factory;

Manager* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(FactoryMap* creators, const BSFixedString& name, Factory* const& factory);

template <>
inline Factory::AutoRegisterFactory(const BSFixedString& name)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&BSTSingletonImplicit_QInstance_IProcedure()->creators, name, this);
}

template <>
AutoRegisterCreator<BGSProcedureFind, Manager>::AutoRegisterCreator(const BSFixedString& name)
    : Factory(name)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureFind

// @f4 0x1406d35a0
namespace ns_AutoRegisterFactory_ctor_BGSProcedureFind {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureFind;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureFind(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureFind;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureFind

// @f4 0x1406d3600
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFindParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFindParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFindParamTypes_ctor

// @f4 0x1406d3660
namespace ns_BGSProcedureFind_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFind)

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
class BGSProcedureFind : public BGSProcedureBase
{
public:
    BGSProcedureFind();
};

BGSProcedureFind::BGSProcedureFind()
{
}
}   // namespace ns_BGSProcedureFind_ctor

// @f4 0x1406d3790
namespace ns_ValidateAndAddToObjectListFunctor_operator_call {
extern "C" uint8_t BGSInventoryItem_IsEquipped_uint(void* self, uint32_t flags);
extern "C" bool ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(void* self, void* a, uint8_t b);

struct Cls {
    uint8_t unk00[0x20];
    uint8_t f20;
};

extern "C" uint32_t ValidateAndAddToObjectListFunctor_operator_call(Cls* self, void** arg)
{
    void* rbx = *arg;
    uint8_t al = BGSInventoryItem_IsEquipped_uint(arg, 0);
    if (ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(self, rbx, al)) {
        if (self->f20 != 0) {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_ValidateAndAddToObjectListFunctor_operator_call

// @f4 0x1406d37f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFind {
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
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFind(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureFind

// @f4 0x1406d3840
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFind {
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
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFind(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureFind

// @f4 0x1406d3890
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataObjectList {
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
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataObjectList(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataObjectList

// @f4 0x1406d38e0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFindParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureFindParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureFindParamTypes

// @f4 0x1406d3940
namespace ns_BSTDerivedCreator_BGSProcedureFind_IProcedure_scalar_deleting_dtor {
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
//   BSTDerivedCreator<BGSProcedureFind, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFind_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureFind_IProcedure_scalar_deleting_dtor

// @f4 0x1406d3990
namespace ns_BGSProcedureFind_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureFind, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFind
{
public:
	virtual ~BGSProcedureFind() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureFind_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureFind::BGSProcedureFind_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureFind::~BGSProcedureFind();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureFind_scalar_deleting_dtor

// @f4 0x1406d3a90
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureFind_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureFind_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureFind_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406d3ab0
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataObjectList {
// src: reasoned name

extern unsigned char kPackageDataObjectListTypeName[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataObjectList()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataObjectList

// @f4 0x1406d3ac0
namespace ns_BGSProcedureFind_GetMentalOnly {
// src: RTTI .?AVBGSProcedureFind@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFind {
public:
    virtual uint32_t BGSProcedureFind_GetNumParamsExpected();  // vtable slot 17
    virtual bool GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureFind::GetMentalOnly()
{
    return true;
}
}   // namespace ns_BGSProcedureFind_GetMentalOnly

// @f4 0x1406d3ad0
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFindParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFindParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureFindParamTypes(const void*, uint32_t index)
{
    return kProcedureFindParamTypes_2[index].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureFindParamTypes

// @f4 0x1406d3af0
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataObjectList {
// src: reasoned name

extern unsigned char kPackageDataObjectListTypeName[];

void* BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataObjectList()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataObjectList

// @f4 0x1406d3b00
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFindParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureFindParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureFindParamTypes(const void*, uint32_t index)
{
    return kProcedureFindParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureFindParamTypes

// @f4 0x1406d3b20
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureFindParamTypes {
extern "C" {
    extern void* kProcedureFindParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureFindParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureFindParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureFindParamTypes

// @f4 0x1406d3b40
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFindParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureFindParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureFindParamTypes_0_pTypeCheck.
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

extern Entry kProcedureFindParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureFindParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureFindParamTypes(uint32_t a_index)
{
    kProcedureFindParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureFindParamTypes

// @f4 0x1406d3b60
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataObjectList {
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList;
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataObjectList[];
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList();

void* BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataObjectList()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList = BGSPackageDataTypeCheck_vftable_BGSPackageDataObjectList;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataObjectList

// @f4 0x1406d3bc0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFindParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFindParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFindParamTypes_QType

// @f4 0x1406d3bd0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFindParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureFindParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureFindParamTypes_QTypeS

// @f4 0x1406d3be0
namespace ns_BGSProcessContext_SetContinueProcessing {
struct Node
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
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char value;
};
struct Record
{
    Node* target;
};
void BGSProcessContext_SetContinueProcessing(Record* record, unsigned char value)
{
    record->target->value = value;
}
}   // namespace ns_BGSProcessContext_SetContinueProcessing

// @f4 0x1406d3bf0
namespace ns_BGSProcessParams_SetContinueProcessing {
// An object with a byte field at 0x32; the words below it are not read here.
struct SetterTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t value;   // 0x32
};

// Stores a byte into the object's field at 0x32.
void BGSProcessParams_SetContinueProcessing(SetterTarget* target, uint8_t value)
{
    target->value = value;
}
}   // namespace ns_BGSProcessParams_SetContinueProcessing

// @f4 0x1406d3c00
namespace ns_ValidateAndAddToObjectListFunctor_SetStopAfterFirstFind {
// An object with a byte field at 0x20; the words below it are not read here.
struct ByteFieldObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t value;   // 0x20
};

// Stores a byte into the object's field at 0x20.
void ValidateAndAddToObjectListFunctor_SetStopAfterFirstFind(ByteFieldObject* target, uint8_t value)
{
    target->value = value;
}
}   // namespace ns_ValidateAndAddToObjectListFunctor_SetStopAfterFirstFind

// @f4 0x142a59d80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind

// @f4 0x142a59db0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFind {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFind(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFind

// @f4 0x142a59dc0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSProcedureFind {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSProcedureFind

// @f4 0x142a59e10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind

// @f4 0x142a59e20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind

// @f4 0x142a59e30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind

// @f4 0x142a59e40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind

// @f4 0x142a59e50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind

// @f4 0x142a59e60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind

// @f4 0x142a59e70
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFind {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFind();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFind()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFind);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFind

// @f4 0x142a59e90
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSProcedureFind {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSProcedureFind();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSProcedureFind()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSProcedureFind);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSProcedureFind

// @f4 0x142a59eb0
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind {
extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[8];
void BSFixedString_ctor(void* str);
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind();
int atexit_atonexit(void (*fn)());

// src: reasoned name (constructs the global empty string and registers its exit-time destructor)
int InitGlobalFixedString()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind

// @f4 0x142a59ed0
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind

// @f4 0x142a59ef0
namespace ns_init_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName {
extern unsigned char BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName();

void init_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName

// @f4 0x142a59f10
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind

// @f4 0x142a59f30
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind

// @f4 0x142a59f50
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind

// @f4 0x142a59f70
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind

// @f4 0x142a59f90
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind

// @f4 0x142a59fb0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind

// @f4 0x142a59fd0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind

// @f4 0x142a59ff0
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind

// @f4 0x142a5a010
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind

// @f4 0x142a5a030
namespace ns_init_DEG_15_BGSProcedureFind {
extern float DEG_1_BGSProcedureFind;
extern float real_41700000;
extern float DEG_15_BGSProcedureFind;

void init_DEG_15_BGSProcedureFind()
{
	DEG_15_BGSProcedureFind = real_41700000 * DEG_1_BGSProcedureFind;
}
}   // namespace ns_init_DEG_15_BGSProcedureFind

// @f4 0x142a5a050
namespace ns_init_DEG_1_BGSProcedureFind {
extern float DEG_TO_RAD_BGSProcedureFind;
extern float DEG_1_BGSProcedureFind;

void init_DEG_1_BGSProcedureFind()
{
    DEG_1_BGSProcedureFind = DEG_TO_RAD_BGSProcedureFind;
}
}   // namespace ns_init_DEG_1_BGSProcedureFind

// @f4 0x142a5a070
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFind {
extern unsigned char EmptyIdentifierSC_BGSProcedureFind[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFind()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureFind, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFind

// @f4 0x142a5a080
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFind {
extern float fHk2BSScaleSC_BGSProcedureFind;
extern float fBS2HkScaleSC_BGSProcedureFind;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureFind()
{
    fBS2HkScaleSC_BGSProcedureFind = 1.0f / fHk2BSScaleSC_BGSProcedureFind;
    return 1.0f / fHk2BSScaleSC_BGSProcedureFind;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFind

// @f4 0x142a5a0a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFind {
extern float DEG_15_BGSProcedureFind;
extern float fMaxAngleToConsiderForwardC_BGSProcedureFind;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFind()
{
    fMaxAngleToConsiderForwardC_BGSProcedureFind = DEG_15_BGSProcedureFind;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFind

// @f4 0x142a5a0c0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind {
extern float DEG_15_BGSProcedureFind;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind = DEG_15_BGSProcedureFind;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind

// @f4 0x142a5a0e0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFind {
extern float DEG_1_BGSProcedureFind;
extern float fSmallAngleS_BGSProcedureFind;

void init_Movement_Constants_fSmallAngleS_BGSProcedureFind()
{
    fSmallAngleS_BGSProcedureFind = DEG_1_BGSProcedureFind;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFind

// @f4 0x142a5a100
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFind {
extern float DEG_1_BGSProcedureFind;
extern float fSmallAngleSpeedS_BGSProcedureFind;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFind()
{
    fSmallAngleSpeedS_BGSProcedureFind = DEG_1_BGSProcedureFind;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFind

// @f4 0x142a5a120
namespace ns_init_kProcedureFindParamTypes {
extern const char* kProcedureFindParamTypes_1_pParamName;
extern const char* kProcedureFindParamTypes_2_pParamName;
extern const char* kProcedureFindParamTypes_3_pParamName;
extern const char* kProcedureFindParamTypes_4_pParamName;
extern const char* kProcedureFindParamTypes_5_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataObjectList[];
extern unsigned char kProcedureFindParamTypes_0_bRequired;
extern unsigned char kProcedureFindParamTypes_1_bRequired;
extern unsigned char kProcedureFindParamTypes_2_bRequired;
extern unsigned char kProcedureFindParamTypes_3_bRequired;
extern unsigned char kProcedureFindParamTypes_4_bRequired;
extern unsigned char kProcedureFindParamTypes_5_bRequired;
extern void* kProcedureFindParamTypes_0_pTypeCheck;
extern void* kProcedureFindParamTypes_1_pTypeCheck;
extern void* kProcedureFindParamTypes_2_pTypeCheck;
extern void* kProcedureFindParamTypes_3_pTypeCheck;
extern void* kProcedureFindParamTypes_4_pTypeCheck;
extern void* kProcedureFindParamTypes_5_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList();

void init_kProcedureFindParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureFindParamTypes_0_bRequired = 1;
    kProcedureFindParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureFindParamTypes_1_pParamName = "TargetSelector";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    kProcedureFindParamTypes_1_bRequired = 1;
    kProcedureFindParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
    kProcedureFindParamTypes_2_pParamName = "ObjectList";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList = BGSPackageDataTypeCheck_vftable_BGSPackageDataObjectList;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList);
    }
    kProcedureFindParamTypes_2_bRequired = 0;
    kProcedureFindParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList;
    kProcedureFindParamTypes_3_pParamName = "SearchOwnInventory";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFindParamTypes_3_bRequired = 0;
    kProcedureFindParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFindParamTypes_4_pParamName = "RandomizeList";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFindParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFindParamTypes_4_bRequired = 0;
    kProcedureFindParamTypes_5_pParamName = "UseOwnedOnly";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFindParamTypes_5_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFindParamTypes_5_bRequired = 0;
}
}   // namespace ns_init_kProcedureFindParamTypes

// @f4 0x142a5a2f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFind {
extern float fBS2HkScaleSC_BGSProcedureFind;
extern float vBS2HkScaleSC_BGSProcedureFind;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureFind;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureFind;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureFind()
{
	vBS2HkScaleSC_BGSProcedureFind = fBS2HkScaleSC_BGSProcedureFind;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureFind = fBS2HkScaleSC_BGSProcedureFind;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureFind = fBS2HkScaleSC_BGSProcedureFind;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureFind

// @f4 0x142a5a320
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFind {
extern float fHk2BSScaleSC_BGSProcedureFind;
extern float vHk2BSScaleSC_BGSProcedureFind;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureFind;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureFind;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureFind()
{
	vHk2BSScaleSC_BGSProcedureFind = fHk2BSScaleSC_BGSProcedureFind;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureFind = fHk2BSScaleSC_BGSProcedureFind;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureFind = fHk2BSScaleSC_BGSProcedureFind;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureFind

// @f4 0x142bb9bf0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind

// @f4 0x142bb9c50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind

// @f4 0x142bb9c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind

// @f4 0x142bb9c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind

// @f4 0x142bb9c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind

// @f4 0x142bb9c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind

// @f4 0x142bb9ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind

// @f4 0x142bb9cb0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFind() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureFind

// @f4 0x142bb9cc0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSProcedureFind() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSProcedureFind

// @f4 0x142bb9cd0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind

// @f4 0x142bb9ce0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind

// @f4 0x142bb9cf0
namespace ns_atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bb9d00
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind

// @f4 0x142bb9d10
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind

// @f4 0x142bb9d20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind

// @f4 0x142bb9d30
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind

// @f4 0x142bb9d40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind

// @f4 0x142bb9d50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind

// @f4 0x142bb9d60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind

// @f4 0x142bb9d70
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind

// @f4 0x142bb9d80
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind

// @f4 0x142bb9d90
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList;

void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList

// @f4 0x142bb9da0
namespace ns_atexit_BGSProcedureFind_InitSDM_autoRegBGSProcedureFind {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureFind;

void atexit_BGSProcedureFind_InitSDM_autoRegBGSProcedureFind()
{
    autoRegBGSProcedureFind = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureFind_InitSDM_autoRegBGSProcedureFind
