// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerSetLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141ac61a0
namespace ns_hkTrackerSetLayoutHandler_getReferences {
class hkTrackerLayoutHandler
{
public:
    virtual ~hkTrackerLayoutHandler();
};

class hkTrackerTypeTreeNode;
class hkTrackerLayoutBlock;
class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeCache;

template <class T, class A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacity;
    A m_allocator;
};

class hkContainerTempAllocator
{
public:
    char pad00[1];
};

struct hkSubString
{
    const char* m_string;
    uint32_t m_length;
    uint32_t m_pad;
};

struct hkTrackerLayoutCalculatorLayout
{
    char pad00[0x30];
    hkTrackerTypeTreeCache* m_typeCache;
    char pad38[0x28];
};

struct hkTrackerTypeTreeNodeLayout
{
    int m_type;
    char pad04[4];
    hkSubString m_name;
    int m_dimension;
    char pad1c[4];
    const hkTrackerTypeTreeNodeLayout* m_contains;
    const hkTrackerTypeTreeNodeLayout* m_next;
};

extern const char str_hkArray[];

extern "C" hkTrackerTypeTreeNodeLayout* hkTrackerTypeTreeCache_newNode(hkTrackerTypeTreeCache* cache, int type);
extern "C" const char* hkTrackerTypeTreeCache_newText(hkTrackerTypeTreeCache* cache, const char* text);
extern "C" void hkSubString_operator_assign(hkSubString* substring, const char* text);
extern "C" void hkTrackerLayoutCalculator_getReferencesRecursive(hkTrackerLayoutCalculator* calculator, hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);

class hkTrackerSetLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

// src: PC_PDB_2019 0x141ac61a0
void hkTrackerSetLayoutHandler::getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    hkTrackerLayoutCalculatorLayout* calc = (hkTrackerLayoutCalculatorLayout*)layoutCalc;
    hkTrackerTypeTreeCache* cache = calc->m_typeCache;
    const hkTrackerTypeTreeNodeLayout* contains = ((const hkTrackerTypeTreeNodeLayout*)curType)->m_contains;
    hkTrackerTypeTreeNodeLayout* node = hkTrackerTypeTreeCache_newNode(cache, 3);
    node->m_contains = contains;
    hkSubString_operator_assign(&node->m_name, hkTrackerTypeTreeCache_newText(cache, str_hkArray));
    hkTrackerLayoutCalculator_getReferencesRecursive(layoutCalc, curBlock, curData, (const hkTrackerTypeTreeNode*)node, newBlocks);
}
}   // namespace ns_hkTrackerSetLayoutHandler_getReferences

// @f4 0x141ac6240
namespace ns_hkTrackerSetLayoutHandler_getSize {
// Returns the fixed layout size reported for this handler.
unsigned int hkTrackerSetLayoutHandler_getSize()
{
    return 24u;
}
}   // namespace ns_hkTrackerSetLayoutHandler_getSize
