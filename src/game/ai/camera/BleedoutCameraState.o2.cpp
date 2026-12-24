// Functions of game/ai/camera/BleedoutCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1412423e0
namespace ns_lambda_3917b636_operator_call_BleedoutCameraState {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_BleedoutCameraState(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BleedoutCameraState

// @f4 0x141242430
namespace ns_lambda_4b841932_operator_call_BleedoutCameraState {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_BleedoutCameraState(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BleedoutCameraState

// @f4 0x141242480
namespace ns_BleedoutCameraState_Begin {
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
struct NiQuaternion {
  float w, x, y, z;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
};
class NiAVObject : public NiRefObject {};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer &operator=(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->references);
      ptr = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->references);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

class BSSoundHandle {
public:
  bool Play() throw();
  unsigned int uiID;
  bool bAssumeSuccess;
  int eState;
};
class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
};
class BSAudioManager {
public:
  void GetSoundHandleByName(BSSoundHandle &arHandle, const char *apSoundName, float afDistance,
                            unsigned int auiUsageFlags,
                            BSISoundDescriptor::ExtraResolutionData *apData) throw();
};
extern BSAudioManager *BSAudioManager_QInstance() throw();
extern const char *sDeathCameraEffect_uValue_str;

class Actor {};
class PlayerCharacter : public Actor {
public:
  void Show1stPerson(bool abFirstPerson) throw();
};
extern PlayerCharacter *pPlayer_2;

namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_NONE = 0 };
}
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abCheckFirst,
                          bool abTarget) throw();
}

class HUDModeType;
namespace HUDMode {
const HUDModeType &QVATSPlayback() throw();
}
extern void SendHUDMessage_PushHudMode(const HUDModeType &arHUDMode) throw();

class VATS {
public:
  void SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult) throw();
};
extern VATS *BSTSingletonSDMBase_pinstanceS_57;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax) throw();
}
extern float DEG_45_BleedoutCameraState;

struct TESCameraState {
  virtual ~TESCameraState();
  virtual void Begin();
  char inputAndRefs[16];
  void *camera;
  unsigned stateID;
};
struct ThirdPersonState : TESCameraState {
  NiQuaternion rotation, animationRotation;
  NiPoint3 position;
  char thirdPersonData[0x140 - 0x54];
};
struct BleedoutCameraState : ThirdPersonState {
  NiMatrix3 RotationMtx;
  float fZoom, fPitch, fYaw, fRandHeading;
  NiPointer<NiAVObject> spAnimatedBone;
  BSSoundHandle ActiveSound;
  bool bUseCurrentHeading;
  void Begin();
};

// src: PC_PDB_2019 0x141242480
void BleedoutCameraState::Begin() {
  RotationMtx = NiMatrix3_IDENTITY;
  unsigned int uiRand = BSRandom::UnsignedInt(0xffffffff);
  fRandHeading = (float)uiRand * DEG_45_BleedoutCameraState * 3.0518509e-05f;
  SendHUDMessage_PushHudMode(HUDMode::QVATSPlayback());
  BSTSingletonSDMBase_pinstanceS_57->SetMagicTimeSlowdown(0.8f, 0.8f);
  BSAudioManager_QInstance()->GetSoundHandleByName(ActiveSound, sDeathCameraEffect_uValue_str, 0.0f, 0x802, 0);
  ActiveSound.Play();
  pPlayer_2->Show1stPerson(false);
  BGSBodyPartDefs::LIMB_ENUM part = BGSBodyPartDefs::LIMB_NONE;
  spAnimatedBone = ActorUtils::GetBodyPart3D(*pPlayer_2, part, false, false);
}
}   // namespace ns_BleedoutCameraState_Begin

// @f4 0x141242650
namespace ns_BleedoutCameraState_End {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_141242650
{
    virtual ~NiRefObject_141242650();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

extern void* BSTSingletonSDMBase_pinstanceS_57; // the player camera

void  VATS_SetMagicTimeSlowdown(void* camera, float x, float y);
void  BSSoundHandle_Stop(void* effect);
void* HUDMode_QVATSPlayback();
void  SendHUDMessage_PopHudMode(void* camera);

// src: RTTI
class BleedoutCameraState
{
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
    virtual void End(); // slot 10

