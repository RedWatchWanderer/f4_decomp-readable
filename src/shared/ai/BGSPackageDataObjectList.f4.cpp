// Functions of shared/ai/BGSPackageDataObjectList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x1406aef50
namespace ns_BGSPackageDataObjectList_GetDescription {
// src: PC_PDB_2019, string storage policy and members.
template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
    int SPrintF(const Character* format, ...);
    BSStringT& operator+=(const Character* text);

    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PDB 1.10.155, handle resolution and the smart pointer's ownership of the reference.
class HandleManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <>
class NiPointer<TESObjectREFR>
{
public:
    NiPointer() : m_pObject(nullptr) {}

    TESObjectREFR* getPtr() const { return m_pObject; }

private:
    TESObjectREFR* m_pObject;
};

template <class Object, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const ObjectRefHandle& handle, NiPointer<Object>& pointer);
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    explicit BSPointerHandleSmartPointer(const ObjectRefHandle& handle)
    {
        Interface::GetSmartPointer(handle, *this);
    }
};

// src: PDB 1.10.155, package data bases and object list item layout.
class AIWorldLocationContext;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class IAIWorldLocation;
class PackageLocation;
class BSFixedString;
enum PACK_INTERRUPT_TARGET : int;
enum PACK_INTERRUPT_LOCATION : int;

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
    virtual const PackageLocation* GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const = 0;
};

class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm*) = 0;
    virtual void Load(TESFile*) = 0;
    virtual void Copy(const IPackageData*) = 0;
    virtual bool Compare(const IPackageData*) const = 0;
    virtual bool Validate(BGSPackageDataValidationContext&) const = 0;
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION, ObjectRefHandle);
    virtual void SaveGame(BGSSaveFormBuffer*) const;
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void GetDescription(BSString&, TESForm*) const = 0;
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

class IAITarget : public IPackageDataAIWorldLocationHandle
{
};

template <class Target>
class BGSNamedPackageData : public Target
{
    // src: reasoned name, the stored name and flags share one word.
    uint64_t nameAndFlags;
};

class ObjectListItem : public IAITarget
{
public:
    ObjectRefHandle hRef;
    TESBoundObject* pObject;
    int iAmount;
    unsigned int uiAcquireType;
    float fSortDist;
    float fRadius;
};

// src: PDB 1.10.155, const array iterators use null for the endpoints of an empty array.
template <class Item>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const Item* item) : current(item) {}

    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
    const Item& operator*() const { return *current; }
    const Item* GetCurrent() const { return current; }
    void operator++() { ++current; }

private:
    const Item* current;
};

template <class Item, class Allocator>
BSTArrayConstIterator<Item> begin(const BSTArray<Item, Allocator>& array)
{
    const Item* first = nullptr;
    // Q14: initialize the first iterator before computing the last iterator.
    if (array.size)
        first = static_cast<const Item*>(array.data);
    return BSTArrayConstIterator<Item>(first);
}

template <class Item, class Allocator>
BSTArrayConstIterator<Item> end(const BSTArray<Item, Allocator>& array, const BSTArrayConstIterator<Item>& first)
{
    return BSTArrayConstIterator<Item>(
        array.size == 0 ? nullptr : first.GetCurrent() + array.size);
}

class BGSPackageDataObjectList;

class ObjectListIterInterface
{
public:
    BGSPackageDataObjectList* ObjList;
};

// src: PC_PDB_2019, object list class layout.
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget>
{
public:
    virtual void GetDescription(BSString& arBuf, TESForm*) const;

    ObjectListIterInterface IterInterface;
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;
    float fRadius;
};

// src: reasoned name, releases the reference acquired while resolving a handle.
struct ObjectReferenceRelease
{
    TESObjectREFR& object;
    ~ObjectReferenceRelease() { object.DecRefCount(); }
};

// src: PC_PDB_2019 0x1406aef50
void BGSPackageDataObjectList::GetDescription(BSString& arBuf, TESForm*) const
{
    arBuf.SPrintF("radius %.3f", fRadius);
    if (Array.size == 0)
    {
        arBuf += "[Empty]";
        return;
    }

    bool first = true;
    auto item = begin(Array);
    const auto last = end(Array, item);
    for (; item != last; ++item)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref((*item).hRef);
        if (TESObjectREFR* ref = spref.getPtr())
        {
            ObjectReferenceRelease release = {*ref};
            BSString buf;
            buf.SPrintF("%c %s(%08X)", first ? ':' : ',', ref->GetFormEditorID(), ref->GetFormID());
            // Q14: retain the resolved reference and the buffer through their cleanup.
            char* text = buf.pString;
            arBuf += text ? text : "";
            first = false;
            if (text)
            {
                MemoryManager::Instance().Deallocate(text, false);
                buf.pString = nullptr;
            }
        }
    }
}
}   // namespace ns_BGSPackageDataObjectList_GetDescription

// @f4 0x1406af1a0
namespace ns_BGSPackageDataObjectList_AllocateLocation {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) : m_pObject(p)
    {
        if (p)
            p->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;
};

class BGSPrimitive;
class ExtraDataList {
public:
    BGSPrimitive* GetPrimitive() const;
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    float GetRadius() const;
};

class Actor : public TESObjectREFR {};
class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
class AIWorldLocationContext {
public:
    TESObjectREFR& rUser;
};
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
};
class IPackageData {
public:
    virtual ~IPackageData();
};
class IAITarget : public IAIWorldLocationHandle, public IPackageData {};
struct BSStringPool { struct Entry; };
class BSFixedString {
    BSStringPool::Entry* pData;
};
template<class T>
class BGSNamedPackageData : public T {
    BSFixedString name; // name inferred
};
class ObjectListItem : public IAITarget {
public:
    BSPointerHandle<TESObjectREFR> hRef;
};
class BGSPackageDataObjectList;
class ObjectListIterInterface {
    BGSPackageDataObjectList* pList; // name inferred
};
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget> {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;

    ObjectListIterInterface IterInterface;
    BSTArray<ObjectListItem> Array;
    float fRadius;
};

class BGSAIWorldLocationPrimitive : public IAIWorldLocation {
public:
    static BGSAIWorldLocationPrimitive* Allocate(const NiPointer<TESObjectREFR>&);
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>&, float);
};

extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;

// src: PC_PDB_2019 0x1406af1a0
const IAIWorldLocation* BGSPackageDataObjectList::AllocateLocation(AIWorldLocationContext& arContext) const
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(112), false, 0, 0);
    const IAIWorldLocation* result = 0;
    if (Array.size)
    {
        NiPointer<TESObjectREFR> spUser(&arContext.rUser);
        NiPointer<TESObjectREFR> spRef;
        const ObjectListItem* items = static_cast<const ObjectListItem*>(Array.data);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(items[0].hRef, spRef);

        float radius;
        if (fRadius > 0.0f)
            radius = fRadius;
        else
        {
            radius = fAIDistanceRadiusMinLocation.uValue.f;
            if (spRef)
            {
                TESObjectREFR* ref = spRef;
                Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
                if (actor)
                    radius += ref->GetRadius();
            }
        }

        if (spRef)
        {
            if (spRef->spExtraList->GetPrimitive())
                result = BGSAIWorldLocationPrimitive::Allocate(spRef);
            else
                result = BGSAIWorldLocationRefRadius::Allocate(spRef, radius);
        }
        else
            result = BGSAIWorldLocationRefRadius::Allocate(spUser, radius);
    }
    return result;
}
}   // namespace ns_BGSPackageDataObjectList_AllocateLocation

// @f4 0x1406af300
namespace ns_BGSPackageDataObjectList_IsRefAtLocation {
extern __declspec(thread) int32_t etMemContextS_2;

struct MemoryContextGuard {
    int32_t iPrevious;

    MemoryContextGuard(int32_t iNewContext)
        : iPrevious(etMemContextS_2)
    {
        etMemContextS_2 = iNewContext;
    }

    ~MemoryContextGuard() {
        etMemContextS_2 = iPrevious;
    }
};

class AIWorldLocationContext;
class TESObjectREFR;

class ObjectListItem {
public:
    virtual ~ObjectListItem();
    virtual void v1();
    virtual void v2();
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) const {
        return static_cast<T*>(Allocator::data)[aIndex];
    }
};

class BGSPackageDataObjectList {
public:
    virtual ~BGSPackageDataObjectList();
    virtual void v1();
    virtual void v2();
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;

    uint8_t pad08[0x18];
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;
    float fRadius;
};

// src: PC_PDB_2019 0x1406af300
bool BGSPackageDataObjectList::IsRefAtLocation(
    AIWorldLocationContext& arContext,
    TESObjectREFR* apThatRef) const
{
    MemoryContextGuard kGuard(0x70);
    if (Array.size != 0) {
        return Array[0].IsRefAtLocation(arContext, apThatRef);
    }
    return false;
}
}   // namespace ns_BGSPackageDataObjectList_IsRefAtLocation

// @f4 0x1406af390
namespace ns_BGSPackageDataObjectList_GetObjectA {
class AITargetContext;

class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x18];
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    T* pObject;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t& handle, NiPointer<TESObjectREFR>& out);

struct ObjectListItem {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t hRef;                      // 0x10
    TESBoundObject* pObject;            // 0x18
};

struct ObjectListArray : BSTArrayHeapAllocator, BSTArrayBase {
    const ObjectListItem& operator[](uint32_t index) const { return static_cast<const ObjectListItem*>(data)[index]; }
};

class BGSPackageDataObjectList {
public:
    virtual TESBoundObject* GetObjectA(AITargetContext&) const;

    uint8_t unk08[0x18];
    ObjectListArray Array;              // 0x20
    float fRadius;                      // 0x38
};

// src: PC_PDB_2019 0x1406af390
TESBoundObject* BGSPackageDataObjectList::GetObjectA(AITargetContext&) const
{
    TESBoundObject* object = 0;
    if (Array.size != 0) {
        const ObjectListItem& item = Array[0];
        object = item.pObject;
        if (!object) {
            NiPointer<TESObjectREFR> spRef;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(item.hRef, spRef);
            if (spRef.pObject)
                object = spRef.pObject->data.pObjectReference;
        }
    }
    return object;
}
}   // namespace ns_BGSPackageDataObjectList_GetObjectA

// @f4 0x1406b0470
namespace ns_BGSPackageDataObjectList_ctor {
class BSFixedString { public: BSFixedString(); const char* data; };
class IAIWorldLocationHandle { public: virtual ~IAIWorldLocationHandle(); };
class IPackageData { public: virtual ~IPackageData(); };
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
template<class Base> class BGSNamedPackageData : public Base {
public:
    uint64_t NameAndFlags;
    __forceinline BGSNamedPackageData() : NameAndFlags(1) { new(&NameAndFlags) BSFixedString; }
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
struct ObjectListArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ObjectListArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget> {
public:
    void* IterInterface;
    ObjectListArray Array;
    float fRadius;
    BGSPackageDataObjectList();
};
// src: PC_PDB_2019 0x1406b0470
BGSPackageDataObjectList::BGSPackageDataObjectList() : fRadius(0) { IterInterface = this; }
}   // namespace ns_BGSPackageDataObjectList_ctor
