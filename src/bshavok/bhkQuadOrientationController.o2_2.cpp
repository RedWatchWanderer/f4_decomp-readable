// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x141e168c0
namespace ns_bhkQuadOrientationController_SetSizeImpl {
class bhkQuadOrientationController;

// src: RTTI (slot 1 of bhkQuadOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkQuadOrientationController_SetSizeImpl(bhkQuadOrientationController* object)
{
}
}   // namespace ns_bhkQuadOrientationController_SetSizeImpl

// @f4 0x141e168d0
namespace ns_bhkQuadOrientationController_UpdateSupportQueryLocationsImpl {
// A 4x4 float matrix.  src: reasoned name
struct Matrix {
    float m[16];  // 0x00
};

// Four floats in one 16-byte record.  src: reasoned name
struct Vec4 {
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
    float w;  // 0x0c
};

// The block of vectors being updated: four results, then four offsets.
// src: reasoned name
struct UpdateTarget {
    unsigned char unknown00[0x10];  // 0x00
    Vec4 results[4];                // 0x10
    Vec4 offsets[4];                // 0x50
};

// The object the transform is taken from.  src: reasoned name
struct GameObject {
    void** vtbl;                 // 0x000
    unsigned char unknown08[0x41c];
    float field424;              // 0x424
};

extern "C" void* bhkCharacterController_GetShape(GameObject* obj);
extern "C" void hkVector4f_setTransformedPos_hkTransformf_hkVector4f(float* out, float* matrix, float* vector);

typedef void (*TransformFn)(GameObject*, Matrix*);

// Transforms the four offset vectors by the object's current transform and shifts
// their third component by the object's scale.  src: reasoned name
void UpdateVectors(UpdateTarget* target, GameObject* obj)
{
    if (!bhkCharacterController_GetShape(obj))
        return;
    Matrix matrix;
    ((TransformFn)obj->vtbl[0x1b8 / sizeof(void*)])(obj, &matrix);
    for (int i = 0; i < 4; ++i) {
        __m128 v = _mm_set_ps(0.0f, obj->field424, 0.0f, 0.0f);
        v = _mm_add_ps(v, *(const __m128*)&target->offsets[i]);
        hkVector4f_setTransformedPos_hkTransformf_hkVector4f((float*)&target->results[i], (float*)&matrix, (float*)&v);
        target->results[i].z += obj->field424;
    }
}
}   // namespace ns_bhkQuadOrientationController_UpdateSupportQueryLocationsImpl

// @f4 0x141e16a50
namespace ns_bhkQuadOrientationController_AdjustCastBasedOnSupportImpl {
class bhkCharacterController {
public:
    void GetTransform(hkTransformf& transform) const { m_virtuals->GetTransformImpl(this, transform); }
    float GetStepHeight() const { return fStepHeight; }

private:
    struct Virtuals {
        void (*priorMethods[55])();
        void (*GetTransformImpl)(const bhkCharacterController*, hkTransformf&);
    };

    const Virtuals* m_virtuals;
    unsigned char controllerState[0x424 - sizeof(const Virtuals*)];
    float fStepHeight;
};

class bhkICharOrientationController {
public:
    virtual ~bhkICharOrientationController();

protected:
    virtual int AdjustCastBasedOnSupportImpl(bhkCharacterController& controller, const hkVector4f& position,
                                            hkVector4f& castPosition) = 0;
};

class bhkQuadOrientationController : public bhkICharOrientationController {
private:
    int AdjustCastBasedOnSupportImpl(bhkCharacterController& controller, const hkVector4f& position,
                                    hkVector4f& castPosition) override;
    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f SupportQueryPosA_WS[NUM_SUPPORT_POINTS];
    hkVector4f SupportQueryPosA_BS[NUM_SUPPORT_POINTS];
    hkVector4f SupportHeight[NUM_SUPPORT_POINTS];
    unsigned int SupportHeightCount[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e16a50
int bhkQuadOrientationController::AdjustCastBasedOnSupportImpl(bhkCharacterController& controller,
                                                               const hkVector4f& position, hkVector4f& castPosition)
{
    hkTransformf transform;
    controller.GetTransform(transform);
    SupportQueryPosA_WS[0].setTransformedPos(transform, SupportQueryPosA_BS[0]);
    SupportQueryPosA_WS[0](2) += controller.GetStepHeight();
    SupportQueryPosA_WS[1].setTransformedPos(transform, SupportQueryPosA_BS[1]);
    SupportQueryPosA_WS[1](2) += controller.GetStepHeight();

    const hkSimdFloat32 firstDistance = position.distanceToSquared(SupportQueryPosA_WS[0]);
    const hkSimdFloat32 secondDistance = position.distanceToSquared(SupportQueryPosA_WS[1]);
    const bool useSecondPoint = firstDistance.isGreaterEqual(secondDistance) != 0;
    const int index = useSecondPoint;
    castPosition = SupportQueryPosA_WS[index];
    return index;
}
}   // namespace ns_bhkQuadOrientationController_AdjustCastBasedOnSupportImpl

// @f4 0x141e16b60
namespace ns_bhkQuadOrientationController_AdjustMovingBumpedObjectImpl {
class bhkQuadOrientationController;

// src: RTTI (slot 5 of bhkQuadOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkQuadOrientationController_AdjustMovingBumpedObjectImpl(bhkQuadOrientationController* object)
{
}
}   // namespace ns_bhkQuadOrientationController_AdjustMovingBumpedObjectImpl

// @f4 0x141e16e70
namespace ns_bhkQuadOrientationController_IsContactPointTooHighImpl {
struct ObjectElement
{
    float unknown000;
    uint8_t unknown004[0xc];
};

struct Object
{
    uint8_t unknown000[0x18];
    ObjectElement unknown018[1];
};

struct Other
{
    uint8_t unknown000[0x424];
    float unknown424;
};

bool bhkQuadOrientationController_IsContactPointTooHighImpl(Object* object, Other* other, float limit, float value, int32_t index, bool* flag)
{
    float adjusted = value - object->unknown018[index].unknown000 + other->unknown424;
    bool result = false;
    if (adjusted > 0.0f)
    {
        if (adjusted > limit)
            result = true;
        else
            *flag = true;
    }
    return result;
}
}   // namespace ns_bhkQuadOrientationController_IsContactPointTooHighImpl

// @f4 0x141e16ff0
namespace ns_bhkQuadOrientationController_ResetSupportImpl {
class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();

private:
    virtual void ResetSupportImpl() = 0;
};

class bhkQuadOrientationController : public bhkICharOrientationController
{
private:
    void ResetSupportImpl() override;

    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f m_supportSearchPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_localSupportPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_supportPointSums[NUM_SUPPORT_POINTS];
    unsigned int m_supportPointCounts[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e16ff0
void bhkQuadOrientationController::ResetSupportImpl()
{
    for (int i = 0; i < NUM_SUPPORT_POINTS; ++i)
    {
        m_supportPointSums[i].setAll(FLT_MIN);
        m_supportPointCounts[i] = 0;
    }
}
}   // namespace ns_bhkQuadOrientationController_ResetSupportImpl
