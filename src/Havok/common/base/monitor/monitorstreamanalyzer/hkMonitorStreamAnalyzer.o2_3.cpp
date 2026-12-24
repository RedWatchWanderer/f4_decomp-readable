// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141a9f140
namespace ns_hkMonitorStreamAnalyzer_reset {
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
template <class T>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkMonitorStreamFrameInfo {
    hkStringPtr m_heading;
    uint64_t m_rest[4];
};
class hkMonitorStreamAnalyzer {
public:
    void reset();
    hkArray<hkArray<hkMonitorStreamFrameInfo> > m_frameInfos;   // 00
    hkArray<char> m_data;                                       // 10
    uint64_t m_nodeIdForFrameOverview;                          // 20
};

// src: PC_PDB_2019 0x141a9f140
void hkMonitorStreamAnalyzer::reset() {
    m_data.m_size = 0;
    for (int i = 0; i < m_frameInfos.getSize(); i++)
        m_frameInfos[i].clear();
}
}   // namespace ns_hkMonitorStreamAnalyzer_reset

// @f4 0x141aa0580
namespace ns_hkMonitorStreamAnalyzer_mergeTreesForCombinedThreadSummary {
class hkMonitorStreamAnalyzer {
public:
    struct Node;
    static void mergeTreesForCombinedThreadSummary(Node* mainTree, Node* subTree,
                                                   int destTimerId, int sourceTimerId,
                                                   float smoothingFactor);
};

struct hkMonitorStreamAnalyzer::Node {
    float m_value[12];
    unsigned int m_count[12];
    struct {
        Node** data;
        int size;
        int capacityAndFlags;
    } m_children;
};

// reduceMainTree (0x141aa3720)
static void reduceMainTree_hkMonitorStreamAnalyzer(hkMonitorStreamAnalyzer::Node* node, int timerId, float smoothingFactor) {
    node->m_count[timerId] = 0;
    node->m_value[timerId] *= smoothingFactor;
    for (int i = 0; i < node->m_children.size; ++i) {
        reduceMainTree_hkMonitorStreamAnalyzer(node->m_children.data[i], timerId, smoothingFactor);
    }
}

void mergeSubTree_hkMonitorStreamAnalyzer(hkMonitorStreamAnalyzer::Node* mainTree, hkMonitorStreamAnalyzer::Node* subTree,
                   int destTimerId, int sourceTimerId, float smoothingFactor);

// src: PC_PDB_2019 0x141aa0580
void hkMonitorStreamAnalyzer::mergeTreesForCombinedThreadSummary(
    Node* mainTree, Node* subTree, int destTimerId, int sourceTimerId, float smoothingFactor) {
    reduceMainTree_hkMonitorStreamAnalyzer(mainTree, destTimerId, smoothingFactor);
    mergeSubTree_hkMonitorStreamAnalyzer(mainTree, subTree, destTimerId, sourceTimerId, smoothingFactor);
}
}   // namespace ns_hkMonitorStreamAnalyzer_mergeTreesForCombinedThreadSummary

// @f4 0x141aa09f0
namespace ns_hkMonitorStreamAnalyzer_Node_setTimers_hkMonitorStreamAnalyzer {
class hkStringPtr { public: const char* m_stringAndFlag; };
struct hkMonitorStreamFrameInfo {
    enum AbsoluteTimeCounter { ABSOLUTE_TIME_TIMER_0 = 0, ABSOLUTE_TIME_TIMER_1 = 1, ABSOLUTE_TIME_NOT_TIMED = 0xffffffff };
    hkStringPtr m_heading;            // 00
    int m_indexOfTimer0;              // 08
    int m_indexOfTimer1;              // 0c
    unsigned m_absoluteTimeCounter;   // 10
    float m_timerFactor0;             // 14
    float m_timerFactor1;             // 18
};
class hkMonitorStream {
public:
    struct TimerCommand { const char* m_commandAndMonitor; unsigned m_time0; unsigned m_time1; };
};
class hkMonitorStreamAnalyzer {
public:
    struct Node {
        enum { NUM_VALUES = 12 };
        void setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end);
        float m_value[NUM_VALUES];     // 00
        int m_count[NUM_VALUES];       // 30
        uint64_t m_unk60, m_unk68;
        double m_absoluteStartTime;    // 70
    };
};

