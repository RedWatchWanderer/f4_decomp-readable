// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141fad010
namespace ns_hkaQuantizedAnimation_getMaxDecompressionTempBytes {
class hkaAnimationReferenceFrame;
class hkaAnnotationTrack;
class hkaBone;

// Object member names and extents come from the executable's class reflection.
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk;

    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf*, unsigned int, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned int, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned int, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, DataChunk*, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;

protected:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimationReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual int getMaxDecompressionTempBytes() const;

private:
    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

static_assert(sizeof(hkaAnimation) == 0x38, "Animation base size");
static_assert(sizeof(hkaQuantizedAnimation) == 0x58, "Quantized animation size");
static_assert(sizeof(hkaSkeleton) == 0x88, "Skeleton size");
static_assert(offsetof(hkaSkeleton, m_bones) == 0x28, "Skeleton bone array");
static_assert(offsetof(hkaSkeleton, m_floatSlots) == 0x58, "Skeleton float-slot array");

static inline unsigned int roundUpToVectorWidth(unsigned int count)
{
    const unsigned int mask = sizeof(hkVector4f) / sizeof(float) - 1;
    return (count + mask) & ~mask;
}

// src: PC_PDB_2019 0x141fad010
int hkaQuantizedAnimation::getMaxDecompressionTempBytes() const
{
    const hkaSkeleton& skeleton = *m_skeleton;
    const unsigned int alignedBones = roundUpToVectorWidth(skeleton.m_bones.getSize());
    const unsigned int alignedFloats = roundUpToVectorWidth(skeleton.m_floatSlots.getSize());

    // Scratch stores three pose arrays, one bone-weight array, and four float arrays.
    const unsigned int poseBufferBytes = alignedBones * sizeof(hkQsTransformf);
    const unsigned int boneWeightBytes = alignedBones * sizeof(float);
    const unsigned int floatBufferBytes = alignedFloats * sizeof(float);
    return static_cast<int>(3 * poseBufferBytes + boneWeightBytes + 4 * static_cast<hk_size_t>(floatBufferBytes));
}
}   // namespace ns_hkaQuantizedAnimation_getMaxDecompressionTempBytes

// @f4 0x141fad810
namespace ns_hkaQuantizedAnimation_requiresSkeleton {
// Constant affirmative answer for the interior-cell world location query.
bool hkaQuantizedAnimation_requiresSkeleton()
{
    return true;
}
}   // namespace ns_hkaQuantizedAnimation_requiresSkeleton

