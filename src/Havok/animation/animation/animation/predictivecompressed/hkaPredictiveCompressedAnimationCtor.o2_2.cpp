// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa5dd0
namespace ns_hkaPredictiveCompressedAnimation_computeMaxCompressedBytesPerFrame {
class hkaSkeleton;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// Havok 2014.1 hkaAnimation.h
class hkaAnimation : public hkReferencedObject
{
	public:
		hkInt32 m_type;
		hkReal m_duration;
		int m_numberOfTransformTracks;
		int m_numberOfFloatTracks;
		hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion;
		hkArray<hkaAnnotationTrack> m_annotationTracks;
};

// Havok 2014.1 hkaPredictiveCompressedAnimation.h
class hkaPredictiveCompressedAnimation : public hkaAnimation
{
	private:
		void computeMaxCompressedBytesPerFrame();

		enum IntArrayID
		{
			BLOCK_OFFSETS,
			FIRST_FLOAT_BLOCK_OFFSETS,
			IS_ANIMATED_BITMAP,
			IS_FIXED_RANGE_BITMAP,
			DYNAMIC_BONE_TRACK_INDEX,
			DYNAMIC_FLOAT_TRACK_INDEX,
			STATIC_BONE_TRACK_INDEX,
			STATIC_FLOAT_TRACK_INDEX,
			RENORM_QUATERNION_INDEX,

			NUM_INT_ARRAYS
		};

		enum FloatArrayID
		{
			STATIC_VALUES,
			DYNAMIC_SCALES,
			DYNAMIC_OFFSETS,

			NUM_FLOAT_ARRAYS
		};

		template<IntArrayID intArrayId>
		hkUint32 getBlockOffset(int blockColumnIndex) const;

		const hkUint16* getArray(IntArrayID x) const;
		int getArrayLength(IntArrayID x) const;

		hkArray<hkUint8> m_compressedData;
		hkArray<hkUint16> m_intData;
		hkInt32 m_intArrayOffsets[NUM_INT_ARRAYS];
		hkArray<hkReal> m_floatData;
		hkInt32 m_floatArrayOffsets[NUM_FLOAT_ARRAYS];
		hkInt32 m_numBones;
		hkInt32 m_numFloatSlots;
		hkInt32 m_numFrames;
		hkInt32 m_firstFloatBlockScaleAndOffsetIndex;
		const hkaSkeleton* m_skeleton;
		hkInt32 m_maxCompressedBytesPerFrame;
};

// Havok 2014.1 hkaPredictiveCompressedAnimation.inl
__forceinline const hkUint16* hkaPredictiveCompressedAnimation::getArray(IntArrayID x) const
{
	return m_intData.begin() + m_intArrayOffsets[x];
}

__forceinline int hkaPredictiveCompressedAnimation::getArrayLength(IntArrayID x) const
{
	enum { EXTRA_ELEMS = sizeof(hkVector4) / sizeof(hkInt16) };
	int start = m_intArrayOffsets[x];
	int end = (x == NUM_INT_ARRAYS - 1) ? (m_intData.getSize() - EXTRA_ELEMS) : m_intArrayOffsets[x+1];
	return end - start;
}

template<hkaPredictiveCompressedAnimation::IntArrayID intArrayId>
__forceinline hkUint32 hkaPredictiveCompressedAnimation::getBlockOffset(int blockColumnIndex) const
{
	const hkUint16* b = getArray(intArrayId);
	return b[blockColumnIndex * 2] | (b[blockColumnIndex*2 + 1] << 16);
}

// src: PC_PDB_2019 0x141fa5dd0
void hkaPredictiveCompressedAnimation::computeMaxCompressedBytesPerFrame()
{
	m_maxCompressedBytesPerFrame = 0;
	int numBlocks = getArrayLength(BLOCK_OFFSETS) / 2;
	hkUint32 prev = 0;
	for (int i = 0; i < numBlocks; i++)
	{
		hkUint32 offset = getBlockOffset<BLOCK_OFFSETS>(i);
		int bytes = offset - prev;
		if (bytes > m_maxCompressedBytesPerFrame)
		{
			m_maxCompressedBytesPerFrame = bytes;
		}
		prev = offset;
	}
}
}   // namespace ns_hkaPredictiveCompressedAnimation_computeMaxCompressedBytesPerFrame

// @f4 0x141fa5e60
namespace ns_hkaPredictiveCompressedAnimation_addArray_hkaPredictiveCompressedAnimationCtor {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayBase_unsigned_short_append(uint64_t, uint64_t, uint64_t, uint64_t);

void hkaPredictiveCompressedAnimation_addArray_hkaPredictiveCompressedAnimationCtor(int64_t argument1,uint64_t *argument2,int argument3)
{
  *(uint32_t *)(argument1 + 0x58 + (int64_t)argument3 * 4) = *(uint32_t *)(argument1 + 0x50);
  hkArrayBase_unsigned_short_append((uint64_t)(argument1 + 0x48), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(*argument2), (uint64_t)(*(uint32_t *)(argument2 + 1)));
  return;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_addArray_hkaPredictiveCompressedAnimationCtor

// @f4 0x141fa5e90
namespace ns_hkaPredictiveCompressedAnimation_addArray_hkaPredictiveCompressedAnimationCtor_2 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayBase_float_append(uint64_t, uint64_t, uint64_t, uint64_t);

void hkaPredictiveCompressedAnimation_addArray_hkaPredictiveCompressedAnimationCtor_2(int64_t argument1,uint64_t *argument2,int argument3)
{
  *(uint32_t *)(argument1 + 0x90 + (int64_t)argument3 * 4) = *(uint32_t *)(argument1 + 0x88);
  hkArrayBase_float_append((uint64_t)(argument1 + 0x80), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(*argument2), (uint64_t)(*(uint32_t *)(argument2 + 1)));
  return;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_addArray_hkaPredictiveCompressedAnimationCtor_2

// @f4 0x141fa5ec0
namespace ns_hkMath_clamp_int_int_int_hkaPredictiveCompressedAnimationCtor {
int hkMath_clamp_int_int_int_hkaPredictiveCompressedAnimationCtor(int apArg1, int apArg2, int apArg3)
{
    if (apArg1 < apArg2)
    {
        return apArg2;
    }
    return (apArg1 > apArg3 ? apArg3 : apArg1);
}
}   // namespace ns_hkMath_clamp_int_int_int_hkaPredictiveCompressedAnimationCtor

// @f4 0x141fa5ee0
namespace ns_hkMath_min2_int_int_hkaPredictiveCompressedAnimationCtor {
int hkMath_min2_int_int_hkaPredictiveCompressedAnimationCtor(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_min2_int_int_hkaPredictiveCompressedAnimationCtor

// @f4 0x141fa5ef0
namespace ns_hkMemoryAllocator_bufAlloc_hkaPredictiveCompressedAnimationCtor {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkaPredictiveCompressedAnimationCtor(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaPredictiveCompressedAnimationCtor

// @f4 0x141fa5f30
namespace ns_hkMemoryAllocator_bufAlloc_hkaPredictiveCompressedAnimationUtil_Range {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMatrix3f
{
    uint8_t unknown000[0x30];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

hkMatrix3f* hkMemoryAllocator_bufAlloc_hkaPredictiveCompressedAnimationUtil_Range(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 3;
    bytes <<= 4;
    void* memory = object->unknown018(bytes);
    int divisor = 0x2aaaaaab;
    int count = bytes / divisor;
    count = (count >> 3) + ((count >> 3) >> 31);
    size = bytes / 48;
    return static_cast<hkMatrix3f*>(memory);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaPredictiveCompressedAnimationUtil_Range
