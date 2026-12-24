// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x140fd2230
namespace ns_Projectile_GetCollisionFilter {
extern "C" uint32_t BGSProjectile_GetCollisionLayer(void* self);

struct Cls {
    uint8_t unk00[0xe0];
    void* ptr0e0;
};

extern "C" void Projectile_GetCollisionFilter(Cls* self, uint32_t* out)
{
    *out = 0;
    uint32_t v = BGSProjectile_GetCollisionLayer(self->ptr0e0);
    *out = (*out & 0xffffff80U) | (v & 0x7fU);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef uint32_t (__fastcall *Fn)(Cls*);
    uint32_t r = reinterpret_cast<Fn>(vtable[0xe0])(self);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(out) + 2) = 0;
    *out |= r << 16;
}
}   // namespace ns_Projectile_GetCollisionFilter

// @f4 0x140fd2290
namespace ns_Projectile_GetCollisionLayer {
// Projectile_GetCollisionLayer: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BGSProjectile_GetCollisionLayer();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner* inner;  // E0

    void Projectile_GetCollisionLayer();
};

void Object::Projectile_GetCollisionLayer()
{
    inner->BGSProjectile_GetCollisionLayer();
}
}   // namespace ns_Projectile_GetCollisionLayer

// @f4 0x140fd24e0
namespace ns_Projectile_Move_float {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
    float x, y, z;
};

inline NiPoint3 operator*(const NiPoint3& v, float s) { return NiPoint3(v.x * s, v.y * s, v.z * s); }

class Projectile
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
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
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void GetVelocity(NiPoint3& arVelocity);   // slot 172

    void Move(float afDeltaTime);
    void Move(const NiPoint3& arDeltaMove);
    bool ApplyGravity(const NiPoint3& arDeltaMove, float afDeltaTime);

    char pad08[0x258];
    uint64_t uiFlags;               // 0x260
};

// src: PC_PDB_2019 0x140fd24e0
void Projectile::Move(float afDeltaTime)
{
    if (afDeltaTime > 0.0f)
    {
        bool noFlag = !((uiFlags >> 32) & 1);
        NiPoint3 velocity;
        GetVelocity(velocity);
        NiPoint3 rdeltaMove = velocity * afDeltaTime;
        ApplyGravity(rdeltaMove, afDeltaTime);
        if (noFlag)
            uiFlags |= 0x100000000ULL;
        Move(rdeltaMove);
    }
}
}   // namespace ns_Projectile_Move_float

// @f4 0x140fd25a0
namespace ns_Projectile_Move_NiPoint3 {
// src: PC_PDB_2019 0x140fd25a0 (function name, parameter name)
// src: PDB 1.10.155 (class, base, member, method, parameter, local and function names, layouts)

// src: PDB 1.10.155 (members, the default constructor and the sum with their parameters); a private stand-in until
// include/ has it
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (the union's array member, SetXMVector and its parameter, with the body of the game's own copy
// 0x14000b180); the union's other member is not used here
class NiPoint4
{
public:
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }

    union
    {
        float m_pt[4];
        uint8_t unknown000[0x10];
    };
};

// src: PDB 1.10.155 (member, SetXMCol and its parameters, with the body of the game's own copy 0x14000b170)
class NiMatrix3
{
public:
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, the default constructor, QTranslateScale and SetTranslateScale with its parameter, with
// the bodies of the game's own copies 0x14001f640, 0x14000b060 and 0x14000b160: the translation and the scale are read
// and written as one vector); a private stand-in until include/ has it
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(const __m128& aXM) { _mm_store_ps(&m_Translate.x, aXM); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// vHk2BSScaleSC (src: PDB 1.10.155): the Havok-to-game scale as a vector, a header's file-static variable that each
// unit holds a copy of; this unit's copy, which the shared map does not name
extern __m128 vHk2BSScaleSC_Projectile;

// src: PDB 1.10.155 (the function and its parameter names), with the body of the game's own copy 0x140243b30: the
// Havok rotation's columns are the matrix's rows without their fourth lane, and the translation is scaled to game
// units while the transform keeps its scale in the fourth lane
inline NiTransform& HK2NI(NiTransform& arNiTran, const hkTransformf& arhkTran)
{
    arNiTran.m_Rotate.SetXMCol(0, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(0).m_quad, DirectX::g_XMMask3));
    arNiTran.m_Rotate.SetXMCol(1, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(1).m_quad, DirectX::g_XMMask3));
    arNiTran.m_Rotate.SetXMCol(2, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(2).m_quad, DirectX::g_XMMask3));
    arNiTran.SetTranslateScale(
        DirectX::XMVectorOrInt(DirectX::XMVectorAndInt(arNiTran.QTranslateScale(), DirectX::g_XMMaskW),
                               DirectX::XMVectorMultiply(arhkTran.getTranslation().m_quad, vHk2BSScaleSC_Projectile)));
    return arNiTran;
}

// src: PDB 1.10.155 (member); hknp's headers are not in the Havok 2014.1.0 SDK; a private stand-in until include/ has
// it
class hknpBody
{
public:
    hkTransformf m_transform;

private:
    uint8_t unknown040[0x50];
};

// src: PDB 1.10.155 (GetBody); a private stand-in until include/ has it
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
};

// src: PDB 1.10.155 (member, the conversion and the member access)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, member, both Move overloads and their parameters); a private stand-in until include/ has it
class Projectile : public TESObjectREFR
{
public:
    void Move(const NiPoint3& arDeltaMove);
    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);

private:
    uint8_t unknown110[0x60];
    NiPointer<bhkNPCollisionObject> spCollisionObject;
};

// Moves the projectile by the given offset from where its collision body is now.
void Projectile::Move(const NiPoint3& arDeltaMove)
{
    if (spCollisionObject)
    {
        NiTransform transform;
        HK2NI(transform, spCollisionObject->GetBody()->m_transform);
        NiPoint3 ptfrom = transform.m_Translate;
        NiPoint3 ptto = ptfrom + arDeltaMove;
        Move(ptfrom, ptto);
    }
}
}   // namespace ns_Projectile_Move_NiPoint3

// @f4 0x140fd2f30
namespace ns_Projectile_CombatHit {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long references;

    void Release()
    {
        if (!(_InterlockedDecrement(&references) & 0x3ff))
            DeleteThis();
    }
};

struct Reference;
struct Event;
struct Action;

struct ReferenceDispatch
{
    void (*referenceOperations[0x7a0 / sizeof(void*)])();
    bool (*acceptsEvent)(Reference*, Event*);
    void (*actorOperations[(0x7f0 - 0x7a8) / sizeof(void*)])();
    bool (*canPerformAction)(Reference*);
};

struct Reference
{
    ReferenceDispatch* dispatch;
    uint8_t formState[0x12];
    uint8_t type;
    HandleRefCount handle;
};

struct Actor : Reference {};

struct Action
{
    uint8_t actionState[0x1a8];
    uint32_t targetHandle;
    uint8_t eventState[0xa4];
    uint32_t eventId;
    uint32_t eventArguments[3];
    uint64_t flags : 32;
};

struct ReferencePointer
{
    Reference* object;

    void Release()
    {
        if (object)
            object->handle.Release();
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t& handle, Reference*& result);
void Actor_CombatHit(Actor* actor, Event* event, uint32_t eventId, Action* action);

void Projectile_CombatHit(Action* action, Event* event)
{
    uint32_t target = action->targetHandle;
    ReferencePointer resolved = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(target, resolved.object);
    ReferencePointer reference = resolved;
    if (reference.object) {
        Actor* actor = reference.object->type == 0x41 ? static_cast<Actor*>(reference.object) : 0;
        if (actor && actor->dispatch->acceptsEvent(actor, event) &&
            (!(static_cast<uint8_t>(action->flags >> 19) & 1) ||
             actor->dispatch->canPerformAction(actor))) {
            Actor_CombatHit(actor, event, action->eventId, action);
        }
    }
    reference.Release();
}
}   // namespace ns_Projectile_CombatHit

// @f4 0x140fd2ff0
namespace ns_Projectile_Do3DLoaded {
struct GlobalSettings
{
    uint8_t unk00[0x360];
    uint32_t flags360;
};

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct RefCounted
{
    virtual void Release(int flags) = 0;
    long refCount;
};

struct BGSObjectInstance
{
    void* unk00;
    RefCounted* reference;
};

struct TESForm
{
    uint8_t unk00[0xc0];
    uint32_t flagsC0;
    uint8_t unkc4[0x1c];
    float floatE0;
    uint32_t unkE4;
    uint8_t unke8[8];
    void* unkF0;
    uint8_t unkF8[0x20];
    void* unk118;
};

struct NiAVObject
{
    void** vtable;
    uint8_t unk08[0x98];
    NiPoint3 positionA0;
    uint8_t unka8[0x5c];
    uint64_t flags108;
    uint8_t unk110[0x90];
    float float1a0;
    float float1a4;
    uint8_t unk1a8[0xc];
    float float1b4;
};

struct CasterObject
{
    void** vtable;
    uint8_t unk08[0x98];
    NiPoint3 positionA0;
};

struct MagicCaster
{
    void** vtable;
};

struct ProjectileFlags
{
    uint64_t low : 8;
    uint64_t bit8 : 1;
    uint64_t middle : 33;
    uint64_t bit42 : 1;
    uint64_t high : 21;
};

struct Projectile
{
    void Do3DLoaded();
    void** vtable;
    uint8_t unk08[8];
    uint32_t flags10;
    uint8_t unk14[0xa4];
    void* queuedReference;
    uint8_t unkc0[0x10];
    float positionX;
    float positionY;
    float positionZ;
    TESForm* form;
    uint8_t unke8[0xc0];
    uint32_t unk1a8;
    uint8_t unk1ac[4];
    uint8_t unk1b0[0x80];
    uint32_t unk230;
    uint8_t unk234[4];
    BGSObjectInstance object238;
    uint8_t unk248[0x18];
    union
    {
        uint64_t flags260;
        ProjectileFlags flagBits260;
    };
};

struct ModelAttachArgs
{
    float value;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern GlobalSettings* pSaveLoadGame_2;
extern void* tes_2;
extern float fCellAppTime_2;
extern uint32_t hPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_46;

void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance* object, void* form, void* data);
void BGSObjectInstance_operator_assign(BGSObjectInstance* destination, const BGSObjectInstance* source);
bool BGSDestructibleObjectForm_IsDestructible(TESForm* form);
void TESForm_SetDestructible(Projectile* self, bool destructible);
void TESForm_SetInitialized(unsigned int* value, bool set);
void Projectile_Init3D(Projectile* self);
void Projectile_AttachLight(Projectile* self);
void TES_AttachModel(void* cell, void* refr, void* queued, void* unused, bool flag, void* model);
MagicCaster* Projectile_DetermineMagicCaster(Projectile* self);
void TESObjectREFR_SetLocationOnReference(Projectile* self, const NiPoint3& position);
void Projectile_Sync3DWithReference(Projectile* self, bool flag, int mode, void* model);
void NiAVObject_UpdateSelected(void* node, const ModelAttachArgs& args);
void Projectile_SpawnMuzzleFlash(Projectile* self);
void Projectile_TestProjectileInTriggerZone(Projectile* self);
void Projectile_AimProjectile(Projectile* self);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* context, const NiPoint3* position);
void SetupActiveSound_BSSoundHandle_BGSSoundDescriptorForm_float(void* state, void* source, float value);
void BSSoundHandle_SetObjectToFollow(void* state, void* model);
void BSSoundHandle_Play(void* state);
void Projectile_CalcVelocityVector(Projectile* self);
void CombatThreatMap_AddThreat_Projectile(void* manager, Projectile* self);

inline bool Bit2(uint32_t f) { return (f >> 2) & 1; }
inline bool Bit64(uint64_t f, int n) { return (f >> n) & 1; }
typedef void (*VoidFn)(void*);
typedef bool (*BoolFn)(void*);
typedef void* (*PtrFn)(void*);

