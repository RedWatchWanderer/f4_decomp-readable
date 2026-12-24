// Functions of bsshader/ImageSpaceEffectGetHit in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142899600
namespace ns_ImageSpaceEffectGetHit_ctor {
// src: PC_PDB_2019 0x142899600
// ImageSpaceEffectGetHit::ImageSpaceEffectGetHit: no data yet, two empty buffers and four texture slots.

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();

    void SetSize(unsigned int uiMaxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
    {
    }
};

class ImageSpaceTexture;

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    char pad08[0x38];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > m_kTextures;
    char pad58[0xb0 - 0x58];
};

class ImageSpaceTexture
{
public:
    ImageSpaceTexture()
        : bIsRenderTarget(false), pTexture(0), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1), uiFilter(0),
          uiClamp(0), bAllocated(false)
    {
    }

    bool bIsRenderTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    unsigned int uiFilter;
    unsigned int uiClamp;
    bool bAllocated;
};

class ImageSpaceEffectGetHit : public ImageSpaceEffect
{
public:
    ImageSpaceEffectGetHit();
    virtual ~ImageSpaceEffectGetHit();

    float* pfData;
    ImageSpaceTexture pBufferA[2];
};

ImageSpaceEffectGetHit::ImageSpaceEffectGetHit() : pfData(0)
{
    m_kTextures.SetSize(4);
}
}   // namespace ns_ImageSpaceEffectGetHit_ctor
