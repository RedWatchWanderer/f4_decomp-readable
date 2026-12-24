// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cfloat>
#include <intrin.h>
#include <cmath>
#include "Actor.h"

// @f4 0x1410afa50
namespace ns_CombatUtilities_FindAngleOfProjectile_float_float_float_float_bool {
extern const float DEG_45_CombatUtilities;

// addr: 0x1410afa50
// src: public symbol PC_PDB_2019 0x1410afa50
// CombatUtilities::FindAngleOfProjectile
float CombatUtilities_FindAngleOfProjectile_float_float_float_float_bool(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot)
{
    float speedSq = afSpeed * afSpeed;
    float gx = afDeltaXY * afGravity;
    float discriminant = speedSq * speedSq - (afDeltaZ * 2.0f * (afSpeed * afSpeed) + gx * afDeltaXY) * afGravity;
    if (discriminant > 0.0f)
    {
        float root = sqrtf(discriminant);
        float inv = 1.0f / gx;
        float lowSlope = (speedSq - root) * inv;
        float highSlope = (root + speedSq) * inv;
        float slope;
        if (abLargeRoot)
            slope = lowSlope > highSlope ? lowSlope : highSlope;
        else
            slope = lowSlope < highSlope ? lowSlope : highSlope;
        return atanf(slope);
    }
    return DEG_45_CombatUtilities;
}
}   // namespace ns_CombatUtilities_FindAngleOfProjectile_float_float_float_float_bool

// @f4 0x1410afb10
namespace ns_CombatUtilities_FindAngleOfProjectile_NiPoint3_float_float_bool {
extern "C" {
extern float CombatUtilities_fWorldGravity;
float CombatUtilities_FindAngleOfProjectile_float_float_float_float_bool(float length, float height, float angle, float scale, bool flag);
}

struct FloatVector3 {
    float x;
    float y;
    float z;
};

void CombatUtilities_FindAngleOfProjectile_NiPoint3_float_float_bool(FloatVector3* vec, float angle, float scale, bool flag)
{
    float y = vec->y;
    float x = vec->x;
    float z = vec->z;
    vec->z = 0.0f;
    float length = sqrtf(x * x + y * y);
    CombatUtilities_FindAngleOfProjectile_float_float_float_float_bool(length, z, angle, CombatUtilities_fWorldGravity * scale, flag);
}
}   // namespace ns_CombatUtilities_FindAngleOfProjectile_NiPoint3_float_float_bool

// @f4 0x1410afc50
namespace ns_CombatUtilities_ComputeProjectileTime_BGSProjectile_NiPoint3_NiPoint3_bool_float {
class NiPoint3
{
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3 operator-(const NiPoint3& arPoint) const
    {
        return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z);
    }

    float Length() const { return sqrtf(x * x + y * y + z * z); }

    float x;
    float y;
    float z;
};

// Projectile record data; field names are guesses.
class BGSProjectileData
{
public:
    uint32_t uiFlags;  // 0x00
    float fGravity;    // 0x04
};

// Base classes from the pdb layout; only their sizes matter here.
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;      // 0x08 SourceFiles (TESFileContainer), not used here
    uint32_t iFormFlags;       // 0x10
    uint32_t iFormID;          // 0x14
    uint16_t sInGameFormFlags; // 0x18
    uint8_t cFormType;         // 0x1A
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;  // 0x20 BoundData, layout not needed here
    uint64_t uiUnknown28;  // 0x28 BoundData, layout not needed here
    uint64_t uiUnknown30;  // 0x30 ObjectTemplate, layout not needed here
    uint64_t uiUnknown38;  // 0x38 ObjectTemplate, layout not needed here
    uint64_t uiUnknown40;  // 0x40 ObjectTemplate, layout not needed here
    uint64_t uiUnknown48;  // 0x48 ObjectTemplate, layout not needed here
    uint64_t uiUnknown50;  // 0x50 PreviewTransform, layout not needed here
    uint64_t uiUnknown58;  // 0x58 PreviewTransform, layout not needed here
    uint64_t uiUnknown60;  // 0x60 SoundTagComponent, layout not needed here
};

class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;  // 0x08 a BSFixedString in the game; name is a guess
};

class TESModel : public BaseFormComponent
{
public:
    const char* cModel;             // 0x08 a BSFixedString in the game
    void* pTexturesA;               // 0x10
    void* pMaterialsA;              // 0x18
    uint32_t* pAddonsA;             // 0x20
    uint8_t uiNumTextures;          // 0x28
    uint8_t uiNumTexturesSRGB;      // 0x29
    uint8_t uiNumAddons;            // 0x2A
    uint8_t NumMaterials;           // 0x2B
    uint8_t cFlags;                 // 0x2C
};

class BGSPreloadable : public BaseFormComponent
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void* pData;  // 0x08 DestructibleObjectData*
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm
{
public:
    // Bit 17 forces a gravity of 1 (flag meaning unknown).
    bool IsFlag17Set() const { return (Data.uiFlags >> 17) & 1; }
    float GetGravity() const { return IsFlag17Set() ? 1.0f : Data.fGravity; }

    BGSProjectileData Data;  // 0xC0
};

extern SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult;
extern float CombatUtilities_fWorldGravity;  // gravity scale (meaning guessed)
extern const float DEG_45_CombatUtilities;  // DEG_45 (45 degrees in radians), not bound in the symbol map