// @f4 0x141fad820
namespace ns_hkaQuantizedAnimation_getSkeleton {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 hkaQuantizedAnimation_getSkeleton(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkaQuantizedAnimation_getSkeleton

// @f4 0x141fad830
namespace ns_hkaQuantizedAnimation_setSkeleton {
class hkaSkeleton;
class hkaQuantizedAnimation { public: unsigned __int64 prefix[9]; const hkaSkeleton* m_skeleton; virtual void setSkeleton(const hkaSkeleton* skeleton); };
// src: PC_PDB_2019 0x141fad830
void hkaQuantizedAnimation::setSkeleton(const hkaSkeleton* skeleton) { m_skeleton = skeleton; }
}   // namespace ns_hkaQuantizedAnimation_setSkeleton

// @f4 0x141fad840
namespace ns_hkaQuantizedAnimation_sampleStaticScalars {
void hkaQuantizedAnimation_sampleStaticScalars(uint32_t* dest, int limit, const uint16_t* indices, const uint32_t* values, int count)
{
    if (count <= 0)
        return;

    uint16_t index = indices[0];
    int valueIndex = 0;
    int i = 0;
    int last = count - 1;

    while (i < last)
    {
        if ((int)index >= limit)
            break;
        dest[index] = values[valueIndex];
        ++valueIndex;
        ++i;
        index = indices[i];
    }

    if ((int)index < limit)
        dest[index] = values[valueIndex];
}
}   // namespace ns_hkaQuantizedAnimation_sampleStaticScalars

// @f4 0x141fad8c0
namespace ns_hkaQuantizedAnimation_sampleDynamicScalars {
// src: PC_PDB_2019 0x141fad8c0
class hkaCompression
{
public:
    static void sampleDynamicScalarsInternal(float* poseOut, int numPoseOut,
        const unsigned short* elements, const float* minimums, const float* spans,
        const unsigned short* values, int n);
};

class hkaQuantizedAnimation
{
private:
    static void sampleDynamicScalars(float* poseOut, int numPoseOut,
        const unsigned short* elements, const float* minimums, const float* spans,
        const unsigned short* values, int n);
};

// src: PC_PDB_2019 0x141fad8c0
void hkaQuantizedAnimation::sampleDynamicScalars(float* poseOut, int numPoseOut,
    const unsigned short* elements, const float* minimums, const float* spans,
    const unsigned short* values, int n)
{
    hkaCompression::sampleDynamicScalarsInternal(
        poseOut, numPoseOut, elements, minimums, spans, values, n);
}
}   // namespace ns_hkaQuantizedAnimation_sampleDynamicScalars

// @f4 0x141fad8d0
namespace ns_hkaQuantizedAnimation_sampleRotations {
class hkaQuantizedQuaternion
{
public:
    static void unpackQuaternions48(hkVector4f& a, hkVector4f& b, hkVector4f& c, hkVector4f& d, unsigned short const* const in);
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion48(unsigned char const* in, hkQuaternionf* out);
};

class hkaQuantizedAnimation
{
private:
    static void sampleRotations(hkQuaternionf* poseOut, int numPoseOut, unsigned short const* elements, unsigned short const* values, int n);
};

// src: PC_PDB_2019 0x141fad8d0
void hkaQuantizedAnimation::sampleRotations(hkQuaternionf* poseOut, int numPoseOut, unsigned short const* elements, unsigned short const* values, int n)
{
    if (n <= 0)
    {
        return;
    }
    int i = 0;
    int k = 0;
    // static version: blocks of four whose last track is still wanted
    {
        hkVector4f b, c, d;
        const int n4 = (n & ~3) - 4;
        if (n4 > 0)
        {
            unsigned short e3 = elements[i + 3];
            for (; i < n4; i += 4, k += 12, e3 = elements[i + 3])
            {
                if (e3 >= numPoseOut)
                {
                    break;
                }
                const unsigned short e0 = elements[i + 0];
                const unsigned short e1 = elements[i + 1];
                const unsigned short e2 = elements[i + 2];
                hkVector4f a;
                hkaQuantizedQuaternion::unpackQuaternions48(a, b, c, d, values + k);
                // Q14: each quaternion is read with load<4> into the pose; a plain copy (poseOut[e].m_vec = a) compiles to
                // the same instructions with xmm0 for all four, where the original alternates xmm0 and xmm1.
                poseOut[e0].m_vec.load<4>((const float*)&a);
                poseOut[e1].m_vec.load<4>((const float*)&b);
                poseOut[e2].m_vec.load<4>((const float*)&c);
                poseOut[e3].m_vec.load<4>((const float*)&d);
            }
        }
    }
    // dynamic version: the remaining tracks one at a time
    while (i < n)
    {
        for (int j = 0; j < 12; j += 3)
        {
            if (i >= n)
            {
                break;
            }
            const unsigned short indexNeeded = elements[i];
            if (indexNeeded >= numPoseOut)
            {
                return;
            }
            hkaSignedQuaternion::unpackSignedQuaternion48((unsigned char const*)(values + k + j), poseOut + indexNeeded);
            i++;
        }
        k += 12;
    }
}
}   // namespace ns_hkaQuantizedAnimation_sampleRotations

// @f4 0x141fadaf0
namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_ctor {
// hkQsTransformf: 48 bytes (3 × hkVector4f) // src: reasoned
struct hkQsTransformf {
    char pad[48];
};

// hkContainerTempAllocator singleton // src: PDB 1.10.155
struct hkContainerTempAllocator {
    void* vtable;
};

extern "C" hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

// hkArray layout: m_data (ptr), m_size (int), m_capacityAndFlags (int) // src: PDB 1.10.155
template <class T, class Alloc>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArray<hkQsTransformf, hkContainerTempAllocator> constructor // src: PDB 1.10.155
hkArray<hkQsTransformf, hkContainerTempAllocator>* hkArray_hkQsTransformf_hkContainerTempAllocator_ctor(
    hkArray<hkQsTransformf, hkContainerTempAllocator>* pThis, int n)
{
    hkQsTransformf* pData = nullptr;
    int capacity = 0x80000000;
    int originalN = n;

    pThis->m_data = nullptr;
    pThis->m_size = 0;
    pThis->m_capacityAndFlags = 0x80000000;

    if (n != 0)
    {
        int byteSize = n * 48;
        void** pVtbl = (void**)hkContainerTempAllocator_s_alloc.vtable;
        pData = (hkQsTransformf*)((void*(*) (hkContainerTempAllocator*, int*))(pVtbl[3]))(&hkContainerTempAllocator_s_alloc, &byteSize);
        n = byteSize / 48;
    }

    pThis->m_size = originalN;
    if (n != 0)
        capacity = n;

    pThis->m_data = pData;
    pThis->m_capacityAndFlags = capacity;
    return pThis;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_ctor

// @f4 0x141fadb80
namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkQsTransformf_hkContainerTempAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_dtor

// @f4 0x141fadbe0
namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_clearAndDeallocate {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkQsTransformf_hkContainerTempAllocator_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_clearAndDeallocate
