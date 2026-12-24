// Functions of game/ai/camera/FurnitureCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141246010
namespace ns_FurnitureCameraState_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool FurnitureCameraState_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_FurnitureCameraState_lambda_3917b636_operator_call

// @f4 0x141246060
namespace ns_FurnitureCameraState_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FurnitureCameraState_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_FurnitureCameraState_lambda_4b841932_operator_call

// @f4 0x1412460b0
namespace ns_FurnitureCameraState_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* ThirdPersonState_vftable;
extern "C" void* BSInputEventUser_vftable;

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState {
    void* vtable;
    uint8_t unk08[0xC0];
    void* unkC8;
    uint8_t unkD0[0x10];
    RefCounted* unkE0;
};

extern "C" void FurnitureCameraState_dtor(ThirdPersonState* self)
{
    self->vtable = &ThirdPersonState_vftable;
    RefCounted* ref = self->unkE0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted*)>(ref->vtable[1])(ref);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_FurnitureCameraState_dtor

// @f4 0x141246c50
namespace ns_FurnitureCameraState_End {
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
void PlayerCamera_SetAllowAutoVanityMode(PlayerCamera* camera, bool flag) throw();                 // a camera update with the state's flag
void Actor_SetLooking(CameraTargetReference* target, float value) throw();      // a target update

// src: RTTI (.?AVFurnitureCameraState@@, a ThirdPersonState); fields from this function
struct FurnitureCameraStateView {
    uint8_t unk000[0x18];
    PlayerCamera* camera;   // 18
    uint8_t unk020[0x136];
    bool unk156;            // 156
};

// src: RTTI (slot 10 of FurnitureCameraState's vtable); the function's name is not known. Updates the camera with the
// flag at +0x156, then the camera's target (when it has one) with 0.
void FurnitureCameraState_End(FurnitureCameraStateView* state)
{
    PlayerCamera_SetAllowAutoVanityMode(state->camera, state->unk156);
    CameraTargetPointer target;
    target.object = 0;
    if (PlayerCamera_GetCameraTarget(state->camera, &target)) {
        Actor_SetLooking(target.object, 0.0f);
    }
    target.Release();
}
}   // namespace ns_FurnitureCameraState_End

// @f4 0x141246cd0
namespace ns_FurnitureCameraState_SaveGame {
void ThirdPersonState_SaveGame();

void FurnitureCameraState_SaveGame(void)
{
    ThirdPersonState_SaveGame();
    return;
}
}   // namespace ns_FurnitureCameraState_SaveGame

// @f4 0x141246ce0
namespace ns_FurnitureCameraState_LoadGame {
void ThirdPersonState_LoadGame();

void FurnitureCameraState_LoadGame(void)
{
    ThirdPersonState_LoadGame();
    return;
}
}   // namespace ns_FurnitureCameraState_LoadGame

// @f4 0x141246cf0
namespace ns_FurnitureCameraState_Revert {
void ThirdPersonState_Revert();

void FurnitureCameraState_Revert(void)
{
    ThirdPersonState_Revert();
    return;
}
}   // namespace ns_FurnitureCameraState_Revert

// @f4 0x141246d00
namespace ns_FurnitureCameraState_GetRotation {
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
// src: modding community (NiQuaternion: four floats)
struct CameraQuaternion {
    float w;
    float x;
    float y;
    float z;
};

void NiQuaternion_FromEulerAnglesXYZ(CameraQuaternion* rotation, float x, float y, float z) throw();  // builds the rotation from angles

// src: RTTI (.?AVFurnitureCameraState@@, a ThirdPersonState); fields from this function
struct FurnitureCameraStateRotationView {
    uint8_t unk000[0x18];
    PlayerCamera* camera;        // 18
    uint8_t unk020[8];
    CameraQuaternion rotation;   // 28
    uint8_t unk038[0x114];
    float unk14C;                // 14C
    float unk150;                // 150
    uint8_t unk154;
    bool unk155;                 // 155 (set: the rotation comes from the angles)
};

// src: RTTI (slot 12 of FurnitureCameraState's vtable); the function's name is not known. Gives the state's own
// rotation, or (with +0x155 set) the rotation built from +0x14C, 0 and +0x150 plus the camera target's slot-199 value.
void FurnitureCameraState_GetRotation(FurnitureCameraStateRotationView* state, CameraQuaternion* rotation)
{
    if (state->unk155) {
        CameraTargetPointer target;
        target.object = 0;
        float value = PlayerCamera_GetCameraTarget(state->camera, &target) ? target.object->v199() : 0.0f;
        NiQuaternion_FromEulerAnglesXYZ(rotation, state->unk14C, 0.0f, value + state->unk150);
        target.Release();
    } else {
        *rotation = state->rotation;
    }
}
}   // namespace ns_FurnitureCameraState_GetRotation

