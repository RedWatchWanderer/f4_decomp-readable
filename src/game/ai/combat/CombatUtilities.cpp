// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <malloc.h>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "BSSpinLock.h"

// @f4 0x1410af210
namespace ns_CombatUtilities_GetProjectedPointForTarget_NiPoint3_TESObjectREFR_float_float_ACTOR_LOS_LOCATION_bool {
struct Object;
struct TESObjectREFR;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172(void*);
};

struct TESObjectREFR
{
    float m0;
    float m4;
    float m8;
};

struct StackObj60
{
    float m0;
    float m4;
    float m8;
};

struct StackObj40
{
    float m0;
    float m4;
    float m8;
};

struct StackObj50
{
    float m0;
    float m4;
    float m8;
};

extern "C" void CombatUtilities_GetTargetAttackLocation(void*, void*, int, float);
extern "C" void CombatUtilities_GetProjectedPointForTarget_NiPoint3_NiPoint3_NiPoint3_float_float_bool(void*, void*, void*, void*, float, float, unsigned char);

void* CombatUtilities_GetProjectedPointForTarget_NiPoint3_TESObjectREFR_float_float_ACTOR_LOS_LOCATION_bool(void* aStartLocation, TESObjectREFR* apTarget, Object* afProjectileSpeed, float afProjectileGravity, float aeLOSLocation, int abHighArc, unsigned char apArg7)
{
    StackObj50 targetLoc;
    StackObj40 targetVelocity;
    StackObj60 tmp3;
    CombatUtilities_GetTargetAttackLocation(&targetLoc, afProjectileSpeed, abHighArc, afProjectileGravity);
    afProjectileSpeed->vf172(&targetVelocity);
    (&tmp3.m0)[0] = targetVelocity.m0;
    (&tmp3.m4)[0] = targetVelocity.m4;
    (&tmp3.m8)[0] = targetVelocity.m8;
    (&targetVelocity.m0)[0] = targetLoc.m0;
    (&targetVelocity.m4)[0] = targetLoc.m4;
    (&targetVelocity.m8)[0] = targetLoc.m8;
    (&targetLoc.m0)[0] = apTarget->m0;
    (&targetLoc.m4)[0] = apTarget->m4;
    (&targetLoc.m8)[0] = apTarget->m8;
    CombatUtilities_GetProjectedPointForTarget_NiPoint3_NiPoint3_NiPoint3_float_float_bool(aStartLocation, &targetLoc, &targetVelocity, &tmp3, afProjectileGravity, aeLOSLocation, apArg7);
    return aStartLocation;
}
}   // namespace ns_CombatUtilities_GetProjectedPointForTarget_NiPoint3_TESObjectREFR_float_float_ACTOR_LOS_LOCATION_bool

// @f4 0x1410afb60
namespace ns_CombatUtilities_ComputeProjectileTime_float_float_float {
extern "C" float cosf_2(float x);

extern "C" float CombatUtilities_ComputeProjectileTime_float_float_float(float a, float b, float c)
{
    float denom = cosf_2(b) * c;
    return a / denom;
}
}   // namespace ns_CombatUtilities_ComputeProjectileTime_float_float_float

// @f4 0x1410afba0
namespace ns_CombatUtilities_ComputeProjectileTime_Projectile_NiPoint3_bool {
// A 3D point.  src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

struct MovementController;

struct MovingActor {
    void CombatUtilities_ComputeProjectileTime_Projectile_NiPoint3_bool(const NiPoint3& target, bool immediate);

    uint8_t unk00[0xd0];
    NiPoint3 position;
};

MovementController* Projectile_GetProjectileBase(MovingActor* actor);
float Projectile_GetSpeed(MovingActor* actor);
void CombatUtilities_ComputeProjectileTime_BGSProjectile_NiPoint3_NiPoint3_bool_float(MovementController* controller, const NiPoint3& from, const NiPoint3& to, bool immediate, float speed);

// Moves the actor from its position toward target at its current speed.
void MovingActor::CombatUtilities_ComputeProjectileTime_Projectile_NiPoint3_bool(const NiPoint3& target, bool immediate) {
    MovementController* controller = Projectile_GetProjectileBase(this);
    NiPoint3 to = target;
    NiPoint3 from = position;
    CombatUtilities_ComputeProjectileTime_BGSProjectile_NiPoint3_NiPoint3_bool_float(controller, from, to, immediate, Projectile_GetSpeed(this));
}
}   // namespace ns_CombatUtilities_ComputeProjectileTime_Projectile_NiPoint3_bool

// @f4 0x1410afe60
namespace ns_CombatUtilities_CalculateProjectileTrajectory_Projectile_float_NiPoint3 {
struct NiPoint3 {
	float x, y, z;
};

class Projectile {
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();
	virtual void Unk4A();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual void Unk4D();
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Unk50();
	virtual void Unk51();
	virtual void Unk52();
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void Unk5D();
	virtual void Unk5E();
	virtual void Unk5F();
	virtual void Unk60();
	virtual void Unk61();
	virtual void Unk62();
	virtual void Unk63();
	virtual void Unk64();
	virtual void Unk65();
	virtual void Unk66();
	virtual void Unk67();
	virtual void Unk68();
	virtual void Unk69();
	virtual void Unk6A();
	virtual void Unk6B();
	virtual void Unk6C();
	virtual void Unk6D();
	virtual void Unk6E();
	virtual void Unk6F();
	virtual void Unk70();
	virtual void Unk71();
	virtual void Unk72();
	virtual void Unk73();
	virtual void Unk74();
	virtual void Unk75();
	virtual void Unk76();
	virtual void Unk77();
	virtual void Unk78();
	virtual void Unk79();
	virtual void Unk7A();
	virtual void Unk7B();
	virtual void Unk7C();
	virtual void Unk7D();
	virtual void Unk7E();
	virtual void Unk7F();
	virtual void Unk80();
	virtual void Unk81();
	virtual void Unk82();
	virtual void Unk83();
	virtual void Unk84();
	virtual void Unk85();
	virtual void Unk86();
	virtual void Unk87();
	virtual void Unk88();
	virtual void Unk89();
	virtual void Unk8A();
	virtual void Unk8B();
	virtual void Unk8C();
	virtual void Unk8D();
	virtual void Unk8E();
	virtual void Unk8F();
	virtual void Unk90();
	virtual void Unk91();
	virtual void Unk92();
	virtual void Unk93();
	virtual void Unk94();
	virtual void Unk95();
	virtual void Unk96();
	virtual void Unk97();
	virtual void Unk98();
	virtual void Unk99();
	virtual void Unk9A();
	virtual void Unk9B();
	virtual void Unk9C();
	virtual void Unk9D();
	virtual void Unk9E();
	virtual void Unk9F();
	virtual void UnkA0();
	virtual void UnkA1();
	virtual void UnkA2();
	virtual void UnkA3();
	virtual void UnkA4();
	virtual void UnkA5();
	virtual void UnkA6();
	virtual void UnkA7();
	virtual void UnkA8();
	virtual void UnkA9();
	virtual void UnkAA();
	virtual void UnkAB();
	virtual NiPoint3 GetVelocity() const;
	virtual void UnkAD();
	virtual void UnkAE();
	virtual void UnkAF();
	virtual void UnkB0();
	virtual void UnkB1();
	virtual void UnkB2();
	virtual void UnkB3();
	virtual void UnkB4();
	virtual void UnkB5();
	virtual void UnkB6();
	virtual void UnkB7();
	virtual void UnkB8();
	virtual void UnkB9();
	virtual void UnkBA();
	virtual void UnkBB();
	virtual void UnkBC();
	virtual void UnkBD();
	virtual void UnkBE();
	virtual void UnkBF();
	virtual void UnkC0();
	virtual void UnkC1();
	virtual void UnkC2();
	virtual void UnkC3();
	virtual void UnkC4();
	virtual void UnkC5();
	virtual void UnkC6();
	virtual void UnkC7();
	virtual void UnkC8();
	virtual void UnkC9();
	virtual void UnkCA();
	virtual void UnkCB();
	virtual void UnkCC();
	virtual void UnkCD();
	virtual void UnkCE();
	virtual void UnkCF();
	virtual void UnkD0();
	virtual void UnkD1();
	virtual void UnkD2();
	virtual void UnkD3();
	virtual void UnkD4();
	virtual void UnkD5();
	virtual void UnkD6();
	virtual void UnkD7();
	virtual void UnkD8();
	virtual float GetGravity() const;
	char pad0[0xd0 - sizeof(void*)];
	NiPoint3 position;
};

extern float CombatUtilities_fWorldGravity;

// addr: 0x1410afe60
// src: reasoned from PC_PDB_2019 0x1410afe60, CombatUtilities CalculateProjectileTrajectory
void CombatUtilities_CalculateProjectileTrajectory_Projectile_float_NiPoint3(const Projectile& arProjectile, float afTime, NiPoint3& arTrajectoryLocation)
{
	NiPoint3 projectileVelocity = arProjectile.GetVelocity();
	float fGravity = arProjectile.GetGravity();

	float fZ = projectileVelocity.z * afTime + arProjectile.position.z;
	float fY = projectileVelocity.y * afTime + arProjectile.position.y;
	float fX = projectileVelocity.x * afTime + arProjectile.position.x;
	NiPoint3 location;
	location.x = fX;
	location.y = fY;
	location.z = fZ;
	arTrajectoryLocation = location;

	float fDrop = 0.0f;
	if (fGravity > 0.0f) {
		fGravity = fGravity * 0.5f * CombatUtilities_fWorldGravity;
		float fDeltaX = arProjectile.position.x - location.x;
		float fDeltaY = arProjectile.position.y - location.y;
		fDrop = (fDeltaX * fDeltaX + fDeltaY * fDeltaY) * fGravity / (projectileVelocity.x * projectileVelocity.x + projectileVelocity.y * projectileVelocity.y);
	}
	arTrajectoryLocation.z = location.z - fDrop;
}
}   // namespace ns_CombatUtilities_CalculateProjectileTrajectory_Projectile_float_NiPoint3

// @f4 0x1410b0010
namespace ns_CombatUtilities_CalculateProjectileTrajectory_Projectile_NiPoint3_float_NiPoint3 {
// Stand-in vector used by the movement code.
struct Vec3 { float x, y, z; };

// The host class has a large vtable; the two calls used here live at vtable slots 172 and 217.
class Host {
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
    virtual void slot172(Vec3* out);   // 0x560
    virtual void slot173();
    virtual void slot174();
    virtual void slot175();
    virtual void slot176();
    virtual void slot177();
    virtual void slot178();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void slot183();
    virtual void slot184();
    virtual void slot185();
    virtual void slot186();
    virtual void slot187();
    virtual void slot188();
    virtual void slot189();
    virtual void slot190();
    virtual void slot191();
    virtual void slot192();
    virtual void slot193();
    virtual void slot194();
    virtual void slot195();
    virtual void slot196();
    virtual void slot197();
    virtual void slot198();
    virtual void slot199();
    virtual void slot200();
    virtual void slot201();
    virtual void slot202();
    virtual void slot203();
    virtual void slot204();
    virtual void slot205();
    virtual void slot206();
    virtual void slot207();
    virtual void slot208();
    virtual void slot209();
    virtual void slot210();
    virtual void slot211();
    virtual void slot212();
    virtual void slot213();
    virtual void slot214();
    virtual void slot215();
    virtual void slot216();
    virtual float slot217();           // 0x6c8
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;
    int unk0c8;
    int unk0cc;
    Vec3 position;  // 0xd0

    void CombatUtilities_CalculateProjectileTrajectory_Projectile_NiPoint3_float_NiPoint3(Vec3* dir, float factor, Vec3* out);
};

bool CombatUtilities_CalculateProjectileTrajectory_NiPoint3_NiPoint3_float_NiPoint3_float_NiPoint3(const Vec3* from, const Vec3* to, float scale, const Vec3* dir, float angle, Vec3* result);

void Host::CombatUtilities_CalculateProjectileTrajectory_Projectile_NiPoint3_float_NiPoint3(Vec3* dir, float factor, Vec3* out) {
    Vec3 local;
    slot172(&local);
    float scale = slot217();
    CombatUtilities_CalculateProjectileTrajectory_NiPoint3_NiPoint3_float_NiPoint3_float_NiPoint3(&position, &local, scale, dir, factor, out);
}
}   // namespace ns_CombatUtilities_CalculateProjectileTrajectory_Projectile_NiPoint3_float_NiPoint3

