// hkbUnloadedAnimationListener: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkClass;
class hkbAnimationBindingWithTriggers;
class hkbClipGenerator;
class hkbContext;

class hkbUnloadedAnimationListener
{
public:
    virtual ~hkbUnloadedAnimationListener();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual hkbAnimationBindingWithTriggers *getAnimationBinding(const hkbContext *, const hkbClipGenerator *);
};
