// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x140d720c0
namespace ns_Actor_SetHeading_float {
// src: PC_PDB_2019 0x140d720c0
// Actor::SetHeading: gives the actor a new heading. The heading is accepted only
// when the actor's animation state allows a free turn and the movement
// controller is not already running an animation on the actor. The requested
// angle is wrapped into one full turn before it is handed to the reference.


// A game string handle: points at interned text.
class BSFixedString
{
public:
    const char* m_pData;    // 0x00
};

// A node of the animation graph.
class AnimNode
{
public:
    virtual ~AnimNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool IsPlaying();   // 0x20
};

// The movement of one actor: the animation graph node and the path it walks.
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void vf01();
    virtual void vf02();
    virtual AnimNode* GetNode(const BSFixedString& arName);   // 0x18
};

// The animation state of an actor. The state word packs the animation stage and
// the movement stage, four bits each.
class ActorState
{
public:
    virtual ~ActorState();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30();
    virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual int IsStateLocked();    // 0x120

    uint32_t m_uiState;             // 0x08 (0x130 in an Actor): packed stage words
};

// Every reference in the world: the placement and the rotation.
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void vf01();

    void SetAngleOnReferenceZ(float afAngle);

    char m_kReference[0x108];       // 0x08
};

// The target of the magic effects of a reference.
class MagicTarget
{
public:
    virtual ~MagicTarget();

    char m_kMagicTarget[0x10];      // 0x08
};

// A set of flags held in one word, read one bit at a time.
class ActorFlags
{
public:
    bool IsSet(uint32_t auiBit) const { return ((m_uiFlags >> auiBit) & 1) != 0; }

    uint32_t m_uiFlags;     // 0x00
};

// A creature or a person in the world.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    void SetHeading(float afAngle);

    char m_kActor[0x198];                           // 0x138
    ActorFlags m_uFlags;                            // 0x2d0
    char m_kActorTwo[0x44];                         // 0x2d4
    MovementControllerNPC* spMovementController;    // 0x318
};

extern "C" const float DEG_360_Actor;               // one full turn, in degrees
extern "C" BSFixedString IMovementMotionDrivenControl_TypeString;             // the name of the idle animation

void Actor::SetHeading(float afAngle)
{
    uint32_t uiStage = (m_uiState >> 17) & 0xF;

    // Only the free standing stages take a new heading directly; the other
    // stages need the animation state to release the actor first.
    if (!(uiStage == 0 || uiStage == 4 || uiStage == 7 || uiStage == 8))
    {
        if (uiStage != 6)
            return;
        if (IsStateLocked() == 0)
            return;
    }

    // While the movement controller is running an animation of its own, the
    // heading belongs to that animation.
    if (m_uFlags.IsSet(4)
        || (((m_uiState >> 21) & 0xF) != 0 && ((m_uiState >> 21) & 0xF) != 7))
    {
        MovementControllerNPC* pController = spMovementController;
        if (!pController)
            return;

        AnimNode* pNode = pController->GetNode(IMovementMotionDrivenControl_TypeString);
        if (!pNode)
            return;

        if (pNode->IsPlaying())
            return;
    }

    float fAngle = fmodf(afAngle, DEG_360_Actor);
    if (fAngle < 0.0f)
        fAngle += DEG_360_Actor;

    SetAngleOnReferenceZ(fAngle);
}
}   // namespace ns_Actor_SetHeading_float

// @f4 0x140d72190
namespace ns_Actor_SetHeading_TESObjectREFR {
// Actor_SetHeading_TESObjectREFR: turns the actor to face the target: takes the offset to the target and, when
// it is not straight up or down, sets the heading computed from it.

struct HeadingVector
{
    float x;
    float y;
    float z;
};

float NiPoint3_GetZAngleFromVector(HeadingVector* a_vector);

struct FacingActor
{
    void Actor_SetHeading_TESObjectREFR(const FacingActor* a_target);
    void Actor_SetHeading_float(float a_heading);

    unsigned char pad00[0xd0];
    __m128 position;
};

void FacingActor::Actor_SetHeading_TESObjectREFR(const FacingActor* a_target)
{
    __m128 offset = _mm_sub_ps(a_target->position, position);
    HeadingVector vector;
    vector.x = _mm_cvtss_f32(offset);
    vector.y = _mm_cvtss_f32(_mm_shuffle_ps(offset, offset, 0x55));
    vector.z = _mm_cvtss_f32(_mm_shuffle_ps(offset, offset, 0xaa));
    if (vector.x != 0.0f || vector.y != 0.0f) {
        Actor_SetHeading_float(NiPoint3_GetZAngleFromVector(&vector));
    }
}
}   // namespace ns_Actor_SetHeading_TESObjectREFR

// @f4 0x140d73430
namespace ns_Actor_CalculateIsFacingActor {
// src: PC_PDB_2019 0x140d73430 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)


// Private stand-ins until include/ has the types.

// NI_PI (src: PDB 1.10.155), a header constant of each unit
const float NI_PI = 3.1415926535897932f;

// TWOPI and RAD_TO_DEG (src: PDB 1.10.155), header constants of the unit, which the shared map does not name
extern const float TWOPI_Actor;
extern const float RAD_TO_DEG_Actor;

// src: PDB 1.10.155 (members, the copy constructor it declares, GetUnclampedZAngleFromVector)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (member)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, ToEulerAnglesZXY and its parameters)
class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

// src: PDB 1.10.155 (member, GetWorldTranslate, GetWorldRotate)
class NiAVObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return m_kWorld.m_Rotate; }

    uint8_t unknown000[0x70];
    NiTransform m_kWorld;  // 70
};

// src: PDB 1.10.155 (GetHeadNode, GetLookAt)
class AIProcess
{
public:
    NiAVObject* GetHeadNode();      // AIProcess::GetHeadNode (src: PDB 1.10.155)
    bool GetLookAt() const;       // AIProcess::GetLookAt (src: PDB 1.10.155)
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (the virtual destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base, virtual slots 1-4, QClassType)
class IMovementQueryDeltas : public IMovementInterface
{
public:
    virtual float GetMovementSpeed() const = 0;
    virtual const NiPoint3& GetMovementDirection() const = 0;
    virtual const NiPoint3& GetRotationSpeed() const = 0;
    virtual void GetPredictedLocation(NiPoint3&) const = 0;

    // IMovementQueryDeltas::TypeString (src: PDB 1.10.155), the name the interface is registered under, which the
    // shared map does not name: read through its placeholder
    static const BSFixedString& QClassType();
};

extern const BSFixedString IMovementQueryDeltas_TypeString;

inline const BSFixedString& IMovementQueryDeltas::QClassType()
{
    return IMovementQueryDeltas_TypeString;
}

// src: PDB 1.10.155 (virtual slots 0-4)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

// src: PDB 1.10.155 (base, the overrides of slots 1-4, the GetInterface member template): an interface is looked up
// by the name its class registers it under
class MovementControllerAI : public IMovementControllerRegisterInterface
{
public:
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void UnregisterInterface(const BSFixedString&);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (base)
class MovementControllerNPC : public MovementControllerAI
{
};

// src: PDB 1.10.155 (member)
struct RACE_DATA
{
    uint8_t unknown000[0x20];
    int iFlags;  // 20
    uint8_t unknown024[0xDC];
};

// src: PDB 1.10.155 (member, QUsesHeadTrackAnims): bit 15 of the race's flags, which the game's copy of the
// accessor (0x1408a9890) tests
class TESRace
{
public:
    bool QUsesHeadTrackAnims() const { return (Data.iFlags & 0x8000) != 0; }

    uint8_t unknown000[0x180];
    RACE_DATA Data;  // 180
};

// FixedStrings::strLookAtOutOfRange (src: PDB 1.10.155), which the shared map does not name
extern const BSFixedString FixedStrings_strLookAtOutOfRange;

// src: PDB 1.10.155 (the destructor in slot 0, GetGraphVariableImpl in slot 21, GetGraphVariable); the other slots
// by their offset
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual bool GetGraphVariableImpl(const BSFixedString& name, bool& value) const;

    bool GetGraphVariable(const BSFixedString& name, bool& value) const { return GetGraphVariableImpl(name, value); }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base)
class BSHandleRefObject : public NiRefObject
{
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    class Event;
}

// src: PDB 1.10.155 (the virtual destructor)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    uint8_t unknown050[0x70];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};

// src: PDB 1.10.155 (base, members, GetRace, CalculateIsFacingActor)
class Actor : public TESObjectREFR
{
public:
    TESRace* GetRace() const { return pRace; }

    bool CalculateIsFacingActor(TESObjectREFR* apTarget) const;

    uint8_t unknown110[0x1F0];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x10];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;  // 318
    uint8_t unknown320[0xF8];
    TESRace* pRace;  // 418
};

// src: f4decomp symbol map (the game settings this function reads)
extern SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue;
extern SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue;

// Whether the actor's head faces the target closely enough to start a scene's dialogue: the heading from the head to
// the target against the head's own heading, within the game setting's angle (a wider one while the actor moves at
// speed); outside it, the actor still counts as facing unless its head tracking reports the look-at out of range.
bool Actor::CalculateIsFacingActor(TESObjectREFR* apTarget) const
{
    bool bfacing = true;
    NiAVObject* pheadNode = pCurrentProcess ? pCurrentProcess->GetHeadNode() : 0;
    if (pheadNode)
    {
        float fangleX = 0.0f;
        float fangleY = 0.0f;
        float fangleZ = 0.0f;
        NiPoint3 vec = apTarget->data.Location - pheadNode->GetWorldTranslate();
        pheadNode->GetWorldRotate().ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
        // the angle between the heading to the target and the head's own heading, folded into 0..pi
        float fangle = vec.GetUnclampedZAngleFromVector() - fangleZ;
        if (fangle != 0.0f)
        {
            if (fangle < 0.0f)
            {
                if (fangle > -NI_PI)
                    fangle = -fangle;
                else
                    fangle += TWOPI_Actor;
            }
            else if (fangle > NI_PI)
            {
                fangle = TWOPI_Actor - fangle;
            }
        }
        fangle = fabsf(fangle * RAD_TO_DEG_Actor);

        float fmaxAngle = fAIMaxAngleRangeToStartSceneDialogue.uValue.f;
        bool bmoving = false;
        if (spMovementController.GetPtr())
        {
            IMovementQueryDeltas* pdeltas = spMovementController->GetInterface<IMovementQueryDeltas>();
            if (pdeltas)
                bmoving = pdeltas->GetMovementSpeed() >= 5.0f;
        }
        if (bmoving)
            fmaxAngle = fAIMaxAngleRangeMovingToStartSceneDialogue.uValue.f;
        if (fangle > fmaxAngle)
            bfacing = false;
    }

    if (!bfacing)
    {
        bool boutOfRange = false;
        if (GetRace()->QUsesHeadTrackAnims() && pCurrentProcess->GetLookAt())
            GetGraphVariable(FixedStrings_strLookAtOutOfRange, boutOfRange);
        bfacing = !boutOfRange;
    }
    return bfacing;
}
}   // namespace ns_Actor_CalculateIsFacingActor

// @f4 0x140db04f0
namespace ns_Actor_FindClosestReachableLocation {
union Diff
{
    struct { float x, y, z, w; } f;
    __m128 m;
};

__forceinline float SqrLength(const Diff& d)
{
    __m128 sq = _mm_mul_ps(d.m, d.m);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}

class BSPathingLocation
{
public:
    NiPoint3 kPosition;
    char pad0c[0x24];
};

template <class T> class BSScrapArray
{
public:
    void* pAllocator;
    T* pData;          // +0x08
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize; // +0x18
    unsigned int pad1c;
    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int i) const { return pData[i]; }
};

class Actor
{
public:
    char pad[0xd0];
    NiPoint3 kLocation; // +0xd0
    unsigned int FindClosestReachableLocation(const BSScrapArray<BSPathingLocation>& arLocations) const;
};

unsigned int Actor::FindClosestReachableLocation(const BSScrapArray<BSPathingLocation>& arLocations) const
{
    float fClosest = 3.402823466e+38f;
    unsigned int uiClosest = (unsigned int)-1;
    for (unsigned int i = 0; i < arLocations.size(); ++i)
    {
        Diff diff;
        diff.f.x = arLocations[i].kPosition.x - kLocation.x;
        diff.f.y = arLocations[i].kPosition.y - kLocation.y;
        diff.f.z = arLocations[i].kPosition.z - kLocation.z;
        float fDistSq = SqrLength(diff);
        if (fDistSq < fClosest)
        {
            fClosest = fDistSq;
            uiClosest = i;
        }
    }
    return uiClosest;
}
}   // namespace ns_Actor_FindClosestReachableLocation
