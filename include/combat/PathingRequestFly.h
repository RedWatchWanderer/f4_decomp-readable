// PathingRequestFly: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/PathingRequest.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class TESIdleForm;
class TESObjectREFR;

class PathingRequestFly : public PathingRequest
{
public:
    PathingRequestFly(const PathingRequestFly &);
    PathingRequestFly();
    PathingRequestFly &operator=(const PathingRequestFly &);
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    void SetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &);
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &QRef() const;
    void SetIdle(const TESIdleForm *);
    const TESIdleForm *QIdle() const;
    void SetIdleTargetSpeed(float);
    const float QIdleTargetSpeed() const;
    void SetUseHeightOffset(bool);
    const bool QUseHeightOffset() const;
    void SetHeightOffsetMin(float);
    const float QHeightOffsetMin() const;
    void SetHeightOffsetMax(float);
    const float QHeightOffsetMax() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRef;   // 0x140
    const TESIdleForm *pIdle;   // 0x148
    float fIdleTargetSpeed;   // 0x150
    float fHeightOffsetMin;   // 0x154
    float fHeightOffsetMax;   // 0x158
    bool bUseHeightOffset;   // 0x15c
};   // 0x160
