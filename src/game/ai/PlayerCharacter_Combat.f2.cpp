// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x140efc560
namespace ns_PlayerCharacter_CanEnterIronSights {
class AIProcess;
class Actor;
class ActorStance {
public:
    bool a, b, c;
    ActorStance(bool x, bool y, bool z) : a(x), b(y), c(z) {}
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 Cross(const NiPoint3 &o) const { return NiPoint3(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Unitize() {
        float len = Length();
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv; y *= inv; z *= inv;
            return len;
        }
        x = 0.0f; y = 0.0f; z = 0.0f;
        return 0.0f;
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
    NiPoint3A() {}
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    __m128 Load() const { return _mm_load_ps(&x); }
};

extern NiPoint3 NiPoint3_UNIT_Z;
extern NiPoint3 NiPoint3_ZERO_2;
extern SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance;
extern SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance;
extern SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance;
extern SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount;
extern SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount;
extern SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck;

class PlayerCharacter;
extern bool PlayerCharacter_CanUseCover(PlayerCharacter const *self);
extern void PlayerCharacter_UpdateGunBlocked(PlayerCharacter *self, float afUpdateTime);
extern void GetLineOfFireData_float_NiPoint3_NiPoint3(float afDistance, class NiPoint3 & arLocation, class NiPoint3 & arVector);
extern float Actor_GetStanceEyeLevel(PlayerCharacter const *self, class ActorStance const & arStance);
extern float CalculatePickHitFraction_NiPoint3_NiPoint3_bool(class NiPoint3 const & arLocation, class NiPoint3 const & arVector, bool abProjectileLOS);
extern bool AIProcess_IsInCombatFurniture(AIProcess const *self);

struct GlobalFlags {
    char pad[0x8a];
    bool flag;
};
extern GlobalFlags *BSTSingletonSDMBase_pinstanceS_85;

struct PlayerCoverData {
    NiPoint3 coverLocation;
    NiPoint3 peekLocation;
    float peekTimer;
    float updateTimer;
    float blockedTimer;
    int peekState;
    bool gunBlocked;
};

class PlayerCharacter {
public:
    virtual void slot000();
    virtual void slot001();
    virtual void slot002();
    virtual void slot003();
    virtual void slot004();
    virtual void slot005();
    virtual void slot006();
    virtual void slot007();
    virtual void slot008();
    virtual void slot009();
    virtual void slot010();
    virtual void slot011();
    virtual void slot012();
    virtual void slot013();
    virtual void slot014();
    virtual void slot015();
    virtual void slot016();
    virtual void slot017();
    virtual void slot018();
    virtual void slot019();
    virtual void slot020();
    virtual void slot021();
    virtual void slot022();
    virtual void slot023();
    virtual void slot024();
    virtual void slot025();
    virtual void slot026();
    virtual void slot027();
    virtual void slot028();
    virtual void slot029();
    virtual void slot030();
    virtual void slot031();
    virtual void slot032();
    virtual void slot033();
    virtual void slot034();
    virtual void slot035();
    virtual void slot036();
    virtual void slot037();
    virtual void slot038();
    virtual void slot039();
    virtual void slot040();
    virtual void slot041();
    virtual void slot042();
    virtual void slot043();
    virtual void slot044();
    virtual void slot045();
    virtual void slot046();
    virtual void slot047();
    virtual void slot048();
    virtual void slot049();
    virtual void slot050();
    virtual void slot051();
    virtual void slot052();
    virtual void slot053();
    virtual void slot054();
    virtual void slot055();
    virtual void slot056();
    virtual void slot057();
    virtual void slot058();
    virtual void slot059();
    virtual void slot060();
    virtual void slot061();
    virtual void slot062();
    virtual void slot063();
    virtual void slot064();
    virtual void slot065();
    virtual void slot066();
    virtual void slot067();
    virtual void slot068();
    virtual void slot069();
    virtual void slot070();
    virtual void slot071();
    virtual void slot072();
    virtual void slot073();
    virtual void slot074();
    virtual void slot075();
    virtual void slot076();
    virtual void slot077();
    virtual void slot078();
    virtual void slot079();
    virtual void slot080();
    virtual void slot081();
    virtual void slot082();
    virtual void slot083();
    virtual void slot084();
    virtual void slot085();
    virtual void slot086();
    virtual void slot087();
    virtual void slot088();
    virtual void slot089();
    virtual void slot090();
    virtual void slot091();
    virtual void slot092();
    virtual void slot093();
    virtual void slot094();
    virtual void slot095();
    virtual void slot096();
    virtual void slot097();
    virtual void slot098();
    virtual void slot099();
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
    virtual bool Slot142();
    char pad0[0xd0 - 8];
    NiPoint3A location;
    char pad1[0x134 - 0xe0];
    unsigned stateFlags;
    char pad2[0x300 - 0x138];
    AIProcess *currentProcess;
    char pad3[0x698 - 0x308];
    PlayerCoverData CoverData;
    bool CanEnterIronSights();
};

// src: PC_PDB_2019 0x140efc560
bool PlayerCharacter::CanEnterIronSights() {
    bool bResult = true;
    if (PlayerCharacter_CanUseCover(this)) {
        PlayerCharacter_UpdateGunBlocked(this, 0.0f);
        if (CoverData.gunBlocked) {
            NiPoint3 location, vector;
            GetLineOfFireData_float_NiPoint3_NiPoint3(fPlayerCoverPeekLOFDistance.uValue.f, location, vector);
            NiPoint3 sideways = vector.Cross(NiPoint3_UNIT_Z);
            sideways.Unitize();
            CoverData.peekState = 0;
            if ((stateFlags & 0x3800) == 0x800) {
                ActorStance stance(false, true, false);
                if (CalculatePickHitFraction_NiPoint3_NiPoint3_bool(NiPoint3(location.x, location.y, Actor_GetStanceEyeLevel(this, stance) + this->location.z), vector, true) >= 1.0f)
                    CoverData.peekState = 1;
            }
            unsigned count = CoverData.peekState == 1 ? iPlayerCoverPeekOverIntervalCount.uValue.u : iPlayerCoverPeekIntervalCount.uValue.u;
            NiPoint3A offset(0.0f, 0.0f, fPlayerCoverMoveHeightCheck.uValue.f);
            __m128 sum = _mm_add_ps(this->location.Load(), offset.Load());
            NiPoint3 checkMovementLocation(sum.m128_f32[0], sum.m128_f32[1], sum.m128_f32[2]);
            float buffer = fPlayerCoverPeekBufferDistance.uValue.f;
            float total = (float)count * fPlayerCoverPeekIntervalDistance.uValue.f + buffer;
            float leftMax = CalculatePickHitFraction_NiPoint3_NiPoint3_bool(checkMovementLocation, sideways * total, false) * total - buffer;
            float rightBuffer = fPlayerCoverPeekBufferDistance.uValue.f;
            float rightMax = CalculatePickHitFraction_NiPoint3_NiPoint3_bool(checkMovementLocation, -sideways * total, false) * total - rightBuffer;
            NiPoint3 far = NiPoint3_ZERO_2;
            for (unsigned i = 1; i <= count; ++i) {
                if (CoverData.peekState > 1)
                    break;
                float dist = (float)i * fPlayerCoverPeekIntervalDistance.uValue.f;
                NiPoint3 step = sideways * dist;
                far = sideways * (fPlayerCoverPeekBufferDistance.uValue.f + dist);
                if (!(dist > leftMax) && CalculatePickHitFraction_NiPoint3_NiPoint3_bool(location + step, vector, true) >= 1.0f &&
                    CalculatePickHitFraction_NiPoint3_NiPoint3_bool(location + far, vector, true) >= 1.0f) {
                    CoverData.peekState = 3;
                } else if (!(dist > rightMax) && CalculatePickHitFraction_NiPoint3_NiPoint3_bool(location - step, vector, true) >= 1.0f &&
                           CalculatePickHitFraction_NiPoint3_NiPoint3_bool(location - far, vector, true) >= 1.0f) {
                    CoverData.peekState = 2;
                }
            }
            if (CoverData.peekState != 0) {
                CoverData.coverLocation = this->location;
                CoverData.peekLocation = CoverData.peekState == 1 ? CoverData.coverLocation
                                       : CoverData.peekState == 3 ? far + CoverData.coverLocation
                                                                  : CoverData.coverLocation - far;
                CoverData.peekTimer = -FLT_MAX;
            } else {
                bResult = false;
            }
        }
    } else if (currentProcess && AIProcess_IsInCombatFurniture(currentProcess)) {
        if (Slot142())
            bResult = false;
    }
    if (BSTSingletonSDMBase_pinstanceS_85->flag)
        bResult = false;
    return bResult;
}
}   // namespace ns_PlayerCharacter_CanEnterIronSights

// @f4 0x140f012f0
namespace ns_PlayerEvaluateCombatFunctor_operator_call_Actor {
// src: PC_PDB_2019 0x140f012f0
// The player's combat evaluation functor: a live combatant that is close enough
// and can detect the player is added to the player's combat list.

extern void* pPlayer_2;
extern unsigned int hPlayer_2;
extern float AITimer_fTimer;
extern float fCombatActiveCombatantLastSeenTime_uValue_str;
extern float fCombatActiveCombatantAttackRangeDistance_uValue_str;

bool CombatUtilities_IsInAttackRange(const void* apActor, const void* apTarget, float afRange);
int Actor_RequestDetectionLevel(const void* apPlayer, void* apActor, int aePriority);
void PlayerCharacter_AddActorToPlayerCombatList(const void* apPlayer, void* apActor);

struct CombatValue
{
    char m_pad00[0x48];
    float fValue; // 0x48
};

struct CombatState
{
    char m_pad00[0x48];
    CombatValue* pValue; // 0x48
};

class Actor
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual void V217();
    virtual void V218();
    virtual void V219();
    virtual void V220();
    virtual void V221();
    virtual void V222();
    virtual void V223();
    virtual void V224();
    virtual void V225();
    virtual void V226();
    virtual void V227();
    virtual void V228();
    virtual void V229();
    virtual void V230();
    virtual void V231();
    virtual void V232();
    virtual void V233();
    virtual void V234();
    virtual void V235();
    virtual void V236();
    virtual void V237();
    virtual void V238();
    virtual void V239();
    virtual void V240();
    virtual void V241();
    virtual void V242();
    virtual void V243();
    virtual void V244();
    virtual void V245();
    virtual void V246();
    virtual void V247();
    virtual void V248();
    virtual void V249();
    virtual void V250();
    virtual void V251();
    virtual void V252();
    virtual void V253();
    virtual bool V254();

    char m_pad08[0x320];
    CombatState* pState; // 0x328
    char m_pad330[0x50];
    unsigned int uiFormID; // 0x380
};

class PlayerEvaluateCombatFunctor
{
public:
    int iCount; // 0x00

    void operator()(Actor* apCombatant);
};

void PlayerEvaluateCombatFunctor::operator()(Actor* apCombatant)
{
    if (apCombatant->V254())
    {
        if (apCombatant->uiFormID == hPlayer_2)
        {
            unsigned int uiValue = *(const unsigned int*)&apCombatant->pState->pValue->fValue;

            float fDistance = AITimer_fTimer - *(const float*)&uiValue;
            if (fDistance < fCombatActiveCombatantLastSeenTime_uValue_str)
            {
                if (CombatUtilities_IsInAttackRange(apCombatant, pPlayer_2, fCombatActiveCombatantAttackRangeDistance_uValue_str))
                    ++iCount;
            }

            if (Actor_RequestDetectionLevel(pPlayer_2, apCombatant, 3) > 0)
                PlayerCharacter_AddActorToPlayerCombatList(pPlayer_2, apCombatant);
        }
    }
}
}   // namespace ns_PlayerEvaluateCombatFunctor_operator_call_Actor

// @f4 0x140f014f0
namespace ns_PlayerMagnetismUtil_ActorTargetFinder_CalculateMagnetism {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A& p) const {
        return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x));
    }
    float dot(const NiPoint3& p) const { return x*p.x + y*p.y + z*p.z; }
};
struct NiMatrix3 {
    NiPoint3A rows[3];
    NiPoint3 rotate(const NiPoint3& v) const {
        NiPoint3 r = {
            v.x*rows[0].x + v.y*rows[1].x + v.z*rows[2].x,
            v.x*rows[0].y + v.y*rows[1].y + v.z*rows[2].y,
            v.x*rows[0].z + v.y*rows[1].z + v.z*rows[2].z
        };
        return r;
    }
};
struct Actor { char referenceData[0xd0]; NiPoint3A position; };
struct DirectionTest {
    char state[0x10];
    NiPoint3 origin;
    NiPoint3 previous;
    NiPoint3 direction;
    char directionState[0x14];
    bool enabled;
};
extern float fMagnetismFalloffBorderMinRange_uValue_str, fMagnetismFalloffBorderMaxRange_uValue_str, fMagnetismMinActorWidth_uValue_str, fMagnetismFalloffBorderMaxMult_uValue_str, fMagnetismFalloffBorderMinMult_uValue_str;
extern float Actor_GetWidth(Actor*);
extern void NiMatrix3_FromEulerAnglesZXY(NiMatrix3*, float, float, float);

