// MovementControllerNullDataTracker: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/IMovementControllerDataTracker.h"
#include "BSTSingletonImplicit.h"

struct MovementUpdateDataSmallDelta;

class MovementControllerNullDataTracker : public IMovementControllerDataTracker, public BSTSingletonImplicit<MovementControllerNullDataTracker>
{
public:
    // virtual functions of this class in vftable order
    virtual ~MovementControllerNullDataTracker();
    virtual void TrackData(const MovementUpdateDataSmallDelta &);
    MovementControllerNullDataTracker();
};   // size 0x8

static_assert(sizeof(MovementControllerNullDataTracker) == 0x8, "sizeof(MovementControllerNullDataTracker)");
