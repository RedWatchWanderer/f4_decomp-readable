// hkContentPredicate: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkVariant;

class hkContentPredicate
{
public:
    static hkContentPredicate *getListHead();
    static hkContentPredicate *findPredicate(unsigned short);
    bool applyPredicate(hkVariant) const;
    hkContentPredicate *getNext() const;

    uint8_t m_id[0x2];   // hkEnum<enum hkContentPredicate::PredicateIdEnum,unsigned short>, 0x0
    const char *m_predicateName;   // 0x8
    void *m_predicate;   // function *, 0x10
    hkContentPredicate *m_next;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void mergePredicateList(hkContentPredicate *);
};   // 0x20
