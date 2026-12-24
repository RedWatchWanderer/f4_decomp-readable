// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1410ae0e0
namespace ns_lambda_3917b636_operator_call_CombatUtilities {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatUtilities(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatUtilities

// @f4 0x1410ae130
namespace ns_lambda_4b841932_operator_call_CombatUtilities {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatUtilities(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CombatUtilities

// @f4 0x1410ae180
namespace ns_CombatUtilities_Init {
extern void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern float fHk2BSScaleSC_CombatUtilities;
extern float CombatUtilities_fWorldGravity;

struct ScalarSource_180 {
    uint32_t unk00;
    float value;
    float scale;
};

ScalarSource_180* bhkWorld_GetGravity(void* owner);

void CombatUtilities_Init()
{
    void* owner = *(void**)BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
    ScalarSource_180* source = bhkWorld_GetGravity(owner);
    CombatUtilities_fWorldGravity = -(fHk2BSScaleSC_CombatUtilities * source->scale);
}
}   // namespace ns_CombatUtilities_Init

// @f4 0x1410ae830
namespace ns_CombatUtilities_GetForwardExtent {
struct Pair
{
    float a;
    float b;
};

class Object;
float Actor_GetForwardLength(Object* self);

class Object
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
    virtual Pair* GetPair(void* out);

    float CombatUtilities_GetForwardExtent();
    float TESObjectREFR_GetScale();

    char pad08[0x1a - 8];
    uint8_t type;       // 0x1a
};

float Object::CombatUtilities_GetForwardExtent()
{
    Object* cast = type == 0x41 ? this : 0;
    if (cast)
        return Actor_GetForwardLength(cast);
    char buffer[16];
    Pair* pair = GetPair(buffer);
    return TESObjectREFR_GetScale() * pair->b;
}
}   // namespace ns_CombatUtilities_GetForwardExtent

// @f4 0x1410ae890
namespace ns_CombatUtilities_GetForwardCollisionExtent {
struct Vec { float x, y, z, w; };
struct Vec2 { float pad; float value; };

struct Data
{
    char pad[0x1c];
    float a;
    char pad2[8];
    float b;
};

struct Inner
{
    char pad[0x220];
    char pad2[0x220];
};

struct Mover
{
    char pad[0x440];
    uint8_t flag;
};

class Form
{
public:
    virtual ~Form() {}
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void v98() {}
    virtual void v99() {}
    virtual void v100() {}
    virtual void v101() {}
    virtual void v102() {}
    virtual void v103() {}
    virtual void v104() {}
    virtual void v105() {}
    virtual void v106() {}
    virtual void v107() {}
    virtual void v108() {}
    virtual void v109() {}
    virtual void v110() {}
    virtual void v111() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void v114() {}
    virtual void v115() {}
    virtual void v116() {}
    virtual void v117() {}
    virtual void v118() {}
    virtual void v119() {}
    virtual void v120() {}
    virtual void v121() {}
    virtual void v122() {}
    virtual void v123() {}
    virtual void v124() {}
    virtual void v125() {}
    virtual void v126() {}
    virtual void v127() {}
    virtual void v128() {}
    virtual void v129() {}
    virtual void v130() {}
    virtual void v131() {}
    virtual void v132() {}
    virtual void v133() {}
    virtual void v134() {}
    virtual void v135() {}
    virtual void v136() {}
    virtual void v137() {}
    virtual void v138() {}
    virtual void v139() {}
    virtual void v140() {}
    virtual void v141() {}
    virtual void v142() {}
    virtual void v143() {}
    virtual void v144() {}
    virtual void v145() {}
    virtual void v146() {}
    virtual Vec2* GetVec(Vec* out);

    char pad[0x18 - 8];
    char pad3[2];
    uint8_t formType;

    float CombatUtilities_GetForwardCollisionExtent();
};

char* Actor_GetCharController(void* actor);
float Actor_GetForwardLength(void* actor);
float TESObjectREFR_GetScale(void* form);

float Form::CombatUtilities_GetForwardCollisionExtent()
{
    Form* actor = formType == 0x41 ? this : 0;
    if (actor) {
        char* mover = Actor_GetCharController(actor);
        if (mover) {
            Data* d;
            if (*(uint8_t*)(mover + 0x440))
                d = (Data*)(mover + 0x220);
            else
                d = (Data*)(mover + 0x1f0);
            return d->b + d->a;
        }
        return Actor_GetForwardLength(actor);
    }
    Vec tmp;
    Vec2* r = GetVec(&tmp);
    return TESObjectREFR_GetScale(this) * r->value;
}
}   // namespace ns_CombatUtilities_GetForwardCollisionExtent

// @f4 0x1410ae940
namespace ns_CombatUtilities_GetAttackerTargetExtents_TESObjectREFR_TESObjectREFR {
class Actor;

float Actor_GetForwardLength(const Actor* apActor);

class TESObjectREFR {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual NiPoint3 GetBoundHalfExtents() const;

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t unk1B;

    float GetScale() const;
};

class Actor : public TESObjectREFR {
};

class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

static inline float GetRefExtent(const TESObjectREFR* apRef) {
    if (apRef) {
        const Actor* pActor = (apRef->cFormType == 0x41) ? static_cast<const Actor*>(apRef) : 0;
        if (pActor) {
            return Actor_GetForwardLength(pActor);
        }
        return apRef->GetBoundHalfExtents().y * apRef->GetScale();
    }
    return 0.0f;
}

// src: PC_PDB_2019 0x1410ae940
float CombatUtilities::GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget) {
    float fAttacker = GetRefExtent(apAttacker);
    float fTarget = GetRefExtent(apTarget);
    return fTarget + fAttacker;
}
}   // namespace ns_CombatUtilities_GetAttackerTargetExtents_TESObjectREFR_TESObjectREFR

// @f4 0x1410aea20
namespace ns_CombatUtilities_GetAttackerTargetExtents_Actor_Actor {
// src: reasoned
struct Object
{
    float CombatUtilities_GetAttackerTargetExtents_Actor_Actor(Object* other);
    float Actor_GetForwardLength();
};

// The object's value plus the other's (0 when there is no other).
float Object::CombatUtilities_GetAttackerTargetExtents_Actor_Actor(Object* other)
{
    float extra = other ? other->Actor_GetForwardLength() : 0.0f;
    return Actor_GetForwardLength() + extra;
}
}   // namespace ns_CombatUtilities_GetAttackerTargetExtents_Actor_Actor

// @f4 0x1410aea60
namespace ns_CombatUtilities_GetAttackerTargetCollisionExtents {
extern "C" float CombatUtilities_GetForwardCollisionExtent(void* self);

extern "C" float CombatUtilities_GetAttackerTargetCollisionExtents(void* a, void* b)
{
    float xmm7;
    if (a != nullptr) {
        xmm7 = CombatUtilities_GetForwardCollisionExtent(a);
    } else {
        xmm7 = 0.0f;
    }
    float xmm6 = 0.0f;
    if (b != nullptr) {
        xmm6 = CombatUtilities_GetForwardCollisionExtent(b);
    }
    return xmm6 + xmm7;
}
}   // namespace ns_CombatUtilities_GetAttackerTargetCollisionExtents

// @f4 0x1410aed20
namespace ns_CombatUtilities_GetTargetAttackOffset {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float x;
    float y;
    float z;

    __forceinline NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

class TESObjectREFR {
public:
    uint8_t pad00[0xd0];
    NiPoint3 pos;
};

enum ACTOR_LOS_LOCATION { kDefault = 0 };

class CombatUtilities {
public:
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR* target, ACTOR_LOS_LOCATION loc);
};

extern "C" NiPoint3* CombatUtilities_GetTargetAttackOffset(NiPoint3* out, TESObjectREFR* target, ACTOR_LOS_LOCATION loc) {
    *out = CombatUtilities::GetTargetAttackLocation(target, loc) - target->pos;
    return out;
}
}   // namespace ns_CombatUtilities_GetTargetAttackOffset

// @f4 0x1410aed90
namespace ns_CombatUtilities_GetTargetAttackLocation {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

// Four-lane point kept in an SSE register.
struct NiPoint3A {
    union {
        __m128 v;
        struct {
            float x, y, z;
        };
    };

