// Functions of bsanimation/BShkbSaveLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14172faa0
namespace ns_ValidateTransitionIndex {
namespace BSStringPool { struct Entry; }
class BSFixedString
{
public:
    BSStringPool::Entry* pData;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const Key& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue,
                            const typename Traits::key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        const typename Traits::entry_type* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table<Key, Value> >, public Table<Key, Value>
{
public:
    bool GetAt(const Key& aKey, Value& arValue) const { return this->GetAtImpl(aKey, arValue); }
};

class hkbStateMachine
{
public:
    struct TimeInterval
    {
        unsigned int uiUnknown00, uiUnknown04, uiUnknown08, uiUnknown0C;
    };

    class TransitionInfo
    {
    public:
        TimeInterval unknown00, unknown10;
        void* pUnknown20;
        void* pUnknown28;
        int iEventID, iToStateID;
        unsigned int uiUnknown38, uiUnknown3C, uiUnknown40;
    };
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        void* pUnknown00;
        hkbBehaviorGraph* pBehavior;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        int iUnknown28, iUnknown2C;
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> machineInfoA;
        hkArray<int> unknown20;
        hkPointerMap<hkbStateMachine*, int> machineIndexMap;
    };

    const GlobalTransitionData* getGlobalTransitionData() const;
};

class BSBehaviorGraphSwapSingleton
{
public:
    int GetInternalEventID(const hkbBehaviorGraph&, hkbBehaviorGraph&, int);
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_100;  // pinstanceS

namespace
{
// src: PC_PDB_2019 0x14172faa0
void ValidateTransitionIndex(const hkbBehaviorGraph& arRootBehaviorC,
    hkbStateMachine& arStateMachineTemplate,
    const hkArray<hkbStateMachine::TransitionInfo>& arTransitionInfoAC,
    const BSFixedString& arEventNameC, int aToStateID,
    const BSTHashMap<BSFixedString, int>& arEventToID, short& arTransitionIndex)
{
    const hkbBehaviorGraph::GlobalTransitionData* transitionData = arRootBehaviorC.getGlobalTransitionData();
    if (!transitionData)
        return;
    hkRefPtr<const hkbBehaviorGraph::GlobalTransitionData> data = transitionData;
    int eventID;
    if (!arEventToID.GetAt(arEventNameC, eventID))
        return;

    int index = data->machineIndexMap.getWithDefault(&arStateMachineTemplate, -1);
    if (index >= 0 && index < data->machineInfoA.getSize())
    {
        hkbBehaviorGraph* behavior = data->machineInfoA[index].pBehavior;
        if (behavior)
            eventID = BSTSingletonSDMBase_pinstanceS_100->GetInternalEventID(arRootBehaviorC, *behavior, eventID);
    }

    if (eventID == -1 || (arTransitionIndex >= 0 && arTransitionIndex < arTransitionInfoAC.getSize()
        && arTransitionInfoAC[arTransitionIndex].iEventID == eventID))
        return;

    bool found = false;
    for (unsigned short i = 0; i < arTransitionInfoAC.getSize() && !found; ++i)
    {
        if (arTransitionInfoAC[i].iEventID == eventID)
        {
            arTransitionIndex = i;
            found = aToStateID == arTransitionInfoAC[i].iToStateID;
        }
    }
}
}
}   // namespace ns_ValidateTransitionIndex

// @f4 0x141730000
namespace ns_ApplyLoadedPoseMatchingGeneratorData {
// src: PC_PDB_2019 0x141730000 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no member names are gaps
// named by their offset)

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbNodeInternalStateInfo;
class hkbNodeInfo;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;
class ScrapHeap;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60, 0x141b41ed0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (struct template BSTScatterTableScrapAllocator: the static member, the member and the methods)
template <class TEntry>
struct BSTScatterTableScrapAllocator
{
    BSTScatterTableScrapAllocator();
    ~BSTScatterTableScrapAllocator();

    TEntry* Allocate(unsigned int auiCount) const;
    void Deallocate(TEntry* apEntry) const;

    static const bool bAllocatorFreeMemoryOnClearC;

