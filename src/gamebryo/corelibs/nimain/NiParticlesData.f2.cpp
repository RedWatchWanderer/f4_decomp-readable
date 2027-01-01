// Functions of gamebryo/corelibs/nimain/NiParticlesData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <math.h>
#include <cmath>

// @f4 0x141bd2420  gamebryo/corelibs/nimain/NiParticlesData.cpp:254
// NiParticlesData_LoadBinary: geometry data LoadBinary: reads the vertex count and flags, the vertex, normal,
// bound, colour, texture-coordinate and extra data arrays from the stream (older stream versions keep
// some arrays inline), then the consistency flags and the two radius values.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t m_uiAbsoluteCurrentPos;
    size_t Read(void* apBuffer, size_t auiBytes)
    {
        const size_t uiBytes = DoRead(apBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytes;
        return uiBytes;
    }
};

struct NiStream
{
    char pad000[8];
    uint32_t m_BSStreamHeader_uiVersion;
    char pad00c[0x38c];
    NiBinaryStream* m_pkIstr;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);

static inline void* HeapAlloc(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct NiColorA
{
    float r, g, b, a;
    static void* operator new[](size_t size) { return HeapAlloc(size); }
};

struct NiAdditionalGeometryData
{
    float u, v, w;
    static void* operator new[](size_t size) { return HeapAlloc(size); }
};


struct NiGeometryData
{
    char pad00[0x10];
    uint8_t m_bIsOldRotatingParticlesObject;
    uint8_t pad11;
    uint16_t m_usVertices;
    uint16_t m_usActive;
    uint8_t pad16[0xa];
    NiBound m_kBound;
    NiColorA* colors;
    NiPoint3* pPositions;
    NiColorA* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    NiAdditionalGeometryData* texSets;
    NiColorA* m_pkSubTextureOffsets;
    uint8_t* m_pucTextureIndices;
    uint32_t m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    uint16_t usFlags;
};

extern NiColorA NiQuaternion_IDENTITY;

void NiObject_LoadBinary(NiGeometryData* self, NiStream* stream);
void NiStream_GetGroupFromID(NiStream* stream, uint32_t id);
void* NiMalloc_uint64(size_t size);
void NiBound_LoadBinary(NiBound* bound, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);
void NiQuaternion_LoadBinary(NiColorA* color, NiStream* stream);
void NiPoint3_LoadBinary(NiAdditionalGeometryData* set, NiStream* stream);
void NiColorA_LoadBinary(NiColorA* color, NiStream* stream);

static inline void StreamRead(NiStream* stream, void* value, size_t size)
{
    NiBinaryStream* s = stream->m_pkIstr;
    s->Read(value, size);
}

template <class T>
static inline void StreamReadArray(NiStream* stream, T* data, uint32_t count)
{
    NiBinaryStream* s = stream->m_pkIstr;
    s->Read(data, count * sizeof(T));
}

void NiParticlesData_LoadBinary(NiGeometryData* self, NiStream& stream)
{
    NiObject_LoadBinary(self, &stream);
    uint32_t uiID;
    StreamRead(&stream, &uiID, 4);
    NiStream_GetGroupFromID(&stream, uiID);
    StreamRead(&stream, &self->m_usVertices, 2);
    uint8_t ucunused;
    StreamRead(&stream, &ucunused, 1);
    StreamRead(&stream, &ucunused, 1);
    uint8_t bunused;
    StreamRead(&stream, &bunused, 1);
    self->pPositions = (NiPoint3*)NiMalloc_uint64(self->m_usVertices * sizeof(NiPoint3));
    memset(self->pPositions, 0, self->m_usVertices * sizeof(NiPoint3));
    uint16_t usunused;
    StreamRead(&stream, &usunused, 2);
    uint32_t uiunused;
    StreamRead(&stream, &uiunused, 4);
    StreamRead(&stream, &bunused, 1);
    NiBound_LoadBinary(&self->m_kBound, &stream);
    uint8_t bHasColor;
    StreamRead(&stream, &bHasColor, 1);
    self->pColors = (NiColorA*)NiMalloc_uint64(self->m_usVertices * sizeof(NiColorA));
    StreamRead(&stream, &usunused, 2);
    NiStream_ReadLinkID(&stream);
    self->m_pfRadii = (float*)NiMalloc_uint64(self->m_usVertices * sizeof(float));
    uint8_t bRadii;
    StreamRead(&stream, &bRadii, 1);
    if (bRadii && stream.m_BSStreamHeader_uiVersion < 0x13) {
        StreamReadArray(&stream, self->m_pfRadii, self->m_usVertices);
    } else {
        for (uint16_t us = 0; us < self->m_usVertices; ++us) self->m_pfRadii[us] = 1.0f;
    }
    StreamRead(&stream, &self->m_usActive, 2);
    uint8_t bSize;
    StreamRead(&stream, &bSize, 1);
    self->m_pfSizes = (float*)NiMalloc_uint64(self->m_usVertices * sizeof(float));
    for (uint16_t i = 0; i < self->m_usVertices; ++i) self->m_pfSizes[i] = 1.0f;
    {
    if (self->m_bIsOldRotatingParticlesObject) {
        uint8_t flagD;
        StreamRead(&stream, &flagD, 1);
        self->colors = new NiColorA[self->m_usVertices];
        if (flagD) {
            for (uint32_t i = 0; i < self->m_usVertices; ++i) NiQuaternion_LoadBinary(&self->colors[i], &stream);
        } else {
            for (uint32_t i = 0; i < self->m_usVertices; ++i) self->colors[i] = NiQuaternion_IDENTITY;
        }
    } else {
        uint8_t flagD;
        StreamRead(&stream, &flagD, 1);
        if (flagD) {
            self->colors = new NiColorA[self->m_usVertices];
            if (stream.m_BSStreamHeader_uiVersion < 0x13) {
                for (uint16_t us = 0; us < self->m_usVertices; ++us) NiQuaternion_LoadBinary(&self->colors[us], &stream);
            }
        }
    }
    }
    {
    uint8_t hasUnk58;
    StreamRead(&stream, &hasUnk58, 1);
    if (hasUnk58) {
        self->m_pfRotationAngles = (float*)NiMalloc_uint64(self->m_usVertices * sizeof(float));
        if (stream.m_BSStreamHeader_uiVersion < 0x13) {
            for (uint16_t us = 0; us < self->m_usVertices; ++us) StreamRead(&stream, &self->m_pfRotationAngles[us], 4);
        }
    }
    }
    uint8_t bHasRotationAxes;
    StreamRead(&stream, &bHasRotationAxes, 1);
    if (bHasRotationAxes) {
        self->texSets = new NiAdditionalGeometryData[self->m_usVertices];
        if (stream.m_BSStreamHeader_uiVersion < 0x13) {
            for (uint16_t us = 0; us < self->m_usVertices; ++us) NiPoint3_LoadBinary(&self->texSets[us], &stream);
        }
    }
    uint8_t bHasTextureIndices;
    StreamRead(&stream, &bHasTextureIndices, 1);
    if (bHasTextureIndices) {
        self->m_pucTextureIndices = (uint8_t*)NiMalloc_uint64(self->m_usVertices);
        memset(self->m_pucTextureIndices, 0, self->m_usVertices);
    }
    StreamRead(&stream, &self->m_uiSubTextureOffsetCount, 4);
    if (self->m_uiSubTextureOffsetCount) {
        self->m_pkSubTextureOffsets = (NiColorA*)NiMalloc_uint64(self->m_uiSubTextureOffsetCount * sizeof(NiColorA));
        for (uint16_t us = 0; us < self->m_uiSubTextureOffsetCount; ++us) NiColorA_LoadBinary(&self->m_pkSubTextureOffsets[us], &stream);
    }
    StreamRead(&stream, &self->fAspectRatio, 4);
    StreamRead(&stream, &self->usFlags, 2);
    StreamRead(&stream, &self->fSpeedToAspectAspect2, 4);
    StreamRead(&stream, &self->fSpeedToAspectSpeed1, 4);
    StreamRead(&stream, &self->fSpeedToAspectSpeed2, 4);
    if ((self->usFlags & 0x100) && self->fSpeedToAspectSpeed1 == self->fSpeedToAspectSpeed2) self->usFlags &= 0xfeff;
}

// @f4 0x141bd3460  gamebryo/corelibs/nimain/NiParticlesData.cpp:659
// Two arrays that belong to the same object: an array of 16-bit indexes, which this reorders, and
// the array of values the indexes point at, which this only ever reads.  The indexes are the only
// thing that moves.
struct SortData
{
    char pad0000[0x18];           // 0x00
    unsigned short* usRenderOrderA_pBuffer;      // 0x18
    char pad0020[0x18];           // 0x20
    float* fDepthA_pBuffer;                // 0x38
    void QuickSort(int begin, int end);
};

// One partition of [begin, end] around the value of the first index, then the same again on the
// nearer half; the further half is left to this function's own loop, so only the smaller side is
// ever short of a stack frame.
void SortData::QuickSort(int aiLeft, int aiRight)
{
    int left = aiLeft;
    int right = aiRight;

    for (;;)
    {
        int lo = left;
        int hi = right;
        unsigned short pivot = usRenderOrderA_pBuffer[(unsigned int)left];
        float pivotValue = fDepthA_pBuffer[pivot];

        while (left < right)
        {
            // Everything from here to the end of the step works through the index array as one
            // value: the scan that finds the element to move, and the placement it makes.
            while (pivotValue >= fDepthA_pBuffer[usRenderOrderA_pBuffer[(unsigned int)right]] &&
                   left < right)
            {
                --right;
            }

            if (left != right)
            {
                unsigned short* slots = usRenderOrderA_pBuffer;
                slots[(unsigned int)left] = slots[(unsigned int)right];
                ++left;
            }

            unsigned short* slots = usRenderOrderA_pBuffer;

            while (pivotValue <= fDepthA_pBuffer[slots[(unsigned int)left]] && left < right)
            {
                ++left;
            }

            if (left != right)
            {
                slots[(unsigned int)right] = slots[(unsigned int)left];
                --right;
            }
        }

        right = hi;
        usRenderOrderA_pBuffer[(unsigned int)left] = pivot;

        if (lo < left)
        {
            QuickSort(lo, left - 1);
        }

        if (hi <= left)
        {
            return;
        }

        ++left;
    }
}

// @f4 0x142aeff90  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiParticlesData;

void init_ISQRT_ADDITIVE_CONSTANT_NiParticlesData()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiParticlesData = result;
}

// @f4 0x142aeffb0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiParticlesData;

void init_ISQRT_FACTOR_NiParticlesData()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiParticlesData = result;
}