class CombatUtilities
{
public:
    static float FindAngleOfProjectile(float afDistance, float afHeight, float afSpeed, float afGravity, bool abHighArc)
    {
        float fAngle = DEG_45_CombatUtilities;
        float fSpeedSqr = afSpeed * afSpeed;
        float fRoot = fSpeedSqr * fSpeedSqr - afGravity * (afGravity * afDistance * afDistance + 2.0f * afHeight * fSpeedSqr);
        if (fRoot > 0.0f)
        {
            fRoot = sqrtf(fRoot);
            float fInverse = 1.0f / (afGravity * afDistance);
            float fLow = (fSpeedSqr - fRoot) * fInverse;
            float fHigh = (fSpeedSqr + fRoot) * fInverse;
            float fTangent;
            if (abHighArc)
                fTangent = fLow > fHigh ? fLow : fHigh;
            else
                fTangent = fLow < fHigh ? fLow : fHigh;
            fAngle = atanf(fTangent);
        }
        return fAngle;
    }

    static float ComputeProjectileTime(BGSProjectile* apProjectile, NiPoint3 aStartPoint, NiPoint3 aTargetedPoint,
                                       bool abHighArc, float afSpeed);
};

// src: PC_PDB_2019 0x1410afc50
float CombatUtilities::ComputeProjectileTime(BGSProjectile* apProjectile, NiPoint3 aStartPoint,
                                             NiPoint3 aTargetedPoint, bool abHighArc, float afSpeed)
{
    NiPoint3 delta = aStartPoint - aTargetedPoint;
    if (apProjectile->GetGravity() == 0.0f)
        return delta.Length() / afSpeed;

    if (abHighArc && afSpeed == 0.0f)
        afSpeed *= fGrenadeHighArcSpeedMult.uValue.f;

    float fHeight = delta.z;
    float fDistance = sqrtf(delta.x * delta.x + delta.y * delta.y);
    float fAngle = FindAngleOfProjectile(fDistance, fHeight, afSpeed, apProjectile->GetGravity() * CombatUtilities_fWorldGravity, false);
    return fDistance / (cosf(fAngle) * afSpeed);
}
}   // namespace ns_CombatUtilities_ComputeProjectileTime_BGSProjectile_NiPoint3_NiPoint3_bool_float

// @f4 0x1410afde0
namespace ns_CombatUtilities_GetProjectileMaximumRange {
// src: PC_PDB_2019 (BGSProjectileData, reduced). Flag and type bits from the PRJ record layout (modding community):
// bit 0 = hitscan; the projectile type sits in bits 16-22 (lobber = 0x20000, flamethrower = 0x80000).
struct BGSProjectileData
{
    bool IsHitscan() const { return (uiFlags & 1) != 0; }
    unsigned int GetType() const { return uiFlags & 0x7f0000; }
    bool IsLobber() const { return (uiFlags >> 17) & 1; }

    unsigned int uiFlags;   // 00
    float fGravity;         // 04
    float fSpeed;           // 08
    float fRange;           // 0c
};

class BGSProjectile
{
public:
    char unk00[0xc0];
    BGSProjectileData Data;  // c0
};

extern float real_3f800000;
extern float CombatUtilities_fWorldGravity;

class CombatUtilities
{
public:
    static float GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed);
};

// src: PC_PDB_2019 0x1410afde0
float CombatUtilities::GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed)
{
    float fRange = apProjectile->Data.fRange;
    if (!apProjectile->Data.IsHitscan() && apProjectile->Data.GetType() != 0x80000)
    {
        float fGravity;
        if (apProjectile->Data.IsLobber())
            fGravity = real_3f800000;
        else
        {
            fGravity = apProjectile->Data.fGravity;
            if (fGravity <= 0.0f)
                return fRange;
        }
        fGravity *= CombatUtilities_fWorldGravity;
        if (afProjectileSpeed == 0.0f)
            afProjectileSpeed = apProjectile->Data.fSpeed;
        return afProjectileSpeed * afProjectileSpeed / fGravity;
    }
    return fRange;
}
}   // namespace ns_CombatUtilities_GetProjectileMaximumRange

// @f4 0x1410b67d0
namespace ns_CombatUtilities_CalculateAnticipatedDistance {
// Reasoned: the square root of the squared length (CombatUtilities_CalculateAnticipatedDistanceSquared).
struct CombatUtilities_CalculateAnticipatedDistance_Vector
{
    float CombatUtilities_CalculateAnticipatedDistanceSquared() const; // squared length
    float CombatUtilities_CalculateAnticipatedDistance() const;
};

float CombatUtilities_CalculateAnticipatedDistance_Vector::CombatUtilities_CalculateAnticipatedDistance() const
{
    return sqrtf(CombatUtilities_CalculateAnticipatedDistanceSquared());
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedDistance

// @f4 0x1410b67f0
namespace ns_CombatUtilities_CalculateAnticipatedDistanceSquared {
class BSHandleRefObject : public NiRefObject
{
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

enum
{
    kFormType_ACHR = 0x41   // name guess: the form type of an actor reference
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class ExtraDataList;
class BGSInventoryList;
class LOADED_REF_DATA;
class TESObjectCELL;
class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* pPtr;
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class Actor : public TESObjectREFR
{
};

extern SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime;

// CalculateAnticipatedPathLocation (pdb name); not bound in the symbol map.
bool CalculateAnticipatedPathLocation_CombatUtilities(Actor* apActor, float afTime, NiPoint3& arLocation);

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime);
};

// Same unit as the target (symbol map 0x1410b2710); its body is inlined into the target.
// This form compiles alone to the same bytes as the game copy.
inline void CombatUtilities::CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation)
{
    if (afTime < fCombatAnticipatedLocationMinTime.uValue.f)
    {
        arLocation = apRef->data.Location;
    }
    else
    {
        Actor* pActor = apRef->cFormType == kFormType_ACHR ? static_cast<Actor*>(apRef) : 0;
        if (!CalculateAnticipatedPathLocation_CombatUtilities(pActor, afTime, arLocation))
            CalculateAnticipatedLocationSimple(apRef, afTime, arLocation);
    }
}

// src: PC_PDB_2019 0x1410b67f0
float CombatUtilities::CalculateAnticipatedDistanceSquared(TESObjectREFR* apRef1, TESObjectREFR* apRef2, float afTime)
{
    float fResult = 0.0f;
    if (apRef1 && apRef2)
    {
        NiPoint3 anticipatedLocation1;
        NiPoint3 anticipatedLocation2;
        CalculateAnticipatedLocation(apRef1, afTime, anticipatedLocation1);
        CalculateAnticipatedLocation(apRef2, afTime, anticipatedLocation2);

        float fDeltaX = anticipatedLocation1.x - anticipatedLocation2.x;
        float fDeltaY = anticipatedLocation1.y - anticipatedLocation2.y;
        float fDeltaZ = anticipatedLocation1.z - anticipatedLocation2.z;
        fResult = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
    }
    return fResult;
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedDistanceSquared

// @f4 0x1410b6b90
namespace ns_CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3 {
struct PathPoint {
  float x, y, z;
  PathPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  PathPoint(const PathPoint &p) : x(p.x), y(p.y), z(p.z) {}
  PathPoint operator-(const PathPoint &p) const {
    return PathPoint(x - p.x, y - p.y, z - p.z);
  }
  float squaredLength() const { return x * x + y * y + z * z; }
};
struct PathActor;
struct PathSetting {
  const void *vtable;
  float value;
  const char *name;
};
// src: STRING "fCombatPathingHeightOffsetMult",
// "fCombatPathingFloatHeightOffset"
extern const PathSetting fCombatPathingHeightOffsetMult_2, fCombatPathingFloatHeightOffset_2;
extern const PathPoint NiPoint3_ZERO_2;
extern float Actor_GetFloatHeight(PathActor *);
extern bool Actor_IsOnCeiling(PathActor *);
extern float Actor_GetHeight(PathActor *);

float CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3(PathActor *first, const PathPoint &p, PathActor *second,
                    const PathPoint &q) {
  PathPoint a =
      p - (Actor_GetFloatHeight(first) > 0.0f
               ? PathPoint(0, 0, fCombatPathingFloatHeightOffset_2.value)
               : (Actor_IsOnCeiling(first) ? PathPoint(0, 0, Actor_GetHeight(first))
                                       : NiPoint3_ZERO_2));
  PathPoint b =
      q - (Actor_GetFloatHeight(second) > 0.0f
               ? PathPoint(0, 0, fCombatPathingFloatHeightOffset_2.value)
               : (Actor_IsOnCeiling(second) ? PathPoint(0, 0, Actor_GetHeight(second))
                                        : NiPoint3_ZERO_2));
  float secondHeight = Actor_GetHeight(second);
  float firstHeight = Actor_GetHeight(first);

  PathPoint delta = a - b;

  if (a.z + firstHeight < b.z)
    delta.z = b.z - a.z - firstHeight;
  else if (b.z + secondHeight < a.z)
    delta.z = a.z - b.z - secondHeight;
  else
    delta.z = 0.0f;
  delta.z = delta.z * fCombatPathingHeightOffsetMult_2.value;
  return delta.squaredLength();
}
}   // namespace ns_CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3

// @f4 0x1410b7600
namespace ns_CombatUtilities_CalculateVelocityAngle {
class NiPoint3 {
public:
    float x, y, z;
    float GetUnclampedZAngleFromVector() const;
};

float GetAngleDelta(float a, float b);

class TESObjectREFR {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void GetVelocity(NiPoint3& arVelocity);  // vtable +0x560
    char pad[0xc8];
    NiPoint3 position;  // 0xd0
};

class CombatUtilities {
public:
    static float CalculateVelocityAngle(TESObjectREFR* apRef, NiPoint3 const& arLocation);
};

// src: PC_PDB_2019 0x1410b7600
float CombatUtilities::CalculateVelocityAngle(TESObjectREFR* apRef, NiPoint3 const& arLocation)
{
    float angle = -FLT_MAX;
    if (apRef != 0) {
        NiPoint3 velocity;
        NiPoint3 locationVec;
        apRef->GetVelocity(velocity);
        if (velocity.y * velocity.y + velocity.x * velocity.x > 9.99999905104687e-9f) {
            locationVec.x = arLocation.x - apRef->position.x;
            locationVec.y = arLocation.y - apRef->position.y;
            locationVec.z = arLocation.z - apRef->position.z;
            float velocityAngle = velocity.GetUnclampedZAngleFromVector();
            float locationAngle = (locationVec.x == 0.0f && locationVec.y == 0.0f)
                ? velocityAngle : locationVec.GetUnclampedZAngleFromVector();
            float delta = GetAngleDelta(locationAngle, velocityAngle);
            angle = delta < 0.0f ? -delta : delta;
        }
    }
    return angle;
}
}   // namespace ns_CombatUtilities_CalculateVelocityAngle

// @f4 0x1410b7a30
namespace ns_CombatUtilities_CalculateItemRanges {
class Actor;
enum FormType {
  kENCH = 24,
  kSPEL = 25,
  kSCRL = 26,
  kARMO = 29,
  kLIGH = 34,
  kWEAP = 43,
  kAMMO = 44,
  kSHOU = 123
};
class TESForm {
public:
  char formState[0x1a];
  unsigned char cFormType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
class TESAmmo;
class TESObjectWEAP {
public:
  struct InstanceData : TBO_InstanceData {
    char settings[0x68 - 16];
    TESForm *pAmmo;
    char projectileSettings[0xc8 - 0x70];
    float fSpeed;
    char ranges[8];
    float fMaxRange;
    char falloff[8];
    float fOutOfRangeDamageMult;
    char tuning[0x137 - 0xe4];
    signed char eType;
  };
  char objectData[0xd0];
  TESForm *enchantment;
  char formFields[0x198 - 0xd8];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(TESForm *p, TBO_InstanceData *d)
      : BGSObjectInstance(p, d) {}
  T *object() const { return reinterpret_cast<T *>(pObject); }
  typename T::InstanceData *data() const {
    return static_cast<typename T::InstanceData *>(spInstanceData);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> BGSObjectInstanceWeapon;
class BGSExplosion {
public:
  char data[0x128];
  float radius;
};
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned flags;
  float gravity, speed;
  char collision[0xe8 - 0xcc];
  BGSExplosion *explosion;
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
};
class MagicItem {
public:
  typedef TBO_InstanceData InstanceData;
  struct Methods {
    void *forms[0x358 / 8];
    int (*GetDelivery)(MagicItem *);
  } *methods;
};
class EffectSetting {
public:
  char formData[0xe0];
  BGSProjectile *projectile;
};
class SpellItem : public TESForm {};
class TESShout {
public:
  enum VariationID { First, Second, Third };
  VariationID GetHighestVariation() const;
  SpellItem *GetHighestVariationSpell() const {
    VariationID index = GetHighestVariation();
    const Variation &variation = pVariationsA[index];
    return variation.spell;
  }
  char formData[0x68];
  struct Variation {
    void *word;
    SpellItem *spell;
    float recovery;
  } pVariationsA[3];
};
extern float CombatUtilities_GetWeaponReach(Actor *, const BGSObjectInstanceWeapon &) throw();
extern BGSProjectile *
TESObjectWEAP_GetProjectile(const TESObjectWEAP *, const TESAmmo *,
              const TESObjectWEAP::InstanceData *) throw();
extern float CombatFormulas_GetArrowWeaponSpeedMult(float) throw();
extern float TESObjectREFR_GetScale(const Actor *) throw();
extern float CombatFormulas_CalcWeaponReach(float) throw();
extern EffectSetting *MagicItem_GetAVEffect(MagicItem *) throw();
extern float CombatUtilities_GetProjectileMaximumRange(BGSProjectile *, float) throw();

extern const CombatRange CombatRange_ZERO;
extern float fCombatMaximumRange_uValue_str, fCombatProjectileGrenadeMaxRangeMult_uValue_str, fCombatProjectileMaxRangeMult_uValue_str, fCombatMaximumProjectileRange_uValue_str,
    fCombatRangedDistance_uValue_str, fCombatRangedMinimumRange_uValue_str, fCombatRangeSize_uValue_str;
class CombatUtilities {
public:
  static void CalculateItemRanges(Actor *, const BGSObjectInstance &,
                                  CombatRange &, TESForm *) throw();
};
// src: PC_PDB_2019 0x1410b7a30
void CombatUtilities::CalculateItemRanges(Actor *apAttacker,
                                          const BGSObjectInstance &arItem,
                                          CombatRange &arRange,
                                          TESForm *apSecondaryItem) throw() {
  arRange = CombatRange_ZERO;
  BGSProjectile *projectile = 0;
  float speed = 0.f;
  TESForm *item = arItem.pObject;
  if (!item)
    arRange.fMaxRange =
        CombatUtilities_GetWeaponReach(apAttacker, BGSObjectInstanceWeapon(0, 0));
  else
    switch (static_cast<int>(item->cFormType)) {
    case kWEAP: {
      BGSObjectInstanceWeapon weapon(item, arItem.spInstanceData);
      signed char type = weapon.object()->WeaponData.eType;
      if (static_cast<unsigned>(type + 1) <= 7)
        arRange.fMaxRange = CombatUtilities_GetWeaponReach(apAttacker, weapon);
      else if ((type == 7 || type == 9) ||
               static_cast<unsigned char>(type - 10) <= 1) {
        if (!apSecondaryItem)
          apSecondaryItem = weapon.data() ? weapon.data()->pAmmo
                                          : weapon.object()->WeaponData.pAmmo;
        TESAmmo *ammo = apSecondaryItem && apSecondaryItem->cFormType == kAMMO
                            ? reinterpret_cast<TESAmmo *>(apSecondaryItem)
                            : 0;
        projectile = TESObjectWEAP_GetProjectile(weapon.object(), ammo, weapon.data());
        float mult =
            weapon.object()->WeaponData.eType == 7
                ? (weapon.data()
                       ? CombatFormulas_GetArrowWeaponSpeedMult(weapon.data()->fSpeed)
                       : CombatFormulas_GetArrowWeaponSpeedMult(weapon.object()->WeaponData.fSpeed))
                : 1.f;
        speed = projectile ? mult * projectile->speed : 0.f;
        if ((weapon.data()
                 ? weapon.data()->fOutOfRangeDamageMult
                 : weapon.object()->WeaponData.fOutOfRangeDamageMult) <= 0.f)
          arRange.fMaxRange = weapon.data()
                                  ? weapon.data()->fMaxRange
                                  : weapon.object()->WeaponData.fMaxRange;
      } else if (type == 8 && weapon.object()->enchantment)
        CalculateItemRanges(
            apAttacker,
            BGSObjectInstanceT<MagicItem>(weapon.object()->enchantment, 0),
            arRange, 0);
      break;
    }
    case kARMO:
    case kLIGH:
      arRange.fMaxRange = TESObjectREFR_GetScale(apAttacker) * CombatFormulas_CalcWeaponReach(1.f);
      break;
    case kENCH:
    case kSPEL:
    case kSCRL: {
      MagicItem *magic = reinterpret_cast<MagicItem *>(item);
      switch (magic->methods->GetDelivery(magic)) {
      case 2:
        projectile = MagicItem_GetAVEffect(magic)->projectile;
        break;
      case 3:
      case 4:
        arRange.fMaxRange = fCombatMaximumRange_uValue_str;
        break;
      }
      break;
    }
    case kSHOU: {
      TESShout *shout = reinterpret_cast<TESShout *>(item);
      CalculateItemRanges(
          apAttacker,
          BGSObjectInstanceT<MagicItem>(shout->GetHighestVariationSpell(), 0),
          arRange, 0);
      break;
    }
    }
  if (projectile) {
    float range = CombatUtilities_GetProjectileMaximumRange(projectile, speed);
    arRange.fMaxRange = arRange.fMaxRange > 0 && arRange.fMaxRange < range
                            ? arRange.fMaxRange
                            : range;
    float adjusted =
        ((projectile->flags & 0x7f0000) == 0x20000 ? fCombatProjectileGrenadeMaxRangeMult_uValue_str
                                                   : fCombatProjectileMaxRangeMult_uValue_str) *
        arRange.fMaxRange;
    arRange.fMaxRange = adjusted < fCombatMaximumProjectileRange_uValue_str ? adjusted : fCombatMaximumProjectileRange_uValue_str;
    float minRange = arRange.fMaxRange > fCombatRangedDistance_uValue_str ? fCombatRangedMinimumRange_uValue_str : 0.f;
    arRange.fMinRange =
        arRange.fMinRange > minRange ? arRange.fMinRange : minRange;
    if (projectile->explosion) {
      float radius = projectile->explosion->radius;
      minRange = arRange.fMinRange > radius ? arRange.fMinRange : radius;
      arRange.fMinRange =
          minRange < arRange.fMaxRange ? minRange : arRange.fMaxRange;
    }
  }
  float limit = arRange.fMaxRange - fCombatRangeSize_uValue_str;
  limit = limit > 0.f ? limit : 0.f;
  arRange.fMinRange = arRange.fMinRange < limit ? arRange.fMinRange : limit;
}
}   // namespace ns_CombatUtilities_CalculateItemRanges

// @f4 0x1410b7ee0
namespace ns_CombatUtilities_CalculateItemAccurateRange {
extern "C" void CombatUtilities_CalculateItemRanges(void* self, void* a, void* out);
extern "C" float CombatAIFormulas_CalcRangedGunAccurateRange(void* self, void* a, void* b);
extern "C" float real_7f7fffff;

struct Cls {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x2cf - 0x1b];
    uint8_t unk2cf;
};

extern "C" float CombatUtilities_CalculateItemAccurateRange(Cls* self, void* a, void** b)
{
    void* local = nullptr;
    CombatUtilities_CalculateItemRanges(self, b, &local);
    float result;
    void* rax = *b;
    if (rax != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x1a) == 0x2b) {
        uint8_t v = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x2cf);
        uint8_t d = static_cast<uint8_t>(v - 7);
        if ((d & 0xfd) == 0) {
            result = CombatAIFormulas_CalcRangedGunAccurateRange(self, a, b);
            goto done;
        }
    }
    result = real_7f7fffff;
done:
    float xmm1 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(&local) + 4);
    if (xmm1 < result) {
        result = xmm1;
    }
    return result;
}
}   // namespace ns_CombatUtilities_CalculateItemAccurateRange

// @f4 0x1410b8640
namespace ns_CombatUtilities_CalculateMovementAngle {
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
    NiPoint2 operator-(const NiPoint2& other) const { return NiPoint2(x - other.x, y - other.y); }
    float Dot(const NiPoint2& other) const { return x * other.x + y * other.y; }
    float Length() const { return sqrtf(x * x + y * y); }
    void Unitize()
    {
        float length = Length();
        if (length > 1e-06f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
        }
    }
};

// src: reasoned name (angle at origin between the directions to the two points, in radians)
float AngleBetween2D(const NiPoint2& origin, const NiPoint2& first, const NiPoint2& second)
{
    NiPoint2 b = second - origin;
    NiPoint2 a = first - origin;
    a.Unitize();
    b.Unitize();
    float cosine = a.Dot(b);
    float clamped;
    if (cosine > 1.0f) {
        clamped = 1.0f;
    } else if (!(cosine >= -1.0f)) {
        clamped = -1.0f;
    } else {
        clamped = cosine;
    }
    return acosf(clamped);
}
}   // namespace ns_CombatUtilities_CalculateMovementAngle

// @f4 0x1410b8770
namespace ns_CombatUtilities_CheckMovementAngle_float_float {
extern "C" {
    extern float DEG_90_CombatUtilities;
    extern float real_40490fdb;
}

extern "C" bool CombatUtilities_CheckMovementAngle(float val1, float val2)
{
    float v0 = val1;
    if (v0 <= DEG_90_CombatUtilities)
    {
        if (val2 > v0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        float pi = real_40490fdb;
        float diff = pi - val2;
        if (v0 > diff)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}
}   // namespace ns_CombatUtilities_CheckMovementAngle_float_float

// @f4 0x1410b8990
namespace ns_CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float {
// addr: 0x1410b8990
// src: reasoned layout from PC_PDB_2019 0x1410b8990, CombatUtilities GetAimAnglesFromVector

extern const float NI_HALF_PI_CombatUtilities;
extern const float real_c0490fdb;
extern const float real_bf800000;
extern const float real_3f800000;
extern const float real_40c90fdb;

struct NiPoint3_1410b8990
{
    float x;
    float y;
    float z;
};

float NiPoint3_GetUnclampedZAngleFromVector(const NiPoint3_1410b8990& arVector);

void CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(const NiPoint3_1410b8990& arVector, float& arfHorizontalAngle, float& arfVerticalAngle)
{
    float fHorizontal = 0.0f;
    if (arVector.x != 0.0f || arVector.y != 0.0f)
        fHorizontal = NiPoint3_GetUnclampedZAngleFromVector(arVector);
    arfHorizontalAngle = fHorizontal;

    const float fZ = arVector.z;
    const float fSin = fZ / sqrtf(arVector.x * arVector.x + arVector.y * arVector.y + fZ * fZ);

    float fPitch;
    if (fSin > real_bf800000)
    {
        if (fSin < real_3f800000)
            fPitch = asinf(fSin);
        else
            fPitch = NI_HALF_PI_CombatUtilities;
    }
    else
    {
        fPitch = -NI_HALF_PI_CombatUtilities;
    }
    arfVerticalAngle = -fPitch;

    if (arfHorizontalAngle > 3.14159265f)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - real_c0490fdb, real_40c90fdb) - 3.14159265f;
    else if (arfHorizontalAngle < real_c0490fdb)
        arfHorizontalAngle = fmodf(arfHorizontalAngle - real_c0490fdb, real_40c90fdb) + 3.14159265f;
}
}   // namespace ns_CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float

// @f4 0x1410b8b10
namespace ns_CombatUtilities_CheckFiringArc {
extern "C" {
    float fmodf(float, float);
    extern float TWOPI_CombatUtilities;
    extern float DEG_360_CombatUtilities;
    extern const float real_40490fdb;
    extern const float real_c0490fdb;
}

void CombatUtilities_GetAngleToProjectedPoint(NiPoint3* result, const NiPoint3& a, const NiPoint3& b);

class CombatUtilities
{
public:
    static bool CheckFiringArc(const NiPoint3& arFireLocation, const NiPoint3& arTargetLocation,
                               float afHeading, float afMaxHorizontalAngle);
};

bool CombatUtilities::CheckFiringArc(const NiPoint3& arFireLocation, const NiPoint3& arTargetLocation,
                                     float afHeading, float afMaxHorizontalAngle) // src: PC_PDB_2019 0x1410b8b10
{
    bool result = true;
    if (afMaxHorizontalAngle < TWOPI_CombatUtilities)
    {
        NiPoint3 v14;
        v14.x = arTargetLocation.x;
        v14.y = arTargetLocation.y;
        v14.z = arTargetLocation.z;
        NiPoint3 v15;
        v15.x = arFireLocation.x;
        v15.y = arFireLocation.y;
        v15.z = arFireLocation.z;
        NiPoint3 rot;
        CombatUtilities_GetAngleToProjectedPoint(&rot, v15, v14);

        float angle = fmodf(rot.z, DEG_360_CombatUtilities);
        if (angle < 0.0f)
            angle += DEG_360_CombatUtilities;

        float diff = angle - afHeading;
        if (diff != 0.0f)
        {
            if (diff < 0.0f)
            {
                if (diff > real_c0490fdb)
                    diff = -diff;
                else
                    diff += TWOPI_CombatUtilities;
            }
            else
            {
                if (diff > real_40490fdb)
                    diff = TWOPI_CombatUtilities - diff;
            }
        }

        float absDiff = fabsf(diff);
        afMaxHorizontalAngle *= 0.5f;
        if (absDiff > afMaxHorizontalAngle)
            result = false;
    }
    return result;
}
}   // namespace ns_CombatUtilities_CheckFiringArc

// @f4 0x1410b98c0
namespace ns_CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount)) delete old;
    }
};
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
    BGSObjectInstance item;
    const class BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    class EquippedItemData* spData;
};
struct EquippedIterator {
    const EquippedItem* ptr;
    EquippedIterator(const EquippedItem* p) : ptr(p) {}
    bool operator!=(const EquippedIterator& that) const { return ptr != that.ptr; }
    void operator++() { ++ptr; }
    const EquippedItem& operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
    EquippedIterator begin() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data));
    }
    EquippedIterator end() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data) + size);
    }
};
class CombatRange { public: float fMinRange, fMaxRange;  };
class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance&) throw();
    static void CalculateItemRanges(Actor*,const BGSObjectInstance&,CombatRange&,TESForm*) throw();
    static bool IsActorUsingUnarmed(Actor*) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*) throw();
};
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*) throw();
extern const EquippedArray* AIProcess_GetEquippedItemArray(const AIProcess*) throw();
struct IsOffensive {
    bool operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::IsOffensiveItem(item);
    }
};
struct GetMaximumRange {
    Actor* const& actor;
    static float maximum(Actor* actor,const BGSObjectInstance& item) {
        CombatRange range = {0.0f, 0.0f};
        CombatUtilities::CalculateItemRanges(actor,item,range,0);
        return range.fMaxRange;
    }
    float operator()(const BGSObjectInstance& item) const {
        return maximum(actor, item);
    }
};
template<class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
    const ItemFunctor& arItemFunctor;
    const RangeFunctor& arRangeFunctor;
    float& frange;
    __forceinline void operator()(const EquippedItem& equipped) const {
        if (arItemFunctor(equipped.item)) {
            float itemRange = arRangeFunctor(equipped.item);
            frange = frange > itemRange ? frange : itemRange;
        }
    }
};

