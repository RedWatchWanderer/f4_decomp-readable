// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerEnumLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141ac6270
namespace ns_hkTrackerEnumLayoutHandler_getReferences {
// Empty stub: returns immediately without touching any state.
void hkTrackerEnumLayoutHandler_getReferences() {
}
}   // namespace ns_hkTrackerEnumLayoutHandler_getReferences

// @f4 0x141ac6280
namespace ns_hkTrackerEnumLayoutHandler_getSize {
// src: PC_PDB_2019 0x141ac6280

class hkSubString
{
public:
    char const* m_start;
    char const* m_end;
};

class hkTrackerTypeTreeNode
{
public:
    enum Type
    {
        TYPE_UNKNOWN = 0
    };

    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;
};

class hkTrackerLayoutCalculator
{
public:
    unsigned __int64 calcTypeSize(const hkTrackerTypeTreeNode* curType);
};

class hkTrackerLayoutHandler
{
public:
    virtual ~hkTrackerLayoutHandler();

private:
    unsigned __int64 m_reserved;
};

class hkTrackerEnumLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

unsigned __int64 hkTrackerEnumLayoutHandler::getSize(const hkTrackerTypeTreeNode* curType,
                                                     hkTrackerLayoutCalculator* layoutCalc)
{
    const hkTrackerTypeTreeNode* containedType = curType->m_contains;
    const hkTrackerTypeTreeNode* nextType = containedType->m_next;
    return layoutCalc->calcTypeSize(nextType);
}
}   // namespace ns_hkTrackerEnumLayoutHandler_getSize
