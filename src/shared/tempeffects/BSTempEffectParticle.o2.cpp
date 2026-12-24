// Functions of shared/tempeffects/BSTempEffectParticle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x140734370
namespace ns_lambda_3917b636_operator_call_BSTempEffectParticle {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BSTempEffectParticle(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSTempEffectParticle

// @f4 0x1407343c0
namespace ns_lambda_4b841932_operator_call_BSTempEffectParticle {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BSTempEffectParticle(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BSTempEffectParticle

// @f4 0x140734560
namespace ns_BSTempEffectParticle_Spawn_BSTempEffectParticle {
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
namespace BSRandom {
float FloatTwoPi();
}
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}
struct RotationAxes {
  __m128 rows[4];
  static RotationAxes aroundZ(float radians) {
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, radians);
    __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    RotationAxes a;
    a.rows[0] = x;
    a.rows[1] = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DirectX_g_XMNegateX);
    a.rows[2] = DirectX_g_XMIdentityR2;
    a.rows[3] = _mm_setr_ps(0, 0, 0, 1);
    return a;
  }
};
struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};
class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    Row &operator=(const Row &rhs) {
      cells[0] = rhs.cells[0];
      cells[1] = rhs.cells[1];
      cells[2] = rhs.cells[2];
      cells[3] = rhs.cells[3];
      return *this;
    }
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  NiMatrix3 operator*(NiMatrix3 const &rhs) const {
    NiMatrix3 product;
    AxisValue xAxis = AxisValue(static_cast<__m128>(row[0]));
    AxisValue yAxis = AxisValue(static_cast<__m128>(row[1]));
    AxisValue zAxis = AxisValue(static_cast<__m128>(row[2]));
    AxisValue first(static_cast<__m128>(rhs.row[0]));
    AxisValue firstX = first.splat<0>() * xAxis;
    product.row[0] =
        (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
    AxisValue second(static_cast<__m128>(rhs.row[1]));
    product.row[1] = (second.splat<1>() * yAxis + second.splat<0>() * xAxis) +
                     second.splat<2>() * zAxis;
    AxisValue third(static_cast<__m128>(rhs.row[2]));
    product.row[2] = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) +
                     third.splat<2>() * zAxis;
    return product;
  }
};

class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z;
  NiPoint3A(const NiPoint3 &point) : x(point.x), y(point.y), z(point.z) {}
};
class BSUtilities {
public:
  static void GetRotationZToVectorTranspose(const NiPoint3A &apVector,
                                            NiMatrix3 &arResult);
};
class TESObjectCELL;
class NiAVObject;
class BSTempEffectParticle {
public:
  static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime,
                                     const char *apParticleFilename,
                                     const NiMatrix3 &aRotation,
                                     const NiPoint3 &aPosition, float afScale,
                                     unsigned int auiFlags,
                                     NiAVObject *apFollowObject);
  static BSTempEffectParticle *Spawn(TESObjectCELL *apCell, float afLifetime,
                                     const char *apParticleFilename,
                                     const NiPoint3 &aVector,
                                     const NiPoint3 &aPosition, float afScale,
                                     unsigned int aiFlags,
                                     NiAVObject *apFollowObject);
};
// src: PC_PDB_2019 0x140734560
BSTempEffectParticle *
BSTempEffectParticle::Spawn(TESObjectCELL *apCell, float afLifetime,
                            const char *apParticleFilename,
                            const NiPoint3 &aVector, const NiPoint3 &aPosition,
                            float afScale, unsigned int aiFlags,
                            NiAVObject *apFollowObject) {
  RotationAxes spin = RotationAxes::aroundZ(-BSRandom::FloatTwoPi());
  NiMatrix3 rotation;
  rotation.row[0] = spin.rows[0];
  rotation.row[1] = spin.rows[1];
  rotation.row[2] = spin.rows[2];
  NiPoint3A aligned(aVector);
  NiMatrix3 particleRot;
  BSUtilities::GetRotationZToVectorTranspose(aligned, particleRot);
  particleRot = particleRot * rotation;
  return Spawn(apCell, afLifetime, apParticleFilename, particleRot, aPosition,
               afScale, aiFlags, apFollowObject);
}
}   // namespace ns_BSTempEffectParticle_Spawn_BSTempEffectParticle

// @f4 0x140734cc0
namespace ns_BSTempEffectParticle_SetDecalImpactData {
void BSTempEffectParticle_StartSounds(void *object);

void BSTempEffectParticle_SetDecalImpactData(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<void **>(bytes + 0xe0) = value;
  BSTempEffectParticle_StartSounds(object);
}
}   // namespace ns_BSTempEffectParticle_SetDecalImpactData

