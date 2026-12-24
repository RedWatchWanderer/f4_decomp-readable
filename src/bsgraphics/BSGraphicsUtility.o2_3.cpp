// Functions of bsgraphics/BSGraphicsUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "NiPoint2.h"

// @f4 0x141d23a20
namespace ns_BSGraphics_Utility_CalculateBoneMatrices {
class NiTransform;
class NiPoint3A;
namespace BSSkin { class BoneData; }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace BSSkin {
    class Instance {
    public:
        unsigned char unk000[0x28];
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> worldTransforms;
        BoneData* boneData;
        unsigned char unk048[8];
        NiPoint3A* scales;
        BSSpinLock lock;
        unsigned char unk060[0x40];
        float* currentPalette;
        float* previousPalette;
        unsigned int numMatrices, rowsPerMatrix, capacityBytes, lastFrame;
    };
}
class BSGeometry {
public:
    unsigned char unk000[0x140];
    BSSkin::Instance* spSkinInstance;
};
extern unsigned int BSGraphics_gState_uiFrameCount;
void* _NiAlignedMalloc(size_t, size_t);
void _NiAlignedFree(void*);

struct BoneMatrixWriter {
    NiPoint3A*& scales;
    unsigned int& boneIndex;
    const BSSkin::BoneData* boneData;
    float*& matrices;
    unsigned int& outputIndex;
};

extern "C" int BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069(const BSTArray<const NiTransform*, BSTArrayHeapAllocator>*, BoneMatrixWriter);

namespace BSGraphics { namespace Utility {
    void CalculateBoneMatrices(const BSGeometry& arGeometry);
} }

// src: PC_PDB_2019 0x141d23a20
void BSGraphics::Utility::CalculateBoneMatrices(const BSGeometry& arGeometry)
{
    BSSkin::Instance* skin = arGeometry.spSkinInstance;
    { BSAutoLock<BSSpinLock> guard(skin->lock); }
    if (skin->lastFrame != BSGraphics_gState_uiFrameCount) {

        bool resized = false;
        const unsigned int count = skin->worldTransforms.size;
        float* pfBoneMatrices = skin->currentPalette;
        float* history = skin->previousPalette;
        const unsigned int bytes = count * 3 * 16;
        if (bytes > skin->capacityBytes) {
            _NiAlignedFree(pfBoneMatrices);
            pfBoneMatrices = static_cast<float*>(_NiAlignedMalloc(count * 12 * sizeof(float), 16));
            skin->capacityBytes = bytes;
            skin->currentPalette = pfBoneMatrices;
            _NiAlignedFree(history);
            skin->previousPalette = history = static_cast<float*>(_NiAlignedMalloc(count * 12 * sizeof(float), 16));
            resized = true;
        } else {
            memcpy_s(history, count * 3 * (4 * sizeof(float)), pfBoneMatrices, count * 3 * (4 * sizeof(float)));
        }
        NiPoint3A* pscaleA = skin->scales;
        skin->numMatrices = count;
        skin->rowsPerMatrix = 3;
        unsigned int I = 0, uiIndex = 0;
        const BoneMatrixWriter writer = { pscaleA, I, skin->boneData, pfBoneMatrices, uiIndex };
        BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069(&skin->worldTransforms, writer);
        if (resized)
            memcpy_s(history, count * 3 * (4 * sizeof(float)), pfBoneMatrices, count * 3 * (4 * sizeof(float)));
        skin->lastFrame = BSGraphics_gState_uiFrameCount;
    }
}
}   // namespace ns_BSGraphics_Utility_CalculateBoneMatrices

// @f4 0x141d23c10
namespace ns_BSGraphics_Utility_PackVertexData {
class NiColorA {
public:
    float r,g,b,a;
    void GetRGBA(unsigned int* apDest) const {
        unsigned int uiR = (unsigned int)(r * 255.0f);
        unsigned int uiG = (unsigned int)(g * 255.0f);
        unsigned int uiB = (unsigned int)(b * 255.0f);
        unsigned int uiA = (unsigned int)(a * 255.0f);
        *apDest = (uiR & 0xFF);
        *apDest |= ((uiG & 0xFF) << 8);
        *apDest |= ((uiB & 0xFF) << 16);
        *apDest |= ((uiA & 0xFF) << 24);
    }
};
static_assert(sizeof(NiColorA)==16 && sizeof(NiPoint2)==8 && sizeof(NiPoint3)==12,"vertex channels");

namespace BSGraphics {
    enum VertexDescEntry { Position, TexCoord0, TexCoord1, Normal, Binormal, Color, Skin, Landscape, Eye };
}

namespace DirectX
{
namespace PackedVector
{
// DirectX::PackedVector::XMConvertFloatToHalfStream (src: PC_PDB_2019 0x141bc40c0)
unsigned short* XMConvertFloatToHalfStream(unsigned short* apOut, uint64_t auiOutStride, const float* apIn, uint64_t auiInStride, uint64_t auiCount);
}
}

namespace BSGraphics
{
namespace Utility
{
// BSGraphics::Utility::ConvertFloatToHalfStream (src: PC_PDB_2019 0x141d27a40)
void ConvertFloatToHalfStream(unsigned short* apOut, unsigned int auiOutStride, float* apIn, unsigned int auiInStride, unsigned int auiCount, unsigned short* apVertexMap);
// BSGraphics::Utility::ConvertFloatToUByteStream (src: PC_PDB_2019 0x141d27dc0)
void ConvertFloatToUByteStream(unsigned char* apOut, unsigned int auiOutStride, float* apIn, unsigned int auiInStride, unsigned int auiCount, float afMin, float afMax, unsigned short* apVertexMap);

// @f4-second-body 0x141d2d280
// src: PC_PDB_2019 0x141d2d280 (BSGraphics::Utility::PackVertexData_ProcessAttribute, wasInlined)
void PackVertexData_ProcessAttribute(void* apSourceData,unsigned& auiOffset,
        unsigned* apStride,uint64_t& auiVertexDesc,VertexDescEntry aeEntry,unsigned auiSourceDataSize,unsigned auiDynamicFlags)
{
    const unsigned stream=(auiDynamicFlags >> aeEntry)&1;
    if (apSourceData || stream) {
        auiOffset=apStride[stream];
        if (aeEntry!=Position) {
            auiVertexDesc=(auiVertexDesc & ~(uint64_t(15)<<(4*aeEntry+4))) | (uint64_t(auiOffset)<<(4*aeEntry+2));
        }
        auiVertexDesc |= (uint64_t(1)<<44) << (10*stream+aeEntry);
        apStride[stream]+=auiSourceDataSize;
    }
}

// src: PC_PDB_2019 0x141d23c10
uint64_t PackVertexData(unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1,
                        NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors,
                        NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1,
                        NiColorA* apLandscapeData2, float* apEyeData, char* apBuffer, unsigned int& auiBufferSize,
                        unsigned short* apVertexMap, unsigned int auiDynamicFlags, unsigned short* apTangentXBuffer,
                        unsigned int auiTangentXBufferStride)
{
    uint64_t uiDesc=0;
    unsigned uistride[2];
    unsigned uiPositionsOffset=0;
    unsigned uiTexCoords0Offset=0;
    unsigned uiTexCoords1Offset=0;
    unsigned uiNormalsOffset=0;
    unsigned uiBinormalsOffset=0;
    unsigned uiColorsOffset=0;
    unsigned uiSkinBoneWeightsOffset=0;
    unsigned uiLandscapeDataOffset=0;
    unsigned uiEyeDataOffset=0;
    uistride[0]=0;
    uistride[1]=0;
    PackVertexData_ProcessAttribute(apPositions,uiPositionsOffset,uistride,uiDesc,Position,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apTexCoords0,uiTexCoords0Offset,uistride,uiDesc,TexCoord0,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apTexCoords1,uiTexCoords1Offset,uistride,uiDesc,TexCoord1,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apNormals,uiNormalsOffset,uistride,uiDesc,Normal,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apBinormals,uiBinormalsOffset,uistride,uiDesc,Binormal,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apColors,uiColorsOffset,uistride,uiDesc,Color,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apSkinBoneWeights,uiSkinBoneWeightsOffset,uistride,uiDesc,Skin,12,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apLandscapeData1,uiLandscapeDataOffset,uistride,uiDesc,Landscape,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apEyeData,uiEyeDataOffset,uistride,uiDesc,Eye,4,auiDynamicFlags);
    uiDesc=(uiDesc & ~uint64_t(15)) | (uint64_t(uistride[0])>>2);
    uiDesc=(uiDesc & ~uint64_t(0xf0)) | (uint64_t(uistride[1])<<2);
    const unsigned uiNeededSize=uistride[0]*auiNumVertices;
    if (apBuffer && uiNeededSize <= auiBufferSize)
    {
        if (apPositions && !(auiDynamicFlags & 1))
        {
            ConvertFloatToHalfStream((unsigned short*)apBuffer, uistride[0], (float*)apPositions, 12, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + 2), uistride[0], (float*)apPositions + 1, 12, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + 4), uistride[0], (float*)apPositions + 2, 12, auiNumVertices, apVertexMap);
        }