    ScrapHeap* pThreadScrapHeap;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScrapScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableScrapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: base)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
};

namespace BShkbUtils
{
    // src: PDB 1.10.155 (struct, the constructors and parameter names, members at their offsets, the size, 0x14)
    struct SavedPoseMatchingGenData
    {
        SavedPoseMatchingGenData(int aiCurrentMatch, int aiBestMatch, float afTimeSinceBetterMatch, float afError, short asMode, bool abResetCurrentMatchLocalTime);
        SavedPoseMatchingGenData() : iCurrentMatch(-1), iBestMatch(-1), fTimeSinceBetterMatch(0), fError(0), sMode(0), bResetCurrentMatchLocalTime(false) {}

        int iCurrentMatch;
        int iBestMatch;
        float fTimeSinceBetterMatch;
        float fError;
        short sMode;
        bool bResetCurrentMatchLocalTime;
    };
}

// src: PDB 1.10.155 (enumeration hkbNodeType; the values the code uses)
enum hkbNodeType
{
    HKB_NODE_TYPE_BLENDER_GENERATOR = 3,
    HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR = 5,
    HKB_NODE_TYPE_LAYER_GENERATOR = 10,
    HKB_NODE_TYPE_BS_GAMEBRYO_SEQUENCE_GENERATOR = 15
};

// src: PDB 1.10.155 (class, base and virtual slots 4 to 6; the size, 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

    unsigned char unknown010[0x20];
};

// src: PDB 1.10.155 (class, base, members, virtual slots 7 to 22 and the nested ChildrenInfo; the size, 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState
    {
        CLONE_STATE_DEFAULT = 0,
        CLONE_STATE_TEMPLATE = 1,
        CLONE_STATE_CLONE = 2
    };

    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void handleEvent(const hkbContext& context, const hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    virtual void precompute(const hkbContext& context);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const;
    virtual void setInternalState(const hkReferencedObject& internalState);
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState, hkPointerMap<short, hkbNodeInternalStateInfo const*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;

    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    unsigned char unknown044[4];
    hkbNodeInfo* m_nodeInfo;
};

// src: PDB 1.10.155 (class, base, virtual slots 23 to 29; the size, 0x88)
class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext&, const hkbGeneratorOutput**, hkbGeneratorOutput&, float) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& context);
    virtual void setLocalTime(const hkbContext& context, float seconds);
    virtual void startEcho(float echoDuration);
    virtual void preUpdate(const hkbContext& context, float timestep);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& activeChildren, const hkbContext& context);

    unsigned char unknown050[0x38];
};

// src: PDB 1.10.155 (class, base; the size, 0xe0)
class hkbBlenderGenerator : public hkbGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;

    unsigned char unknown088[0x58];
};

// src: PDB 1.10.155 (class, base, members, the nested Mode enumeration and the size, 0x130)
class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
public:
    enum Mode
    {
        MODE_MATCH = 0,
        MODE_PLAY = 1
    };

    hkQuaternionf m_worldFromModelRotation;
    float m_blendSpeed;
    float m_minSpeedToSwitch;
    float m_minSwitchTimeNoError;
    float m_minSwitchTimeFullError;
    int m_startPlayingEventId;
    int m_startMatchingEventId;
    short m_rootBoneIndex;
    short m_otherBoneIndex;
    short m_anotherBoneIndex;
    short m_pelvisIndex;
    hkEnum<Mode, signed char> m_mode;
    int m_currentMatch;
    int m_bestMatch;
    float m_timeSinceBetterMatch;
    float m_error;
    hkBool m_resetCurrentMatchLocalTime;
    unsigned char unknown125[3];
    void* m_poseMatchingUtility;
};

// src: PDB 1.10.155 (class, base, the default constructor and members; the size, 0x28)
class hkbPoseMatchingGeneratorInternalState : public hkReferencedObject
{
public:
    hkbPoseMatchingGeneratorInternalState() {}

    int m_currentMatch;
    int m_bestMatch;
    float m_timeSinceBetterMatch;
    float m_error;
    hkBool m_resetCurrentMatchLocalTime;
};

