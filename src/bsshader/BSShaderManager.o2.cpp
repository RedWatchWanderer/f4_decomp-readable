// Functions of bsshader/BSShaderManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1427d60b0
namespace ns_BSShaderManager_State_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSShaderManager_State_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1b8);
    if (!(value131 == 0)) {
        const uint32_t atomicValue251 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue251 != 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface_22*>(value131)->Invoke();
        }
    }
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value371 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value371)->value));
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value371);
            reinterpret_cast<DispatchInterface_37*>(value371)->Invoke();
        }
    }
}
}   // namespace ns_BSShaderManager_State_dtor

// @f4 0x1427d6100
namespace ns_BSShaderManager_SetInterior {
extern uint8_t BSShaderManager_St_bInterior;
extern float BSShadowLight_fFadeDistance;
extern float BSShadowLight_fFadeDistanceSquared;

void BSShaderManager_SetInterior(uint8_t value)
{
    BSShaderManager_St_bInterior = value;
    BSShadowLight_fFadeDistance = 200000.0f;
    BSShadowLight_fFadeDistanceSquared = 40000000000.0f;
}
}   // namespace ns_BSShaderManager_SetInterior

// @f4 0x1427d6130
namespace ns_BSShaderManager_SetEmittanceRecurse {
extern "C" void BSVisit_TraverseScenegraphGeometries_SetEmittanceFunctor(void* arg1, void** arg2);

extern "C" void BSShaderManager_SetEmittanceRecurse(void* param_rcx, void* param_rdx)
{
    if (param_rcx != nullptr)
    {
        void* ptr = param_rdx;
        BSVisit_TraverseScenegraphGeometries_SetEmittanceFunctor(param_rcx, &ptr);
    }
}
}   // namespace ns_BSShaderManager_SetEmittanceRecurse

// @f4 0x1427d6160
namespace ns_BSShaderManager_SetExternalEmittanceRecurse {
extern "C" void BSVisit_TraverseScenegraphGeometries_SetExternalEmittanceFunctor(void* arg1, void** arg2);

extern "C" void BSShaderManager_SetExternalEmittanceRecurse(void* param_rcx, void* param_rdx)
{
    if (param_rcx != nullptr)
    {
        void* ptr = param_rdx;
        BSVisit_TraverseScenegraphGeometries_SetExternalEmittanceFunctor(param_rcx, &ptr);
    }
}
}   // namespace ns_BSShaderManager_SetExternalEmittanceRecurse

// @f4 0x1427d6190
namespace ns_BSShaderManager_SetShadowSceneNode {
extern void* BSShaderManager_St[];

// Stores value in slot index of the global table at 0x146721b70.
void BSShaderManager_SetShadowSceneNode(int32_t index, void* value)
{
    BSShaderManager_St[index] = value;
}
}   // namespace ns_BSShaderManager_SetShadowSceneNode

// @f4 0x1427d61b0
namespace ns_BSShaderManager_SetFogProperty {
extern void* BSShaderManager_St[];
void ShadowSceneNode_SetFogProperty(void* entry);

// Calls ShadowSceneNode_SetFogProperty on slot index of the table at 0x146721b70.
void BSShaderManager_SetFogProperty(int32_t index)
{
    ShadowSceneNode_SetFogProperty(BSShaderManager_St[index]);
}
}   // namespace ns_BSShaderManager_SetFogProperty

// @f4 0x1427d61d0
namespace ns_BSShaderManager_GetFogProperty {
extern void* BSShaderManager_St[];

// The pointer at +0x230 of entry index of the table at 0x146721b70.
void* BSShaderManager_GetFogProperty(int32_t index)
{
    return *reinterpret_cast<void**>(static_cast<char*>(BSShaderManager_St[index]) + 0x230);
}
}   // namespace ns_BSShaderManager_GetFogProperty

// @f4 0x1427d6390
namespace ns_BSShaderManager_ReloadTexture {
int32_t BSTextureDB_Reload(const char* text);

// True for an empty or missing text, or one BSTextureDB_Reload does not classify as 3.
bool BSShaderManager_ReloadTexture(const char* text)
{
    if (text && *text) {
        return BSTextureDB_Reload(text) != 3;
    }
    return true;
}
}   // namespace ns_BSShaderManager_ReloadTexture

// @f4 0x1427d63c0
namespace ns_BSShaderManager_SetRenderMode {
extern uint32_t BSShaderManager_usRenderMode;
extern void* BSShaderAccumulator_pRegisterObjectFunc[];
extern void* BSShaderAccumulator_pFinishAccumulatingFunc[];
extern void* BSShaderAccumulator_RegisterObjectCurrent;
extern void* BSShaderAccumulator_FinishAccumulatingCurrent;

// Selects entry index of both tables (entry 0 when it is empty) as the current pair.
void BSShaderManager_SetRenderMode(uint32_t index)
{
    BSShaderManager_usRenderMode = index;
    void* first = BSShaderAccumulator_pRegisterObjectFunc[index];
    if (!first) {
        first = BSShaderAccumulator_pRegisterObjectFunc[0];
    }
    BSShaderAccumulator_RegisterObjectCurrent = first;
    void* second = BSShaderAccumulator_pFinishAccumulatingFunc[index];
    if (!second) {
        second = BSShaderAccumulator_pFinishAccumulatingFunc[0];
    }
    BSShaderAccumulator_FinishAccumulatingCurrent = second;
}
}   // namespace ns_BSShaderManager_SetRenderMode

// @f4 0x1427d6420
namespace ns_BSShaderManager_SetFlatAmbientColor {
class NiColor {
public:
    float r, g, b;
};
class NiColorA {
public:
    float r, g, b, a;
};
class NiPoint4 {
public:
    float x, y, z, w;

    // Q14: Matrix rows use component-wise assignment.
    NiPoint4& operator=(const NiPoint4& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};
class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
class BSShaderManager {
public:
    static void SetFlatAmbientColor(const NiColor& arColor);
};

extern NiColor BSShaderManager_DirectionalAmbientColorsA[3][2];
extern const NiMatrix3 NiMatrix3_ZERO;
extern NiTransform BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern const NiColorA NiColorA_BLACK;
extern __declspec(align(16)) NiColorA BSShaderManager_St_AmbientSpecular_r;
extern bool BSShaderManager_St_bAmbientSpecularEnabled;

// src: PC_PDB_2019 0x1427d6420
void BSShaderManager::SetFlatAmbientColor(const NiColor& arColor) {
    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned side = 0; side < 2; ++side)
            BSShaderManager_DirectionalAmbientColorsA[axis][side] = arColor;
    }
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.rotate = NiMatrix3_ZERO;
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translate.x = arColor.r;
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translate.y = arColor.g;
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translate.z = arColor.b;
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.scale = 1.0f;
    BSShaderManager_St_AmbientSpecular_r = NiColorA_BLACK;
    BSShaderManager_St_bAmbientSpecularEnabled = false;
}
}   // namespace ns_BSShaderManager_SetFlatAmbientColor