    NiPoint3A() {}

    NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }

    NiPoint3A operator+(const NiPoint3A& other) const
    {
        NiPoint3A result;
        result.v = _mm_add_ps(v, other.v);
        return result;
    }
};

struct PositionedForm;

// Virtual table of the form: bounds corners at slots 147/148, own position lookup at slot 275.
struct PositionedFormVtbl {
    void* slots0[147];
    const NiPoint3* (*GetBoundLow)(PositionedForm* self, NiPoint3* out);   // 498
    const NiPoint3* (*GetBoundHigh)(PositionedForm* self, NiPoint3* out);   // 4a0
    void* slots149[126];
    const NiPoint3* (*GetLookupPosition)(PositionedForm* self, NiPoint3* out, int mode);   // 898
};

// Reference whose form type 0x41 carries its own position lookup.
struct PositionedForm {
    PositionedFormVtbl* vtbl;
    char pad08[0x12];
    unsigned char formType;
    char pad1B[0xb5];
    NiPoint3A position;
};

// Returns the centre of a form: type 0x41 asks the form itself (mode 3 when none is given),
// others take the middle of their bounds plus their position.
// src: reasoned name (FUN_ placeholder until the owning class is known)
NiPoint3 CombatUtilities_GetTargetAttackLocation(PositionedForm* form, int mode)
{
    PositionedForm* typed = form->formType == 0x41 ? form : 0;
    if (typed) {
        NiPoint3 scratch;
        const NiPoint3& found = *typed->vtbl->GetLookupPosition(typed, &scratch, mode ? mode : 3);
        return NiPoint3(found.x, found.y, found.z);
    }
    NiPoint3A centre;
    {
        NiPoint3 lowScratch;
        NiPoint3 highScratch;
        centre = (*form->vtbl->GetBoundHigh(form, &highScratch) + *form->vtbl->GetBoundLow(form, &lowScratch)) * 0.5f;
    }
    NiPoint3A sum = form->position + centre;
    return NiPoint3(sum.x, sum.y, sum.z);
}
}   // namespace ns_CombatUtilities_GetTargetAttackLocation