namespace
{
    void ApplyLoadedPoseMatchingGeneratorData(const BSFixedString& arPrependedGeneratorName,
                                              const BSTScrapHashMap<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>& arPoseMatchData,
                                              hkbPoseMatchingGenerator& arPoseMatchingToLoad)
    {
        BShkbUtils::SavedPoseMatchingGenData saveData;
        if (arPoseMatchData.GetAt(arPrependedGeneratorName, saveData))
        {
            arPoseMatchingToLoad.m_mode = static_cast<hkbPoseMatchingGenerator::Mode>(saveData.sMode);
            hkbPoseMatchingGeneratorInternalState internalState;
            internalState.m_bestMatch = saveData.iBestMatch;
            internalState.m_currentMatch = saveData.iCurrentMatch;
            internalState.m_timeSinceBetterMatch = saveData.fTimeSinceBetterMatch;
            internalState.m_error = saveData.fError;
            internalState.m_resetCurrentMatchLocalTime = saveData.bResetCurrentMatchLocalTime;
            arPoseMatchingToLoad.setInternalState(internalState);
        }
    }
}
}   // namespace ns_ApplyLoadedPoseMatchingGeneratorData

// @f4 0x141733510
namespace ns_SaveDataRestoreFunctor_operator_call_BShkbSaveLoadUtils_2 {
namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    explicit BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class hkbBehaviorGraph;
class hkbCharacter;

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkaDefaultAnimationControl {
public:
    char pad00[0x10];
    float m_localTime;
};

class hkbClipGenerator {
public:
    virtual ~hkbClipGenerator();
    virtual void NodeSlot1();
    virtual void NodeSlot2();
    virtual void NodeSlot3();
    virtual void NodeSlot4();
    virtual void NodeSlot5();
    virtual void NodeSlot6();
    virtual void activate(const hkbContext& context);

    float getDurationLocalTime() const;

    char pad08[0x28];
    unsigned __int64 m_runtimeFlags;
    hkStringPtr m_name;
    char pad40[0x50];
    hkStringPtr m_animationName;
    char pad98[0x0c];
    float m_cropStartAmountLocalTime;
    char padA8[0x16];
    signed char m_mode;
    char padBF[0x11];
    hkaDefaultAnimationControl* m_animationControl;
    char padD8[0x68];
    float m_localTime;
    char pad144[0x0c];
    bool m_atEnd;
    bool m_ignoreStartTime;

    void RestorePlaybackTime(float time);

private:
    void computeBeginAndEndLocalTime(float time, float& begin, float& end,
                                    float& localTime, int& loops, bool& atEnd) const;
};

void hkbClipGenerator_setLocalLocalTime(hkbClipGenerator* clip, float time);

__forceinline void hkbClipGenerator::RestorePlaybackTime(float time)
{
    hkbClipGenerator_setLocalLocalTime(this, time);
    if (m_animationControl) {
        m_animationControl->m_localTime = m_localTime;
        m_atEnd = false;
        m_ignoreStartTime = true;
        float localTime = 0.0f;
        int loops = 0;
        bool atEnd = false;
        computeBeginAndEndLocalTime(0.0f, localTime, localTime, localTime, loops, atEnd);
        m_atEnd = atEnd;
    }
}

extern "C" const char string_2[];

template <unsigned int N>
class BSStaticStringT {
public:
    BSStaticStringT() { state.pData = 0; state.uiLength = 0; }

    const char* c_str() const { return state.pData ? state.pData : string_2; }

private:
    char buffer[N];
    struct {
        const char* pData;
        unsigned int uiLength;
    } state;
};

namespace BShkbUtils {
    struct RecursionParameters;
    void CreateBehaviorPrependedName(const hkbBehaviorGraph* behavior, const hkStringPtr& name,
                                     BSStaticStringT<260>& result);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

class ClipActivationListener {
public:
    virtual ~ClipActivationListener();
    virtual void ListenerSlot1();
    virtual void ListenerSlot2();
    virtual void ListenerSlot3();
    virtual hkBool activateClip(const hkbContext& context, hkbClipGenerator& clip);
};

extern "C" ClipActivationListener* IAnimationClipLoaderSingleton_pInstance;

struct ClipSaveDataStorage {
    BSFixedString animationName;
    union {
        unsigned int initialTime;
        float localTime;
    };

    ClipSaveDataStorage() : initialTime(0) {}
};

// Q14: The lookup assigns the playback time before the restore code reads it.
struct ClipSaveData : ClipSaveDataStorage {
    ClipSaveData& operator=(const ClipSaveData& other)
    {
        animationName = other.animationName;
        localTime = other.localTime;
        return *this;
    }
};

class ClipSaveMap {
public:
    struct Entry {
        BSFixedString key;
        ClipSaveData value;
        const Entry* next;
    };

