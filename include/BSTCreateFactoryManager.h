// BSTCreateFactoryManager.h: BSTCreateFactoryManager<K, BaseType, iSize>, the factories that make objects of classes with one base, and
// AutoRegisterCreator<DerivedType, ManagerType>, the factory of one such class, which registers itself. One definition each.
// src: PC_PDB_2019 (the type records: bases, methods and their parameters; the original file: bssystem/bstcreatefactory.h). The
// typedef is a name of this project.
#pragma once
#include "f4_common.h"
#include "BSTCreateFactory.inl"
#include "BSTFactory.h"

template<class K, class T, int iSize> class BSTCreateFactoryManager : public BSTFactoryManager<K, IBSTCreator<T>, iSize, BSTSingletonImplicit>
{
public:
    typedef T BaseType;

    static T* Create(const K& arIdentifier);
    static void Destroy(const K& arIdentifier, const T* apObject);
};

template<class DerivedType, class ManagerType>
struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<DerivedType, typename ManagerType::BaseType>, ManagerType>
{
    AutoRegisterCreator(const typename ManagerType::KeyType& aIdentifier)
        : AutoRegisterFactory<BSTDerivedCreator<DerivedType, typename ManagerType::BaseType>, ManagerType>(aIdentifier) {}
};
