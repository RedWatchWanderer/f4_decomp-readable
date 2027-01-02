// BSTCreateFactory.inl: BSTDerivedCreator::Create, for which the derived class has to be complete
// src: PC_PDB_2019
#pragma once
#include "BSTCreateFactory.h"
#include "NewOverloads.h"

template<class DerivedType, class BaseType> BaseType* BSTDerivedCreator<DerivedType, BaseType>::Create() const { return new DerivedType; }