// @f4 0x1410aeed0
namespace ns_CombatUtilities_GetAngleToProjectedTarget {
// src: Coordinates of the zero vector returned when there is no target.
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

enum ACTOR_LOS_LOCATION : int; // src: PC_PDB_2019 0x1410aeed0

// src: PC_PDB_2019 0x14040c4f0
// The preceding virtual declarations preserve the position of GetLinearVelocity.
class TESObjectREFR {
public:
    virtual void UnmappedVirtual000();
    virtual void UnmappedVirtual001();
    virtual void UnmappedVirtual002();
    virtual void UnmappedVirtual003();
    virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006();
    virtual void UnmappedVirtual007();
    virtual void UnmappedVirtual008();
    virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011();
    virtual void UnmappedVirtual012();
    virtual void UnmappedVirtual013();
    virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016();
    virtual void UnmappedVirtual017();
    virtual void UnmappedVirtual018();
    virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021();
    virtual void UnmappedVirtual022();
    virtual void UnmappedVirtual023();
    virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026();
    virtual void UnmappedVirtual027();
    virtual void UnmappedVirtual028();
    virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031();
    virtual void UnmappedVirtual032();
    virtual void UnmappedVirtual033();
    virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036();
    virtual void UnmappedVirtual037();
    virtual void UnmappedVirtual038();
    virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041();
    virtual void UnmappedVirtual042();
    virtual void UnmappedVirtual043();
    virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046();
    virtual void UnmappedVirtual047();
    virtual void UnmappedVirtual048();
    virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051();
    virtual void UnmappedVirtual052();
    virtual void UnmappedVirtual053();
    virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056();
    virtual void UnmappedVirtual057();
    virtual void UnmappedVirtual058();
    virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061();
    virtual void UnmappedVirtual062();
    virtual void UnmappedVirtual063();
    virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066();
    virtual void UnmappedVirtual067();
    virtual void UnmappedVirtual068();
    virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071();
    virtual void UnmappedVirtual072();
    virtual void UnmappedVirtual073();
    virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076();
    virtual void UnmappedVirtual077();
    virtual void UnmappedVirtual078();
    virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081();
    virtual void UnmappedVirtual082();
    virtual void UnmappedVirtual083();
    virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086();
    virtual void UnmappedVirtual087();
    virtual void UnmappedVirtual088();
    virtual void UnmappedVirtual089();
    virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091();
    virtual void UnmappedVirtual092();
    virtual void UnmappedVirtual093();
    virtual void UnmappedVirtual094();
    virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096();
    virtual void UnmappedVirtual097();
    virtual void UnmappedVirtual098();
    virtual void UnmappedVirtual099();
    virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101();
    virtual void UnmappedVirtual102();
    virtual void UnmappedVirtual103();
    virtual void UnmappedVirtual104();
    virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106();
    virtual void UnmappedVirtual107();
    virtual void UnmappedVirtual108();
    virtual void UnmappedVirtual109();
    virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111();
    virtual void UnmappedVirtual112();
    virtual void UnmappedVirtual113();
    virtual void UnmappedVirtual114();
    virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116();
    virtual void UnmappedVirtual117();
    virtual void UnmappedVirtual118();
    virtual void UnmappedVirtual119();
    virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121();
    virtual void UnmappedVirtual122();
    virtual void UnmappedVirtual123();
    virtual void UnmappedVirtual124();
    virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126();
    virtual void UnmappedVirtual127();
    virtual void UnmappedVirtual128();
    virtual void UnmappedVirtual129();
    virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131();
    virtual void UnmappedVirtual132();
    virtual void UnmappedVirtual133();
    virtual void UnmappedVirtual134();
    virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136();
    virtual void UnmappedVirtual137();
    virtual void UnmappedVirtual138();
    virtual void UnmappedVirtual139();
    virtual void UnmappedVirtual140();
    virtual void UnmappedVirtual141();
    virtual void UnmappedVirtual142();
    virtual void UnmappedVirtual143();
    virtual void UnmappedVirtual144();
    virtual void UnmappedVirtual145();
    virtual void UnmappedVirtual146();
    virtual void UnmappedVirtual147();
    virtual void UnmappedVirtual148();
    virtual void UnmappedVirtual149();
    virtual void UnmappedVirtual150();
    virtual void UnmappedVirtual151();
    virtual void UnmappedVirtual152();
    virtual void UnmappedVirtual153();
    virtual void UnmappedVirtual154();
    virtual void UnmappedVirtual155();
    virtual void UnmappedVirtual156();
    virtual void UnmappedVirtual157();
    virtual void UnmappedVirtual158();
    virtual void UnmappedVirtual159();
    virtual void UnmappedVirtual160();
    virtual void UnmappedVirtual161();
    virtual void UnmappedVirtual162();
    virtual void UnmappedVirtual163();
    virtual void UnmappedVirtual164();
    virtual void UnmappedVirtual165();
    virtual void UnmappedVirtual166();
    virtual void UnmappedVirtual167();
    virtual void UnmappedVirtual168();
    virtual void UnmappedVirtual169();
    virtual void UnmappedVirtual170();
    virtual void UnmappedVirtual171();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
};

// The vector return storage and argument copies are passed indirectly.
void CombatUtilities_GetTargetAttackLocation(NiPoint3& result, TESObjectREFR* target, ACTOR_LOS_LOCATION location);
void CombatUtilities_GetProjectedPointForTarget_NiPoint3_NiPoint3_NiPoint3_float_float_bool(NiPoint3& result, NiPoint3& startCopy, NiPoint3& targetCopy, NiPoint3& velocityCopy,
    float speed, float gravity, bool useHighArc);
void CombatUtilities_GetAngleToProjectedPoint(NiPoint3& result, NiPoint3& startCopy, NiPoint3& projectedCopy);

// src: PC_PDB_2019 0x1410aeed0
// Q14: Reuse the attack-location and projection storage after copying their coordinates.
NiPoint3* CombatUtilities_GetAngleToProjectedTarget(NiPoint3* result, const NiPoint3& startLocation, TESObjectREFR* target,
    float speed, float gravity, ACTOR_LOS_LOCATION location)
{
    if (!target) {
        result->x = NiPoint3_ZERO_2;
        result->y = NiPoint3_ZERO_y;
        result->z = NiPoint3_ZERO_z;
        return result;
    }

    // The caller-owned argument copies are aligned for indirect passing.
    struct ProjectionScratch {
        __declspec(align(16)) NiPoint3 velocity;
        __declspec(align(16)) NiPoint3 startCopy;
        __declspec(align(16)) NiPoint3 velocityCopy;
        __declspec(align(16)) NiPoint3 targetCopy;
        __declspec(align(16)) NiPoint3 projected;
    } scratch;

    target->GetLinearVelocity(scratch.velocity);
    CombatUtilities_GetTargetAttackLocation(scratch.startCopy, target, location);
    scratch.velocityCopy.x = scratch.velocity.x;
    scratch.velocityCopy.y = scratch.velocity.y;
    scratch.velocityCopy.z = scratch.velocity.z;

    scratch.targetCopy.x = scratch.startCopy.x;
    scratch.targetCopy.y = scratch.startCopy.y;
    scratch.targetCopy.z = scratch.startCopy.z;

    scratch.startCopy.x = startLocation.x;
    scratch.startCopy.y = startLocation.y;
    scratch.startCopy.z = startLocation.z;

    const float startZ = startLocation.z;
    const float startY = startLocation.y;
    const float startX = startLocation.x;
    CombatUtilities_GetProjectedPointForTarget_NiPoint3_NiPoint3_NiPoint3_float_float_bool(scratch.projected, scratch.startCopy, scratch.targetCopy, scratch.velocityCopy, speed, gravity, false);

    scratch.targetCopy.x = scratch.projected.x;
    scratch.targetCopy.y = scratch.projected.y;
    scratch.targetCopy.z = scratch.projected.z;
    scratch.projected.x = startX;
    scratch.projected.y = startY;
    scratch.projected.z = startZ;
    CombatUtilities_GetAngleToProjectedPoint(*result, scratch.projected, scratch.targetCopy);
    return result;
}
}   // namespace ns_CombatUtilities_GetAngleToProjectedTarget

