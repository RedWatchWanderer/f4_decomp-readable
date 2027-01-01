// BSTEventSource.inl: the member functions of BSTEventSource<T>, one definition for all of them (in the original: bscore/bstevent.h:126-250).
// Names and parameters of the members are those of the original type records (1.10.155); FindSink below is a helper of
// this file, the original's own helper for the search is not known. The bodies compile to the game's own copies.
#pragma once
#include "BSTEventSource.h"
#include "BSTArray.inl"

namespace BSTEventSourceHelpers
{
    // position of the sink in the list, or 0xffffffff
    template<class T> inline unsigned int FindSink(const BSTArray<T, BSTArrayHeapAllocator>& arSinks, const T& arSink)
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < arSinks.size && uiIndex == 0xffffffff; ++i)
        {
            if (arSinks[i] == arSink)
                uiIndex = i;
        }
        return uiIndex;
    }
}

#if defined(BSTEVENTSOURCE_SPECIAL_MEMBERS)
template<class T0> BSTEventSource<T0>::BSTEventSource() : cNotifying(0)
{
}

template<class T0> BSTEventSource<T0>::~BSTEventSource()
{
}
#endif

// Adds a sink; while a notification runs it waits in pPendingRegistersA.
template<class T0> void BSTEventSource<T0>::RegisterSink(BSTEventSink<T0>* apSink)
{
    using namespace BSTEventSourceHelpers;
    if (!apSink)
        return;
    mLock.Lock();
    if (cNotifying > 0)
    {
        if (FindSink(pPendingRegistersA, apSink) == 0xffffffff)
            pPendingRegistersA.Add(apSink);
    }
    else if (FindSink(pSinksA, apSink) == 0xffffffff)
    {
        pSinksA.Add(apSink);
    }
    unsigned int uiIndex = FindSink(pPendingUnregistersA, apSink);
    if (uiIndex != 0xffffffff)
        pPendingUnregistersA.RemoveFast(uiIndex, 1);
    mLock.Unlock();
}

// Removes a sink; while a notification runs it waits in pPendingUnregistersA.
template<class T0> void BSTEventSource<T0>::UnregisterSink(BSTEventSink<T0>* apSink)
{
    using namespace BSTEventSourceHelpers;
    if (!apSink)
        return;
    mLock.Lock();
    if (cNotifying > 0)
    {
        if (FindSink(pPendingUnregistersA, apSink) == 0xffffffff)
            pPendingUnregistersA.Add(apSink);
    }
    else
    {
        unsigned int uiSink = FindSink(pSinksA, apSink);
        if (uiSink != 0xffffffff)
            pSinksA.RemoveFast(uiSink, 1);
    }
    unsigned int uiIndex = FindSink(pPendingRegistersA, apSink);
    if (uiIndex != 0xffffffff)
        pPendingRegistersA.RemoveFast(uiIndex, 1);
    mLock.Unlock();
}

// Sends an event to every sink: first adds the sinks registered meanwhile, afterwards removes the ones unregistered meanwhile.
// A sink that does not return 0 ends the notification.
template<class T0> void BSTEventSource<T0>::Notify(const T0& arEvent)
{
    using namespace BSTEventSourceHelpers;
    mLock.Lock();
    if (!cNotifying && pPendingRegistersA.size)
    {
        for (BSTEventSink<T0>*& rpSink : pPendingRegistersA)
        {
            if (FindSink(pSinksA, rpSink) == 0xffffffff)
                pSinksA.Add(rpSink);
        }
        pPendingRegistersA.Clear(false);
    }
    ++cNotifying;
    for (BSTEventSink<T0>*& rpSink : pSinksA)
    {
        if (!pPendingUnregistersA.size || FindSink(pPendingUnregistersA, rpSink) == 0xffffffff)
        {
            if (rpSink->ProcessEvent(arEvent, this))
                break;
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size)
    {
        for (BSTEventSink<T0>*& rpSink : pPendingUnregistersA)
        {
            unsigned int uiIndex = FindSink(pSinksA, rpSink);
            if (uiIndex != 0xffffffff)
                pSinksA.RemoveFast(uiIndex, 1);
        }
        pPendingUnregistersA.Clear(false);
    }
    mLock.Unlock();
}
