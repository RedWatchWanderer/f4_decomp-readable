// Functions of shared/ai/BGSProcedureFind in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/ContainerObject.h"
#include "shared/Form.h"
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/ReadWriteLock.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "TESObjectREFR.h"
#include "shared/BGSTypedItem.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "shared/BGSPackageDataList.h"
#include "shared/IBSTCreator.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CustomActorPackageData.h"
#include "types/TESObjectCELL.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/BGSProcessParams.h"
#include "enums/BSContainer.h"
#include "shared/IAIWorldLocation.h"
#include "types/BGSInventoryItem.h"
#include "types/TESBoundObject.h"
#include "layout/BGSProcessContext.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "BSTCreateFactory.h"
#include "NewOverloads.h"

// @f4 0x1406d1a50  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureFind_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}

// @f4 0x1406d1a70  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureFind_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry);
};

bool HolderStub::BGSProcedureFind_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (arEntry->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(arEntry);

    return *this->slot == 0;
}

// @f4 0x1406d1ab0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureFind_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}

// @f4 0x1406d1ac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFind_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFind_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSProcedureFind_lambda_3917b636_operator_call

// @f4 0x1406d1b10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFind_lambda_4b841932_operator_call {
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
bool BGSProcedureFind_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureFind_lambda_4b841932_operator_call

// @f4 0x1406d1b70  shared/ai/BGSProcedureFind.cpp:216
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 rExecState;
};

void BGSProcedureBase_AllocateLocation(unsigned __int64, Arg1*, unsigned int, unsigned __int64);

void BGSProcedureFind_InitExecState(unsigned __int64 auiArg0, Arg1* arContext)
{
	BGSProcedureBase_AllocateLocation(auiArg0, arContext, 0, arContext->rExecState + 8);
}

// @f4 0x1406d1b90  shared/ai/BGSProcedureFind.cpp:138
namespace ns_BGSProcedureFind_InitActorLocation {
struct Settings
{
    char pad000[0x1e0];
    uint32_t count;
};

struct Result
{
    char pad00[8];
    void* target;
    char pad10[4];
    uint8_t found;
};

struct BGSProcessContext
{
    BGSProcessParams* rParams;
    Result* rExecState;
};

extern Settings* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class BGSProcedureBase
{
public:
    virtual void Slot00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext* ctx);
    virtual void InitActorLocation(BGSProcessContext* ctx);
    virtual void InitActorAnimPose();
    virtual void Process(BGSProcessContext* ctx);
};

// src: RTTI (class name)
class BGSProcedureFind : public BGSProcedureBase
{
public:
    virtual void InitActorLocation(BGSProcessContext* ctx);
};

void BGSProcedureFind::InitActorLocation(BGSProcessContext* arContext)
{
    Result* rexecState = arContext->rExecState;
    bool bfirstTimeThrough = rexecState->target == 0;
    InitExecState(arContext);
    if (bfirstTimeThrough && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->count > 0 && !arContext->rParams->bPackageDone)
    {
        rexecState->found = 1;
        Process(arContext);
    }
}
}   // namespace ns_BGSProcedureFind_InitActorLocation

// @f4 0x1406d1c10  shared/ai/BGSProcedureFind.cpp:182
namespace ns_BGSProcedureFind_InitActorAnimPose {
class BGSProcedureFind;

extern "C" void BGSProcedureFind_InitActorAnimPose(BGSProcedureFind* self, layout::BGSProcessContext* arContext)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rexecState = arContext->rExecState;
    void (*fn48)(BGSProcedureFind*, void*) = reinterpret_cast<void (*)(BGSProcedureFind*, void*)>(vtbl[9]);
    fn48(self, arContext);
    BGSProcessParams* argVtbl = arContext->rParams;
    if (argVtbl->bPackageDone == 0) {
        *(reinterpret_cast<uint8_t*>(rexecState) + 0x14) = 1;
        void** vtbl2 = *reinterpret_cast<void***>(self);
        void (*fn60)(BGSProcedureFind*, void*) = reinterpret_cast<void (*)(BGSProcedureFind*, void*)>(vtbl2[12]);
        fn60(self, arContext);
    }
}
}   // namespace ns_BGSProcedureFind_InitActorAnimPose

// @f4 0x1406d2820  shared/ai/BGSProcedureFind.cpp:797
// The execution state of a procedure tree node.  src: RTTI
struct BGSProcedureFindExecState {
    void* vtbl;  // 0x00
};

extern "C" void* BGSProcedureFindExecState_vftable;  // ??_7BGSProcedureFindExecState@@6B@
extern "C" void* IProcedureTreeExecState_vftable;  // ??_7IProcedureTreeExecState@@6B@
extern "C" void BGSProcedureFindExecState_RecycleChildren(void* state);

// Releases the derived state and restores the base vtable.  src: RTTI
void BGSProcedureFindExecState_dtor(BGSProcedureFindExecState* state)
{
    state->vtbl = &BGSProcedureFindExecState_vftable;
    BGSProcedureFindExecState_RecycleChildren(state);
    state->vtbl = &IProcedureTreeExecState_vftable;
}

// @f4 0x1406d2850  shared/ai/BGSProcedureFind.cpp:807
// src: PDB 1.10.155 name BGSProcedureFindExecState::RecycleChildren.
extern "C" {
void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
void* BSTFactoryManager_GetFactory_IAIWorldLocation(void* a, void* b);
}

struct State {
    void* unk00;
    void* pLocation;
};

// src: RTTI
void BGSProcedureFindExecState_RecycleChildren(State* self)
{
    void* obj = self->pLocation;
    if (obj) {
        void* result = (void *)(&((IAIWorldLocation *)obj)->QType());
        void* a = BSTSingletonImplicit_QInstance_IAIWorldLocation();
        void* b = BSTFactoryManager_GetFactory_IAIWorldLocation(a, result);
        if (b) {
            void** vt2 = *(void***)b;
            ((void(__fastcall*)(void*, void*))vt2[2])(b, obj);
        }
        self->pLocation = nullptr;
    } else {
        self->pLocation = nullptr;
    }
}

// @f4 0x1406d28d0  shared/ai/BGSProcedureFind.cpp:755
namespace ns_BGSProcedureFindExecState_SaveGame {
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

// @f4 0x1406d29b0  shared/ai/BGSProcedureFind.cpp:769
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

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void QType();
    virtual void SaveGame();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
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

// @f4 0x1406d2ad0  shared/ai/BGSProcedureFind.cpp:787
struct BGSLoadFormBuffer;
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
    virtual void InitLoadGame(BGSLoadFormBuffer* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* pLocation;

    void BGSProcedureFindExecState_InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// Forwards the argument to the part, if there is one.
void Owner::BGSProcedureFindExecState_InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (pLocation)
        pLocation->InitLoadGame(apLoadGameBuffer);
}

// @f4 0x1406d2af0  game/ai/AIProcess.h:1380
void* BGSProcedureFind_lambda_7b1fdf4f_ctor(void** self, void* _ArEquippedItemArray) { *self = _ArEquippedItemArray; return self; }

// @f4 0x1406d2b00  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureFind_lambda_7b1fdf4f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFind_lambda_7b1fdf4f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFind_lambda_7b1fdf4f_operator_call

// @f4 0x1406d2b30  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureFind_lambda_f52d1584_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureFind_lambda_f52d1584_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFind_lambda_f52d1584_operator_call

// @f4 0x1406d2b50  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSProcedureFind_lambda_86440b62_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1406d2b80  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSProcedureFind_lambda_86440b62_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1406d2df0  shared/ai/BGSProcedureFind.cpp:816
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

struct BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr {
    const char* Key;
    Val* Value;
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* pNext;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureFind

// @f4 0x1406d2eb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFind_lambda_7dbdabbf_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFind_lambda_7dbdabbf_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFind_lambda_7dbdabbf_operator_call

// @f4 0x1406d2f30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureFind_lambda_96c65b3d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureFind_lambda_96c65b3d_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureFind_lambda_96c65b3d_operator_call

// @f4 0x1406d2fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFind_lambda_422804a4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureFind_lambda_422804a4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureFind_lambda_422804a4_operator_call

// @f4 0x1406d3000  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFind_lambda_422804a4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureFind_lambda_422804a4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureFind_lambda_422804a4_helper_func_cdecl

// @f4 0x1406d3090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFind_lambda_e11e2232_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFind_lambda_e11e2232_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureFind_lambda_e11e2232_operator_call

// @f4 0x1406d30e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureFind_lambda_e11e2232_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureFind_lambda_e11e2232_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureFind_lambda_e11e2232_helper_func_cdecl

// @f4 0x1406d3160  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureFind_lambda_79474cfa_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureFind_lambda_79474cfa_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFind_lambda_79474cfa_operator_call

// @f4 0x1406d31a0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureFind_lambda_47a98072_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureFind_lambda_47a98072_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFind_lambda_47a98072_operator_call

// @f4 0x1406d31e0  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_BGSProcedureFind_lambda_c4051fff_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool BGSInventoryItem_IsEquipped(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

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
        const bool bEquipped = arItem.BGSInventoryItem_IsEquipped(0);
        if (ValidateAndAddToObjectList(pObject, bEquipped) && bDone)
            return BSContainer::Stop;
        return BSContainer::Continue;
    }

    char cData[0x20];
    bool bDone;
};

// The lambda of TESContainer::ForEachContainerObject used in BGSProcedureFind.cpp: loads a base container entry into
// the scratch item and hands it to the functor.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult BGSProcedureFind_lambda_c4051fff_operator_call(const ContainerObject* apObject) const;

    BGSInventoryItem& ritem;
    ValidateAndAddToObjectListFunctor& arFunctor;
};

// src: PC_PDB_2019 0x1406d31e0
BSContainer::ForEachResult ContainerObjectLambda::BGSProcedureFind_lambda_c4051fff_operator_call(const ContainerObject* apContObj) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apContObj)
    {
        BGSInventoryItem& rItem = ritem;
        const unsigned int uiCount = apContObj->i_count;
        rItem.pObject = apContObj->pObj;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        eResult = arFunctor(ritem);
    }
    return eResult;
}
}   // namespace ns_BGSProcedureFind_lambda_c4051fff_operator_call

// @f4 0x1406d32a0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureFind_lambda_0ed7e322_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureFind_lambda_0ed7e322_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureFind_lambda_0ed7e322_operator_call

// @f4 0x1406d32f0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ValidateAndAddToObjectListFunctor {
// Its init state (2 when ready).  src: reasoned

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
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

    TESBoundObject* pObject;
    void* spStackData;
};

// src: modding community (Buffout 4 PDB)
bool BGSInventoryItem_IsEquipped(const void* item, uint32_t stackIndex);

// Adds valid inventory objects to a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ValidateAndAddToObjectListFunctor {
    // ValidateAndAddToObjectListFunctor::ValidateAndAddToObjectList  // src: modding community (Buffout 4 PDB)
    bool ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(TESBoundObject* object, bool active);

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.pObject;
        if (ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(object, BGSInventoryItem_IsEquipped(&item, 0)) && stopAtFirst) {
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    uint8_t pad00[0x20];
    bool stopAtFirst;  // src: reasoned (+0x20)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ValidateAndAddToObjectListFunctor>(ValidateAndAddToObjectListFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ValidateAndAddToObjectListFunctor

// @f4 0x1406d33a0  shared/misc/BGSInventoryList.h:147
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
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_ValidateAndAddToObjectListFunctor(void* arFunctor);
};
// Work on the items with `argument`.
void BSTArray_ForEach_ValidateAndAddToObjectListFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_ValidateAndAddToObjectListFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_ValidateAndAddToObjectListFunctor(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_ForEach_ValidateAndAddToObjectListFunctor(items, arFunctor);
}

