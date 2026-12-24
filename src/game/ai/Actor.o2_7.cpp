// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <float.h>
#include <algorithm>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140d9c1c0
namespace ns_Actor_IsCloseToGround {
struct Object;
struct Local8;
struct Localm38;
struct Result1;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Local8
{
	unsigned int u0;
};

struct Localm38
{
	char pad00[0x8];
	float f8;
};

struct Result1
{
	char pad00[0xa8];
	float fa8;
};

unsigned __int64 AIProcess_GetCharController(unsigned __int64);
Result1* ActorUtils_GetBodyPart3D_Actor_BGSBodyPartDefs_LIMB_ENUM_bool_bool(Object*, void*, unsigned int, unsigned int);
void bhkCharacterController_GetPosition_NiPoint3(unsigned __int64, void*);

unsigned char Actor_IsCloseToGround(Object* apThis, float afArg1)
{
	Localm38 kLocalm38;
	Local8 kLocal8;
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned __int64 r0 = AIProcess_GetCharController(v0);
	Result1* v2;
	v2 = (Result1*)r0;
	if (r0)
	{
	kLocal8.u0 = 0x13;
	Result1* r1 = ActorUtils_GetBodyPart3D_Actor_BGSBodyPartDefs_LIMB_ENUM_bool_bool(apThis, &kLocal8, 0, 0);
	if (r1)
	{
	float v1 = r1->fa8;
	bhkCharacterController_GetPosition_NiPoint3(r0, &kLocalm38);
	return afArg1 >= (v1 - kLocalm38.f8);
	}
	v2 = (Result1*)r1;
	}
	return 1;
	}
	return 1;
}
}   // namespace ns_Actor_IsCloseToGround

// @f4 0x140d9c270
namespace ns_Actor_IsRunningRunOnce {
// Actor_IsRunningRunOnce: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void AIProcess_IsRunningRunOnce();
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
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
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
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner* inner;  // 300

    void Actor_IsRunningRunOnce();
};

void Object::Actor_IsRunningRunOnce()
{
    inner->AIProcess_IsRunningRunOnce();
}
}   // namespace ns_Actor_IsRunningRunOnce

// @f4 0x140d9c290
namespace ns_Actor_GetShowHealthBar {
// Actor::GetShowHealthBar (0x140d9c290): whether to show the floating health bar over a damaged actor in view.

class NiAVObject;
class NiCamera;

bool NodeInFrustum(NiAVObject* apObject, NiCamera* apCamera);

class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

template <class T>
struct BSTSingletonImplicit
{
    static T& QInstance();
};

// src: PC_PDB_2019 (ActorValue, reduced)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char cPad000[0xd8];
    ActorValueInfo* pHealth;   // d8
};

// src: PC_PDB_2019 (TESActorBase, reduced: its ActorValueOwner)
class TESActorBase
{
public:
    char cPad000[0x130];
    ActorValueOwner kActorValueOwner;   // 130
};

class AIProcess
{
public:
    char cPad00[0xdf];
    unsigned char cProcessLevel;    // df
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void VSlot001();
    virtual void VSlot002();
    virtual void VSlot003();
    virtual void VSlot004();
    virtual void VSlot005();
    virtual void VSlot006();
    virtual void VSlot007();
    virtual void VSlot008();
    virtual void VSlot009();
    virtual void VSlot010();
    virtual void VSlot011();
    virtual void VSlot012();
    virtual void VSlot013();
    virtual void VSlot014();
    virtual void VSlot015();
    virtual void VSlot016();
    virtual void VSlot017();
    virtual void VSlot018();
    virtual void VSlot019();
    virtual void VSlot020();
    virtual void VSlot021();
    virtual void VSlot022();
    virtual void VSlot023();
    virtual void VSlot024();
    virtual void VSlot025();
    virtual void VSlot026();
    virtual void VSlot027();
    virtual void VSlot028();
    virtual void VSlot029();
    virtual void VSlot030();
    virtual void VSlot031();
    virtual void VSlot032();
    virtual void VSlot033();
    virtual void VSlot034();
    virtual void VSlot035();
    virtual void VSlot036();
    virtual void VSlot037();
    virtual void VSlot038();
    virtual void VSlot039();
    virtual void VSlot040();
    virtual void VSlot041();
    virtual void VSlot042();
    virtual void VSlot043();
    virtual void VSlot044();
    virtual void VSlot045();
    virtual void VSlot046();
    virtual void VSlot047();
    virtual void VSlot048();
    virtual void VSlot049();
    virtual void VSlot050();
    virtual void VSlot051();
    virtual void VSlot052();
    virtual void VSlot053();
    virtual void VSlot054();
    virtual void VSlot055();
    virtual void VSlot056();
    virtual void VSlot057();
    virtual void VSlot058();
    virtual void VSlot059();
    virtual void VSlot060();
    virtual void VSlot061();
    virtual void VSlot062();
    virtual void VSlot063();
    virtual void VSlot064();
    virtual void VSlot065();
    virtual void VSlot066();
    virtual void VSlot067();
    virtual void VSlot068();
    virtual void VSlot069();
    virtual void VSlot070();
    virtual void VSlot071();
    virtual void VSlot072();
    virtual void VSlot073();
    virtual void VSlot074();
    virtual void VSlot075();
    virtual void VSlot076();
    virtual void VSlot077();
    virtual void VSlot078();
    virtual void VSlot079();
    virtual void VSlot080();
    virtual void VSlot081();
    virtual void VSlot082();
    virtual void VSlot083();
    virtual void VSlot084();
    virtual void VSlot085();
    virtual void VSlot086();
    virtual void VSlot087();
    virtual void VSlot088();
    virtual void VSlot089();
    virtual void VSlot090();
    virtual void VSlot091();
    virtual void VSlot092();
    virtual void VSlot093();
    virtual void VSlot094();
    virtual void VSlot095();
    virtual void VSlot096();
    virtual void VSlot097();
    virtual void VSlot098();
    virtual void VSlot099();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual void VSlot110();
    virtual void VSlot111();
    virtual void VSlot112();
    virtual void VSlot113();
    virtual void VSlot114();
    virtual void VSlot115();
    virtual void VSlot116();
    virtual void VSlot117();
    virtual void VSlot118();
    virtual void VSlot119();
    virtual void VSlot120();
    virtual void VSlot121();
    virtual void VSlot122();
    virtual void VSlot123();
    virtual void VSlot124();
    virtual void VSlot125();
    virtual void VSlot126();
    virtual void VSlot127();
    virtual void VSlot128();
    virtual void VSlot129();
    virtual void VSlot130();
    virtual void VSlot131();
    virtual void VSlot132();
    virtual void VSlot133();
    virtual void VSlot134();
    virtual void VSlot135();
    virtual void VSlot136();
    virtual void VSlot137();
    virtual void VSlot138();
    virtual void VSlot139();
    virtual NiAVObject* Get3D() const;          // 460
    virtual void VSlot141();
    virtual void VSlot142();
    virtual void VSlot143();
    virtual void VSlot144();
    virtual void VSlot145();
    virtual void VSlot146();
    virtual void VSlot147();
    virtual void VSlot148();
    virtual void VSlot149();
    virtual void VSlot150();
    virtual void VSlot151();
    virtual void VSlot152();
    virtual void VSlot153();
    virtual void VSlot154();
    virtual void VSlot155();
    virtual void VSlot156();
    virtual void VSlot157();
    virtual void VSlot158();
    virtual void VSlot159();
    virtual void VSlot160();
    virtual void VSlot161();
    virtual void VSlot162();
    virtual void VSlot163();
    virtual void VSlot164();
    virtual void VSlot165();
    virtual void VSlot166();
    virtual void VSlot167();
    virtual void VSlot168();
    virtual void VSlot169();
    virtual void VSlot170();
    virtual void VSlot171();
    virtual void VSlot172();
    virtual void VSlot173();
    virtual void VSlot174();
    virtual void VSlot175();
    virtual void VSlot176();
    virtual void VSlot177();
    virtual void VSlot178();
    virtual void VSlot179();
    virtual void VSlot180();
    virtual void VSlot181();
    virtual void VSlot182();
    virtual void VSlot183();
    virtual void VSlot184();
    virtual void VSlot185();
    virtual void VSlot186();
    virtual void VSlot187();
    virtual void VSlot188();
    virtual void VSlot189();
    virtual void VSlot190();
    virtual void VSlot191();
    virtual bool IsDead(bool abNotEssential) const;    // 600

    float GetHealth() const;
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreWorldspace, bool abUseBounds, bool abSkipDisabled) const;

    char cPad008[0xd0 - 0x08];
    NiPoint3 kPosition;             // d0
    char cPadDC[0xe0 - 0xdc];
    TESActorBase* pObjectReference; // e0
};

class Actor : public TESObjectREFR
{
public:
    bool GetShowHealthBar();
    float CalculateViewDelta(const NiPoint3& arPoint) const;
    int GetProcessLevel() const { return currentProcess ? currentProcess->cProcessLevel : -1; }

    char cPadE8[0x300 - 0xe8];
    AIProcess* currentProcess;      // 300
};

class PlayerCamera
{
public:
    char cPad000[0x140];
    NiCamera* pCamera;   // 140
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern bool bHealthBarShowing_uValue_str;               // whether health bars show
extern PlayerCamera* Main_spWorldRoot;
extern Actor* pPlayer_2;            // the player
extern const float DEG_180_Actor;       // DEG_180

// src: PC_PDB_2019 0x140d9c290
bool Actor::GetShowHealthBar()
{
    bool bShow = false;
    if (this == TESObjectREFR_pPlayerRefr)
        return false;
    if (bHealthBarShowing_uValue_str)
    {
        ActorValueOwner& rBaseValues = pObjectReference->kActorValueOwner;
        const ActorValueInfo& rHealth = *ActorValue::QInstance().pHealth;
        if (!(GetHealth() >= rBaseValues.GetActorValue(rHealth)))
        {
            if (!IsDead(false) && GetProcessLevel() == 0)
            {
                NiCamera* pCamera = Main_spWorldRoot->pCamera;
                if (NodeInFrustum(Get3D(), pCamera) && !(GetDistanceSqFromReference(pPlayer_2, false, false, true) > 490000.0f))
                {
                    Actor* pPlayer = pPlayer_2;
                    const float fConeAngle = DEG_180_Actor;
                    if (pPlayer->CalculateViewDelta(kPosition) < fConeAngle * 0.5f)
                        bShow = true;
                }
            }
            return bShow;
        }
    }
    return false;
}
}   // namespace ns_Actor_GetShowHealthBar

// @f4 0x140d9c3f0
namespace ns_Actor_SetFaceGenGeomHandle {
// Actor_SetFaceGenGeomHandle: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void AIProcess_SetFaceGenGeomHandle();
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
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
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
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner* inner;  // 300

    void Actor_SetFaceGenGeomHandle();
};

void Object::Actor_SetFaceGenGeomHandle()
{
    inner->AIProcess_SetFaceGenGeomHandle();
}
}   // namespace ns_Actor_SetFaceGenGeomHandle

// @f4 0x140d9c410
namespace ns_Actor_ProcessInWater {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};

struct hknpBody {
  char pad00[0x44];
  unsigned m_collisionFilterInfo;
  char pad48[0x90 - 0x48];
};

class hknpWorld {
public:
  char pad000[0x20];
  hknpBody *m_bodies;
  char pad028[0x690 - 0x28];
  mutable hknpThreadSafetyCheck m_check;

  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    __forceinline ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    __forceinline ~ReadAccess() { check.releaseReadAccess(); }
  };
  __forceinline const hknpBody &getBody(const hknpBodyId &aId) const {
    ReadAccess access(m_check);
    return m_bodies[(int)aId.value()];
  }
  void getBodyAabb(hknpBodyId bodyId, hkAabb &aabbOut) const;
};

class bhkWorld {
public:
  char pad00[0x60];
  hknpWorld *spWorldNP;
};

class hknpCharacterContext;
extern int hknpCharacterContext_getState(const hknpCharacterContext *self);
class hknpCharacterContext {
public:
  int getState() const { return hknpCharacterContext_getState(this); }
};

class bhkCharacterController;
struct bhkCharacterControllerVirtuals {
  void *slots0[64];
  void *(*GetCharacterProxy)(bhkCharacterController *);
};

class bhkCharacterController {
public:
  bhkCharacterControllerVirtuals *pVirtuals;
  char pad008[0x2a0 - 0x8];
  hknpCharacterContext context;
  char pad2a1[0x320 - 0x2a1];
  float fWaterHeight;
  void *GetCharacterProxy() { return pVirtuals->GetCharacterProxy(this); }
};

class AIProcess {
public:
  bhkCharacterController *GetCharController();
};

class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};

class Actor;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(unsigned v = BSUntypedPointerHandle_21_5_hNull) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

class TaskQueueInterface {
public:
  void QueueUpdateActorInWater(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abAdd);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern float fBS2HkScaleSC_Actor;

class TESObjectREFR {
public:
  void *vtable;
  char pad008[0xb8 - 0x8];
  TESObjectCELL *parentCell;
  char padc0[0xd0 - 0xc0];
  NiPoint3 location;
  char paddc[0x300 - 0xdc];
  float GetRelevantWaterHeight() const;
};
extern bool TESObjectREFR_ProcessInWater(TESObjectREFR *self, hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);

class Actor : public TESObjectREFR {
public:
  AIProcess *pCurrentProcess;
  bool GetMoving() const;
  float GetHeight() const;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
  bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
};

static __forceinline float HavokToWorld(float v) { return fBS2HkScaleSC_Actor * v; }
// src: PC_PDB_2019 0x140d9c410
bool Actor::ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime) {
  bool bInWater = false;
  if (parentCell) {
    bhkWorld *pWorld = parentCell->GetHavokWorld();
    if (pWorld) {
      hknpWorld *pWorldNP = pWorld->spWorldNP;
      if (pWorldNP) {
        const hknpBody &body = pWorldNP->getBody(aBodyId);
        unsigned layer = body.m_collisionFilterInfo & 0x7f;
        if (layer == 30) {
          if (pCurrentProcess) {
            bhkCharacterController *pController = pCurrentProcess->GetCharController();
            if (pController && pController->GetCharacterProxy()) {
              if (pController->context.getState() == 5)
                pController->fWaterHeight = HavokToWorld(GetRelevantWaterHeight());
              hkAabb aabb;
              pWorldNP->getBodyAabb(aBodyId, aabb);
              bInWater = afWaterHeight > aabb.m_min(2);
              bool bSubmerged = false;
              if (bInWater && GetMoving())
                bSubmerged = HavokToWorld(GetHeight() + location.z) > afWaterHeight;
              TaskQueueInterface *pQueue = TaskQueueInterface_pInstance;
              pQueue->QueueUpdateActorInWater(GetActorHandle(), bSubmerged);
            }
          }
        } else if (layer == 32 || layer == 8) {
          bInWater = TESObjectREFR_ProcessInWater(this, aBodyId, afWaterHeight, afDeltaTime);
        }
      }
    }
  }
  return bInWater;
}
}   // namespace ns_Actor_ProcessInWater

// @f4 0x140d9cab0
namespace ns_Actor_GetDamageLocation {
namespace BGSBodyPartDefs {
    enum LIMB_ENUM {
        kNone = -1,
        kTorso = 0,
        kFirstLimb = 1,
        kCount = 26
    };
}

using BGSBodyPartDefs::LIMB_ENUM;

class NiNode;

class NiAVObject {
public:
    unsigned char unmodeledObjectState[0x28];
    NiNode* parent;
};

class NiNode : public NiAVObject {};

class BGSBodyPart {
public:
    enum Flag { kSeverable = 1, kExplodable = 8 };

    unsigned char unmodeledPartData[0x114];
    unsigned char flags;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(LIMB_ENUM limb) const;
};

class AIProcess {
public:
    enum Level : unsigned char { kHigh, kMiddleHigh };

    NiNode* GetDamageNode(LIMB_ENUM limb) const;

    unsigned char unmodeledProcessState[0xdf];
    Level level;
};

// Unmodeled virtual methods before Get3D.
template <unsigned Index>
class ReferenceSlot;

template <unsigned Count>
class ReferenceSlots : public ReferenceSlots<Count - 1> {
    virtual void Unmodeled(ReferenceSlot<Count>*);
};

template <>
class ReferenceSlots<0> {};

class TESObjectREFR : public ReferenceSlots<140> {
public:
    virtual NiAVObject* Get3D() const;
    bool GetEditorDead() const;

private:
    unsigned char unmodeledReferenceState[0x2f8];
};

class Actor : public TESObjectREFR {
public:
    LIMB_ENUM GetDamageLocation(NiNode* node);
    BGSBodyPartData* GetBodyPartData() const;

private:
    AIProcess* currentProcess;
};

namespace ActorUtils {
    NiAVObject* GetBodyPart3D(const Actor& actor, NiAVObject& root, const LIMB_ENUM& limb, bool replacementNode);
}

// src: PC_PDB_2019 0x140d9cab0
LIMB_ENUM Actor::GetDamageLocation(NiNode* node) {
    LIMB_ENUM location = BGSBodyPartDefs::kNone;
    if (node && currentProcess) {
        NiAVObject* root = Get3D();
        if (currentProcess->level <= AIProcess::kMiddleHigh) {
            while (node && node != root && location == BGSBodyPartDefs::kNone) {
                for (int limb = BGSBodyPartDefs::kTorso; limb < BGSBodyPartDefs::kCount; ++limb) {
                    if (location != BGSBodyPartDefs::kNone) {
                        break;
                    }
                    if (currentProcess->GetDamageNode(static_cast<LIMB_ENUM>(limb)) == node) {
                        location = static_cast<LIMB_ENUM>(limb);
                    }
                }
                node = node->parent;
            }
        } else if (GetEditorDead()) {
            BGSBodyPartData* bodyParts = GetBodyPartData();
            if (bodyParts) {
                for (LIMB_ENUM limb = BGSBodyPartDefs::kFirstLimb; limb < BGSBodyPartDefs::kCount;
                     limb = static_cast<LIMB_ENUM>(limb + 1)) {
                    if (location != BGSBodyPartDefs::kNone) {
                        break;
                    }
                    BGSBodyPart* part = bodyParts->GetBodyPart(limb);
                    if (part && ((part->flags & BGSBodyPart::kSeverable) || (part->flags & BGSBodyPart::kExplodable))) {
                        NiAVObject* damageNode = ActorUtils::GetBodyPart3D(*this, *root, limb, false);
                        if (damageNode) {
                            for (NiNode* ancestor = node;
                                 ancestor && ancestor != root && location == BGSBodyPartDefs::kNone;
                                 ancestor = ancestor->parent) {
                                if (damageNode == ancestor) {
                                    location = limb;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return location;
}
}   // namespace ns_Actor_GetDamageLocation

// @f4 0x140d9cd20
namespace ns_Actor_IsSkinnedToDismemberedLimb {
// addr: 0x140d9cd20
// src: reasoned; PC_PDB_2019 0x140d9cd20 (Actor::IsSkinnedToDismemberedLimb, param acSegmentIndex)

class BSExtraData;
class ExtraDataList;
class BGSBodyPart;

class BGSBodyPartData;
class TESRace;

// BGSBodyPartData::GetBodyPart
BGSBodyPart* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(const BGSBodyPartData* apData, unsigned int aeLimb);
// TESRace::GetBodyPartData
BGSBodyPartData* TESRace_GetBodyPartData(const TESRace* apRace);

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* apList);

struct DismemberedLimb {
    char pad00[0x24];
    unsigned char ucLimb;
};

struct DismemberedLimbsExtra {
    char pad00[0x20];
    DismemberedLimb** pLimbs;
    char pad28[8];
    unsigned int uiCount;
};

struct BodyPart {
    char pad00[0x120];
    unsigned char ucSegment;
};

struct Actor_140d9cd20 {
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003();
    virtual void V004(); virtual void V005(); virtual void V006(); virtual void V007();
    virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011();
    virtual void V012(); virtual void V013(); virtual void V014(); virtual void V015();
    virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023();
    virtual void V024(); virtual void V025(); virtual void V026(); virtual void V027();
    virtual void V028(); virtual void V029(); virtual void V030(); virtual void V031();
    virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035();
    virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043();
    virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047();
    virtual void V048(); virtual void V049(); virtual void V050(); virtual void V051();
    virtual void V052(); virtual void V053(); virtual void V054(); virtual void V055();
    virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063();
    virtual void V064(); virtual void V065(); virtual void V066(); virtual void V067();
    virtual void V068(); virtual void V069(); virtual void V070(); virtual void V071();
    virtual void V072(); virtual void V073(); virtual void V074(); virtual void V075();
    virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083();
    virtual void V084(); virtual void V085(); virtual void V086(); virtual void V087();
    virtual void V088(); virtual void V089(); virtual void V090(); virtual void V091();
    virtual void V092(); virtual void V093(); virtual void V094(); virtual void V095();
    virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123();
    virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131();
    virtual void V132(); virtual void V133(); virtual void V134(); virtual void V135();
    virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual void V140(); virtual void V141(); virtual void V142(); virtual void V143();
    virtual void V144();
    virtual TESRace* GetVisualsRace() const;

    char pad08[0xf8];
    ExtraDataList* pExtraList;

    bool Actor_IsSkinnedToDismemberedLimb(unsigned char acSegmentIndex);
};

extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData;
extern Actor_140d9cd20* TESObjectREFR_pPlayerRefr;
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;

bool Actor_140d9cd20::Actor_IsSkinnedToDismemberedLimb(unsigned char acSegmentIndex)
{
    DismemberedLimbsExtra* pExtra =
        (DismemberedLimbsExtra*)GetDismemberedLimbsExtraData(pExtraList);
    BGSBodyPartData* pBodyPartData = 0;
    if (BGSBodyPartData_pPlayerBodyPartData && this == TESObjectREFR_pPlayerRefr)
        pBodyPartData = BGSBodyPartData_pPlayerBodyPartData;
    TESRace* pRace = GetVisualsRace();
    if (!pBodyPartData) {
        if (pRace)
            pBodyPartData = TESRace_GetBodyPartData(pRace);
        if (!pBodyPartData)
            pBodyPartData = BGSBodyPartData_pDefaultBodyPartData;
    }
    bool bResult = false;
    if (pExtra && pBodyPartData) {
        unsigned int uiCount = pExtra->uiCount;
        unsigned int i = 0;
        do {
            if (i >= uiCount)
                break;
            BodyPart* pPart = (BodyPart*)BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(
                pBodyPartData, pExtra->pLimbs[i]->ucLimb);
            if (pPart && pPart->ucSegment == acSegmentIndex)
                bResult = true;
            ++i;
        } while (!bResult);
    }
    return bResult;
}
}   // namespace ns_Actor_IsSkinnedToDismemberedLimb

// @f4 0x140d9ce10
namespace ns_Actor_ExplodeLimb {
namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }
class BGSBodyPart;
class BGSExplosion;
class TESObjectCELL;
class TESObjectREFR;
class MagicItem;
class EffectItem;
class MagicCaster;
class Actor;
class TESRace;
class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM) const;
};
class BGSBodyPart {
public:
    char partData[0x114];
    unsigned char flags;
};
class BGSDebris {
public:
    void SpawnDebris(TESObjectCELL*, const NiPoint3&, unsigned, float, TESObjectREFR*) const;
};
class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
    BGSExplosion* GetExplosion(BGSBodyPart*);
    BGSDebris* GetExplosionGenericDebris(BGSBodyPart*);
    unsigned char GetExplosionGenericDebrisCount(BGSBodyPart*);
    float GetExplosionGenericDebrisScale(BGSBodyPart*) const;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
    NiMatrix3& operator=(const NiMatrix3& rhs) {
        for (unsigned row = 0; row < 3; ++row)
            for (unsigned col = 0; col < 4; ++col)
                entry[row][col] = rhs.entry[row][col];
        return *this;
    }
};
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiAVObject {
public:
    char objectData[0x70];
    NiTransform m_kWorld;
};
struct SpawnExplosionData {
    BGSExplosion* pExplosionBase;
    TESObjectCELL* pCell;
    TESObjectREFR* pOwnerRef;
    TESObjectREFR* pExplodedRef;
    TESObjectREFR* pSpawnRef;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicCaster* pCaster;
    NiPoint3 Origin;
    NiMatrix3 Rotation;
    float fScale;
    SpawnExplosionData() : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0),
        pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}
};
class Explosion {
public:
    static Explosion* SpawnExplosion(SpawnExplosionData&);
};
struct ReferenceMethods {
    void* formAndReferenceMethods[145];
    TESRace* (*GetRace)(Actor*);
};
class TESObjectREFR {
public:
    ReferenceMethods* methods;
    char referenceData[0xb8-8];
    TESObjectCELL* parentCell;
    float GetScale() const;
};
class Actor : public TESObjectREFR {
public:
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject* apOldLimb, const NiTransform& aTrans);
};
extern Actor* TESObjectREFR_pPlayerRefr;
extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData;
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;

// src: PC_PDB_2019 0x140d9ce10
void Actor::ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject* apOldLimb, const NiTransform& aTrans) {
    BGSBodyPartData* partData = 0;
    if (BGSBodyPartData_pPlayerBodyPartData && this == TESObjectREFR_pPlayerRefr)
        partData = BGSBodyPartData_pPlayerBodyPartData;
    TESRace* race = methods->GetRace(this);
    if (!partData) {
        if (race) partData = race->GetBodyPartData();
        if (!partData) partData = BGSBodyPartData_pDefaultBodyPartData;
    }
    race = methods->GetRace(this);
    if (!partData || !parentCell) return;
    BGSBodyPart* part = partData->GetBodyPart(aeLimbIndex);
    if (!part || !(part->flags & 8)) return;
    if (race->GetExplosion(part)) {
        SpawnExplosionData data;
        data.pExplosionBase = race->GetExplosion(part);
        data.pCell = parentCell;
        data.Origin.x = aTrans.m_Translate.x;
        data.Origin.y = aTrans.m_Translate.y;
        data.Origin.z = aTrans.m_Translate.z;
        data.Rotation = apOldLimb->m_kWorld.m_Rotate;
        Explosion::SpawnExplosion(data);
    }
    if (race->GetExplosionGenericDebris(part) && race->GetExplosionGenericDebrisCount(part)) {
        TESObjectCELL* cell = parentCell;
        float scale = GetScale() * race->GetExplosionGenericDebrisScale(part);
        race->GetExplosionGenericDebris(part)->SpawnDebris(cell, aTrans.m_Translate,
            race->GetExplosionGenericDebrisCount(part), scale, this);
    }
}
}   // namespace ns_Actor_ExplodeLimb

// @f4 0x140de2200
namespace ns_DetectionData_ctor_DetectionData {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* DetectionData_ctor_DetectionData(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xC));
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    *reinterpret_cast<uint32_t*>((arg0 + 0x14)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x1C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = value10;
    uint32_t value11 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value11;
    uint32_t value12 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x2C)) = value12;
    uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x30));
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = value13;
    uint32_t value14 = *reinterpret_cast<uint32_t*>((arg1 + 0x34));
    *reinterpret_cast<uint32_t*>((arg0 + 0x34)) = value14;
    uint32_t value15 = *reinterpret_cast<uint32_t*>((arg1 + 0x38));
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = value15;
    uint32_t value16 = *reinterpret_cast<uint32_t*>((arg1 + 0x3C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x3C)) = value16;
    uint32_t value17 = *reinterpret_cast<uint32_t*>((arg1 + 0x40));
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = value17;
    uint32_t value18 = *reinterpret_cast<uint32_t*>((arg1 + 0x44));
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = value18;
    uint32_t value19 = *reinterpret_cast<uint32_t*>((arg1 + 0x48));
    *reinterpret_cast<uint32_t*>((arg0 + 0x48)) = value19;
    uint32_t value20 = *reinterpret_cast<uint32_t*>((arg1 + 0x4C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x4C)) = value20;
    uint32_t value21 = *reinterpret_cast<uint32_t*>((arg1 + 0x50));
    *reinterpret_cast<uint32_t*>((arg0 + 0x50)) = value21;
    uint32_t value22 = *reinterpret_cast<uint32_t*>((arg1 + 0x54));
    *reinterpret_cast<uint32_t*>((arg0 + 0x54)) = value22;
    uint32_t value23 = *reinterpret_cast<uint32_t*>((arg1 + 0x58));
    *reinterpret_cast<uint32_t*>((arg0 + 0x58)) = value23;
    uint32_t value24 = *reinterpret_cast<uint32_t*>((arg1 + 0x5C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x5C)) = value24;
    uint32_t value25 = *reinterpret_cast<uint32_t*>((arg1 + 0x60));
    *reinterpret_cast<uint32_t*>((arg0 + 0x60)) = value25;
    uint32_t value26 = *reinterpret_cast<uint32_t*>((arg1 + 0x64));
    *reinterpret_cast<uint32_t*>((arg0 + 0x64)) = value26;
    uint32_t value27 = *reinterpret_cast<uint32_t*>((arg1 + 0x68));
    *reinterpret_cast<uint32_t*>((arg0 + 0x68)) = value27;
    uint32_t value28 = *reinterpret_cast<uint32_t*>((arg1 + 0x6C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x6C)) = value28;
    uint32_t value29 = *reinterpret_cast<uint32_t*>((arg1 + 0x70));
    *reinterpret_cast<uint32_t*>((arg0 + 0x70)) = value29;
    uint32_t value30 = *reinterpret_cast<uint32_t*>((arg1 + 0x74));
    *reinterpret_cast<uint32_t*>((arg0 + 0x74)) = value30;
    uint32_t value31 = *reinterpret_cast<uint32_t*>((arg1 + 0x78));
    *reinterpret_cast<uint32_t*>((arg0 + 0x78)) = value31;
    uint32_t value32 = *reinterpret_cast<uint32_t*>((arg1 + 0x7C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x7C)) = value32;
    uint32_t value33 = *reinterpret_cast<uint32_t*>((arg1 + 0x80));
    *reinterpret_cast<uint32_t*>((arg0 + 0x80)) = value33;
    uint32_t value34 = *reinterpret_cast<uint32_t*>((arg1 + 0x84));
    *reinterpret_cast<uint32_t*>((arg0 + 0x84)) = value34;
    return arg0;
}
}   // namespace ns_DetectionData_ctor_DetectionData

// @f4 0x140de22e0
namespace ns_DetectionLevels_ctor {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* DetectionLevels_ctor(char* p0, uint16_t p1, uint16_t p2)
{
    *reinterpret_cast<uint16_t*>(p0) = p1;
    *reinterpret_cast<uint16_t*>((p0 + 0x2)) = p2;
    return p0;
}
}   // namespace ns_DetectionLevels_ctor

// @f4 0x140de22f0
namespace ns_EnsureAliasCanBePickpocketedFunc_ctor {
extern const void* const EnsureAliasCanBePickpocketedFunc_vftable[];

// src: REASONED sets the initial flag and the dispatch table identified by RTTI.
uint8_t* InitializeEnsureAliasCanBePickpocketedFuncAndSetFlagAt8(uint8_t* fields) {
    fields[8] = 1;
    *reinterpret_cast<const void* const**>(fields) = EnsureAliasCanBePickpocketedFunc_vftable;
    return fields;
}
}   // namespace ns_EnsureAliasCanBePickpocketedFunc_ctor

// @f4 0x140de2310
namespace ns_EquipActorOutfitItemsFunctor_ctor {
extern "C" void TESObjectREFR_HandleOutfitItemsFunctor_ctor(void* self);
extern "C" void* EquipActorOutfitItemsFunctor_vftable;

struct EquipActorOutfitItemsFunctor {
    void* vtable;
    uint8_t unk08[0x38];
    uint8_t unk40;
};

extern "C" EquipActorOutfitItemsFunctor* EquipActorOutfitItemsFunctor_ctor(EquipActorOutfitItemsFunctor* self, uint32_t a2, uint32_t a3, uint8_t a4)
{
    uint8_t flag = a4;
    EquipActorOutfitItemsFunctor* obj = self;
    TESObjectREFR_HandleOutfitItemsFunctor_ctor(obj);
    obj->vtable = &EquipActorOutfitItemsFunctor_vftable;
    obj->unk40 = flag;
    return obj;
}
}   // namespace ns_EquipActorOutfitItemsFunctor_ctor

// @f4 0x140de2390
namespace ns_FindActorsToRespondToCrimeinHighListVisitor_ctor {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t*, char*);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint32_t*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FindActorsToRespondToCrimeinHighListVisitor_ctor(char* p0, char* p1, char* p2)
{
    uint32_t l30;
    *reinterpret_cast<char**>(p0) = p1;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((p2 + 0xC));
    l30 = v1;
    *reinterpret_cast<char**>((p0 + 0x8)) = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&l30, (p0 + 0x8));
    uint32_t v3 = *reinterpret_cast<uint32_t*>((p2 + 0x8));
    l30 = v3;
    *reinterpret_cast<char**>((p0 + 0x10)) = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&l30, (p0 + 0x10));
    return p0;
}
}   // namespace ns_FindActorsToRespondToCrimeinHighListVisitor_ctor

// @f4 0x140de24b0
namespace ns_InventoryInterface_Handle_ctor_Actor {
void InventoryInterface_Handle_ConstructHandle(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* InventoryInterface_Handle_ctor_Actor(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1 = value1;
    InventoryInterface_Handle_ConstructHandle(arg0, &out1);
    return arg0;
}
}   // namespace ns_InventoryInterface_Handle_ctor_Actor

// @f4 0x140de2540
namespace ns_IdleMovementData_ctor_void {
// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// A point padded to 16 bytes.  src: PC_PDB_2019 (class name NiPoint3A); layout src: reasoned
class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A& operator=(const NiPoint3& pt)
    {
        NiPoint3::operator=(pt);
        return *this;
    }
    float fPad;
};
// NiPoint3::ZERO.  src: modding community (Gamebryo)
extern const NiPoint3 NiPoint3_ZERO_2;

// The movement an idle animation makes.  src: PC_PDB_2019 (struct name, field names and types)
struct IdleMovementData {
    // src: PC_PDB_2019 (bound name)
    IdleMovementData();

    NiPoint3A Translation;                     // +00
    NiPoint3A Rotation;                        // +10
    NiPoint3A StartVelocity;                   // +20
    NiPoint3A EndVelocity;                     // +30
    NiPoint3A StartRotSpeed;                   // +40
    NiPoint3A EndRotSpeed;                     // +50
    NiPoint3A AverageRotSpeed;                 // +60
    NiPoint3A TranslationUntilAllowRotation;   // +70
    NiPoint3A VelocityAtAllowRotation;         // +80
    NiPoint3A RotSpeedAtAllowRotation;         // +90
    float fDuration;                         // +A0
    float fTweenStart;                       // +A4
    float fTweenEnd;                         // +A8
    float fRotationTweenStart;               // +AC
    float fRotationTweenEnd;                 // +B0
    float SyncAnimTimes[4];                  // +B4
    bool bUsesAllowRotation;                 // +C4
};

// Builds empty movement data: every vector zero, no tweens, and the sync times unset.
// src: PC_PDB_2019 0x140de2540
IdleMovementData::IdleMovementData()
{
    Translation = NiPoint3_ZERO_2;
    Rotation = NiPoint3_ZERO_2;
    StartVelocity = NiPoint3_ZERO_2;
    EndVelocity = NiPoint3_ZERO_2;
    StartRotSpeed = NiPoint3_ZERO_2;
    EndRotSpeed = NiPoint3_ZERO_2;
    AverageRotSpeed = NiPoint3_ZERO_2;
    TranslationUntilAllowRotation = NiPoint3_ZERO_2;
    VelocityAtAllowRotation = NiPoint3_ZERO_2;
    RotSpeedAtAllowRotation = NiPoint3_ZERO_2;
    fDuration = 0;
    fTweenStart = 0;
    fTweenEnd = 0;
    fRotationTweenStart = 0;
    fRotationTweenEnd = 0;
    bUsesAllowRotation = false;
    float* pTimes = SyncAnimTimes;
    std::fill(pTimes, pTimes + 4, -FLT_MAX);
}
}   // namespace ns_IdleMovementData_ctor_void