static float clamp(float const& value, float const& low, float const& high) {
    if (value > high) return high;
    if (value < low) return low;
    return value;
}

void PlayerMagnetismUtil_ActorTargetFinder_CalculateMagnetism(const DirectionTest& test, float& result, const NiPoint3& angle, Actor* actor, float margin) {
    result = 1.0f;
    if (actor && test.enabled) {
        NiPoint3A delta = actor->position - NiPoint3A(test.origin);
        float distance = sqrtf(delta.dot(delta));
        if (distance > fMagnetismFalloffBorderMaxRange_uValue_str) distance = fMagnetismFalloffBorderMaxRange_uValue_str;
        else if (distance < fMagnetismFalloffBorderMinRange_uValue_str) distance = fMagnetismFalloffBorderMinRange_uValue_str;
        float fraction = (distance - fMagnetismFalloffBorderMinRange_uValue_str) / (fMagnetismFalloffBorderMaxRange_uValue_str - fMagnetismFalloffBorderMinRange_uValue_str);
        float scale = fraction * (fMagnetismFalloffBorderMaxMult_uValue_str - fMagnetismFalloffBorderMinMult_uValue_str) + fMagnetismFalloffBorderMinMult_uValue_str;
        float minimumRadius = fMagnetismMinActorWidth_uValue_str;
        float radius = Actor_GetWidth(actor);
        float limit = ((minimumRadius > radius ? minimumRadius : radius) * 0.5f + margin) * scale;
        if (limit > 0.0f) {
            NiMatrix3 rotation;
            NiMatrix3_FromEulerAnglesZXY(&rotation, angle.z, angle.x, 0.0f);
            float projection = delta.dot(rotation.rotate(test.direction));
            projection = clamp(projection, -limit, limit);
            result = 1.0f - powf(fabsf(projection) / limit, 0.7f);
        }
    }
}
}   // namespace ns_PlayerMagnetismUtil_ActorTargetFinder_CalculateMagnetism