// @f4 0x1410b6680
namespace ns_CombatUtilities_CalculatePathingHeightOffset {
extern const float fCombatPathingHeightOffsetMult_uValue_str;

// Vertical gap between two spans.
float CombatUtilities_CalculatePathingHeightOffset(const NiPoint3& a, const NiPoint3& b, float heightA, float heightB) {
    float aZ = a.z;
    float bZ = b.z;
    float gap;
    if (!(aZ + heightA >= bZ)) {
        gap = bZ - aZ - heightA;
    } else if (!(bZ + heightB >= aZ)) {
        gap = aZ - bZ - heightB;
    } else {
        gap = 0.0f;
    }
    return fCombatPathingHeightOffsetMult_uValue_str * gap;
}
}   // namespace ns_CombatUtilities_CalculatePathingHeightOffset

// @f4 0x1410b66f0
namespace ns_CombatUtilities_CalculatePathingDistanceSquared_Actor_NiPoint3_float {
struct Object;

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

float Actor_GetHeight();
void CombatUtilities_CalculatePathingDistanceSquared_NiPoint3_NiPoint3_float_float(void*, unsigned __int64, float, float);

void CombatUtilities_CalculatePathingDistanceSquared_Actor_NiPoint3_float(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	float r0 = Actor_GetHeight();
	CombatUtilities_CalculatePathingDistanceSquared_NiPoint3_NiPoint3_float_float(&apThis->kd0, auiArg1, r0, afArg2);
}
}   // namespace ns_CombatUtilities_CalculatePathingDistanceSquared_Actor_NiPoint3_float

// @f4 0x1410b6740
namespace ns_CombatUtilities_CalculatePathingDistanceSquared_NiPoint3_NiPoint3_float_float {
// A three-float point.  src: reasoned name
struct Vec3
{
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
};

// Scales the vertical separation before it is squared.  src: reasoned name
extern "C" float fCombatPathingHeightOffsetMult_uValue_str;

// Squared distance between two vertical spans.  src: reasoned name
float CombatUtilities_CalculatePathingDistanceSquared_NiPoint3_NiPoint3_float_float(const Vec3* a, const Vec3* b, float heightA, float heightB)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;

    float dz;
    if (!(a->z + heightA >= b->z))
        dz = b->z - a->z - heightA;
    else if (!(b->z + heightB >= a->z))
        dz = a->z - b->z - heightB;
    else
        dz = 0.0f;

    float scaled = fCombatPathingHeightOffsetMult_uValue_str * dz;
    return dx * dx + dy * dy + scaled * scaled;
}
}   // namespace ns_CombatUtilities_CalculatePathingDistanceSquared_NiPoint3_NiPoint3_float_float