// @f4 0x140de2730
namespace ns_IdleResultMovementData_ctor_void {
void IdleMovementData_ctor_void(char*);
void BSFixedString_ctor_void(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* IdleResultMovementData_ctor_void(char* p0)
{
    IdleMovementData_ctor_void(p0);
    BSFixedString_ctor_void((p0 + 0xD0));
    *reinterpret_cast<uint32_t*>((p0 + 0xD8)) = 0x0;
    return p0;
}
}   // namespace ns_IdleResultMovementData_ctor_void

// @f4 0x140de27c0
namespace ns_MovementHandlerOutputDataLargeDelta_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* MovementHandlerOutputDataLargeDelta_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_MovementHandlerOutputDataLargeDelta_ctor

// @f4 0x140de28f0
namespace ns_PathingStreamLoadGameScrapMaps_ctor {
void PathingStreamScrapMaps_ctor(void* apThis);

void* PathingStreamLoadGameScrapMaps_ctor(void* apThis)
{
	PathingStreamScrapMaps_ctor(apThis);
	return apThis;
}
}   // namespace ns_PathingStreamLoadGameScrapMaps_ctor

// @f4 0x140de2910
namespace ns_PathingStreamSaveGameScrapMaps_ctor {
void PathingStreamScrapMaps_ctor(void* apThis);

void* PathingStreamSaveGameScrapMaps_ctor(void* apThis)
{
	PathingStreamScrapMaps_ctor(apThis);
	return apThis;
}
}   // namespace ns_PathingStreamSaveGameScrapMaps_ctor

// @f4 0x140de2930
namespace ns_PathingStreamScrapMaps_ctor {
uint64_t BSTArrayBase_ctor(uint64_t);

extern __declspec(thread) uint64_t PathingStreamScrapMaps_pInstance;

uint64_t PathingStreamScrapMaps_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((arg1 + 0x18));
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    BSTArrayBase_ctor(arg1 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    BSTArrayBase_ctor(arg1 + 0x58);
    PathingStreamScrapMaps_pInstance = arg1;
    return arg1;
}
}   // namespace ns_PathingStreamScrapMaps_ctor

// @f4 0x140de2b30
namespace ns_SetSubGraphFloatVariableFunctor_ctor {
uint64_t BSFixedString_ctor_BSFixedString();

uint64_t SetSubGraphFloatVariableFunctor_ctor(uint64_t arg1, uint64_t arg2, float arg3)
{
    BSFixedString_ctor_BSFixedString();
    *reinterpret_cast<uint8_t*>(arg1 + 0xc) = 1;
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace ns_SetSubGraphFloatVariableFunctor_ctor

// @f4 0x140de2bc0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_bhkPickData_ctor_CFilter_NiPoint3A_NiPoint3A {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end) {

        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start,delta,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void setOriginDirection(const hkVector4f& start, const hkVector4f& direction, const hkSimdFloat32& fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction,fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short,0xffff,struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short,0xffff,struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter=0; m_levelOfDetail=0; }
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0; m_hitResult = 0;
        m_position.setZero(); m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset(); m_hitBodyInfo.reset();
    }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;
class CFilter {
public:
    unsigned uiFilter;
};
extern __declspec(align(16)) const __m128 vBS2HkScaleSC_Actor;
extern __declspec(align(16)) const __m128 DirectX_g_XMMask3;
class NiPoint3A {
public:
    __m128 point;
    hkVector4f ToHavok() const {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(point, vBS2HkScaleSC_Actor), DirectX_g_XMMask3);
        return result;
    }
};
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(CFilter aiFilter, const NiPoint3A& arFrom, const NiPoint3A& arTo);
};

// src: PC_PDB_2019 0x140de2bc0
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3A& arFrom, const NiPoint3A& arTo) : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
        npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
        npCastQuery.m_ray.setEndPoints(arFrom.ToHavok(), arTo.ToHavok());
    }
}   // namespace ns_bhkPickData_ctor_CFilter_NiPoint3A_NiPoint3A
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140de2d80
namespace ns_ActorMovementMessageMap_16_dtor {
void BSTScatterTableBase_dtor_Actor(char*);
extern char BSTFreeList_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ActorMovementMessageMap_16_dtor(char* p0)
{
    BSTScatterTableBase_dtor_Actor((p0 + 0x220));
    *reinterpret_cast<char**>(p0) = BSTFreeList_vftable;
}
}   // namespace ns_ActorMovementMessageMap_16_dtor

// @f4 0x140de2db0
namespace ns_BSScrapArray_TESPackage_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_TESPackage_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_TESPackage_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_TESPackage_dtor

// @f4 0x140de2de0
namespace ns_BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AnimationSpeedInformationTypes_RequestedSpeed_dtor

// @f4 0x140de2f50
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_dtor {
extern "C" {
    void ActorSpeedSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_dtor(void* param) {
    ActorSpeedSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedSmoothedChannel_dtor

// @f4 0x140de2fc0
namespace ns_BSTAnimationGraphDataChannel_dtor_Actor {
extern "C" {
    void ActorTurnDeltaSmoothedChannel_Actor_float_dtor(void* param);
    void BSFixedString_dtor(void* param);
}

extern "C" {
    const void* BSAnimationGraphChannel_vftable[];
}

void BSTAnimationGraphDataChannel_dtor_Actor(void* param) {
    ActorTurnDeltaSmoothedChannel_Actor_float_dtor((uint8_t*)param + 0x20);
    *(const void**)param = BSAnimationGraphChannel_vftable;
    BSFixedString_dtor((uint8_t*)param + 0x10);
}
}   // namespace ns_BSTAnimationGraphDataChannel_dtor_Actor