    uint8_t                unk008[0x178];
    NiRefObject_141242650* target; // 0x180
    uint8_t                effect[0x10]; // 0x188
};

// Virtual slot 10: drops the target, resets the camera offset, stops the effect and resets the camera.
void BleedoutCameraState::End()
{
    NiRefObject_141242650* old = target;
    if (old)
    {
        target = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
        {
            old->DeleteThis();
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_57)
    {
        VATS_SetMagicTimeSlowdown(BSTSingletonSDMBase_pinstanceS_57, 0.0f, 0.0f);
    }
    BSSoundHandle_Stop(effect);
    SendHUDMessage_PopHudMode(HUDMode_QVATSPlayback());
}
}   // namespace ns_BleedoutCameraState_End

// @f4 0x1412426c0
namespace ns_BleedoutCameraState_Update {
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  bool equals(const NiPoint4 &rhs) const {
    int mask =
        _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
    enum { allTrue = 0x80, allFalse = 0x20 };
    unsigned result = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
    return (result & allTrue) != 0;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  bool operator==(const NiMatrix3 &other) const {
    return row[0].equals(other.row[0]) && row[1].equals(other.row[1]) &&
           row[2].equals(other.row[2]);
  }
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
struct NiQuaternion {
  float w, x, y, z;
  void FromEulerAnglesXYZ(float pitch, float roll, float yaw);
  void ToRotation(NiMatrix3 &rotation) const;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    unsigned int uRefs = _InterlockedDecrement(&references);
    if (!uRefs)
      DeleteThis();
  }
};
struct BSHandleRefObject : NiRefObject {
  void release() {
    if (!(_InterlockedDecrement(&references) & 0x3ff))
      DeleteThis();
  }
};
struct Actor {
  struct Methods {
    void *preceding[199];
    float (*GetHeading)(const Actor *);
  } *methods;
  char objectHeader[24];
  BSHandleRefObject handle;
  void release() { handle.release(); }
};
struct NiUpdateData {
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiNode : NiRefObject {
  char sceneData[0x20];
  NiTransform local;
  void NiAVObject_Update(NiUpdateData &);
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
  void release() {
    if (ptr) {
      ptr->release();
      ptr = 0;
    }
  }
};
struct PlayerCamera {
  bool GetCameraTarget(NiPointer<Actor> &);
  bool TESCamera_GetCameraRoot(NiPointer<NiNode> &);
};
struct TESCameraState;
template <class T> class BSTSmartPointer;
struct TESCameraState {
  virtual void Update(BSTSmartPointer<TESCameraState> &);
  char inputAndRefs[16];
  PlayerCamera *camera;
  unsigned stateID;
};
struct ThirdPersonState : TESCameraState {
  NiQuaternion rotation, animationRotation;
  NiPoint3 position;
  char thirdPersonData[0xe4];
};
struct BleedoutCameraState : ThirdPersonState {

  NiMatrix3 cameraRotation;
  float distance, pitch, headingOffset, startHeading;
  NiNode *targetNode;
  char blendState[8];
  bool useActor;
  void Update(BSTSmartPointer<TESCameraState> &);
  bool UpdateTranslation(NiPoint3 &position, const NiMatrix3 &rotation);
};
// src: RTTI BleedoutCameraState, TESCameraState virtual Update.
void BleedoutCameraState::Update(BSTSmartPointer<TESCameraState> &) {
  bool found = false;
  for (unsigned i = 0; !found && i < 4; ++i) {
    if (i || cameraRotation == NiMatrix3_IDENTITY) {
      NiQuaternion q;
      if (!useActor) {
        q.FromEulerAnglesXYZ(pitch, 0.0f, startHeading + 90.0f * i);
      } else {
        NiPointer<Actor> actor;
        float actorHeading = camera->GetCameraTarget(actor)
                                 ? actor->methods->GetHeading(actor.ptr)
                                 : 0.0f;
        q.FromEulerAnglesXYZ(pitch, 0.0f, actorHeading + headingOffset);
        actor.release();
      }
      q.ToRotation(cameraRotation);
    }
    found = UpdateTranslation(position, cameraRotation);
  }
  if (found) {
    NiPointer<NiNode> node;
    if (camera->TESCamera_GetCameraRoot(node)) {
      node->local.rotate = cameraRotation;
      node->local.translate = position;
      NiUpdateData update;
      node->NiAVObject_Update(update);
    }
    node.release();
  }
}
}   // namespace ns_BleedoutCameraState_Update

// @f4 0x141242b20
namespace ns_BleedoutCameraState_UpdateRotation {
class NiQuaternion {
public:
    void FromEulerAnglesXYZ(float x, float y, float z);
};

class Actor;

struct ActorVtable {
    void* unused[0x638 / 8];
    float (__fastcall* getAngle)(Actor* self);
};

class Actor {
public:
    ActorVtable* vtable;
};

struct RefVtable {
    void* unused;
    void (__fastcall* destroy)(void* self);
};

struct RefCount {
    RefVtable* vtable;
    long count;
};

template <class T> class NiPointer {
public:
    T* ptr;
};

class PlayerCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& target) const;
};

class BleedoutCameraState {
public:
    void UpdateRotation(NiQuaternion& out, float angle) const;
};

namespace {

inline void releaseActor(NiPointer<Actor>& p)
{
    Actor* actor = p.ptr;
    if (!actor)
        return;
    RefCount* rc = (RefCount*)((char*)actor + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->count, -1L);
    if (((prev - 1) & 0x3ff) == 0)
        rc->vtable->destroy(rc);
}

}

// src: PC_PDB_2019 0x141242b20
void BleedoutCameraState::UpdateRotation(NiQuaternion& out, float angle) const
{
    const char* self = (const char*)this;
    if (!*(const bool*)(self + 0x190))
    {
        float a = angle + *(const float*)(self + 0x17c);
        out.FromEulerAnglesXYZ(*(const float*)(self + 0x174), 0.0f, a);
    }
    else
    {
        PlayerCamera* cam = *(PlayerCamera**)(self + 0x18);
        NiPointer<Actor> target;
        target.ptr = 0;
        float y = cam->GetCameraTarget(target) ? target.ptr->vtable->getAngle(target.ptr) : 0.0f;
        float a = y + *(const float*)(self + 0x178);
        out.FromEulerAnglesXYZ(*(const float*)(self + 0x174), 0.0f, a);
        releaseActor(target);
    }
}
}   // namespace ns_BleedoutCameraState_UpdateRotation

// @f4 0x141242d50
namespace ns_lambda_c62d7731_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c62d7731_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_c62d7731_operator_call

// @f4 0x141242dd0
namespace ns_lambda_8d940afe_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8d940afe_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_8d940afe_operator_call

// @f4 0x141242e60
namespace ns_lambda_bc19f360_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_bc19f360_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_bc19f360_operator_call

// @f4 0x141242e80
namespace ns_lambda_bc19f360_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_bc19f360_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_bc19f360_helper_func_cdecl

// @f4 0x141242ed0
namespace ns_lambda_59ffb4d4_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS;

// src: PDB 1.10.155 - BSResource::Entry ref-count control word
struct ResourceEntryCtrl {
    volatile unsigned int Value;  // offset 0x0c in ResourceEntry
};

// src: PDB 1.10.155 - BSResource::Entry<...>
struct ResourceEntry {
    char pad0[0x0c];
    ResourceEntryCtrl Ctrl;
};

// src: PDB 1.10.155 - BSResource::EntryDBBase<...>::ForceLoadEntry
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* dbBase, ResourceEntry* entry);

// src: PDB 1.10.155 - <lambda_59ffb4d4bcb008064cf6b854ab424193>::operator()
char lambda_59ffb4d4_operator_call(void* aHandle, ResourceEntry** a2)
{
    ResourceEntry* entry = *a2;
    unsigned __int64 instance = BSTSingletonSDMBase_pinstanceS;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace ns_lambda_59ffb4d4_operator_call

// @f4 0x141242f20
namespace ns_lambda_59ffb4d4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_59ffb4d4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_59ffb4d4_helper_func_cdecl
