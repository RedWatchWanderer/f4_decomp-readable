// BSQueuedResourceCollection.h: BSQueuedResourceCollection<DB, N>, a queued task that waits for several files of one resource database
// (bsmain/BSQueuedResourceCollection.h). N handles have their place in the object itself.
// A file that needs the class has its own copy of the functions that the lambda expressions below become; the line
//     template class BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>;
// in a source file asks for them.
// src: PDB 1.10.155 (names, types, places and signatures)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSResourceEntryDB.h"
#include "shared/BSTSmallArray.h"
#include "types/BSQueuedResourceCollectionBase.h"

template <class DB, int N> class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename DB::HandleType HandleType;

    struct HandleEntry
    {
        HandleType Handle;        // 0x00
        BSFixedString Name;       // 0x08
        unsigned int NextBusy;    // 0x10: index of the next entry of the busy list
    };

protected:
    virtual unsigned int DoOnRequeue(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority)
    {
        return ProcessBusyHandles([=](const HandleType& aHandle) -> bool
        {
            DB::QInstance().Reschedule(aHandle, aeNewPriority);
            return false;
        });
    }

    virtual void DoForceLoad() { ForceLoad(); }

    void ForceLoad()
    {
        const auto force = [](const HandleType& aHandle) -> bool
        {
            DB::QInstance().Force(aHandle);
            return true;
        };
        ProcessBusyHandles(force);
        uiBusyCount = 0;
    }

    // Calls the functor with each handle whose file is not loaded yet, and takes a handle off the busy list when the answer is true.
    // Returns how many stay on the list.
    template <class Functor> unsigned int ProcessBusyHandles(const Functor& aFunctor);

    BSTSmallArray<HandleEntry, N> HandlesA;   // 0x88
    unsigned int BusyList;                    // index of the first entry of the busy list
};
