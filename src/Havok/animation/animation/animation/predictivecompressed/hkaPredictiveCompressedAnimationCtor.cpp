// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include <windows.h>

// @f4 0x141fa3a80
namespace ns_hkaPredictiveCompressedAnimation_ctor_hkaAnimationBinding_hkaSkeleton {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
    int m40; // +0x40
    unsigned int m44; // +0x44
    void* m48; // +0x48
    int m50; // +0x50
    unsigned int m54; // +0x54
    uint8_t pad58[0x28];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
};

extern unsigned char hkaPredictiveCompressedAnimation_vftable[];
void hkaAnimation_ctor(void*, void*, void*);
void hkaPredictiveCompressedAnimation_build(void*, void*, void*, void*);
void hkaPredictiveCompressedAnimation_CompressionParams_dtor(void*);
void hkaPredictiveCompressedAnimation_CompressionParams_ctor(void*);

void* hkaPredictiveCompressedAnimation_ctor_hkaAnimationBinding(Object2* apArg1, Object* apArg2, void* apArg3)
{
    unsigned char tmp[48];
    hkaAnimation_ctor(apArg1, apArg2->m18, apArg3);
    apArg1->m0 = hkaPredictiveCompressedAnimation_vftable;
    apArg1->m44 = 0x80000000;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m54)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0x80000000;
    hkaPredictiveCompressedAnimation_CompressionParams_ctor(tmp);
    hkaPredictiveCompressedAnimation_build(apArg1, apArg2, apArg3, tmp);
    hkaPredictiveCompressedAnimation_CompressionParams_dtor(tmp);
    return apArg1;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_ctor_hkaAnimationBinding_hkaSkeleton

// @f4 0x141fa3b20
namespace ns_hkaPredictiveCompressedAnimation_ctor_CompressionParams {
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

class hkaAnimationBinding;
class hkaSkeleton;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    char pad[0x30];
protected:
    hkaAnimation(const hkaAnimation& other);
};

class hkaAnimationBinding
{
public:
    char pad[0x18];
    hkaAnimation* m_animation;
};

class hkaPredictiveCompressedAnimation : public hkaAnimation
{
public:
    struct CompressionParams;
    hkaPredictiveCompressedAnimation(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params);

    hkArray<unsigned char> m_compressedData;
    hkArray<unsigned short> m_intData;
    int m_intArrayOffsets[10];
    hkArray<float> m_floatData;
private:
    void build(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params);
};

// src: PC_PDB_2019 0x141fa3b20
hkaPredictiveCompressedAnimation::hkaPredictiveCompressedAnimation(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params)
    : hkaAnimation(*binding.m_animation)
{
    build(binding, skeleton, params);
}
}   // namespace ns_hkaPredictiveCompressedAnimation_ctor_CompressionParams

// @f4 0x141fa3bc0
namespace ns_hkaPredictiveCompressedAnimation_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaPredictiveCompressedAnimation_vftable[];
void hkaPredictiveCompressedAnimation_computeMaxCompressedBytesPerFrame(Object*, int);

