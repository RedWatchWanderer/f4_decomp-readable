// hkVtableClassRegistry: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkClass;

class hkVtableClassRegistry
{
public:
    virtual ~hkVtableClassRegistry();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void registerVtable(const void *, const hkClass *);
    virtual const hkClass *getClassFromVtable(const void *);
    virtual const hkClass *getClassFromVirtualInstance(const void *) const;
    virtual void getClasses(void *) const;   // hkArray<hkClass const *,hkContainerHeapAllocator> &
};
