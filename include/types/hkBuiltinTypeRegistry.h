// hkBuiltinTypeRegistry: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkClass;
class hkClassNameRegistry;
class hkTypeInfo;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;

class hkBuiltinTypeRegistry
{
public:
    virtual ~hkBuiltinTypeRegistry();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual hkTypeInfoRegistry *getTypeInfoRegistry();
    virtual hkClassNameRegistry *getClassNameRegistry();
    virtual hkVtableClassRegistry *getVtableClassRegistry();
    virtual void addType(const hkTypeInfo *, const hkClass *);
    virtual void reinitialize();
};