// @f4 0x140734ce0
namespace ns_BSTempEffectParticle_StartSounds {
struct Inner {
    uint8_t unk00[0xa0];
    uint8_t unkA0[8];
};

struct Owner {
    uint8_t unk00[0x30];
    Inner* inner;
    uint8_t unk38[0xa8];
    void* unkE0;
    uint8_t unkE8[8];
    uint8_t unkF0[8];
    uint8_t unkF8[8];
};

struct Request {
    void* unkE0;
    void* innerData;
    Inner* inner;
    void* dataF0;
    void* dataF8;
    bool enabled;
    bool visible;
    bool unk4a;
    uint64_t unk50;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_79;

void BSTempEffectParticle_StopSounds(Owner* owner);
void BGSImpactManager_PlayImpactDataSounds(Manager* manager, Request* request, uint32_t* result);

void BSTempEffectParticle_StartSounds(Owner* owner)
{
    uint32_t result;
    BSTempEffectParticle_StopSounds(owner);
    Inner* inner = owner->inner;
    if (inner && owner->unkE0)
    {
        Request request;
        request.unkE0 = owner->unkE0;
        request.innerData = inner->unkA0;
        request.inner = inner;
        request.dataF0 = owner->unkF0;
        request.dataF8 = owner->unkF8;
        request.enabled = true;
        request.visible = true;
        request.unk4a = false;
        request.unk50 = 0;
        BGSImpactManager_PlayImpactDataSounds(BSTSingletonSDMBase_pinstanceS_79, &request, &result);
    }
}
}   // namespace ns_BSTempEffectParticle_StartSounds

// @f4 0x140734d70
namespace ns_BSTempEffectParticle_StopSounds {
struct Object;

struct Memberf0_Object
{
	char data[0x8];
};

struct Memberf8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf0];
	Memberf0_Object kf0;
	Memberf8_Object kf8;
};

unsigned char BSSoundHandle_IsValid(void*);
void BSSoundHandle_Stop(void*);
void BSSoundHandle_Release(void*, unsigned char);

void BSTempEffectParticle_StopSounds(Object* apThis)
{
	unsigned char r0 = BSSoundHandle_IsValid(&apThis->kf0);
	if ((unsigned char)r0)
	{
	BSSoundHandle_Stop(&apThis->kf0);
	unsigned char r2 = BSSoundHandle_IsValid(&apThis->kf0);
	if ((unsigned char)r2)
	{
	BSSoundHandle_Release(&apThis->kf0, 1);
	}
	}
	unsigned char r4 = BSSoundHandle_IsValid(&apThis->kf8);
	if ((unsigned char)r4)
	{
	BSSoundHandle_Stop(&apThis->kf8);
	unsigned char r6 = BSSoundHandle_IsValid(&apThis->kf8);
	if ((unsigned char)r6)
	{
	BSSoundHandle_Release(&apThis->kf8, 1);
	}
	}
}
}   // namespace ns_BSTempEffectParticle_StopSounds

// @f4 0x140734e10
namespace ns_BSTempEffectParticle_Detach {
class ParticleEffectNode;
struct ParticleSystem;
struct ParticleEffectRegistry;

class ParticleEffectParent {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Detach(ParticleEffectNode* child);
};

class ParticleEffectNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ParticleSystem* AsParticleSystem();

    char base[0x20];
    ParticleEffectParent* parent;
};

struct TempParticleEffect {
    char base[0x30];
    ParticleEffectNode* node;
};

extern ParticleEffectRegistry* BSTSingletonSDMBase_pinstanceS_31;
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(ParticleEffectRegistry*, ParticleEffectNode*);
extern void TESObjectREFR_RemoveMasterParticleAddonNodes(ParticleSystem*);

void BSTempEffectParticle_Detach(TempParticleEffect* effect)
{
    if (!effect->node)
        return;

    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_31, effect->node);
    if (effect->node->parent)
        effect->node->parent->Detach(effect->node);

    ParticleSystem* particles = effect->node->AsParticleSystem();
    if (particles)
        TESObjectREFR_RemoveMasterParticleAddonNodes(particles);
}
}   // namespace ns_BSTempEffectParticle_Detach

// @f4 0x140734e70
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSTempEffectParticle_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS

static inline float AbsFloat(float fVal)
{
    return fVal < 0.0f ? -fVal : fVal;
}

