// hkClassMember: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkClassEnum;
class hkCustomAttributes;

struct hkVariant;
class hkClassMember
{
public:
    int getType() const;
    int getArrayType() const;
    int getArrayMemberSize() const;
    const hkClass *getClass() const;
    int getCstyleArraySize() const;
    int getOffset() const;

    const char *m_name;   // 0x0
    const hkClass *m_class;   // 0x8
    const hkClassEnum *m_enum;   // 0x10
    uint8_t m_type[0x1];   // hkEnum<enum hkClassMember::Type,unsigned char>, 0x18
    uint8_t m_subtype[0x1];   // hkEnum<enum hkClassMember::Type,unsigned char>, 0x19
    short m_cArraySize;   // 0x1a
    uint8_t m_flags[0x2];   // hkFlags<enum hkClassMember::FlagValues,unsigned short>, 0x1c
    unsigned short m_offset;   // 0x1e
    const hkCustomAttributes *m_attributes;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int getSizeInBytes() const;
    int getAlignment() const;
    int getTypeName(char *, int) const;
    const hkClass &getStructClass() const;
    const hkClassEnum &getEnumClass() const;
    const hkClassEnum &getEnumType() const;
    int getEnumValue(const void *) const;
    void setEnumValue(void *, int) const;
    const hkVariant *getAttribute(const char *) const;
    static int getTypeOf(const char *);
    static int getSubtypeOf(const char *);
};   // 0x28
