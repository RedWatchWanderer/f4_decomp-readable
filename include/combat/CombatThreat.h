// CombatThreat: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSPointerHandle.h"
#include "combat/CombatObject.h"
#include "shared/CombatFlagsT.h"
#include "NiPoint3.h"

class AITimeStamp;
class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometryConstructor;
class CombatThreatData;
class NiPoint3;
class TESObjectREFR;
namespace CombatMathUtilities { class Shape; }
namespace CombatMathUtilities { class GenericShape; }

class CombatThreat : public CombatObject
{
public:
    enum FLAGS
    {
        CONTINUOUS = 1,
        EXPIRING,
        PROJECTILE = 4,
    };

    CombatThreat();
    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    void SetInvalid();
    bool IsValid() const;
    bool Update();
    bool CheckDangerous(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>) const;
    bool CheckVelocityDirection(const NiPoint3 &) const;
    bool CheckCollision(Actor *, const NiPoint3 &, float, float) const;
    bool CheckCollision(const CombatMathUtilities::Shape &, float, float) const;
    const NiPoint3 &QThreatLocation() const;
    const NiPoint3 &QThreatLinearVelocity() const;
    float GetThreatSpeed() const;
    unsigned int QThreatID() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> QThreatRef() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> QOwner() const;
    float QRadius() const;
    float QDamage() const;
    float QLength() const;
    float QHeight() const;
    float QGravity() const;
    AITimeStamp QStartTime() const;
    AITimeStamp QEndTime() const;
    bool CheckActive(float, float) const;
    void GetThreatHeading(NiPoint3 &) const;
    float GetThreatHeading() const;
    void CreateDebugGeometry(BSGeometryConstructor &, bool) const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
protected:
    bool CreateCollisionShape(float, float, CombatMathUtilities::GenericShape &) const;
    void UpdateCachedLinearVelocity(TESObjectREFR *) const;
    virtual void Initialize(const CombatThreatData &);
    virtual bool CheckValid(TESObjectREFR *) const;
    virtual bool CheckExpired();
    virtual bool CheckDetection(const NiPoint3 &, float) const;
    virtual void CalculateLocationData(const TESObjectREFR *);
    virtual void CalculateCachedLinearVelocity(TESObjectREFR *) const;

public:
    unsigned int iThreatID;   // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hThreatRef;   // 0x14
    NiPoint3 ThreatLocation;   // 0x18
    NiPoint3 ThreatAngle;   // 0x24
    float fRadius;   // 0x30
    float fDamage;   // 0x34
    float fLength;   // 0x38
    float fHeight;   // 0x3c
    float fAngle;   // 0x40
    float fGravity;   // 0x44
    AITimeStamp fStartTimeStamp;   // 0x48
    AITimeStamp fEndTimeStamp;   // 0x4c
    CombatFlagsT<int> Flags;   // 0x50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hOwner;   // 0x54
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x58
    NiPoint3 CachedLinearVelocity;   // 0x5c
    AITimer CachedLinearVelocityTimer;   // 0x68
};   // 0x70
