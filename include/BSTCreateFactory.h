// BSTCreateFactory.h: BSTDerivedCreator<DerivedType, BaseType>, which makes and destroys the objects of one class for a factory that
// knows only their base. One definition for all its types. IBSTCreator, its base, is in shared/IBSTCreator.h.
// src: PC_PDB_2019 (the type records: base, members, methods and their parameters; the original file: bssystem/bstcreatefactory.h)
#pragma once
#include "f4_common.h"
#include "shared/IBSTCreator.h"

template<class DerivedType, class BaseType> struct BSTDerivedCreator : public IBSTCreator<BaseType>
{
    virtual BaseType* Create() const;   // BSTCreateFactory.inl: the derived class has to be complete
    virtual void Destroy(const BaseType* apCreatedObject) const { delete apCreatedObject; }
};
