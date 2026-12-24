// Functions of shared/misc/LocalMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>

// @f4 0x1401dc720
namespace ns_lambda_3763db3e_ctor_LocalMap {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_LocalMap(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_LocalMap

// @f4 0x1401dc740
namespace ns_lambda_3763db3e_operator_call_LocalMap {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_LocalMap(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_LocalMap(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_LocalMap

// @f4 0x1401dc780
namespace ns_lambda_3917b636_ctor_LocalMap {
struct FormHandle {
    uint32_t id;

    FormHandle* lambda_3917b636_ctor_LocalMap(const FormHandle& source);
};

FormHandle* FormHandle::lambda_3917b636_ctor_LocalMap(const FormHandle& source)
{
    id = source.id;
    return this;
}
}   // namespace ns_lambda_3917b636_ctor_LocalMap

// @f4 0x1401dc790
namespace ns_lambda_3917b636_operator_call_LocalMap {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_LocalMap(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_LocalMap

// @f4 0x1401dc7e0
namespace ns_lambda_4b841932_operator_call_LocalMap {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_LocalMap(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_LocalMap

// @f4 0x1401dcb10
namespace ns_LocalMapCamera_Reset {
// LocalMapCamera_Reset: calls virtual function 9 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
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
    virtual void Unk09();  // 48
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void LocalMapCamera_Reset();
};

void Object::LocalMapCamera_Reset()
{
    inner->Unk09();
}
}   // namespace ns_LocalMapCamera_Reset

// @f4 0x1401dcb30
namespace ns_LocalMapCamera_SetInitialPosition {
// Height offset added to the stored z coordinate.
extern float fMapLocalHeight_G_uValue_str;

struct Point3
{
    float x;
    float y;
    float z;
};

struct WorldPoint
{
    char pad00[0x28];
    float x;
    float y;
    float z;
};

struct PointHolder
{
    char pad00[0x50];
    WorldPoint* point;
};

// Copies a position onto the holder's point, lifting z by the stored offset.
void LocalMapCamera_SetInitialPosition(PointHolder* holder, const Point3* source)
{
    WorldPoint* point = holder->point;
    __m128 x = _mm_load_ss(&source->x);
    float z = fMapLocalHeight_G_uValue_str + source->z;
    float y = source->y;
    _mm_store_ss(&point->x, x);
    point->z = z;
    point->y = y;
}
}   // namespace ns_LocalMapCamera_SetInitialPosition

// @f4 0x1401dcb60
namespace ns_LocalMapCamera_FocusOnPosition {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct Offset010
{
    uint8_t unknown000[0x28];
    Vector3 position;
    Vector3 delta;
};

struct Object
{
    uint8_t unknown000[0x50];
    Offset010* offset010;
};

void LocalMapCamera_FocusOnPosition(Object* object, const Vector3* source)
{
    Offset010* offset010 = object->offset010;
    float dz = source->z - offset010->position.z;
    float dx = source->x - offset010->position.x;
    float dy = source->y - offset010->position.y;
    offset010->delta.z = dz;
    offset010->delta.x = dx;
    offset010->delta.y = dy;
}
}   // namespace ns_LocalMapCamera_FocusOnPosition

// @f4 0x1401dcba0
namespace ns_LocalMapCamera_SetZRotation {
extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;

class NiCamera;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;
class TESCameraState;
class NiUpdateData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;

    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject
{
};

template <class T>
class BSTPointDefaultOps;

template <class T, class Ops>
class BSTPoint2
{
public:
    T x;
    T y;
};

template <class T, class Ops>
class BSTPoint3
{
public:
    T x;
    T y;
    T z;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TESCamera
{
public:
    virtual ~TESCamera();

    BSTPoint2<float, BSTPointDefaultOps<float> > RotationInput;
    BSTPoint3<float, BSTPointDefaultOps<float> > TranslationInput;
    float fZoomInput;
    NiPointer<NiNode> spCameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    bool bEnabled;
};

class LocalMapCamera : public TESCamera
{
public:
    void SetZRotation(float afRot);

    class DefaultState;
    NiPoint3 MaxExtent;
    NiPoint3 MinExtent;
    BSTSmartPointer<DefaultState, BSTSmartPointerIntrusiveRefCount> spDefaultState;
    NiPointer<NiCamera> spCamera;
    float fZRotation;
};

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

static inline void MakeZRotationMatrix(NiMatrix3& arOut, float afAngle)
{
    float fSin;
    float fCos;
    DirectX::XMScalarSinCos(&fSin, &fCos, -afAngle);
    __m128 vSin = _mm_set_ss(fSin);
    __m128 vCos = _mm_set_ss(fCos);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    _mm_store_ps(arOut.m_pEntry[0].m_pt, vCos);
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    _mm_store_ps(arOut.m_pEntry[1].m_pt, vCos);
    _mm_store_ps(arOut.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
}

// src: PC_PDB_2019 0x1401dcba0
void LocalMapCamera::SetZRotation(float afRot)
{
    fZRotation = afRot;

    // Q14: camRotation and updateData share stack slot [rbp-0x50] in the original binary.
    union
    {
        NiMatrix3 camRotation;
        NiUpdateData updateData;
    };

    __m128 zero = _mm_setzero_ps();
    _mm_store_ps(camRotation.m_pEntry[0].m_pt, zero);
    _mm_store_ps(camRotation.m_pEntry[1].m_pt, zero);
    _mm_store_ps(camRotation.m_pEntry[2].m_pt, zero);
    camRotation.m_pEntry[0].v.x = 0.0f;
    camRotation.m_pEntry[1].v.x = 0.0f;
    camRotation.m_pEntry[2].v.x = 1.0f;
    camRotation.m_pEntry[0].v.y = 0.0f;
    camRotation.m_pEntry[1].v.y = 1.0f;
    camRotation.m_pEntry[2].v.y = 0.0f;
    camRotation.m_pEntry[0].v.z = -1.0f;
    camRotation.m_pEntry[1].v.z = 0.0f;
    camRotation.m_pEntry[2].v.z = 0.0f;

    NiMatrix3 zRot;
    MakeZRotationMatrix(zRot, afRot);
    __m128 rot0 = _mm_load_ps(zRot.m_pEntry[0].m_pt);
    __m128 rot1 = _mm_load_ps(zRot.m_pEntry[1].m_pt);
    __m128 rot2 = _mm_load_ps(zRot.m_pEntry[2].m_pt);

    // Q14: match the inlined NiMatrix3::operator* SIMD schedule and NiMatrix3::operator= lane stores.
    __m128 col0 = _mm_load_ps(camRotation.m_pEntry[0].m_pt);
    __m128 col1 = _mm_load_ps(camRotation.m_pEntry[1].m_pt);
    NiPoint4 col0X;
    _mm_store_ps(col0X.m_pt, _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0x00), rot0));
    __m128 out0 = _mm_add_ps(
        _mm_add_ps(_mm_load_ps(col0X.m_pt), _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col0, col0, 0xaa), rot2));
    __m128 out1 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(col1, col1, 0x00), rot0), _mm_mul_ps(_mm_shuffle_ps(col1, col1, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col1, col1, 0xaa), rot2));
    __m128 col2 = _mm_load_ps(camRotation.m_pEntry[2].m_pt);
    __m128 out2 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(col2, col2, 0x00), rot0), _mm_mul_ps(_mm_shuffle_ps(col2, col2, 0x55), rot1)),
        _mm_mul_ps(_mm_shuffle_ps(col2, col2, 0xaa), rot2));

    NiMatrix3& localRotate = spCameraRoot.m_pObject->m_kLocal.m_Rotate;
    _mm_store_ss(&localRotate.m_pEntry[0].v.x, out0);
    _mm_store_ss(&localRotate.m_pEntry[1].v.x, out1);
    _mm_store_ss(&localRotate.m_pEntry[0].v.y, _mm_shuffle_ps(out0, out0, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[0].v.z, _mm_shuffle_ps(out0, out0, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[0].v.w, _mm_shuffle_ps(out0, out0, 0xff));
    _mm_store_ss(&localRotate.m_pEntry[1].v.y, _mm_shuffle_ps(out1, out1, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[1].v.z, _mm_shuffle_ps(out1, out1, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[1].v.w, _mm_shuffle_ps(out1, out1, 0xff));
    _mm_store_ss(&localRotate.m_pEntry[2].v.x, out2);
    _mm_store_ss(&localRotate.m_pEntry[2].v.y, _mm_shuffle_ps(out2, out2, 0x55));
    _mm_store_ss(&localRotate.m_pEntry[2].v.z, _mm_shuffle_ps(out2, out2, 0xaa));
    _mm_store_ss(&localRotate.m_pEntry[2].v.w, _mm_shuffle_ps(out2, out2, 0xff));

    updateData.fTime = 0.0f;
    updateData.pCamera = 0;
    updateData.Flags = 0;
    updateData.RenderObjects = 0;
    updateData.FadeNodeDepth = 0;
    spCameraRoot.m_pObject->Update(updateData);
}
}   // namespace ns_LocalMapCamera_SetZRotation

// @f4 0x1401dcd60
namespace ns_LocalMapCamera_SetExtents {
extern float fMapLocalHeight_G_uValue_str;

uint32_t LocalMapCamera_SetExtents(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg3 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = value11;
    const float value13 = fMapLocalHeight_G_uValue_str;
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x40);
    *reinterpret_cast<float*>(arg1 + 0x40) = (value13 + value14);
    return value11;
}
}   // namespace ns_LocalMapCamera_SetExtents

// @f4 0x1401dcda0
namespace ns_LocalMapCamera_SetMinFrustum {
struct Object;
struct Type1_50;

struct Object
{
	char pad00[0x50];
	Type1_50* p50;
};

struct Type1_50
{
	char pad00[0x44];
	float f44;
	float f48;
};

void LocalMapCamera_SetMinFrustum(Object* apThis, float afArg1, float afArg2)
{
	Type1_50* v0 = apThis->p50;
	apThis->p50->f44 = afArg1 * 0.5f;
	v0->f48 = afArg2 * 0.5f;
}
}   // namespace ns_LocalMapCamera_SetMinFrustum

// @f4 0x1401dcdd0
namespace ns_LocalMapCamera_SetZoom {
// LocalMapCamera_SetZoom: sets the float at +0x40 of the object held at +0x50.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    float    value;  // 40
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
    Inner* inner;  // 50

    void LocalMapCamera_SetZoom(float a_value);
};

void Object::LocalMapCamera_SetZoom(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_LocalMapCamera_SetZoom
