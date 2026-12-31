// nsInventory3DManager::NewInventoryMenuItemLoadTask: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSFixedString;

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask
{
public:
    virtual ~NewInventoryMenuItemLoadTask();
    virtual bool GetDescription(char *, unsigned int) const;
    virtual void Run();
    virtual void Finish();
    virtual void Cancel(int, void *);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(int);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush();
    virtual void DoClearHandles();
    virtual unsigned int DoOnRequeue(int, int);
    virtual unsigned int DoGetBusyHandleCount();
    virtual void DoForceLoad();
    virtual void OnErrorImpl(void *, const BSFixedString &, int);   // const BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSModelDB::DBTraits> > &
};
}   // namespace nsInventory3DManager
