// Functions of Havok/physics/physics/dynamics/world/events/hknpEventDispatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x141773500
namespace ns_hknpEventDispatcher_getSignal_hknpEventType_Enum {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hknpWorld;
struct hknpSolverData;
class hknpSimulationThreadContext;
struct hkContainerHeapAllocator;
class hkSlot;
struct hknpEventHandlerInput;
struct hknpEvent;

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    void operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    bool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }

    STORAGE m_storage;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyId
{
    explicit hknpBodyId(hkUint32 value) : m_serialAndIndex(value) {}

    hkUint32 m_serialAndIndex;
};

struct hknpEventType
{
    enum Enum
    {
        NUM_TYPES = 0
    };
};

template<typename P1, typename P2>
struct hkSignal2
{
    hkSlot* m_slots;
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

class hkSecondaryCommandDispatcher
{
public:
    virtual ~hkSecondaryCommandDispatcher();

    uint32_t m_memSizeAndRefCount;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    enum { INVALID_ENTRY = 0xffff };

    struct Entry
    {
        hkUint16                               m_nextEntry;
        hkEnum<hknpEventType::Enum, hkUint16>  m_eventType;
        hknpEventSignal                        m_signal;
    };

    hknpEventSignal& getSignal(hknpEventType::Enum eventType);

protected:
    Entry* allocateEntry(hknpBodyId bodyId);

    hknpWorld*                                  m_world;
    hknpSolverData*                             m_solverData;
    void*                                       m_commandWriter;
    hknpSimulationThreadContext*                m_simulationThreadContext;
    hkUint16                                    m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator>    m_entryPool;
    hkArray<hkUint16, hkContainerHeapAllocator> m_bodyToEntryMap;
};

// The global signals hang off body 0's entry chain.
// src: PC_PDB_2019 0x141773500
hknpEventSignal& hknpEventDispatcher::getSignal(hknpEventType::Enum eventType)
{
    for (hkUint16 i = m_bodyToEntryMap[0]; i != INVALID_ENTRY; i = m_entryPool[i].m_nextEntry)
    {
        if (m_entryPool[i].m_eventType == eventType)
        {
            return m_entryPool[i].m_signal;
        }
    }
    Entry* entry = allocateEntry(hknpBodyId(0));
    entry->m_eventType = eventType;
    return entry->m_signal;
}
}   // namespace ns_hknpEventDispatcher_getSignal_hknpEventType_Enum

// @f4 0x1417736b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpEventDispatcher_unsubscribeAllSignals {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?unsubscribeAllSignals@hknpEventDispatcher@@QEAAXUhknpBodyId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/Events/hknpEventDispatcher.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> class hkBlockStream;
template<class T0, class T1> struct hkSignal2;
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> class hkRelArray;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hkcdVertex;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionPair;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	void reset();
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal2<hknpEventHandlerInput const &,hknpEvent const &> : public hkSignal
{
};
struct hknpEventSignal : public hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>
{
};
struct hknpEventType
{
	enum Enum {};
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
	struct Entry;
	struct Entry
	{
		unsigned short m_nextEntry;
		hkEnum<hknpEventType::Enum,unsigned short> m_eventType;
		hknpEventSignal m_signal;
	};
	void unsubscribeAllSignals(hknpBodyId id);
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned short m_firstFreeElement;
	hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator> m_entryPool;
	hkArray<unsigned short,hkContainerHeapAllocator> m_bodyToEntryMap;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyIdBaseDiscriminant
{
};
class hkCommand
{
public:
	enum PrimaryType {};
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;
	unsigned short m_secondaryType;
};
struct hknpEventHandlerInput
{
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned int m_bodiesAreReversed;
};
struct hknpEvent : public hkCommand
{
};
// src: PC_PDB_2019 0x1417736b0
void hknpEventDispatcher::unsubscribeAllSignals(hknpBodyId id)
{
    if ((unsigned int)id.value() < (unsigned int)m_bodyToEntryMap.getSize())
    {
        unsigned short entryIdx = m_bodyToEntryMap[(int)id.value()];
        if (entryIdx != 0xffff)
        {
            Entry* first = &m_entryPool[(int)entryIdx];
            int firstIdx = (int)(first - m_entryPool.begin());
            first->m_signal.reset();
            m_bodyToEntryMap[(int)id.value()] = 0xffff;
            Entry* last;
            do
            {
                last = &m_entryPool[(int)entryIdx];
                last->m_signal.reset();
                entryIdx = last->m_nextEntry;
            } while (entryIdx != 0xffff);
            last->m_nextEntry = m_firstFreeElement;
            m_firstFreeElement = (unsigned short)firstIdx;
        }
    }
}
}   // namespace ns_hknpEventDispatcher_unsubscribeAllSignals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141773770
namespace ns_hknpEventDispatcher_print {
class hknpWorld;
class hkOstream;

class hkCommand
{
public:
    uint16_t m_sizePaddedTo16;
    uint16_t m_primaryType;
    uint16_t m_subType;
    uint16_t m_filterBits;
};

class hknpEvent : public hkCommand
{
};

class hknpTriggerEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739e80
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpManifoldStatusEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739aa0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpManifoldProcessedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x141739d60
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpContactImpulseEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc100
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpContactImpulseClippedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc2b0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBinaryBodyDebugEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eee90
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBodyActivationEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eed50
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpLinearIntegrationClippedEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1416dc400
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpBodyBreachedExpandedAabbEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eedf0
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

class hknpUnaryBodyDebugEvent : public hknpEvent
{
public:
    // src: PC_PDB_2019 0x1418eee20
    void printCommand(hknpWorld* world, hkOstream& stream) const;
};

void hknpBodyExitedBroadPhaseEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpConstraintForceEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpConstraintForceExceededEvent_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved0Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved1Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved2Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);
void hknpReserved3Event_printCommand(const hkCommand& event, hknpWorld* world, hkOstream& stream);

class hknpEventDispatcher
{
public:
    virtual void print(const hkCommand& command, hkOstream& stream) const;

    uint32_t m_memSizeAndRefCount;
    uint32_t unk0C;
    hknpWorld* m_world;
};

// src: PC_PDB_2019 0x141773770
void hknpEventDispatcher::print(const hkCommand& command, hkOstream& stream) const
{
    switch (command.m_subType)
    {
    case 0:
        static_cast<const hknpTriggerEvent&>(command).printCommand(m_world, stream);
        break;
    case 1:
        static_cast<const hknpManifoldStatusEvent&>(command).printCommand(m_world, stream);
        break;
    case 2:
        static_cast<const hknpManifoldProcessedEvent&>(command).printCommand(m_world, stream);
        break;
    case 3:
        static_cast<const hknpContactImpulseEvent&>(command).printCommand(m_world, stream);
        break;
    case 4:
        static_cast<const hknpContactImpulseClippedEvent&>(command).printCommand(m_world, stream);
        break;
    case 5:
        static_cast<const hknpBinaryBodyDebugEvent&>(command).printCommand(m_world, stream);
        break;
    case 11:
        static_cast<const hknpBodyActivationEvent&>(command).printCommand(m_world, stream);
        break;
    case 12:
        hknpBodyExitedBroadPhaseEvent_printCommand(command, m_world, stream);
        break;
    case 13:
        static_cast<const hknpLinearIntegrationClippedEvent&>(command).printCommand(m_world, stream);
        break;
    case 14:
        static_cast<const hknpBodyBreachedExpandedAabbEvent&>(command).printCommand(m_world, stream);
        break;
    case 15:
        static_cast<const hknpUnaryBodyDebugEvent&>(command).printCommand(m_world, stream);
        break;
    case 21:
        hknpConstraintForceEvent_printCommand(command, m_world, stream);
        break;
    case 22:
        hknpConstraintForceExceededEvent_printCommand(command, m_world, stream);
        break;
    case 23:
        hknpReserved0Event_printCommand(command, m_world, stream);
        break;
    case 24:
        hknpReserved1Event_printCommand(command, m_world, stream);
        break;
    case 25:
        hknpReserved2Event_printCommand(command, m_world, stream);
        break;
    case 26:
        hknpReserved3Event_printCommand(command, m_world, stream);
        break;
    case 32:
        // this event type has nothing to print
        return;
    }
}
}   // namespace ns_hknpEventDispatcher_print

// @f4 0x1417738f0
namespace ns_hknpEventDispatcher_allocateEntry {
// src: PC_PDB_2019 0x1417738f0

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    unsigned int value() const { return m_serialAndIndex; }
};

struct hknpEventSignal {
    hknpEventSignal() : m_data(0) {}
    hkUint64 m_data;
};

class hkSecondaryCommandDispatcher {
public:
    hkUint64 unk00;
    hkUint64 unk08;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher {
public:
    struct Entry {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        hknpEventSignal m_signal;
    };

    Entry* allocateEntry(hknpBodyId id);

    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator> m_entryPool;
    hkArray<unsigned short, hkContainerHeapAllocator> m_bodyToEntryMap;
};

hknpEventDispatcher::Entry* hknpEventDispatcher::allocateEntry(hknpBodyId id) {
    unsigned short freeIdx = m_firstFreeElement;
    Entry* entry;
    if (freeIdx != 0xFFFF) {
        entry = &m_entryPool[freeIdx];
        m_firstFreeElement = entry->m_nextEntry;
    } else {
        freeIdx = static_cast<unsigned short>(m_entryPool.getSize());
        entry = m_entryPool.expandBy(1);
    }
    entry->m_nextEntry = m_bodyToEntryMap[id.value()];
    m_bodyToEntryMap[id.value()] = freeIdx;
    return entry;
}
}   // namespace ns_hknpEventDispatcher_allocateEntry

// @f4 0x1417739d0
namespace ns_hknpEventDispatcher_freeEntry {
struct hknpBodyId
{
    uint32_t m_value;
    uint32_t value() const { return m_value; }
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T& operator[](int i) { return m_data[i]; }
    T* begin() { return m_data; }
};

class hkSecondaryCommandDispatcher
{
public:
    virtual void Slot0();
    uint64_t pad08;
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    struct Entry
    {
        uint16_t m_nextEntry;
        uint16_t m_eventType;
        uint32_t pad04;
        uint64_t m_signal;
    };

    void freeEntry(hknpBodyId id, Entry& entry);

    void* m_world;                      // 0x10
    void* m_solverData;                 // 0x18
    void* m_commandWriter;              // 0x20
    void* m_simulationThreadContext;    // 0x28
    uint16_t m_firstFreeElement;        // 0x30
    hkArray<Entry> m_entryPool;         // 0x38
    hkArray<uint16_t> m_bodyToEntryMap; // 0x48
};

// src: PC_PDB_2019 0x1417739d0
void hknpEventDispatcher::freeEntry(hknpBodyId id, Entry& entry)
{
    int entryIndex = (int)(&entry - m_entryPool.begin());
    uint16_t prev = 0xffff;
    uint16_t* head = &m_bodyToEntryMap[id.value()];
    uint16_t cur = *head;
    while (cur != 0xffff)
    {
        if (cur == entryIndex)
            break;
        prev = cur;
        cur = m_entryPool[cur].m_nextEntry;
    }
    if (prev == 0xffff)
        *head = entry.m_nextEntry;
    else
        m_entryPool[prev].m_nextEntry = entry.m_nextEntry;
    entry.m_nextEntry = m_firstFreeElement;
    m_firstFreeElement = (uint16_t)entryIndex;
}
}   // namespace ns_hknpEventDispatcher_freeEntry

