// PathingRequestFlyLand: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/PathingRequestFly.h"
#include "enums/LANDING_TYPE.h"
#include "NiPoint3.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiPoint3;
class TESObjectREFR;

class PathingRequestFlyLand : public PathingRequestFly
{
public:
    PathingRequestFlyLand(const PathingRequestFlyLand &);
    PathingRequestFlyLand();
    PathingRequestFlyLand &operator=(const PathingRequestFlyLand &);
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    void SetLandingRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> QLandingRef() const;
    void SetGroundLocation(const NiPoint3 &);
    const NiPoint3 &QGroundLocation() const;
    void SetLandingType(LANDING_TYPE);
    LANDING_TYPE QLandingType() const;
    void SetSearchParams(float, float);
    float QSearchRadius() const;
    float QSphereRadius() const;
    void SetSearchOverrideGoalAngle(bool);
    bool QSearchOverrideGoalAngle();
    void SetSearchMaxAttempts(unsigned short);
    unsigned short QSearchMaxAttempts() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hLandingRef;   // 0x160
    NiPoint3 GroundLocation;   // 0x164
    LANDING_TYPE eLandingType;   // 0x170
    float SearchRadius;   // 0x174
    float SphereRadius;   // 0x178
    unsigned short MaxSearchAttempts;   // 0x17c
    bool bSearchOverrideGoalAngle;   // 0x17e
};   // 0x180