// @f4 0x1410b6950
namespace ns_CombatUtilities_CalculateAnticipatedMeleeDistanceSquared {
// src: PC_PDB_2019 0x1410b6950 (declaration types; members are read and written at byte offsets)

extern float fCombatAnticipatedLocationMinTime_uValue_str;
float CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3(uint8_t*, uint8_t*, uint8_t*, uint8_t*);
uint64_t CalculateAnticipatedPathLocation_CombatUtilities(uint64_t, float, uint8_t*);
void CombatUtilities_CalculateAnticipatedLocationSimple(uint8_t*, float, uint8_t*);

float CombatUtilities_CalculateAnticipatedMeleeDistanceSquared(uint8_t* a0, uint8_t* a1, float a2)
{
    uint64_t l38[2];
    uint64_t l28[2];
    uint64_t v0;
    float t0;
    float t1;
    uint8_t t2;
    uint64_t r3;
    float t4;
    float t5;
    uint8_t t6;
    uint64_t r7;
    float r8;
    if (((uint64_t)a0 != (uint64_t)0)) {
        if (((uint64_t)a1 != (uint64_t)0)) {
            if (!(a2 >= fCombatAnticipatedLocationMinTime_uValue_str)) {
                t0 = *(float*)(a0 + 0xd4);
                *(float*)((uint8_t*)l28) = *(float*)(a0 + 0xd0);
                t1 = *(float*)(a0 + 0xd8);
                *(float*)((uint8_t*)l28 + 0x4) = t0;
                *(float*)((uint8_t*)l28 + 0x8) = t1;
            } else {
                t2 = *(uint8_t*)(a0 + 0x1a);
                r3 = CalculateAnticipatedPathLocation_CombatUtilities(((t2 == (uint8_t)0x41) ? (uint64_t)a0 : (uint64_t)0), a2, ((uint8_t*)l28));
                if (((uint8_t)r3 == (uint8_t)0x0)) {
                    CombatUtilities_CalculateAnticipatedLocationSimple(a0, a2, ((uint8_t*)l28));
                }
            }
            if (!(a2 >= fCombatAnticipatedLocationMinTime_uValue_str)) {
                t4 = *(float*)(a1 + 0xd4);
                *(float*)((uint8_t*)l38) = *(float*)(a1 + 0xd0);
                t5 = *(float*)(a1 + 0xd8);
                *(float*)((uint8_t*)l38 + 0x4) = t4;
                *(float*)((uint8_t*)l38 + 0x8) = t5;
                v0 = 0;
            } else {
                t6 = *(uint8_t*)(a1 + 0x1a);
                r7 = CalculateAnticipatedPathLocation_CombatUtilities(((t6 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0), a2, ((uint8_t*)l38));
                if (((uint8_t)r7 == (uint8_t)0x0)) {
                    CombatUtilities_CalculateAnticipatedLocationSimple(a1, a2, ((uint8_t*)l38));
                }
                v0 = ((t6 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0);
            }
            r8 = CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3(a0, ((uint8_t*)l28), a1, ((uint8_t*)l38));
            return r8;
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedMeleeDistanceSquared

// @f4 0x1410b6a90
namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR {
extern "C" void TESObjectREFR_GetWorldLocation(void* self, void* out);
extern "C" void BGSWorldLocation_GetDistanceSquared(void* a, void* b);

extern "C" void CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(void* self, void* arg)
{
    uint8_t buf38[0x18];
    uint8_t buf20[0x18];
    TESObjectREFR_GetWorldLocation(self, buf38);
    TESObjectREFR_GetWorldLocation(arg, buf20);
    BGSWorldLocation_GetDistanceSquared(buf38, buf20);
}
}   // namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR

// @f4 0x1410b6ad0
namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation {
struct Localm28;

struct Localm28
{
	char pad00[0x20];
};

void TESObjectREFR_GetWorldLocation(unsigned __int64, void*);
void BGSWorldLocation_GetDistanceSquared(void*, unsigned __int64);

void CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	TESObjectREFR_GetWorldLocation(auiArg0, &kLocalm28);
	BGSWorldLocation_GetDistanceSquared(&kLocalm28, auiArg1);
}
}   // namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation

// @f4 0x1410b6b00
namespace ns_CombatUtilities_CalculateDistanceSquared_BGSWorldLocation_BGSWorldLocation {
void BGSWorldLocation_GetDistanceSquared();

void CombatUtilities_CalculateDistanceSquared_BGSWorldLocation_BGSWorldLocation(void)
{
    BGSWorldLocation_GetDistanceSquared();
    return;
}
}   // namespace ns_CombatUtilities_CalculateDistanceSquared_BGSWorldLocation_BGSWorldLocation

// @f4 0x1410b6b10
namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3 {
struct CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3_Owner {
    char pad[0xd0];
    float position[4];
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3_Owner* self, const float* other)
{
    __m128 a = _mm_load_ps(self->position);
    __m128 delta;
    delta.m128_f32[0] = other[0];
    delta.m128_f32[1] = other[1];
    delta.m128_f32[2] = other[2];
    __m128 d = _mm_sub_ps(a, delta);
    __m128 sq = _mm_mul_ps(d, d);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    return _mm_cvtss_f32(sq);
}
}   // namespace ns_CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3

// @f4 0x1410b6b70
namespace ns_CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor {
struct Arg1;
struct Object;

struct Memberd0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xd0];
	Memberd0_Arg1 kd0;
};

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xd0];
	Memberd0_Object kd0;
};

void CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3(Object*, void*, Arg1*, void*);

void CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor(Object* apThis, Arg1* apArg1)
{
	CombatUtilities_CalculateMeleeDistanceSquared_Actor_NiPoint3_Actor_NiPoint3(apThis, &apThis->kd0, apArg1, &apArg1->kd0);
}
}   // namespace ns_CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor

// @f4 0x1410b6e20
namespace ns_CombatUtilities_CalculateBoundDistanceSquared_TESObjectREFR_TESObjectREFR {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
};
struct NiMatrix3 {
  __m128 axis[3];
};
struct ReferenceMethods;
struct Reference {
  const ReferenceMethods *methods;
  char formAndReferenceData[0xc8];
  NiPoint3 position;
  NiMatrix3 TESObjectREFR_GetOrientation() const;
};

typedef NiPoint3 (Reference::*BoundGetter)() const;
struct ReferenceMethods {
  void *formAndReferenceMethods[147];
  BoundGetter minimum;
  BoundGetter maximum;
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
struct OrientedBox {
  unsigned short flags;
  unsigned char group, options;
  NiMatrix3 rotation;
  NiPoint3 center, extent;
  OrientedBox(const NiMatrix3 &basis, const NiPoint3 &low, const NiPoint3 &high)
      : flags(0), group(CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType), options(0), rotation(basis) {
    center = (low + high) * 0.5f;
    extent = (high - low) * 0.5f;
  }
};
typedef float (*BoxDistance)(const OrientedBox &, const OrientedBox &);
extern BoxDistance **CombatMathUtilities_pCalculateDistanceFunctionArray;

float CombatUtilities_CalculateBoundDistanceSquared_TESObjectREFR_TESObjectREFR(const Reference &first, const Reference &second) {
  OrientedBox left(first.TESObjectREFR_GetOrientation(),
                   first.position + (first.*first.methods->minimum)(),
                   first.position + (first.*first.methods->maximum)());
  OrientedBox right(second.TESObjectREFR_GetOrientation(),
                    second.position + (second.*second.methods->minimum)(),
                    second.position + (second.*second.methods->maximum)());
  const float distance = CombatMathUtilities_pCalculateDistanceFunctionArray[left.group][right.group](left, right);
  return distance * distance;
}
}   // namespace ns_CombatUtilities_CalculateBoundDistanceSquared_TESObjectREFR_TESObjectREFR

// @f4 0x1410b8170
namespace ns_CombatUtilities_IsOffensiveItem {
// src: modding community
enum ENUM_FORM_ID : int {
    kEnchantment = 0x18,
    kSpell = 0x19,
    kScroll = 0x1A,
    kWeapon = 0x2B,
    kAmmo = 0x2C,
    kShout = 0x7B
};

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    ENUM_FORM_ID GetFormType() const
    {
        return static_cast<ENUM_FORM_ID>(formType);
    }
};

// src: modding community
class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

// src: modding community
class TESBoundObject : public TESForm {
    int16_t boundMinX, boundMinY, boundMinZ;
    int16_t boundMaxX, boundMaxY, boundMaxZ;
    uint32_t : 32;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: modding community
class BGSKeywordForm {
protected:
    virtual ~BGSKeywordForm();

    const void* keywordInterface;
    const void* keywords;
    uint32_t keywordCount;
};

// src: modding community
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
    struct EffectList {
        BSTArrayHeapAllocator storage;
        BSTArrayBase entries;
    };

    EffectList effects;

public:
    int32_t hostileCount;
};

class TESWordOfPower;
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};

// src: modding community
class BGSMenuDisplayObject {
protected:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject;
};

// src: modding community
class BGSEquipType {
protected:
    virtual ~BGSEquipType();