class NiMatrix3
{
public:
    struct Row
    {
        float cells[4];
        Row& operator=(const Row& rhs)
        {
            cells[0] = rhs.cells[0];
            cells[1] = rhs.cells[1];
            cells[2] = rhs.cells[2];
            cells[3] = rhs.cells[3];
            return *this;
        }
        operator __m128() const { return _mm_load_ps(cells); }
        Row& operator=(__m128 v)
        {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    union
    {
        float packed[4];
        struct
        {
            NiPoint3 m_Translate;
            float m_fScale;
        };
    };

    NiTransform() : m_fScale(1.0f) {}

    NiTransform operator*(const NiTransform& rhs) const
    {
        NiTransform res;
        for (int r = 0; r < 3; ++r)
        {
            __m128 v = rhs.m_Rotate.row[r];
            __m128 p0 = _mm_mul_ps(m_Rotate.row[0], _mm_shuffle_ps(v, v, 0x00));
            __m128 p1 = _mm_mul_ps(m_Rotate.row[1], _mm_shuffle_ps(v, v, 0x55));
            __m128 p2 = _mm_mul_ps(m_Rotate.row[2], _mm_shuffle_ps(v, v, 0xaa));
            res.m_Rotate.row[r] = _mm_add_ps(_mm_add_ps(p0, p1), p2);
        }
        __m128 tv = _mm_load_ps(rhs.packed);
        __m128 tp = _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(m_Rotate.row[0], _mm_shuffle_ps(tv, tv, 0x00)),
                _mm_mul_ps(m_Rotate.row[1], _mm_shuffle_ps(tv, tv, 0x55))),
            _mm_mul_ps(m_Rotate.row[2], _mm_shuffle_ps(tv, tv, 0xaa)));
        __m128 selfV = _mm_load_ps(packed);
        _mm_store_ps(res.packed, _mm_add_ps(_mm_mul_ps(tp, _mm_shuffle_ps(selfV, selfV, 0xff)), selfV));
        res.m_fScale = m_fScale * rhs.m_fScale;
        return res;
    }
};

struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), f08(0), f10(0), f18(0) {}

    float fTime;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
};

class NiAVObject : public NiRefObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52();
    virtual void Update(NiUpdateData& arData);

    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    NiTransform m_local;
    NiTransform m_world;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSParticleObjectCloneTask;
class NiNode;

class BSTempEffect : public NiRefObject
{
public:
    virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42();
    virtual bool Update(float afTimeDelta);

    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
};

class BSTempEffectParticle : public BSTempEffect
{
public:
    virtual bool Update(float afTimeDelta);
    bool CheckAttachParticleObject();

    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    uint64_t ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned int uiFlags;
    uint32_t uiUnused94;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
};

bool BSTempEffectParticle::Update(float afTimeDelta)
{
    if (CheckAttachParticleObject())
    {
        bool bResult = BSTempEffect::Update(afTimeDelta);

        if (spFollowObject && spFollowObject->m_uiRefCount == 1)
            spFollowObject = 0;

        if (spParticleObject && spFollowObject)
        {
            NiTransform newTransform = spFollowObject->m_world * kFollowOffset;
            spParticleObject->m_local.m_Translate = newTransform.m_Translate;
            spParticleObject->m_local.m_Rotate = newTransform.m_Rotate;
            spParticleObject->m_local.m_fScale = AbsFloat(newTransform.m_fScale);

            NiUpdateData updateData;
            spParticleObject->Update(updateData);
        }

        return bResult;
    }
    return true;
}
}   // namespace ns_BSTempEffectParticle_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140735040
namespace ns_BSTempEffectParticle_CheckAttachParticleObject {
// Reference-counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        T* pNew = arOther.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    // Lets go of the object.
    void Clear()
    {
        T* pOld = m_pObject;
        if (pOld)
        {
            m_pObject = 0;
            pOld->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;   // 0x0
};

class NiAVObject : public NiRefObject
{
};

class NiNode : public NiAVObject
{
};

namespace BSResource
{
    // What a resource handle points at. The top bits of the control word hold the load state.
    struct EntryBase
    {
        enum
        {
            STATE_MASK   = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY  = 0x40000000
        };

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a volatile; with a plain
        // member the task pointer is not read again after the state test.
        volatile unsigned int uiCtrl;   // 0x0c
    };
}

// Handle to a model in the model database.
class ModelDBHandle
{
public:
    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }

    BSResource::EntryBase* pEntry;   // 0x0
};

// A background task. Its holders count it, and the last one to let go deletes it.
class IOTask
{
public:
    virtual ~IOTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            delete this;
    }