// src: PC_PDB_2019 0x140fd2ff0 (Game/Ai/Combat/Projectile.cpp)
void Projectile::Do3DLoaded()
{
    bool special = ((static_cast<uint8_t>(pSaveLoadGame_2->flags360 >> 1) & 1) != 0)
                || ((static_cast<uint8_t>(this->flags10 >> 0x15) & 1) != 0);

    if (this->object238.unk00 == 0)
    {
        BGSObjectInstance instance;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&instance, this->form->unk118, 0);
        BGSObjectInstance_operator_assign(&this->object238, &instance);
        RefCounted* reference = (&instance)[0].reference;
        if (reference)
        {
            if (_InterlockedDecrement(&reference->refCount) == 0)
                reference->Release(1);
        }
    }

    if (BGSDestructibleObjectForm_IsDestructible(this->form))
        TESForm_SetDestructible(this, true);
    TESForm_SetInitialized(reinterpret_cast<unsigned int*>(this), true);

    this->flagBits260.bit8 = 1;
    this->flagBits260.bit42 = 0;
    Projectile_Init3D(this);

    reinterpret_cast<VoidFn>(this->vtable[0x428 / 8])(this);
    NiAVObject* model = static_cast<NiAVObject*>(
        reinterpret_cast<PtrFn>(this->vtable[0x460 / 8])(this));

    if (model)
    {
        if ((static_cast<uint8_t>(model->flags108 >> 0xe) & 1) != 0)
        {
            NiAVObject* effect = static_cast<NiAVObject*>(
                reinterpret_cast<PtrFn>(model->vtable[0x30 / 8])(model));
            if (effect)
            {
                effect->float1b4 = 1.0f;
                effect->float1a4 = 1.0f;
                effect->float1a0 = 1.0f;
                (&effect->flags108)[0] |= 0x2000000000ULL;
            }
        }
    }

    Projectile_AttachLight(this);

    if (!Bit64(this->flags260, 1))
    {
        TES_AttachModel(tes_2, this, this->queuedReference, 0, false, model);
        reinterpret_cast<VoidFn>(this->vtable[0x740 / 8])(this);
        reinterpret_cast<VoidFn>(this->vtable[0x668 / 8])(this);
    }

    float zero = 0.0f;

    if (model)
    {
        MagicCaster* caster = Projectile_DetermineMagicCaster(this);
        if (caster)
        {
            uint64_t casterFlags = this->flags260;
            uint8_t bit28 = static_cast<uint8_t>(casterFlags >> 0x1c);
            uint8_t bit29 = static_cast<uint8_t>(casterFlags >> 0x1d);
            if ((bit28 & 1) == 0 && (bit29 & 1) == 0)
            {
                if (!reinterpret_cast<BoolFn>(this->vtable[0x638 / 8])(this))
                {
                    CasterObject* casterObject = static_cast<CasterObject*>(
                        reinterpret_cast<PtrFn>(caster->vtable[0x78 / 8])(caster));
                    if (casterObject)
                    {
                        NiPoint3* point = &casterObject->positionA0;
                        float dx = point->x - this->positionX;
                        float dy = point->y - this->positionY;
                        float dz = point->z - this->positionZ;
                        float distanceSquared = dy * dy + dx * dx + dz * dz;
                        if (distanceSquared > zero)
                        {
                            TESObjectREFR_SetLocationOnReference(this, *point);
                            Projectile_Sync3DWithReference(this, true, 0, model);
                        }
                    }
                }
            }
        }

        ModelAttachArgs args;
        args.value = fCellAppTime_2;
        args.unk08 = 0;
        args.unk10 = 0x201;
        args.unk18 = 0;
        NiAVObject_UpdateSelected(model, args);
    }

    if (!special)
        Projectile_SpawnMuzzleFlash(this);

    TESForm* form = this->form;
    if (!Bit2(form->flagsC0) || form->floatE0 <= zero )
        this->unk230 = form->unkE4;

    if (!special)
    {
        Projectile_TestProjectileInTriggerZone(this);
        if (this->unk1a8 == hPlayer_2 && ((static_cast<uint8_t>(this->flags260 >> 0x15) & 1) != 0))
            Projectile_AimProjectile(this);
        reinterpret_cast<VoidFn>(this->vtable[0x738 / 8])(this);
        if (this->flags260 & 1)
            reinterpret_cast<VoidFn>(this->vtable[0x6d8 / 8])(this);
    }

    void* child = this->form->unkF0;
    if (child)
    {
        if (reinterpret_cast<BoolFn>(this->vtable[0x630 / 8])(this)
         || reinterpret_cast<BoolFn>(this->vtable[0x638 / 8])(this))
        {
            if ((static_cast<uint8_t>(this->flags260 >> 0x16) & 1) == 0
             || !reinterpret_cast<BoolFn>(this->vtable[0x6a8 / 8])(this))
            {
                float value = zero;
                if (model)
                {
                    void* context = BSAudioManager_QInstance();
                    value = BSAudioManager_GetListenerDistance(context, &model->positionA0);
                }
                SetupActiveSound_BSSoundHandle_BGSSoundDescriptorForm_float(&this->unk1b0, child, value);
                BSSoundHandle_SetObjectToFollow(&this->unk1b0, model);
                BSSoundHandle_Play(&this->unk1b0);
            }
        }
    }

    Projectile_CalcVelocityVector(this);
    return CombatThreatMap_AddThreat_Projectile(BSTSingletonSDMBase_pinstanceS_46, this);
}
}   // namespace ns_Projectile_Do3DLoaded
