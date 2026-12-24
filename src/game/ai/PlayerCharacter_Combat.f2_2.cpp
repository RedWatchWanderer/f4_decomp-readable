// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140eff740
namespace ns_PlayerCharacter_UpdateImageSpaceIronsights {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class ImageSpaceModifierInstance : public NiRefObject {
public:
    void SetPermanent() { flags |= 1; }

private:
    unsigned char modifierState[0x24 - sizeof(NiRefObject)];
    unsigned int flags;
};

class ImageSpaceModifierInstanceDOF : public ImageSpaceModifierInstance {
public:
    enum DepthOfFieldMode : int {};
    static ImageSpaceModifierInstanceDOF* Trigger(float, float, float, float, DepthOfFieldMode, float, float);

    unsigned char depthOfFieldState[0x68 - sizeof(ImageSpaceModifierInstance)];
    float strength;
};

template <class T> class NiPointer {
public:
    T* operator->() const { return object; }
    operator bool() const { return object != 0; }
    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* object;
};

class Actor {
protected:
    enum GunState { kGunRaised = 6, kGunRaisedAlternate = 8 };
    unsigned char actorData[0x134];
    unsigned int actorState;
};

class PlayerCharacter : public Actor {
public:
    void UpdateImageSpaceIronsights(float targetStrength);

private:
    unsigned char playerData[0xa20 - sizeof(Actor)];
    NiPointer<ImageSpaceModifierInstanceDOF> ironsightsModifier;
};

extern float fIronSightsDOFStrength_uValue_str;
extern float fIronSightsDOFRange_uValue_str;
extern ImageSpaceModifierInstanceDOF::DepthOfFieldMode iIronSightsDOFMode_uValue_str;
extern float appTimer_fDelta; // Frame time.
extern float fIronSightsDOFMaxDist_uValue_str; // Maximum strength.
extern float fIronSightsDOFRateOfChange_uValue_str; // Strength change rate.
extern float fIronSightsDOFMinMult_uValue_str; // Minimum transition factor.

// src: PC_PDB_2019 0x140eff740
void PlayerCharacter::UpdateImageSpaceIronsights(float targetStrength)
{
    const unsigned int gunState = (actorState >> 14) & 0xf;
    const unsigned int raisedState = gunState - kGunRaised;
    if ((raisedState & ~(kGunRaisedAlternate - kGunRaised)) == 0) {
        if (!ironsightsModifier) {
            ironsightsModifier = ImageSpaceModifierInstanceDOF::Trigger(0.0f, fIronSightsDOFRange_uValue_str, 0.0f, 0.0f,
                                                                        iIronSightsDOFMode_uValue_str, fIronSightsDOFStrength_uValue_str, 0.0f);
            if (ironsightsModifier)
                ironsightsModifier->SetPermanent();
        }
        if (ironsightsModifier) {
            const float current = ironsightsModifier->strength;
            float elapsed = appTimer_fDelta;
            if (!(targetStrength > current))
                elapsed = -elapsed;
            const float maximum = fIronSightsDOFMaxDist_uValue_str;
            elapsed *= fIronSightsDOFRateOfChange_uValue_str;
            const float scale = maximum > 0.0f ? maximum : 1.0f;
            const float minimum = fIronSightsDOFMinMult_uValue_str;
            float fraction = current / scale;
            if (minimum > fraction)
                fraction = minimum;
            fraction *= fraction;
            float remaining = fabsf(targetStrength - current);
            const float lower = -remaining;
            const float step = (fraction + minimum) * elapsed;
            if (!(step > remaining)) {
                if (step < lower)
                    remaining = lower;
                else
                    remaining = step;
            }
            float strength = remaining + current;
            if (strength > maximum)
                strength = maximum;
            else if (strength < 0.0f)
                strength = 0.0f;
            ironsightsModifier->strength = strength;
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdateImageSpaceIronsights

// @f4 0x140effb60
namespace ns_ShouldDisplayHUDMarker {
// src: PC_PDB_2019 0x140effb60

struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    long count;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&count, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Actor
{
    template <class T> T& Field(size_t offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }

    void* GetCurrentProcess()
    {
        typedef void* (*Query)(Actor*);
        return Field<Query*>(0)[0x460 / sizeof(Query)](this);
    }
    bool IsDead(bool notEssential)
    {
        typedef bool (*Query)(Actor*, bool);
        return Field<Query*>(0)[0x600 / sizeof(Query)](this, notEssential);
    }
    uint32_t GetLifeState() { return (Field<uint32_t>(0x130) >> 17) & 15; }
    HandleRefCount& HandleCount() { return Field<HandleRefCount>(0x20); }
};

struct ActorHandle
{
    ActorHandle(const ActorHandle& other) : bits(other.bits) {}
    uint32_t bits;
};

struct ActorPointer
{
    ActorPointer() : pActor(0) {}
    Actor* pActor;
};

extern Actor* pPlayer_2;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, ActorPointer& actor);
bool ActorUtils_IsReconScopeTarget(const Actor& actor);
const NiPoint3& Actor_GetLocationOnActor(Actor* actor);
bool Actor_IsInCombatWithActor(Actor* actor, Actor* target);

bool ShouldDisplayHUDMarker_PlayerCharacter_Combat(ActorHandle ahActor, const NiPoint3& arPlayerPos, float aCompassDistSquare)
{
    bool display = false;
    ActorPointer spActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, spActor);
    Actor* actor = spActor.pActor;
    if (actor)
    {
        if (actor->GetCurrentProcess() && !actor->IsDead(false))
        {
            if (ActorUtils_IsReconScopeTarget(*actor))
            {
                display = true;
            }
            else if (actor->GetLifeState() != 3)
            {
                const NiPoint3& location = Actor_GetLocationOnActor(actor);
                const float dx = location.x - arPlayerPos.x;
                const float dy = location.y - arPlayerPos.y;
                const float dz = location.z - arPlayerPos.z;
                if (dx * dx + dy * dy + dz * dz < aCompassDistSquare && Actor_IsInCombatWithActor(actor, pPlayer_2))
                    display = true;
            }
        }
        actor->HandleCount().Release();
    }
    return display;
}
}   // namespace ns_ShouldDisplayHUDMarker
