// Functions of game/ai/camera/AutoVanityState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141241b50
namespace ns_AutoVanityState_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AutoVanityState_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_AutoVanityState_lambda_3917b636_operator_call

// @f4 0x141241ba0
namespace ns_AutoVanityState_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AutoVanityState_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AutoVanityState_lambda_4b841932_operator_call

// @f4 0x141241bf0
namespace ns_AutoVanityState_dtor {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void AutoVanityState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::AutoVanityState_dtor()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace ns_AutoVanityState_dtor

// @f4 0x141241c10
namespace ns_AutoVanityState_Begin {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class CameraTargetHandleRefObject {
public:
    virtual ~CameraTargetHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: vtable slot 199 gives a float; its BSHandleRefObject base at +0x20)
class CameraTargetReference {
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
    virtual float v199();

    uint8_t unk08[0x18];
    CameraTargetHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, released by hand)
struct CameraTargetPointer {
    CameraTargetReference* object;

    void Release() throw()
    {
        if (object) {
            CameraTargetHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class PlayerCamera;
bool PlayerCamera_GetCameraTarget(PlayerCamera* camera, CameraTargetPointer* target) throw();  // the camera's target reference
class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;                   // the player character (modding community: PlayerCharacter singleton)
void PlayerCharacter_Show1stPerson(PlayerCharacter* player, bool flag) throw();  // a player update
void SendHUDMessage_AutoVanityMode(bool flag) throw();                    // a global update

// src: RTTI (.?AVAutoVanityState@@, a TESCameraState); fields from this function
struct AutoVanityStateView {
    uint8_t unk00[0x18];
    PlayerCamera* camera;   // 18
    uint8_t unk20[8];
    float unk28;            // 28
};

// src: RTTI (slot 9 of AutoVanityState's vtable); the function's name is not known. When the camera has a target,
// updates the player, keeps the target's slot-199 value at +0x28 and runs SendHUDMessage_AutoVanityMode.
void AutoVanityState_Begin(AutoVanityStateView* state)
{
    CameraTargetPointer target;
    target.object = 0;
    if (PlayerCamera_GetCameraTarget(state->camera, &target)) {
        PlayerCharacter_Show1stPerson(pPlayer_2, false);
        state->unk28 = target.object->v199();
        SendHUDMessage_AutoVanityMode(true);
    }
    target.Release();
}
}   // namespace ns_AutoVanityState_Begin

// @f4 0x141241e40
namespace ns_AutoVanityState_End {
extern void SendHUDMessage_AutoVanityMode(unsigned int value);
void AutoVanityState_End()
{
    SendHUDMessage_AutoVanityMode(0);
}
}   // namespace ns_AutoVanityState_End

// @f4 0x141241e50
namespace ns_AutoVanityState_GetRotation {
// The auto-vanity camera's rotation: a quaternion from the angles 0, 0 and the value at +0x28.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiQuaternion.h
class NiQuaternion
{
public:
    void FromEulerAnglesXYZ(float, float, float);   // sets the quaternion from three angles

    float w;
    float x;
    float y;
    float z;
};

class TESCamera;

// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (AutoVanityState)
class AutoVanityState : public TESCameraState
{
public:
    void GetRotation(NiQuaternion& rotation) const;   // AutoVanityState's GetRotation (src: CommonLibF4 TESCamera.h, slot 0C)

    unsigned char unknown020[0x8];
    float unknown028;   // 028
};

void AutoVanityState::GetRotation(NiQuaternion& rotation) const
{
    rotation.FromEulerAnglesXYZ(0.0f, 0.0f, unknown028);
}
}   // namespace ns_AutoVanityState_GetRotation

// @f4 0x141241e70
namespace ns_AutoVanityState_GetTranslation {
extern "C" void NiQuaternion_ToRotation(void* self, void* out);
extern "C" void AutoVanityState_GetTranslation_NiMatrix3(void* self, void* arg, void* out);

struct VTable {
    uint64_t unk_field_1[12];
    void (*func60)(void* self, void* out);
};

struct Object {
    VTable* vtable;
};

extern "C" void AutoVanityState_GetTranslation(Object* self, void* arg)
{
    uint8_t buf20[0x10];
    uint8_t buf30[0x30];
    self->vtable->func60(self, buf20);
    NiQuaternion_ToRotation(buf20, buf30);
    AutoVanityState_GetTranslation_NiMatrix3(self, arg, buf30);
}
}   // namespace ns_AutoVanityState_GetTranslation

// @f4 0x141241ec0
namespace ns_AutoVanityState_GetTranslation_NiMatrix3 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  void operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
  }
};
class NiMatrix3 {
public:
  __m128 rows[3];
  NiPoint3 operator*(const NiPoint3 &p) const {
    NiPoint3 out = {p.x * rows[0].m128_f32[0] + p.y * rows[1].m128_f32[0] +
                        p.z * rows[2].m128_f32[0],
                    p.x * rows[0].m128_f32[1] + p.y * rows[1].m128_f32[1] +
                        p.z * rows[2].m128_f32[1],
                    p.x * rows[0].m128_f32[2] + p.y * rows[1].m128_f32[2] +
                        p.z * rows[2].m128_f32[2]};
    return out;
  }
};
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long references;
  void release() {
    if (!(_InterlockedDecrement(&references) & 0x3ff))
      DeleteThis();
  }
};
struct CameraNode {
  virtual ~CameraNode();
  virtual void DeleteThis();
  long references;
  char nodeState[0xa0 - 12];
  NiPoint3 translation;
};
struct Actor;
struct ActorMethods {
  void *formMethods[139];
  CameraNode *(*getNode)(Actor *, bool);
};
struct Actor {
  ActorMethods *methods;
  char formState[0x18];
  HandleBase handle;
  float GetEyeLevel();
};
struct ActorPointer {
  Actor *actor;
  ActorPointer() : actor(0) {}
  Actor *operator->() const { return actor; }
  operator Actor *() const { return actor; }
  void release() {
    if (actor) {
      actor->handle.release();
    }
  }
};
struct PlayerCamera {
  bool PlayerCamera_GetCameraTarget(ActorPointer &);
  bool ApplyCameraCaster(const NiPoint3 &, NiPoint3 &, Actor *&, void *);
  void CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool);
};

extern Actor *TESObjectREFR_pPlayerRefr;
extern NiPoint3 NiPoint3_ZERO;
extern float fDefaultAutoVanityZoom_G_uValue_str, fVertibirdAutoVanityZoom_G_uValue_str;
class AutoVanityState {
  char state[0x18];
  PlayerCamera *camera;

protected:
  void GetTranslation(NiPoint3 &, const NiMatrix3 &) const;
};
// src: PC_PDB_2019 0x141241ec0
void AutoVanityState::GetTranslation(NiPoint3 &arTranslation,
                                     const NiMatrix3 &arRotation) const {
  ActorPointer spTarget;
  if (camera->PlayerCamera_GetCameraTarget(spTarget)) {
    CameraNode *node = spTarget->methods->getNode(spTarget, false);
    if (node) {
      _InterlockedIncrement(&node->references);
      arTranslation = node->translation;
      arTranslation.z += spTarget->GetEyeLevel();
      NiPoint3 casterOrigin = {arTranslation.x, arTranslation.y,
                               arTranslation.z};
      NiPoint3 offset;
      offset = NiPoint3_ZERO;
      if (spTarget == TESObjectREFR_pPlayerRefr)
        offset.y -= fDefaultAutoVanityZoom_G_uValue_str;
      else
        offset.y -= fVertibirdAutoVanityZoom_G_uValue_str;
      arTranslation += arRotation * offset;
      Actor *pcollideActor = 0;
      camera->ApplyCameraCaster(casterOrigin, arTranslation, pcollideActor, 0);
      camera->CollideAndFadeOutActor(arTranslation, pcollideActor, true);
      long count = _InterlockedDecrement(&node->references);
      if (!count)
        node->DeleteThis();
    }
  } else {
    arTranslation = NiPoint3_ZERO;
  }
  spTarget.release();
}
}   // namespace ns_AutoVanityState_GetTranslation_NiMatrix3

// @f4 0x141242140
namespace ns_AutoVanityState_lambda_b2de4287_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AutoVanityState_lambda_b2de4287_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_AutoVanityState_lambda_b2de4287_operator_call

// @f4 0x1412421c0
namespace ns_AutoVanityState_lambda_081887cf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool AutoVanityState_lambda_081887cf_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_AutoVanityState_lambda_081887cf_operator_call

// @f4 0x141242250
namespace ns_AutoVanityState_lambda_1e63a5f8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AutoVanityState_lambda_1e63a5f8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_AutoVanityState_lambda_1e63a5f8_operator_call

// @f4 0x141242270
namespace ns_AutoVanityState_lambda_1e63a5f8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool AutoVanityState_lambda_1e63a5f8_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_AutoVanityState_lambda_1e63a5f8_helper_func_cdecl

// @f4 0x1412422c0
namespace ns_AutoVanityState_lambda_92ae5155_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AutoVanityState_lambda_92ae5155_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AutoVanityState_lambda_92ae5155_operator_call

// @f4 0x141242310
namespace ns_AutoVanityState_lambda_92ae5155_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AutoVanityState_lambda_92ae5155_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AutoVanityState_lambda_92ae5155_helper_func_cdecl

// @f4 0x142ac2650
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState

// @f4 0x142ac2680
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AutoVanityState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AutoVanityState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AutoVanityState

// @f4 0x142ac2690
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState

// @f4 0x142ac26a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState

// @f4 0x142ac26b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState

// @f4 0x142ac26c0
namespace ns_init_DEG_15_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float real_41700000;
extern float DEG_15_AutoVanityState;

void init_DEG_15_AutoVanityState()
{
	DEG_15_AutoVanityState = real_41700000 * DEG_1_AutoVanityState;
}
}   // namespace ns_init_DEG_15_AutoVanityState

// @f4 0x142ac26e0
namespace ns_init_DEG_1_AutoVanityState {
extern float DEG_TO_RAD_AutoVanityState;
extern float DEG_1_AutoVanityState;

void init_DEG_1_AutoVanityState()
{
    DEG_1_AutoVanityState = DEG_TO_RAD_AutoVanityState;
}
}   // namespace ns_init_DEG_1_AutoVanityState

// @f4 0x142ac2700
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AutoVanityState {
extern unsigned char EmptyIdentifierSC_AutoVanityState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AutoVanityState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AutoVanityState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AutoVanityState

// @f4 0x142ac2780
namespace ns_init_bhkConvert_fBS2HkScaleSC_AutoVanityState {
extern float fHk2BSScaleSC_AutoVanityState;
extern float fBS2HkScaleSC_AutoVanityState;

float init_bhkConvert_fBS2HkScaleSC_AutoVanityState()
{
    fBS2HkScaleSC_AutoVanityState = 1.0f / fHk2BSScaleSC_AutoVanityState;
    return 1.0f / fHk2BSScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AutoVanityState

// @f4 0x142ac2810
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState {
extern float DEG_15_AutoVanityState;
extern float fMaxAngleToConsiderForwardC_AutoVanityState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState()
{
    fMaxAngleToConsiderForwardC_AutoVanityState = DEG_15_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState

// @f4 0x142ac2830
namespace ns_init_Movement_Constants_fSmallAngleS_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float fSmallAngleS_AutoVanityState;

void init_Movement_Constants_fSmallAngleS_AutoVanityState()
{
    fSmallAngleS_AutoVanityState = DEG_1_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AutoVanityState

// @f4 0x142ac2850
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float fSmallAngleSpeedS_AutoVanityState;

void init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState()
{
    fSmallAngleSpeedS_AutoVanityState = DEG_1_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState

// @f4 0x142ac28e0
namespace ns_init_bhkConvert_vBS2HkScaleSC_AutoVanityState {
extern float fBS2HkScaleSC_AutoVanityState;
extern float vBS2HkScaleSC_AutoVanityState;
extern float vBS2HkScaleSC_m128_f32_1_AutoVanityState;
extern float vBS2HkScaleSC_m128_f32_2_AutoVanityState;

void init_bhkConvert_vBS2HkScaleSC_AutoVanityState()
{
	vBS2HkScaleSC_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
	vBS2HkScaleSC_m128_f32_1_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
	vBS2HkScaleSC_m128_f32_2_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AutoVanityState

// @f4 0x142ac2910
namespace ns_init_bhkConvert_vHk2BSScaleSC_AutoVanityState {
extern float fHk2BSScaleSC_AutoVanityState;
extern float vHk2BSScaleSC_AutoVanityState;
extern float vHk2BSScaleSC_m128_f32_1_AutoVanityState;
extern float vHk2BSScaleSC_m128_f32_2_AutoVanityState;

void init_bhkConvert_vHk2BSScaleSC_AutoVanityState()
{
	vHk2BSScaleSC_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
	vHk2BSScaleSC_m128_f32_1_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
	vHk2BSScaleSC_m128_f32_2_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AutoVanityState

// @f4 0x142bee450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState

// @f4 0x142bee4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState

// @f4 0x142bee4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState

// @f4 0x142bee4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState
