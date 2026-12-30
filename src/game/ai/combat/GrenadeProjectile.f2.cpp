// Functions of game/ai/combat/GrenadeProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiAVObject.h"
#include "shared/TESDataHandler.h"
#include "types/MagicCaster.h"
#include "types/BGSCollisionLayer.h"
#include "types/TESObjectCELL.h"

// @f4 0x140fb9010
namespace ns_GrenadeProjectile_UpdateImpl {
class hknpBSWorld;
class Explosion;
class GrenadeProjectile;

struct bhkWorld {
    unsigned char sceneData[0x60];
    hknpBSWorld* world;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    volatile long references;
};

struct TESObjectREFR {
    unsigned char formData[0x20];
    BSHandleRefObject handleObject;
    unsigned char referenceData[0xa0];
    NiPoint3 position;
};

struct ObjectHandle {
    unsigned value;

    bool IsSet() const { return value != 0; }
};

class TargetReference {
public:
    explicit TargetReference(ObjectHandle handle);

    TESObjectREFR* get() const { return pointer; }

private:
    TESObjectREFR* pointer;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle&, TargetReference&);

inline TargetReference::TargetReference(ObjectHandle handle) : pointer(0)
{
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
}

struct ProjectileDefinition {
    unsigned char projectileSettings[0x128];
    float temporaryLifetime;
};

struct ProjectileCollision {
    unsigned char collisionData[0x20];
    uint8_t flags;

    bool IsActive() const
    {
        bool active = (flags & 1) != 0;
        return active;
    }
};

struct GrenadeVTable {
    void (*formMethods[140])();
    NiAVObject* (*Get3D)(GrenadeProjectile*);
    void (*projectileMethods[69])();
    bool (*IsPersistent)(GrenadeProjectile*);
};

class TESFileArray;
class GrenadeProjectile {
public:
    void UpdateImpl(float delta);

private:
    const GrenadeVTable* dispatch;
    TESFileArray* formMetadata;
    unsigned formFlags;
    unsigned formId;
    unsigned char referenceData[0xa0];
    TESObjectCELL* parentCell;
    unsigned char referenceVisuals[0x30];
    ProjectileCollision* collision;
    unsigned char projectileState[0xb4];
    ObjectHandle target;
    unsigned char launchState[0x74];
    float elapsedTime;
    unsigned char collisionState[0x38];
    uint64_t projectileFlags : 32;
    unsigned char decalState[0x10];
    bool collisionGroupReset;

    bool HasActiveCollision() const
    {
        if (!collision)
            return false;
        return collision->IsActive();
    }

    bool IsDeleted() const
    {
        return (static_cast<uint8_t>(formFlags >> 5) & 1) == 1;
    }

    bool FollowsTarget() const
    {
        return (static_cast<uint8_t>(projectileFlags >> 10) & 1) == 1;
    }
};

struct CollisionGroups {
    unsigned char groups[0x1c];
    unsigned lastGroup;

    unsigned NextGroup()
    {
        lastGroup = (lastGroup + 1) & 0xffff;
        if (lastGroup == 0)
            lastGroup = 10;
        return lastGroup;
    }
};

extern CollisionGroups* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern float real_3f800000;
extern float fMineAgeMax_uValue_str;
extern float fGrenadeAgeMax_uValue_str;

bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL*);
void hknpBSWorld_markForWrite(hknpBSWorld*);
void hknpBSWorld_unmarkForRead(hknpBSWorld*);
void hknpBSWorld_unmarkForWrite(hknpBSWorld*);
bool bhkWorld_SetCollisionGroup(NiAVObject*, unsigned, bool, bool);
ProjectileDefinition* Projectile_GetProjectileBase(const GrenadeProjectile*);
bool TESDataHandler_IsFormIDCreated(TESDataHandler*, unsigned);
void Projectile_Kill(GrenadeProjectile*);
void Projectile_UpdateInInventory(GrenadeProjectile*);
void TESObjectREFR_SetLocationOnReference(GrenadeProjectile*, const NiPoint3&);
Explosion* Projectile_CheckExplosion(GrenadeProjectile*, float);
MagicCaster* Projectile_DetermineMagicCaster(const GrenadeProjectile*);
void MagicCaster_FindTargets_Explosion(MagicCaster*, Explosion*, GrenadeProjectile*);

struct WorldLock {
    enum Mode { kRead, kWrite, kSkipped };
    hknpBSWorld* world;
    Mode mode;

    void Enter(bhkWorld* wrapper, Mode requestedMode)
    {
        mode = requestedMode;
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = wrapper ? wrapper->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            mode = kSkipped;
            world = 0;
        }
    }

    void Leave()
    {
        if (world) {
            if (mode == kRead)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

// src: PC_PDB_2019 0x140fb9010
void GrenadeProjectile::UpdateImpl(float delta)
{
    if (IsDeleted())
        return;

    if (!collisionGroupReset && !(elapsedTime <= real_3f800000)
        && HasActiveCollision()) {
        bhkWorld* world = parentCell ? TESObjectCELL_GetbhkWorld(parentCell) : 0;
        WorldLock lock;
        lock.Enter(world, WorldLock::kWrite);
        unsigned group = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->NextGroup();
        NiAVObject* root = dispatch->Get3D(this);
        bhkWorld_SetCollisionGroup(root, group, true, false);
        collisionGroupReset = true;
        lock.Leave();
    }

    float lifetime = Projectile_GetProjectileBase(this)->temporaryLifetime != 0.0f
        ? Projectile_GetProjectileBase(this)->temporaryLifetime
        : dispatch->IsPersistent(this) ? fMineAgeMax_uValue_str : fGrenadeAgeMax_uValue_str;
    if (lifetime != 0.0f && lifetime < elapsedTime && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, formId))
        Projectile_Kill(this);

    if (FollowsTarget() && target.IsSet()) {
        Projectile_UpdateInInventory(this);
        TargetReference followed(target);
        TESObjectREFR* reference = followed.get();
        if (reference) {
            TESObjectREFR_SetLocationOnReference(this, reference->position);
            reference->handleObject.Release();
        }
    }

    Explosion* explosion = Projectile_CheckExplosion(this, delta);
    if (explosion) {
        MagicCaster* caster = Projectile_DetermineMagicCaster(this);
        if (caster)
            MagicCaster_FindTargets_Explosion(caster, explosion, this);
    }
}
}   // namespace ns_GrenadeProjectile_UpdateImpl

// @f4 0x140fb9580
namespace ns_GrenadeProjectile_ReportHavokDeactivation {
// src: reasoned layout from this function: the projectile's data (flags at +0xC0, bit 2; a float at +0xE0)
struct GrenadeProjectileData {
    uint8_t unk00[0xc0];
    uint32_t flags;    // C0
    uint8_t unkC4[0x1c];
    float unkE0;       // E0

    bool TestFlag(uint32_t bit) const throw() { return (flags >> bit) & 1; }
};

class NiAVObject;

// src: RTTI (.?AVGrenadeProjectile@@, a Projectile); slot 140 gives its 3D node
class GrenadeProjectileView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* v140();

    uint8_t unk008[0x170];
    void* unk178;   // 178
};

GrenadeProjectileData* Projectile_GetProjectileBase(GrenadeProjectileView* grenade);                       // the projectile's data
void bhkWorld_SetMotion(NiAVObject* node, uint32_t a, bool b, void* c, bool d);                    // updates the node
void Projectile_DropRef(GrenadeProjectileView* grenade);                                         // a step when +0x178 is set
void Projectile_Kill(GrenadeProjectileView* grenade);                                         // the next step

// src: RTTI (slot 214 of GrenadeProjectile's vtable); the function's name is not known. Updates the 3D node when
// the data has bit 2 and a positive +0xE0, then runs the two steps when +0x178 is set.
void GrenadeProjectile_ReportHavokDeactivation(GrenadeProjectileView* grenade)
{
    if (Projectile_GetProjectileBase(grenade)->TestFlag(2) && 0.0f < Projectile_GetProjectileBase(grenade)->unkE0) {
        bhkWorld_SetMotion(grenade->v140(), 0, true, 0, true);
    }
    if (grenade->unk178) {
        Projectile_DropRef(grenade);
        Projectile_Kill(grenade);
    }
}
}   // namespace ns_GrenadeProjectile_ReportHavokDeactivation

// @f4 0x140fb9950
namespace ns_GrenadeProjectile_IsMine {
// Whether the grenade is a mine: its projectile form has bit 2 of its flags set and a positive explosion proximity.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESBoundObjects.h (BGSProjectileData)
class TESObjectLIGH;
struct BGSProjectileData
{
    uint32_t flags;               // 00
    float gravity;                // 04
    float speed;                  // 08
    float range;                  // 0C
    TESObjectLIGH* light;                  // 10 (TESObjectLIGH)
    TESObjectLIGH* muzzleFlashLight;       // 18 (TESObjectLIGH)
    float explosionProximity;     // 20
};

// src: RTTI (BGSProjectile), data after CommonLibF4 TESBoundObjects.h
class BGSProjectile
{
public:
    virtual ~BGSProjectile();

    bool IsFlagSet(uint32_t bit) const { return ((data.flags >> bit) & 1) != 0; }

    unsigned char unknown008[0xB8];
    BGSProjectileData data;   // 0C0
};

// src: RTTI (Projectile), flags after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();

    BGSProjectile* Projectile_GetProjectileBase() const;   // the projectile's base form
    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (GrenadeProjectile; Projectile first)
class GrenadeProjectile : public Projectile
{
public:
    bool IsMine() const;   // src: CommonLibF4 Projectiles.h (Projectile slot D2; vtable from the f4decomp symbol map)
};

bool GrenadeProjectile::IsMine() const
{
    const BGSProjectile* projectile = Projectile_GetProjectileBase();
    if (projectile->IsFlagSet(2) && projectile->data.explosionProximity > 0.0f)
        return true;
    return false;
}
}   // namespace ns_GrenadeProjectile_IsMine
