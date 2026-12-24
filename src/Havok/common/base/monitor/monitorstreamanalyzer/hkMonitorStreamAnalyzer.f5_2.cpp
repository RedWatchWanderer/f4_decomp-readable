// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa37a0
namespace ns_mergeSubTree {
// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };
        enum NodeFlags
        {
            FLAGS_REQUEST_SELF = 1 << 0,
            FLAGS_TIME_IS_NOT_ABSOLUTE = 1 << 1
        };

        Node(Node* parent, const char* name, NodeType type);
        // src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
        __forceinline void* operator new(hk_size_t)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
        }

        float m_value[12];
        hkUint32 m_count[12];
        hkArray<Node*> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

typedef hkMonitorStreamAnalyzer::Node Node;

// src: Havok 2013.2.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// @f4-second-body 0x141aa3660
bool findChildWithHint_hkMonitorStreamAnalyzer(Node* mainNode, const char* childName, int& childId) // findChildWithHint
{
    if ((mainNode->m_children.getSize() > childId) && (hkString::strCmp(mainNode->m_children[childId]->m_name, childName) == 0))
    {
        return true;
    }
    for (int iChild = 0; iChild < mainNode->m_children.getSize(); ++iChild)
    {
        if (hkString::strCmp(mainNode->m_children[iChild]->m_name, childName) == 0)
        {
            childId = iChild;
            return true;
        }
    }
    return false;
}

// src: Havok 2013.2.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// src: PDB 1.10.155 0x141aa37a0
void mergeSubTree(Node* mainTree, Node* subTree, int destTimerId, int sourceTimerId, float smoothingFactor)
{
    if (destTimerId >= hkMonitorStreamAnalyzer::NUM_VALUES)
        destTimerId = hkMonitorStreamAnalyzer::NUM_VALUES - 1;

    int childId = 0;
    for (int iSource = 0; iSource < subTree->m_children.getSize(); ++iSource)
    {
        Node* pDestNode = 0;
        Node* pSourceNode = subTree->m_children[iSource];

        if (!findChildWithHint_hkMonitorStreamAnalyzer(mainTree, subTree->m_children[iSource]->m_name, childId))
        {
            pDestNode = new Node(mainTree, pSourceNode->m_name, pSourceNode->m_type);
        }
        else
        {
            pDestNode = mainTree->m_children[childId];
        }

        pDestNode->m_value[destTimerId] += (1.0f - smoothingFactor) * pSourceNode->m_value[sourceTimerId];
        pDestNode->m_count[destTimerId] = pSourceNode->m_count[sourceTimerId];
        mergeSubTree(pDestNode, pSourceNode, destTimerId, sourceTimerId, smoothingFactor);

        if (childId < subTree->m_children.getSize() - 1)
        {
            childId++;
        }
    }
}
}   // namespace ns_mergeSubTree

// @f4 0x141aa4570
namespace ns_printStatisticsByType {
struct hkStringMapOperations {};
class Dummy;

template <typename Ops, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkUint8 m_pad[0x08];

    hkCachedHashMap(Ops ops = Ops());
    ~hkCachedHashMap();
    Iterator getIterator() const;
    hkBool isValid(Iterator it) const;
    Iterator getNext(Iterator it) const;
    hkUlong getValue(Iterator it) const;
    inline int getSize() const { return m_numElems; }
};

struct hkMonitorNode {
    hkUint32 m_pad0;
    float m_totalTime; // +0x04
    hkUint8 m_pad1[0x90];
}; // size 0x98

struct hkMonitorStreamAnalyzerPrintByTypeInfo : public hkMonitorNode {
    hkArray<hkMonitorNode> m_parents;  // +0x98
    hkArray<hkMonitorNode> m_children; // +0xa8

    ~hkMonitorStreamAnalyzerPrintByTypeInfo();

    void operator delete(void* p) {
        hkMemoryRouter::getInstance().debug().blockFree(p, sizeof(hkMonitorStreamAnalyzerPrintByTypeInfo));
    }
}; // size 0xb8

namespace hkAlgorithm {
    template <typename T, typename Less>
    void quickSortRecursive(T* pArr, int d, int h, Less cmp);
}

extern "C" bool hkCompareInfosBySize(const hkMonitorStreamAnalyzerPrintByTypeInfo* a, const hkMonitorStreamAnalyzerPrintByTypeInfo* b);
extern "C" void hkBuildSizePerName_hkMonitorStreamAnalyzer(const hkMonitorNode* root, hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map);
extern "C" void printSingleNodeValues_hkMonitorStreamAnalyzer(hkOstream* os, float totalTime, const hkMonitorNode* node);

void printByType(hkOstream* os, const hkMonitorNode* root, float minPercent) {
    hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo*, hkContainerTempAllocator> arr;
    {
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> map;
        hkBuildSizePerName_hkMonitorStreamAnalyzer(root, &map);
        arr.reserve(map.getSize());
        for (hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Iterator it = map.getIterator(); ; it = map.getNext(it)) {
            hkBool valid = map.isValid(it);
            if (!valid) break;
            arr.pushBackUnchecked((hkMonitorStreamAnalyzerPrintByTypeInfo*)map.getValue(it));
        }
        if (arr.getSize() > 1) {
            hkAlgorithm::quickSortRecursive<hkMonitorStreamAnalyzerPrintByTypeInfo*, bool (*)(const hkMonitorStreamAnalyzerPrintByTypeInfo*, const hkMonitorStreamAnalyzerPrintByTypeInfo*)>(arr.begin(), 0, arr.getSize() - 1, (bool (*)(const hkMonitorStreamAnalyzerPrintByTypeInfo*, const hkMonitorStreamAnalyzerPrintByTypeInfo*))&hkCompareInfosBySize);
        }
    }

    float totalTime = arr[arr.getSize() - 1]->m_totalTime;
    os->printf("\n\n");
    os->printf("************************************\n");
    os->printf("********** Per Type Times    *******\n");
    os->printf("************************************\n");

    for (int i = arr.getSize() - 1; i >= 0; --i) {
        hkMonitorStreamAnalyzerPrintByTypeInfo* info = arr[i];
        if (info->m_totalTime > totalTime * minPercent) {
            os->printf("\n");
            os->printf("************************************\n\n");
            for (int j = 0; j < info->m_parents.getSize(); ++j) {
                os->printf("\t\t");
                printSingleNodeValues_hkMonitorStreamAnalyzer(os, 0.0f, &info->m_parents[j]);
            }
            printSingleNodeValues_hkMonitorStreamAnalyzer(os, totalTime, info);
            for (int j = 0; j < info->m_children.getSize(); ++j) {
                os->printf("\t\t");
                printSingleNodeValues_hkMonitorStreamAnalyzer(os, 0.0f, &info->m_children[j]);
            }
        }
        delete info;
    }
}
}   // namespace ns_printStatisticsByType

// @f4 0x141aa4cc0
namespace ns_drawNumber {
extern const int* numbers_hkMonitorStreamAnalyzer[10];   // the 7-row bitmaps of the digits 0-9, 4 bits a column

// drawDigit (0x141aa4bc0): plots one 8x7 digit into a 32-bit texture
static void drawDigit_hkMonitorStreamAnalyzer(int digit, int currentY, int outputPixelWidth, int* texture)
{
    const int* glyph = numbers_hkMonitorStreamAnalyzer[digit];
    __int64 x = 0;
    for (int shift = 0; shift < 32; shift += 4, ++x)
    {
        for (int row = 0; row < 7; ++row)
        {
            if ((glyph[6 - row] << shift) & 0xf0000000)
                texture[x + outputPixelWidth * row] = 0xff000000;
        }
    }
}

// src: PC_PDB_2019 0x141aa4cc0
void drawNumber(int nr, int currentY, int outputPixelWidth, int* texture)
{
    int index = 0;
    for (int divisor = 1000; divisor >= 1; divisor /= 10)
    {
        drawDigit_hkMonitorStreamAnalyzer((nr / divisor) % 10, currentY, outputPixelWidth, texture + index);
        index += 7;
    }
}
}   // namespace ns_drawNumber