// src: PC_PDB_2019 0x141aa09f0
void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::TimerCommand& start, const hkMonitorStream::TimerCommand& end) {
    int index0 = frameInfo.m_indexOfTimer0;
    if (index0 >= 0 && index0 < NUM_VALUES) {
        unsigned ticks = end.m_time0 - start.m_time0;
        m_value[index0] += float(ticks) * frameInfo.m_timerFactor0;
        m_count[index0]++;
    }
    int index1 = frameInfo.m_indexOfTimer1;
    if (index1 >= 0 && index1 < NUM_VALUES) {
        unsigned ticks = end.m_time1 - start.m_time1;
        m_value[index1] += float(ticks) * frameInfo.m_timerFactor1;
        m_count[index1]++;
    }
    if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_0)
        m_absoluteStartTime = frameInfo.m_timerFactor0 * double(start.m_time0);
    else if (frameInfo.m_absoluteTimeCounter == hkMonitorStreamFrameInfo::ABSOLUTE_TIME_TIMER_1)
        m_absoluteStartTime = frameInfo.m_timerFactor1 * double(start.m_time1);
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_setTimers_hkMonitorStreamAnalyzer

// @f4 0x141aa0aa0
namespace ns_hkMonitorStreamAnalyzer_Node_setTimers_hkMonitorStreamFrameInfo_hkMonitorStream_MultiTimerCommand {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};

        void setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer);

        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// Adds the command's two timer readings (scaled to the frame's units) and its call count to this node's slots.
// src: PC_PDB_2019 0x141aa0aa0
void hkMonitorStreamAnalyzer::Node::setTimers(const hkMonitorStreamFrameInfo& frameInfo, const hkMonitorStream::MultiTimerCommand& multiTimer)
{
    const int id0 = frameInfo.m_indexOfTimer0;
    if (id0 >= 0 && id0 < NUM_VALUES)
    {
        m_value[id0] += float(multiTimer.m_timerCommand.m_time0) * frameInfo.m_timerFactor0;
        m_count[id0] += multiTimer.m_callCount;
    }
    const int id1 = frameInfo.m_indexOfTimer1;
    if (id1 >= 0 && id1 < NUM_VALUES)
    {
        m_value[id1] += float(multiTimer.m_timerCommand.m_time1) * frameInfo.m_timerFactor1;
        m_count[id1] += multiTimer.m_callCount;
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_setTimers_hkMonitorStreamFrameInfo_hkMonitorStream_MultiTimerCommand

// @f4 0x141aa0d40
namespace ns_hkMonitorStreamAnalyzer_findMaxTimerNameIndent {
namespace hkString
{
	// src: PC_PDB_2019 0x1416549e0
	int strLen(const char* str);
}

template <class T>
class hkArray
{
public:
	int getSize() const
	{
		return size;
	}

	T& operator[](int i)
	{
		return data[i];
	}

	T* data;
	int size;
	int capacityAndFlags;
};

class hkMonitorStreamAnalyzer
{
public:
	struct Node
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
		uint64_t unk58;
		hkArray<Node*> children; // 60
		uint64_t unk70;
		uint64_t unk78;
		const char* name;      // 80
		uint32_t userFlags;    // 88
	};

	static int findMaxTimerNameIndent(Node* node, int recursionDepth, int spacing, bool displayPartialTree);
};

// src: PC_PDB_2019 0x141aa0d40
int hkMonitorStreamAnalyzer::findMaxTimerNameIndent(Node* node, int recursionDepth, int spacing, bool displayPartialTree)
{
	int ret = hkString::strLen(node->name) + recursionDepth * spacing + 8;
	if (!displayPartialTree || (node->userFlags & 1))
	{
		for (int i = 0; i < node->children.getSize(); i++)
		{
			int indent = findMaxTimerNameIndent(node->children[i], recursionDepth + 1, spacing, displayPartialTree);
			if (indent > ret)
			{
				ret = indent;
			}
		}
	}
	return ret;
}
}   // namespace ns_hkMonitorStreamAnalyzer_findMaxTimerNameIndent

// @f4 0x141aa0df0
namespace ns_hkMonitorStreamAnalyzer_traverseCompleteTreeToFindTotalCallCounts {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMonitorStreamFrameInfo
{
    enum AbsoluteTimeCounter {};

    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    hkEnum<AbsoluteTimeCounter, hkUint32> m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkMonitorStream
{
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
}

class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node;
    static void traverseCompleteTreeToFindTotalCallCounts(Node* node, hkUint32 numFields);

    struct Node
    {
        enum NodeType {};
        enum NodeFlags {};


        float m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// Sums the call counts of the leaves below each node into m_totalCallCountForChildren.
// src: PC_PDB_2019 0x141aa0df0
void hkMonitorStreamAnalyzer::traverseCompleteTreeToFindTotalCallCounts(Node* node, hkUint32 numFields)
{
    node->m_totalCallCountForChildren = 0;
    if (node->m_children.getSize() == 0)
    {
        for (hkUint32 i = 0; i < numFields; i++)
            node->m_totalCallCountForChildren += node->m_count[i];
    }
    else
    {
        for (int i = 0; i < node->m_children.getSize(); i++)
        {
            traverseCompleteTreeToFindTotalCallCounts(node->m_children[i], numFields);
            node->m_totalCallCountForChildren += node->m_children[i]->m_totalCallCountForChildren;
        }
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_traverseCompleteTreeToFindTotalCallCounts

// @f4 0x141aa3660
namespace ns_findChildWithHint {
struct Node {
    uint8_t unk00[0x80];
    void* key;
};

struct Container {
    uint8_t unk00[0x60];
    Node** items;
    int32_t count;
};

int hkString_strCmp(void* key, void* context);

bool findChildWithHint_hkMonitorStreamAnalyzer(Container* container, void* context, int32_t* index)
{
    int32_t start = *index;
    if (container->count > start)
    {
        if (hkString_strCmp(container->items[start]->key, context) == 0)
            return true;
    }

    int32_t i = 0;
    if (container->count > 0)
    {
        do
        {
            if (hkString_strCmp(container->items[i]->key, context) == 0)
            {
                *index = i;
                return true;
            }
            ++i;
        } while (i < container->count);
    }
    return false;
}
}   // namespace ns_findChildWithHint

// @f4 0x141aa3720
namespace ns_reduceMainTree {
class reduceMainTree_hkMonitorStreamAnalyzer_Listener
{
public:
    void unknown000(uint32_t index, float value);
};

class reduceMainTree_hkMonitorStreamAnalyzer_Object
{
public:
    void reduceMainTree_hkMonitorStreamAnalyzer(int32_t index, float value);

    float values[12];
    uint32_t states[12];
    reduceMainTree_hkMonitorStreamAnalyzer_Listener** listeners;
    int32_t listenerCount;
};

void reduceMainTree_hkMonitorStreamAnalyzer_Object::reduceMainTree_hkMonitorStreamAnalyzer(int32_t index, float value)
{
    int64_t slot = index;
    int32_t pos = 0;
    float scaled = value;
    states[slot] = pos;
    scaled *= values[slot];
    values[slot] = scaled;
    for (; pos < listenerCount; ++pos)
        listeners[pos]->unknown000(index, value);
}
}   // namespace ns_reduceMainTree

// @f4 0x141aa3dd0
namespace ns_hkFindChildByName {
// src: PC_PDB_2019 0x141aa3dd0
namespace hkString { int strCmp(const char* string1, const char* string2); }

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkxNode
{
public:
    char pad[0x60];
    hkxNode** m_childrenData;  // +0x60 (hkArray<hkRefPtr<hkxNode> >)
    int m_childrenSize;        // +0x68
    int m_childrenCapacity;
    char pad70[0x10];
    const char* m_name;        // +0x80
};

hkxNode* hkFindChildByName_hkMonitorStreamAnalyzer(hkxNode* node, const char* name, hkBool returnFirstIfNotFound)
{
    for (int i = 0; i < node->m_childrenSize; ++i)
    {
        hkxNode* child = node->m_childrenData[i];
        if (hkString::strCmp(name, child->m_name) == 0)
            return node->m_childrenData[i];
    }
    if (returnFirstIfNotFound && node->m_childrenSize > 0)
        return node->m_childrenData[0];
    return 0;
}
}   // namespace ns_hkFindChildByName

// @f4 0x141aa3e70
namespace ns_hkFindNextChildByName {
namespace hkString { int strCmp(const char*, const char*); }
struct NamedObject { char objectState[0x80]; const char* name; };
template<class T> struct hkArray { T* data; int size; unsigned capacity; int getSize() const { return size; } const T& operator[](int i) const { return data[i]; } };
struct ObjectCollection { char collectionState[0x60]; hkArray<NamedObject*> objects; NamedObject* hkFindNextChildByName_hkMonitorStreamAnalyzer(const char*, NamedObject*) const; };
NamedObject* ObjectCollection::hkFindNextChildByName_hkMonitorStreamAnalyzer(const char* name, NamedObject* previous) const {
    const int initialCount = objects.getSize();
    int index = 0;
    for (; index < initialCount; ++index) {
        if (objects[index] == previous) break;
    }
    for (++index; index < objects.getSize(); ++index) {
        if (hkString::strCmp(name, objects[index]->name) == 0)
            return objects[index];
    }
    return 0;
}
}   // namespace ns_hkFindNextChildByName

// @f4 0x141aa5240
namespace ns_rebase {
struct MonitorStreamNode {
    char pad00[0x60];
    void* rebaseTarget;
    char pad68[8];
    double time;
    char pad78[0x18];
    uint16_t kind;
};

struct MonitorStreamNodeList {
    MonitorStreamNode** nodes;
    int32_t count;
};

struct MonitorRebaseTarget {
    char pad00[0x60];
};

void rebase(MonitorRebaseTarget* obj, double hdt, double dt);

// src: PC_PDB_2019 0x141aa5240
void _rebase(MonitorStreamNodeList* rootNodes, double hdt, double dt)
{
    int32_t index = 0;
    if (rootNodes->count > 0) {
        int64_t byteOffset = 0;
        do {
            MonitorStreamNode* node = *((MonitorStreamNode**)((uint8_t*)*((void**)rootNodes) + byteOffset));
            if (node->kind != 2) {
                double value = node->time;
                if (!(value >= hdt))
                    node->time = value + dt;
            }
            MonitorRebaseTarget* target = (MonitorRebaseTarget*)*((MonitorStreamNode**)((uint8_t*)*((void**)rootNodes) + byteOffset));
            rebase((MonitorRebaseTarget*)((uint8_t*)target + 0x60), hdt, dt);
            ++index;
            byteOffset += 8;
        } while (index < rootNodes->count);
    }
}
}   // namespace ns_rebase

// @f4 0x141aa52e0
namespace ns_needsRebase {
inline int64_t item_at(int64_t *arr, int i) { return ((int64_t *)*arr)[i]; }

bool needsRebase(int64_t *a1,double a2,double *a3)
{
    double v1;
    char v2;
    int v4;
    double v5;

    v4 = 0;
    if (0 < (int)a1[1]) {
        do {
            if (*(short *)(item_at(a1,v4) + 0x90) != 2) {
                v1 = *(double *)(item_at(a1,v4) + 0x70);
                if (!(v1 >= a2) && (a2 < *a3 - v1)) {
                    return true;
                }
                v5 = *a3;
                if (!(v1 < *a3)) {
                    v5 = v1;
                }
                *a3 = v5;
            }
            v2 = needsRebase((int64_t *)(item_at(a1,v4) + 0x60),a2,a3);
            if (v2 != '\0') {
                return true;
            }
            v4 = v4 + 1;
        } while (v4 < (int)a1[1]);
    }
    return false;
}
}   // namespace ns_needsRebase

// @f4 0x141aa53d0
namespace ns_hkMemoryAllocator_bufAlloc_double {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_double(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_double

// @f4 0x141aa5410
namespace ns_hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_Node {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_Node(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa5450
namespace ns_hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_TimerCollector {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct TimerCollector
{
    uint8_t unknown000[0xb0];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

TimerCollector* hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_TimerCollector(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 0xb0;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 0xb0;
    return static_cast<TimerCollector*>(memory);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkMonitorStreamAnalyzer_TimerCollector

// @f4 0x141aa5580
namespace ns_hkArrayUtil_construct_hkMonitorStreamFrameInfo {
extern void hkMonitorStreamFrameInfo_ctor_void(uint64_t);

void hkArrayUtil_construct_hkMonitorStreamFrameInfo(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkMonitorStreamFrameInfo_ctor_void((uint64_t)(argument1));
      }
      argument1 = argument1 + 0x28;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_construct_hkMonitorStreamFrameInfo

// @f4 0x141aa57a0
namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer_Node {
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        ~Node();

        float m_value[12];
        unsigned int m_count[12];
        hkArray<Node*, hkContainerHeapAllocator> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        unsigned int m_userFlags;
        unsigned int m_totalCallCountForChildren;
        unsigned short m_type;
        unsigned short m_flags;
    };
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x141aa57a0
template <>
void hkArrayUtil::destruct<hkMonitorStreamAnalyzer::Node>(
    hkMonitorStreamAnalyzer::Node* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~Node();
}
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa57f0
namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer_TimerCollector {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkMonitorStreamAnalyzer
{
    class Node
    {
    public:
        ~Node();
        uint8_t unknown000[0xb0];
    };
}

void hkArrayUtil_destruct_hkMonitorStreamAnalyzer_TimerCollector(hkMonitorStreamAnalyzer::Node* nodes, uint32_t count)
{
    for (int index = (int)(count - 1); index >= 0; --index)
        nodes[index].~Node();
}
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer_TimerCollector

// @f4 0x141aa5830
namespace ns_hkArrayUtil_destruct_hkMonitorStreamFrameInfo {
class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_string;
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    unsigned int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

namespace hkTrait
{
template <bool Value>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void destruct(Element* elements, int count, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x141aa5830
template <>
void hkArrayUtil::destruct<hkMonitorStreamFrameInfo>(
    hkMonitorStreamFrameInfo* elements, int count, hkTrait::TraitBool<false>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hkMonitorStreamFrameInfo();
}
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamFrameInfo

// @f4 0x141aa5870
namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer {
// src: PC_PDB_2019 0x141aa5870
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

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141aa5870
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class FrameInfo
{
public:
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfo() {}
};

class ArrFrame
{
public:
	FrameInfo* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrFrame() throw()
	{
		FrameInfo* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~FrameInfo();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(FrameInfo));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	ArrFrame m_items;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamAnalyzer

// @f4 0x141aa5950
namespace ns_hkAllocate_int {
// src: PC_PDB_2019 0x141aa5950

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
};

class hkMemoryRouter
{
public:
    static void* easyAlloc(hkMemoryAllocator& allocator, int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};

template <typename T>
T* hkAllocate(int numberOfObjects, int alignment)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template int* hkAllocate<int>(int numberOfObjects, int alignment);
}   // namespace ns_hkAllocate_int

// @f4 0x141aa5980
namespace ns_hkAllocateStack_hkMonitorStreamAnalyzer_Node {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141aa5980)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkMonitorStreamAnalyzer_Node(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa59d0
namespace ns_hkDeallocate_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);

void hkDeallocate_int(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkDeallocate_int

// @f4 0x141aa5a00
namespace ns_hkDeallocateStack_hkMonitorStreamAnalyzer_Node {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141aa5a00)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkMonitorStreamAnalyzer_Node(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkMonitorStreamAnalyzer_Node

// @f4 0x141aa5a90
namespace ns_hkAlgorithm_quickSortRecursive_hkMonitorStreamAnalyzer {
// src: PDB 1.10.155

void quickSortRecursive(
    const void** pArr,
    int d,
    int h,
    bool (*cmpLess)(const void*, const void*))
{
    int i, j;
    __declspec(align(16)) const void* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                const void* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkMonitorStreamAnalyzer
