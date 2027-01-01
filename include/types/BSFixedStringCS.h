// BSFixedStringCS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedStringCS
{
public:
#if defined(BSFIXEDSTRINGCS_SPECIAL_MEMBERS)
    // Opt-in, as in BSFixedString.h: with them every object constructs and destroys itself as in the game.
    BSFixedStringCS();   // 0x141b426a0
    BSFixedStringCS(const char* apString);   // 0x141b42740
    BSFixedStringCS(const BSFixedStringCS& arString);   // 0x141b42770
    BSFixedStringCS(BSFixedStringCS&& arString);   // 0x141b427c0
    ~BSFixedStringCS();   // 0x141b427e0
    BSFixedStringCS& operator=(const BSFixedStringCS& arString);   // 0x141b42850
    BSFixedStringCS& operator=(BSFixedStringCS&& arString);   // 0x141b428c0
#endif
    const char *QString() const;
    unsigned int QLength() const;
    static const BSFixedStringCS &QEmptyString();

    void *pData;   // BSStringPool::Entry *, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QEmpty() const;
};   // 0x8

// Equal strings share one entry of the pool, so the handles are compared. Opt-in, because some sources declare it themselves.
#if defined(BSFIXEDSTRINGCS_COMPARE_SPECIAL_MEMBERS)
inline bool operator==(const BSFixedStringCS& arLhs, const BSFixedStringCS& arRhs) { return arLhs.pData == arRhs.pData; }   // 0x1400d45c0
#endif
