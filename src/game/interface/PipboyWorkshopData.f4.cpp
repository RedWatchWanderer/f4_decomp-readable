// Functions of game/interface/PipboyWorkshopData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"

// @f4 0x140c48880
namespace ns_PipboyWorkshopData_DoClearSink {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    void UnregisterSink(BSTEventSink<T>* apSink);

    BSSpinLock lock;
    Unknown_SinkArray sinks;
    Unknown_SinkArray pendingRegisters;
    Unknown_SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Walks the items of a const BSTArray.  src: PC_PDB_2019 BSTArrayConstIterator<T>
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent;
};

// The engine's dynamic array.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        const T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const T*>(data);
        }
        return BSTArrayConstIterator<T>(first);
    }

    BSTArrayConstIterator<T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return BSTArrayConstIterator<T>(last);
    }
};

namespace Workshop {
// Sent when workshop mode starts or ends.  src: PC_PDB_2019 Workshop::WorkshopModeEvent
struct WorkshopModeEvent {
    NiPointer<TESObjectREFR> spWorkshop;
    bool Start;
};

// src: PC_PDB_2019 0x1401f65e0
const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

// Workshop::UnregisterForWorkshopModeEvent (src: PC_PDB_2019 0x1401f41c0); the name is not in the symbol map yet.
void Workshop_UnregisterForWorkshopModeEvent(BSTEventSink<Workshop::WorkshopModeEvent>* apSink);

// src: PC_PDB_2019 PipboyValueChangedEvent
struct PipboyValueChangedEvent;

// src: PC_PDB_2019 _RTL_CRITICAL_SECTION
struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

// src: PC_PDB_2019 BSCriticalSection
class BSCriticalSection {
public:
    _RTL_CRITICAL_SECTION CriticalSection;
};

class PipboyThrottleManager;
class PipboyValue;
class PipboyArray;

// A group of Pipboy data.  src: PC_PDB_2019 PipboyDataGroup
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    virtual ~PipboyDataGroup();

    BSCriticalSection PipboyDataMutex;
    PipboyThrottleManager& rThrottleManager;
    PipboyValue& rRootValue;
};

// The Pipboy's workshop data (first fields).  src: PC_PDB_2019 PipboyWorkshopData
class PipboyWorkshopData : public PipboyDataGroup, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                           public BSTEventSink<Workshop::WorkshopModeEvent> {
public:
    virtual void DoClearSink();

    PipboyArray& rWorkshopArray;
};

// Stops listening for workshop mode and for the actor values of every workshop.
// src: PC_PDB_2019 0x140c48880
void PipboyWorkshopData::DoClearSink()
{
    Workshop_UnregisterForWorkshopModeEvent(this);
    for (const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhWorkshop : Workshop::QAllWorkshopsArray()) {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rhWorkshop, spworkshop);
        if (spworkshop) {
            spworkshop->UnregisterSink(this);
        }
    }
}
}   // namespace ns_PipboyWorkshopData_DoClearSink

// @f4 0x140c48c50
namespace ns_PipboyWorkshopData_ProcessEvent_PipboyWorkshopData_2 {
// src: PC_PDB_2019 0x140c48c50

namespace BSCRC32 {
void GenerateCRC(unsigned int& aOut, unsigned int aValue, unsigned int aSeed);
void GenerateCRC(unsigned int& aOut, unsigned long long aValue, unsigned int aSeed);
}

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& arOther);
    BSFixedStringCS& operator=(BSFixedStringCS&& arOther);
    ~BSFixedStringCS();
    const char* pData;
};

template <class K, class V>
struct ScatterEntry
{
    K key;
    V value;
    ScatterEntry* next;
};

// Chained scatter table (BSTScatterTable layout: capacity at 0xc, chain end at 0x18, entries at 0x28)
template <class K, class V>
struct ScatterMap
{
    typedef ScatterEntry<K, V> Entry;
    char pad0[0xc];
    unsigned int capacity;
    char pad1[8];
    Entry* chainEnd;
    char pad2[8];
    Entry* entries;

    template <class H>
    Entry* Find(const K& key, const H& hashKey, unsigned int& hash)
    {
        Entry* result = 0;
        BSCRC32::GenerateCRC(hash, hashKey, 0);
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != chainEnd);
            }
        }
        return result;
    }

    template <class H>
    void Get(const K& key, const H& hashKey, unsigned int& hash, V& out)
    {
        Entry* e = Find(key, hashKey, hash);
        if (e) {
            out = e->value;
        }
    }

    template <class H>
    bool GetAt(const K& key, const H& hashKey, unsigned int& hash, V& out)
    {
        BSCRC32::GenerateCRC(hash, hashKey, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != chainEnd);
            }
        }
        bool found = (result != 0);
        if (found) {
            out = result->value;
        }
        return found;
    }
};

struct PipboyValue
{
    virtual ~PipboyValue();
    char pad[0x10];
};

struct PipboyStringValue : public PipboyValue
{
    BSFixedStringCS value;   // 0x18
};

struct PipboyUIntValue : public PipboyValue
{
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void MarkChanged();   // 0x28
    unsigned int value;           // 0x18 (after the base)
};

class PipboyObject;
struct PipboyArray
{
    char pad[0x18];
    PipboyObject** data;
};

class PipboyObject
{
public:
    char pad[0x18];
    ScatterMap<const char*, PipboyStringValue*> members;   // 0x18
};

extern "C" PipboyArray* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject* apObject, const unsigned long long* apKey);
extern "C" unsigned int PipboyArray_GetSize(PipboyArray* apArray);
extern "C" PipboyUIntValue* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject* apObject, const unsigned long long* apKey);

extern "C" const unsigned long long PipboyWorkshopData_WorkshopDataListKeySC;
extern "C" const unsigned long long PipboyWorkshopData_ValueKeySC;
extern "C" const char* PipboyWorkshopData_TextKeySC;

namespace Workshop {
struct WorkshopModeEvent
{
    TESObjectREFR* rWorkshopRef;
    bool abOpening;
};
}

template <class T> class BSTEventSource;

template <class E>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const E& arEvent, BSTEventSource<E>* apSource) = 0;
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    char pad[0x90];
};

struct ActorValueChangedEvent;

class PipboyWorkshopData : public PipboyDataGroup, public BSTEventSink<ActorValueChangedEvent>, public BSTEventSink<Workshop::WorkshopModeEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent& arEvt, BSTEventSource<Workshop::WorkshopModeEvent>*);
private:
    void UpdateWorkshopRatings(PipboyObject& arObject, TESObjectREFR& arRef);

public:
    PipboyArray* rWorkshopArray;                                                       // 0xa8
    ScatterMap<unsigned int, PipboyObject*> WorkshopMap;                              // 0xb0
    char pad1[0x30];                                                                   // 0xe0
    ScatterMap<const char*, unsigned int (*)(const TESObjectREFR&)> GetValueFunctions;   // 0x110
};

BSEventNotifyControl PipboyWorkshopData::ProcessEvent(const Workshop::WorkshopModeEvent& arEvt, BSTEventSource<Workshop::WorkshopModeEvent>*)
{
    unsigned int hash1;
    unsigned int hash2;
    unsigned int hash3;
    if (!arEvt.abOpening) {
        TESObjectREFR* ref = arEvt.rWorkshopRef;
        if (ref) {
            unsigned int formID = ref->iFormID;
            ScatterEntry<unsigned int, PipboyObject*>* found = WorkshopMap.Find(formID, formID, hash1);
            if (found) {
                PipboyObject* workshop = found->value;
                if (workshop) {
                    PipboyArray* items = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(workshop, &PipboyWorkshopData_WorkshopDataListKeySC);
                    unsigned int count = PipboyArray_GetSize(items);
                    BSFixedStringCS workshopItemName;
                    for (unsigned int i = 0; i < count; ++i) {
                        PipboyObject* item = items->data[i];
                        PipboyStringValue* nameValue = 0;
                        item->members.Get(PipboyWorkshopData_TextKeySC, (unsigned long long)PipboyWorkshopData_TextKeySC, hash2, nameValue);
                        {
                            BSFixedStringCS currentName(nameValue->value);
                            workshopItemName = static_cast<BSFixedStringCS&&>(currentName);
                        }
                        unsigned int (*fn)(const TESObjectREFR&);
                        bool hasGetter = GetValueFunctions.GetAt(workshopItemName.pData, (unsigned long long)workshopItemName.pData, hash3, fn);
                        if (hasGetter) {
                                                        PipboyUIntValue* prim = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(item, &PipboyWorkshopData_ValueKeySC);
                            unsigned int v = fn(*ref);
                            if (prim->value != v) {
                                prim->value = v;
                                prim->MarkChanged();
                            }
                        }
                    }
                    UpdateWorkshopRatings(*workshop, *ref);
                }
            }
        }
    }
    return kContinue;
}
}   // namespace ns_PipboyWorkshopData_ProcessEvent_PipboyWorkshopData_2

// @f4 0x140c492b0
namespace ns_PipboyWorkshopData_PopulateEntry_PipboyWorkshopData {
// src: PC_PDB_2019 0x140c492b0
class TESObjectREFR;
class PipboyArray;

class ActorValueInfo
{
public:
    const char* GetActorValueName() const;
};

class BGSDefaultObject
{
public:
    char pad[0x20];
    ActorValueInfo* pObject; // 0x20 (the default object's form)
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    void* pData;
};

class PipboyWorkshopData
{
private:
    void PopulateEntry(const TESObjectREFR& arWorkshop, const BGSDefaultObject& arObject, unsigned int (*const& apFunc)(const TESObjectREFR&), PipboyArray& arData);
    static void PopulateEntry(const TESObjectREFR& arWorkshop, const BSFixedStringCS& arName, unsigned int auiValue, int aiExtra, PipboyArray& arData);
};

void PipboyWorkshopData::PopulateEntry(const TESObjectREFR& arWorkshop, const BGSDefaultObject& arObject, unsigned int (*const& apFunc)(const TESObjectREFR&), PipboyArray& arData)
{
    ActorValueInfo* pInfo = arObject.pObject;
    if (pInfo)
    {
        BSFixedStringCS name(pInfo->GetActorValueName());
        PopulateEntry(arWorkshop, name, apFunc(arWorkshop), 0, arData);
    }
}
}   // namespace ns_PipboyWorkshopData_PopulateEntry_PipboyWorkshopData

// @f4 0x140c49320
namespace ns_PipboyWorkshopData_PopulateEntry_TESObjectREFR_ActorValueInfo_u_int_TESObjectREFR_PipboyArray {
struct NameSource;
struct NameTarget;

const char* ActorValueInfo_GetActorValueName(NameSource* source);

// A counted name string.
struct NameString {
    explicit NameString(const char* text) { BSFixedStringCS_ctor_char(this, text); }
    ~NameString() { BSFixedStringCS_dtor(this); }

    static void BSFixedStringCS_ctor_char(NameString* string, const char* text);
    static void BSFixedStringCS_dtor(NameString* string);

    const char* data;
};

void PipboyWorkshopData_PopulateEntry_TESObjectREFR_BSFixedStringCS_u_int_int_PipboyArray(NameTarget* target, const NameString& name, uint32_t value, void* unused, void* extra);

typedef uint32_t (*ValueGetter)(NameTarget* target);

// Applies the source's name with the getter's value to target.
void PipboyWorkshopData_PopulateEntry_TESObjectREFR_ActorValueInfo_u_int_TESObjectREFR_PipboyArray(void* unused, NameTarget* target, NameSource* source, ValueGetter* getter, void* extra) {
    NameString name(ActorValueInfo_GetActorValueName(source));
    PipboyWorkshopData_PopulateEntry_TESObjectREFR_BSFixedStringCS_u_int_int_PipboyArray(target, name, (*getter)(target), 0, extra);
}
}   // namespace ns_PipboyWorkshopData_PopulateEntry_TESObjectREFR_ActorValueInfo_u_int_TESObjectREFR_PipboyArray

// @f4 0x140c49390
namespace ns_PipboyWorkshopData_PopulateEntry_TESObjectREFR_BSFixedStringCS_u_int_int_PipboyArray {
class BSFixedString;
class BSFixedStringCS {
    const char* data;
};
class BGSKeyword;

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual unsigned char HasKeyword(const BGSKeyword* keyword, const void* context) const;
};

class TESObjectREFR {
    unsigned char referenceBase[0x50];
public:
    BGSKeywordForm keywords;
};

extern const BGSKeyword* MapMarkerRaider_DO_pForm;
extern const BSFixedString PipboyWorkshopData_TextKeySC;
extern const BSFixedString PipboyWorkshopData_ValueKeySC;
extern const BSFixedString PipboyWorkshopData_RatingKeySC;
extern const BSFixedString PipboyWorkshopData_RaiderKeySC;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class PipboyValue {
public:
    explicit PipboyValue(uint64_t parent);
    virtual ~PipboyValue();

private:
    unsigned int id;
    bool dirtyToGame;
    bool dirtyToPipboy;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(const T& value, PipboyValue* parent) : PipboyValue(reinterpret_cast<uint64_t>(parent)), value(value) {}
    virtual ~PipboyPrimitiveValue();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory);

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& name, const T& value) {
        auto* member = new PipboyPrimitiveValue<T>(value, this);
        AddMember(name, member);
        return *member;
    }

private:
    void AddMember(const BSFixedString& name, PipboyValue* value);
};

template <>
PipboyPrimitiveValue<BSFixedStringCS>& PipboyObject::CreateMember(const BSFixedString& name, const BSFixedStringCS& value);

class PipboyArray : public PipboyValue {
public:
    template <class T> T& CreateElement();
};

class PipboyWorkshopData {
private:
    static void PopulateEntry(const TESObjectREFR& workshop, const BSFixedStringCS& name,
                              unsigned int id, int rating, PipboyArray& entries);
};

// src: PC_PDB_2019 0x140c49390
void PipboyWorkshopData::PopulateEntry(const TESObjectREFR& workshop, const BSFixedStringCS& name,
                                      unsigned int id, int rating, PipboyArray& entries) {
    auto& entry = entries.CreateElement<PipboyObject>();
    entry.CreateMember(PipboyWorkshopData_TextKeySC, name);
    entry.CreateMember(PipboyWorkshopData_ValueKeySC, id);
    entry.CreateMember(PipboyWorkshopData_RatingKeySC, rating);
    entry.CreateMember(PipboyWorkshopData_RaiderKeySC, workshop.keywords.HasKeyword(MapMarkerRaider_DO_pForm, nullptr) != 0);
}
}   // namespace ns_PipboyWorkshopData_PopulateEntry_TESObjectREFR_BSFixedStringCS_u_int_int_PipboyArray

// @f4 0x140c49550
namespace ns_PipboyWorkshopData_SetRatingAndGetFunctions {
class TESObjectREFR;

class ActorValueInfo {
public:
    const char* GetActorValueName() const;
};

class BSFixedStringCS {
public:
    explicit BSFixedStringCS(const char* text);
    ~BSFixedStringCS();

    uintptr_t InternedKey() const { return reinterpret_cast<uintptr_t>(entry); }

private:
    const char* entry;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits> struct BSTScatterTableTraits;

template <class Traits> class BSTScatterTableKernel;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumBits>> {
public:
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, uint32_t hash, const K& key, const V& value, PreviousValueFunctor& previous);

protected:

    char tableState[0x20];
    Entry* entries;
    uint32_t allocationState;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();

    static uint32_t Hash(const BSFixedStringCS& key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key.InternedKey(), 0);
        return hash;
    }

public:
    template <class K, class V>
    void SetAt(const K& key, const V& value)
    {
        const uint32_t hash = Hash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        if (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous)) {
            do {
                Rehash();
            } while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous));
        }
    }
};

template <class V>
struct WorkshopFunctionTable {
    typedef BSFixedStringCS Key;
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableEntry<Key, V, Storage> Entry;
    typedef BSTScatterTableTraits<Key, V, Storage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<Entry>, 8> Traits;
    typedef BSTScatterTableBase<Traits> Type;
};

class PipboyWorkshopData {
    typedef int (*RatingFunction)(const TESObjectREFR&);
    typedef unsigned (*GetFunction)(const TESObjectREFR&);

    void SetRatingAndGetFunctions(const ActorValueInfo& actorValue, const RatingFunction& rating, const GetFunction& get);

    char workshopData[0xE8];
    WorkshopFunctionTable<RatingFunction>::Type ratingFunctions;
    WorkshopFunctionTable<GetFunction>::Type getFunctions;
};

// src: PC_PDB_2019 0x140c49550
void PipboyWorkshopData::SetRatingAndGetFunctions(const ActorValueInfo& actorValue, const RatingFunction& rating, const GetFunction& get)
{
    const BSFixedStringCS name(actorValue.GetActorValueName());
    ratingFunctions.SetAt(name, rating);
    getFunctions.SetAt(name, get);
}
}   // namespace ns_PipboyWorkshopData_SetRatingAndGetFunctions
