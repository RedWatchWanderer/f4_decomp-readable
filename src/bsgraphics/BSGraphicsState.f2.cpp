// Functions of bsgraphics/BSGraphicsState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include <cmath>
#include "shared/NiFrustum.h"

// @f4 0x141d216f0  bsgraphics/BSGraphicsState.cpp:306

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    union {
        __m128 r[4];
        float m[4][4];
    };
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixMultiply(const XMMATRIX &M1, const XMMATRIX &M2);
}

namespace BSGraphics {
class State {
public:
    void CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat,
                                 DirectX::XMMATRIX &aViewProjMat, const NiPoint3 &kWorldDir,
                                 const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                                 const NiFrustum &kFrustum) const;
};

// src: PC_PDB_2019 0x141d216f0
void State::CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat,
                                    DirectX::XMMATRIX &aViewProjMat, const NiPoint3 &kWorldDir,
                                    const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                                    const NiFrustum &kFrustum) const {
    aViewMat.m[0][0] = kWorldRight.x;
    aViewMat.m[0][1] = kWorldUp.x;
    aViewMat.m[0][2] = kWorldDir.x;
    aViewMat.m[0][3] = 0.0f;
    aViewMat.m[1][0] = kWorldRight.y;
    aViewMat.m[1][1] = kWorldUp.y;
    aViewMat.m[1][2] = kWorldDir.y;
    aViewMat.m[1][3] = 0.0f;
    aViewMat.m[2][0] = kWorldRight.z;
    aViewMat.m[2][1] = kWorldUp.z;
    aViewMat.m[2][2] = kWorldDir.z;
    aViewMat.m[2][3] = 0.0f;
    aViewMat.m[3][0] = 0.0f;
    aViewMat.m[3][1] = 0.0f;
    aViewMat.m[3][2] = 0.0f;
    aViewMat.m[3][3] = 1.0f;

    float fRmL = kFrustum.m_fRight - kFrustum.m_fLeft;
    float fRpL = kFrustum.m_fRight + kFrustum.m_fLeft;
    float fTmB = kFrustum.m_fTop - kFrustum.m_fBottom;
    float fTpB = kFrustum.m_fTop + kFrustum.m_fBottom;
    float fInvFmN = 1.0f / (kFrustum.m_fFar - kFrustum.m_fNear);

    if (kFrustum.m_bOrtho) {
        aProjMat.m[0][0] = 2.0f / fRmL;
        aProjMat.m[1][0] = 0.0f;
        aProjMat.m[2][0] = 0.0f;
        aProjMat.m[3][0] = -fRpL / fRmL;
        aProjMat.m[0][1] = 0.0f;
        aProjMat.m[1][1] = 2.0f / fTmB;
        aProjMat.m[2][1] = 0.0f;
        aProjMat.m[3][1] = -fTpB / fTmB;
        aProjMat.m[0][2] = 0.0f;
        aProjMat.m[1][2] = 0.0f;
        aProjMat.m[2][2] = fInvFmN;
        aProjMat.m[3][2] = -(kFrustum.m_fNear * fInvFmN);
        aProjMat.m[0][3] = 0.0f;
        aProjMat.m[1][3] = 0.0f;
        aProjMat.m[2][3] = 0.0f;
        aProjMat.m[3][3] = 1.0f;
    } else {
        aProjMat.m[0][0] = 2.0f / fRmL;
        aProjMat.m[1][0] = 0.0f;
        aProjMat.m[2][0] = -fRpL / fRmL;
        aProjMat.m[3][0] = 0.0f;
        aProjMat.m[0][1] = 0.0f;
        aProjMat.m[1][1] = 2.0f / fTmB;
        aProjMat.m[2][1] = -fTpB / fTmB;
        aProjMat.m[3][1] = 0.0f;
        aProjMat.m[0][2] = 0.0f;
        aProjMat.m[1][2] = 0.0f;
        aProjMat.m[2][2] = kFrustum.m_fFar * fInvFmN;
        aProjMat.m[3][2] = -(kFrustum.m_fNear * kFrustum.m_fFar * fInvFmN);
        aProjMat.m[0][3] = 0.0f;
        aProjMat.m[1][3] = 0.0f;
        aProjMat.m[2][3] = 1.0f;
        aProjMat.m[3][3] = 0.0f;
    }

    aViewProjMat = DirectX::XMMatrixMultiply(aViewMat, aProjMat);
}
}

// @f4 0x141d22af0  bsgraphics/BSGraphicsState.cpp:475
// Radical inverse (van der Corput) of index in the given base.
float BSGraphics_State_Halton(float base, float index)
{
    float result = 0.0f;
    float step = 1.0f / base;
    float scale = step;
    while (index > 0.0f)
    {
        result += fmodf(index, base) * scale;
        index = floorf(index * step);
        scale *= step;
    }
    return result;
}

// @f4 0x141d22bd0  bsgraphics/BSGraphicsState.cpp:178
// src: PDB 1.10.155 name BSGraphics::State::BuildCameraStateData.
struct CameraPoint {
    float x, y, z;
    CameraPoint& operator=(const CameraPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct CameraAxis {
    float x, y, z, w;
    CameraPoint point() const {
        CameraPoint result = {x, y, z};
        return result;
    }
    __m128 direction() const { return _mm_setr_ps(x, y, z, 0.0f); }
};
struct CameraFrustum {
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};
struct Camera {
    char nodeState[0x70];
    CameraAxis m_kWorld_m_Rotate[3];
    CameraPoint m_kWorld_m_Translate;
    char transformState[0x160 - 0xac];
    CameraFrustum m_kViewFrustum;
};
struct Matrix {
    __m128 r[4];
    Matrix& operator=(const Matrix& other) {
        r[0] = other.r[0];
        r[1] = other.r[1];
        r[2] = other.r[2];
        r[3] = other.r[3];
        return *this;
    }
};
struct CameraState {
    float CamViewData_kViewPort[4], CamViewData_kViewDepthRange[2];
    __m128 CamViewData_kViewUp, CamViewData_kViewRight, direction;
    Matrix CamViewData_kViewMat, CamViewData_kProjMat, CamViewData_kViewProjMat, CamViewData_kViewProjUnjittered;
    Matrix CamViewData_kCurrentViewProjUnjittered, CamViewData_kPreviousViewProjUnjittered, CamViewData_kInv1stPersonProjMat;
    CameraPoint PosAdjust, CurrentPosAdjust, PreviousPosAdjust;
    const Camera* pReferenceCamera;
    bool UseJitter;
};
struct GraphicsState {
    unsigned iCurrentFrame;
    float fOffsetX, fOffsetY;
    char frameState[0x78 - 12];
    unsigned uiBackBufferWidth, uiBackBufferHeight;
    char screenState[0xa8 - 0x80];
    unsigned TaaState;
};
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern Matrix DirectX_XMMatrixMultiply(const Matrix&, const Matrix&);
extern void BSGraphics_State_CalculateCameraViewProj(GraphicsState*, Matrix&, Matrix&, Matrix&, const CameraPoint&,
                          const CameraPoint&, const CameraPoint&, const CameraFrustum&);

// src: reasoned from the graphics camera state fields and temporal jitter update.
void BSGraphics_State_BuildCameraStateData(GraphicsState* state, CameraState& arCameraStateData, const Camera& apCamera, bool aAddJitter) {
    arCameraStateData.CamViewData_kViewUp = apCamera.m_kWorld_m_Rotate[1].direction();
    arCameraStateData.CamViewData_kViewRight = apCamera.m_kWorld_m_Rotate[2].direction();
    arCameraStateData.direction = apCamera.m_kWorld_m_Rotate[0].direction();
    BSGraphics_State_CalculateCameraViewProj(state, arCameraStateData.CamViewData_kViewMat, arCameraStateData.CamViewData_kProjMat, arCameraStateData.CamViewData_kViewProjMat,
                  apCamera.m_kWorld_m_Rotate[0].point(), apCamera.m_kWorld_m_Rotate[1].point(),
                  apCamera.m_kWorld_m_Rotate[2].point(), apCamera.m_kViewFrustum);
    arCameraStateData.CamViewData_kViewProjUnjittered = arCameraStateData.CamViewData_kViewProjMat;
    if (state->TaaState && aAddJitter) {
        Matrix shift = {{DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2,
                         _mm_set_ps(1.0f, 0.0f,
                                    (float(state->uiBackBufferHeight) / floorf(float(state->uiBackBufferHeight) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio)) * state->fOffsetY,
                                    (float(state->uiBackBufferWidth) / floorf(float(state->uiBackBufferWidth) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio)) * state->fOffsetX)}};
        arCameraStateData.CamViewData_kProjMat = DirectX_XMMatrixMultiply(arCameraStateData.CamViewData_kProjMat, shift);
        arCameraStateData.CamViewData_kViewProjMat = DirectX_XMMatrixMultiply(arCameraStateData.CamViewData_kViewMat, arCameraStateData.CamViewData_kProjMat);
    }
    arCameraStateData.PosAdjust = apCamera.m_kWorld_m_Translate;
    arCameraStateData.pReferenceCamera = &apCamera;
    arCameraStateData.UseJitter = aAddJitter;
}

// @f4 0x142af67e0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSGraphicsState;

void init_ISQRT_ADDITIVE_CONSTANT_BSGraphicsState()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSGraphicsState = result;
}

// @f4 0x142af6800  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float ISQRT_FACTOR_BSGraphicsState;

void init_ISQRT_FACTOR_BSGraphicsState()
{
    const float exponentBase = 0.9590659737586975f;
    const float scale = 1.000311017036438f;
    ISQRT_FACTOR_BSGraphicsState = (-0.5f / (sqrtf(exponentBase) * exponentBase)) * scale;
}
