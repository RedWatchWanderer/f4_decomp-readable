// hkTrackerTypeTreeNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkSubString.h"

class hkBool;
class hkOstream;

class hkTrackerTypeTreeNode
{
public:
    hkBool isNamedType(const char *) const;
    hkBool isNamedType() const;
    static void dumpType(const hkTrackerTypeTreeNode *, hkOstream &);
    void dumpType(hkOstream &) const;

    int m_type;   // 0x0
    hkSubString m_name;   // 0x8
    int m_dimension;   // 0x18
    const hkTrackerTypeTreeNode *m_contains;   // 0x20
    const hkTrackerTypeTreeNode *m_next;   // 0x28
};   // 0x30
