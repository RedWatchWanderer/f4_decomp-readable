// hkStringBuf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkStringBuf
{
public:
    void setLength(int);
    const char *cString() const;
    int getLength() const;
    int indexOf(const char *, int, int) const;
    int indexOf(char, int, int) const;
    int lastIndexOf(const char *, int, int) const;
    int lastIndexOf(char, int, int) const;
    unsigned int startsWith(const char *) const;
    unsigned int startsWithCase(const char *) const;
    unsigned int endsWith(const char *) const;
    void clear();
    void appendPrintf(const char *, ...);
    void chompStart(int);
    void chompEnd(int);
    void slice(int, int);
    void set(const char *, int);
    void append(const char *, int);
    unsigned int replace(const char *, const char *, int);
    unsigned int replace(char, char, int);
    void upperCase();

    __declspec(align(8)) uint8_t m_string[0x90];   // hkInplaceArray<char,128,hkContainerTempAllocator>, 0x0
};   // 0x90