// @f4 0x141246dc0
namespace ns_FurnitureCameraState_GetTranslation {
extern "C" void NiQuaternion_ToRotation(void* self, void* out);
extern "C" void FurnitureCameraState_GetTranslation_NiMatrix3(void* self, void* arg, void* out);

struct VTable {
    uint64_t unk_field_1[12];
    void (*func60)(void* self, void* out);
};

struct Object {
    VTable* vtable;
};

extern "C" void FurnitureCameraState_GetTranslation(Object* self, void* arg)
{
    uint8_t buf20[0x10];
    uint8_t buf30[0x30];
    self->vtable->func60(self, buf20);
    NiQuaternion_ToRotation(buf20, buf30);
    FurnitureCameraState_GetTranslation_NiMatrix3(self, arg, buf30);
}
}   // namespace ns_FurnitureCameraState_GetTranslation

// @f4 0x141246e10
namespace ns_FurnitureCameraState_SetFurniture {
class NiPoint3 {
public:
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

extern "C" const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO
extern SettingT<INISettingCollection> fFurnitureCameraZoom_G;
extern SettingT<INISettingCollection> fFurnitureCameraAngle_G;
extern SettingT<INISettingCollection> fWorkbenchCameraZoom_G;
extern SettingT<INISettingCollection> fWorkbenchCameraPitch_G;
extern SettingT<INISettingCollection> fWorkbenchCameraYaw_G;
extern SettingT<INISettingCollection> fWorkbenchCameraTranslateX_G;
extern SettingT<INISettingCollection> fWorkbenchCameraTranslateY_G;
extern SettingT<INISettingCollection> fWorkbenchCameraTranslateZ_G;

class TESForm;
class TESObjectREFR;

class TESFurniture {
public:
    bool IsWorkbench(const TESObjectREFR* furniture) const;
};

struct OBJ_REFR {
    __declspec(align(16)) NiPoint3 angle;
    __declspec(align(16)) NiPoint3 location;
    TESForm* pObjectReference;
};

class TESObjectREFR {
public:
    bool IsFurniture() const;