    const void* equipSlot;
};

// src: modding community
class TESDescription {
protected:
    virtual ~TESDescription();

    uint32_t fileOffset;
    uint32_t descriptionLength;
    void* descriptionText;
};

// src: RTTI
class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription {
public:
    enum VariationID : int {};

    struct Variation {
        TESWordOfPower* word;
        SpellItem* spell;
        float recoveryTime;
    };

    VariationID GetHighestVariation() const;

    Variation variations[3];
};

// src: modding community
class BGSModelMaterialSwap {
protected:
    virtual ~BGSModelMaterialSwap();

    const char* modelName;
    const void* textures;
    const void* materials;
    const void* addons;
    const void* materialSwap;
    uint64_t : 64;
    uint64_t : 64;
};

// src: modding community
class TESIcon {
protected:
    virtual ~TESIcon();

    const char* textureName;
};

// src: modding community
class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();

    EnchantmentItem* formEnchanting;
    uint16_t amount;
};

// src: RTTI
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon,
                      public TESEnchantableForm {
public:
    enum WeaponType : uint8_t { kStaff = 8 };

    struct InstanceData {
        const void* attackSound;
        const void* attackSound2D;
        const void* attackLoopSound;
        const void* attackFailSound;
        const void* idleSound;
        const void* equipSound;
        const void* unequipSound;
        const void* blockBashImpactData;
        const void* impactDataSet;
        const void* npcAmmoList;
        const void* ammo;
        const void* equipSlot;
        const void* effect;
        const void* aimModel;
        const void* zoomData;
        const void* rangedData;
        const void* damageTypes;
        const void* keywords;
        const void* materialSwaps;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint64_t : 64;
        uint32_t : 32;
        uint16_t : 16;
        uint8_t : 8;
        WeaponType weaponType;
    };

private:
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

public:
    InstanceData weaponData;
};

class TBO_InstanceData;

// src: PC_PDB_2019 0x1410b8170
class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
};

// src: PC_PDB_2019 0x1410b8170
bool CombatUtilities::IsOffensiveItem(const BGSObjectInstance& arItem)
{
    const TESForm* item = arItem.pObject;
    bool isOffensive = false;
    switch (item->GetFormType()) {
    case kEnchantment:
    case kSpell:
    case kScroll:
        isOffensive = static_cast<const MagicItem*>(item)->hostileCount > 0;
        break;
    case kWeapon: {
        const TESObjectWEAP* weapon = static_cast<const TESObjectWEAP*>(item);
        isOffensive = true;
        if (weapon->weaponData.weaponType == TESObjectWEAP::kStaff) {
            const EnchantmentItem* enchantment = weapon->formEnchanting;
            if (!enchantment || enchantment->hostileCount <= 0) {
                isOffensive = false;
            }
        }
        break;
    }
    case kAmmo:
        isOffensive = true;
        break;
    case kShout: {
        const TESShout* shout = static_cast<const TESShout*>(item);
        const SpellItem* spell = shout->variations[shout->GetHighestVariation()].spell;
        if (!spell) {
            isOffensive = false;
        } else {
            isOffensive = spell->hostileCount > 0;
        }
        break;
    }
    }
    return isOffensive;
}
}   // namespace ns_CombatUtilities_IsOffensiveItem

