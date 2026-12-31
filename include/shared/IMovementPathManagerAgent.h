#pragma once
#include "f4_common.h"

class BSFixedString;
struct MovementPathManagerAgentReturnData;
struct MovementPathManagerUpdateData;
class IMovementPathManagerAgent { public:     virtual ~IMovementPathManagerAgent();
    virtual const BSFixedString &GetPathManagerAgentType() const;
    virtual void SetNewPath(void *, void *);   // const BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> &; const BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount> &
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
    virtual void AddRestrictionsForRepath(void *);   // const BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> &
    virtual void OnPathComplete(void *);   // const BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> &
    virtual void ClearPath();
 };
