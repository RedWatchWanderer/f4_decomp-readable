// MovementPostUpdateArbiter: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/IMovementDeltaStore.h"
#include "types/IMovementQueryDeltas.h"
#include "types/MovementArbiter.h"

class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;
class NiPoint3;

class MovementPostUpdateArbiter : public MovementArbiter, public IMovementQueryDeltas, public IMovementDeltaStore
{
public:
    struct StateData;

    MovementPostUpdateArbiter();
    virtual ~MovementPostUpdateArbiter();
    virtual const BSFixedString &GetPipelineStage() const;
    virtual const BSFixedString &GetArbiterType() const;
    static const BSFixedString &QClassArbiterType();
    virtual unsigned char GetArbiterSaveType() const;
    static unsigned char QClassArbiterSaveType();
    virtual void RegisterWithController(IMovementControllerRegisterInterface &);
    virtual void UnregisterWithController();
    virtual void Init(BSPathingStreamRead &);
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta &);
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
    virtual float GetMovementSpeed() const;
    virtual const NiPoint3 &GetMovementDirection() const;
    virtual const NiPoint3 &GetRotationSpeed() const;
    virtual void GetPredictedLocation(NiPoint3 &) const;
    virtual void StoreLastRequestedDelta(const NiPoint3 &);

    StateData State;   // 0x30
    NiPoint3 LastDeltaRequested;   // 0x90
    bool bLastDeltaRequestedStored;   // 0x9c
    IMovementControllerRegisterInterface *pRegisterInterface;   // 0xa0
};   // 0xb0
