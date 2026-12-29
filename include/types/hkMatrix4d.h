// hkMatrix4d: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4d.h"

class hkMatrix4d
{
public:
    void add(const hkMatrix4d &);
    void sub(const hkMatrix4d &);
    bool isOk() const;

    hkVector4d m_col0;   // 0x0
    hkVector4d m_col1;   // 0x20
    hkVector4d m_col2;   // 0x40
    hkVector4d m_col3;   // 0x60
};   // 0x80