    unsigned char pad_08[0x28];
    unsigned int  uiRefCount;   // 0x30
    int           eState;       // 0x34
};

// Clones a particle object from its model on a background thread once the model is loaded.
class BGSParticleObjectCloneTask : public IOTask
{
public:
    enum
    {
        STATE_DONE = 5
    };

    unsigned char         pad_38[0x8];
    ModelDBHandle         hModel;     // 0x40
    unsigned char         pad_48[0x8];
    NiPointer<NiAVObject> spClone;    // 0x50
    int                   iQueued;    // 0x58
};

class BackgroundProcessThread
{
public:
    void AddTask(IOTask* apTask);
};

class ModelLoader
{
public:
    unsigned char            pad_0000[0x1300];
    BackgroundProcessThread* pBackgroundThread;   // 0x1300
};

// ModelLoader* pinstanceS
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_14;

class BGSDecalEmitter;

class TaskQueueInterface
{
public:
    void QueueAddDecalEmitter(BGSDecalEmitter* apEmitter);
};

// The task queue interface singleton.
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class BSTempEffectParticle
{
public:
    bool CheckAttachParticleObject();

protected:
    void Init();

public:
    unsigned char                         pad_00[0x30];       // BSTempEffect
    NiPointer<NiAVObject>                 spParticleObject;   // 0x30
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;        // 0x38
    ModelDBHandle                         ModelHandle;        // 0x40
    NiPointer<NiNode>                     spParentNode;       // 0x48
    unsigned char                         pad_50[0x98];
    BGSDecalEmitter*                      pDecalEmitter;      // 0xe8
};

// src: PC_PDB_2019 0x140735040
// Answers whether the effect has its particle object. While a clone task is outstanding it first queues the
// task once the model has loaded, then waits for it to finish, takes the clone, initialises the effect and
// drops the task and the parent node.
bool BSTempEffectParticle::CheckAttachParticleObject()
{
    bool bResult = false;
    if (spCloneTask)
    {
        if (spCloneTask->iQueued == 0)
        {
            if (spCloneTask->hModel.IsLoaded())
            {
                spCloneTask->iQueued = 1;
                BSTSingletonSDMBase_pinstanceS_14->pBackgroundThread->AddTask(spCloneTask);
            }
        }
        else if (spCloneTask->eState == BGSParticleObjectCloneTask::STATE_DONE)
        {
            spParticleObject = spCloneTask->spClone;
            Init();
            if (pDecalEmitter)
                TaskQueueInterface_pInstance->QueueAddDecalEmitter(pDecalEmitter);
            spCloneTask.Clear();
            spParentNode.Clear();
            bResult = true;
        }
    }
    else
        bResult = true;
    return bResult;
}
}   // namespace ns_BSTempEffectParticle_CheckAttachParticleObject

// @f4 0x140735160
namespace ns_BSTempEffectParticle_ctor {
struct BSTempEffectParticle;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct NiAVObject;

struct Object6
{
    float m0[4];
    float m10[4];
    float m20[4];
};

struct Object7
{
    float m0;
    float m4;
    float m8;
    Object7& operator=(const Object7& o)
    {
        m0 = o.m0;
        m4 = o.m4;
        m8 = o.m8;
        return *this;
    }
};

struct BSTempEffectParticle
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    float m50[4];
    float m60[4];
    float m70[4];
    Object7 Position;
    float fScale;
    unsigned int uiFlags;
    uint8_t pad94[0x4];
    void* m98;
    unsigned char ma0;
    uint8_t pada1[0x3b];
    int mdc;
    void* pDecalImpactData;
    void* pDecalEmitter;
    unsigned int mf0;
    unsigned short mf4;
    uint8_t padf6[0x2];
    unsigned int mf8;
    unsigned short mfc;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x128];
    Object4* m128;
    uint8_t pad130[0x2];
    unsigned short m132;
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8;
};

struct NiAVObject
{
    uint8_t pad0[0x8];
    int m8;
};

extern unsigned char BSTempEffectParticle_vftable[];
Object3* TESObjectCELL_Get3D(void*);
void* BSTempEffect_ctor_TESObjectCELL_float(void*, void*, float);
void* NiTransform_MakeIdentity(void*);

void* BSTempEffectParticle_ctor(BSTempEffectParticle* apThis, void* apCell, float afLifetime, Object2* arModelHandle, NiAVObject* apFollowObject, const Object6& arRotation, const Object7& arPosition, float afScale, unsigned int auiFlags)
{
    BSTempEffect_ctor_TESObjectCELL_float(apThis, apCell, afLifetime);
    apThis->m0 = BSTempEffectParticle_vftable;
    (&apThis->m30)[0] = 0;
    apThis->m38 = 0;
    void* value2 = arModelHandle->m0;
    arModelHandle->m0 = 0;
    apThis->m40 = value2;
    Object3* result2 = (Object3*)TESObjectCELL_Get3D(apCell);
    Object5* value5;
    if (result2 != 0 && 4 < result2->m132)
    {
        value5 = (Object5*)result2->m128->m20;
    }
    else
    {
        value5 = 0;
    }
    apThis->m48 = value5;
    if (value5 != 0)
    {
        _InterlockedIncrement((long*)&value5->m8);
    }
    _mm_store_ps(apThis->m50, _mm_load_ps(arRotation.m0));
    _mm_store_ps(apThis->m60, _mm_load_ps(arRotation.m10));
    _mm_store_ps(apThis->m70, _mm_load_ps(arRotation.m20));
    apThis->Position = arPosition;
    apThis->fScale = afScale;
    apThis->uiFlags = auiFlags;
    apThis->m98 = apFollowObject;
    if (apFollowObject != 0)
    {
        _InterlockedIncrement((long*)&apFollowObject->m8);
    }
    apThis->mdc = 0x3f800000;
    apThis->pDecalImpactData = 0;
    apThis->pDecalEmitter = 0;
    apThis->mf0 = 0xffffffff;
    (&apThis->mf4)[0] = 0;
    apThis->mf8 = 0xffffffff;
    apThis->mfc = 0;
    NiTransform_MakeIdentity(&apThis->ma0);
    return apThis;
}
}   // namespace ns_BSTempEffectParticle_ctor

// @f4 0x1407354c0
namespace ns_BSTempEffectParticle_ResetGravity {
class NiAVObject;
extern __declspec(thread) unsigned int etMemContextS_2;
extern const __m128 DirectX_g_XMNegateZ, DirectX_g_XMIdentityR1;
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value) throw();

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(unsigned int context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
  ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
  unsigned int saved;
};

struct XMMATRIX {
  __m128 r[4];
};
static __forceinline XMMATRIX XMMatrixRotationY(float Angle) {
  float SinAngle, CosAngle;
  DirectX_XMScalarSinCos(&SinAngle, &CosAngle, Angle);
  __m128 vSin = _mm_set_ss(SinAngle);
  __m128 vCos = _mm_set_ss(CosAngle);
  vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
  XMMATRIX M;
  M.r[2] = vSin;
  M.r[1] = DirectX_g_XMIdentityR1;
  vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
  vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
  M.r[0] = vSin;
  M.r[3] = _mm_set_ps(1, 0, 0, 0);
  return M;
}

struct NiMatrix3 {
  __m128 entry[3];
  void MakeYRotation(float fAngle) throw() {
    XMMATRIX m = XMMatrixRotationY(-fAngle);
    entry[0] = m.r[0];
    entry[1] = m.r[1];
    entry[2] = m.r[2];
  }
};

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase() throw();
  void *pArena;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned int auiSize) const throw();
};

template <class Key> class BSTScrapSet {
public:
  struct Entry {
    Key key;
  };
};

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

template <>
class BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    : public BSTObjectArenaScrapAlloc {
public:
  typedef BSTScrapSet<NiAVObject *>::Entry Entry;
  enum { Capacity = 6 };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned int size;
  };

  BSTBTreePolicy() throw() : uiActiveEntry(0), uiAllocatedSize(Capacity), pRoot(0), pAvailNodes(0) {
    Node *root = static_cast<Node *>(Allocate(128));
    root->size = 0;
    root->children[0] = 0;
    pRoot = root;
  }
  ~BSTBTreePolicy() throw();

  unsigned int uiActiveEntry;
  unsigned int uiAllocatedSize;
  Node *pRoot;
  Node *pAvailNodes;
};

typedef BSTBTreePolicy<NiAVObject *, NiAVObject *, BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    NiAVObjectScrapSet;

struct GravityFunctor {
  NiMatrix3 *pMat;
  NiMatrix3 *pMatPI;
  int lambda_1b931a86_operator_call(NiAVObject *apObject) const throw();
};

struct GravityVisitor {
  GravityFunctor *pFunctor;
};

extern int BSTBTreePolicy_IterateNode_BSTempEffectParticle(NiAVObjectScrapSet::Node *apNode, GravityVisitor &arVisitor) throw();
extern void ResetGravityRecursive_NiAVObject_BSTScrapSet_NiAVObject(NiAVObject *apObject, NiAVObjectScrapSet &arSet) throw();