// @f4 0x1410b8260
namespace ns_CombatUtilities_IsSecondaryItem {
uint8_t CombatUtilities_IsSecondaryItem(uint64_t arg1)
{
    uint8_t result;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value31 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (!(value31 != 0x2b)) {
        const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value91 == 0)) {
            const uint32_t value181 = *reinterpret_cast<const uint32_t*>(value91 + 0x110);
            result = (static_cast<uint8_t>((value181 >> 0x17)) & 1);
        } else {
            const uint32_t value301 = *reinterpret_cast<const uint32_t*>(value1 + 0x2a8);
            result = (static_cast<uint8_t>((value301 >> 0x17)) & 1);
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_CombatUtilities_IsSecondaryItem

// @f4 0x1410b82a0
namespace ns_CombatUtilities_CalculateAttackRange {
// addr: 0x1410b82a0
// src: reasoned name -- wrapper passing a zeroed byte and a pointer to arg1 to CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f

void CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f(void*, void*, void*, void*);

struct Flag { char c; };

void CombatUtilities_CalculateAttackRange(void* a, void* b)
{
    Flag flag = {};
    void* ctx = &a;
    CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f(a, b, &flag, &ctx);
}
}   // namespace ns_CombatUtilities_CalculateAttackRange

// @f4 0x1410b82e0
namespace ns_CombatUtilities_CalculateAccurateAttackRange {
struct Value
{
    void*  m_pSelf;    // 0x00
    void** m_ppArg2;   // 0x08
};

struct Flag
{
    unsigned char m_uValue;  // 0x00
};

extern "C" float CalculateActorRange_lambda_303410dd_lambda_45b2f58a(void* self, void* arg2, Flag* flag, Value* value);

float CombatUtilities_CalculateAccurateAttackRange(void* self, void* arg2)
{
    Flag flag = Flag();
    Value value;
    value.m_pSelf = self;
    value.m_ppArg2 = &arg2;
    return CalculateActorRange_lambda_303410dd_lambda_45b2f58a(self, arg2, &flag, &value);
}
}   // namespace ns_CombatUtilities_CalculateAccurateAttackRange

// @f4 0x1410b8320
namespace ns_CombatUtilities_CalculateMeleeAttackRange {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" float CalculateActorRange_lambda_5479c1d4_lambda_cb0c6d3a(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
float CombatUtilities_CalculateMeleeAttackRange(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    return CalculateActorRange_lambda_5479c1d4_lambda_cb0c6d3a(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace ns_CombatUtilities_CalculateMeleeAttackRange

// @f4 0x1410b8360
namespace ns_CombatUtilities_CalculatePhysicalAttackRange {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" float CalculateActorRange_lambda_563a82c3_lambda_ba5e8452(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
float CombatUtilities_CalculatePhysicalAttackRange(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    return CalculateActorRange_lambda_563a82c3_lambda_ba5e8452(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace ns_CombatUtilities_CalculatePhysicalAttackRange

// @f4 0x1410b83a0
namespace ns_CombatUtilities_CalculatePrimaryAttackRange {
// Runs the visitor over the object with the context.  src: reasoned name
extern "C" void CalculateActorRange_lambda_855d791c_lambda_e8bcdb62(void* a1, void* a2, unsigned char* aFlag, void** aContext);

// The completion flag.  src: reasoned name
struct Flag
{
    unsigned char m_uValue;  // 0x00
};

// Runs the visitor with the parameter as its context.
// src: reasoned name
void CombatUtilities_CalculatePrimaryAttackRange(void* self, void* a2)
{
    Flag flag = Flag();
    void** p = &self;
    CalculateActorRange_lambda_855d791c_lambda_e8bcdb62(self, a2, (unsigned char*)&flag, (void**)&p);
}
}   // namespace ns_CombatUtilities_CalculatePrimaryAttackRange

// @f4 0x1410b83e0
namespace ns_CombatUtilities_CalculateItemAttackRange {
float CalculateActorRange_lambda_275958fa_lambda_d3c7e972(void* apAttacker, void* apTarget, char* arItemFunctor, void*** arRangeFunctor);  // CalculateActorRange<...>  // src: PDB 1.10.155

// CombatUtilities::CalculateItemAttackRange  // src: PDB 1.10.155
float CombatUtilities_CalculateItemAttackRange(void* apAttacker, void* apTarget)
{
    char itemFunctor[1] = {};
    void** rangeFunctor;
    rangeFunctor = &apAttacker;
    return CalculateActorRange_lambda_275958fa_lambda_d3c7e972(apAttacker, apTarget, itemFunctor, &rangeFunctor);
}
}   // namespace ns_CombatUtilities_CalculateItemAttackRange

// @f4 0x1410b8420
namespace ns_CombatUtilities_IsInAttackRange {
class TESWorldSpace;

class BGSWorldLocation
{
public:
    float GetDistanceSquared(const BGSWorldLocation& akOther) const;

    float fX;
    float fY;
    float fZ;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR : public TESForm
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR
{
};

struct AttackRangeLambda1
{
    bool bFlag;
};

struct AttackRangeLambda2
{
    explicit AttackRangeLambda2(Actor*& arpAttacker) : rpAttacker(arpAttacker) {}

    Actor*& rpAttacker;
};

float CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f(Actor* apActor, TESObjectREFR* apTarget, const AttackRangeLambda1& akFirst, const AttackRangeLambda2& akSecond);

struct CheckDistanceProxy
{
    float fDistSq;
    float fRadius;

    CheckDistanceProxy operator+(float afExtra) const
    {
        CheckDistanceProxy res = { fDistSq, fRadius + afExtra };
        return res;
    }

    bool IsWithin() const
    {
        return fDistSq < (fRadius * fRadius);
    }
};

class CombatUtilities
{
public:
    static bool IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget, float afAdditionalRange);
};

// src: PC_PDB_2019 0x1410b8420
bool CombatUtilities::IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget, float afAdditionalRange)
{
    bool bResult = false;
    if (apAttacker && apTarget)
    {
        Actor* pAttacker;
        AttackRangeLambda1 firstLambda = {};
        AttackRangeLambda2 secondLambda(pAttacker);
        pAttacker = apAttacker;

        float fRange = CalculateActorRange_lambda_cfb6b9c1_lambda_5917634f(apAttacker, apTarget, firstLambda, secondLambda);
        if (fRange > 0.0f)
        {
            BGSWorldLocation kAttackerLocation = apAttacker->GetWorldLocation();
            BGSWorldLocation kTargetLocation = apTarget->GetWorldLocation();
            CheckDistanceProxy proxy = { kAttackerLocation.GetDistanceSquared(kTargetLocation), fRange };
            bResult = (proxy + afAdditionalRange).IsWithin();
        }
    }
    return bResult;
}
}   // namespace ns_CombatUtilities_IsInAttackRange

// @f4 0x1410b84e0
namespace ns_CombatUtilities_CalculateDesiredAttackRange {
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

class Actor;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Closure of the lambda CalculateDesiredAttackRange passes to the equipped item array's ForEach
// (<lambda_e3ac6f6d84d26a216dd9b9a412f0bc76>): the attacker and the range, by reference.
struct FindMinimumItemRange
{
    Actor*& rpAttacker;
    float& rfRange;
};

class EquippedItemArray
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although objects with destructors
    // are alive across these calls, which under /EHsc means they could not throw.
    BSContainer::ForEachResult ForEach(const FindMinimumItemRange& akFunctor) const throw();
};

class AIProcess
{
public:
    BSSpinLock* GetEquippedItemArrayLock() const;                // AIProcess::GetEquippedItemArray (not in the map): the array's lock
    EquippedItemArray* GetEquippedItemArray() const throw(); // AIProcess::GetEquippedItemArray (not in the map). Q14: throw() as above
};

class CombatInventory
{
public:
    // fOptimalMaxRange (+0x1b8).
    float QOptimalMaxRange() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x1b8); }
};

class CombatController
{
public:
    // The inventory (+0x50).
    CombatInventory* QInventory() const { return *reinterpret_cast<CombatInventory* const*>(reinterpret_cast<const char*>(this) + 0x50); }
};

class Actor : public TESObjectREFR
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    CombatController* QCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x328); }
};

extern float fCombatMaximumRange_uValue_str;       // the longest desired attack range
extern const float real_7f7fffff; // the largest float (FLT_MAX)

class CombatUtilities
{
public:
    static float CalculateDesiredAttackRange(Actor* apAttacker, TESObjectREFR* apTarget);
    // Q14: declared throw() for the bytes, as EquippedItemArray::ForEach above.
    static float GetWeaponReach(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) throw();
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

// src: PC_PDB_2019 0x1410b84e0
float CombatUtilities::CalculateDesiredAttackRange(Actor* apAttacker, TESObjectREFR* apTarget)
{
    float frange = 0.0f;
    frange = real_7f7fffff;
    if (apAttacker->QCombatController())
        return apAttacker->QCombatController()->QInventory()->QOptimalMaxRange();
    {
        AIProcess* pProcess = apAttacker->QCurrentProcess();
        FindMinimumItemRange kFunctor = { apAttacker, frange };
        BSAutoLock<BSSpinLock> kLock(pProcess->GetEquippedItemArrayLock());
        if (EquippedItemArray* pArray = pProcess->GetEquippedItemArray())
            pArray->ForEach(kFunctor);
    }
    frange = frange >= real_7f7fffff ? GetWeaponReach(apAttacker, BGSObjectInstanceT<TESObjectWEAP>(0, 0)) : frange;
    if (frange >= fCombatMaximumRange_uValue_str)
        frange = fCombatMaximumRange_uValue_str;
    frange += GetAttackerTargetExtents(apAttacker, apTarget);
    return frange;
}
}   // namespace ns_CombatUtilities_CalculateDesiredAttackRange

// @f4 0x1410b87a0
namespace ns_CombatUtilities_CheckLocationBetween {
// Returns whether the directions from this point to a_first and to a_second are at least 90 degrees apart
// (their dot product is not positive).

struct NiPoint3;

struct __declspec(align(16)) AlignedPoint
{
	AlignedPoint(const NiPoint3& a_point);

	float x;  // 00
	float y;  // 04
	float z;  // 08
};

struct NiPoint3;

struct NiPoint3
{
	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}

	NiPoint3 operator-(const NiPoint3& a_rhs) const { return NiPoint3(x - a_rhs.x, y - a_rhs.y, z - a_rhs.z); }
	bool CombatUtilities_CheckLocationBetween(const NiPoint3& a_first, const NiPoint3& a_second) const;

	float x;  // 00
	float y;  // 04
	float z;  // 08
};

inline AlignedPoint::AlignedPoint(const NiPoint3& a_point) : x(a_point.x), y(a_point.y), z(a_point.z) {}

inline float Dot3(const AlignedPoint& a_lhs, const AlignedPoint& a_rhs)
{
	__m128 product = _mm_mul_ps(_mm_load_ps(&a_lhs.x), _mm_load_ps(&a_rhs.x));
	__m128 shuffled = _mm_shuffle_ps(product, product, 0x99);
	product = _mm_add_ss(product, shuffled);
	shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
	product = _mm_add_ss(product, shuffled);
	return _mm_cvtss_f32(product);
}

bool NiPoint3::CombatUtilities_CheckLocationBetween(const NiPoint3& a_first, const NiPoint3& a_second) const
{
	AlignedPoint first(a_first - *this);
	AlignedPoint second(a_second - *this);
	return !(Dot3(first, second) > 0.0f);
}
}   // namespace ns_CombatUtilities_CheckLocationBetween

// @f4 0x1410b8920
namespace ns_CombatUtilities_GetCombatDirection {
float fmodf_2(float x, float y);   // fmodf

extern float DEG_45_CombatUtilities;     // bucket width
extern float DEG_360_CombatUtilities;     // period
extern float real_3f000000;     // half
extern float real_3f800000;     // one

int CombatUtilities_GetCombatDirection(float angle)
{
    float a = fmodf_2(angle + real_3f000000 * DEG_45_CombatUtilities, DEG_360_CombatUtilities);
    if (!(a >= 0.0f))
        a += DEG_360_CombatUtilities;
    float scaled = a / DEG_45_CombatUtilities;
    float whole = (float)(int)scaled;
    if (!(scaled - whole >= 0.0f))
        whole -= real_3f800000;
    return (int)whole;
}
}   // namespace ns_CombatUtilities_GetCombatDirection

// @f4 0x1410b8aa0
namespace ns_CombatUtilities_GetAimAnglesFromVector_NiPoint3_NiPoint3_float_float {
struct Point
{
    float x, y, z;
};

struct Space;

void  ActorUtils_ApplyActorRotationInverse(Space* space, Point* point); // converts the point in place
void* CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(const Point* point, void* first, void* second);

// Converts a copy of the point into the given space and passes it on.
void* CombatUtilities_GetAimAnglesFromVector_NiPoint3_NiPoint3_float_float(const Point* point, Space* space, void* first, void* second)
{
    Point local;
    local.x = point->x;
    local.y = point->y;
    local.z = point->z;
    ActorUtils_ApplyActorRotationInverse(space, &local);
    return CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(&local, first, second);
}
}   // namespace ns_CombatUtilities_GetAimAnglesFromVector_NiPoint3_NiPoint3_float_float

// @f4 0x1410b8c70
namespace ns_lambda_8ed33b06_operator_call {
struct Condition
{
    uint8_t unk00[2];
    uint8_t kind;  // 0x02
    uint8_t flags; // 0x03, bit 0: expected result, bit 7: disabled
};

struct Subject
{
    uint8_t unk00[2];
    uint8_t kind; // 0x02
};

typedef bool (*Check_1410b8c70)(Condition* condition, Subject* subject);

// Check functions, by condition kind and then subject kind.
extern Check_1410b8c70** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct Holder
{
    uint32_t lambda_8ed33b06_operator_call(Condition* condition);

    Subject* subject; // 0x00
};

// Returns 0 when the condition is enabled and its check gives the expected result, otherwise 1.
uint32_t Holder::lambda_8ed33b06_operator_call(Condition* condition)
{
    if (!(condition->flags & 0x80))
    {
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->kind][subject->kind](condition, subject);
        if (result == static_cast<bool>(condition->flags & 1))
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_lambda_8ed33b06_operator_call

// @f4 0x1410b8ce0
namespace ns_lambda_99179ca0_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_99179ca0_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_99179ca0_operator_call

// @f4 0x1410b8d50
namespace ns_lambda_386d6b7f_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_386d6b7f_operator_call(Node** a, Node* b) {
    if ((b->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_lambda_386d6b7f_operator_call

// @f4 0x1410b8dc0
namespace ns_lambda_6d357fe9_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6d357fe9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_6d357fe9_operator_call

// @f4 0x1410b8df0
namespace ns_lambda_04ae16d1_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_04ae16d1_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_04ae16d1_operator_call