        const unsigned tangentDynamic=(auiDynamicFlags>>4)&1;
        if (apTangents && !tangentDynamic)
        {
            if (auiDynamicFlags & 1)
                ConvertFloatToHalfStream(apTangentXBuffer, auiTangentXBufferStride, (float*)apTangents, 12, auiNumVertices, apVertexMap);
            else
                ConvertFloatToHalfStream((unsigned short*)(apBuffer + 6), uistride[0], (float*)apTangents, 12, auiNumVertices, apVertexMap);
        }

        if (apTexCoords0 && !((auiDynamicFlags >> 1) & 1))
        {
            unsigned short* pDst = (unsigned short*)(apBuffer + uiTexCoords0Offset);
            ConvertFloatToHalfStream(pDst, uistride[0], (float*)apTexCoords0, 8, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream(pDst + 1, uistride[0], (float*)apTexCoords0 + 1, 8, auiNumVertices, apVertexMap);
        }

        if (apTexCoords1 && !((auiDynamicFlags >> 2) & 1))
        {
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset), uistride[0], (float*)apTexCoords1, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 2), uistride[0], (float*)apTexCoords1 + 1, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 4), uistride[0], (float*)apTexCoords1 + 2, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 6), uistride[0], (float*)apTexCoords1 + 3, 16, auiNumVertices, apVertexMap);
        }

        const float maximum=1.0f;
        const float minimum=-1.0f;
        if (apNormals && !((auiDynamicFlags >> 3) & 1))
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset), uistride[0], (float*)apNormals, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 1), uistride[0], (float*)apNormals + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 2), uistride[0], (float*)apNormals + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
            if (apTangents)
                ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 3), uistride[0], (float*)apTangents + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
        }

        if (apBinormals && !tangentDynamic)
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset), uistride[0], (float*)apBinormals, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 1), uistride[0], (float*)apBinormals + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 2), uistride[0], (float*)apBinormals + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
            if (apTangents)
                ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 3), uistride[0], (float*)apTangents + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
        }

        if (apColors && !((auiDynamicFlags >> 5) & 1))
        {
            uint32_t* pDst=reinterpret_cast<uint32_t*>(apBuffer+uiColorsOffset);
            unsigned step=uistride[0]/4;
            for (unsigned i=0; i<auiNumVertices; ++i) {
                const NiColorA& c=apColors[apVertexMap ? apVertexMap[i] : i];
                c.GetRGBA(pDst);
                pDst+=step;
            }
        }

        if (apSkinBoneWeights && !((auiDynamicFlags >> 6) & 1))
        {
            unsigned short* pDst = (unsigned short*)(apBuffer + uiSkinBoneWeightsOffset);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst, uistride[0], (float*)apSkinBoneWeights, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 1, uistride[0], (float*)apSkinBoneWeights + 1, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 2, uistride[0], (float*)apSkinBoneWeights + 2, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 3, uistride[0], (float*)apSkinBoneWeights + 3, 16, auiNumVertices);

            const unsigned indexStride=uistride[0]>>2;
            uint32_t* pIndicesDst = (uint32_t*)(pDst + 4);
            uint32_t* pIndicesSrc = (uint32_t*)apSkinBoneIndices;
            for (unsigned int i = 0; i < auiNumVertices; ++i)
            {
                *pIndicesDst = *pIndicesSrc;
                ++pIndicesSrc;
                pIndicesDst += indexStride;
            }
        }

        if (apLandscapeData1 && !((auiDynamicFlags >> 7) & 1))
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset), uistride[0], (float*)apLandscapeData1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 1), uistride[0], (float*)apLandscapeData1 + 1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 2), uistride[0], (float*)apLandscapeData1 + 2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 3), uistride[0], (float*)apLandscapeData1 + 3, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 4), uistride[0], (float*)apLandscapeData2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 5), uistride[0], (float*)apLandscapeData2 + 1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 6), uistride[0], (float*)apLandscapeData2 + 2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 7), uistride[0], (float*)apLandscapeData2 + 3, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
        }

        if (apEyeData && !((auiDynamicFlags >> 8) & 1))
        {
            const unsigned eyeStride=uistride[0]>>2;
            float* pDst = reinterpret_cast<float*>(apBuffer + uiEyeDataOffset);
            for (unsigned int i = 0; i < auiNumVertices; ++i)
            {
                unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
                *pDst = apEyeData[uiIndex];
                pDst += eyeStride;
            }
        }
    }

    auiBufferSize = uiNeededSize;
    return uiDesc;
}
}
}
}   // namespace ns_BSGraphics_Utility_PackVertexData
