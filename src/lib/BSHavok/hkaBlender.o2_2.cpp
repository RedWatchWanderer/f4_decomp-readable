// Functions of lib/BSHavok/hkaBlender in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14201a8e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_blend_float_float_float_hkSimdFloat32_int_hkaBlender_BLEND_MODE {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
enum BLEND_MODE { SUBTRACTIVE = -1, NORMAL = 0, ADDITIVE = 1 };
void blend(float *__restrict dst, const float *__restrict srcL, const float *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode);
}

// src: PC_PDB_2019 0x14201a8e0
void hkaBlender::blend(float *__restrict dst, const float *__restrict srcL, const float *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode) {
    if (n <= 0)
        return;
    const hkSimdFloat32 oneMinusAlpha = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alpha;
    switch (blendMode) {
    case ADDITIVE:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = alpha * r + l;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = alpha * r + l;
        res.store<1>(dst + last);
    }
        break;
    case NORMAL:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = alpha * r + oneMinusAlpha * l;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = alpha * r + oneMinusAlpha * l;
        res.store<1>(dst + last);
    }
        break;
    case SUBTRACTIVE:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = l - alpha * r;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = l - alpha * r;
        res.store<1>(dst + last);
    }
        break;
    }
}
}   // namespace ns_hkaBlender_blend_float_float_float_hkSimdFloat32_int_hkaBlender_BLEND_MODE
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201aa90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_blend_hkaBlender {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
enum BLEND_MODE { SUBTRACTIVE = -1, NORMAL = 0, ADDITIVE = 1 };
void blend(hkVector4f *__restrict dst, const hkVector4f *__restrict srcL, const hkVector4f *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode);
}

// src: PC_PDB_2019 0x14201aa90
void hkaBlender::blend(hkVector4f *__restrict dst, const hkVector4f *__restrict srcL, const hkVector4f *__restrict srcR,
                       const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode) {
    switch (blendMode) {
    case ADDITIVE:
        for (int i = 0; i < n; ++i)
            dst[i].setAddMul(srcL[i], srcR[i], alpha);
        break;
    case NORMAL:
        for (int i = 0; i < n; ++i)
            dst[i].setInterpolate(srcL[i], srcR[i], alpha);
        break;
    case SUBTRACTIVE:
        for (int i = 0; i < n; ++i)
            dst[i].setSubMul(srcL[i], srcR[i], alpha);
        break;
    }
}
}   // namespace ns_hkaBlender_blend_hkaBlender
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
