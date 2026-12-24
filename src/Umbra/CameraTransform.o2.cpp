// Functions of Umbra/CameraTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <emmintrin.h>
#include <algorithm>

// @f4 0x1428a7050
namespace ns_Umbra_CameraTransform_ctor_void {
namespace Umbra
{
class ImpCameraTransform;
void Umbra_ImpCameraTransform_ctor(ImpCameraTransform* imp);

class ImpCameraTransform
{
public:
    ImpCameraTransform()
    {
        Umbra_ImpCameraTransform_ctor(this);
    }
};

class CameraTransform
{
public:
    CameraTransform();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a7050 (Umbra::CameraTransform::CameraTransform)
CameraTransform::CameraTransform()
{
    void* mem = this ? (void*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    new (mem) ImpCameraTransform;
}
}
}   // namespace ns_Umbra_CameraTransform_ctor_void

// @f4 0x1428aeed0
namespace ns_Umbra_CameraTransform_getUserClipPlanes {
// A 16-byte record copied into the caller's array.  src: reasoned name
struct CopyRecord {
    uint32_t first;   // +0x00
    uint32_t second;  // +0x04
    uint32_t third;   // +0x08
    uint32_t fourth;  // +0x0C
};

// The inline record block the copy reads from.  src: reasoned name
struct RecordBlock {
    char pad00[0x40];
    CopyRecord records[1];  // +0x40
    char pad14C[0xFC];
    int count;              // +0x14C
};

// Copies the inline record array out of the source block and reports the count.
// src: reasoned name
void Umbra_CameraTransform_getUserClipPlanes(void* block, CopyRecord* out, int* countOut)
{
    uint8_t* base;
    if (block == NULL)
        base = NULL;
    else
        base = reinterpret_cast<uint8_t*>(
            (reinterpret_cast<uintptr_t>(block) + 3) & ~static_cast<uintptr_t>(3));

    RecordBlock* parsed = reinterpret_cast<RecordBlock*>(base);
    *countOut = parsed->count;

    for (int index = 0; index < *countOut; ++index)
        out[index] = parsed->records[index];
}
}   // namespace ns_Umbra_CameraTransform_getUserClipPlanes

// @f4 0x1428aefd0
namespace ns_Umbra_CameraTransform_getWorldToCamera {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

class ImpCameraTransform
{
 public:
    const Matrix4x4& getWorldToCamera() const
    {
        return m_worldToCamera;
    }

 private:
    unsigned char m_header[0x154];
    Matrix4x4 m_worldToCamera;
};

class CameraTransform
{
 public:
    void getWorldToCamera(Matrix4x4& out) const;

 private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428aefd0 (Umbra::CameraTransform::getWorldToCamera)
void CameraTransform::getWorldToCamera(Matrix4x4& out) const
{
    const ImpCameraTransform* imp = !this ? 0 : (const ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    out = imp->getWorldToCamera();
}
}
}   // namespace ns_Umbra_CameraTransform_getWorldToCamera