    char beforeData[0xc0];
    OBJ_REFR data;
};

class ThirdPersonState {
protected:
    uint64_t state[0x138 / sizeof(uint64_t)];
};

class FurnitureCameraState : public ThirdPersonState {
public:
    void SetFurniture(const TESObjectREFR* apFurniture);

private:
    float fOrigSittingHeading;
    NiPoint3 FocusTranslate;
    float fZoom;
    float fPitch;
    float fYaw;
    bool bIgnoreFurnitureEnterStop;
    bool bUseCurrentHeading;
    bool bPrevAllowAutoVanity;
};

// src: PC_PDB_2019 0x141246e10
void FurnitureCameraState::SetFurniture(const TESObjectREFR* apFurniture)
{
    if (apFurniture && apFurniture->IsFurniture()) {
        const TESFurniture* workbench = reinterpret_cast<const TESFurniture*>(apFurniture->data.pObjectReference);
        if (workbench && workbench->IsWorkbench(apFurniture)) {
            fZoom = fWorkbenchCameraZoom_G.uValue.f;
            fPitch = fWorkbenchCameraPitch_G.uValue.f;
            fYaw = fWorkbenchCameraYaw_G.uValue.f;
            FocusTranslate = NiPoint3(fWorkbenchCameraTranslateX_G.uValue.f,
                                      fWorkbenchCameraTranslateY_G.uValue.f,
                                      fWorkbenchCameraTranslateZ_G.uValue.f);
            bUseCurrentHeading = true;
            return;
        }
    }
    fZoom = fFurnitureCameraZoom_G.uValue.f;
    fPitch = fFurnitureCameraAngle_G.uValue.f;
    fYaw = 0.0f;
    FocusTranslate = NiPoint3_ZERO;
    bUseCurrentHeading = false;
}
}   // namespace ns_FurnitureCameraState_SetFurniture

// @f4 0x141246f40
namespace ns_FurnitureCameraState_GetTranslation_NiMatrix3 {
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMNegateX;
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 first = _mm_unpacklo_ps(c, s);
    matrix.x = first;
    __m128 second =
        _mm_mul_ps(_mm_shuffle_ps(first, first, 0xe1), DirectX_g_XMNegateX);
    matrix.y = second;
    matrix.z = DirectX_g_XMIdentityR2;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};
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
  void set(const RotationMatrix &m) {
    rows[0] = m.x;
    rows[1] = m.y;
    rows[2] = m.z;
  }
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
  char nodeState[0xa0];
  NiPoint3 translation;
};
struct Actor;
struct ActorMethods {
  void *formMethods[139];
  CameraNode *(*getNode)(Actor *, bool);
  void *actorMethods[59];
  float (*getHeading)(Actor *);
};
struct Actor {
  ActorMethods *methods;
  char formState[0x18];
  HandleBase handle;
  char referenceState[0xd0 - 0x30];
  NiPoint3 position;
  const NiPoint3 &getPosition() const { return position; }
  float heading() { return methods->getHeading(this); }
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
class FurnitureCameraState {
  char state[0x18];
  PlayerCamera *camera;
  char orbit[0x13c - 0x20];
  NiPoint3 FocusTranslate;
  float fZoom;

protected:
  void GetTranslation(NiPoint3 &position, const NiMatrix3 &rotation) const;
};
// src: PDB FurnitureCameraState::GetTranslation.
void FurnitureCameraState::GetTranslation(NiPoint3 &position,
                                          const NiMatrix3 &rotation) const {
  ActorPointer actor;
  if (this->camera->PlayerCamera_GetCameraTarget(actor)) {
    position = actor->methods->getNode(actor, false)->translation;
    position.z += actor->GetEyeLevel();
    NiMatrix3 yaw;
    yaw.set(RotationMatrix::aroundZ(-actor->heading()));
    position += yaw * FocusTranslate;
    NiPoint3 back = {0, -fZoom, 0};
    position += rotation * back;
    const NiPoint3 &p = actor->getPosition();
    NiPoint3 origin = {p.x, p.y, p.z};
    origin.z += actor->GetEyeLevel();
    Actor *hit;
    this->camera->ApplyCameraCaster(origin, position, hit, 0);
    this->camera->CollideAndFadeOutActor(position, hit, true);
  }
  actor.release();
}
}   // namespace ns_FurnitureCameraState_GetTranslation_NiMatrix3

// @f4 0x1412472a0
namespace ns_FurnitureCameraState_lambda_f8540068_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool FurnitureCameraState_lambda_f8540068_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_FurnitureCameraState_lambda_f8540068_operator_call

// @f4 0x141247320
namespace ns_FurnitureCameraState_lambda_f09d83ea_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool FurnitureCameraState_lambda_f09d83ea_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_FurnitureCameraState_lambda_f09d83ea_operator_call

// @f4 0x1412473b0
namespace ns_FurnitureCameraState_lambda_f99ba986_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool FurnitureCameraState_lambda_f99ba986_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_FurnitureCameraState_lambda_f99ba986_operator_call

// @f4 0x1412473d0
namespace ns_FurnitureCameraState_lambda_f99ba986_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool FurnitureCameraState_lambda_f99ba986_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_FurnitureCameraState_lambda_f99ba986_helper_func_cdecl

// @f4 0x141247420
namespace ns_FurnitureCameraState_lambda_558d7aa4_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FurnitureCameraState_lambda_558d7aa4_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_FurnitureCameraState_lambda_558d7aa4_operator_call

// @f4 0x141247470
namespace ns_FurnitureCameraState_lambda_558d7aa4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FurnitureCameraState_lambda_558d7aa4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_FurnitureCameraState_lambda_558d7aa4_helper_func_cdecl

// @f4 0x142ac3950
namespace ns_init_DEG_15_FurnitureCameraState {
extern float DEG_1_FurnitureCameraState;
extern float real_41700000;
extern float DEG_15_FurnitureCameraState;

void init_DEG_15_FurnitureCameraState()
{
	DEG_15_FurnitureCameraState = real_41700000 * DEG_1_FurnitureCameraState;
}
}   // namespace ns_init_DEG_15_FurnitureCameraState

// @f4 0x142ac3970
namespace ns_init_DEG_1_FurnitureCameraState {
extern float DEG_TO_RAD_FurnitureCameraState;
extern float DEG_1_FurnitureCameraState;

void init_DEG_1_FurnitureCameraState()
{
    DEG_1_FurnitureCameraState = DEG_TO_RAD_FurnitureCameraState;
}
}   // namespace ns_init_DEG_1_FurnitureCameraState

