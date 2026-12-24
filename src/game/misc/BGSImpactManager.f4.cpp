// Functions of game/misc/BGSImpactManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x140d19e10
namespace ns_BGSImpactManager_ProcessEvent_BGSCollisionSoundEvent_BSTEventSource_BGSCollisionSoundEvent {
// Source: disassembly of 0x140d19e10 + PDB function facts (BGSImpactManager::ProcessEvent, params arEvt, __formal,
// local historyItem; BGSImpactManager::CollisionSoundPlayedRecently, params arSearchItem, auiCurrentTime)
// and PDB class layouts of BGSImpactManager, BGSCollisionSoundEvent, BGSImpactManager::CollisionSoundHistoryItem,
// BSTList, BSTListNode, BSTListConstIterator, BSTListIterator, BSTSingletonSDM bases; shared headers Setting.h, NiPoint3.h

// src: PC_PDB_2019 return type of the BSTEventSink<T>::ProcessEvent overrides (decorated W4BSEventNotifyControl)
enum BSEventNotifyControl { kContinue, kStop };   // src: reasoned (0 = keep notifying)

template <class T0> class BSTEventSource;

// src: PC_PDB_2019 BSTEventSink<T> (flag-only copy of BSTEventSink.h, with the ProcessEvent slot the overrides name)
template <class T0> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T0& arEvt, BSTEventSource<T0>* apSource) = 0;   // src: PC_PDB_2019 (overrides' declaration; apSource reasoned)
};

// src: PC_PDB_2019 BGSCollisionSoundEvent
struct BGSCollisionSoundEvent {
    const unsigned int Material1;   // 0x0
    const unsigned int Material2;   // 0x4
    const NiPoint3 Location;        // 0x8
    const float fVelocity;          // 0x14
};
struct BGSFootstepEvent;
struct BGSCombatImpactEvent;

class BGSMaterialType {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);   // shared symbol map (parameter name: src: reasoned)
};

namespace {
    // shared symbol map (anonymous-namespace function of this unit; parameter names: src: reasoned)
    bool PlayCollisionSound(const BGSMaterialType& arMaterial, BGSMaterialType& arOther, const BGSCollisionSoundEvent& arEvt);
}

// src: PC_PDB_2019 BSTListNode<T>
template <class T> class BSTListNode {
public:
    BSTListNode* pNext;   // 0x0
    BSTListNode* pPrev;   // 0x8
    T Data;               // 0x10
};

// src: PC_PDB_2019 BSTListConstIterator<T>
template <class T> class BSTListConstIterator {
public:
    BSTListConstIterator(BSTListNode<T>* apNode) : pCurrent(apNode) {}   // src: reasoned
    ~BSTListConstIterator() {}   // src: reasoned; Q14: a declared destructor gives the zero store of the temporaries flag the game has
    bool operator!=(const BSTListConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }   // src: reasoned
    bool operator==(const BSTListConstIterator& arOther) const { return pCurrent == arOther.pCurrent; }   // src: reasoned
    const T& operator*() const { return pCurrent->Data; }   // src: reasoned
    const T* operator->() const { return &pCurrent->Data; }   // src: reasoned
    BSTListConstIterator& operator++() { pCurrent = pCurrent->pNext; return *this; }   // src: reasoned
    BSTListNode<T>* pCurrent;   // 0x0
};

// src: PC_PDB_2019 BSTListIterator<T> (base BSTListConstIterator<T>)
template <class T> class BSTListIterator : public BSTListConstIterator<T> {
public:
    BSTListIterator(BSTListNode<T>* apNode) : BSTListConstIterator<T>(apNode) {}   // src: reasoned
};

template <class T> class BSTListHeapAllocator {};   // src: PC_PDB_2019 (empty)

// src: PC_PDB_2019 BSTList<T, Allocator> (pList 0x0: the list's end node)
template <class T, template <class> class A> class BSTList : public A<T> {
public:
    typedef BSTListIterator<T> iterator;   // src: reasoned
    iterator begin() { return iterator(pList ? pList->pNext : 0); }   // src: shared symbol map name BSTList<T>::begin (body from the disassembly)
    iterator end() { return iterator(pList); }   // src: shared symbol map name BSTList<T>::end (body from the disassembly)
    bool AddBack(const T& arItem);   // shared symbol map
    iterator Find(const T& arItem)   // src: reasoned (search loop read from the disassembly of 0x140d1b400); Q14: separate member, the inlined copy needs it
    {
        iterator it = begin();
        iterator found = end();
        for (; it != end(); ++it) {
            if (found != end()) break;
            if (*it == arItem) found = it;
        }
        return found;
    }
    BSTListNode<T>* pList;   // 0x0
};

