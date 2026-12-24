// Functions of Havok/common/base/math/matrix/hkMatrix4Util in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1419ed410
namespace ns_hkMatrix4UtilAlgo_invert_hkMatrix4f_hkSimdFloat32 {
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
    hkResult() : m_enum(HK_SUCCESS) {}

    hkResultEnum m_enum;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

namespace __hkMatrix4UtilAlgo {

hkResult setInverse(const hkMatrix4f& in, hkMatrix4f& out, const hkSimdFloat32& epsilon);

// src: PC_PDB_2019 0x1419ed410
hkResult invert(hkMatrix4f& m, const hkSimdFloat32& epsilon)
{
    hkMatrix4f out;
    hkResult result = setInverse(m, out, epsilon);
    if (result.m_enum == HK_SUCCESS) {
        m = out;
    }
    return result;
}

} // namespace __hkMatrix4UtilAlgo
}   // namespace ns_hkMatrix4UtilAlgo_invert_hkMatrix4f_hkSimdFloat32

// @f4 0x1419ed470
namespace ns_hkMatrix4UtilAlgo_invert_hkMatrix4d_hkSimdDouble64 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

class hkSimdDouble64
{
public:
    __m128d m_real;
};

class hkVector4d
{
public:
    __m128d m_quad[2];
};

class __declspec(align(32)) hkMatrix4d
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

namespace __hkMatrix4UtilAlgo
{
hkResult setInverse(const hkMatrix4d& m, hkMatrix4d& out, const hkSimdDouble64& epsilon);

// src: PC_PDB_2019 0x1419ed470
hkResult invert(hkMatrix4d& m, const hkSimdDouble64& epsilon)
{
    hkMatrix4d out;
    hkResult res = setInverse(m, out, epsilon);
    if (res.m_enum == HK_SUCCESS)
        m = out;
    return res;
}
}
}   // namespace ns_hkMatrix4UtilAlgo_invert_hkMatrix4d_hkSimdDouble64
