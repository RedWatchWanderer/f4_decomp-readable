// hkClassMemberAccessor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkClassAccessor;
class hkClassMember;
class hkHalf;

class hkClassMemberAccessor
{
public:
    const hkClassMember &getClassMember() const;
    void *getAddress() const;
    void *&asPointer(int) const;
    hkBool &asBool(int) const;
    hkHalf &asHalf(int) const;
    unsigned int &asUint32(int) const;
    short &asInt16(int) const;
    hkClassMemberAccessor member(const char *) const;
    hkClassAccessor object() const;

    void *m_address;   // 0x0
    const hkClassMember *m_member;   // 0x8
};   // 0x10