// @f4 0x1406d33f0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_c4051fff {
class TESBoundObject;

struct ContainerObject {
    uint32_t i_count;
    TESBoundObject* pObj;
};

struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spNextStack;
    uint64_t spExtra;
    uint32_t uiCount;
};

struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

class ValidateAndAddToObjectListFunctor {
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObject, bool abFlag);

    uint64_t rActor;
    uint64_t pCandidateRef;
    uint64_t rPackTarget;
    uint64_t rObjectList;
    uint8_t bStopAfterFirstFind;
};

struct TESContainer {
    void* unk00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Wrapper {
    BGSInventoryItem* ritem;
    ValidateAndAddToObjectListFunctor* arFunctor;
};

bool BGSInventoryItem_IsEquipped(const void* apContext, unsigned int auiFlags);

struct Visitor {
    Wrapper* captures;

    uint32_t operator()(ContainerObject* element) const
    {
        uint32_t result = 1;
        if (element != 0) {
            BGSInventoryItem* ctx = captures->ritem;
            TESBoundObject* pointer = element->pObj;
            uint32_t value = element->i_count;
            ctx->pObject = pointer;
            Stack* holder = ctx->spStackData;
            if (holder != 0) {
                uint32_t limited = value < 1u ? 1u : value;
                holder->uiCount = limited;
            }
            BGSInventoryItem* ctx2 = captures->ritem;
            ValidateAndAddToObjectListFunctor* state = captures->arFunctor;
            TESBoundObject* current = ctx2->pObject;
            bool check = BGSInventoryItem_IsEquipped(ctx2, 0);
            if (!state->ValidateAndAddToObjectList(current, check) || state->bStopAfterFirstFind == 0)
                result = 1;
            else
                result = 0;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x1406d33f0
uint32_t TESContainer_ForEachContainerObject_lambda_c4051fff(TESContainer* array, Wrapper* arFunc)
{
    Visitor visitor = { arFunc };
    uint32_t eresult = 1;
    uint32_t i = 0;
    for (; i < array->uiNumContainerObjects; ++i) {
        eresult = visitor(array->pContainerObjectsA[i]);
        if (eresult != 1u)
            i = array->uiNumContainerObjects;
    }
    return eresult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c4051fff

// @f4 0x1406d3790  shared/ai/BGSProcedureFind.cpp:247
namespace ns_ValidateAndAddToObjectListFunctor_operator_call {
extern "C" uint8_t BGSInventoryItem_IsEquipped(void* self, uint32_t flags);
extern "C" bool ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(void* self, void* a, uint8_t b);

struct ValidateAndAddToObjectListFunctor {
    uint8_t unk00[0x20];
    uint8_t bStopAfterFirstFind;
};

extern "C" uint32_t ValidateAndAddToObjectListFunctor_operator_call(ValidateAndAddToObjectListFunctor* self, BGSInventoryItem* arItem)
{
    void* rbx = arItem->pObject;
    uint8_t al = BGSInventoryItem_IsEquipped(arItem, 0);
    if (ValidateAndAddToObjectListFunctor_ValidateAndAddToObjectList(self, rbx, al)) {
        if (self->bStopAfterFirstFind != 0) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ValidateAndAddToObjectListFunctor_operator_call

// @f4 0x1406d3890
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataObjectList {
extern char IPackageDataTypeCheck_vftable;

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataObjectList(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

    if ((flags & 1) != 0)
    {
        operator delete(object);
    }

    return object;
}
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataObjectList

// @f4 0x1406d3ab0  shared/ai/IPackageData.h:148
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataObjectList {
// src: reasoned name

extern unsigned char kPackageDataObjectListTypeName[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataObjectList()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataObjectList

// @f4 0x1406d3af0  shared/ai/IPackageData.h:143
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataObjectList {
// src: reasoned name

extern unsigned char kPackageDataObjectListTypeName[];

void* BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataObjectList()
{
    return kPackageDataObjectListTypeName;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataObjectList

// @f4 0x1406d3b60  shared/ai/IPackageData.h:153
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
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList = BGSPackageDataTypeCheck_vftable_BGSPackageDataObjectList;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataObjectList

// @f4 0x1406d3be0  shared/ai/BGSProcessContext.h:285
struct BGSProcessContext
{
    BGSProcessParams* rParams;
    void SetContinueProcessing(bool abContinue);
};
void BGSProcessContext::SetContinueProcessing(bool abContinue)
{
    rParams->bContinueProcessing = abContinue;
}

// @f4 0x1406d3bf0  shared/ai/BGSProcessContext.h:195
// An object with a byte field at 0x32; the words below it are not read here.
struct SetterTarget
{
    uint64_t rProcessingActor;
    uint64_t pQuest;
    uint64_t PackageData;
    uint64_t rActorPackage;
    uint64_t rVisitor;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t bContinueProcessing;   // 0x32
};

// Stores a byte into the object's field at 0x32.
void BGSProcessParams_SetContinueProcessing(SetterTarget* target, uint8_t abContinue)
{
    target->bContinueProcessing = abContinue;
}

// @f4 0x1406d3c00  shared/ai/BGSProcedureFind.cpp:254
// An object with a byte field at 0x20; the words below it are not read here.
struct ValidateAndAddToObjectListFunctor
{
    uint64_t rActor;
    uint64_t pCandidateRef;
    uint64_t rPackTarget;
    uint64_t rObjectList;
    uint8_t bStopAfterFirstFind;   // 0x20
};

// Stores a byte into the object's field at 0x20.
void ValidateAndAddToObjectListFunctor_SetStopAfterFirstFind(ValidateAndAddToObjectListFunctor* target, uint8_t abSetting)
{
    target->bStopAfterFirstFind = abSetting;
}

// @f4 0x142a59d80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureFind

// @f4 0x142a59db0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureFind(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a59dc0  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// Original: dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity'. src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a59e10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind

// @f4 0x142a59e20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind

// @f4 0x142a59e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind

// @f4 0x142a59e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind

// @f4 0x142a59e50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind

// @f4 0x142a59e60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind

// @f4 0x142a59eb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind {
extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[8];
void BSFixedString_ctor(void* str);
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind();
int atexit_atonexit(void (*fn)());

// Original: dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName'. src: reasoned name (constructs the global empty string and registers its exit-time destructor)
void InitGlobalFixedString()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind

// @f4 0x142a59ed0  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59ef0  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59f10  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59f30  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59f50  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59f70  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59f90  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59fb0  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59fd0  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a59ff0  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a5a010  shared/ai/BGSTypedItem.h:57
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

// @f4 0x142a5a030  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureFind {
extern float DEG_1_BGSProcedureFind;
extern float DEG_15_BGSProcedureFind;

void init_DEG_15_BGSProcedureFind()
{
	DEG_15_BGSProcedureFind = 15.0f * DEG_1_BGSProcedureFind;
}
}   // namespace ns_init_DEG_15_BGSProcedureFind

// @f4 0x142a5a050  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureFind {
extern float DEG_TO_RAD_BGSProcedureFind;
extern float DEG_1_BGSProcedureFind;

void init_DEG_1_BGSProcedureFind()
{
    DEG_1_BGSProcedureFind = DEG_TO_RAD_BGSProcedureFind;
}
}   // namespace ns_init_DEG_1_BGSProcedureFind

// @f4 0x142a5a070  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureFind[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureFind()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureFind, 0);
}

// @f4 0x142a5a080  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFind {
extern float fHk2BSScaleSC_BGSProcedureFind;
extern float fBS2HkScaleSC_BGSProcedureFind;

void init_bhkConvert_fBS2HkScaleSC_BGSProcedureFind()
{
    fBS2HkScaleSC_BGSProcedureFind = 1.0f / fHk2BSScaleSC_BGSProcedureFind;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureFind

// @f4 0x142a5a0a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFind {
extern float DEG_15_BGSProcedureFind;
extern float fMaxAngleToConsiderForwardC_BGSProcedureFind;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFind()
{
    fMaxAngleToConsiderForwardC_BGSProcedureFind = DEG_15_BGSProcedureFind;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureFind

// @f4 0x142a5a0c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind {
extern float DEG_15_BGSProcedureFind;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind = DEG_15_BGSProcedureFind;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureFind

// @f4 0x142a5a0e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFind {
extern float DEG_1_BGSProcedureFind;
extern float fSmallAngleS_BGSProcedureFind;

void init_Movement_Constants_fSmallAngleS_BGSProcedureFind()
{
    fSmallAngleS_BGSProcedureFind = DEG_1_BGSProcedureFind;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureFind

// @f4 0x142a5a100  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFind {
extern float DEG_1_BGSProcedureFind;
extern float fSmallAngleSpeedS_BGSProcedureFind;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFind()
{
    fSmallAngleSpeedS_BGSProcedureFind = DEG_1_BGSProcedureFind;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureFind

// @f4 0x142a5a120  shared/ai/BGSProcedureFind.cpp:101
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
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureFindParamTypes_0_bRequired = 1;
    kProcedureFindParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureFindParamTypes_1_pParamName = "TargetSelector";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    kProcedureFindParamTypes_1_bRequired = 1;
    kProcedureFindParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
    kProcedureFindParamTypes_2_pParamName = "ObjectList";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataObjectList |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList = BGSPackageDataTypeCheck_vftable_BGSPackageDataObjectList;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList);
    }
    kProcedureFindParamTypes_2_bRequired = 0;
    kProcedureFindParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList;
    kProcedureFindParamTypes_3_pParamName = "SearchOwnInventory";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFindParamTypes_3_bRequired = 0;
    kProcedureFindParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFindParamTypes_4_pParamName = "RandomizeList";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFindParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFindParamTypes_4_bRequired = 0;
    kProcedureFindParamTypes_5_pParamName = "UseOwnedOnly";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureFindParamTypes_5_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureFindParamTypes_5_bRequired = 0;
}
}   // namespace ns_init_kProcedureFindParamTypes

// @f4 0x142a5a2f0  bshavok/bhkconvert.h:61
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

// @f4 0x142a5a320  bshavok/bhkconvert.h:55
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
extern "C" extern NiPtrElem BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[1 << 21];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = (1 << 21) - 1;
    NiPtrElem* p = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + (1 << 21);
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bb9c50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureFind

// @f4 0x142bb9c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureFind

// @f4 0x142bb9c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureFind

// @f4 0x142bb9c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureFind

// @f4 0x142bb9c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureFind

// @f4 0x142bb9ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureFind

// @f4 0x142bb9cd0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName'

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureFind

// @f4 0x142bb9ce0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureFind

// @f4 0x142bb9cf0
namespace ns_atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bb9d00
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureFind

// @f4 0x142bb9d10
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureFind

// @f4 0x142bb9d20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureFind

// @f4 0x142bb9d30
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bb9d40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureFind

// @f4 0x142bb9d50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureFind

// @f4 0x142bb9d60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureFind

// @f4 0x142bb9d70
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureFind

// @f4 0x142bb9d80
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureFind

// @f4 0x142bb9d90
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'BGSPackageDataTypeCheck<BGSPackageDataObjectList,BGSPackageDataObjectList>::QInstanceS::Instance'

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList;

void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataObjectList
