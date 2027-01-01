// WorkbenchMenuBase: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class WorkbenchMenuBase : public GameMenuBase
{
public:
    // src: PC_PDB_2019
    enum HighlightMode
    {
        Highlight_ModMenu,
        Highlight_All,
        Highlight_World,
    };

    virtual ~WorkbenchMenuBase();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed(bool);
    virtual bool GetWorkbenchHasInventory() const;
    virtual void *QCurrentModChoiceData() const;   // returns const WorkbenchMenuBase::ModChoiceData *
    virtual void ShowBuildFailureMessage();
    virtual bool TryCreate();
};
