// Functions of Umbra/ImpReceiverMaskBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a8e60
namespace ns_Umbra_ImpReceiverMaskBuffer_operator_assign {
namespace Umbra
{
class ImpCameraTransform
{
 public:
    ImpCameraTransform& operator=(const ImpCameraTransform& other)
    {
        return Umbra_ImpCameraTransform_operator_assign(other);
    }

    ImpCameraTransform& Umbra_ImpCameraTransform_operator_assign(const ImpCameraTransform& other);
};

class CameraTransform
{
 public:
    CameraTransform& operator=(const CameraTransform& other)
    {
        const ImpCameraTransform* source = !&other ? 0 : (const ImpCameraTransform*)(((uintptr_t)&other + 3) & ~(uintptr_t)3);
        ImpCameraTransform* imp = !this ? 0 : (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
        *imp = *source;
        return *this;
    }

 private:
    unsigned char m_mem[0x1d0];
};

class ImpReceiverMaskBuffer
{
 public:
    ImpReceiverMaskBuffer& operator=(const ImpReceiverMaskBuffer& other);

 private:
    unsigned short m_mask[0x4000];
    CameraTransform m_camera;
};

// src: PDB 1.10.155 0x1428a8e60 (Umbra::ImpReceiverMaskBuffer::operator=)
ImpReceiverMaskBuffer& ImpReceiverMaskBuffer::operator=(const ImpReceiverMaskBuffer& other)
{
    for (int i = 0; i < 0x4000; i++)
        m_mask[i] = other.m_mask[i];
    m_camera = other.m_camera;
    return *this;
}
}
}   // namespace ns_Umbra_ImpReceiverMaskBuffer_operator_assign