static __forceinline int VisitNode(NiAVObjectScrapSet::Node *apNode, GravityVisitor &arVisitor) {
  unsigned int n = apNode->size;
  if (!n)
    return 1;
  NiAVObjectScrapSet::Entry *pEntry = apNode->keys;
  NiAVObjectScrapSet::Node **ppChild = apNode->children;
  do {
    if (*ppChild && BSTBTreePolicy_IterateNode_BSTempEffectParticle(*ppChild, arVisitor) != 1)
      return 0;
    if (arVisitor.pFunctor->lambda_1b931a86_operator_call(pEntry->key) != 1)
      return 0;
    ++pEntry;
    ++ppChild;
  } while (--n);
  if (*ppChild)
    return BSTBTreePolicy_IterateNode_BSTempEffectParticle(*ppChild, arVisitor);
  return 1;
}

static __forceinline void ForEach(NiAVObjectScrapSet &arSet, GravityFunctor &arFunctor) {
  GravityVisitor visitor = {&arFunctor};
  if (arSet.pRoot)
    VisitNode(arSet.pRoot, visitor);
}

class BSTempEffectParticle {
protected:
  static void ResetGravity(NiAVObject *apObject);
};

// src: PC_PDB_2019 0x1407354c0
void BSTempEffectParticle::ResetGravity(NiAVObject *apObject) {
  ScopedMemoryContext context(0x3e);
  NiAVObjectScrapSet set;
  ResetGravityRecursive_NiAVObject_BSTScrapSet_NiAVObject(apObject, set);
  NiMatrix3 matPI;
  matPI.MakeYRotation(3.1415927f);
  NiMatrix3 mat;
  GravityFunctor functor = {&mat, &matPI};
  ForEach(set, functor);
}
}   // namespace ns_BSTempEffectParticle_ResetGravity

// @f4 0x140735650
namespace ns_CloneFromModelHandle {
extern "C" unsigned char appMain_2[];
extern "C" unsigned char str_Resource[];
extern "C" unsigned char str_urce[];
extern "C" unsigned char NiExtraData_ms_RTTI[];
extern "C" unsigned char str_A0x6f4c581a[];


struct SharedObject : public NiRefObject
{
};

struct IntrusivePtr
{
    SharedObject* object;
};

struct Holder
{
    uint8_t unk00[0x20];
    SharedObject* object;
};

struct Source
{
    Holder* holder;
};

uint32_t TES_GetUnusedCachedParticleObject(void* tes, SharedObject* object, IntrusivePtr* ptr);

struct MapTable
{
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    uint8_t unk28[8];
};

struct SetTable
{
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d[3];
};

struct CloningProcess
{
    uint8_t unk00[8];
    MapTable mapTable;
    SetTable setTable;
    float unk68;
    float unk6c;
    float unk70;
};

SharedObject* NiObject_Clone_NiCloningProcess(SharedObject* object, CloningProcess* process);
extern "C" IntrusivePtr* NiPointer_NiAVObject_operator_assign_NiAVObject(IntrusivePtr* self, SharedObject* object);
void BSTScatterTableBase_dtor_BGSGrassManager_2(SetTable* table);
void BSTScatterTableBase_dtor_BGSGrassManager(MapTable* table);

// src: PC_PDB_2019 0x140735650
// `anonymous namespace'::CloneFromModelHandle (PDB name; defined at file scope so the checker can bind it)
void CloneFromModelHandle(IntrusivePtr* self, Source* source, uint32_t flags)
{
    SharedObject* object = source->holder->object;
    if (!object) return;

    object->IncRefCount();

    if ((flags & 1) == 0 || (*(void**)(appMain_2 + 0x10)) == 0 ||
        TES_GetUnusedCachedParticleObject((*(void**)(appMain_2 + 0x10)), object, self) == 0)
    {
        long previous = _InterlockedExchangeAdd((long*)&object->m_uiRefCount, 1);
        bool assignDirectly = static_cast<uint32_t>(previous + 1) <= 3;
        if (assignDirectly)
        {
            SharedObject* old = self->object;
            if (old != object)
            {
                object->IncRefCount();
                self->object = object;
                if (old)
                    old->DecRefCount();
            }
        }
        if (!assignDirectly && (flags & 2) != 0)
        {
            CloningProcess process;
            process.mapTable.unk10 = (str_Resource + 0x10);
            process.mapTable.unk04 = 0;
            process.mapTable.unk08 = 0;
            process.setTable.unk10 = (str_urce + 0x10);
            process.mapTable.unk0c = 0;
            process.setTable.unk28 = (*(uint32_t*)(NiExtraData_ms_RTTI + 0x10));
            process.mapTable.unk20 = 0;
            process.setTable.unk04 = 0;
            process.setTable.unk08 = 0;
            process.setTable.unk0c = 0;
            process.setTable.unk20 = 0;
            process.setTable.unk2c = (*(uint8_t*)(str_A0x6f4c581a + 0x10));
            process.unk70 = 1.0f;
            process.unk6c = 1.0f;
            process.unk68 = 1.0f;

            SharedObject* clone = NiObject_Clone_NiCloningProcess(object, &process);
            NiPointer_NiAVObject_operator_assign_NiAVObject(self, clone);
            BSTScatterTableBase_dtor_BGSGrassManager_2(&process.setTable);
            BSTScatterTableBase_dtor_BGSGrassManager(&process.mapTable);
        }
        object->DecRefCount();
    }
    object->DecRefCount();
}
}   // namespace ns_CloneFromModelHandle

// @f4 0x1407357e0
namespace ns_ResetGravityRecursive {
class NiNode;
struct NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
extern const NiRTTI NiParticleSystem_ms_RTTI; // NiParticleSystem
extern const NiRTTI NiPSysGravityModifier_ms_RTTI; // NiPSysGravityModifier
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;


template <class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkType) const
    {
        for (const NiRTTI* pkRTTI = GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
            if (pkRTTI == pkType)
                return true;
        return false;
    }
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};

struct NiMatrix3 { float m_pEntry[3][4]; };  // three four-float rows
struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<class NiProperty> properties[2]; // Shader and alpha properties.
    NiPointer<class NiSkinInstance> skinInstance;
    void* rendererData; // Inferred renderer data pointer.
    uint64_t vertexDesc;
    uint16_t uiUnknown158; // meaning unknown
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<class NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin, sFarFadeEnd, sNearFadeBegin, sNearFadeEnd;
};

class NiParticleSystem;
class NiPSysModifier : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysGravityModifier : public NiPSysModifier
{
public:
    NiAVObject* m_pkGravityObj;
    NiAVObject* GetGravityObject() const { return m_pkGravityObj; }
};

template<class T> class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class T> class NiTPointerList
{
public:
    typedef NiTListItem<T> Node;

    Node* m_pkHead;
    Node* m_pkTail;
    unsigned int m_uiCount;

    const T& GetNext(Node*& pos) const
    {
        const T& element = pos->m_element;
        pos = pos->m_pkNext;
        return element;
    }
};

class NiParticleSystem : public NiParticles
{
public:
    typedef NiTPointerList<NiPointer<NiPSysModifier> > ModifierList;
    ModifierList m_kModifierList;
    NiPSysModifier* GetModifierAt(unsigned int index) const
    {
        if (index < m_kModifierList.m_uiCount)
        {
            unsigned int i = 0;
            for (ModifierList::Node* pos = m_kModifierList.m_pkHead; pos;)
            {
                NiPSysModifier* modifier = m_kModifierList.GetNext(pos);
                if (i++ == index)
                    return modifier;
            }
        }
        return 0;
    }
};

struct BSTObjectArenaScrapAlloc;
template<class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const K&, const V&);
};
template<class T> class BSTScrapSet
{
public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree; // Inferred member name.
    void SetAt(const T& value) { kTree.SetAtImpl(value, value); }
};

namespace
{
// src: PC_PDB_2019 0x1407357e0
void ResetGravityRecursive(NiAVObject* apObject, BSTScrapSet<NiAVObject*>& arSet)
{
    if (!apObject)
        return;
    NiParticleSystem* particles = apObject->IsKindOf(&NiParticleSystem_ms_RTTI) ?
        static_cast<NiParticleSystem*>(apObject) : 0;
    if (particles)
    {
        for (unsigned int i = 0; i < particles->m_kModifierList.m_uiCount; ++i)
        {
            NiPSysModifier* modifier = particles->GetModifierAt(i);
            if (modifier)
            {
                NiPSysGravityModifier* gravity = modifier->IsKindOf(&NiPSysGravityModifier_ms_RTTI) ?
                    static_cast<NiPSysGravityModifier*>(modifier) : 0;
                if (gravity)
                    arSet.SetAt(gravity->GetGravityObject());
            }
        }
    }
    else if (NiNode* node = apObject->IsNode())
    {
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
            ResetGravityRecursive(node->m_kChildren.m_pBase[i], arSet);
    }
}
}
}   // namespace ns_ResetGravityRecursive

