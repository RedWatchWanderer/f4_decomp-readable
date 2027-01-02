// BSTFactory.h: BSTFactoryManager<K, FactoryType, iSize, Singleton>, the factories of one kind by their names, and
// AutoRegisterFactory<FactoryType, ManagerType>, a factory that registers itself with its manager when it is made. One definition each.
// src: PC_PDB_2019 (the type records: bases, members, methods and their parameters; the original file: bssystem/bstfactory.h). The
// typedefs are names of this project.
#pragma once
#include "f4_common.h"
#include "BSTStaticHashMap.h"

template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template<class K, class T, int iSize, template<class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<K, T, iSize, Singleton> >
{
public:
    typedef K KeyType;

    bool RegisterFactory(const K& arName, const T* apFactory) { return Factories.SetAt(arName, apFactory); }
    bool UnregisterFactory(const K& arName);
    const T* GetFactory(const K& arName);

private:
    BSTStaticHashMap<K, const T*, iSize> Factories;
};

template<class FactoryType, class ManagerType> class AutoRegisterFactory : public FactoryType
{
public:
    AutoRegisterFactory(const typename ManagerType::KeyType& aIdentifier) { ManagerType::QInstance().RegisterFactory(aIdentifier, this); }
};