void* hkaPredictiveCompressedAnimation_ctor_hkFinishLoadedObjectFlag(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkaPredictiveCompressedAnimation_vftable;
    if (apArg2 != 0)
    {
        hkaPredictiveCompressedAnimation_computeMaxCompressedBytesPerFrame(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_ctor_hkFinishLoadedObjectFlag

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
namespace ns_hkaPredictiveCompressedAnimation_addArray_ushort {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayBase_unsigned_short_append(uint64_t, uint64_t, uint64_t, uint64_t);

void hkaPredictiveCompressedAnimation_addArray_ushort(int64_t argument1,uint64_t *argument2,int argument3)
{
  *(uint32_t *)(argument1 + 0x58 + (int64_t)argument3 * 4) = *(uint32_t *)(argument1 + 0x50);
  hkArrayBase_unsigned_short_append((uint64_t)(argument1 + 0x48), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(*argument2), (uint64_t)(*(uint32_t *)(argument2 + 1)));
  return;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_addArray_ushort

// @f4 0x141fa5e90
namespace ns_hkaPredictiveCompressedAnimation_addArray_float {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayBase_float_append(uint64_t, uint64_t, uint64_t, uint64_t);

void hkaPredictiveCompressedAnimation_addArray_float(int64_t argument1,uint64_t *argument2,int argument3)
{
  *(uint32_t *)(argument1 + 0x90 + (int64_t)argument3 * 4) = *(uint32_t *)(argument1 + 0x88);
  hkArrayBase_float_append((uint64_t)(argument1 + 0x80), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(*argument2), (uint64_t)(*(uint32_t *)(argument2 + 1)));
  return;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_addArray_float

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
namespace ns_hkMemoryAllocator_bufAlloc_hkEnum {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkEnum(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkEnum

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

// @f4 0x141fa6010
namespace ns_hkArrayUtil_destruct_hkArray_short_hkContainerTempAllocator {
// src: PC_PDB_2019 0x141fa6010
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator : public hkContainerHeapAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = hkContainerTempAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};


namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141fa6010
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<short, hkContainerTempAllocator>>(hkArray<short, hkContainerTempAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkArray_short_hkContainerTempAllocator

// @f4 0x141fa65c0
namespace ns_hkArray_dtor_hkaPredictiveCompressedAnimation_TrackCompressionParams {
// src: PC_PDB_2019 0x140060630 (twin 0x141fa65c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkaPredictiveCompressedAnimation_TrackCompressionParams

// @f4 0x141fa6620
namespace ns_hkArray_dtor_short_hkContainerTempAllocator {
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};


// src: PC_PDB_2019 0x141fa6620
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141fa6620
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkArray<short, hkContainerTempAllocator>, hkContainerTempAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_short_hkContainerTempAllocator

// @f4 0x141fa66e0
namespace ns_hkArray_dtor_StorageClass {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hkaPredictiveCompressedAnimation(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_StorageClass

// @f4 0x141fa6740
namespace ns_hkArray_dtor_hkaPredictiveCompressedAnimationUtil {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fa6740)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkaPredictiveCompressedAnimationUtil

// @f4 0x141fa67e0
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hkaPredictiveCompressedAnimation
{
public:
    struct TrackCompressionParams { char pad[32]; };

    struct CompressionParams
    {
        hkArray<TrackCompressionParams> m_parameterPalette;
        hkArray<unsigned int> m_trackIndexToPaletteIndex;
        hkArray<unsigned int> m_floatTrackIndexToPaletteIndex;
        ~CompressionParams();
    };
};

// src: PC_PDB_2019 0x141fa67e0
hkaPredictiveCompressedAnimation::CompressionParams::~CompressionParams()
{
    m_floatTrackIndexToPaletteIndex.clearAndDeallocate();
    m_trackIndexToPaletteIndex.clearAndDeallocate();
    m_parameterPalette.clearAndDeallocate();
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_dtor

// @f4 0x141fa68a0
namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_dtor {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkIntArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkIntArray() throw()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(int));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkaPredictiveCompressedAnimationUtil
{
    class Remapper
    {
    public:
        ~Remapper() throw();

        const void* m_skel;
        const void* m_binding;
        const void* m_anim;
        const void* m_params;
        hkIntArray m_transformTrackFromBone;
        hkIntArray m_floatTrackFromSlot;
    };

    // src: PC_PDB_2019 0x141fa68a0
    Remapper::~Remapper() throw()
    {
    }
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_dtor

// @f4 0x141fa6930
namespace ns_hkaPredictiveCompressedAnimation_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkaSkeleton;

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray() throw() { this->_clearAndDeallocate(A::get()); }
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation() throw();
    char pad08[0x30];
};

class __declspec(novtable) hkaPredictiveCompressedAnimation : public hkaAnimation
{
public:
    virtual ~hkaPredictiveCompressedAnimation() throw();

    hkArray<unsigned char, hkContainerHeapAllocator> m_compressedData;      // 0x38
    hkArray<unsigned short, hkContainerHeapAllocator> m_intData;            // 0x48
    int m_intArrayOffsets[9];                                               // 0x58
    hkArray<float, hkContainerHeapAllocator> m_floatData;                   // 0x80
    char pad90[0xc0 - 0x90];
};

// src: PC_PDB_2019 0x141fa6930
hkaPredictiveCompressedAnimation::~hkaPredictiveCompressedAnimation() throw()
{
}
}   // namespace ns_hkaPredictiveCompressedAnimation_dtor

// @f4 0x141fa6a00
namespace ns_hkaPredictiveCompressedAnimation_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaPredictiveCompressedAnimation_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaPredictiveCompressedAnimation_operator_delete

// @f4 0x141fa6ac0
namespace ns_hkArray_short_hkContainerTempAllocator_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerTempAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkArray_short_hkContainerTempAllocator_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerTempAllocator_s_alloc)->vf4(apArg1->m0, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace ns_hkArray_short_hkContainerTempAllocator_scalar_deleting_dtor

// @f4 0x141fa6b40
namespace ns_hkaPredictiveCompressedAnimation_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141fa6b40
// hkaPredictiveCompressedAnimation::`vector deleting destructor'.
// Runs the destructor, then, when the scalar-delete flag is set, returns the
// object's storage to the allocator kept in the current thread's memory block.

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkaPredictiveCompressedAnimation_dtor(void* object);

void* hkaPredictiveCompressedAnimation_scalar_deleting_dtor(void* object, unsigned int flags)
{
    hkaPredictiveCompressedAnimation_dtor(object);

    if (flags & 1)
    {
        unsigned short storedSize = *(unsigned short*)((char*)object + 0xa);
        unsigned int byteCount = 0xc0;
        if (storedSize != 0xffff)
            byteCount = storedSize;

        char* threadBlock = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void** allocator = *(void***)(threadBlock + 0x58);
        void** table = *(void***)allocator;
        ((void (*)(void*, void*, unsigned int))table[2])(allocator, object, byteCount);
    }

    return object;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_scalar_deleting_dtor

// @f4 0x141fa6ba0
namespace ns_hkArrayBase_clearAndDeallocate_hkaPredictiveCompressedAnimation_TrackCompressionParams {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fa6ba0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkaPredictiveCompressedAnimation_TrackCompressionParams

// @f4 0x141fa6c00
namespace ns_hkArrayBase_hkArray_short_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141fa6c00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = hkContainerTempAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141fa6c00
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

// src: PC_PDB_2019 0x141fa6c00
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkArray<short, hkContainerTempAllocator>>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkArray_short_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x141fa6cd0
namespace ns_hkArrayBase_clearAndDeallocate_StorageClass {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fa6cd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_StorageClass

// @f4 0x141fa6d30
namespace ns_hkArrayBase_clearAndDeallocate_hkaPredictiveCompressedAnimationUtil {
// src: PC_PDB_2019 0x141fa6d30

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkaPredictiveCompressedAnimationUtil

// @f4 0x141fa6d80
namespace ns_hkArrayBase_float_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x141fa6d80
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<float>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_float_optimizeCapacity

// @f4 0x141fa6df0
namespace ns_hkArrayBase_hkArray_short_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fa6df0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkArray_short_hkContainerTempAllocator_reserve

// @f4 0x141fa6e60
namespace ns_hkArrayBase_hkArray_short_hkContainerTempAllocator_setSize {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141fa6e60
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template void hkArrayBase<hkArray<short, hkContainerTempAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkArray_short_hkContainerTempAllocator_setSize

// @f4 0x141fa7040
namespace ns_hkArrayBase_hkArray_short_hkContainerTempAllocator_clear {
// src: PC_PDB_2019 0x141fa7040
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = hkContainerTempAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141fa7040
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

// src: PC_PDB_2019 0x141fa7040
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkArray<short, hkContainerTempAllocator>>::clear();
}   // namespace ns_hkArrayBase_hkArray_short_hkContainerTempAllocator_clear

// @f4 0x141fa7100
namespace ns_hkArray_clearAndDeallocate_hkaPredictiveCompressedAnimation_TrackCompressionParams {
// src: PC_PDB_2019 0x140060630 (twin 0x141fa7100)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkaPredictiveCompressedAnimation_TrackCompressionParams

// @f4 0x141fa7160
namespace ns_hkArray_clearAndDeallocate_short_hkContainerTempAllocator {
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};


// src: PC_PDB_2019 0x141fa7160
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141fa7160
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkArray<short, hkContainerTempAllocator>, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_short_hkContainerTempAllocator

// @f4 0x141fa7220
namespace ns_hkArray_clearAndDeallocate_StorageClass {
// src: PC_PDB_2019 0x140060630 (twin 0x141fa7220)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_StorageClass

// @f4 0x141fa7280
namespace ns_hkArray_clearAndDeallocate_hkaPredictiveCompressedAnimationUtil {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fa7280)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkaPredictiveCompressedAnimationUtil

// @f4 0x141fa7330
namespace ns_hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_flush_hkaPredictiveCompressedAnimationCtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" void hkArrayUtil_reserveMore(void*, void*, int);

struct BitmapIterator {
    hkArray<unsigned short, hkContainerHeapAllocator>& m_data;
    unsigned short m_cache;
    int m_bitsCached;

    void flush(unsigned short fill);
};

// src: PC_PDB_2019 0x141fa7330
void hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_flush_hkaPredictiveCompressedAnimationCtor(BitmapIterator* self, unsigned short fill)
{
    int bits = self->m_bitsCached;
    if (bits > 0)
    {
        fill = (unsigned short)(fill & 1);
        do
        {
            self->m_cache = (unsigned short)(self->m_cache | (unsigned short)((unsigned int)fill << bits));
            self->m_bitsCached = bits + 1;
            bits = self->m_bitsCached;
            if (bits == 16)
            {
                hkArray<unsigned short, hkContainerHeapAllocator>* data = &self->m_data;
                if (data->m_size == (data->m_capacityAndFlags & 0x3fffffff))
                {
                    hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, data, 2);
                }
                unsigned short* slot = data->m_data + (int64_t)data->m_size;
                self->m_cache = (unsigned short)self->m_cache;
                *slot = self->m_cache;
                ++data->m_size;
                self->m_cache = 0;
                self->m_bitsCached = 0;
                return;
            }
        } while (bits > 0);
    }
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_flush_hkaPredictiveCompressedAnimationCtor

// @f4 0x141fa73d0
namespace ns_hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_flush_hkaPredictiveCompressedAnimationCtor_2 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    volatile uint16_t m8; // +0x8
    uint8_t pada[0x2];
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object3
{
    unsigned short m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, uint32_t);

static __forceinline void Help_1(Object2* value3, Object* apArg1)
{
    ++value3->m8;
    apArg1->m8 = 0;
    apArg1->mc = 0;
}

void hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_flush_hkaPredictiveCompressedAnimationCtor_2(Object* apArg1)
{
    if (apArg1->mc > 0)
    {
        Object2* value3 = apArg1->m0;
        if (apArg1->m0->m8 == (apArg1->m0->mc & 0x3fffffff))
        {
            void* value = apArg1->m0;
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1->m0, 2);
            value3 = (Object2*)value;
        }
        auto t1 = value3->m8;
        auto t2 = (char*)value3->m0;
        __declspec(align(16)) Object3* sub = (Object3*)(t2 + (__int64)t1 * 2);
        (&sub->m0)[0] = apArg1->m8;
        Help_1(value3, apArg1);
    }
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_flush_hkaPredictiveCompressedAnimationCtor_2

// @f4 0x141fa7440
namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_frameValue {
namespace hkaPredictiveCompressedAnimationUtil {
class Remapper;
}
namespace hkaPredictiveCompressedAnimationUtil {
class Remapper {
public:
    float frameValue(int frame, int channel);
};
}

float hkaPredictiveCompressedAnimationUtil_Remapper_getTransformChannel(uint8_t *, int);

// src: PC_PDB_2019 0x141fa7440
float hkaPredictiveCompressedAnimationUtil::Remapper::frameValue(int frame, int channel)
{
    uint8_t *self = (uint8_t *)this;
    float v1;

    if (channel < *(int *)(*(int64_t *)self + 0x30) * 9) {
        v1 = hkaPredictiveCompressedAnimationUtil_Remapper_getTransformChannel((uint8_t *)((int64_t) (*(int *)(*(int64_t *)(self + 0x20) + (int64_t)(channel / 9) * 4) + *(int *)(*(int64_t *)(self + 0x10) + 0x18) * frame) * 0x30 + *(int64_t *)(*(int64_t *)(self + 0x10) + 0x38)),channel % 9);
        return v1;
    }
    return *(float *)(*(int64_t *)(*(int64_t *)(self + 0x10) + 0x48) + ((int64_t) *(int *)(*(int64_t *)(self + 0x30) + ((int64_t)channel + (int64_t)*(int *)(*(int64_t *)self + 0x30) * -9) * 4) + (int64_t)*(int *)(*(int64_t *)(self + 0x10) + 0x1c) * (int64_t)frame) * 4);
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_frameValue

// @f4 0x141fa7620
namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_getDynamicTolerance {
struct hkaBone;
class hkaAnimationBinding;
class hkaInterleavedUncompressedAnimation;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPredictiveCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        float m_staticTranslationTolerance;
        float m_staticRotationTolerance;
        float m_staticScaleTolerance;
        float m_staticFloatTolerance;
        float m_dynamicTranslationTolerance;
        float m_dynamicRotationTolerance;
        float m_dynamicScaleTolerance;
        float m_dynamicFloatTolerance;
    };

    class CompressionParams
    {
    public:
        float getDynamicTranslationTolerance(int track) const
        {
            const int paletteIndex = m_transformTrackToPaletteIndex.getSize() > track
                ? m_transformTrackToPaletteIndex[track] : 0;
            return m_palette[paletteIndex].m_dynamicTranslationTolerance;
        }

        float getDynamicRotationTolerance(int track) const
        {
            const int paletteIndex = m_transformTrackToPaletteIndex.getSize() > track
                ? m_transformTrackToPaletteIndex[track] : 0;
            return m_palette[paletteIndex].m_dynamicRotationTolerance;
        }

        float getDynamicScaleTolerance(int track) const
        {
            const int paletteIndex = m_transformTrackToPaletteIndex.getSize() > track
                ? m_transformTrackToPaletteIndex[track] : 0;
            return m_palette[paletteIndex].m_dynamicScaleTolerance;
        }

        float getDynamicFloatTolerance(int track) const
        {
            const int paletteIndex = m_floatTrackToPaletteIndex.getSize() > track
                ? m_floatTrackToPaletteIndex[track] : 0;
            return m_palette[paletteIndex].m_dynamicFloatTolerance;
        }

    private:
        hkArray<TrackCompressionParams> m_palette;
        hkArray<int> m_transformTrackToPaletteIndex;
        hkArray<int> m_floatTrackToPaletteIndex;
    };
};

class hkaPredictiveCompressedAnimationUtil
{
public:
    class Remapper
    {
    public:
        float getDynamicTolerance(int channel);

    private:
        const hkaSkeleton& m_skel;
        const hkaAnimationBinding& m_binding;
        const hkaInterleavedUncompressedAnimation& m_anim;
        const hkaPredictiveCompressedAnimation::CompressionParams& m_params;
        hkArray<int> m_transformTrackFromBone;
        hkArray<int> m_floatTrackFromSlot;
    };
};

// src: PC_PDB_2019 0x141fa7620
float hkaPredictiveCompressedAnimationUtil::Remapper::getDynamicTolerance(int channel)
{
    const int boneCount = m_skel.m_bones.getSize();
    if (channel < boneCount * 9) {
        const int component = channel % 9;
        const int track = m_transformTrackFromBone[channel / 9];
        if (component < 3)
            return m_params.getDynamicTranslationTolerance(track);
        if (component < 6)
            return m_params.getDynamicRotationTolerance(track);
        return m_params.getDynamicScaleTolerance(track);
    }

    const int track = m_floatTrackFromSlot.begin()[channel - static_cast<hkLong>(boneCount) * 9];
    return m_params.getDynamicFloatTolerance(track);
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_getDynamicTolerance

// @f4 0x141fa7720
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getDynamicTranslationTolerance {
struct DynamicTolerance
{
    uint8_t unknown000[0x10];
    float tolerance;
    uint8_t unknown014[0xC];
};

struct Params
{
    DynamicTolerance* entries;
    uint8_t unknown008[0x8];
    int32_t* indices;
    int32_t count;
};

float hkaPredictiveCompressedAnimation_CompressionParams_getDynamicTranslationTolerance(const Params* params, int index)
{
    return params->entries[params->count > index ? params->indices[index] : 0].tolerance;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getDynamicTranslationTolerance

// @f4 0x141fa7760
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getFloatTrackPaletteIndex {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkaPredictiveCompressedAnimation
{
public:
    class CompressionParams
    {
    public:
        unsigned int getFloatTrackPaletteIndex(int index) const;

        uint8_t unknown000[0x20];
        uint32_t* floatTrackPalette;
        int floatTrackPaletteSize;
    };
};

unsigned int hkaPredictiveCompressedAnimation::CompressionParams::getFloatTrackPaletteIndex(int index) const
{
    if (floatTrackPaletteSize > index)
        return floatTrackPalette[index];
    return 0;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getFloatTrackPaletteIndex

// @f4 0x141fa7780
namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_getOutputBonePos {
// addr: 0x141fa7780
// src: reasoned from disassembly

int32_t hkaPredictiveCompressedAnimationUtil_Remapper_getOutputBonePos(int32_t unused, int32_t value)
{
    int32_t q = value / 9;
    int32_t r = value % 9;
    return q * 12 + r / 3 + r;
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_getOutputBonePos

// @f4 0x141fa77c0
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getStaticFloatTolerance {
// One entry of the table the lookup reads; only the value at +0xC is known.
struct LookupEntry {
    int iUnknown00;
    int iUnknown04;
    int iUnknown08;
    float fValue;
    int iUnknown10;
    int iUnknown14;
    int iUnknown18;
    int iUnknown1C;
};

template <class T>
struct SimpleArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class IndexedValueTable {
public:
    float hkaPredictiveCompressedAnimation_CompressionParams_getStaticFloatTolerance(int aiIndex) const;

    SimpleArray<LookupEntry> m_entries;
    SimpleArray<LookupEntry> m_unknown10;
    SimpleArray<int> m_indices;
};

// Returns the value of the entry the index maps to, or of the first entry when the index is out of range.
float IndexedValueTable::hkaPredictiveCompressedAnimation_CompressionParams_getStaticFloatTolerance(int aiIndex) const {
    int iEntry = m_indices.m_size > aiIndex ? m_indices.m_data[aiIndex] : 0;
    return m_entries.m_data[iEntry].fValue;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getStaticFloatTolerance

// @f4 0x141fa7800
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getStaticRotationTolerance {
struct Element
{
    uint8_t unk00[4];
    float value04;
    uint8_t unk08[0x20 - 0x08];
};

struct Container
{
    Element* elements;
    uint8_t unk08[0x10 - 0x08];
    int32_t* indices;
    int32_t count;
};

float hkaPredictiveCompressedAnimation_CompressionParams_getStaticRotationTolerance(Container* container, int32_t index)
{
    int32_t elementIndex;
    if (container->count > index)
        elementIndex = container->indices[index];
    else
        elementIndex = 0;

    return container->elements[elementIndex].value04;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getStaticRotationTolerance

// @f4 0x141fa7840
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getStaticScaleTolerance {
struct Element
{
    uint8_t unk00[8];
    float value;
    uint8_t unk0C[0x20 - 0x0C];
};

struct Container
{
    Element* elements;
    uint8_t unk08[0x10 - 0x08];
    int32_t* indices;
    int32_t count;
};

float hkaPredictiveCompressedAnimation_CompressionParams_getStaticScaleTolerance(Container* container, int32_t index)
{
    int32_t elementIndex;
    if (container->count > index)
        elementIndex = container->indices[index];
    else
        elementIndex = 0;
    return container->elements[elementIndex].value;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getStaticScaleTolerance

// @f4 0x141fa7880
namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_getStaticTolerance {
// src: PC_PDB_2019 0x141fa7880

struct Anim {
    uint8_t unk00[0x30];
    int32_t m_numBones;
};

struct Entry {
    float t;
    float r;
    float s;
    float f;
    uint8_t unk10[0x10];
};

struct Palette {
    Entry* entries;
    uint8_t unk08[8];
    int32_t* boneIndices;
    int32_t numBones;
    uint8_t unk1C[4];
    int32_t* floatIndices;
    int32_t numFloats;
};

struct Remapper {
    const Anim* anim;
    uint8_t unk08[0x10];
    const Palette* palettes;
    const int32_t* boneMap;
    uint8_t unk28[8];
    const int32_t* floatMap;
};

float target(const Remapper* self, int32_t trackIdx) {
    int32_t numBones = self->anim->m_numBones;
    if (trackIdx < numBones * 9) {
        int32_t boneIdx = trackIdx / 9;
        int32_t sub = trackIdx % 9;
        int32_t bone = self->boneMap[boneIdx];
        if (sub < 3) {
            const Palette* pal = self->palettes;
            int32_t idx = (pal->numBones > bone) ? pal->boneIndices[bone] : 0;
            return pal->entries[idx].t;
        }
        if (sub < 6) {
            const Palette* pal = self->palettes;
            int32_t idx = (pal->numBones > bone) ? pal->boneIndices[bone] : 0;
            return pal->entries[idx].r;
        }
        const Palette* pal = self->palettes;
        int32_t idx = (pal->numBones > bone) ? pal->boneIndices[bone] : 0;
        return pal->entries[idx].s;
    } else {
        int32_t f = self->floatMap[trackIdx - numBones * 9];
        const Palette* pal = self->palettes;
        int32_t idx = (pal->numFloats > f) ? pal->floatIndices[f] : 0;
        return pal->entries[idx].f;
    }
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_getStaticTolerance

// @f4 0x141fa7990
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getStaticTranslationTolerance {
// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimation.h and
// hkaPredictiveCompressedAnimation.inl, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/hkContainerAllocators.h, Common/Base/Types/hkBaseTypes.h,
// Common/Base/Math/Header/hkMathHeaderAliases1.h

typedef float hkFloat32;
typedef hkFloat32 hkReal;
typedef unsigned int hkUint32;

struct hkContainerHeapAllocator;

template <typename T>
class hkArrayBase
{
public:
    const T& operator[](int i) const;
    int getSize() const;

protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
inline const T& hkArrayBase<T>::operator[](int i) const
{
    return m_data[i];
}

template <typename T>
inline int hkArrayBase<T>::getSize() const
{
    return m_size;
}

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
};

class hkaPredictiveCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        hkReal m_staticTranslationTolerance;
        hkReal m_staticRotationTolerance;
        hkReal m_staticScaleTolerance;
        hkReal m_staticFloatTolerance;
        hkReal m_dynamicTranslationTolerance;
        hkReal m_dynamicRotationTolerance;
        hkReal m_dynamicScaleTolerance;
        hkReal m_dynamicFloatTolerance;
    };

    struct CompressionParams
    {
        // src: PC_PDB_2019 0x141fa7990
        hkReal getStaticTranslationTolerance(int track) const;

        hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams> m_parameterPalette;
        hkArray<hkUint32> m_trackIndexToPaletteIndex;

    private:
        hkUint32 getTransformTrackPaletteIndex(int track) const;
    };
};

inline hkUint32 hkaPredictiveCompressedAnimation::CompressionParams::getTransformTrackPaletteIndex(int track) const
{
    if (m_trackIndexToPaletteIndex.getSize() > track)
    {
        return m_trackIndexToPaletteIndex[track];
    }
    else
    {
        return 0;
    }
}

// src: PC_PDB_2019 0x141fa7990 (function name)
// src: PDB 1.10.155 (parameter names)
hkReal hkaPredictiveCompressedAnimation::CompressionParams::getStaticTranslationTolerance(int track) const
{
    return m_parameterPalette[getTransformTrackPaletteIndex(track)].m_staticTranslationTolerance;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_getStaticTranslationTolerance

// @f4 0x141fa79d0
namespace ns_hkaPredictiveCompressedAnimationUtil_Range_getStorageClass {
// src: PC_PDB_2019 0x141fa79d0

namespace hkaPredictiveCompressedAnimation
{
    // Sample width a residual track is stored with.
    enum StorageClass
    {
        STORAGE_CLASS_8BIT,
        STORAGE_CLASS_16BIT,
        STORAGE_CLASS_32BIT
    };
}

class hkSimdFloat32
{
public:
    __m128 m_real;
};

namespace hkaPredictiveCompressedAnimationUtil
{
    class Range
    {
    public:
        hkaPredictiveCompressedAnimation::StorageClass getStorageClass(hkSimdFloat32 const& refValue);

        hkSimdFloat32 m_min;
        hkSimdFloat32 m_max;
        hkSimdFloat32 m_tolerance;
    };
}

__forceinline __m128 magnitude(__m128 const value)
{
    __m128i bits = _mm_castps_si128(value);
    bits = _mm_slli_epi32(bits, 1);
    return _mm_castsi128_ps(_mm_srli_epi32(bits, 1));
}

hkaPredictiveCompressedAnimation::StorageClass
hkaPredictiveCompressedAnimationUtil::Range::getStorageClass(hkSimdFloat32 const& refValue)
{
    __m128 const tol = m_tolerance.m_real;
    __m128 const span = _mm_sub_ps(m_max.m_real, m_min.m_real);
    __m128 const spanned = _mm_add_ps(tol, tol);

    if (_mm_ucomilt_ss(span, spanned))
    {
        __m128 const fromMax = _mm_sub_ps(m_max.m_real, refValue.m_real);
        __m128 const fromMin = _mm_sub_ps(m_min.m_real, refValue.m_real);
        __m128 const dist = _mm_max_ps(magnitude(fromMax), magnitude(fromMin));

        return _mm_ucomilt_ss(dist, tol)
            ? hkaPredictiveCompressedAnimation::STORAGE_CLASS_16BIT
            : hkaPredictiveCompressedAnimation::STORAGE_CLASS_8BIT;
    }

    return hkaPredictiveCompressedAnimation::STORAGE_CLASS_32BIT;
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_Range_getStorageClass

// @f4 0x141fa7a20
#pragma push_macro("g_vectorfConstants")
namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_getTransformChannel {
#define g_vectorfConstants g_vectorfConstants_2

class hkaPredictiveCompressedAnimationUtil {
public:
    class Remapper {
    public:
        static float getTransformChannel(const hkQsTransformf& transform, int channel);
    };
};

// src: PC_PDB_2019 0x141fa7a20
float hkaPredictiveCompressedAnimationUtil::Remapper::getTransformChannel(const hkQsTransformf& transform, int channel)
{
    switch (channel) {
    case 0:
    case 1:
    case 2:
        return transform.getTranslation()(channel);
    case 3:
    case 4:
    case 5: {
        const hkVector4f& rotation = transform.getRotation().getImag();
        hkVector4f hemisphere;
        hemisphere.setFlipSign(rotation, rotation.getComponent<3>().lessZero());
        hkVector4f absoluteRotation;
        absoluteRotation.setAbs(rotation);
        hkSimdFloat32 inverseLength;
        inverseLength.setReciprocal<HK_ACC_FULL, HK_DIV_SET_HIGH>(absoluteRotation.horizontalAdd<4>());
        hemisphere.mul(inverseLength);
        return hemisphere(channel - 3);
    }
    case 6:
    case 7:
    case 8:
        return transform.getScale()(channel - 6);
    default:
        return 0.0f;
    }
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_Remapper_getTransformChannel
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141fa7c00
namespace ns_hkArray_float_hkContainerHeapAllocator_optimizeCapacity {
extern void* hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_float_hkContainerHeapAllocator_optimizeCapacity(GrowableArray* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x141fa7c70
namespace ns_hkArray_short_hkContainerTempAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fa7c70
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<short, hkContainerTempAllocator>::pushBack(short const& e);
}   // namespace ns_hkArray_short_hkContainerTempAllocator_pushBack

// @f4 0x141fa7f10
namespace ns_hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_store {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
};

template <typename T, typename Allocator>
struct hkArray
{
    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        pushBackUnchecked(t);
    }
    void pushBackUnchecked(const T& t)
    {
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkaPredictiveCompressedAnimationUtil
{
    template <int N, typename T>
    class BitmapWriteIterator
    {
    private:
        void store();

        hkArray<T, hkContainerHeapAllocator>& m_data;   // 0x00
        T m_cache;                                      // 0x08
        int m_bitsCached;                               // 0x0c
    };
};

// src: PC_PDB_2019 0x141fa7f10
template <>
void hkaPredictiveCompressedAnimationUtil::BitmapWriteIterator<1, unsigned short>::store()
{
    m_data.pushBack(m_cache);
    m_cache = 0;
    m_bitsCached = 0;
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_store

// @f4 0x141fa7f70
namespace ns_hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_write {
// src: PC_PDB_2019 0x141fa7f70
// hkaPredictiveCompressedAnimationUtil::BitmapWriteIterator<1,unsigned short>::write

class hkMemoryAllocator;

// hkArray<unsigned short, hkContainerHeapAllocator> layout
struct hkArrayUShort {
    unsigned short* m_data;      // +0
    int m_size;                  // +8
    int m_capacityAndFlags;      // +12
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator&, void*, int);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// hkaPredictiveCompressedAnimationUtil::BitmapWriteIterator<1,unsigned short>
struct BitmapWriteIterator {
    hkArrayUShort& m_data;       // +0
    unsigned short m_cache;      // +8
    int m_bitsCached;            // +12
};

void hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_write(BitmapWriteIterator* self, unsigned short v)
{
    int bits = self->m_bitsCached;
    self->m_cache = (unsigned short)(self->m_cache | ((v & 1) << bits));
    self->m_bitsCached = bits + 1;
    if (self->m_bitsCached == 16) {
        hkArrayUShort& data = self->m_data;
        if (data.m_size == (data.m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &data, 2);
        }
        unsigned short* dst = data.m_data + data.m_size;
        __assume(dst != 0);
        *dst = self->m_cache;
        ++data.m_size;
        self->m_cache = 0;
        self->m_bitsCached = 0;
    }
}
}   // namespace ns_hkaPredictiveCompressedAnimationUtil_BitmapWriteIterator_write