// @f4 0x140735b00
namespace ns_lambda_a1a55597_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a1a55597_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_a1a55597_operator_call

// @f4 0x140735b80
namespace ns_lambda_12f2ec80_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_12f2ec80_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_12f2ec80_operator_call

// @f4 0x140735c10
namespace ns_lambda_459409f5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_459409f5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_459409f5_operator_call

// @f4 0x140735c60
namespace ns_lambda_459409f5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_459409f5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_459409f5_helper_func_cdecl

// @f4 0x140735ce0
namespace ns_lambda_b7085680_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_b7085680_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_b7085680_operator_call

// @f4 0x140735d00
namespace ns_lambda_b7085680_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b7085680_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_b7085680_helper_func_cdecl

// @f4 0x140735d70
namespace ns_BSTBTreePolicy_ClearEachImpl_BSTempEffectParticle {
// Stand-in for the linked-list node owned by the container.  src: reasoned name
struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ListNode* next;  // +0x30
};

struct Owner {  // src: reasoned name
    uint64_t unk00;
    uint32_t count;  // +0x08
    uint32_t unk0c;
    void* slot;      // +0x10
    ListNode* head;  // +0x18
};

void BSTBTreePolicy_ClearNode_BSTempEffectParticle(Owner* owner, void** slot, void* data, bool releaseNodes);
void BSTObjectArenaScrapAlloc_Deallocate(Owner* owner, ListNode* node);

// Clears the owner's storage, optionally releasing every node in its list.  src: reasoned name
void ClearOwnerContents(Owner* owner, void* data, bool releaseNodes) {
    BSTBTreePolicy_ClearNode_BSTempEffectParticle(owner, &owner->slot, data, releaseNodes);
    if (releaseNodes) {
        ListNode* node = owner->head;
        while (node) {
            ListNode* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(owner, current);
        }
    }
    owner->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSTempEffectParticle

// @f4 0x140735dd0
namespace ns_BSTBTreePolicy_ClearNode_BSTempEffectParticle {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BSTempEffectParticle(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BSTempEffectParticle(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BSTempEffectParticle(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSTempEffectParticle

// @f4 0x140735eb0
namespace ns_BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86 {
// BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86: in-order walk of a B-tree root: visits each child subtree and key in turn,
// stopping as soon as a visit asks to stop (returns anything but 1), then the last child.

struct TreeVisitor;

struct TreeNode
{
    int BSTBTreePolicy_IterateNode_BSTempEffectParticle(TreeVisitor** a_visitor);

    void* keys[6];
    TreeNode* children[7];
    unsigned int count;
};

int lambda_1b931a86_operator_call(TreeVisitor* a_visitor, void* a_key);

struct KeyTree
{
    void BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86(TreeVisitor* a_visitor);

    unsigned char pad00[0x10];
    TreeNode* root;
};

void KeyTree::BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86(TreeVisitor* a_visitor)
{
    TreeVisitor* visitor = a_visitor;
    TreeNode* node = root;
    if (node) {
        unsigned int count = node->count;
        if (count) {
            TreeNode** child = node->children;
            void** key = node->keys;
            do {
                if (*child && (*child)->BSTBTreePolicy_IterateNode_BSTempEffectParticle(&visitor) != 1) {
                    return;
                }
                if (lambda_1b931a86_operator_call(visitor, *key) != 1) {
                    return;
                }
                ++child;
                ++key;
            } while (--count);
            TreeNode* last = *child;
            if (last) {
                last->BSTBTreePolicy_IterateNode_BSTempEffectParticle(&visitor);
            }
        }
    }
}
}   // namespace ns_BSTScrapSet_NiAVObject_ForEach_lambda_1b931a86

// @f4 0x140735f60
namespace ns_BSTBTreePolicy_InsertEntry_BSTempEffectParticle {
class NiAVObject;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<NiAVObject *, NiAVObject *,
                       BSTScrapSet<NiAVObject *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    NiAVObjectScrapTree;

template <>
class BSTBTreePolicy<NiAVObject *, NiAVObject *,
                     BSTScrapSet<NiAVObject *>::Entry, BSTObjectArenaScrapAlloc,
                     128, false> {
  typedef NiAVObject *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_BSTempEffectParticle(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_BSTempEffectParticle(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the NiAVObject * scrap set.
template <>
bool NiAVObjectScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_BSTempEffectParticle(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    result.AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BSTempEffectParticle(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BSTempEffectParticle(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSTempEffectParticle
