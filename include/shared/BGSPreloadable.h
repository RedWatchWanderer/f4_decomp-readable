#pragma once
#include "f4_common.h"

class BaseFormComponent;
class QueuedFile;
class TBO_InstanceData;
class TESForm;
class BGSPreloadable
{
public:
    virtual ~BGSPreloadable();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *);
    virtual void CopyComponent(BaseFormComponent *, TESForm *);
    virtual void QueueModelsImpl(void *, int, QueuedFile *, const TBO_InstanceData *);   // BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &
};
