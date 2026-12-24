// Functions of game/interface/PipboyMapData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <functional>

// @f4 0x140c23490
namespace ns_PipboyMapData_ctor {
void BSTArrayHeapAllocator_ctor(void* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* apBase);        // BSTArrayBase::BSTArrayBase

extern const uint32_t BSTScatterTableKernel_deadbeef_195;   // BSTScatterTable sentinel (MapMarkerData const* -> PipboyObject*)
extern const uint32_t BSTScatterTableKernel_deadbeef_85;   // BSTScatterTable sentinel (uint32 -> ObjectRefHandle)
extern const uint32_t BSTScatterTableKernel_deadbeef_196;   // BSTScatterTable sentinel (ObjectRefHandle -> PipboyObject*)

struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent;
struct BGSActorCellEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class Event>
class BSTEventSource;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

// BSTHashMap<K, V> scatter table; S is the instantiation's empty-chain sentinel.
template <const uint32_t* S>
class BSTHashMap {
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiFreeIndex(0), pSentinel(S), pEntries(0) {}
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;         // 0c
    uint32_t uiFree;             // 10
    uint32_t uiFreeIndex;        // 14
    const uint32_t* pSentinel;   // 18
    uint64_t unk20;
    void* pEntries;              // 28
};

struct PipboyArray {
    PipboyArray() {
        BSTArrayHeapAllocator_ctor(&Allocator);
        BSTArrayBase_ctor(&Base);
    }
    BSTArrayHeapAllocator Allocator;   // 00
    BSTArrayBase Base;                 // 10
    uint32_t pad14;
};

class PipboyThrottleManager;
class PipboyValue {
public:
    virtual ~PipboyValue();
};
class PipboyObject : public PipboyValue {
};

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyThrottleManager& arThrottleManager, PipboyValue& arRootValue);
    virtual ~PipboyDataGroup();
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
};

class PipboyMapData : public PipboyDataGroup,
    public BSTEventSink<TravelMarkerStateChange::Event>,
    public BSTEventSink<PlayerUpdateEvent>,
    public BSTEventSink<BGSActorCellEvent>,
    public BSTEventSink<TESQuestEvent::Event>,
    public BSTEventSink<PlayerCharacterQuestEvent::Event>,
    public BSTEventSink<CustomMarkerUpdate::Event>,
    public BSTEventSink<LocationMarkerArrayUpdate::Event>,
    public BSTEventSink<LocalMapCameraUpdate::Event>,
    public BSTEventSink<TESLocationClearedEvent>,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    PipboyMapData(PipboyThrottleManager& arThrottleManager, PipboyObject& arMapObject);

    PipboyObject& rMapObject;                                // e8
    BSTHashMap<&BSTScatterTableKernel_deadbeef_195> TravelLocationsMarkers;       // f0
    BSTHashMap<&BSTScatterTableKernel_deadbeef_85> TravelLocationRefrHandles;    // 120
    PipboyArray DoorMarkers;                                 // 150
    PipboyArray DoorRefrHandles;                             // 168
    BSTHashMap<&BSTScatterTableKernel_deadbeef_196> LocalQuestMarkers;            // 180
    BSTHashMap<&BSTScatterTableKernel_deadbeef_196> WorldQuestMarkers;            // 1b0
    NiPoint3 PlayerLastLocalPosition;                        // 1e0
    NiPoint3 PlayerLastWorldPosition;                        // 1ec
    PipboyObject* pLocalPlayerMarker;                        // 1f8
    PipboyObject* pWorldPlayerMarker;                        // 200
    PipboyObject* pLocalCustomMarker;                        // 208
    PipboyObject* pWorldCustomMarker;                        // 210
    PipboyObject* pLocalPowerArmorMarker;                    // 218
    PipboyObject* pWorldPowerArmorMarker;                    // 220
    PipboyObject* pWorldMapExtents;                          // 228
    PipboyObject* pLocalMapExtents;                          // 230
};

// src: PC_PDB_2019 0x140c23490
PipboyMapData::PipboyMapData(PipboyThrottleManager& arThrottleManager, PipboyObject& arMapObject)
    : PipboyDataGroup(arThrottleManager, arMapObject),
      rMapObject(arMapObject),
      pLocalPlayerMarker(0),
      pWorldPlayerMarker(0),
      pLocalCustomMarker(0),
      pWorldCustomMarker(0),
      pLocalPowerArmorMarker(0),
      pWorldPowerArmorMarker(0) {
}
}   // namespace ns_PipboyMapData_ctor

// @f4 0x140c28430
namespace ns_lambda_9253dbdd_operator_call {
class HandleManager;
class BSFixedString;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (BGSLocation: TESForm at 0, then TESFullName and BGSKeywordForm)
// src: reasoned name (cleared: the byte at 134 that BGSLocation::SetLocationCleared sets)
class BGSLocation : public TESForm
{
public:
    // src: RTTI (TESFullName and BGSKeywordForm base sub-objects, 20 to 50)
    void* fullNameComponent;    // 20
    void* fullName;             // 28
    void* keywordFormBase;      // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t unkb8;             // b8
    uint64_t unkc0;             // c0
    uint64_t unkc8;             // c8
    uint64_t unkd0;             // d0
    uint64_t unkd8;             // d8
    uint64_t unke0;             // e0
    uint64_t unke8;             // e8
    uint64_t unkf0;             // f0
    uint64_t unkf8;             // f8
    uint64_t unk100;            // 100
    uint64_t unk108;            // 108
    uint64_t unk110;            // 110
    uint64_t unk118;            // 118
    uint64_t unk120;            // 120
    uint64_t unk128;            // 128
    uint32_t unk130;            // 130
    bool cleared;               // 134
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetEditorLocation is slot 76, hexadecimal 4c, of the primary virtual table;
    // the slots before it, TESForm's and this class's own, are not used here and carry their number)
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b();
    virtual BGSLocation* GetEditorLocation() const;             // 4c  src: PC_PDB_2019 0x14040f080
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

// src: modding-community layout (BSTHashMap: a scatter table; the capacity at 0c, the sentinel that ends every
// chain at 18 and the entry block of its allocator at 28)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;                // 00
        Value value;            // 04
        Entry* pNext;           // 08
    };

    // src: reasoned name (the position of an entry; a null entry when the key is not in the map)
    struct const_iterator
    {
        explicit const_iterator(Entry* apEntry) : pEntry(apEntry) {}

        Entry* pEntry;
    };

    // src: reasoned name (the position past the last entry)
    const_iterator end() const { return const_iterator(0); }

    // src: reasoned name (finds the entry of a key: the key's CRC picks the slot where its chain starts)
    const_iterator find(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        if (pEntries == 0)
            return end();
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry == 0 || pEntry->pNext == 0)
            return end();
        do
        {
            if (pEntry->key == aKey)
                return const_iterator(pEntry);
            pEntry = pEntry->pNext;
        } while (pEntry != 0 && pEntry != pSentinel);
        return end();
    }

    uint64_t unk00;             // 00
    uint32_t unk08;             // 08
    uint32_t uiCapacity;        // 0c
    uint32_t uiFree;            // 10
    uint32_t uiLastFree;        // 14
    Entry* pSentinel;           // 18
    uint64_t unk20;             // 20
    Entry* pEntries;            // 28
};

// src: PC_PDB_2019 (PipboyValue)
// src: modding-community layout (the id at 08, the parent at 10)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    // src: reasoned name (virtual slot 5: marks the value changed so the Pip-Boy is sent its new state)
    virtual void SetDirty();

    // src: PC_PDB_2019 0x140c47b10
    unsigned int GetId() const;

    uint32_t uiId;              // 08
    bool bDirty;                // 0c
    PipboyValue* pParent;       // 10
};

// src: PC_PDB_2019 (PipboyPrimitiveValue<bool>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;                    // 18
};

// src: PC_PDB_2019 (PipboyObject)
class PipboyObject : public PipboyValue
{
public:
    // src: PC_PDB_2019 0x140c171e0
    template <class T>
    T* GetMember(const BSFixedString& arName);
};

// src: PC_PDB_2019 (PipboyMapData)
// src: reasoned name (the map from the id of a travel marker's Pip-Boy object to the handle of its map marker)
class PipboyMapData
{
public:
    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t unkb8;             // b8
    uint64_t unkc0;             // c0
    uint64_t unkc8;             // c8
    uint64_t unkd0;             // d0
    uint64_t unkd8;             // d8
    uint64_t unke0;             // e0
    uint64_t unke8;             // e8
    uint64_t unkf0;             // f0
    uint64_t unkf8;             // f8
    uint64_t unk100;            // 100
    uint64_t unk108;            // 108
    uint64_t unk110;            // 110
    uint64_t unk118;            // 118
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> > travelMarkerHandles;    // 120
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;
extern BSFixedString PipboyMapData_DungeonClearedStatusSC;

// src: PC_PDB_2019 (<lambda_9253dbdd273c40cc75df53d1acd9241a>, a lambda of Game/Interface/PipboyMapData.cpp)
// src: reasoned name (the closure: it captures the map data and, by reference, the location to show as cleared)
struct lambda_9253dbdd273c40cc75df53d1acd9241a
{
    PipboyMapData* pMapData;
    BGSLocation*& rpLocation;

    BSContainer::ForEachResult operator()(unsigned int, PipboyObject* apTravelLocationMarker) const;
};

// src: PC_PDB_2019 0x140c28430
// Brings the cleared flag of one travel marker on the Pip-Boy map up to date when its map marker belongs to the
// captured location.
BSContainer::ForEachResult lambda_9253dbdd273c40cc75df53d1acd9241a::operator()(unsigned int,
    PipboyObject* apTravelLocationMarker) const
{
    // The handle of the marker's map reference, or the null handle when the map does not know the marker.
    unsigned int uiId = apTravelLocationMarker->GetId();
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> >& rMap = pMapData->travelMarkerHandles;
    BSPointerHandle<TESObjectREFR> hMarker = BSUntypedPointerHandle_21_5_hNull;
    // Q14: the entry is taken out of the iterator at once; keeping the iterator and testing it.pEntry gives the
    // same search, but the compiler drops the second null test of the found entry and the code is 5 bytes shorter.
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> >::Entry* pEntry = rMap.find(uiId).pEntry;
    if (pEntry != 0)
        hMarker = pEntry->value;

    // Look the map reference up by its handle.
    // Q14: the lookup fills a plain pointer, and the owning holder is made inside the branch where the reference
    // was found; one owning holder handed straight to the lookup reads the pointer back from the stack after the
    // calls and tests it again before the release (5 bytes longer).
    NiPointer<TESObjectREFR> spfound;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hMarker, spfound);
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spmarkerRef(spfound);
        if (spmarkerRef->GetEditorLocation() == rpLocation) {
            // The marker belongs to the location: copy its cleared flag into the Pip-Boy value.
            bool bCleared = rpLocation->cleared;
            PipboyPrimitiveValue<bool>* pCleared =
                apTravelLocationMarker->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_DungeonClearedStatusSC);
            if (pCleared->value != bCleared) {
                pCleared->value = bCleared;
                pCleared->SetDirty();
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_9253dbdd_operator_call

// @f4 0x140c29940
namespace ns_PipboyObject_CreateMember_float_PipboyMapData {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Owner;
struct Object_PipboyPrimitiveThrottledValue_float_ctor{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;Object_PipboyPrimitiveThrottledValue_float_ctor(void*,float,Owner*,void*);};
struct Owner{void PipboyObject_AddMember(void*,Object_PipboyPrimitiveThrottledValue_float_ctor*);Object_PipboyPrimitiveThrottledValue_float_ctor* PipboyObject_CreateMember_float_PipboyMapData(void*,const float&,void*,void*);};
Object_PipboyPrimitiveThrottledValue_float_ctor* Owner::PipboyObject_CreateMember_float_PipboyMapData(void* context,const float& value,void* argument,void* extra){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.Allocate(sizeof(Object_PipboyPrimitiveThrottledValue_float_ctor),0,false);Object_PipboyPrimitiveThrottledValue_float_ctor* object=memory?new(memory)Object_PipboyPrimitiveThrottledValue_float_ctor(argument,value,this,extra):0;PipboyObject_AddMember(context,object);return object;}
}   // namespace ns_PipboyObject_CreateMember_float_PipboyMapData

// @f4 0x140c2bf30
namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PlayerUpdateEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerUpdateEvent>* BSTSingletonSDMBase_pinstanceS_259;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PlayerUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_259 = static_cast<BSTGlobalEvent::EventSource<PlayerUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor

// @f4 0x140c2c2e0
namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_ctor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern const char string_2[];

class DynamicMemoryManagementPol
{};

template <class Char, int Capacity, class Policy>
class BSStringT
{
public:
    BSStringT(const BSStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
    {
        Set(other.pString ? other.pString : string_2, 0);
    }

    ~BSStringT()
    {
        Char* text = pString;
        if (text) {
            MemoryManager::GetSingleton()->Deallocate(text, false);
            pString = nullptr;
        }
    }

    bool Set(const Char* text, size_t length);

private:
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class PipboyValue
{
public:
    PipboyValue(unsigned __int64 parent);
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class ValueType>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(ValueType aValue, PipboyValue* apParent);
    virtual ~PipboyPrimitiveValue();

private:
    ValueType Value;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x140c2c2e0
template <>
PipboyPrimitiveValue<BSString>::PipboyPrimitiveValue(BSString aValue, PipboyValue* apParent)
    : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aValue)
{}
}   // namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_ctor

// @f4 0x140c2c3e0
namespace ns_PipboyThrottleSettings_unsigned_char_ctor {
template <class T>
class PipboyThrottleSettings;

template <>
class PipboyThrottleSettings<unsigned char> {
public:
    float DelayMs;
    std::function<bool __cdecl(unsigned char, unsigned char)> Predicate;

    // src: PC_PDB_2019 0x140c2c3e0
    PipboyThrottleSettings();
};

PipboyThrottleSettings<unsigned char>::PipboyThrottleSettings()
    : Predicate()
{
    DelayMs = -1.0f;
    Predicate = nullptr;
}
}   // namespace ns_PipboyThrottleSettings_unsigned_char_ctor

// @f4 0x140c2c480
namespace ns_PipboyThrottleSettings_bool_ctor {
template <class T>
struct PipboyThrottleSettings {
    PipboyThrottleSettings();

    float updateInterval;
    std::function<bool(T, T)> shouldUpdate;
};

// src: PC_PDB_2019 0x140c2c480
template <>
PipboyThrottleSettings<bool>::PipboyThrottleSettings() {
    updateInterval = -1.0f;
    shouldUpdate = nullptr;
}
}   // namespace ns_PipboyThrottleSettings_bool_ctor