template<class Visitor> __forceinline void ForEachEquipped(AIProcess* process,const Visitor& visit) {
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
    const EquippedArray* items = AIProcess_GetEquippedItemArray(process);
    if (items) {
        for (const EquippedItem& item : *items) visit(item);
    }
}

// src: PC_PDB_2019 0x1410b98c0
template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor* apActor, Actor* apTarget, const ItemFunctor& arItemFunctor,
                          const RangeFunctor& arRangeFunctor) throw() {
    float frange = 0.0f;
    if (apActor && apActor->pCurrentProcess) {
        AIProcess* process = apActor->pCurrentProcess;
        EquippedRangeVisitor<ItemFunctor, RangeFunctor> visitor = { arItemFunctor, arRangeFunctor, frange };
        ForEachEquipped(process, visitor);
        CombatActor* actor = static_cast<CombatActor*>(apActor);
        if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) && CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}

template float CalculateActorRange(Actor*, Actor*, const IsOffensive&, const GetMaximumRange&) throw();
}   // namespace ns_CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f

// @f4 0x1410ba390
namespace ns_CalculateActorRange_lambda_855d791c_lambda_e8bcdb62 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *old = spInstanceData;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {
    char firingAndDamageData[0x110 - sizeof(TBO_InstanceData)];
    unsigned iFlags;
    bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
    char weaponStats[0x137 - 0x114];
    unsigned char eType;
  };
  char weaponComponents[0x198 - sizeof(TESForm)];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
  BGSObjectInstance item;
  const class BGSEquipSlot *pEquipSlot;
  unsigned EquipIndex;
  class EquippedItemData *spData;
};
struct EquippedIterator {
  const EquippedItem *ptr;
  EquippedIterator(const EquippedItem *p) : ptr(p) {}
  bool operator!=(const EquippedIterator &that) const {
    return ptr != that.ptr;
  }
  void operator++() { ++ptr; }
  const EquippedItem &operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
  EquippedIterator begin() const {
    return EquippedIterator(!size ? 0
                                  : static_cast<const EquippedItem *>(data));
  }
  EquippedIterator end() const {
    return EquippedIterator(
        !size ? 0 : static_cast<const EquippedItem *>(data) + size);
  }
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
};
class CombatUtilities {
public:
  static bool IsOffensiveItem(const BGSObjectInstance &) throw();
  static void CalculateItemRanges(Actor *, const BGSObjectInstance &,
                                  CombatRange &, TESForm *) throw();
  static bool IsActorUsingUnarmed(Actor *) throw();
  static float GetAttackerTargetExtents(const TESObjectREFR *,
                                        const TESObjectREFR *) throw();
};
extern BSSpinLock *AIProcess_GetEquippedItemArrayLock(const AIProcess *) throw();
extern const EquippedArray *AIProcess_GetEquippedItemArray(const AIProcess *) throw();
struct ItemFilter;
extern bool lambda_855d791c_operator_call(const ItemFilter *,
                          const BGSObjectInstance &) throw();
struct ItemFilter {
  bool Accept(const BGSObjectInstance &item) const {
    if (!CombatUtilities::IsOffensiveItem(item))
      return false;
    if (item.pObject->cFormType == 43) {
      const TESObjectWEAP *weapon =
          static_cast<const TESObjectWEAP *>(item.pObject);
      if (weapon->weaponData.eType == 10 || weapon->weaponData.eType == 11)
        return false;
      const TESObjectWEAP::InstanceData *instance =
          static_cast<const TESObjectWEAP::InstanceData *>(item.spInstanceData);
      bool excluded =
          instance ? instance->TestFlag(23) : weapon->weaponData.TestFlag(23);
      if (excluded)
        return false;
    }
    return true;
  }
  bool operator()(const BGSObjectInstance &item) const {
    return lambda_855d791c_operator_call(this, item);
  }
};
struct GetMaximumRange {
  Actor *const &actor;
  static float maximum(Actor *actor, const BGSObjectInstance &item) {
    CombatRange range = {0.0f, 0.0f};
    CombatUtilities::CalculateItemRanges(actor, item, range, 0);
    return range.fMaxRange;
  }
  float operator()(const BGSObjectInstance &item) const {
    return maximum(actor, item);
  }
};
template <class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
  const ItemFunctor &arItemFunctor;
  const RangeFunctor &arRangeFunctor;
  float &frange;
  __forceinline void operator()(const EquippedItem &equipped) const {
    if (arItemFunctor.Accept(equipped.item)) {
      float itemRange = arRangeFunctor(equipped.item);
      frange = frange > itemRange ? frange : itemRange;
    }
  }
};

template <class Visitor>
__forceinline void ForEachEquipped(AIProcess *process, const Visitor &visit) {
  BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
  const EquippedArray *items = AIProcess_GetEquippedItemArray(process);
  if (items) {
    for (const EquippedItem &item : *items)
      visit(item);
  }
}

// src: PC_PDB_2019 0x1410ba390
float CalculateActorRange(Actor *apActor, Actor *apTarget,
                          const ItemFilter &arItemFunctor,
                          const GetMaximumRange &arRangeFunctor) throw() {
  float frange = 0.0f;
  if (apActor && apActor->pCurrentProcess) {
    AIProcess *process = apActor->pCurrentProcess;
    EquippedRangeVisitor<ItemFilter, GetMaximumRange> visitor = {
        arItemFunctor, arRangeFunctor, frange};
    ForEachEquipped(process, visitor);
    CombatActor *actor = static_cast<CombatActor *>(apActor);
    if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) &&
        CombatUtilities::IsActorUsingUnarmed(apActor))
      frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
    if (frange > 0.0f)
      frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
  }
  return frange;
}
}   // namespace ns_CalculateActorRange_lambda_855d791c_lambda_e8bcdb62

// @f4 0x1410ba720
namespace ns_CalculateActorRange_lambda_275958fa_lambda_d3c7e972 {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount)) delete old;
    }
};
class TESObjectWEAP;
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class CombatActor : public Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const throw();
};
struct EquippedItem {
    BGSObjectInstance item;
    const class BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    class EquippedItemData* spData;
};
struct EquippedIterator {
    const EquippedItem* ptr;
    EquippedIterator(const EquippedItem* p) : ptr(p) {}
    bool operator!=(const EquippedIterator& that) const { return ptr != that.ptr; }
    void operator++() { ++ptr; }
    const EquippedItem& operator*() const { return *ptr; }
};
struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
    EquippedIterator begin() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data));
    }
    EquippedIterator end() const {
        return EquippedIterator(!size ? 0 : static_cast<const EquippedItem*>(data) + size);
    }
};
class CombatRange { public: float fMinRange, fMaxRange;  };
class CombatUtilities {
public:
    static void CalculateItemRanges(Actor*,const BGSObjectInstance&,CombatRange&,TESForm*) throw();
    static bool IsActorUsingUnarmed(Actor*) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*) throw();
};
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*) throw();
extern const EquippedArray* AIProcess_GetEquippedItemArray(const AIProcess*) throw();
struct ItemFilter;
extern bool lambda_275958fa_operator_call(const ItemFilter*, const BGSObjectInstance&) throw();
struct ItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return lambda_275958fa_operator_call(this, item);
    }
};
struct GetMaximumRange {
    Actor* const& actor;
    static float maximum(Actor* actor,const BGSObjectInstance& item) {
        CombatRange range = {0.0f, 0.0f};
        CombatUtilities::CalculateItemRanges(actor,item,range,0);
        return range.fMaxRange;
    }
    float operator()(const BGSObjectInstance& item) const {
        return maximum(actor, item);
    }
};
template<class ItemFunctor, class RangeFunctor> struct EquippedRangeVisitor {
    const ItemFunctor& arItemFunctor;
    const RangeFunctor& arRangeFunctor;
    float& frange;
    __forceinline void operator()(const EquippedItem& equipped) const {
        if (arItemFunctor(equipped.item)) {
            float itemRange = arRangeFunctor(equipped.item);
            frange = frange > itemRange ? frange : itemRange;
        }
    }
};

template<class Visitor> __forceinline void ForEachEquipped(AIProcess* process,const Visitor& visit) {
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
    const EquippedArray* items = AIProcess_GetEquippedItemArray(process);
    if (items) {
        for (const EquippedItem& item : *items) visit(item);
    }
}

// src: PC_PDB_2019 0x1410ba720
template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor* apActor, Actor* apTarget, const ItemFunctor& arItemFunctor,
                          const RangeFunctor& arRangeFunctor) throw() {
    float frange = 0.0f;
    if (apActor && apActor->pCurrentProcess) {
        AIProcess* process = apActor->pCurrentProcess;
        EquippedRangeVisitor<ItemFunctor, RangeFunctor> visitor = { arItemFunctor, arRangeFunctor, frange };
        ForEachEquipped(process, visitor);
        CombatActor* actor = static_cast<CombatActor*>(apActor);
        if (frange == 0 && arItemFunctor(actor->Actor_GetUnarmedWeapon()) && CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(actor->Actor_GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}

template float CalculateActorRange(Actor*, Actor*, const ItemFilter&, const GetMaximumRange&) throw();
}   // namespace ns_CalculateActorRange_lambda_275958fa_lambda_d3c7e972

// @f4 0x1410bb020
namespace ns_lambda_dc037346_operator_call {
typedef uint64_t code_t(...);

struct CombatRange
{
    float minRange; // +0x0
    float maxRange; // +0x4
};

struct LambdaClosure
{
    uint64_t field0; // +0x0
    uint64_t field8; // +0x8
    uint64_t field10; // +0x10

    uint64_t lambda_dc037346_operator_call(uint64_t apArg2);
};

void CombatUtilities_CalculateItemRanges(uint64_t actor, uint64_t item, CombatRange* range, void* form);
extern "C" uint64_t CombatUtilities_IsOffensiveItem(uint64_t);

uint64_t LambdaClosure::lambda_dc037346_operator_call(uint64_t apArg2)
{
    LambdaClosure& self = *this;
    char enabled = (char)CombatUtilities_IsOffensiveItem(apArg2);
    if (enabled != 0) {
        uint64_t* __restrict actorPtr = ((uint64_t**)self.field8)[0];
        __declspec(align(8)) uint64_t rangeBits = 0;
        CombatUtilities_CalculateItemRanges(*(0 + actorPtr), apArg2, (CombatRange*)&rangeBits, 0);
        float value = *(float*)self.field10;
        float limit = *(float*)((uint8_t*)&rangeBits + 4);
        if (value <= limit) {
            value = limit;
        }
        *(float*)self.field10 = value;
    }
    return 1;
}
}   // namespace ns_lambda_dc037346_operator_call

// @f4 0x1410bb320
namespace ns_lambda_a33a0595_operator_call {
typedef uint64_t code_t(...);

struct CombatRange
{
    float minRange; // +0x0
    float maxRange; // +0x4
};

struct LambdaClosure
{
    uint64_t field0; // +0x0
    uint64_t field8; // +0x8
    uint64_t field10; // +0x10

    uint64_t lambda_a33a0595_operator_call(uint64_t apArg2);
};

void CombatUtilities_CalculateItemRanges(uint64_t actor, uint64_t item, CombatRange* range, void* form);
uint64_t lambda_275958fa_operator_call(uint64_t);

uint64_t LambdaClosure::lambda_a33a0595_operator_call(uint64_t apArg2)
{
    char enabled = (char)lambda_275958fa_operator_call(this->field0);
    if (enabled != 0) {
        uint64_t* __restrict actorPtr = ((uint64_t**)this->field8)[0];
        uint64_t rangeBits = 0;
        CombatUtilities_CalculateItemRanges(actorPtr[0], apArg2, (CombatRange*)&rangeBits, 0);
        float value = *(float*)this->field10;
        float limit = *(float*)((uint8_t*)&rangeBits + 4);
        if (value <= limit) {
            value = limit;
        }
        *(float*)this->field10 = value;
    }
    return 1;
}
}   // namespace ns_lambda_a33a0595_operator_call
