// hknpCollisionFilter: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkClass;
class hknpBody;
struct hknpBodyIdPair;
struct hknpQueryFilterData;
class hknpWorld;

class hknpCollisionFilter
{
public:
    // src: PC_PDB_2019
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER,
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(int, unsigned char) const;
    virtual bool isCollisionEnabled(int, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(int, unsigned int, unsigned int) const;   // hknpBodyId by value; hknpBodyId by value
    virtual bool isCollisionEnabled(int, bool, void *, void *) const;   // const hknpCollisionFilter::FilterInput &; const hknpCollisionFilter::FilterInput &
};
