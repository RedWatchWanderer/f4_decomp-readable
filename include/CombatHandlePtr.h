// CombatHandlePtr.h: CombatHandlePtr<T>, holds the object of a handle while it is used.
// src: PC_PDB_2019 (the type records: members and methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandleManagerInterface.h"

template<class T> class CombatHandlePtrProxy;

template<class T> class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy);
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> ahObject)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject;
    }
    CombatHandlePtr();
    T* operator=(T* apObject);
    operator T*() const { return pObject; }
    operator T&() const;
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};
