// BSPointerHandleManagerInterface.h: BSPointerHandleManagerInterface<T, Manager>, the handles of objects of class T.
// src: PC_PDB_2019 (the type records); the member functions are written out in the sources
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"

class HandleManager;

template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T* apObject);
    static void Destroy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& arHandle);
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& arHandle);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& arHandle, NiPointer<T>& arspObject);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& arHandle, NiPointer<T>& arspObject);
    static bool IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& arHandle);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> GetHandle(T* apObject);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> GetCurrentHandle(const T* apObject);
};