// @f4 0x1410b0090
namespace ns_CombatUtilities_CalculateProjectileTrajectory_NiPoint3_NiPoint3_float_NiPoint3_float_NiPoint3 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  Point &operator=(const Point &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  Point operator+(const Point &v) const {
    return Point(x + v.x, y + v.y, z + v.z);
  }
  Point operator-(const Point &v) const {
    return Point(x - v.x, y - v.y, z - v.z);
  }
  Point operator*(float scale) const {
    return Point(x * scale, y * scale, z * scale);
  }
  float squaredLength() const {
    Point squared(x * x, y * y, z * z);
    return squared.x + squared.y + squared.z;
  }
  float dot(const Point &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct Segment {
  Point origin, direction;
  float lengthSquared;
  Segment(const Point &start, const Point &end)
      : origin(start), direction(end - start),
        lengthSquared(direction.squaredLength()) {}
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;
extern float NiPoint3_ZERO_z;
extern float CombatUtilities_fWorldGravity;

struct Plane {
  unsigned short flags;
  unsigned char group, options;
  Point normal;
  float constant;
  Point origin;
  Plane() : flags(0), group(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType), options(0) {}
};

extern bool CombatMathUtilities_CalculateIntersection_CombatMathUtilities_5(const Segment &, const Plane &, float &, float &);

bool CombatUtilities_CalculateProjectileTrajectory_NiPoint3_NiPoint3_float_NiPoint3_float_NiPoint3(const Point &start, const Point &velocity,
                   float gravityScale, const Point &planeOrigin, float heading,
                   Point &result) {
  Segment segment(start, start + velocity);
  Plane plane;
  plane.normal.z = NiPoint3_ZERO_z;
  plane.normal.x = sinf(heading);
  plane.normal.y = cosf(heading);
  plane.constant = planeOrigin.dot(plane.normal);
  plane.origin = planeOrigin;
  float enter = 0.0f, leave = 0.0f;
  if (CombatMathUtilities_CalculateIntersection_CombatMathUtilities_5(segment, plane, enter, leave)) {
    float t = leave >= FLT_MAX ? enter : leave;
    Point hit = segment.origin + segment.direction * t;
    result = hit;
    float drop = 0.0f;
    if (gravityScale > 0) {
      float dx = start.x - hit.x, dy = start.y - hit.y;
      float distanceSquared = dx * dx + dy * dy;
      float speedSquared = velocity.x * velocity.x + velocity.y * velocity.y;
      drop = (0.5f * gravityScale * CombatUtilities_fWorldGravity) * distanceSquared /
             speedSquared;

    }
    result.z -= (gravityScale > 0.0f ? drop : 0.0f);
    return true;
  }
  return false;
}
}   // namespace ns_CombatUtilities_CalculateProjectileTrajectory_NiPoint3_NiPoint3_float_NiPoint3_float_NiPoint3

// @f4 0x1410b04d0
namespace ns_CombatUtilities_IsTargetWithinStrikeAngle_Actor_TESObjectREFR_BGSAttackData_float_float_bool {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

struct Object2
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void* Actor_GetActorRotation(void*, void*, void*);
void* CombatUtilities_IsTargetWithinStrikeAngle_CombatUtilities(void*, void*, void*, void*, void*, void*, float, void*, unsigned char);

void CombatUtilities_IsTargetWithinStrikeAngle_Actor_TESObjectREFR_BGSAttackData_float_float_bool(Object2* apArg1, Object* apArg2, void* apArg3, float apArg4, void* apArg5, unsigned char apArg6)
{
    unsigned char tmp[16];
    CombatUtilities_IsTargetWithinStrikeAngle_CombatUtilities(apArg1, apArg2, &apArg1->md0, (Actor_GetActorRotation(apArg1, tmp, apArg3)), &apArg2->md0, apArg3, apArg4, apArg5, apArg6);
}
}   // namespace ns_CombatUtilities_IsTargetWithinStrikeAngle_Actor_TESObjectREFR_BGSAttackData_float_float_bool

// @f4 0x1410b1680
namespace ns_CombatUtilities_GetMovementCollisionLayers {
struct Type;

struct Type
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type* BSTSingletonSDMBase_pinstanceS_53;

unsigned __int64 CombatUtilities_GetMovementCollisionLayers()
{

	return BSTSingletonSDMBase_pinstanceS_53->u290 & 0xfffffffffe2faecf;
}
}   // namespace ns_CombatUtilities_GetMovementCollisionLayers

// @f4 0x1410b16a0
namespace ns_CombatUtilities_CalculateMovementLOS_Actor_NiPoint3_NiPoint3_NiPoint3_TESObjectREFR_float {
struct Type;

struct Type
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type* BSTSingletonSDMBase_pinstanceS_53;
void CalculateLOSInternal_CombatUtilities(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void CombatUtilities_CalculateMovementLOS_Actor_NiPoint3_NiPoint3_NiPoint3_TESObjectREFR_float(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	CalculateLOSInternal_CombatUtilities(auiArg0, auiArg1, auiArg2, BSTSingletonSDMBase_pinstanceS_53->u290 & 0xfffffffffe2faecf, auiArg3, auiArg4, auiArg5);
}
}   // namespace ns_CombatUtilities_CalculateMovementLOS_Actor_NiPoint3_NiPoint3_NiPoint3_TESObjectREFR_float

// @f4 0x1410b16f0
namespace ns_CombatUtilities_CalculateMovementLOS_CombatUtilities {
// Line-of-sight style query: runs the pick CalculateLOSInternal_CombatUtilities with the global collision filter (minus a fixed set of
// layers) and reports success when it hits nothing in the way or when what it hit is the target itself.

struct CollisionSettings
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t filterMask;  // 290
};

extern CollisionSettings* BSTSingletonSDMBase_pinstanceS_53;

struct PickQuery
{
	bool CalculateLOSInternal_CombatUtilities(void* a_from, void* a_to, uint64_t a_filter, void* a_extra, void** a_hit, void* a_options);
	bool CombatUtilities_CalculateMovementLOS_CombatUtilities(void* a_target, void* a_from, void* a_to, void* a_extra, void** a_hit, void* a_options);
};

bool PickQuery::CombatUtilities_CalculateMovementLOS_CombatUtilities(void* a_target, void* a_from, void* a_to, void* a_extra, void** a_hit, void* a_options)
{
	void* hit = 0;
	return CalculateLOSInternal_CombatUtilities(a_from, a_to, BSTSingletonSDMBase_pinstanceS_53->filterMask & ~0x1D05130ull, a_extra, a_hit ? a_hit : &hit,
	                     a_options) ||
	       (a_hit ? *a_hit == a_target : hit == a_target);
}
}   // namespace ns_CombatUtilities_CalculateMovementLOS_CombatUtilities

// @f4 0x1410b17b0
namespace ns_CombatUtilities_CalculateObstacleLOS {
struct Type;

struct Type
{
	char pad00[0x290];
	unsigned __int64 u290;
};

extern Type* BSTSingletonSDMBase_pinstanceS_53;
void CalculateLOSInternal_CombatUtilities(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void CombatUtilities_CalculateObstacleLOS(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	CalculateLOSInternal_CombatUtilities(0, auiArg0, auiArg1, BSTSingletonSDMBase_pinstanceS_53->u290 & 0xffffffffbe2faecf, auiArg2, auiArg3, auiArg4);
}
}   // namespace ns_CombatUtilities_CalculateObstacleLOS

// @f4 0x1410b1cf0
namespace ns_CombatUtilities_CheckLOS {
// src: PC_PDB_2019 0x1410b1cf0
extern float AITimer_fTimer; // current AI time

struct AITimeStamp
{
    float fTime;
};

static inline float GetElapsed(AITimeStamp aTime) { return AITimer_fTimer - aTime.fTime; }

class DetectionState
{
public:
    virtual ~DetectionState();
    virtual void DeleteThis();
    long m_uiRefCount;
    char pad0c[0x3c];
    AITimeStamp kLOSTime; // +0x48
    char pad4c[4];
    unsigned int uiFlags;           // +0x50
    bool GetLOS() const { return (uiFlags >> 3) & 1; }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() { if (_InterlockedDecrement(&m_uiRefCount) == 0) DeleteThis(); }
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class Actor : public TESObjectREFR
{
public:
    DetectionState* GetDetectionState(Actor* apTarget);
};

class CombatUtilities
{
public:
    static bool CalculateLOS(Actor* apActor, TESObjectREFR* apTarget, const NiPoint3& arFrom, const NiPoint3& arTo, int aiLOSFlags) throw();
    static bool CheckLOS(Actor& arActor, Actor& arTarget);
};

bool CombatUtilities::CheckLOS(Actor& arActor, Actor& arTarget)
{
    bool bLOS;
    DetectionState* pState = arActor.GetDetectionState(&arTarget);
    NiPointer<DetectionState> spState = pState;
    if (!pState || GetElapsed(pState->kLOSTime) >= 2.0f)
        bLOS = CalculateLOS(&arActor, &arTarget, arActor.data.Location, arTarget.data.Location, -1);
    else
        bLOS = pState->GetLOS();
    return bLOS;
}
}   // namespace ns_CombatUtilities_CheckLOS

// @f4 0x1410b1e70
namespace ns_CombatUtilities_IsActorUsingMelee {
struct FoundFlag {
    bool* found;
};

struct FoundVisitor {
    FoundFlag* flag;
};

struct FormList;
void AIProcess_ForEachEquippedItem_lambda_7b4684cb(FormList* list, uint8_t formType, FoundVisitor* visitor);

struct Owner {
    bool CombatUtilities_IsActorUsingUnarmed();
    bool CombatUtilities_IsActorUsingMelee();

    uint8_t unk000[0x300];
    FormList* list;
};

// Returns whether a matching entry exists.
bool Owner::CombatUtilities_IsActorUsingMelee() {
    bool found = false;
    if (list) {
    FoundFlag flag;
    flag.found = &found;
    FoundVisitor visitor;
    visitor.flag = &flag;
    AIProcess_ForEachEquippedItem_lambda_7b4684cb(list, 0x2b, &visitor);
    if (found) {
        return found;
    }
    return CombatUtilities_IsActorUsingUnarmed() ? true : found;
    }
    return false;
}
}   // namespace ns_CombatUtilities_IsActorUsingMelee

// @f4 0x1410b2080
namespace ns_CombatUtilities_IsActorUsingRanged {
extern "C" void AIProcess_ForEachEquippedItem_lambda_a35ff238(void* self, uint8_t flag, void* out);

extern "C" uint8_t CombatUtilities_IsActorUsingRanged(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    uint8_t result = 0;
    if (obj != nullptr) {
        void* inner = &result;
        void* outer = &inner;
        AIProcess_ForEachEquippedItem_lambda_a35ff238(obj, 0x2B, &outer);
        return result;
    }
    return 0;
}
}   // namespace ns_CombatUtilities_IsActorUsingRanged

// @f4 0x1410b20d0
namespace ns_CombatUtilities_IsActorFightingTarget {
struct Actor;
struct DetectionProcess;
struct Reference;
struct PlayerTargeting;

struct Position
{
    float x;
    float y;
    float z;
};

struct ReferenceHandle
{
    uint32_t value;

    explicit ReferenceHandle(uint32_t id) : value(id) {}
};

struct Reference
{
    uint8_t referenceHeader[0xd0];
    Position position;

    ReferenceHandle Actor_GetActorHandle();
};

struct ActorDispatch
{
    void* actorOperations[0x790 / sizeof(void*)];
    PlayerTargeting* (*GetTargeting)(Actor* actor);
};

struct Actor
{
    const ActorDispatch* dispatch;
    uint8_t actorHeader[0x320];
    DetectionProcess* process;
    uint8_t processState[0x50];
    uint32_t targetHandle;

    bool CombatUtilities_IsActorFightingTarget(Reference* target);
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern float DEG_60_CombatUtilities;
bool CombatGroup_IsTarget(PlayerTargeting* targeting, Reference* target);
bool Actor_IsPointInAimCone(Actor* actor, const Position* position, float range);
bool CombatController_IsFighting(DetectionProcess* process);

bool Actor::CombatUtilities_IsActorFightingTarget(Reference* target)
{
    bool found = false;
    if (this == TESObjectREFR_pPlayerRefr)
    {
        PlayerTargeting* targeting = dispatch->GetTargeting(this);
        if (targeting && CombatGroup_IsTarget(targeting, target) &&
            Actor_IsPointInAimCone(this, &target->position, DEG_60_CombatUtilities))
        {
            found = true;
        }
    }
    else if (process && CombatController_IsFighting(process))
    {
        uint32_t selectedHandle = targetHandle;
        if (selectedHandle == target->Actor_GetActorHandle().value)
            found = true;
    }
    return found;
}
}   // namespace ns_CombatUtilities_IsActorFightingTarget

// @f4 0x1410b21b0
namespace ns_CombatUtilities_IsActorEngagingTarget {
struct Inner
{
    char pad00[0x48];
    void* handle;           // 0x48
};

struct Object
{
    char pad00[0x328];
    Inner* inner; // 0x328
};

bool CombatUtilities_IsActorFightingTarget(Object* self, void* arg);
bool Actor_Request360LOS(Object* self, void* arg, int mode);
bool CombatState_CheckTargetEngaged(void* handle);
extern Object* TESObjectREFR_pPlayerRefr;

bool CombatUtilities_IsActorEngagingTarget(Object* self, void* arg)
{
    bool result = false;
    if (CombatUtilities_IsActorFightingTarget(self, arg))
    {
        if (self != TESObjectREFR_pPlayerRefr || !Actor_Request360LOS(self, arg, 2))
        {
            if (self->inner)
            {
                if (CombatState_CheckTargetEngaged(self->inner->handle))
                    result = true;
            }
        }
        else
            result = true;
    }
    return result;
}
}   // namespace ns_CombatUtilities_IsActorEngagingTarget

// @f4 0x1410b2260
namespace ns_CombatUtilities_IsActorThreateningTarget {
extern const float DEG_180_CombatUtilities;
extern float fCombatTargetThreatenedDistanceThreshold_uValue_str;
extern float AITimer_fTimer;
extern float fCombatTargetRecentlySeenTime_uValue_str;

struct AITimeStamp {
    float fTimeStamp;

    float GetTimeSince() const {
        return AITimer_fTimer - fTimeStamp;
    }
};

class DetectionState {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    AITimeStamp lastSeenTime;

    AITimeStamp GetLastSeenTime() const {
        return lastSeenTime;
    }
};

class Actor;

class CombatGroup {
public:
    bool IsTarget(Actor* apActor) const;
};

enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_VERY_LOW = 1
};

class TESObjectREFR {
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
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual CombatGroup* GetCombatGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint3 position;
};

class Actor : public TESObjectREFR {
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afAngle) const;
    DetectionState* RequestDetectionState(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

class CombatUtilities {
public:
    static bool IsInAttackRange(Actor* apActor, TESObjectREFR* apTarget, float afRangeMultiplier);
    static bool IsActorThreateningTarget(Actor* apActor, Actor* apTarget);
};

// src: PC_PDB_2019 0x1410b2260
bool CombatUtilities::IsActorThreateningTarget(Actor* apActor, Actor* apTarget) {
    bool result = false;
    CombatGroup* group = apActor->GetCombatGroup();
    if (group && group->IsTarget(apTarget)) {
        if (apActor->IsPointInAimCone(apTarget->position, DEG_180_CombatUtilities)) {
            if (IsInAttackRange(apActor, apTarget, fCombatTargetThreatenedDistanceThreshold_uValue_str)) {
                DetectionState* state = apActor->RequestDetectionState(apTarget, DETECTION_PRIORITY_VERY_LOW);
                if (state && state->GetLastSeenTime().GetTimeSince() < fCombatTargetRecentlySeenTime_uValue_str) {
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_CombatUtilities_IsActorThreateningTarget

// @f4 0x1410b2350
namespace ns_CombatUtilities_CanActorExistInTargetSpace {
extern "C" void* TESObjectREFR_GetWorldLocation(void* self, void* out);
extern "C" bool TESObjectREFR_GetRefPersists(void* self);
extern "C" bool BGSWorldLocation_IsLocationLoaded(void* self);

extern "C" bool CombatUtilities_CanActorExistInTargetSpace(void* self, void* arg)
{
    uint8_t buf[0x20];
    void* result = TESObjectREFR_GetWorldLocation(arg, buf);
    if (TESObjectREFR_GetRefPersists(self)) {
        return true;
    }
    return BGSWorldLocation_IsLocationLoaded(result) != 0;
}
}   // namespace ns_CombatUtilities_CanActorExistInTargetSpace

// @f4 0x1410b23b0
namespace ns_CombatUtilities_CanActorExistInSpace {
uint8_t BGSWorldLocation_IsLocationLoaded(void*);
uint8_t TESObjectREFR_GetRefPersists();

bool CombatUtilities_CanActorExistInSpace(void*, void* object)
{
    if (TESObjectREFR_GetRefPersists() != 0) {
        return true;
    }
    return BGSWorldLocation_IsLocationLoaded(object) != 0;
}
}   // namespace ns_CombatUtilities_CanActorExistInSpace

// @f4 0x1410b23f0
namespace ns_CombatUtilities_IsDangerousExplosion {
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage;
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius;

class BGSExplosion
{
public:
    char beforeDamage[0x120];
    float damage;
    float innerRadius;
    float outerRadius;
};

class CombatFormulas
{
public:
    static float CalcExplosionDamageDistance(float innerRadius, float outerRadius,
                                             float damage, float minimumDamage);
};

class CombatUtilities
{
public:
    static bool IsDangerousExplosion(BGSExplosion* explosion);
};

// src: PC_PDB_2019 0x1410b23f0
bool CombatUtilities::IsDangerousExplosion(BGSExplosion* explosion)
{
    if (!explosion)
        return false;

    const float damage = explosion->damage;
    const float minimumDamage = fDangerousProjectileExplosionDamage.uValue.f;
    if (!(damage >= minimumDamage))
        return false;

    const float distance = CombatFormulas::CalcExplosionDamageDistance(
        explosion->innerRadius, explosion->outerRadius, damage, minimumDamage);
    if (distance < fDangerousProjectileExplosionRadius.uValue.f)
        return false;
    return true;
}
}   // namespace ns_CombatUtilities_IsDangerousExplosion

// @f4 0x1410b2d80
#pragma push_macro("BSFastNavmeshEdgeHandle_1410b2d80")
#pragma push_macro("BSNavmesh_1410b2d80")
#pragma push_macro("EDGE_EXTRA_INFO_TYPE_1410b2d80")
namespace ns_CombatUtilities_GetMatchingEdge {
// addr: 0x1410b2d80
// src: public symbol name, PC_PDB_2019 0x1410b2d80

struct BSNavmeshTriangle
{
    char pad[0x14];
    uint8_t ucTraversalFlags;
    char pad2[3];
};

struct NavmeshData
{
    char pad[0x28];
    BSNavmeshTriangle* pTriangles;
};

struct BSFastNavmeshTriHandle
{
    NavmeshData* pNavmesh;
    uint16_t usTriangle;
};

#define BSFastNavmeshEdgeHandle_1410b2d80 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle_1410b2d80 : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

#define EDGE_EXTRA_INFO_TYPE_1410b2d80 EDGE_EXTRA_INFO_TYPE
enum EDGE_EXTRA_INFO_TYPE_1410b2d80 { E0 };
#define BSNavmesh_1410b2d80 BSNavmesh
class BSNavmesh_1410b2d80
{
public:
    static EDGE_EXTRA_INFO_TYPE_1410b2d80 GetEdgeType(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge, BSFastNavmeshEdgeHandle_1410b2d80& arMatching);
};
bool TraversalFlagsAreCompatible(unsigned char a, unsigned char b);

bool CombatUtilities_GetMatchingEdge(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge, unsigned char aucTraversalFlags, BSFastNavmeshEdgeHandle_1410b2d80& arMatchingEdge)
{
    unsigned int type = BSNavmesh_1410b2d80::GetEdgeType(arEdge);
    BSFastNavmeshEdgeHandle_1410b2d80 matchingEdge;
    if (type - 1 > 1 && BSNavmesh_1410b2d80::GetMatchingEdge(arEdge, matchingEdge))
    {
        uint16_t tri = matchingEdge.usTriangle;
        NavmeshData* navmesh = matchingEdge.pNavmesh;
        if (TraversalFlagsAreCompatible(aucTraversalFlags, navmesh->pTriangles[tri].ucTraversalFlags))
        {
            arMatchingEdge.pNavmesh = navmesh;
            arMatchingEdge.usTriangle = tri;
            arMatchingEdge.iEdgeIndex = matchingEdge.iEdgeIndex;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_CombatUtilities_GetMatchingEdge
#pragma pop_macro("BSFastNavmeshEdgeHandle_1410b2d80")
#pragma pop_macro("BSNavmesh_1410b2d80")
#pragma pop_macro("EDGE_EXTRA_INFO_TYPE_1410b2d80")

// @f4 0x1410b2e20
namespace ns_CombatUtilities_CanTraverseEdge {
// src: PC_PDB_2019 0x1410b2e20
extern "C" int BSNavmesh_GetEdgeType(const void* edge);
extern "C" bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle_BSFastNavmeshEdgeHandle(const void* edge, void* out);
extern "C" bool TraversalFlagsAreCompatible_u_char_u_char(unsigned char a, unsigned char b);
struct MatchOut { void* nav; unsigned short idx; char pad2[0x10]; };
namespace CombatUtilities {
bool CanTraverseEdge(const void* edge, unsigned char flags) {
    bool result = false;
    int type = BSNavmesh_GetEdgeType(edge);
    if ((unsigned int)(type - 1) > 1) {
        MatchOut out;
        if (BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle_BSFastNavmeshEdgeHandle(edge, &out)) {
            void* edges = *(void**)((char*)out.nav + 0x28);
            unsigned __int64 n = out.idx;
            unsigned char ef = *(unsigned char*)((char*)edges + n * 24 + 0x14);
            if (TraversalFlagsAreCompatible_u_char_u_char(flags, ef)) result = true;
        }
    }
    return result;
}
}
}   // namespace ns_CombatUtilities_CanTraverseEdge

// @f4 0x1410b47f0
namespace ns_CombatUtilities_CheckNavmeshLineOfSight_BSPathingLocation_NiPoint3_BSPathingLocation {
// Result block filled by the lookup helper.
struct LookupResult
{
    void* value;        // +0x00
    uint16_t count;     // +0x08
    uint16_t capacity;  // +0x0A
    void* owner;        // +0x10
};

// Opaque argument object handed to the constructor helper.
struct ConstructArg
{
    void* first;
    void* second;
};

// The pair of values the lookup and the constructor work on.
struct LookupFrame
{
    LookupResult result;
    ConstructArg arg;
};

// Opaque object built by the constructor helper.
struct Constructed
{
    void* data[7];
};

// Opaque tag the lookup helper does not read.
struct LookupTag
{
};

extern bool BSPathingLocation_ResolveNavMeshInfo_void(void* object);
extern bool BSPathingLocation_HasNavMeshData(void* object);
extern bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_2(void* object, void* key, LookupResult* result, LookupTag* tag);
extern void* BSNavmesh_QNavmeshInfo(void* value);
extern Constructed* BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(Constructed* result, ConstructArg* arg, void* value, uint16_t count);
extern void BSPathingLocation_operator_assign(void* target, void* value);
extern void BSPathingLocation_dtor(Constructed* result);

static inline bool FindEntry(void* object, void* key, LookupResult* result)
{
    LookupTag tag;
    return CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_2(object, key, result, &tag);
}

bool CombatUtilities_CheckNavmeshLineOfSight_BSPathingLocation_NiPoint3_BSPathingLocation(void* object, void* key, void* target)
{
    if (!BSPathingLocation_ResolveNavMeshInfo_void(object) || !BSPathingLocation_HasNavMeshData(object))
    {
        BSPathingLocation_operator_assign(target, object);
        return false;
    }

    LookupFrame frame;
    bool found = FindEntry(object, key, &frame.result);

    Constructed result;
    Constructed* created = BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(&result, &frame.arg, BSNavmesh_QNavmeshInfo(frame.result.value), frame.result.count);
    BSPathingLocation_operator_assign(target, created);
    BSPathingLocation_dtor(&result);
    return found;
}
}   // namespace ns_CombatUtilities_CheckNavmeshLineOfSight_BSPathingLocation_NiPoint3_BSPathingLocation

// @f4 0x1410b48a0
namespace ns_CombatUtilities_CheckPathingLineOfSight {
// Result block filled by the lookup helper.
struct LookupResult
{
    void* value;        // +0x00
    uint16_t count;     // +0x08
    uint16_t capacity;  // +0x0A
    void* owner;        // +0x10
};

// Opaque argument object handed to the constructor helper.
struct ConstructArg
{
    void* first;
    void* second;
};

// The pair of values the lookup and the constructor work on.
struct LookupFrame
{
    LookupResult result;
    ConstructArg arg;
};

// Opaque object built by the constructor helper.
struct Constructed
{
    void* data[7];
};

// Opaque tag the lookup helper does not read.
struct LookupTag
{
};

extern bool BSPathingLocation_ResolveNavMeshInfo_void(void* object);
extern bool BSPathingLocation_HasNavMeshData(void* object);
extern bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_4(void* object, void* key, LookupResult* result, LookupTag* tag);
extern void* BSNavmesh_QNavmeshInfo(void* value);
extern Constructed* BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(Constructed* result, ConstructArg* arg, void* value, uint16_t count);
extern void BSPathingLocation_operator_assign(void* target, void* value);
extern void BSPathingLocation_dtor(Constructed* result);

static inline bool FindEntry(void* object, void* key, LookupResult* result)
{
    LookupTag tag;
    return CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_4(object, key, result, &tag);
}

bool CombatUtilities_CheckPathingLineOfSight(void* object, void* key, void* target)
{
    if (!BSPathingLocation_ResolveNavMeshInfo_void(object) || !BSPathingLocation_HasNavMeshData(object))
    {
        BSPathingLocation_operator_assign(target, object);
        return false;
    }

    LookupFrame frame;
    bool found = FindEntry(object, key, &frame.result);

    Constructed result;
    Constructed* created = BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(&result, &frame.arg, BSNavmesh_QNavmeshInfo(frame.result.value), frame.result.count);
    BSPathingLocation_operator_assign(target, created);
    BSPathingLocation_dtor(&result);
    return found;
}
}   // namespace ns_CombatUtilities_CheckPathingLineOfSight

// @f4 0x1410b4950
namespace ns_CombatUtilities_CheckStraightPath {
class TESObjectREFR;
class CombatUtilities {
public:
    static bool CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance);
    static bool CheckStraightPathNavmesh(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afMinDistance);
    static bool CheckStraightPathObstacles(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance);
};

// src: PC_PDB_2019 0x1410b4950
bool CombatUtilities::CheckStraightPath(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation, float afSpeed, float afMinDistance)
{
    bool bResult = false;
    if (CheckStraightPathNavmesh(apRef, arStartLocation, arEndLocation, afMinDistance)) {
        if (CheckStraightPathObstacles(apRef, arStartLocation, arEndLocation, afSpeed, afMinDistance))
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatUtilities_CheckStraightPath

// @f4 0x1410b49f0
namespace ns_CombatUtilities_CheckStraightPathFast {
extern "C" bool CombatUtilities_CheckStraightPathNavmeshFast(void* self, void* a, void* b, float f);
extern "C" bool CombatUtilities_CheckStraightPathObstacles(void* self, void* a, void* b, float f, float g);

extern "C" bool CombatUtilities_CheckStraightPathFast(void* self, void* a, void* b, float f, float g)
{
    bool result = false;
    if (CombatUtilities_CheckStraightPathNavmeshFast(self, a, b, g)) {
        if (CombatUtilities_CheckStraightPathObstacles(self, a, b, f, g)) {
            result = true;
        }
    }
    return result;
}
}   // namespace ns_CombatUtilities_CheckStraightPathFast

// @f4 0x1410b91a0
namespace ns_GetControllingActor {
// src: PC_PDB_2019 0x1410b91a0
// GetControllingActor (Game/AI/Combat/CombatUtilities.cpp): the mount an actor rides controls it,
// otherwise the actor controls itself.

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>& arMount) const throw();
};

Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? (Actor*)spmount : apActor;
}
}   // namespace ns_GetControllingActor

// @f4 0x1410b9590
namespace ns_CombatNavmeshUtilities_CalculateStraightPathDistanceSquared {
uint64_t CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_5();

extern float real_7f7fffff;

float CombatNavmeshUtilities_CalculateStraightPathDistanceSquared(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_5();
    if (!(static_cast<uint8_t>(callResult1) != 0)) {
        const float value2 = *reinterpret_cast<const float*>(arg1);
        const float value3 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value4 = *reinterpret_cast<const float*>(arg3 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg3);
        return (((value3 - value4) * (value3 - value4)) + ((value2 - value5) * (value2 - value5)));
    }
    const float value2 = real_7f7fffff;
    return value2;
}
}   // namespace ns_CombatNavmeshUtilities_CalculateStraightPathDistanceSquared

// @f4 0x1410b9710
namespace ns_lambda_5d91e673_operator_call {
extern float real_bf800000;
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct AvoidNode {
    float x, y, z, radius;
    unsigned char flags;
};

namespace CombatMathUtilities {
class Sphere {
public:
    float x, y, z, radius;
    Sphere(float px, float py, float pz, float pr) : x(px), y(py), z(pz), radius(pr) {}
};
struct ShapeFlags {
    unsigned short a;
    unsigned char b;
    unsigned char c;
};
struct ShapeSetup {
    ShapeFlags flags;
    float bounds[3];
};
template <class T> class SweptShape {
public:
    unsigned short kind;
    unsigned char flagB;
    unsigned char mode;
    ShapeFlags flags;
    T shape;
    float dirX, dirY, dirZ;
    SweptShape(unsigned char mb, const ShapeFlags& fl, const T& sh, float dx, float dy, float dz)
        : kind(0), flagB(mb), mode(2), flags(fl), shape(sh), dirX(dx), dirY(dy), dirZ(dz) {}
};
template <class T> struct ShapeHolder {
    unsigned id;
    SweptShape<T> shape;
    ShapeHolder(unsigned char mb, const ShapeFlags& fl, const T& sh, float dx, float dy, float dz)
        : shape(mb, fl, sh, dx, dy, dz) {}
};
bool CalculateIntersection(const SweptShape<Sphere>& a, const SweptShape<Sphere>& b, float& t);
} // namespace CombatMathUtilities

using CombatMathUtilities::SweptShape;
using CombatMathUtilities::Sphere;
using CombatMathUtilities::ShapeFlags;
using CombatMathUtilities::ShapeSetup;

// src: PC_PDB_2019 0x1410b9710
struct AvoidLambda {
    const SweptShape<Sphere>* self;
    float* nearest;
    unsigned char* result;
    float* minDist;
    float* mult;

    int lambda_5d91e673_operator_call(const AvoidNode& arAvoidNode) const;
};

int AvoidLambda::lambda_5d91e673_operator_call(const AvoidNode& arAvoidNode) const
    {
        float fintersectionMult = real_bf800000;
        if (arAvoidNode.flags & 1) {
            ShapeSetup f;
            f.flags.a = 0;
            f.flags.b = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
            f.flags.c = 0;
            CombatMathUtilities::ShapeHolder<Sphere> s(CombatMathUtilities_ShapeT_uiShapeType, f.flags, Sphere(arAvoidNode.x, arAvoidNode.y, arAvoidNode.z, arAvoidNode.radius),
                                 NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
            if (CombatMathUtilities::CalculateIntersection(*self, s.shape, fintersectionMult)) {

float cur = *nearest; if (fintersectionMult <= cur) cur = fintersectionMult; *nearest = cur;
                *result = (*minDist >= 0.0f && fintersectionMult * *mult >= *minDist) ? 1 : 0;
            }
        }
        return *result != 0;
    }
}   // namespace ns_lambda_5d91e673_operator_call

// @f4 0x1410b9880
namespace ns_lambda_5917634f_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_5917634f_operator_call(ValueHolder** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace ns_lambda_5917634f_operator_call

// @f4 0x1410b9db0
namespace ns_lambda_cb0c6d3a_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_cb0c6d3a_operator_call(ValueHolder** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace ns_lambda_cb0c6d3a_operator_call

// @f4 0x1410ba040
namespace ns_lambda_ba5e8452_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_ba5e8452_operator_call(ValueHolder** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace ns_lambda_ba5e8452_operator_call

// @f4 0x1410ba260
namespace ns_lambda_855d791c_operator_call {
class TBO_InstanceData;

class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData
    {
        bool IsFlag23Set() const { return (flags >> 23) & 1; }

        char pad000[0x110];
        uint32_t flags;  // 110
        char pad114[0x137 - 0x114];
        uint8_t type;  // 137
    };

    char pad01B[0x198 - 0x1B];
    InstanceData weaponData;  // 198
};

class BGSObjectInstance
{
public:
    TESForm* object;                 // 00
    TBO_InstanceData* instanceData;  // 08
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& instance);
};

bool lambda_855d791c_operator_call(void* owner, const BGSObjectInstance& instance)
{
    if (CombatUtilities::IsOffensiveItem(instance)) {
        TESForm* object = instance.object;
        if (object->formType == 0x2B) {
            TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(object);
            uint8_t type = weapon->weaponData.type;
            if (type == 10 || type == 11) {
                return false;
            }
            bool flagSet =
                instance.instanceData
                    ? reinterpret_cast<const TESObjectWEAP::InstanceData*>(instance.instanceData)->IsFlag23Set()
                    : weapon->weaponData.IsFlag23Set();
            if (flagSet) {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_lambda_855d791c_operator_call

// @f4 0x1410ba2d0
namespace ns_lambda_855d791c_helper_func_cdecl {
struct Flags
{
	uint32_t low : 23;
	uint32_t bit23 : 1;
	uint32_t high : 8;
};

struct Base
{
	char pad00[0x1a];
	uint8_t type;			// 0x1a
};

struct Form : Base
{
	char pad1b[0x2a8 - 0x1b];
	uint32_t flags;			// 0x2a8
	char pad2ac[0x2cf - 0x2ac];
	uint8_t kind;			// 0x2cf
};

struct Other
{
	char pad00[0x110];
	uint32_t flags;			// 0x110
};

struct Ref
{
	Form* form;	// 0x00
	Other* other;	// 0x08

	bool CombatUtilities_IsOffensiveItem();
	bool lambda_855d791c_helper_func_cdecl();
};

static inline bool Flag(uint32_t flags)
{
	return (flags >> 23) & 1;
}

bool Ref::lambda_855d791c_helper_func_cdecl()
{
	if (CombatUtilities_IsOffensiveItem())
	{
		Form* f = form;
		if (f->type != 0x2b || ((uint8_t)(f->kind - 10) > 1 && !(other ? Flag(other->flags) : Flag(f->flags))))
			return true;
	}
	return false;
}
}   // namespace ns_lambda_855d791c_helper_func_cdecl

// @f4 0x1410ba350
namespace ns_lambda_e8bcdb62_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_e8bcdb62_operator_call(ValueHolder** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace ns_lambda_e8bcdb62_operator_call

// @f4 0x1410ba610
namespace ns_lambda_275958fa_operator_call {
struct ItemForm;

struct ItemFormDispatch
{
    void* formMethods[46];
    bool (*isUsable)(ItemForm* form);
};

struct ItemForm
{
    ItemFormDispatch* dispatch;
    uint64_t formFlags;
    uint32_t formId;
    uint32_t fileIndex;
    uint16_t revision;
    uint8_t type;
};

struct ValuedItem : ItemForm
{
    uint8_t itemData[0x90];
    int32_t value;
};

struct LinkedItem : ItemForm
{
    uint8_t itemData[0xb0];
    ValuedItem* item;
    uint8_t itemProperties[0x1f7];
    uint8_t itemClass;
};

struct ItemVariant
{
    ValuedItem* item;
    void* conditions;
    uint64_t flags;
};

struct VariantItem : ItemForm
{
    uint8_t itemData[0x50];
    ItemVariant variants[3];
};

int32_t TESShout_GetHighestVariation(VariantItem* form);

struct ItemFilter
{
    bool lambda_275958fa_operator_call(ItemForm* const& candidate);
};

__forceinline bool HasValue(ItemForm* form)
{
    int type = form->type;
    switch (type)
    {
    case 0x18:
    case 0x19:
    case 0x1a:
        return static_cast<ValuedItem*>(form)->value > 0;

    case 0x2b:
    {
        LinkedItem* linked = static_cast<LinkedItem*>(form);
        if (linked->itemClass != 8)
            return true;
        if (!linked->item)
            return false;
        if (linked->item->value > 0)
            return true;
        return false;
    }

    case 0x2c:
        return true;

    case 0x7b:
    {
        VariantItem* variant = static_cast<VariantItem*>(form);
        ValuedItem* item = variant->variants[TESShout_GetHighestVariation(variant)].item;
        if (!item)
            return false;
        return item->value > 0;
    }
    }
    return false;
}

bool ItemFilter::lambda_275958fa_operator_call(ItemForm* const& candidate)
{
    if (!candidate->dispatch->isUsable(candidate))
        return false;
    if (!HasValue(candidate))
        return false;
    return true;
}
}   // namespace ns_lambda_275958fa_operator_call

// @f4 0x1410ba6e0
namespace ns_lambda_d3c7e972_operator_call {
// A typed value read back by CombatUtilities_CalculateItemRanges: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void CombatUtilities_CalculateItemRanges(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		CombatUtilities_CalculateItemRanges(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float lambda_d3c7e972_operator_call(ValueHolder** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace ns_lambda_d3c7e972_operator_call

// @f4 0x1410ba990
namespace ns_lambda_e3ac6f6d_operator_call {
// addr: 0x1410ba990
// src: public symbol name, PC_PDB_2019 0x1410ba990
// CombatUtilities.cpp, lambda over the equipped items: operator()(arEquippedItem)

class Actor;
class TESForm;
class BGSObjectInstance;

// CombatRange
struct CombatRange_1410ba990
{
    float fMin;
    float fMax;
};

// CombatUtilities::IsOffensiveItem
bool CombatUtilities_IsOffensiveItem(const BGSObjectInstance& arItem);
// CombatUtilities::CalculateItemRanges
void CombatUtilities_CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, CombatRange_1410ba990& arRange, TESForm* apAmmo);

extern float real_7f7fffff;

// Captures of the lambda, both by reference.
struct Lambda
{
    Actor** ppActor;
    float* pfMinRange;

    static float GetMaxItemRange(Actor* apActor, const BGSObjectInstance& arItem)
    {
        CombatRange_1410ba990 range = { 0.0f, 0.0f };
        CombatUtilities_CalculateItemRanges(apActor, arItem, range, 0);
        return range.fMax;
    }

    int lambda_e3ac6f6d_operator_call(const BGSObjectInstance& arEquippedItem);
};

int Lambda::lambda_e3ac6f6d_operator_call(const BGSObjectInstance& arEquippedItem)
{
    float fRange;
    if (CombatUtilities_IsOffensiveItem(arEquippedItem)) {
        fRange = GetMaxItemRange(*ppActor, arEquippedItem);
    } else {
        fRange = real_7f7fffff;
    }
    float* pfMin = pfMinRange;
    *pfMin = !(*pfMin >= fRange) ? *pfMin : fRange;
    return 1;
}
}   // namespace ns_lambda_e3ac6f6d_operator_call

// @f4 0x1410baa30
namespace ns_lambda_bb16ea95_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_bb16ea95_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_bb16ea95_operator_call

// @f4 0x1410baab0
namespace ns_lambda_2d362a1e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2d362a1e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_2d362a1e_operator_call

// @f4 0x1410bab30
namespace ns_lambda_0be706ab_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0be706ab_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_0be706ab_operator_call

// @f4 0x1410babc0
namespace ns_lambda_e283d843_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e283d843_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_e283d843_operator_call

// @f4 0x1410bac10
namespace ns_lambda_e283d843_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e283d843_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_e283d843_helper_func_cdecl

// @f4 0x1410bac90
namespace ns_lambda_91229bb5_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_91229bb5_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_91229bb5_operator_call

// @f4 0x1410bacb0
namespace ns_lambda_91229bb5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_91229bb5_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_91229bb5_helper_func_cdecl

// @f4 0x1410bad00
namespace ns_lambda_a0d8056c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0d8056c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_a0d8056c_operator_call

// @f4 0x1410bad50
namespace ns_lambda_a0d8056c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a0d8056c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_a0d8056c_helper_func_cdecl

// @f4 0x1410bae10
namespace ns_lambda_03cb7385_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int lambda_03cb7385_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_lambda_03cb7385_operator_call

// @f4 0x1410bae50
namespace ns_lambda_29aff850_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_29aff850_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_29aff850_operator_call

// @f4 0x1410baf70
namespace ns_lambda_89419d57_operator_call {
// addr: 0x1410baf70
// src: PC_PDB_2019 0x1410baf70
// src: public symbol name, PC_PDB_2019 0x1410baf70
// src: reasoned from the code, the element stride and the capture layout

// One element of the avoid node array (20 bytes).
struct AvoidNode { char data[0x14]; };

// The array iterates through a small iterator that wraps the element pointer.
struct AvoidNodeArray {
    AvoidNode* pData;
    unsigned long long uiCapacity;
    unsigned int uiSize;

    struct Iterator {
        const AvoidNode* p;
        Iterator(const AvoidNode* a) : p(a) {}
        const AvoidNode& operator*() const { return *p; }
        Iterator& operator++() { ++p; return *this; }
        bool operator!=(const Iterator& o) const { return p != o.p; }
    };

    Iterator begin() const
    {
        const AvoidNode* p = 0;
        if (uiSize) p = pData;
        return Iterator(p);
    }
    Iterator end() const
    {
        const AvoidNode* p = 0;
        if (uiSize) p = pData + uiSize;
        return Iterator(p);
    }
};

// The captured context, an 8-byte value passed by value.
struct Context { void* p; };

int lambda_5d91e673_operator_call(Context aContext, const AvoidNode* apNode);

// <lambda_89419d5786a1edd332e79ab979e6da1c>: captures the result by pointer and the context by value.
struct Lambda {
    int* pResult;
    Context context;
    int lambda_89419d57_operator_call(void* __formal, const AvoidNodeArray* apAvoidNodeArray) const;
};

int Lambda::lambda_89419d57_operator_call(void* __formal, const AvoidNodeArray* apAvoidNodeArray) const
{
    Context c = context;
    int result = 1;
    for (const AvoidNode& node : *apAvoidNodeArray) {
        result = lambda_5d91e673_operator_call(c, &node);
        if (result != 1) break;
    }
    *pResult = result;
    return *pResult;
}
}   // namespace ns_lambda_89419d57_operator_call

// @f4 0x1410bb0b0
namespace ns_lambda_584bb344_operator_call {
class Actor;
class TESObjectREFR;
class TESForm;
class BGSObjectInstance;

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
    static float CalculateItemAccurateRange(Actor& arActor, TESObjectREFR* apTarget, const BGSObjectInstance& arItem, TESForm* apAmmo);
};

struct RangeContext
{
    Actor* pActor;
    TESObjectREFR** ppTarget;
};

struct MaxRangeFunctor
{
    void* unused;
    RangeContext* pContext;
    float* pMaxRange;

    int operator()(const BGSObjectInstance& arEquippedItem) const;
};

// src: PC_PDB_2019 0x1410bb0b0
int MaxRangeFunctor::operator()(const BGSObjectInstance& arEquippedItem) const
{
    if (CombatUtilities::IsOffensiveItem(arEquippedItem))
    {
        float range = CombatUtilities::CalculateItemAccurateRange(*pContext->pActor, *pContext->ppTarget, arEquippedItem, 0);
        float cur = *pMaxRange;
        *pMaxRange = cur > range ? cur : range;
    }
    return 1;
}
}   // namespace ns_lambda_584bb344_operator_call

// @f4 0x1410bb130
namespace ns_lambda_287b762c_operator_call {
struct Form
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x2cf - 0x1b];
    signed char kind;       // 0x2cf
};

struct Range
{
    float lo;
    float hi;
};

struct Inner { void* first; };
struct Middle { Inner* inner; };

void CombatUtilities_CalculateItemRanges(void* a, Form** form, Range* out, int flags);

class Visitor
{
public:
    char pad00[8];
    Inner** source;      // 0x08
    float* maxValue;                // 0x10

    int lambda_287b762c_operator_call(Form** form);
};

int Visitor::lambda_287b762c_operator_call(Form** form)
{
    Form* f = *form;
    if (f->type == 0x2b && (unsigned)(f->kind + 1) <= 7)
    {
        Inner* in = *source;
        Range r; r.lo = 0.0f; r.hi = 0.0f;
        CombatUtilities_CalculateItemRanges(in->first, form, &r, 0);
        float v = r.hi;
        float cur = *maxValue;
        if (!(cur > v))
            cur = v;
        *maxValue = cur;
    }
    return 1;
}
}   // namespace ns_lambda_287b762c_operator_call

// @f4 0x1410bb1c0
namespace ns_lambda_a25b16e5_operator_call {
extern "C" void CombatUtilities_CalculateItemRanges(void* a, void* b, void* out, uint32_t flags);

struct Cls {
    uint8_t unk00[8];
    void** unk08;
    float* unk10;
};

extern "C" int lambda_a25b16e5_operator_call(Cls* self, void** param)
{
    uint8_t* rax = static_cast<uint8_t*>(*param);
    if (rax[0x1a] == 0x2b && rax[0x2cf] != 8) {
        void** p = self->unk08;
        void* rcx = *p;
        uint64_t local = 0;
        rcx = *static_cast<void**>(rcx);
        CombatUtilities_CalculateItemRanges(rcx, param, &local, 0);
        float* out = self->unk10;
        float xmm1 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(&local) + 4);
        float xmm0 = *out;
        if (!(xmm0 > xmm1)) {
            xmm0 = xmm1;
        }
        *out = xmm0;
    }
    return 1;
}
}   // namespace ns_lambda_a25b16e5_operator_call

// @f4 0x1410bb250
namespace ns_lambda_3a5c52fb_operator_call {
class Actor;

class TBO_InstanceData
{
	public:
		uint8_t unk000[0x110];   // 000
};

class TESObjectWEAP : public TESForm
{
	public:
		class InstanceData : public TBO_InstanceData
		{
			public:
				uint32_t uiFlags;           // 110
				uint8_t unk114[0x23];       // 114
				uint8_t eType;              // 137
		};

		uint8_t unk020[0x178];   // 020
		InstanceData weaponData; // 198
};

class BGSObjectInstance
{
	public:
		TESForm* pObject;                 // 00
		TBO_InstanceData* pInstanceData;  // 08
};

class BGSEquippedItem
{
	public:
		BGSObjectInstance item;   // 00
};

class CombatRange
{
	public:
		CombatRange() : fMinRange( 0.0f ), fMaxRange( 0.0f ) {}

		float fMinRange;   // 0
		float fMaxRange;   // 4
};

class CombatUtilities
{
	public:
		static bool IsOffensiveItem( const BGSObjectInstance& arInstance );
		static void CalculateItemRanges( Actor* apActor, const BGSObjectInstance& arInstance, CombatRange& arRange, TESForm* apAmmo );
};

// What the lambda's captured reference points at: its first member is the actor.
struct CombatActorRef
{
	Actor* pActor;   // 00
};

// The closure of <lambda_3a5c52fbee94af996709c5742eba377f> (CombatUtilities.cpp).
struct ItemRangeClosure
{
	void* unk00;                 // 00
	CombatActorRef** ppOwner;    // 08
	float* pfMaxRange;           // 10

	int lambda_3a5c52fb_operator_call( const BGSEquippedItem& arEquippedItem ) const;
};

inline bool IsWeaponExcluded( const TESObjectWEAP* apWeapon, const BGSObjectInstance& arInstance )
{
	if ( (uint8_t)( apWeapon->weaponData.eType - 10 ) <= 1 )
	{
		return true;
	}
	return arInstance.pInstanceData ? ( ( static_cast<const TESObjectWEAP::InstanceData*>( arInstance.pInstanceData )->uiFlags >> 23 ) & 1 ) != 0
	                                : ( ( apWeapon->weaponData.uiFlags >> 23 ) & 1 ) != 0;
}

// src: PC_PDB_2019 0x1410bb250
// <lambda_3a5c52fbee94af996709c5742eba377f>::operator()( arEquippedItem ): a lambda has no nameable type, so the
// body is written as a function taking its closure.
// The longest range the actor reaches with the item.
static __forceinline float GetItemMaxRange( Actor* apActor, const BGSObjectInstance& arInstance )
{
	CombatRange range;
	CombatUtilities::CalculateItemRanges( apActor, arInstance, range, 0 );
	return range.fMaxRange;
}

int ItemRangeClosure::lambda_3a5c52fb_operator_call( const BGSEquippedItem& arEquippedItem ) const
{
	const ItemRangeClosure* pSelf = this;
	const BGSEquippedItem* const& rpItem = &arEquippedItem;
	if ( CombatUtilities::IsOffensiveItem( rpItem->item ) )
	{
		TESForm* pObject = rpItem->item.pObject;
		if ( pObject->cFormType == 0x2b )
		{
			TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>( pObject );
			if ( IsWeaponExcluded( pWeapon, rpItem->item ) )
			{
				return 1;
			}
		}
		CombatActorRef* pOwner = *pSelf->ppOwner;
		float fRange = GetItemMaxRange( pOwner->pActor, rpItem->item );
		float& rfMax = *pSelf->pfMaxRange;
		rfMax = rfMax > fRange ? rfMax : fRange;
	}
	return 1;
}
}   // namespace ns_lambda_3a5c52fb_operator_call

// @f4 0x1410bb3d0
namespace ns_lambda_b2c66f69_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_b2c66f69_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_b2c66f69_operator_call

// @f4 0x1410bb570
namespace ns_BSTArray_Add_BSFastNavmeshEdgeHandle_float {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
 ScrapHeap* pScrapHeap;
 void* pBuffer;
 unsigned int uiAllocSize;
};
class BSNavmesh;
struct BSFastNavmeshTriHandle {
 BSNavmesh* pNavMesh;
 unsigned short usTriangle;
 BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& h):pNavMesh(h.pNavMesh),usTriangle(h.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
 int iEdgeIndex;
 BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& h):BSFastNavmeshTriHandle(h),iEdgeIndex(h.iEdgeIndex) {}
};
template<class A,class B> struct BSTTuple {
 A first; B second;
 BSTTuple(A a,B b):first(a),second(b) {}
};
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
 template<class A,class B> unsigned int Add(A aP0,B aP1);
};
typedef BSTTuple<BSFastNavmeshEdgeHandle,float> EdgeCost;
// src: PC_PDB_2019 0x1410bb570
template<> template<>
unsigned int BSTArray<EdgeCost,BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle,float>(BSFastNavmeshEdgeHandle aP0,float aP1) {
 BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
 unsigned int index=AddUninitialized(allocator,uiAllocSize,sizeof(EdgeCost));
 if(index!=~0u) {
  BSFastNavmeshEdgeHandle handle(aP0);
  new (static_cast<EdgeCost*>(pBuffer)+index) EdgeCost(handle,aP1);
 }
 return index;
}
}   // namespace ns_BSTArray_Add_BSFastNavmeshEdgeHandle_float

// @f4 0x1410bb5f0
namespace ns_BSTArray_Add_CombatMathUtilities_LineSegment_float {
// src: PC_PDB_2019 0x1410bb5f0

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

class LineSegment
{
public:
    LineSegment(const LineSegment& aSrc)
        : Start(aSrc.Start), Vector(aSrc.Vector), fSquaredLength(aSrc.fSquaredLength) {}

    NiPoint3 Start;         // 0x00
    NiPoint3 Vector;        // 0x0c
    float fSquaredLength;   // 0x18
};

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

class BSScrapArrayAllocator
{
public:
    void* unk00;        // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return data; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aFirst, V aSecond)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T value(aFirst, aSecond);
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(value);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x18
};

typedef BSTTuple<LineSegment, float> SegmentFloatPair;
typedef BSTArray<SegmentFloatPair, BSScrapArrayAllocator> SegmentFloatArray;

template unsigned int SegmentFloatArray::Add<LineSegment, float>(LineSegment aFirst, float aSecond);
}   // namespace ns_BSTArray_Add_CombatMathUtilities_LineSegment_float

// @f4 0x1410bb6b0
namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_733afe3c_BSScrapArrayAllocator {
// addr: 0x1410bb720
// src: PC_PDB_2019 0x1410bb720
// src: public symbol name, PC_PDB_2019 0x1410bb720

struct BSFastNavmeshEdgeHandle
{
    unsigned long long a;
    unsigned short b;
    unsigned short pad[7];
};

struct BSScrapArrayAllocator
{
    void* allocator;
    BSFastNavmeshEdgeHandle* data;
    unsigned int cap;
    unsigned int pad;
};

struct BSTArray_1410bb720 : public BSScrapArrayAllocator
{
    unsigned int size;
    unsigned int BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(const BSFastNavmeshEdgeHandle& v);
};

unsigned int AddUnique_BSFastNavmeshEdgeHandle_lambda_733afe3c_BSScrapArrayAllocator(BSTArray_1410bb720& arArray, const BSFastNavmeshEdgeHandle& arValue)
{
    unsigned int result = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size; i++) {
        if (result != 0xFFFFFFFF) break;
        if (arArray.data[i].a == arValue.a && arArray.data[i].b == arValue.b) result = i;
    }
    unsigned int r = result;
    if (r == 0xFFFFFFFF) r = arArray.BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(arValue);
    return r;
}
}   // namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_733afe3c_BSScrapArrayAllocator

// @f4 0x1410bb720
namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_8437e6a0_BSScrapArrayAllocator {
// addr: 0x1410bb720
// src: PC_PDB_2019 0x1410bb720
// src: public symbol name, PC_PDB_2019 0x1410bb720

struct BSFastNavmeshEdgeHandle
{
    unsigned long long a;
    unsigned short b;
    unsigned short pad[7];
};

struct BSScrapArrayAllocator
{
    void* allocator;
    BSFastNavmeshEdgeHandle* data;
    unsigned int cap;
    unsigned int pad;
};

struct BSTArray_1410bb720 : public BSScrapArrayAllocator
{
    unsigned int size;
    unsigned int BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(const BSFastNavmeshEdgeHandle& v);
};

unsigned int AddUnique_BSFastNavmeshEdgeHandle_lambda_8437e6a0_BSScrapArrayAllocator(BSTArray_1410bb720& arArray, const BSFastNavmeshEdgeHandle& arValue)
{
    unsigned int result = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size; i++) {
        if (result != 0xFFFFFFFF) break;
        if (arArray.data[i].a == arValue.a && arArray.data[i].b == arValue.b) result = i;
    }
    unsigned int r = result;
    if (r == 0xFFFFFFFF) r = arArray.BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(arValue);
    return r;
}
}   // namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_8437e6a0_BSScrapArrayAllocator

// @f4 0x1410bb790
namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_a324ea0d_BSScrapArrayAllocator {
struct BSFastNavmeshTriHandle {
    uint64_t handle;
    uint16_t index;

    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return handle == rhs.handle && index == rhs.index;
    }
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;
    int pad14;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& a_value);

    const T& operator[](uint32_t a_index) const {
        return reinterpret_cast<const T*>(this->data)[a_index];
    }
};

typedef struct {
    bool operator()(const BSFastNavmeshEdgeHandle& a, const BSFastNavmeshEdgeHandle& b) const {
        return static_cast<const BSFastNavmeshTriHandle&>(a) == static_cast<const BSFastNavmeshTriHandle&>(b);
    }
} Functor;

template <class T, class Allocator, class Predicate>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue, const Predicate& arFunctor)
{
    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && index == (unsigned int)-1; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            index = i;
        }
    }
    return index;
}

// src: PC_PDB_2019 0x1410bb790
template <class T, class Predicate, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue, const Predicate& arFunctor)
{
    unsigned int index = Find(arArray, arValue, arFunctor);
    if (index == (unsigned int)-1) {
        index = arArray.Add(arValue);
    }
    return index;
}

template unsigned int AddUnique<BSFastNavmeshEdgeHandle, Functor, BSScrapArrayAllocator>(
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
    const BSFastNavmeshEdgeHandle& arValue,
    const Functor& arFunctor
);
}   // namespace ns_AddUnique_BSFastNavmeshEdgeHandle_lambda_a324ea0d_BSScrapArrayAllocator

// @f4 0x1410bb800
namespace ns_BSNavmeshRaycast_Cast_CombatUtilities {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

namespace CombatNavmeshUtilities {
// Line of sight across the navmesh: blocked by edges of extra-info type 1 or 2.  src: modding community (Buffout 4 PDB)
struct CheckNavmeshLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return edgeType != 1 && edgeType != 2;
    }
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_CombatUtilities

// @f4 0x1410bbc60
namespace ns_BSNavmeshRaycast_Cast_CombatUtilities_2 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

namespace CombatNavmeshUtilities {
// Line of sight for combat pathing: blocked by edges of extra-info type 1.  src: modding community (Buffout 4 PDB)
struct CheckPathingLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return edgeType != 1;
    }
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckPathingLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckPathingLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_CombatUtilities_2

// @f4 0x1410bc0c0
namespace ns_BSNavmeshRaycast_Cast_CombatUtilities_3 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// The standard rules of combat pathing for crossing navmesh edges.  src: modding community (Buffout 4 PDB)
class CombatPathingSearchPolicyStandard {
public:
    // CombatPathingSearchPolicyStandard::CanCrossEdge  // src: modding community (Buffout 4 PDB)
    bool CanCrossEdge(BSFastNavmeshEdgeHandle& from, BSFastNavmeshEdgeHandle& to);
};

namespace CombatNavmeshUtilities {
// Line of sight along a straight path: the edge must be crossable by the standard pathing rules, and not of extra-info
// type 1 or 2.  src: modding community (Buffout 4 PDB)
struct CheckStraightPathLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return searchPolicy.CanCrossEdge(from, to) && edgeType != 1 && edgeType != 2;
    }

    CombatPathingSearchPolicyStandard searchPolicy;
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_CombatUtilities_3

// @f4 0x1410bc550
namespace ns_CombatUtilities_CheckDistance_Actor_TESObjectREFR {
void  TESObjectREFR_GetWorldLocation(void* reference, NiPoint3* position); // fills the reference's position (callers give it 24 bytes)
float BGSWorldLocation_GetDistanceSquared(const NiPoint3* a, const NiPoint3* b); // distance

// src: reasoned (a float result with a type word)
struct FloatResult
{
    FloatResult(float v)
    {
        type = 0;
        value = v;
    }

    float    value; // 0x00
    uint32_t type;  // 0x04
};

// The distance between the two references.
FloatResult CombatUtilities_CheckDistance_Actor_TESObjectREFR(void* const* a, void* const* b)
{
    void* second = *b;
    NiPoint3 pa[2];
    TESObjectREFR_GetWorldLocation(*a, pa);
    NiPoint3 pb[2];
    TESObjectREFR_GetWorldLocation(second, pb);
    return FloatResult(BGSWorldLocation_GetDistanceSquared(pa, pb));
}
}   // namespace ns_CombatUtilities_CheckDistance_Actor_TESObjectREFR

// @f4 0x1410bc660
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_2 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_2;

namespace CombatNavmeshUtilities {
    struct CheckNavmeshLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc660
    template<>
    bool CheckNavmeshLineOfSight<CheckNavmeshLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckNavmeshLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_2->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_2

// @f4 0x1410bc810
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_4 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_2;

namespace CombatNavmeshUtilities {
    struct CheckPathingLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc810
    template<>
    bool CheckNavmeshLineOfSight<CheckPathingLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckPathingLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_2->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_4

// @f4 0x1410bc910
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_5 {
struct PathPosition;
struct NavmeshInfo;
struct Navmesh;
struct NavmeshReference;
struct NavmeshQueryFilter;

struct Point3
{
    float x;
    float y;
    float z;
};

struct NavmeshQueryResult
{
    NavmeshInfo* meshInfo;
    uint16_t triangle;
    NavmeshReference* meshReference;
    Point3 point;
};

struct PathPosition
{
    Point3 point;
    Navmesh* mesh;
    NavmeshReference* reference;
    NavmeshReference* owner;
    uint16_t triangle;
    bool valid;
};

bool BSPathingLocation_ResolveNavMeshInfo_void(const PathPosition* start);
bool BSPathingLocation_HasNavMeshData(const PathPosition* start);
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_6(const PathPosition* start, const Point3* target, NavmeshQueryResult* result, const NavmeshQueryFilter* filter);
Navmesh* BSNavmesh_QNavmeshInfo(NavmeshInfo* meshInfo);
PathPosition* BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(PathPosition* position, const Point3* point, Navmesh* mesh, uint16_t triangle);
void BSPathingLocation_operator_assign(PathPosition* output, const PathPosition* position);
void BSPathingLocation_dtor(PathPosition* position);

bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_5(const PathPosition* start, const Point3* target, PathPosition* output, const NavmeshQueryFilter* filter)
{
    if (BSPathingLocation_ResolveNavMeshInfo_void(start) && BSPathingLocation_HasNavMeshData(start))
    {
        NavmeshQueryResult result;
        const bool reachedTarget = CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_6(start, target, &result, filter);
        Navmesh* mesh = BSNavmesh_QNavmeshInfo(result.meshInfo);
        PathPosition position;
        BSPathingLocation_operator_assign(output, BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(&position, &result.point, mesh, result.triangle));
        BSPathingLocation_dtor(&position);
        return reachedTarget;
    }

    BSPathingLocation_operator_assign(output, start);
    return false;
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_5

// @f4 0x1410bc9c0
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_6 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }
};

struct BSNavmeshTriangle {
    uint64_t unk00, unk08;
    uint32_t unk10;
    uint8_t ucFlags;
    uint8_t unk15, unk16, unk17;
};

class BSNavmesh {
public:
    bool ComputeTriangleZForLocation(unsigned short usTriangle, const NiPoint3& arLocation, float& arZ) const;

    uint64_t unk00, unk08, unk10, unk18, unk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSNavmeshInfo {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    BSNavmesh* pNavmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;

    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : BSFastNavmeshTriHandle(apNavmesh, ausTriangle), iEdgeIndex(aiEdge) {}
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;

    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge, const NiPoint3& arLoc)
        : BSFastNavmeshEdgeHandle(apNavmesh, ausTriangle, aiEdge), Location(arLoc) {}
};

class BSPathingCell;

class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
};

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes_2;

namespace CombatNavmeshUtilities {
    class CheckStraightPathLineOfSightFilter {};
}

class FindMatchingEdgeFunctorUseHandles {};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& arStart, const NiPoint3& arEnd) : rStart(arStart), rEnd(arEnd) {}
    template<class Functor, class Filter>
    bool Cast(Functor& arFunctor, Filter& arFilter, BSFastNavmeshEdgeLocation& arEdge);

    const BSFastNavmeshEdgeLocation& rStart;
    const NiPoint3& rEnd;
};

namespace CombatNavmeshUtilities {
    template<class Filter>
    bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const Filter& arFilter);

    // src: PC_PDB_2019 0x1410bc9c0
    template<>
    bool CheckNavmeshLineOfSight<CheckStraightPathLineOfSightFilter>(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation, BSFastNavmeshEdgeLocation& arIntersectionEdgeLocation, const CheckStraightPathLineOfSightFilter& arFilter)
    {
        BSFastNavmeshEdgeLocation startEdgeLocation(arStartLocation.pNavMesh->pNavmesh, arStartLocation.usTriangle, -1, arStartLocation.Location);
        FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
        bool bHit = BSNavmeshRaycast(startEdgeLocation, arEndLocation).Cast(findMatchingEdgeFunctor, arFilter, arIntersectionEdgeLocation);
        BSNavmesh* pNavmesh = arIntersectionEdgeLocation.pNavmesh;
        if (pNavmesh->pTriangles[arIntersectionEdgeLocation.usTriangle].ucFlags & 4) {
            float fWater = tes_2->GetWaterHeight(arIntersectionEdgeLocation.Location);
            float fZ = arEndLocation.z;
            if (fZ >= fWater)
                fZ = fWater;
            float fHeight = arIntersectionEdgeLocation.Location.z;
            if (!(fHeight > fZ))
                fHeight = fZ;
            arIntersectionEdgeLocation.Location.z = fHeight;
        } else if (!bHit) {
            pNavmesh->ComputeTriangleZForLocation(arIntersectionEdgeLocation.usTriangle, arIntersectionEdgeLocation.Location, arIntersectionEdgeLocation.Location.z);
        }
        return bHit;
    }
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_6

// @f4 0x1410bcac0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSFastNavmeshEdgeHandle_float {
class ScrapHeap;
struct NavMeshInfo;
struct BSFastNavmeshTriangleHandle {
    const NavMeshInfo* mesh;
    unsigned short triangle;
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& other)
        : mesh(other.mesh), triangle(other.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
    BSFastNavmeshTriangleHandle surface;
    unsigned edge;
};

template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x1410bcac0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1);
}

template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, BSFastNavmeshEdgeHandle, float);
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSFastNavmeshEdgeHandle_float

// @f4 0x1410bcbe0
namespace ns_BSTArray_ConstructItems_u_int_u_int_CombatMathUtilities_LineSegment_float {
class ScrapHeap;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 origin, direction;
    float length;
};
}
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& left, const B& right) : first(left), second(right) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410bcbe0
void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment, float>(
    unsigned aiStartIndex, unsigned aiCount, CombatMathUtilities::LineSegment aP0, float aP1)
{
    BSTTuple<CombatMathUtilities::LineSegment, float>* next = static_cast<BSTTuple<CombatMathUtilities::LineSegment, float>*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSTTuple<CombatMathUtilities::LineSegment, float>(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_CombatMathUtilities_LineSegment_float

// @f4 0x1410bcdd0
namespace ns_Find_CombatUtilities {
class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct BSFastNavmeshTriHandle
{
    void* m_pData;                          // +0x00
    unsigned short m_usIndex;               // +0x08
    unsigned char m_pad_000a[6];            // +0x0a
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                         // +0x10
};

struct FindEdgePredicateB
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEntry, const BSFastNavmeshEdgeHandle& arValue) const
    {
        return arEntry.m_pData == arValue.m_pData && arEntry.m_usIndex == arValue.m_usIndex;
    }
};

// src: reasoned name (pack has no decoration for 0x1410bce30)
template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    unsigned int result = 0xFFFFFFFF;
    unsigned int i = aiStartIndex;
    while (i < arArray.size)
    {
        if (result != 0xFFFFFFFF)
            break;
        if (arFunctor(*(static_cast<const T*>(arArray.data) + i), arValue))
            result = i;
        i++;
    }
    return result;
}

template unsigned int Find<BSFastNavmeshEdgeHandle, FindEdgePredicateB, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, const BSFastNavmeshEdgeHandle&, unsigned int, const FindEdgePredicateB&);
}   // namespace ns_Find_CombatUtilities

