// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>

// @f4 0x1416240f0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BShkbAnimationGraph_LoadImpl {
// BShkbAnimationGraph::LoadImpl (src: PC_PDB_2019 0x1416240f0)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned& uiCRC, unsigned __int64, unsigned);   // 0x141b10830
}

struct SubgraphIdentifier;
extern void SubgraphIdentifier_ctor_void(SubgraphIdentifier*);   // SubgraphIdentifier::SubgraphIdentifier

struct SubgraphIdentifier
{
    SubgraphIdentifier() { SubgraphIdentifier_ctor_void(this); }
    void* p;
};

class IAnimationStreamRead
{
public:
    virtual ~IAnimationStreamRead();
    virtual unsigned char ReadByte();
    virtual void ReadHandle(SubgraphIdentifier&);
    virtual bool ReadTransform(void*);
    virtual void ReadUnknown20();
    virtual bool ReadVector(void*);
    virtual void ReadUnknown30();
    virtual void ReadFloat(float&);
    virtual bool ReadFlag(unsigned char&);
    virtual void ReadU8(unsigned char&);
    virtual void ReadU16(unsigned __int16&);
    virtual void ReadShort(short&);
    virtual bool ReadInt(int&);
    virtual void ReadCount(unsigned&);
    virtual bool ReadU64(unsigned __int64&);
    virtual void ReadString(BSFixedString&);
};

class hkbCharacter;
class hkbVariableValueSet;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbNodeInternalStateInfo;
class hkbContext;

class hkbEventPayload : public hkReferencedObject {};

class hkbStringEventPayload : public hkbEventPayload
{
public:
    ~hkbStringEventPayload() override;
    const hkClass* getClassType() const override;
    hkStringPtr m_data;
};

class hkbEvent
{
public:
    unsigned int type;
    hkbEventPayload* payload;
    hkbEvent* next;
};

class hkbEventQueue
{
public:
    hkbEvent* data;
    int capacity;
    int head;
    int tail;
    int count;
    void enqueueAll(hkbEventQueue&);          // 0x141889cf0
    inline ~hkbEventQueue();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap*, unsigned __int64, void*);   // ScrapHeap::Allocate

class hkbBehaviorGraphData;

// src: PC_PDB_2019 0x141743060
class hkbBehaviorGraph
{
    friend class BShkbAnimationGraph;
    void updateActiveNodes(const hkbContext&, hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>*);
    void updateSyncOnActiveNodes(const hkbContext&);

public:
    unsigned char m_nodeAndRootGeneratorState[0xc8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    unsigned char m_templateAndIdMaps[0x40];
    hkbVariableValueSet* m_variableValueSet;
    unsigned char m_cloneAndPartitionState[0x90];
    hkInt16 m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

class hkbNode;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;

// src: PC_PDB_2019 0x14173eab0
class hkbContext
{
public:
    hkbContext(hkbCharacter*, hkbPhysicsInterface*, hkbAttachmentManager*);   // 0x141720530
    ~hkbContext();                                                            // 0x1417205b0

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*>* m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager* m_attachmentManager;
};

class hkbBehaviorGraphData
{
public:
    struct VariableInfo
    {
        hkUint16 m_role;
        hkUint16 m_flags;
        hkInt8 m_type;
    };
    enum { VARIABLE_TYPE_POINTER = 5 };

    unsigned char m_attributeInfo[0x20];
    hkArray<VariableInfo> m_variableInfos;
    unsigned char m_characterPropertyAndEventInfo[0x30];
    hkRefPtr<hkbVariableValueSet> m_variableInitialValues;
};

template <class K, class V, class T> class BSTHashMap;
struct BSTDefaultScatterTable { void* d; };
template <class A, class B> struct BSTTuple { A a; B b; };
template <class T> class BSScrapArray { public: void* d[4]; };

struct BSAnimationUpdateData
{
    BSAnimationUpdateData() : fDeltaTime(0.0f), p8(0), p10(0), s18(0), b1a(0), b1b(1), b1c(1), b1d(1) {}
    float fDeltaTime;
    void* p8;
    void* p10;
    unsigned short s18;
    unsigned char b1a;
    unsigned char b1b;
    unsigned char b1c;
    unsigned char b1d;
};

struct NoOpPreviousValueFunctor
{
    template <class Value>
    void operator()(const Value&) const {}
};

inline unsigned HashKey(const BSFixedString& s)
{
    unsigned uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(s.pData), 0);
    return uiCRC;
}

namespace BShkbUtils
{
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*);   // 0x1417043a0

    struct SavedStateMachineData
    {
        BSFixedString ActiveStateName;
        SubgraphIdentifier ActiveSubgraphIdentifier;
        int iActiveStateID;
        unsigned short usActiveTransitionInfoArrayIndex;
        unsigned short usNumActiveTransitions;
        unsigned short usIntervalTransitionInfoArrayIndex;
        unsigned short usNumIntervalTransitions;

        SavedStateMachineData()
            : iActiveStateID(-1)
            , usActiveTransitionInfoArrayIndex(0)
            , usNumActiveTransitions(0)
            , usIntervalTransitionInfoArrayIndex(0)
            , usNumIntervalTransitions(0)
        {}
    };

    struct ClipGeneratorSaveData
    {
        BSFixedString sAnimationFileName;
        float fClipLocalTime;

        ClipGeneratorSaveData() : fClipLocalTime(0.0f) {}
    };

    struct SavedActiveTransitionInfo
    {
        SubgraphIdentifier StateMachineTransitionHeldIdentifier;
        BSFixedString FromStateName;
        SubgraphIdentifier FromStateIdentifier;
        BSFixedString ToStateName;
        SubgraphIdentifier ToStateIdentifier;
        BSFixedString StateMachineTransitionHeldName;
        BSFixedString EventName;
        int iToStateID;
        float TimeInTransition;
        short sStateMachineTransitionHeldID;
        unsigned short usTransitionIndex;
        short sFromStateIndex;
        unsigned char bGlobalTransition;
        unsigned char bApplySelfTransition;

        SavedActiveTransitionInfo()
            : iToStateID(-1)
            , TimeInTransition(0.0f)
            , sStateMachineTransitionHeldID(-1)
            , usTransitionIndex(0xffff)
            , sFromStateIndex(-1)
            , bGlobalTransition(0)
            , bApplySelfTransition(0)
        {}
    };

    struct SavedIntervalTransitionInfo
    {
        BSFixedString ToStateName;
        BSFixedString EventName;
        unsigned char bWildcardTransition;
        unsigned char bInsideInitiateInterval;
        unsigned char bInsideTriggerInterval;
    };

    struct SavedLayerData
    {
        BSFixedString sName;
        float fWeight;
        unsigned char bFlag;

        SavedLayerData() : fWeight(0.0f), bFlag(0) {}
    };

    struct SavedLayerGeneratorData
    {
        unsigned int u1;
        unsigned int u2;
    };

    struct SavedManualSelectorGeneratorData
    {
        BSFixedString s0;
        short s1;
        short s2;
        short s3;

        SavedManualSelectorGeneratorData() : s1(-1), s2(0), s3(0) {}
    };

    struct SavedPoseMatchingGenData
    {
        int i1;
        int i2;
        float f0;
        float f1;
        unsigned __int16 u;
        unsigned char b;
    };

    struct SavedLookAtModifierBoneData
    {
        unsigned char pad[0xfc];
    };

    struct SavedLookAtModifierData;

    struct SavedHavokVectorData
    {
        float v[4];
    };

    struct SavedHavokQsTransformData
    {
        float v[12];
    };

    struct SavedTweenerModifierData
    {
        SavedHavokQsTransformData currentTransform;
        SavedHavokQsTransformData startTransform;
        float f0;
        float f1;
    };

    struct SavedSyncClipGenData
    {
        SavedHavokQsTransformData t0;
        SavedHavokQsTransformData t1;
        SavedHavokQsTransformData t2;
        float f0;
        unsigned char b0;
        unsigned char b1;
    };

    struct SavedDirectAtModifierData
    {
        unsigned char b0;
        float f1;
        float f2;
        unsigned char b3;
        float f4;
        SavedHavokQsTransformData t0;
        SavedHavokQsTransformData t1;
        SavedHavokVectorData v0;
        unsigned char b5;
    };

    struct DataToLoad
    {
        const void* rStateMachineData;
        const void* rClipData;
        const void* rSequenceData;
        const void* rEventDrivenModifierData;
        const void* rActiveTransitionDataA;
        const void* rIntervalTransitionDataA;
        const void* rTimerModifierData;
        const void* rLimbIKModifierData;
        const void* rLookAtModifierData;
        const void* rPassByTargetTriggerModifierData;
        const void* rTweenerModifierData;
        const void* rSyncClipGeneratorData;
        const void* rPoseMatchGeneratorData;
        const void* rDirectAtModifierData;
        const void* rLayerGeneratorData;
        const void* rLayerData;
        const void* rLimbCycleData;
        const void* rManualSelectorData;
    };

    void RestoreSaveInformation(hkbCharacter&, const DataToLoad&,
        const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>&, unsigned char);
}

class hkbVariableValueSet
{
public:
    void* vftable;
    void* pad08;
    int* pData;
    int iCount;
    __m128* pQuadValues;
};

struct BSTMapEntry
{
    BSStringPool::Entry* key;
    int value;
    BSTMapEntry* pNext;
};

struct BSTMapTable
{
    unsigned char pad00[0x0c];
    unsigned int bucketCount;
    unsigned char pad10[0x08];
    BSTMapEntry* pEnd;
    unsigned char pad20[0x08];
    BSTMapEntry* pEntries;

    bool GetAt(const BSFixedString& key, int& outVal) const
    {
        unsigned uiCRC = HashKey(key);
        BSTMapEntry* pFound = nullptr;
        if (pEntries)
        {
            BSTMapEntry* pEnt = pEntries + (uiCRC & (bucketCount - 1));
            if (pEnt && pEnt->pNext)
            {
                do
                {
                    if (pEnt->key == key.pData)
                    {
                        pFound = pEnt;
                        break;
                    }
                    pEnt = pEnt->pNext;
                } while (pEnt && pEnt != pEnd);
            }
        }
        bool bFound = (pFound != nullptr);
        if (bFound)
            outVal = pFound->value;
        return bFound;
    }
};

struct BShkbHkxDBProjectData
{
    unsigned char pad00[0x78];
    BSTMapTable variableMap;
    BSTMapTable eventMap;
};

struct ScrapTable
{
    unsigned int flags;
    unsigned int bucketCount;
    unsigned int count;
    unsigned int freeCount;
    void* end;
    void* heap;
    void* entries;
};

struct BSTSMEntry
{
    BSFixedString key;
    BShkbUtils::SavedStateMachineData value;
    BSTSMEntry* pNext;
    BSTSMEntry(const BSFixedString& k, const BShkbUtils::SavedStateMachineData& v, BSTSMEntry* n)
        : key(k), value(v), pNext(n) {}
};

struct BSTClipEntry
{
    BSFixedString key;
    BShkbUtils::ClipGeneratorSaveData value;
    void* pNext;

    BSTClipEntry(const BSFixedString& k, const BShkbUtils::ClipGeneratorSaveData& v, void* n)
        : key(k), value(v), pNext(n) {}
};

struct BSTPMEntry
{
    BSFixedString key;
    BShkbUtils::SavedPoseMatchingGenData value;
    BSTPMEntry* pNext;
};