// @f4 0x141773aa0
namespace ns_hkArrayUtil_destruct_hknpEventDispatcher_Entry {
void hkSignal_destroy(void* entry);

struct Object {
    char unk00[0x10];
};

struct Table {
    uint64_t unk00;
    Object entries[1];
};

void hkArrayUtil_destruct_hknpEventDispatcher_Entry(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkSignal_destroy(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hknpEventDispatcher_Entry

// @f4 0x141773b60
namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141773b60
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hknpEventDispatcher
{
	struct Entry
	{
	public:
		char m_head[8];
		hkSignal m_member;

		~Entry() { m_member.destroy(); }
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141773b60
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpEventDispatcher_Entry_hkContainerHeapAllocator_dtor

// @f4 0x141773c20
namespace ns_hknpEventDispatcher_dtor {
class hkSignal
{
public:
    ~hkSignal() { destroy(); }
    void destroy();

private:
    struct Slot;
    Slot* m_slots;
};

extern const void* const hkBaseObject_vftable[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpWorld;
class hknpSolverData;
class hknpSimulationThreadContext;
class CommandStreamWriter;

class hknpEventDispatcher
{
public:
    void hknpEventDispatcher_dtor();

private:
    struct Entry
    {
        uint16_t m_nextEntry;
        uint16_t m_eventType;
        uint32_t m_bodyId;
        hkSignal m_signal;
    };

    const void* const* m_dispatchOperations;
    uint64_t m_commandTypeMask;
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    CommandStreamWriter* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    uint16_t m_firstFreeElement;
    hkArrayBase<Entry> m_entryPool;
    hkArrayBase<uint16_t> m_bodyToEntryMap;
};

// src: PC_PDB_2019 0x141773c20
void hknpEventDispatcher::hknpEventDispatcher_dtor()
{
    m_bodyToEntryMap._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_entryPool._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_dispatchOperations = hkBaseObject_vftable;
}
}   // namespace ns_hknpEventDispatcher_dtor

// @f4 0x141773d00
namespace ns_hknpEventDispatcher_Entry_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hknpEventDispatcher_Entry_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hknpEventDispatcher_Entry_operator_delete

// @f4 0x141773d40
namespace ns_hknpEventDispatcher_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpEventDispatcher_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpEventDispatcher_operator_delete

// @f4 0x141773db0
namespace ns_hknpEventDispatcher_Entry_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkSignal_destroy(void* arg);

struct Object
{
    void* vtable;
};

struct Vtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

struct ThreadState
{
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
    Object* allocator;
};

void* hknpEventDispatcher_Entry_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkSignal_destroy((uint8_t*)object + 8);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object* allocator = ((ThreadState*)tls)->allocator;
        Vtable* vtable = (Vtable*)allocator->vtable;
        vtable->deallocate(allocator, object, 0x10);
    }

    return object;
}
}   // namespace ns_hknpEventDispatcher_Entry_scalar_deleting_dtor

// @f4 0x141773e00
namespace ns_hknpEventDispatcher_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpEventDispatcher_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpEventDispatcher_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpEventDispatcher_scalar_deleting_dtor

// @f4 0x141773e60
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_clearAndDeallocate {
// src: PC_PDB_2019 0x141773e60
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hknpEventDispatcher
{
	struct Entry
	{
	public:
		char m_head[8];
		hkSignal m_signal;

		~Entry() { m_signal.destroy(); }
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141773e60
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hknpEventDispatcher::Entry>;
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_clearAndDeallocate

// @f4 0x141773ef0
namespace ns_hkArrayBase_hknpEventDispatcher_Entry_expandBy {
class hkMemoryAllocator;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

struct hknpEventSignal
{
    unsigned __int64 m_value;
};

namespace hknpEventDispatcher
{
    struct Entry
    {
        unsigned short m_nextEntry;
        unsigned short m_eventType;
        unsigned int m_reserved;
        hknpEventSignal m_signal;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hknpEventDispatcher::Entry* _expandBy(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141773ef0
template <>
hknpEventDispatcher::Entry* hkArrayBase<hknpEventDispatcher::Entry>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    typedef hknpEventDispatcher::Entry Entry;
    int oldSize = m_size;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int newSize = oldSize + n;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(Entry));
    }
    Entry* e = m_data + m_size;
    for (intptr_t i = 0; i < (intptr_t)n; ++i)
    {
        if (e)
        {
            e->m_signal.m_value = 0;
        }
        ++e;
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hknpEventDispatcher_Entry_expandBy

// @f4 0x141773f80
namespace ns_hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpEventHandlerInput_hknpEvent_fire_hknpEventDispatcher