// @f4 0x1427d64e0
namespace ns_BSShaderManager_SetDirectionalAmbientColors {
struct AxisPoint {
    float x, y, z;
    AxisPoint() {}
    AxisPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    AxisPoint operator+(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    AxisPoint operator-(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }
    AxisPoint operator*(float scale) const {
        return AxisPoint(x * scale, y * scale, z * scale);
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransformRow {
    AxisPoint direction;
    float w;
};

struct AxisTransform {
    AxisTransformRow basis[3];
    AxisPoint translation;
    float scale;
};

extern AxisPoint NiColor_BLACK;
extern AxisLine BSShaderManager_DirectionalAmbientColorsA[3];
extern AxisTransform BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;

extern AxisPoint BSShaderManager_St_AmbientSpecular_r;
extern float BSShaderManager_St_AmbientSpecular_a;
extern bool BSShaderManager_St_bAmbientSpecularEnabled;

void BSShaderManager_SetDirectionalAmbientColors(const AxisLine* lines, const AxisPoint& weights, float scale)
{
    AxisPoint center = NiColor_BLACK;
    for (int i = 0; i < 3; ++i) {
        const AxisPoint& start = lines[i].ends[0];
        const AxisPoint& end = lines[i].ends[1];
        BSShaderManager_DirectionalAmbientColorsA[i].ends[0] = start;
        BSShaderManager_DirectionalAmbientColorsA[i].ends[1] = end;
        const AxisPoint sum = start + end;
        center.x += sum.x;
        center.y += sum.y;
        center.z += sum.z;
        BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.basis[i].direction = (end - start) * 0.5f;
    }
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translation = center * (1.0f / 6.0f);
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.scale = 1.0f;
    BSShaderManager_St_bAmbientSpecularEnabled = weights.x + weights.y + weights.z > 0.0f;
    BSShaderManager_St_AmbientSpecular_r.x = weights.x;
    BSShaderManager_St_AmbientSpecular_r.y = weights.y;
    BSShaderManager_St_AmbientSpecular_r.z = weights.z;
    BSShaderManager_St_AmbientSpecular_a = scale > 1.0f ? scale : 1.0f;
}
}   // namespace ns_BSShaderManager_SetDirectionalAmbientColors

// @f4 0x1427d67b0
namespace ns_BSShaderManager_GetDirectionalAmbientColors {
struct AxisPoint {
    float x, y, z;

    float &operator[](unsigned axis) {
        return (&x)[axis];
    }
};

struct __declspec(align(16)) AxisVector {
    union {
        float v[4];
        __m128 reg;
    };
    AxisVector &operator+=(AxisVector rhs) {
        reg = _mm_add_ps(reg, rhs.reg);
        return *this;
    }
    AxisVector operator+(AxisVector rhs) const {
        AxisVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransform {
    float basis[3][4];
    AxisPoint translation;
    float scale;
};

extern AxisLine BSShaderManager_DirectionalAmbientColorsA[3];
extern AxisTransform BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern AxisPoint NiPoint3_ZERO_2;

void BSShaderManager_GetDirectionalAmbientColors(AxisLine *lines, bool cached) {
    if (cached) {
        for (unsigned i = 0; i < 3; ++i)
            for (int j = 0; j < 2; ++j) {
                lines[i].ends[j] = BSShaderManager_DirectionalAmbientColorsA[i].ends[j];
            }
        return;
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned end = 0; end < 2; ++end) {
            AxisPoint unit = NiPoint3_ZERO_2;
            unit[axis] = end ? 1.0f : -1.0f;
            const AxisTransform &t = BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
            AxisVector offset;
            offset.v[0] = t.translation.x;
            offset.v[1] = t.translation.y;
            offset.v[2] = t.translation.z;
            __declspec(align(16)) float rotated[4];
            rotated[0] = t.basis[1][0] * unit.y + t.basis[0][0] * unit.x + t.basis[2][0] * unit.z;
            rotated[1] = t.basis[1][1] * unit.y + t.basis[0][1] * unit.x + t.basis[2][1] * unit.z;
            rotated[2] = t.basis[1][2] * unit.y + t.basis[0][2] * unit.x + t.basis[2][2] * unit.z;
            AxisVector step;
            step.reg = _mm_mul_ps(_mm_load_ps(rotated), _mm_set1_ps(t.scale));
            AxisVector result = offset + step;
            __m128 point = result.reg;
            lines[axis].ends[end].x = point.m128_f32[0];
            lines[axis].ends[end].y = point.m128_f32[1];
            lines[axis].ends[end].z = point.m128_f32[2];
        }
    }
}
}   // namespace ns_BSShaderManager_GetDirectionalAmbientColors

// @f4 0x1427d69c0
namespace ns_BSShaderManager_SetLocalDirectionalAmbientColors {
struct AxisPoint {
    float x, y, z;
    AxisPoint() {}
    AxisPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    AxisPoint operator+(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    AxisPoint operator-(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }
    AxisPoint operator*(float scale) const {
        return AxisPoint(x * scale, y * scale, z * scale);
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransformRow {
    AxisPoint direction;
    float w;
};

struct AxisTransform {
    AxisTransformRow basis[3];
    AxisPoint translation;
    float scale;
};

extern AxisPoint NiColor_BLACK;
extern AxisLine BSShaderManager_LocalDirectionalAmbientColorsA[3];
extern AxisTransform BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;

void BSShaderManager_SetLocalDirectionalAmbientColors(const AxisLine* lines)
{
    AxisPoint center = NiColor_BLACK;
    for (int i = 0; i < 3; ++i) {
        const AxisPoint& start = lines[i].ends[0];
        const AxisPoint& end = lines[i].ends[1];
        BSShaderManager_LocalDirectionalAmbientColorsA[i].ends[0] = start;
        BSShaderManager_LocalDirectionalAmbientColorsA[i].ends[1] = end;
        const AxisPoint sum = start + end;
        center.x += sum.x;
        center.y += sum.y;
        center.z += sum.z;
        BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.basis[i].direction = (end - start) * 0.5f;
    }
    BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translation = center * (1.0f / 6.0f);
    BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.scale = 1.0f;
}
}   // namespace ns_BSShaderManager_SetLocalDirectionalAmbientColors

// @f4 0x1427d6c20
namespace ns_BSShaderManager_GetLocalDirectionalAmbientColors {
struct AxisPoint {
    union {
        struct {
            float x, y, z;
        };
        float coordinates[3];
    };

    float& operator[](unsigned axis) {
        return coordinates[axis];
    }
};

struct __declspec(align(16)) AxisVector {
    // Only the three spatial lanes are stored in an endpoint.
    union {
        float coordinates[3];
        __m128 packed;
    };

    AxisVector operator*(float scale) const {
        AxisVector result;
        result.packed = _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
        return result;
    }

    AxisVector& operator+=(AxisVector rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    AxisVector operator+(AxisVector rhs) const {
        AxisVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransform {
    float basis[3][4];
    AxisPoint translation;
    float scale;
};

extern AxisLine BSShaderManager_LocalDirectionalAmbientColorsA[3];
extern AxisTransform BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern AxisPoint NiPoint3_ZERO_2;

void BSShaderManager_GetLocalDirectionalAmbientColors(AxisLine* lines, bool cached) {
    if (cached) {
        for (unsigned axis = 0; axis < 3; ++axis) {
            for (int end = 0; end < 2; ++end) {
                lines[axis].ends[end] = BSShaderManager_LocalDirectionalAmbientColorsA[axis].ends[end];
            }
        }
        return;
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned end = 0; end < 2; ++end) {
            AxisPoint unit = NiPoint3_ZERO_2;
            unit[axis] = end ? 1.0f : -1.0f;
            const AxisTransform& transform = BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
            AxisVector offset;
            offset.coordinates[0] = transform.translation.x;
            offset.coordinates[1] = transform.translation.y;
            offset.coordinates[2] = transform.translation.z;
            AxisVector rotated;
            rotated.coordinates[0] = transform.basis[1][0] * unit.y + transform.basis[0][0] * unit.x +
                                     transform.basis[2][0] * unit.z;
            rotated.coordinates[1] = transform.basis[1][1] * unit.y + transform.basis[0][1] * unit.x +
                                     transform.basis[2][1] * unit.z;
            rotated.coordinates[2] = transform.basis[1][2] * unit.y + transform.basis[0][2] * unit.x +
                                     transform.basis[2][2] * unit.z;
            const AxisVector result = offset + rotated * transform.scale;
            lines[axis].ends[end].x = result.coordinates[0];
            lines[axis].ends[end].y = result.coordinates[1];
            lines[axis].ends[end].z = result.coordinates[2];
        }
    }
}
}   // namespace ns_BSShaderManager_GetLocalDirectionalAmbientColors

// @f4 0x1427d6e30
namespace ns_BSShaderManager_UpdateSLIMode {
// Does nothing (an empty override or callback).
void BSShaderManager_UpdateSLIMode()
{
}
}   // namespace ns_BSShaderManager_UpdateSLIMode

// @f4 0x1427d6e40
namespace ns_BSShaderManager_ReloadShaders_bool {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t BSShaderManager_pspShader[];
extern uint64_t ImageSpaceManager_pInstance;
extern void BSSystemFileStreamer_UncacheAll(uint8_t);
extern void ImageSpaceManager_ReloadShaders(uint64_t);
extern void BSDismemberCompute_ReloadShaders(void);
extern void BSDFDecals_Compute_ReloadShaders(void);
extern void BSSkinnedDecalCompute_ReloadShaders(void);
extern void BSMeshCombinerComputeShader_ReloadShaders(void);

void BSShaderManager_ReloadShaders_bool(uint8_t argument1)
{
  int64_t *value1;
  int64_t *value2;
  int64_t value3;

  BSSystemFileStreamer_UncacheAll((uint8_t)(1));
  value2 = (int64_t *)BSShaderManager_pspShader;
  value3 = 0xd;
  do {
    value1 = (int64_t *)*value2;
    if (value1 != (int64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument1));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  ImageSpaceManager_ReloadShaders((uint64_t)(ImageSpaceManager_pInstance));
  BSDFDecals_Compute_ReloadShaders();
  BSDismemberCompute_ReloadShaders();
  BSSkinnedDecalCompute_ReloadShaders();
  BSMeshCombinerComputeShader_ReloadShaders();
  return;
}
}   // namespace ns_BSShaderManager_ReloadShaders_bool

// @f4 0x1427d6ec0
namespace ns_BSShaderManager_ReloadShaders_char {
// Does nothing (an empty override or callback).
void BSShaderManager_ReloadShaders_char()
{
}
}   // namespace ns_BSShaderManager_ReloadShaders_char

// @f4 0x1427d6ed0
namespace ns_BSShaderManager_RegisterShaderLoader {
// Does nothing (an empty override or callback).
void BSShaderManager_RegisterShaderLoader()
{
}
}   // namespace ns_BSShaderManager_RegisterShaderLoader

// @f4 0x1427d6ee0
namespace ns_BSShaderManager_UnregisterShaderLoader {
// Does nothing (an empty override or callback).
void BSShaderManager_UnregisterShaderLoader()
{
}
}   // namespace ns_BSShaderManager_UnregisterShaderLoader

// @f4 0x1427d6ef0
namespace ns_BSShaderManager_SetLoadedRange {
// BSShaderManager::SetLoadedRange  // src: PDB 1.10.155
// Stores the loaded rectangle's centre and half-extents into the global range.

extern float BSShaderManager_St_LoadedRange_r; // r
extern float BSShaderManager_St_LoadedRange_g; // g
extern float BSShaderManager_St_LoadedRange_b; // b
extern float BSShaderManager_St_LoadedRange_a; // a

struct tagRECT {
    int left;
    int top;
    int right;
    int bottom;
};

void BSShaderManager_SetLoadedRange(tagRECT* apLoadedRect)
{
    int halfWidth = (apLoadedRect->right - apLoadedRect->left) / 2;
    int halfHeight = (apLoadedRect->top - apLoadedRect->bottom) / 2;

    BSShaderManager_St_LoadedRange_r = (float)apLoadedRect->left + (float)halfWidth;
    BSShaderManager_St_LoadedRange_g = (float)apLoadedRect->bottom + (float)halfHeight;
    BSShaderManager_St_LoadedRange_b = (float)halfWidth;
    BSShaderManager_St_LoadedRange_a = (float)halfHeight;
}
}   // namespace ns_BSShaderManager_SetLoadedRange

// @f4 0x1427d6f60
namespace ns_BSShaderManager_ClearAllRenderPasses {
struct Node
{
    uint32_t        BSPortalGraph_GetAlwaysRenderArrayCount();               // child count
    Node* BSPortalGraph_GetAlwaysRenderAt(uint32_t index); // child
};

struct Root
{
    uint8_t         unk000[0x238];
    Node* children; // 0x238
};

extern Root* BSShaderManager_St;

inline Node* Children()
{
    return BSShaderManager_St->children;
}

void BSShaderUtil_ClearRenderPasses(void* object);

// Processes the root and then each of its children.
void BSShaderManager_ClearAllRenderPasses()
{
    BSShaderUtil_ClearRenderPasses(BSShaderManager_St);
    if (Children())
    {
        for (uint32_t i = 0; i < Children()->BSPortalGraph_GetAlwaysRenderArrayCount(); ++i)
        {
            BSShaderUtil_ClearRenderPasses(Children()->BSPortalGraph_GetAlwaysRenderAt(i));
        }
    }
}
}   // namespace ns_BSShaderManager_ClearAllRenderPasses

// @f4 0x1427d6ff0
namespace ns_BSShaderManager_GetCurrentAccumulator {
extern void* BSShaderManager_pCurrentShaderAccumulator;

void* BSShaderManager_GetCurrentAccumulator()
{
    return BSShaderManager_pCurrentShaderAccumulator;
}
}   // namespace ns_BSShaderManager_GetCurrentAccumulator