extern void BSTScatterTableBase_ctor_BShkbAnimationGraph_10(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_9(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_11(ScrapTable*);
extern void BSTScatterTableBase_ctor_BShkbAnimationGraph_4(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_4(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_5(ScrapTable*);
extern void BSTScatterTableBase_ctor_BShkbAnimationGraph_3(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_3(ScrapTable*);
extern void BSTScatterTableBase_ctor_BShkbAnimationGraph_13(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_12(ScrapTable*);
extern void BSTScatterTableBase_ctor_BShkbAnimationGraph_11(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_10(ScrapTable*);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_11(ScrapTable*);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_5(ScrapTable*);
extern void BSTScatterTableBase_ctor_BShkbAnimationGraph_9(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_8(ScrapTable*);
extern void BSTDefaultScrapScatterTable_ctor_void_BShkbAnimationGraph(ScrapTable*);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_6(ScrapTable*);
extern void BSTScatterTableBase_ctor_BShkbAnimationGraph_2(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_2(ScrapTable*);
extern void BSTScatterTableBase_ctor_BShkbAnimationGraph_8(ScrapTable*, unsigned);
extern void BSTScatterTableBase_dtor_BShkbAnimationGraph_7(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_9(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_8(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_13(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_12(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_10(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_6(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_7(ScrapTable*);
extern void BSTScatterTableBase_Rehash_BShkbAnimationGraph_2(ScrapTable*);
extern void ReadNodeData_float(IAnimationStreamRead*, void*, unsigned);
extern void ReadNodeData_bool(IAnimationStreamRead*, void*, unsigned);
extern void ReadSavedLookAtModifierBoneData(IAnimationStreamRead*, void*);
extern void BSTArray_CopyTo_BShkbAnimationGraph(void*, void*);
extern bool BSTArray_SetSize_BShkbAnimationGraph(void*, unsigned);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_13(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7(void*, void*, unsigned, const BSFixedString*, void*);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_12(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_6(void*, void*, unsigned, const BSFixedString*, void*);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_10(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_6(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_GetAt_BShkbAnimationGraph_2(void*, void*, unsigned, const BSFixedString*, void*);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9(void*, void*, unsigned, const BSFixedString*, void*, NoOpPreviousValueFunctor*);
extern void BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedLookAtModifierData_bool(ScrapTable*, void (__cdecl*)(const BSFixedString&, const BShkbUtils::SavedLookAtModifierData&), bool);
extern void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLookAtModifierData(const BSFixedString&, const BShkbUtils::SavedLookAtModifierData&);
extern void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Add(void*, const void*);
extern void hkQueue_hkbEvent_enqueue(void*, const hkbEvent&);

extern "C" char BSTScatterTableKernel_deadbeef_325[8];
extern "C" char BSTScatterTableKernel_deadbeef_326[8];
extern "C" char BSTScatterTableKernel_deadbeef_327[8];
extern "C" char BSTScatterTableKernel_deadbeef_328[8];
extern "C" char BSTScatterTableKernel_deadbeef_329[8];
extern BSFixedString NoMoreVariablesNameSC;
extern __declspec(thread) int etMemContextS_2;

class LoadPhaseContext
{
public:
    LoadPhaseContext() : m_previousContext(etMemContextS_2)
    {
        etMemContextS_2 = 0x73;
    }

    ~LoadPhaseContext()
    {
        etMemContextS_2 = m_previousContext;
    }

private:
    int m_previousContext;
};

template <void (*Dtor)(ScrapTable*)>
struct TableHolderT
{
    void* head;
    ScrapTable t;
    inline ~TableHolderT() { Dtor(&t); }
    inline void* entries() const { return t.entries; }
};

struct LamHolder
{
    void* head;
    ScrapTable t;
    inline ~LamHolder() { BSTScatterTableBase_KillTable_void_BSFixedString_BShkbUtils_SavedLookAtModifierData_bool(&t, BSTScatterTableKernel_NoOpFunctor_BSFixedString_BShkbUtils_SavedLookAtModifierData, true); }
    inline void* entries() const { return t.entries; }
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> LoadArrayAllocator;

// Outcome of a first reserve: whether it succeeded, and where the storage begins.
struct ReserveResult
{
    bool bReserved;
    void* pItems;
};
inline ReserveResult ReserveItems(BSScrapArrayAllocator& alloc, BSTArrayBase& elements, unsigned uiCount, unsigned uiItemSize)
{
    ReserveResult result;
    result.bReserved = elements.InitialReserve(LoadArrayAllocator(&alloc), uiCount, uiItemSize);
    result.pItems = alloc.data;
    return result;
}
class StringRecordArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    StringRecordArray(unsigned uiSize, unsigned uiMinAlloc)
    {
        const unsigned uiAlloc = (uiMinAlloc > uiSize) ? uiMinAlloc : uiSize;
        size = 0;
        const ReserveResult reserved = ReserveItems(*this, *this, uiAlloc, sizeof(BShkbUtils::SavedActiveTransitionInfo));
        if (reserved.bReserved && uiSize)
        {
            BShkbUtils::SavedActiveTransitionInfo* p = static_cast<BShkbUtils::SavedActiveTransitionInfo*>(reserved.pItems);
            for (size_t n = uiSize; n; --n, ++p)
                new (p) BShkbUtils::SavedActiveTransitionInfo();
            size = uiSize;
        }
    }
    ~StringRecordArray();
    BShkbUtils::SavedActiveTransitionInfo& operator[](unsigned i)
    {
        return static_cast<BShkbUtils::SavedActiveTransitionInfo*>(data)[i];
    }
};

template <class Record>
struct LoadedRecords : public BSScrapArrayAllocator, public BSTArrayBase
{
    LoadedRecords() {}
    explicit LoadedRecords(unsigned uiReserve)
    {
        InitialReserve(LoadArrayAllocator(this), uiReserve, sizeof(Record));
    }
    LoadedRecords(unsigned uiSize, unsigned uiMinAlloc)
    {
        const unsigned uiAlloc = (uiMinAlloc > uiSize) ? uiMinAlloc : uiSize;
        size = 0;
        const ReserveResult reserved = ReserveItems(*this, *this, uiAlloc, sizeof(Record));
        if (reserved.bReserved && uiSize)
        {
            Record* p = static_cast<Record*>(reserved.pItems);
            for (size_t n = uiSize; n; --n, ++p)
                new (p) Record();
            size = uiSize;
        }
    }

    Record& operator[](unsigned i)
    {
        return static_cast<Record*>(data)[i];
    }

    unsigned Add(const Record& item)
    {
        unsigned idx = AddUninitialized(LoadArrayAllocator(this), capacity, sizeof(Record));
        if (idx != static_cast<unsigned>(-1))
        {
            Record* record = static_cast<Record*>(data) + idx;
            new (record) Record(item);
        }
        return idx;
    }

    ~LoadedRecords()
    {
        Record* records = static_cast<Record*>(data);
        if (records)
        {
            unsigned count = size;
            if (count)
            {
                size_t n = count;
                do
                {
                    records->~Record();
                    ++records;
                } while (--n);
            }
            Deallocate();
            size = 0;
        }
    }
};

namespace BShkbUtils
{
    struct SavedLookAtModifierData
    {
        unsigned char b0;
        unsigned char b1;
        unsigned char b2;
        float weight;
        unsigned char reuseTarget;
        LoadedRecords<SavedLookAtModifierBoneData> eyeBones;
        LoadedRecords<SavedLookAtModifierBoneData> bones;

        SavedLookAtModifierData() : b0(0), b1(0), b2(0), weight(0.0f), reuseTarget(0) {}
    };
}

struct BSTLAMEntry
{
    BSFixedString key;
    BShkbUtils::SavedLookAtModifierData value;
    BSTLAMEntry* pNext;
};

template <class Entry>
inline Entry* FindScrapEntry(const ScrapTable& t, const BSFixedString& key)
{
    unsigned uiCRC = HashKey(key);
    Entry* pFound = nullptr;
    Entry* pEnt = static_cast<Entry*>(t.entries);
    if (pEnt)
    {
        Entry* pWalk = pEnt + (uiCRC & (t.bucketCount - 1));
        if (pWalk && pWalk->pNext)
        {
            Entry* pStop = static_cast<Entry*>(t.end);
            do
            {
                if (pWalk->key.pData == key.pData)
                {
                    pFound = pWalk;
                    break;
                }
                pWalk = static_cast<Entry*>(pWalk->pNext);
            } while (pWalk && pWalk != pStop);
        }
    }
    return pFound;
}

template <unsigned InitCap, unsigned EntrySize, unsigned NextOff>
inline void materializeTable(ScrapTable& t, const void* sentinel)
{
    unsigned n = 1;
    unsigned bits = 0x1f;
    do
    {
        unsigned prev = bits;
        --bits;
        if (!prev)
            break;
        n *= 2;
    } while (n < InitCap);
    t.bucketCount = n;
    t.end = const_cast<void*>(sentinel);
    t.count = n;
    t.freeCount = n;
    ScrapHeap* heap = MemoryManager::Instance().GetThreadScrapHeap();
    t.heap = heap;
    void* p = ScrapHeap_Allocate_u_int64_u_int64(heap, static_cast<unsigned __int64>(t.bucketCount) * EntrySize, reinterpret_cast<void*>(16));
    t.entries = p;
    if (p && t.bucketCount)
    {
        char* q = static_cast<char*>(p) + NextOff;
        for (unsigned k = t.bucketCount; k; --k)
        {
            *reinterpret_cast<void**>(q) = nullptr;
            q += EntrySize;
        }
    }
}

inline void materializeEmptyTable(ScrapTable& t, const void* sentinel)
{
    t.bucketCount = 0;
    t.count = 0;
    t.end = const_cast<void*>(sentinel);
    t.freeCount = 0;
    ScrapHeap* heap = MemoryManager::Instance().GetThreadScrapHeap();
    t.entries = nullptr;
    t.heap = heap;
}

inline hkbEventQueue::~hkbEventQueue()
{
    int cap = capacity;
    if (cap)
    {
        hkbEvent* p = data;
        hkMemoryRouter::getInstance().heap().blockFree(p, cap * static_cast<int>(sizeof(hkbEvent)));
    }
}

struct hkbGeneratorOutputBlock
{
    unsigned char pad00[0x14];
    short transformOffset;
};

class hkbGeneratorOutput
{
public:
    hkbGeneratorOutputBlock* pTracks;
};

// src: PC_PDB_2019 0x141741fb0
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUint64 m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    unsigned char m_driversAndSetup[0x68];
    hkArray<hkReferencedObject*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkReferencedObject* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PC_PDB_2019 0x141d72770
class bhkWorld
{
public:
    unsigned char m_worldAndListeners[0x30];
    hkRefPtr<hkbPhysicsInterface> spBehaviorInterface;
};

class BShkbAnimationGraph
{
public:
    unsigned char base[0x1c8];
    hkbCharacter CharacterInstance;
    unsigned char m_boneAndControllerData[0x2e8 - 0x2a0];
    void* LoadedEventPayloadA;
    unsigned char m_unknown2f0[0x370 - 0x2f0];
    BShkbHkxDBProjectData* pProjectDBData;
    class hkbBehaviorGraph* sphkbBehaviorGraph;
    unsigned char m_unknown380[0x390 - 0x380];
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    unsigned char m_swapState[0x3b8 - 0x3a0];
    bhkWorld* pPhysicsWorld;
    unsigned char m_unknown3c0[0x3c3 - 0x3c0];
    bool bIsInLoad;

    const BSTMapTable* GetEventMap() const
    {
        return pProjectDBData ? &pProjectDBData->eventMap : nullptr;
    }

private:
    void ResetGeneratingInternals();
    void UpdateImpl(const BSAnimationUpdateData&);
    void GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >*);
    bool LoadImpl(IAnimationStreamRead& arReadFrom);
};

inline void ResetWorldFromModel(hkbGeneratorOutput* apOutput)
{
    hkbGeneratorOutputBlock* pBlock = apOutput->pTracks;
    hkQsTransform* pWorld = reinterpret_cast<hkQsTransform*>(reinterpret_cast<char*>(pBlock) + pBlock->transformOffset);
    pWorld->setIdentity();
}

// Inserts a state machine record into the table, or replaces the record already stored under the same name.
// Returns false when the table has no storage or no free entry, and the caller grows it and tries again.
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11(ScrapTable* pTable, void* pEntries, unsigned uiHash, const BSFixedString* pKey,
    const void* pValue, NoOpPreviousValueFunctor* pPreviousValue)
{
    BSTSMEntry* pFirst = static_cast<BSTSMEntry*>(pEntries);
    if (!pFirst)
        return false;
    const BShkbUtils::SavedStateMachineData& newValue = *static_cast<const BShkbUtils::SavedStateMachineData*>(pValue);
    BSTSMEntry* pEnd = static_cast<BSTSMEntry*>(pTable->end);
    BSTSMEntry* pBucket = pFirst + (uiHash & (pTable->bucketCount - 1));
    if (!pBucket->pNext)
    {
        new (pBucket) BSTSMEntry(*pKey, newValue, pEnd);
        --pTable->count;
        return true;
    }
    for (BSTSMEntry* pWalk = pBucket; pWalk != pEnd; pWalk = pWalk->pNext)
    {
        if (pWalk->key.pData == pKey->pData)
        {
            (*pPreviousValue)(pWalk->value);
            pWalk->value = newValue;
            return true;
        }
    }
    if (!pTable->count)
        return false;
    BSTSMEntry* pFree;
    do
    {
        pTable->freeCount = (pTable->freeCount - 1) & (pTable->bucketCount - 1);
        pFree = pFirst + pTable->freeCount;
    } while (pFree->pNext);
    --pTable->count;
    BSTSMEntry* pHome = pFirst + (HashKey(pBucket->key) & (pTable->bucketCount - 1));
    if (pHome == pBucket)
    {
        new (pFree) BSTSMEntry(*pKey, newValue, pBucket->pNext);
        pBucket->pNext = pFree;
        return true;
    }
    while (pHome->pNext != pBucket)
        pHome = pHome->pNext;
    memcpy_s(pFree, sizeof(BSTSMEntry), pBucket, sizeof(BSTSMEntry));
    pHome->pNext = pFree;
    new (pBucket) BSTSMEntry(*pKey, newValue, pEnd);
    return true;
}

// src: PC_PDB_2019 0x1416240f0
bool BShkbAnimationGraph::LoadImpl(IAnimationStreamRead& arReadFrom)
{
    using namespace BShkbUtils;

    LoadPhaseContext phaseContext;
    bIsInLoad = true;

    // 1. stateMachineInfo
    unsigned uinumStateInfos = 0;
    arReadFrom.ReadCount(uinumStateInfos);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_9> stateMachineInfo;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_10(&stateMachineInfo.t, uinumStateInfos);
    {
        BSFixedString readStateName;
        SavedStateMachineData loadedStateData;
        SavedStateMachineData testData;
        for (unsigned i = 0; i < uinumStateInfos; ++i)
        {
            arReadFrom.ReadString(readStateName);
            arReadFrom.ReadInt(loadedStateData.iActiveStateID);
            arReadFrom.ReadString(loadedStateData.ActiveStateName);
            arReadFrom.ReadHandle(loadedStateData.ActiveSubgraphIdentifier);
            arReadFrom.ReadShort(reinterpret_cast<short&>(loadedStateData.usActiveTransitionInfoArrayIndex));
            arReadFrom.ReadShort(reinterpret_cast<short&>(loadedStateData.usNumActiveTransitions));
            arReadFrom.ReadShort(reinterpret_cast<short&>(loadedStateData.usIntervalTransitionInfoArrayIndex));
            arReadFrom.ReadShort(reinterpret_cast<short&>(loadedStateData.usNumIntervalTransitions));
            BSTSMEntry* pFound = FindScrapEntry<BSTSMEntry>(stateMachineInfo.t, readStateName);
            if (pFound)
                testData = pFound->value;
            unsigned uiCRC = HashKey(readStateName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_11(&stateMachineInfo.t, stateMachineInfo.entries(), uiCRC, &readStateName, &loadedStateData, &noOp))
                BSTScatterTableBase_Rehash_BShkbAnimationGraph_11(&stateMachineInfo.t);
        }
    }

    // 2. clipDatas
    unsigned uinumClipInfos = 0;
    arReadFrom.ReadCount(uinumClipInfos);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_4> clipDatas;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_4(&clipDatas.t, uinumClipInfos);
    BSFixedString readClipName;
    ClipGeneratorSaveData tempClipData;
    ClipGeneratorSaveData testClipData;
    for (unsigned i = 0; i < uinumClipInfos; ++i)
    {
        arReadFrom.ReadString(readClipName);
        arReadFrom.ReadString(tempClipData.sAnimationFileName);
        arReadFrom.ReadFloat(tempClipData.fClipLocalTime);
        BSTClipEntry* pFound = FindScrapEntry<BSTClipEntry>(clipDatas.t, readClipName);
        if (pFound)
            testClipData = pFound->value;
        unsigned uiCRC = HashKey(readClipName);
        for (;;)
        {
            BSTClipEntry* pEnt = static_cast<BSTClipEntry*>(clipDatas.t.entries);
            if (pEnt)
            {
                unsigned uiMask = clipDatas.t.bucketCount - 1;
                BSTClipEntry* pBucket = pEnt + (uiCRC & uiMask);
                if (!pBucket->pNext)
                {
                    void* pEnd = clipDatas.t.end;
                    new (pBucket) BSTClipEntry(readClipName, tempClipData, pEnd);
                    --clipDatas.t.count;
                    break;
                }
                BSTClipEntry* pEnd = static_cast<BSTClipEntry*>(clipDatas.t.end);
                BSTClipEntry* pWalk = pBucket;
                bool bFound = false;
                do
                {
                    if (pWalk->key.pData == readClipName.pData)
                    {
                        bFound = true;
                        break;
                    }
                    pWalk = static_cast<BSTClipEntry*>(pWalk->pNext);
                } while (pWalk != pEnd);
                if (bFound)
                {
                    pWalk->value = tempClipData;
                    break;
                }
                BSTClipEntry* pFree = nullptr;
                if (clipDatas.t.count)
                {
                    do
                    {
                        clipDatas.t.freeCount = (clipDatas.t.freeCount - 1) & uiMask;
                        BSTClipEntry* pCand = pEnt + clipDatas.t.freeCount;
                        if (!pCand->pNext)
                            pFree = pCand;
                    } while (!pFree);
                    --clipDatas.t.count;
                    unsigned uiHomeCRC = HashKey(pBucket->key);
                    BSTClipEntry* pHome = pEnt + (uiHomeCRC & (clipDatas.t.bucketCount - 1));
                    if (pBucket == pHome)
                    {
                        void* pNext = pBucket->pNext;
                        new (pFree) BSTClipEntry(readClipName, tempClipData, pNext);
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        while (pHome->pNext != pBucket)
                            pHome = static_cast<BSTClipEntry*>(pHome->pNext);
                        memcpy_s(pFree, sizeof(BSTClipEntry), pBucket, sizeof(BSTClipEntry));
                        pHome->pNext = pFree;
                        void* pEnd2 = clipDatas.t.end;
                        new (pBucket) BSTClipEntry(readClipName, tempClipData, pEnd2);
                    }
                    break;
                }
            }
            BSTScatterTableBase_Rehash_BShkbAnimationGraph_5(&clipDatas.t);
        }
    }

    // 3. sequenceDatas + variable reset & reads
    unsigned uinumGSInfos = 0;
    arReadFrom.ReadCount(uinumGSInfos);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_3> sequenceDatas;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_3(&sequenceDatas.t, uinumGSInfos);
    ReadNodeData_float(&arReadFrom, &sequenceDatas, uinumGSInfos);
    {
        hkbBehaviorGraph* pGraph = sphkbBehaviorGraph;
        if (pGraph && pGraph->m_variableValueSet && pGraph->m_data)
        {
            hkbVariableValueSet* current = pGraph->m_variableValueSet;
            hkbBehaviorGraphData* graphData = pGraph->m_data;
            const hkbVariableValueSet* initial = pGraph->m_data->m_variableInitialValues;
            if (initial)
            {
                for (int i = 0; i < initial->iCount; ++i)
                {
                    const hkInt8 type = graphData->m_variableInfos[i].m_type;
                    if (type < static_cast<hkInt8>(hkbBehaviorGraphData::VARIABLE_TYPE_POINTER))
                        current->pData[i] = initial->pData[i];
                    else if (type > static_cast<hkInt8>(hkbBehaviorGraphData::VARIABLE_TYPE_POINTER))
                        current->pQuadValues[current->pData[i]] = initial->pQuadValues[initial->pData[i]];
                }
            }
        }
    }
    BSFixedString loadedVarName(NoMoreVariablesNameSC);
    unsigned char bisWordVar = 1;
    arReadFrom.ReadString(loadedVarName);
    while (loadedVarName.pData != NoMoreVariablesNameSC.pData)
    {
        arReadFrom.ReadFlag(bisWordVar);
        if (bisWordVar)
        {
            int ireadInfo = 0;
            arReadFrom.ReadInt(ireadInfo);
            int val = ireadInfo;
            hkbVariableValueSet* pVarSet = GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
            if (pVarSet)
            {
                int iVarIdx;
                if (pProjectDBData->variableMap.GetAt(loadedVarName, iVarIdx))
                {
                    if (iVarIdx >= 0 && iVarIdx < pVarSet->iCount)
                        pVarSet->pData[iVarIdx] = val;
                }
            }
        }
        else
        {
            __declspec(align(16)) SavedHavokVectorData vecRead;
            arReadFrom.ReadVector(&vecRead);
            hkbVariableValueSet* pVarSet = GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
            if (pVarSet)
            {
                int iVarIdx;
                if (pProjectDBData->variableMap.GetAt(loadedVarName, iVarIdx))
                    pVarSet->pQuadValues[pVarSet->pData[iVarIdx]] = _mm_load_ps(vecRead.v);
            }
        }
        arReadFrom.ReadString(loadedVarName);
    }

    // 4. eventDrivenModifierData + activeTransitionInfoA
    unsigned uinumEDMInfos = 0;
    arReadFrom.ReadCount(uinumEDMInfos);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_12> eventDrivenModifierData;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_13(&eventDrivenModifierData.t, uinumEDMInfos);
    ReadNodeData_bool(&arReadFrom, &eventDrivenModifierData, uinumEDMInfos);

    unsigned uinumActiveTransitionInfos = 0;
    arReadFrom.ReadCount(uinumActiveTransitionInfos);
    StringRecordArray activeTransitionInfoA(uinumActiveTransitionInfos, uinumActiveTransitionInfos);
    for (unsigned i = 0; i < uinumActiveTransitionInfos; ++i)
    {
        arReadFrom.ReadString(activeTransitionInfoA[i].StateMachineTransitionHeldName);
        arReadFrom.ReadHandle(activeTransitionInfoA[i].StateMachineTransitionHeldIdentifier);
        arReadFrom.ReadString(activeTransitionInfoA[i].FromStateName);
        arReadFrom.ReadHandle(activeTransitionInfoA[i].FromStateIdentifier);
        arReadFrom.ReadString(activeTransitionInfoA[i].ToStateName);
        arReadFrom.ReadHandle(activeTransitionInfoA[i].ToStateIdentifier);
        arReadFrom.ReadFloat(activeTransitionInfoA[i].TimeInTransition);
        arReadFrom.ReadInt(activeTransitionInfoA[i].iToStateID);
        arReadFrom.ReadU16(reinterpret_cast<unsigned __int16&>(activeTransitionInfoA[i].sStateMachineTransitionHeldID));
        arReadFrom.ReadU16(reinterpret_cast<unsigned __int16&>(activeTransitionInfoA[i].sFromStateIndex));
        arReadFrom.ReadShort(reinterpret_cast<short&>(activeTransitionInfoA[i].usTransitionIndex));
        arReadFrom.ReadString(activeTransitionInfoA[i].EventName);
        arReadFrom.ReadFlag(activeTransitionInfoA[i].bGlobalTransition);
        arReadFrom.ReadFlag(activeTransitionInfoA[i].bApplySelfTransition);
    }

    // 5. intervalTransitionInfoA + timerModifierData
    unsigned uinumIntervalTransitionInfos = 0;
    arReadFrom.ReadCount(uinumIntervalTransitionInfos);
    LoadedRecords<SavedIntervalTransitionInfo> intervalTransitionInfoA(uinumIntervalTransitionInfos, uinumIntervalTransitionInfos);
    for (unsigned i = 0; i < uinumIntervalTransitionInfos; ++i)
    {
        arReadFrom.ReadString(intervalTransitionInfoA[i].ToStateName);
        arReadFrom.ReadString(intervalTransitionInfoA[i].EventName);
        arReadFrom.ReadFlag(intervalTransitionInfoA[i].bWildcardTransition);
        arReadFrom.ReadFlag(intervalTransitionInfoA[i].bInsideInitiateInterval);
        arReadFrom.ReadFlag(intervalTransitionInfoA[i].bInsideTriggerInterval);
    }

    unsigned uinumTMInfos = 0;
    arReadFrom.ReadCount(uinumTMInfos);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_3> timerModifierData;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_3(&timerModifierData.t, uinumTMInfos);
    ReadNodeData_float(&arReadFrom, &timerModifierData, uinumTMInfos);

    // 6. five inline-materialized scrap tables
    LamHolder lookAtModifierData;
    materializeTable<8, 0x60, 0x58>(lookAtModifierData.t, BSTScatterTableKernel_deadbeef_327);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_3> limbIKModifierData;
    materializeTable<8, 0x18, 0x10>(limbIKModifierData.t, BSTScatterTableKernel_deadbeef_325);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_12> passByTargetTriggerModifierData;
    materializeEmptyTable(passByTargetTriggerModifierData.t, BSTScatterTableKernel_deadbeef_326);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_11> tweenerModifierData;
    materializeTable<8, 0x78, 0x70>(tweenerModifierData.t, BSTScatterTableKernel_deadbeef_328);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_5> directAtModifierData;
    materializeTable<8, 0x98, 0x90>(directAtModifierData.t, BSTScatterTableKernel_deadbeef_329);

    // 7. limbIKModifierData + lookAtModifierData
    unsigned uinumLIKMInfos = 0;
    arReadFrom.ReadCount(uinumLIKMInfos);
    ReadNodeData_float(&arReadFrom, &limbIKModifierData, uinumLIKMInfos);

    unsigned uinumLAMInfos = 0;
    arReadFrom.ReadCount(uinumLAMInfos);
    {
        BSFixedString readLAMName;
        for (unsigned i = 0; i < uinumLAMInfos; ++i)
        {
            arReadFrom.ReadString(readLAMName);
            SavedLookAtModifierData loadedLookAtModifierData;
            SavedLookAtModifierData testData;
            arReadFrom.ReadFlag(loadedLookAtModifierData.b0);
            arReadFrom.ReadFlag(loadedLookAtModifierData.b1);
            arReadFrom.ReadFlag(loadedLookAtModifierData.b2);
            arReadFrom.ReadFloat(loadedLookAtModifierData.weight);
            arReadFrom.ReadFlag(loadedLookAtModifierData.reuseTarget);
            unsigned uinumEyeBones = 0;
            unsigned uinumBones = 0;
            arReadFrom.ReadCount(uinumEyeBones);
            arReadFrom.ReadCount(uinumBones);
            BSTArray_SetSize_BShkbAnimationGraph(&loadedLookAtModifierData.eyeBones, uinumEyeBones);
            for (unsigned j = 0; j < uinumEyeBones; ++j)
                ReadSavedLookAtModifierBoneData(&arReadFrom, static_cast<SavedLookAtModifierBoneData*>(loadedLookAtModifierData.eyeBones.data) + j);
            BSTArray_SetSize_BShkbAnimationGraph(&loadedLookAtModifierData.bones, uinumBones);
            for (unsigned j = 0; j < uinumBones; ++j)
                ReadSavedLookAtModifierBoneData(&arReadFrom, static_cast<SavedLookAtModifierBoneData*>(loadedLookAtModifierData.bones.data) + j);
            BSTLAMEntry* pPrev = FindScrapEntry<BSTLAMEntry>(lookAtModifierData.t, readLAMName);
            if (pPrev)
            {
                testData.b0 = pPrev->value.b0;
                testData.b1 = pPrev->value.b1;
                testData.b2 = pPrev->value.b2;
                testData.weight = pPrev->value.weight;
                testData.reuseTarget = pPrev->value.reuseTarget;
                BSTArray_CopyTo_BShkbAnimationGraph(&pPrev->value.eyeBones, &testData.eyeBones);
                BSTArray_CopyTo_BShkbAnimationGraph(&pPrev->value.bones, &testData.bones);
            }
            unsigned uiCRC2 = HashKey(readLAMName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_8(&lookAtModifierData.t, lookAtModifierData.entries(), uiCRC2, &readLAMName, &loadedLookAtModifierData, &noOp))
                BSTScatterTableBase_Rehash_BShkbAnimationGraph_8(&lookAtModifierData.t);
        }
    }

    // 8. passByTargetTriggerModifierData + tweenerModifierData
    unsigned uinumPBTTMInfos = 0;
    arReadFrom.ReadCount(uinumPBTTMInfos);
    ReadNodeData_bool(&arReadFrom, &passByTargetTriggerModifierData, uinumPBTTMInfos);

    unsigned uinumTwMInfos = 0;
    arReadFrom.ReadCount(uinumTwMInfos);
    {
        SavedTweenerModifierData loadedTweenerModifierData;
        loadedTweenerModifierData.f0 = 0.0f;
        loadedTweenerModifierData.f1 = 0.0f;
        for (unsigned i = 0; i < uinumTwMInfos; ++i)
        {
            BSFixedString readTwMName;
            arReadFrom.ReadString(readTwMName);
            hkQsTransform currentTransform;
            if (arReadFrom.ReadByte() >= 0x2a)
                arReadFrom.ReadTransform(&currentTransform);
            else
                currentTransform.setIdentity();
            memcpy_s(&loadedTweenerModifierData.currentTransform, sizeof(SavedHavokQsTransformData), &currentTransform, sizeof(hkQsTransform));
            hkQsTransform startTransform;
            arReadFrom.ReadTransform(&startTransform);
            memcpy_s(&loadedTweenerModifierData.startTransform, sizeof(SavedHavokQsTransformData), &startTransform, sizeof(hkQsTransform));
            arReadFrom.ReadFloat(loadedTweenerModifierData.f0);
            arReadFrom.ReadFloat(loadedTweenerModifierData.f1);
            unsigned uiCRC1 = HashKey(readTwMName);
            SavedTweenerModifierData testData;
            BSTScatterTableKernel_GetAt_BShkbAnimationGraph_7(&tweenerModifierData.t, tweenerModifierData.entries(), uiCRC1, &readTwMName, &testData);
            unsigned uiCRC2 = HashKey(readTwMName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_13(&tweenerModifierData.t, tweenerModifierData.entries(), uiCRC2, &readTwMName, &loadedTweenerModifierData, &noOp))
                BSTScatterTableBase_Rehash_BShkbAnimationGraph_13(&tweenerModifierData.t);
        }
    }

    // 9. syncClipGeneratorData
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_10> syncClipGeneratorData;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_11(&syncClipGeneratorData.t, 2);
    unsigned uinumSyncClipInfos = 0;
    arReadFrom.ReadCount(uinumSyncClipInfos);
    {
        SavedSyncClipGenData loadedSyncClipGenData;
        loadedSyncClipGenData.f0 = 0.0f;
        loadedSyncClipGenData.b0 = 0;
        loadedSyncClipGenData.b1 = 0;
        for (unsigned i = 0; i < uinumSyncClipInfos; ++i)
        {
            BSFixedString readSyncClipGenName;
            arReadFrom.ReadString(readSyncClipGenName);
            hkQsTransform tempTransf;
            arReadFrom.ReadTransform(&tempTransf);
            memcpy_s(&loadedSyncClipGenData.t0, sizeof(SavedHavokQsTransformData), &tempTransf, sizeof(SavedHavokQsTransformData));
            arReadFrom.ReadTransform(&tempTransf);
            memcpy_s(&loadedSyncClipGenData.t1, sizeof(SavedHavokQsTransformData), &tempTransf, sizeof(SavedHavokQsTransformData));
            arReadFrom.ReadTransform(&tempTransf);
            memcpy_s(&loadedSyncClipGenData.t2, sizeof(SavedHavokQsTransformData), &tempTransf, sizeof(SavedHavokQsTransformData));
            arReadFrom.ReadFloat(loadedSyncClipGenData.f0);
            arReadFrom.ReadFlag(loadedSyncClipGenData.b0);
            arReadFrom.ReadFlag(loadedSyncClipGenData.b1);
            unsigned uiCRC1 = HashKey(readSyncClipGenName);
            SavedSyncClipGenData testData;
            BSTScatterTableKernel_GetAt_BShkbAnimationGraph_6(&syncClipGeneratorData.t, syncClipGeneratorData.entries(), uiCRC1, &readSyncClipGenName, &testData);
            unsigned uiCRC2 = HashKey(readSyncClipGenName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_12(&syncClipGeneratorData.t, syncClipGeneratorData.entries(), uiCRC2, &readSyncClipGenName, &loadedSyncClipGenData, &noOp))
                BSTScatterTableBase_Rehash_BShkbAnimationGraph_12(&syncClipGeneratorData.t);
        }
    }

    // 10. queued events
    unsigned uinumQueuedEvents = 0;
    arReadFrom.ReadCount(uinumQueuedEvents);
    hkbEventQueue tempQueue = { nullptr, 0, 0, 0, 0 };
    if (uinumQueuedEvents > 0)
    {
        BSFixedString eventName;
        BSFixedString eventPayload;
        for (unsigned i = 0; i < uinumQueuedEvents; ++i)
        {
            arReadFrom.ReadString(eventName);
            arReadFrom.ReadString(eventPayload);
            BShkbHkxDBProjectData* pDB = pProjectDBData;
            if (!pDB)
                continue;
            int loadedEventID;
            if (!pDB->eventMap.GetAt(eventName, loadedEventID))
                continue;
            hkbStringEventPayload* pPayload = nullptr;
            if (eventPayload.QLength())
            {
                pPayload = new hkbStringEventPayload;
                pPayload->m_data = eventPayload.QString();
                hkbEventPayload* pBase = pPayload;
                BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Add(&LoadedEventPayloadA, &pBase);
                if (pPayload)
                    pPayload->removeReference();
            }
            hkbEvent event;
            event.type = static_cast<unsigned>(loadedEventID);
            event.payload = pPayload;
            event.next = nullptr;
            hkQueue_hkbEvent_enqueue(&tempQueue, event);
        }
    }

    // 11. poseMatchingGeneratorData
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_8> poseMatchingGeneratorData;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_9(&poseMatchingGeneratorData.t, 2);
    unsigned uinumPoseMatchingGenerators = 0;
    arReadFrom.ReadCount(uinumPoseMatchingGenerators);
    {
        SavedPoseMatchingGenData poseMatchingGenData;
        poseMatchingGenData.i1 = -1;
        poseMatchingGenData.i2 = -1;
        poseMatchingGenData.f0 = 0.0f;
        poseMatchingGenData.f1 = 0.0f;
        poseMatchingGenData.u = 0;
        poseMatchingGenData.b = 0;
        for (unsigned i = 0; i < uinumPoseMatchingGenerators; ++i)
        {
            BSFixedString readPoseMatchingGenName;
            arReadFrom.ReadString(readPoseMatchingGenName);
            arReadFrom.ReadU16(poseMatchingGenData.u);
            arReadFrom.ReadInt(poseMatchingGenData.i2);
            arReadFrom.ReadInt(poseMatchingGenData.i1);
            arReadFrom.ReadFloat(poseMatchingGenData.f1);
            arReadFrom.ReadFlag(poseMatchingGenData.b);
            arReadFrom.ReadFloat(poseMatchingGenData.f0);
            SavedPoseMatchingGenData oldPM;
            BSTPMEntry* pFound = FindScrapEntry<BSTPMEntry>(poseMatchingGeneratorData.t, readPoseMatchingGenName);
            if (pFound)
                oldPM = pFound->value;
            unsigned uiCRC = HashKey(readPoseMatchingGenName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_10(&poseMatchingGeneratorData.t, poseMatchingGeneratorData.entries(), uiCRC, &readPoseMatchingGenName, &poseMatchingGenData, &noOp))
                BSTScatterTableBase_Rehash_BShkbAnimationGraph_10(&poseMatchingGeneratorData.t);
        }
    }

    // 12. directAtModifierData
    unsigned uinumDAMInfos = 0;
    arReadFrom.ReadCount(uinumDAMInfos);
    {
        SavedDirectAtModifierData loadedDirectAtModifierData;
        for (unsigned i = 0; i < uinumDAMInfos; ++i)
        {
            BSFixedString readDAMName;
            arReadFrom.ReadString(readDAMName);
            loadedDirectAtModifierData.b0 = 0;
            loadedDirectAtModifierData.f1 = 0.0f;
            loadedDirectAtModifierData.f2 = 0.0f;
            loadedDirectAtModifierData.b3 = 0;
            loadedDirectAtModifierData.f4 = 0.0f;
            loadedDirectAtModifierData.b5 = 0;
            arReadFrom.ReadFlag(loadedDirectAtModifierData.b0);
            arReadFrom.ReadFloat(loadedDirectAtModifierData.f1);
            arReadFrom.ReadFloat(loadedDirectAtModifierData.f2);
            arReadFrom.ReadFlag(loadedDirectAtModifierData.b3);
            arReadFrom.ReadFloat(loadedDirectAtModifierData.f4);
            hkQsTransform tempTransf0;
            arReadFrom.ReadTransform(&tempTransf0);
            memcpy_s(&loadedDirectAtModifierData.t0, sizeof(SavedHavokQsTransformData), &tempTransf0, sizeof(SavedHavokQsTransformData));
            hkQsTransform tempTransf1;
            arReadFrom.ReadTransform(&tempTransf1);
            memcpy_s(&loadedDirectAtModifierData.t1, sizeof(SavedHavokQsTransformData), &tempTransf1, sizeof(SavedHavokQsTransformData));
            hkVector4 vecRead;
            arReadFrom.ReadVector(&vecRead);
            memcpy_s(&loadedDirectAtModifierData.v0, sizeof(SavedHavokVectorData), &vecRead, sizeof(SavedHavokVectorData));
            if (arReadFrom.ReadByte() >= 0x2b)
                arReadFrom.ReadFlag(loadedDirectAtModifierData.b5);
            unsigned uiCRC1 = HashKey(readDAMName);
            SavedDirectAtModifierData oldDAM;
            BSTScatterTableKernel_GetAt_BShkbAnimationGraph_2(&directAtModifierData.t, directAtModifierData.entries(), uiCRC1, &readDAMName, &oldDAM);
            unsigned uiCRC2 = HashKey(readDAMName);
            NoOpPreviousValueFunctor noOp;
            while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_6(&directAtModifierData.t, directAtModifierData.entries(), uiCRC2, &readDAMName, &loadedDirectAtModifierData, &noOp))
                BSTScatterTableBase_Rehash_BShkbAnimationGraph_6(&directAtModifierData.t);
        }
    }

    // 13. layerGeneratorData
    unsigned numLayerGeneratorInfos = 0;
    if (arReadFrom.ReadByte() >= 0x27)
        arReadFrom.ReadCount(numLayerGeneratorInfos);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_6> layerGeneratorData;
    BSTDefaultScrapScatterTable_ctor_void_BShkbAnimationGraph(&layerGeneratorData.t);
    for (unsigned i = 0; i < numLayerGeneratorInfos; ++i)
    {
        BSFixedString layerGeneratorName;
        arReadFrom.ReadString(layerGeneratorName);
        SavedLayerGeneratorData layerGenInfo;
        layerGenInfo.u1 = 0;
        layerGenInfo.u2 = 0;
        arReadFrom.ReadCount(layerGenInfo.u1);
        arReadFrom.ReadCount(layerGenInfo.u2);
        unsigned uiCRC = HashKey(layerGeneratorName);
        NoOpPreviousValueFunctor noOp;
        while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_7(&layerGeneratorData.t, layerGeneratorData.entries(), uiCRC, &layerGeneratorName, &layerGenInfo, &noOp))
            BSTScatterTableBase_Rehash_BShkbAnimationGraph_7(&layerGeneratorData.t);
    }

    // 14. layerDataA
    unsigned numLayerInfos = 0;
    if (arReadFrom.ReadByte() >= 0x27)
        arReadFrom.ReadCount(numLayerInfos);
    LoadedRecords<SavedLayerData> layerDataA(numLayerInfos);
    for (unsigned i = 0; i < numLayerInfos; ++i)
    {
        SavedLayerData layerInfo;
        arReadFrom.ReadString(layerInfo.sName);
        arReadFrom.ReadFloat(layerInfo.fWeight);
        arReadFrom.ReadU8(layerInfo.bFlag);
        layerDataA.Add(layerInfo);
    }

    // 15. limbCycleDataA
    unsigned numLimbCycleModifiers = 0;
    arReadFrom.ReadCount(numLimbCycleModifiers);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_2> limbCycleDataA;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_2(&limbCycleDataA.t, numLimbCycleModifiers);
    for (unsigned i = 0; i < numLimbCycleModifiers; ++i)
    {
        BSFixedString limbCycleModifierName;
        arReadFrom.ReadString(limbCycleModifierName);
        unsigned __int16 itemp = 0;
        arReadFrom.ReadU16(itemp);
        unsigned uiCRC = HashKey(limbCycleModifierName);
        NoOpPreviousValueFunctor noOp;
        while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(&limbCycleDataA.t, limbCycleDataA.entries(), uiCRC, &limbCycleModifierName, &itemp, &noOp))
            BSTScatterTableBase_Rehash_BShkbAnimationGraph_2(&limbCycleDataA.t);
    }

    // 16. manualSelectorGeneratorDataA
    unsigned numManualSelectorGenerators = 0;
    arReadFrom.ReadCount(numManualSelectorGenerators);
    TableHolderT<BSTScatterTableBase_dtor_BShkbAnimationGraph_7> manualSelectorGeneratorDataA;
    BSTScatterTableBase_ctor_BShkbAnimationGraph_8(&manualSelectorGeneratorDataA.t, numManualSelectorGenerators);
    for (unsigned i = 0; i < numManualSelectorGenerators; ++i)
    {
        BSFixedString manualSelectorGeneratorName;
        arReadFrom.ReadString(manualSelectorGeneratorName);
        SavedManualSelectorGeneratorData data;
        arReadFrom.ReadShort(data.s2);
        arReadFrom.ReadShort(data.s3);
        arReadFrom.ReadString(data.s0);
        arReadFrom.ReadU16(reinterpret_cast<unsigned __int16&>(data.s1));
        unsigned uiCRC = HashKey(manualSelectorGeneratorName);
        NoOpPreviousValueFunctor noOp;
        while (!BSTScatterTableKernel_SetAt_BShkbAnimationGraph_9(&manualSelectorGeneratorDataA.t, manualSelectorGeneratorDataA.entries(), uiCRC, &manualSelectorGeneratorName, &data, &noOp))
            BSTScatterTableBase_Rehash_BShkbAnimationGraph_9(&manualSelectorGeneratorDataA.t);
    }

    // 17. DataToLoad assembly + RestoreSaveInformation + Update/Generate
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive && GetEventMap())
    {
        DataToLoad loadData;
        loadData.rStateMachineData = &stateMachineInfo;
        loadData.rClipData = &clipDatas;
        loadData.rSequenceData = &sequenceDatas;
        loadData.rEventDrivenModifierData = &eventDrivenModifierData;
        loadData.rActiveTransitionDataA = &activeTransitionInfoA;
        loadData.rIntervalTransitionDataA = &intervalTransitionInfoA;
        loadData.rTimerModifierData = &timerModifierData;
        loadData.rLimbIKModifierData = &limbIKModifierData;
        loadData.rLookAtModifierData = &lookAtModifierData;
        loadData.rPassByTargetTriggerModifierData = &passByTargetTriggerModifierData;
        loadData.rTweenerModifierData = &tweenerModifierData;
        loadData.rSyncClipGeneratorData = &syncClipGeneratorData;
        loadData.rPoseMatchGeneratorData = &poseMatchingGeneratorData;
        loadData.rDirectAtModifierData = &directAtModifierData;
        loadData.rLayerGeneratorData = &layerGeneratorData;
        loadData.rLayerData = &layerDataA;
        loadData.rLimbCycleData = &limbCycleDataA;
        loadData.rManualSelectorData = &manualSelectorGeneratorDataA;
        unsigned char bLastChar = arReadFrom.ReadByte();
        BShkbUtils::RestoreSaveInformation(CharacterInstance, loadData,
            *reinterpret_cast<const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>*>(GetEventMap()), bLastChar);
        hkbPhysicsInterface* physics = pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface.val() : nullptr;
        hkbContext context(&CharacterInstance, physics, nullptr);
        hkbBehaviorGraph* pGraph = sphkbBehaviorGraph;
        if (pGraph->m_updateActiveNodes)
        {
            pGraph->updateActiveNodes(context, 0);
            pGraph->updateSyncOnActiveNodes(context);
        }
        BSAnimationUpdateData updateData;
        updateData.b1a = 1;
        UpdateImpl(updateData);
        if (hkbEventQueue* pEventQueue = CharacterInstance.m_eventQueue)
        {
            pEventQueue->head = 0;
            pEventQueue->tail = 0;
            pEventQueue->count = 0;
        }
        GenerateImpl(0);
    }
    else
    {
        if (hkbEventQueue* pEventQueue = CharacterInstance.m_eventQueue)
        {
            pEventQueue->head = 0;
            pEventQueue->tail = 0;
            pEventQueue->count = 0;
        }
    }

    // 18. Output resets + teardown
    if (pOutput)
        ResetWorldFromModel(pOutput);
    if (pLastOutput)
        ResetWorldFromModel(pLastOutput);
    if (!uinumTwMInfos && CharacterInstance.m_generatorOutput)
        ResetWorldFromModel(CharacterInstance.m_generatorOutput);

    bIsInLoad = false;
    ResetGeneratingInternals();
    if (CharacterInstance.m_eventQueue && tempQueue.count)
        CharacterInstance.m_eventQueue->enqueueAll(tempQueue);

    return true;
}
}   // namespace ns_BShkbAnimationGraph_LoadImpl
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
