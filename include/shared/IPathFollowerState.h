#pragma once
#include "f4_common.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
struct ICheckEndReachedFunctorMapper;
class MovementPlannerAgentReturnDataSmallDelta;
struct MovementTweenerAgentOutputData;
struct PathFollowerStateUpdateData;
class IPathFollowerState {
public:
    // src: PC_PDB_2019
    enum PATH_FOLLOWER_STATE_RESULT
    {
        PATH_FOLLOWER_STATE_RESULT_CONTINUE,
        PATH_FOLLOWER_STATE_RESULT_DONE,
    };

    virtual ~IPathFollowerState();
    virtual int Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SaveGame(BSPathingStreamWrite &, const ICheckEndReachedFunctorMapper &) const;
    virtual void LoadGame(BSPathingStreamRead &, const ICheckEndReachedFunctorMapper &);
};