// src: PC_PDB_2019 BSTSingletonSDM<T, S> : BSTSingletonSDMBase<BSTSDMTraits<T, S<T> > > (two empty bases at 0 and 1)
template <class T, class S> struct BSTSDMTraits {};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class Tr, class S> struct BSTSingletonSDMBase : public Tr, public S {};
template <class T, template <class> class S> struct BSTSingletonSDM
    : public BSTSingletonSDMBase<BSTSDMTraits<T, S<T> >, S<T> > {};

// src: PC_PDB_2019 BGSImpactManager (bases at 0x0/0x8/0x10/0x18; CollisionSoundHistory 0x20)
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>,
                         public BSTEventSink<BGSCombatImpactEvent>,
                         public BSTEventSink<BGSCollisionSoundEvent>,
                         public BSTSingletonSDM<BGSImpactManager, BSTSingletonSDMOpStaticBuffer> {
public:
    // src: PC_PDB_2019 BGSImpactManager::CollisionSoundHistoryItem
    struct CollisionSoundHistoryItem {
        CollisionSoundHistoryItem(unsigned int auiMType1, unsigned int auiMType2, unsigned __int64 auiTime)   // src: reasoned
            : MType1(auiMType1), MType2(auiMType2), uiLastCollisionTime(auiTime) {}
        bool operator==(const CollisionSoundHistoryItem& arOther) const   // src: reasoned (either material order)
        {
            return (MType1 == arOther.MType1 && MType2 == arOther.MType2) ||
                   (MType1 == arOther.MType2 && MType2 == arOther.MType1);
        }
        unsigned int MType1;                    // 0x0
        unsigned int MType2;                    // 0x4
        unsigned __int64 uiLastCollisionTime;   // 0x8
    };

    virtual BSEventNotifyControl ProcessEvent(const BGSFootstepEvent& arEvt, BSTEventSource<BGSFootstepEvent>* __formal);
    virtual BSEventNotifyControl ProcessEvent(const BGSCombatImpactEvent& arEvt, BSTEventSource<BGSCombatImpactEvent>* __formal);
    virtual BSEventNotifyControl ProcessEvent(const BGSCollisionSoundEvent& arEvt, BSTEventSource<BGSCollisionSoundEvent>* __formal);

private:
    bool CollisionSoundPlayedRecently(const CollisionSoundHistoryItem& arSearchItem, unsigned __int64 auiCurrentTime);

public:
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator> CollisionSoundHistory;   // 0x20
};

extern SettingT<INISettingCollection> iCollisionSoundTimeDelta;   // shared symbol map
extern unsigned __int64 appTimer_uiLastTime;   // the current time the history items are stamped with; no map name

// src: PC_PDB_2019 0x140d19e10
BSEventNotifyControl BGSImpactManager::ProcessEvent(const BGSCollisionSoundEvent& arEvt, BSTEventSource<BGSCollisionSoundEvent>* __formal)
{
    BGSMaterialType* pMaterial1 = BGSMaterialType::GetMaterialFromID(arEvt.Material1);   // src: reasoned
    BGSMaterialType* pMaterial2 = BGSMaterialType::GetMaterialFromID(arEvt.Material2);   // src: reasoned
    if (pMaterial1 && pMaterial2) {
        unsigned __int64 uiTime = appTimer_uiLastTime;   // src: reasoned; Q14: read once before the item, as the game loads it first
        CollisionSoundHistoryItem historyItem(arEvt.Material1, arEvt.Material2, uiTime);
        if (!CollisionSoundPlayedRecently(historyItem, uiTime)) {
            bool bPlayed = PlayCollisionSound(*pMaterial1, *pMaterial2, arEvt);   // src: reasoned
            if (PlayCollisionSound(*pMaterial2, *pMaterial1, arEvt) || bPlayed) {
                CollisionSoundHistory.AddBack(historyItem);
            }
        }
    }
    return kContinue;
}