// @f4 0x142ac3990
namespace ns_init_DEG_360_FurnitureCameraState {
extern float DEG_1_FurnitureCameraState;
extern float real_43b40000;
extern float DEG_360_FurnitureCameraState;

void init_DEG_360_FurnitureCameraState()
{
	DEG_360_FurnitureCameraState = real_43b40000 * DEG_1_FurnitureCameraState;
}
}   // namespace ns_init_DEG_360_FurnitureCameraState

// @f4 0x142ac39b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FurnitureCameraState {
extern unsigned char EmptyIdentifierSC_FurnitureCameraState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FurnitureCameraState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FurnitureCameraState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_FurnitureCameraState

// @f4 0x142ac39c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_FurnitureCameraState {
extern float fHk2BSScaleSC_FurnitureCameraState;
extern float fBS2HkScaleSC_FurnitureCameraState;

float init_bhkConvert_fBS2HkScaleSC_FurnitureCameraState()
{
    fBS2HkScaleSC_FurnitureCameraState = 1.0f / fHk2BSScaleSC_FurnitureCameraState;
    return 1.0f / fHk2BSScaleSC_FurnitureCameraState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FurnitureCameraState

// @f4 0x142ac3ac0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FurnitureCameraState {
extern float DEG_15_FurnitureCameraState;
extern float fMaxAngleToConsiderForwardC_FurnitureCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FurnitureCameraState()
{
    fMaxAngleToConsiderForwardC_FurnitureCameraState = DEG_15_FurnitureCameraState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FurnitureCameraState

// @f4 0x142ac3ae0
namespace ns_init_Movement_Constants_fSmallAngleS_FurnitureCameraState {
extern float DEG_1_FurnitureCameraState;
extern float fSmallAngleS_FurnitureCameraState;

void init_Movement_Constants_fSmallAngleS_FurnitureCameraState()
{
    fSmallAngleS_FurnitureCameraState = DEG_1_FurnitureCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FurnitureCameraState

// @f4 0x142ac3b00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FurnitureCameraState {
extern float DEG_1_FurnitureCameraState;
extern float fSmallAngleSpeedS_FurnitureCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_FurnitureCameraState()
{
    fSmallAngleSpeedS_FurnitureCameraState = DEG_1_FurnitureCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FurnitureCameraState

// @f4 0x142ac3dc0
namespace ns_init_bhkConvert_vBS2HkScaleSC_FurnitureCameraState {
extern float fBS2HkScaleSC_FurnitureCameraState;
extern float vBS2HkScaleSC_FurnitureCameraState;
extern float vBS2HkScaleSC_m128_f32_1_FurnitureCameraState;
extern float vBS2HkScaleSC_m128_f32_2_FurnitureCameraState;

void init_bhkConvert_vBS2HkScaleSC_FurnitureCameraState()
{
	vBS2HkScaleSC_FurnitureCameraState = fBS2HkScaleSC_FurnitureCameraState;
	vBS2HkScaleSC_m128_f32_1_FurnitureCameraState = fBS2HkScaleSC_FurnitureCameraState;
	vBS2HkScaleSC_m128_f32_2_FurnitureCameraState = fBS2HkScaleSC_FurnitureCameraState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FurnitureCameraState

// @f4 0x142ac3df0
namespace ns_init_bhkConvert_vHk2BSScaleSC_FurnitureCameraState {
extern float fHk2BSScaleSC_FurnitureCameraState;
extern float vHk2BSScaleSC_FurnitureCameraState[3];

// src: reasoned name (static initializer filling a global float triple from a shared constant)
void InitPoint()
{
    vHk2BSScaleSC_FurnitureCameraState[0] = fHk2BSScaleSC_FurnitureCameraState;
    vHk2BSScaleSC_FurnitureCameraState[1] = fHk2BSScaleSC_FurnitureCameraState;
    vHk2BSScaleSC_FurnitureCameraState[2] = fHk2BSScaleSC_FurnitureCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_FurnitureCameraState

// @f4 0x142beed10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FurnitureCameraState {
// atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FurnitureCameraState: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        HandleRefCounted* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    HandleRefCounted* object;
    unsigned __int64 unk08;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FurnitureCameraState()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FurnitureCameraState

// @f4 0x142beeda0
namespace ns_atexit_FurnitureCameraState_Update_camTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char camTarget_FurnitureCameraState;
void BSFixedString_dtor(void *object);

void atexit_FurnitureCameraState_Update_camTarget() { BSFixedString_dtor(&camTarget_FurnitureCameraState); }
}   // namespace ns_atexit_FurnitureCameraState_Update_camTarget