// @f4 0x1410bce30
namespace ns_Find_CombatUtilities_2 {
class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct BSFastNavmeshTriHandle
{
    void* m_pData;                          // +0x00
    unsigned short m_usIndex;               // +0x08
    unsigned char m_pad_000a[6];            // +0x0a
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;                         // +0x10
};

struct FindEdgeFunctor
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEntry, const BSFastNavmeshEdgeHandle& arValue) const
    {
        return arEntry.m_pData == arValue.m_pData && arEntry.m_usIndex == arValue.m_usIndex;
    }
};

// src: reasoned name (pack has no decoration for 0x1410bce30)
template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned int aiStartIndex, const Functor& arFunctor)
{
    unsigned int result = 0xFFFFFFFF;
    unsigned int i = aiStartIndex;
    while (i < arArray.size)
    {
        if (result != 0xFFFFFFFF)
            break;
        if (arFunctor(*(static_cast<const T*>(arArray.data) + i), arValue))
            result = i;
        i++;
    }
    return result;
}

template unsigned int Find<BSFastNavmeshEdgeHandle, FindEdgeFunctor, BSScrapArrayAllocator, BSFastNavmeshEdgeHandle>(
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&, const BSFastNavmeshEdgeHandle&, unsigned int, const FindEdgeFunctor&);
}   // namespace ns_Find_CombatUtilities_2

// @f4 0x1410bce90
namespace ns_Find_CombatUtilities_3 {
// A scratched array allocator base.  src: PC_PDB_2019 type
struct BSScrapArrayAllocator {
    uint8_t m_pad000[8];
};

// src: PC_PDB_2019 (BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    T* m_pData;                  // +0x08
    uint32_t m_uiField10;        // +0x10
    uint32_t m_uiField14;        // +0x14
    BSTArrayBase m_Base;         // +0x18

    unsigned int GetSize() const { return m_Base.size; }
    const T& operator[](unsigned int auiIndex) const { return m_pData[auiIndex]; }
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle {
    uint64_t m_uData0;   // +0x00
    uint16_t m_uData1;   // +0x08
    uint8_t m_pad00a[6];
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;      // +0x10
    uint8_t m_pad014[4];
};

// The comparator the template is instantiated with.  src: reasoned name
struct EdgeEqual {
    bool operator()(const BSFastNavmeshEdgeHandle& arLeft,
                    const BSFastNavmeshEdgeHandle& arRight) const
    {
        return arLeft.m_uData0 == arRight.m_uData0 && arLeft.m_uData1 == arRight.m_uData1;
    }
};

// Finds the first element at or after aiStartIndex that satisfies arFunctor,
// returning -1 when there is none.
unsigned int Find_CombatUtilities(const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
                           const BSFastNavmeshEdgeHandle& arValue,
                           unsigned int aiStartIndex,
                           const EdgeEqual& arFunctor)
{
    unsigned int result = (unsigned int)-1;

    for (unsigned int i = aiStartIndex;
         i < arArray.GetSize() && result == (unsigned int)-1; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            result = i;
    }

    return result;
}
}   // namespace ns_Find_CombatUtilities_3

// @f4 0x1410bcef0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c {
class Actor;
class TESForm;

class BGSObjectInstance {
public:
    TESForm* object;           // +0x00
    void* instanceData;        // +0x08
};

class CombatRange {
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;            // +0x00
    float maxRange;            // +0x04
};

class CombatUtilities {
public:
    // Q14: noalias stands in for what the game's compiler saw of this function (it fills the range and keeps no
    // address), so the range's zero store is placed as in the game.
    __declspec(noalias) static void CalculateItemRanges(Actor* a_actor, const BGSObjectInstance& a_item, CombatRange& a_range,
                                    TESForm* a_ammo);
};

struct Form {
    uint8_t unk00[0x1a];
    uint8_t formType;          // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry {
    BGSObjectInstance item;    // +0x00 (item.object is the form)
    uint8_t unk10[0x18];
};

template <class T>
class Iter {
public:
    explicit Iter(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray {
    Iter<Entry> begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return Iter<Entry>(first);
    }
    Iter<Entry> end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter<Entry>(last);
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor {
    void* unk00;
    Actor*** actor;            // +0x08
    float* best;               // +0x10
};

// The longest reach among the equipped weapons whose level is -1 to 6.
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c(EntryArray& a_array, const Functor& a_functor)
{
    for (Entry& entry : a_array) {
        Form* form = reinterpret_cast<Form*>(entry.item.object);
        if (form->formType == 0x2b) {
            switch (form->GetLevel()) {
            case -1:
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6: {
                Actor** const actor = *a_functor.actor;
                CombatRange range;
                CombatUtilities::CalculateItemRanges(*actor, entry.item, range, 0);
                float& best = *a_functor.best;
                best = best > range.maxRange ? best : range.maxRange;
                break;
            }
            default:
                break;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c

// @f4 0x1410bcfa0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2f4071ce {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct EquippedItemObject
{
    uint8_t unk00[0x1A];
    uint8_t cFormType;
    uint8_t unk1B[0x2B4];
    int8_t cAnimType;
};

struct EquippedItem
{
    EquippedItemObject* pObject;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct OuterCapture
{
    bool* pbFound;
};

struct lambda_2f4071ce1e7aa93fe795c979d4586da5
{
    const uint8_t* pcFormType;
    OuterCapture* const* ppOuter;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == *pcFormType)
        {
            OuterCapture* pOuter = *ppOuter;
            bool bMatch = false;
            int32_t iType = arItem.pObject->cAnimType;
            if (iType >= -1 && iType <= 6)
            {
                bMatch = true;
            }
            *pOuter->pbFound = bMatch;
            return *pOuter->pbFound ? BSContainer::kStop : BSContainer::kContinue;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        return size == 0 ? 0 : static_cast<const T*>(data);
    }

    const T* end() const
    {
        return size == 0 ? 0 : static_cast<const T*>(data) + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

// src: PC_PDB_2019 0x1410bcfa0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<lambda_2f4071ce1e7aa93fe795c979d4586da5>(
    const lambda_2f4071ce1e7aa93fe795c979d4586da5& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const EquippedItem* pIter = begin();
    const EquippedItem* pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = functor(*pIter);
        if (eResult != BSContainer::kContinue)
        {
            break;
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_2f4071ce

// @f4 0x1410bd040
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t lambda_3a5c52fb_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_3a5c52fb_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb

// @f4 0x1410bd150
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344 {
class Actor;
class TESObjectREFR;
class TESFile;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;

// src: modding community (form header and weapon form identifier)
class TESForm {
public:
    virtual ~TESForm();

    enum FormType : uint8_t {
        Weapon = 0x2B
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: reasoned name (partial layout through the base weapon's animation type)
class TESObjectWEAP : public TESForm {
public:
    // Unmapped weapon form components and default instance data.
    uint32_t : 32;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;
    uint32_t : 32;
    uint16_t : 16;
    uint8_t : 8;
    // src: reasoned name (weapon types accepted by the gun range calculation)
    enum WeaponType : uint8_t {
        Gun = 7,
        AlternateGun = 9
    };
    WeaponType weaponType;

    bool IsRangedGun() const
    {
        return weaponType == Gun || weaponType == AlternateGun;
    }
};

// src: modding community (object and instance-data pair)
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 0x1412403e0
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

// src: reasoned name (an object instance stored with its equipment metadata)
class EquippedItem {
public:
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    EquippedItemData* equipData;
};

// src: reasoned name (minimum and maximum distances calculated together)
class CombatRange {
public:
    float minRange;
    float maxRange;

    CombatRange() : minRange(0.0f), maxRange(0.0f) {}
};

// src: PC_PDB_2019 0x1410b8170
// src: PC_PDB_2019 0x1410b7a30
class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& item);
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range,
        TESForm* ammunition);
};

// src: PC_PDB_2019 0x1412403e0
class CombatAIFormulas {
public:
    static float CalcRangedGunAccurateRange(Actor& actor, TESObjectREFR* target,
        const BGSObjectInstanceT<TESObjectWEAP>& weapon);
};

extern const float real_7f7fffff;

namespace BSContainer {
    // src: reasoned name (completion result of a full traversal)
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: reasoned name (captured actor, target and accumulated range)
struct AttackRangeContext {
    Actor& actor;
    TESObjectREFR*& target;
};

// src: reasoned name (tracks the longest accurate range across equipped items)
struct AccurateAttackRangeVisitor {
    const void* visitContext;
    const AttackRangeContext& context;
    float& maxRange;

    BSContainer::ForEachResult operator()(const EquippedItem& equipped) const
    {
        const BGSObjectInstance& item = equipped.item;
        if (CombatUtilities::IsOffensiveItem(item)) {
            const AttackRangeContext& attack = context;
            TESObjectREFR* target = attack.target;
            Actor& actor = attack.actor;
            CombatRange range;
            CombatUtilities::CalculateItemRanges(&actor, item, range, nullptr);

            float itemRange = range.maxRange;
            const TESForm* object = item.object;
            float accurateRange = object && object->formType == TESForm::Weapon &&
                    static_cast<const TESObjectWEAP*>(object)->IsRangedGun()
                ? CombatAIFormulas::CalcRangedGunAccurateRange(actor, target,
                      static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(item))
                : real_7f7fffff;
            if (itemRange >= accurateRange)
                itemRange = accurateRange;
            maxRange = maxRange > itemRange ? maxRange : itemRange;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1410bd150
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

template <>
template <>
BSContainer::ForEachResult
BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach(const AccurateAttackRangeVisitor& functor) const
{
    // Q14: Initialize both iterators before the independent begin and end checks.
    const EquippedItem* last = nullptr;
    const EquippedItem* first = nullptr;
    if (size != 0)
        first = static_cast<const EquippedItem*>(data);
    if (size != 0)
        last = static_cast<const EquippedItem*>(data) + size;
    for (; first != last; ++first) {
        if (functor(*first) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344

// @f4 0x1410bd260
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9985ecde {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9985ecde(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9985ecde

// @f4 0x1410bd2e0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5 {
class Actor;
class TESForm;

class BGSObjectInstance {
public:
    TESForm* object;           // +0x00
    void* instanceData;        // +0x08
};

class CombatRange {
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;            // +0x00
    float maxRange;            // +0x04
};

class CombatUtilities {
public:
    // Q14: noalias stands in for what the game's compiler saw of this function (it fills the range and keeps no
    // address), so the range's zero store is placed as in the game.
    __declspec(noalias) static void CalculateItemRanges(Actor* a_actor, const BGSObjectInstance& a_item, CombatRange& a_range,
                                    TESForm* a_ammo);
};

struct Form {
    uint8_t unk00[0x1a];
    uint8_t formType;          // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry {
    BGSObjectInstance item;    // +0x00 (item.object is the form)
    uint8_t unk10[0x18];
};

template <class T>
class Iter {
public:
    explicit Iter(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray {
    Iter<Entry> begin()
    {
        Entry* first = 0;
        if (size) {
            first = data;
        }
        return Iter<Entry>(first);
    }
    Iter<Entry> end()
    {
        Entry* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter<Entry>(last);
    }

    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor {
    void* unk00;
    Actor*** actor;            // +0x08
    float* best;               // +0x10
};

// The longest reach among the equipped weapons whose level is not 8.
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5(EntryArray& a_array, const Functor& a_functor)
{
    for (Entry& entry : a_array) {
        Form* form = reinterpret_cast<Form*>(entry.item.object);
        if (form->formType == 0x2b) {
            if (form->level != 8) {
                Actor** const actor = *a_functor.actor;
                CombatRange range;
                CombatUtilities::CalculateItemRanges(*actor, entry.item, range, 0);
                float& best = *a_functor.best;
                best = best > range.maxRange ? best : range.maxRange;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5

// @f4 0x1410bd380
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595 {
class BGSObjectInstance;

class CombatRange {
public:
    float minRange;
    float maxRange;
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}
};

class CombatUtilities {
public:
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range, TESForm* form);  // src: PC_PDB_2019 0x1410b7a30
};

struct EquippedItem {
    uint64_t item0;
    uint64_t item8;
    uint64_t item10;
    uint64_t item18;
    uint64_t item20;
};

struct ActorHolder {
    Actor* actor;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern bool lambda_275958fa_operator_call(void* ctx, const EquippedItem& item);

inline float GetItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
{
    CombatRange range;
    CombatUtilities::CalculateItemRanges(apActor, arItem, range, 0);
    return range.maxRange;
}

struct CalcRangeFunctor {
    void* filterCtx;
    ActorHolder** holder;
    float* maxRange;

    BSContainer::ForEachResult operator()(const EquippedItem& equipped) const
    {
        if (lambda_275958fa_operator_call(filterCtx, equipped)) {
            const BGSObjectInstance& inst = *reinterpret_cast<const BGSObjectInstance*>(&equipped);
            const float fRange = GetItemMaxRange((*holder)->actor, inst);
            *maxRange = (*maxRange > fRange) ? *maxRange : fRange;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1410bd380
BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595(const BSTArray<EquippedItem, BSTArrayHeapAllocator>& arr, const CalcRangeFunctor& functor)
{
    const EquippedItem* last = 0;
    const EquippedItem* it = 0;
    if (arr.size != 0) {
        it = static_cast<const EquippedItem*>(arr.data);
    }
    if (arr.size != 0) {
        last = static_cast<const EquippedItem*>(arr.data) + arr.size;
    }
    for (; it != last; ++it) {
        functor(*it);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595

// @f4 0x1410bd420
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_ca9f379e {
struct Element
{
    uint8_t unknown000[0x14];
};

struct Visitor
{
    uint64_t unknown000;
};

uint32_t lambda_5d91e673_operator_call(uint64_t context, Element* element);

class ElementArray
{
public:
    uint32_t BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_ca9f379e(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_ca9f379e(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = lambda_5d91e673_operator_call(visitor->unknown000, element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_ca9f379e

// @f4 0x1410bd4a0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346 {
class Actor;
class TESForm;
class BGSObjectInstance;

class CombatRange {
public:
    float minRange;
    float maxRange;
    CombatRange() : minRange(0), maxRange(0) {}
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& item);  // src: PC_PDB_2019 0x1410b8170
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range, TESForm* form);  // src: PC_PDB_2019 0x1410b7a30
};

struct EquippedItem {
    char item[0x28];
};

struct ActorHolder {
    Actor* actor;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

inline float GetItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
{
    CombatRange range;
    CombatUtilities::CalculateItemRanges(apActor, arItem, range, 0);
    return range.maxRange;
}

// Captures of the lambda in the combat utilities' range scan.
struct RangeScanLambda {
    void* unusedCapture;
    ActorHolder** holder;
    float* maxRange;

    ForEachResult operator()(const EquippedItem& equipped) const
    {
        const BGSObjectInstance& inst = *reinterpret_cast<const BGSObjectInstance*>(&equipped);
        if (CombatUtilities::IsOffensiveItem(inst)) {
            const float fRange = GetItemMaxRange((*holder)->actor, inst);
            *maxRange = (*maxRange > fRange) ? *maxRange : fRange;
        }
        return kContinue;
    }
};

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<EquippedItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const EquippedItem* begin() const
    {
        const EquippedItem* first = 0;
        if (size)
            first = static_cast<const EquippedItem*>(data);
        return first;
    }
    const EquippedItem* end() const
    {
        const EquippedItem* last = 0;
        if (size)
            last = static_cast<const EquippedItem*>(data) + size;
        return last;
    }
};

// src: PC_PDB_2019 0x1410bd4a0
ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346(const BSTArray<EquippedItem, BSTArrayHeapAllocator>* array, const RangeScanLambda& functor)
{
    const EquippedItem* it = array->begin();
    const EquippedItem* end = array->end();
    for (; it != end; ++it)
        functor(*it);
    return kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346

// @f4 0x1410bd540
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3ac6f6d {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class Actor;
class TESForm;

class BGSObjectInstance
{
public:
    void* pObject;
    void* pInstanceData;
};

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;
    float fMaxRange;
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
    static void CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, CombatRange& arRange, TESForm* apAmmo);

    static float CalculateItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
    {
        CombatRange range;
        CalculateItemRanges(apActor, arItem, range, 0);
        return range.fMaxRange;
    }
};

extern float real_7f7fffff;

struct EquippedItem
{
    BGSObjectInstance kItem;
    void* pSlot;
    void* pItemData;
    uint32_t uiStackID;
};

struct FindMinimumItemRange
{
    Actor*& pActor;
    float& fMinimumRange;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        float fRange;
        if (CombatUtilities::IsOffensiveItem(arItem.kItem))
        {
            fRange = CombatUtilities::CalculateItemMaxRange(pActor, arItem.kItem);
        }
        else
        {
            fRange = real_7f7fffff;
        }
        float fMin = fMinimumRange;
        if (fMin >= fRange)
        {
            fMin = fRange;
        }
        fMinimumRange = fMin;
        return BSContainer::kContinue;
    }
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const EquippedItem* begin() const
    {
        const EquippedItem* p = 0;
        if (this->size)
        {
            p = static_cast<const EquippedItem*>(this->data);
        }
        return p;
    }

    const EquippedItem* end() const
    {
        const EquippedItem* p = 0;
        if (this->size)
        {
            p = static_cast<const EquippedItem*>(this->data) + this->size;
        }
        return p;
    }

    BSContainer::ForEachResult ForEach(const FindMinimumItemRange& aFunctor) const;
};

// src: PC_PDB_2019 0x1410bd540
BSContainer::ForEachResult EquippedItemArray::ForEach(const FindMinimumItemRange& aFunctor) const
{
    const EquippedItem* it = begin();
    const EquippedItem* last = end();
    for (; it != last; ++it)
    {
        if (aFunctor(*it) != BSContainer::kContinue)
        {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3ac6f6d

// @f4 0x1410bd5e0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t CheckMagicFunctor_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->CheckMagicFunctor_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor

// @f4 0x1410bd710
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8c31f8ff_lambda_e860b016

// @f4 0x1410bdb20
namespace ns_AIProcess_ForEachEquippedItem_lambda_a33a0595 {
// Acquires the lock, spinning with the given pause count.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct EventHandler {
    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595(void* event);
};

struct LockedHandlerOwner {
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();
    EventHandler* AIProcess_GetEquippedItemArray();
    int AIProcess_ForEachEquippedItem_lambda_a33a0595(void* event);
};

int LockedHandlerOwner::AIProcess_ForEachEquippedItem_lambda_a33a0595(void* event) {
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock();
    if (lock)
        BSSpinLock_Lock(lock, 0);
    int result;
    EventHandler* handler = AIProcess_GetEquippedItemArray();
    if (handler)
        result = handler->BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a33a0595(event);
    else
        result = 1;
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_a33a0595

// @f4 0x1410bdd40
namespace ns_AIProcess_ForEachEquippedItem_lambda_e3ac6f6d {
// Lock-protected helper: acquires a guard, runs two callbacks and releases the guard.
// src: reasoned name
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t reserved);
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* arg);
void* AIProcess_GetEquippedItemArray(void* arg);
int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3ac6f6d(void* object, void* value);

int AIProcess_ForEachEquippedItem_lambda_e3ac6f6d(void* arg1, void* arg2)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(arg1);
    if (lock)
        BSSpinLock_Lock(lock, 0);

    void* object = AIProcess_GetEquippedItemArray(arg1);
    int result;
    if (object)
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e3ac6f6d(object, arg2);
    else
        result = 1;

    if (lock) {
        long count = static_cast<long>(lock->lockCount);
        long newCount = count - 1;
        if (newCount == 0) {
            lock->owningThread = static_cast<uint32_t>(newCount);
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_e3ac6f6d

// @f4 0x1410bde60
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_030d3816 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_7b4684cb(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_030d3816(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_7b4684cb(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_030d3816

// @f4 0x1410bde80
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_c6b2b5f4 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_a35ff238(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_c6b2b5f4(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_a35ff238(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_c6b2b5f4

// @f4 0x1410bdea0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_89419d57 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

struct StaticAvoidNode
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* a_cur) : m_cur(a_cur) {}
    const T& operator*() const { return *m_cur; }
    const T* operator->() const { return m_cur; }
    BSTArrayConstIterator& operator++() { ++m_cur; return *this; }
    bool operator!=(const BSTArrayConstIterator& a_rhs) const { return m_cur != a_rhs.m_cur; }
private:
    const T* m_cur;
};

struct StaticAvoidNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    typedef BSTArrayConstIterator<StaticAvoidNode> const_iterator;

    const_iterator begin() const
    {
        // Q14: ternary avoids early return altering inner-loop register priorities
        return const_iterator(size == 0 ? 0 : static_cast<const StaticAvoidNode*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const StaticAvoidNode*>(data) + size);
    }

    template <class Fn>
    BSContainer::ForEachResult ForEach(const Fn& a_fn) const
    {
        BSContainer::ForEachResult res = BSContainer::Continue;
        for (const_iterator node = begin(), nodeEnd = end(); node != nodeEnd; ++node)
        {
            res = a_fn(*node);
            if (res != BSContainer::Continue)
            {
                break;
            }
        }
        return res;
    }
};

struct AvoidTableEntry
{
    const void* key;
    StaticAvoidNodeArray* value;
    uint64_t next;
};

struct AvoidTable
{
    uint32_t unk00;
    uint32_t m_size;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    AvoidTableEntry* m_entries;

    struct ConstIterator
    {
        const AvoidTableEntry* m_cur;
        const AvoidTableEntry* m_end;

        ConstIterator(const AvoidTableEntry* a_cur, const AvoidTableEntry* a_end)
            : m_cur(a_cur), m_end(a_end)
        {
        }

        const AvoidTableEntry& operator*() const { return *m_cur; }
        const AvoidTableEntry* operator->() const { return m_cur; }

        static bool IsUnoccupied(const AvoidTableEntry* a_cur, const AvoidTableEntry* a_end)
        {
            return a_cur < a_end && !a_cur->next;
        }

        ConstIterator& operator++()
        {
            do
            {
                ++m_cur;
            } while (m_cur < m_end && !m_cur->next);
            return *this;
        }

        bool operator!=(const ConstIterator& a_rhs) const { return m_cur != a_rhs.m_cur; }
    };

    ConstIterator begin() const
    {
        const AvoidTableEntry* cur = 0;
        const AvoidTableEntry* endPtr = 0;
        if (m_entries)
        {
            cur = m_entries;
            endPtr = m_entries + m_size;
            while (ConstIterator::IsUnoccupied(cur, endPtr))
            {
                ++cur;
            }
        }
        return ConstIterator(cur, endPtr);
    }

    ConstIterator end() const
    {
        const AvoidTableEntry* endPtr = m_entries ? m_entries + m_size : 0;
        return ConstIterator(endPtr, endPtr);
    }

    template <class Fn>
    void ForEachImpl(const Fn& a_functor) const;
};

struct AvoidInnerFunctor;
extern "C" BSContainer::ForEachResult lambda_5d91e673_operator_call(AvoidInnerFunctor* self, const StaticAvoidNode* node);

struct AvoidInnerWrapper
{
    AvoidInnerFunctor* fn;

    BSContainer::ForEachResult operator()(const StaticAvoidNode& node) const
    {
        return lambda_5d91e673_operator_call(fn, &node);
    }
};

struct AvoidForEachFunctor
{
    BSContainer::ForEachResult* result;
    AvoidInnerFunctor* inner;

    BSContainer::ForEachResult operator()(const AvoidTableEntry& entry) const
    {
        AvoidInnerWrapper w = { inner };
        *result = entry.value->ForEach(w);
        return *result;
    }
};

// src: PC_PDB_2019 0x1410bdea0
template <>
void AvoidTable::ForEachImpl<AvoidForEachFunctor>(const AvoidForEachFunctor& a_functor) const
{
    ConstIterator it = begin();
    ConstIterator endIt = end();
    BSContainer::ForEachResult res = BSContainer::Continue;
    while (it != endIt && res == BSContainer::Continue)
    {
        res = a_functor(*it);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_89419d57

// @f4 0x1410bdfb0
namespace ns_BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_ctor {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_ctor(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_ctor

// @f4 0x142abb2a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities

// @f4 0x142abb2d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatUtilities()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatUtilities

// @f4 0x142abb2e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities

// @f4 0x142abb2f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_2

// @f4 0x142abb300
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_3

// @f4 0x142abb310
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_4();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_4

// @f4 0x142abb320
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_5();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_5

// @f4 0x142abb330
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_6 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_6();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_6

// @f4 0x142abb340
namespace ns_init_DEG_15_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_15_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_15_CombatUtilities()
{
    DEG_15_CombatUtilities = DEG_1_CombatUtilities * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatUtilities

// @f4 0x142abb360
namespace ns_init_DEG_180_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_180_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_180_CombatUtilities()
{
    DEG_180_CombatUtilities = DEG_1_CombatUtilities * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatUtilities

// @f4 0x142abb380
namespace ns_init_DEG_1_CombatUtilities {
extern float DEG_TO_RAD_CombatUtilities;
extern float DEG_1_CombatUtilities;

void init_DEG_1_CombatUtilities()
{
    DEG_1_CombatUtilities = DEG_TO_RAD_CombatUtilities;
}
}   // namespace ns_init_DEG_1_CombatUtilities

// @f4 0x142abb3a0
namespace ns_init_DEG_360_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_360_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_360_CombatUtilities()
{
    DEG_360_CombatUtilities = DEG_1_CombatUtilities * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatUtilities

// @f4 0x142abb3c0
namespace ns_init_DEG_45_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_45_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_45_CombatUtilities()
{
    DEG_45_CombatUtilities = DEG_1_CombatUtilities * 45.0f;
}
}   // namespace ns_init_DEG_45_CombatUtilities

// @f4 0x142abb3e0
namespace ns_init_DEG_60_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_60_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_60_CombatUtilities()
{
    DEG_60_CombatUtilities = DEG_1_CombatUtilities * 60.0f;
}
}   // namespace ns_init_DEG_60_CombatUtilities

// @f4 0x142abb400
namespace ns_init_DEG_90_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float DEG_90_CombatUtilities;

// Derives one global setting from another at startup.
void init_DEG_90_CombatUtilities()
{
    DEG_90_CombatUtilities = DEG_1_CombatUtilities * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatUtilities

// @f4 0x142abb420
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatUtilities {
extern unsigned char EmptyIdentifierSC_CombatUtilities[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatUtilities()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatUtilities, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatUtilities

// @f4 0x142abb550
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatUtilities {
extern const float real_3f800000;
extern const float fHk2BSScaleSC_CombatUtilities;
extern float fBS2HkScaleSC_CombatUtilities;

// Static initializer: stores the ratio of two constants in a global float.
void init_bhkConvert_fBS2HkScaleSC_CombatUtilities()
{
    fBS2HkScaleSC_CombatUtilities = real_3f800000 / fHk2BSScaleSC_CombatUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatUtilities

// @f4 0x142abb6c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatUtilities {
extern float DEG_15_CombatUtilities;
extern float fMaxAngleToConsiderForwardC_CombatUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatUtilities()
{
    fMaxAngleToConsiderForwardC_CombatUtilities = DEG_15_CombatUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatUtilities

// @f4 0x142abb6e0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities {
extern float DEG_15_CombatUtilities;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities = DEG_15_CombatUtilities;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatUtilities

// @f4 0x142abb770
namespace ns_init_Movement_Constants_fSmallAngleS_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float fSmallAngleS_CombatUtilities;

void init_Movement_Constants_fSmallAngleS_CombatUtilities()
{
    fSmallAngleS_CombatUtilities = DEG_1_CombatUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatUtilities

// @f4 0x142abb790
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatUtilities {
extern float DEG_1_CombatUtilities;
extern float fSmallAngleSpeedS_CombatUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatUtilities()
{
    fSmallAngleSpeedS_CombatUtilities = DEG_1_CombatUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatUtilities

// @f4 0x142abb7b0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatUtilities {
extern float fBS2HkScaleSC_CombatUtilities;
extern float vBS2HkScaleSC_CombatUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatUtilities()
{
	vBS2HkScaleSC_CombatUtilities = fBS2HkScaleSC_CombatUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatUtilities = fBS2HkScaleSC_CombatUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatUtilities = fBS2HkScaleSC_CombatUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatUtilities

// @f4 0x142abb7e0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatUtilities {
extern float fHk2BSScaleSC_CombatUtilities;
extern float vHk2BSScaleSC_CombatUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatUtilities()
{
	vHk2BSScaleSC_CombatUtilities = fHk2BSScaleSC_CombatUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatUtilities = fHk2BSScaleSC_CombatUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatUtilities = fHk2BSScaleSC_CombatUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatUtilities

// @f4 0x142beb030
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatUtilities

// @f4 0x142beb090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities

// @f4 0x142beb0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_2

// @f4 0x142beb0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_3

// @f4 0x142beb0c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_4

// @f4 0x142beb0d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_5

// @f4 0x142beb0e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatUtilities_6