    __forceinline bool GetAt(const BSFixedString& key, ClipSaveData& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.pData), 0);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[static_cast<size_t>(capacity - 1) & crc];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists) {
            value = found->value;
        }
        return exists;
    }

private:
    char pad00[0x0c];
    unsigned int capacity;
    char pad10[8];
    const Entry* sentinel;
    char pad20[8];
    Entry* entries;
};

struct BehaviorSaveData {
    char pad00[8];
    const ClipSaveMap* clips;
};

struct SaveDataRestoreFunctor {
    virtual bool operator()(const hkbContext& context, float, hkbClipGenerator& clip,
                            BShkbUtils::RecursionParameters& parameters);

    const BehaviorSaveData* saveData;
};

// src: PC_PDB_2019 0x141733510
bool SaveDataRestoreFunctor::operator()(const hkbContext& context, float, hkbClipGenerator& clip,
                                        BShkbUtils::RecursionParameters&)
{
    BSStaticStringT<260> behaviorClipName;
    BShkbUtils::CreateBehaviorPrependedName(context.m_behavior, clip.m_name, behaviorClipName);
    BSFixedString key(behaviorClipName.c_str());
    ClipSaveData clipSaveData;

    if (saveData->clips->GetAt(key, clipSaveData)) {
        float localTime = clipSaveData.localTime;
        if (clip.m_runtimeFlags & 8) {
            clip.m_animationName = clipSaveData.animationName.QString();
            if (IAnimationClipLoaderSingleton_pInstance && !IAnimationClipLoaderSingleton_pInstance->activateClip(context, clip)) {
                clip.m_runtimeFlags |= 0x10;
            } else {
                clip.activate(context);
            }
        }

        const float duration = clip.getDurationLocalTime();
        const float cropStart = clip.m_cropStartAmountLocalTime;
        if (localTime - cropStart > duration) {
            localTime = cropStart;
        }
        if (clip.m_mode != 2) {
            clip.RestorePlaybackTime(localTime);
        }
    }
    return true;
}
}   // namespace ns_SaveDataRestoreFunctor_operator_call_BShkbSaveLoadUtils_2

// @f4 0x141733850
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_float {
// src: PC_PDB_2019 0x141733850
// BSTObjectArena<BSTTuple<BSFixedString, float>>::Add: reserves a slot, copy-constructs the element into it and
// returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>::Add(
    const BSTTuple<BSFixedString, float>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, float>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_float

// @f4 0x1417338a0
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData {
// src: PC_PDB_2019 0x1417338a0
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString name;
    unsigned int value;
};
struct SavedPoseMatchingGenData
{
    unsigned int data[5];
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData

// @f4 0x141733940
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData {
// src: PC_PDB_2019 0x141733940
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct SavedLookAtModifierBoneData;
}

class BSScrapArrayAllocator
{
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray(const BSTArray& arArray);

    void* data[4];
};

namespace BShkbUtils
{
struct SavedLookAtModifierData
{
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
    unsigned int uiValue;
    bool bFlag3;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> BonesA;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> BonesB;
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData

// @f4 0x1417339c0
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData {
// src: PC_PDB_2019 0x1417339c0
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>>::Add: reserves a slot,
// copy-constructs the element into it and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString name;
    unsigned int value;
};
struct SavedPoseMatchingGenData
{
    unsigned int data[5];
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(const T& arElem);

private:
    void* Reserve();

    uint8_t unk00[0x38];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>& arElem)
{
    void* pSlot = Reserve();
    new (pSlot) BSTTuple<BSFixedString, BShkbUtils::SavedPoseMatchingGenData>(arElem);
    return uiSize - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData

// @f4 0x141733ab0
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_bool {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    const char* pString;
};

template <class K, class V>
struct BSTTuple
{
    K First;
    V Second;
};

struct BSTObjectArenaScrapAlloc
{
public:
    void* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    unsigned int Add(const T& arElem);

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

private:
    void* Reserve();
};

// src: PC_PDB_2019 0x141733ab0
template <>
unsigned int BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>::Add(const BSTTuple<BSFixedString, bool>& arElem)
{
    typedef BSTTuple<BSFixedString, bool> T;
    new (Reserve()) T(arElem);
    return Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_bool
