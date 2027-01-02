// BSPointerHandleManager.h: BSPointerHandleManager<HandleT>, the table behind the engine's handles to objects (bsmain/bspointerhandlemanager.h).
// A handle holds the index of an entry and the age of it; the entry holds the object.
// Each source file that needs the table sets it up in two small start-up functions of its own; the line
//     template class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >;
// asks for them. They need #define BSREADWRITELOCK_SPECIAL_MEMBERS before the first #include (the constructor of the lock).
// src: PDB 1.10.155 (names, types and places)
#pragma once
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"

template <class HandleT> class BSPointerHandleManager
{
protected:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;            // 0x00
        NiPointer<BSHandleRefObject> spPointer;   // 0x08
    };

    static BSReadWriteLock HandleManagerLock;
    static Entry HandleEntries[0x200000];   // one for each index of 21 bits
};

template <class HandleT> BSReadWriteLock BSPointerHandleManager<HandleT>::HandleManagerLock;
template <class HandleT> typename BSPointerHandleManager<HandleT>::Entry BSPointerHandleManager<HandleT>::HandleEntries[0x200000];
