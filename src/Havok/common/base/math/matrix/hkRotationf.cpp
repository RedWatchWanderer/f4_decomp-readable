// Functions of Havok/common/base/math/matrix/hkRotationf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1416a38f0
namespace ns_hkRotationf_setAxisAngle_hkVector4f_float {
struct LocalBuffer_1416a38f0 {
    uint64_t unk00;
    uint64_t unk08;
};

void hkQuaternionf_setAxisAngle_hkVector4f_float(LocalBuffer_1416a38f0* buffer);
void hkRotationf_set(void* object, LocalBuffer_1416a38f0* buffer);

void hkRotationf_setAxisAngle_hkVector4f_float(void* object)
{
    LocalBuffer_1416a38f0 buffer;
    hkQuaternionf_setAxisAngle_hkVector4f_float(&buffer);
    hkRotationf_set(object, &buffer);
}
}   // namespace ns_hkRotationf_setAxisAngle_hkVector4f_float

// @f4 0x1416a3920
namespace ns_hkRotationf_setAxisAngle_hkVector4f_hkSimdFloat32 {
struct LocalBuffer_1416a38f0;

struct LocalBuffer_1416a3920 {
    uint64_t unk00;
    uint64_t unk08;
};

void hkQuaternionf_setAxisAngle_hkVector4f_hkSimdFloat32(LocalBuffer_1416a3920* buffer);
void hkRotationf_set(void*,LocalBuffer_1416a38f0*);

void hkRotationf_setAxisAngle_hkVector4f_hkSimdFloat32(void* object)
{
    LocalBuffer_1416a3920 buffer;
    hkQuaternionf_setAxisAngle_hkVector4f_hkSimdFloat32(&buffer);
    hkRotationf_set(object, (LocalBuffer_1416a38f0*)&buffer);
}
}   // namespace ns_hkRotationf_setAxisAngle_hkVector4f_hkSimdFloat32

// @f4 0x1416a3a50
namespace ns_hkRotationf_isOk {
uint8_t hkMatrix3f_isOk(void*);
uint8_t hkRotationf_isOrthonormal(void*, float);

bool hkRotationf_isOk(void* object)
{
    if (hkRotationf_isOrthonormal(object, 0.000011f) != 0) {
        if (hkMatrix3f_isOk(object) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_hkRotationf_isOk