// @f4-second-body 0x140d1b400
bool BGSImpactManager::CollisionSoundPlayedRecently(const CollisionSoundHistoryItem& arSearchItem, unsigned __int64 auiCurrentTime)   // src: PC_PDB_2019 0x140d1b400
{
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator>::iterator found = CollisionSoundHistory.Find(arSearchItem);
    return found != CollisionSoundHistory.end() && auiCurrentTime - found->uiLastCollisionTime <= iCollisionSoundTimeDelta.uValue.u;
}
}   // namespace ns_BGSImpactManager_ProcessEvent_BGSCollisionSoundEvent_BSTEventSource_BGSCollisionSoundEvent

// @f4 0x140d1a050
namespace ns_BGSImpactManager_CleanCollisionSoundHistory {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern SettingT<INISettingCollection> iCollisionSoundTimeDelta;

class MemoryManager {
public:
    void Deallocate(void* storage, bool aligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

template <class T>
class BSTListNode {
public:
    BSTListNode* next;
    BSTListNode* previous;
    T value;

    void Unlink() {
        previous->next = next;
        next->previous = previous;
        previous = nullptr;
        next = nullptr;
    }
};

class BSTListHeapAllocator {};

template <class T, class Allocator>
class BSTList {
    typedef BSTListNode<T> Node;

public:
    class Iterator {
    public:
        explicit Iterator(Node* node) : node(node) {}
        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        ~Iterator() {}

    private:
        friend class BSTList;
        Node* node;
    };

    Iterator begin() const { return Iterator(sentinel ? sentinel->next : nullptr); }
    Iterator end() const { return Iterator(sentinel); }

    Iterator erase(Iterator position) {
        Node* node = position.node;
        Node* next = node->next;
        node->Unlink();
        MemoryManager::GetSingleton()->Deallocate(node, false);
        return Iterator(next);
    }

private:
    Node* sentinel;
};

class BGSImpactManager {
public:
    void CleanCollisionSoundHistory(unsigned __int64 timestamp);

private:
    struct CollisionSoundHistoryItem {
        unsigned int firstMaterial;
        unsigned int secondMaterial;
        unsigned __int64 timestamp;
    };

    unsigned char managerState[0x20];
    BSTList<CollisionSoundHistoryItem, BSTListHeapAllocator> collisionSoundHistory;
};

// src: PC_PDB_2019 0x140d1a050
void BGSImpactManager::CleanCollisionSoundHistory(unsigned __int64 timestamp) {
    auto item = collisionSoundHistory.begin();
    while (item != collisionSoundHistory.end() &&
           timestamp - (*item).timestamp > static_cast<unsigned int>(iCollisionSoundTimeDelta.uValue.i))
        item = collisionSoundHistory.erase(item);
}
}   // namespace ns_BGSImpactManager_CleanCollisionSoundHistory

// @f4 0x140d1a130
namespace ns_BGSImpactManager_PlayImpactEffect_TESObjectREFR_char_char_NiPoint3A_float_bool_bool {
class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class NiPoint3A
{
public:
    float x, y, z, w;
};

class TESObjectREFR;

class TESForm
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetFormEditorID();
};

class BGSImpactDataSet : public TESForm
{
};

struct ImpactDataSetArray
{
    class Iterator
    {
    public:
        Iterator(BGSImpactDataSet** apItem) : item(apItem) {}
        BGSImpactDataSet* operator*() const { return *item; }
        void operator++() { ++item; }
        bool operator!=(const Iterator& arOther) const { return item != arOther.item; }
        BGSImpactDataSet** item;
    };

    Iterator begin()
    {
        BGSImpactDataSet** first = 0;
        if (base.size)
            first = (BGSImpactDataSet**)allocator.data;
        return Iterator(first);
    }
    Iterator end()
    {
        BGSImpactDataSet** last;
        if (!base.size)
            last = 0;
        else
            last = (BGSImpactDataSet**)allocator.data + base.size;
        return Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESDataHandler
{
public:
    uint8_t unk00[0xa28];
    ImpactDataSetArray impactDataSets;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

class BGSImpactManager
{
public:
    bool PlayImpactEffect(TESObjectREFR* apRefObject, const char* apString, const char* apNodeString,
                          const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
    bool PlayImpactEffect(TESObjectREFR* apRefObject, BGSImpactDataSet* apImpactDataSet, const BSFixedString& arNodeString,
                          const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation);
};

struct FindImpactDataSetByName
{
    FindImpactDataSetByName(const char* apString) : name(apString), result(0) {}
    bool operator()(BGSImpactDataSet* apImpactDataSet)
    {
        if (!apImpactDataSet)
            return false;
        const char* pSearchName = name.QString();
        if (_stricmp(pSearchName, apImpactDataSet->GetFormEditorID()))
            return false;
        result = apImpactDataSet;
        return true;
    }

    BSFixedString name;
    BGSImpactDataSet* result;
};

template <class Functor>
__forceinline void ForEachImpactDataSet(Functor& func)
{
    for (BGSImpactDataSet* pCurrent : BSTSingletonSDMBase_pinstanceS_17->impactDataSets)
    {
        if (func(pCurrent))
            break;
    }
}

// src: PC_PDB_2019 0x140d1a130
bool BGSImpactManager::PlayImpactEffect(TESObjectREFR* apRefObject, const char* apString, const char* apNodeString,
                                        const NiPoint3A& aPickDir, float afPickLength, bool abApplyNodeRotation, bool abUseNodeLocalRotation)
{
    FindImpactDataSetByName func(apString);
    ForEachImpactDataSet(func);
    return PlayImpactEffect(apRefObject, func.result, BSFixedString(apNodeString), aPickDir, afPickLength,
                            abApplyNodeRotation, abUseNodeLocalRotation);
}
}   // namespace ns_BGSImpactManager_PlayImpactEffect_TESObjectREFR_char_char_NiPoint3A_float_bool_bool

// @f4 0x140d1b020
namespace ns_BGSImpactManager_ImpactDebugDataManager_Disable {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct BGSImpactManagerDebugDatum;

namespace BGSImpactManager {
class ImpactDebugDataManager
{
public:
    void Disable();

    BSTArrayHeapAllocator DebugDataAlloc;  // 0
    uint32_t DebugDataSize;                // 0x10 (BSTArray size)
    uint32_t pad14;
    BSSpinLock DebugDataLock;              // 0x18
    uint32_t uiTrackerIndex;               // 0x20
    uint32_t eCurrentLogLevel;             // 0x24
    bool bDebugEnabled;                    // 0x28
    bool bDataChanged;                     // 0x29
};
}

// src: PC_PDB_2019 0x140d1b020
void BGSImpactManager::ImpactDebugDataManager::Disable()
{
    DebugDataLock.Lock();
    if (bDebugEnabled)
    {
        ScopedMemoryContext scope(8);
        bDebugEnabled = false;
        if (DebugDataAlloc.data)
        {
            DebugDataAlloc.Deallocate();
            DebugDataSize = 0;
        }
    }
    DebugDataLock.Unlock();
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_Disable

// @f4 0x142a9e740
namespace ns_init_iCollisionSoundTimeDelta {
// src: PC_PDB_2019 0x142a9e740: iCollisionSoundTimeDelta. One definition, two functions: its dynamic initializer 0x142a9e740 and its atexit
// destructor 0x142bd9040.
SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
}   // namespace ns_init_iCollisionSoundTimeDelta

// @f4 0x142bd9000
namespace ns_atexit_fCollisionSoundHeavyThreshold {
// src: PC_PDB_2019 0x142a9e670: fCollisionSoundHeavyThreshold. One definition, two functions: its dynamic initializer 0x142a9e670 and its atexit
// destructor 0x142bd9000.
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);
}   // namespace ns_atexit_fCollisionSoundHeavyThreshold

// @f4 0x142bd9040
namespace ns_atexit_iCollisionSoundTimeDelta {
// src: PC_PDB_2019 0x142a9e740: iCollisionSoundTimeDelta. One definition, two functions: its dynamic initializer 0x142a9e740 and its atexit
// destructor 0x142bd9040.
SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
}   // namespace ns_atexit_iCollisionSoundTimeDelta
