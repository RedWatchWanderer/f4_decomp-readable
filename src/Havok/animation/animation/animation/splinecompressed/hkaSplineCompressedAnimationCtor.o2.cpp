// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ec7b80
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_ctor {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};


Object* hkaSplineCompressedAnimation_TrackCompressionParams_ctor(Object* apArg1)
{
    apArg1->mc = 0x3a83126f;
    apArg1->m8 = 0x3a83126f;
    apArg1->m4 = 0x3a83126f;
    apArg1->m0 = 0x3a83126f;
    apArg1->m14 = 0x30003;
    apArg1->m10 = 0x30003;
    apArg1->m18 = 0x1010101;
    return apArg1;
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_ctor

// @f4 0x141ec7bc0
namespace ns_hkaSplineCompressedAnimation_AnimationCompressionParams_ctor {
// src: PC_PDB_2019 0x141ec7bc0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

namespace hkaSplineCompressedAnimation {
class AnimationCompressionParams
{
public:
    AnimationCompressionParams();

    unsigned short m_maxFramesPerBlock;   // 00
    hkBool m_enableSampleSingleTracks;   // 02 hkBool
};
}


hkaSplineCompressedAnimation::AnimationCompressionParams::AnimationCompressionParams()
    : m_maxFramesPerBlock((unsigned short)0x100), m_enableSampleSingleTracks()
{
}
}   // namespace ns_hkaSplineCompressedAnimation_AnimationCompressionParams_ctor

// @f4 0x141ec7be0
namespace ns_hkaSplineCompressedAnimation_ctor_hkaInterleavedUncompressedAnimation {
extern "C" void* hkaSplineCompressedAnimation_vftable;
extern "C" void hkaAnimation_ctor_hkaAnimation(void* self, const void* other);
extern "C" void hkaSplineCompressedAnimation_TrackCompressionParams_ctor(void* self);
extern "C" void hkaSplineCompressedAnimation_AnimationCompressionParams_ctor(void* self);
extern "C" void hkaSplineCompressedAnimation_initialize(void* self, const void* anim, const void* trackParams, const void* animParams);

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }

    hkArray(int)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct TrackCompressionParams {
    uint8_t data[0x20];

    TrackCompressionParams()
    {
        hkaSplineCompressedAnimation_TrackCompressionParams_ctor(this);
    }
};

struct AnimationCompressionParams {
    uint8_t data[0x8];

    AnimationCompressionParams()
    {
        hkaSplineCompressedAnimation_AnimationCompressionParams_ctor(this);
    }
};

struct hkaAnimation {
    void* vftable;
    uint8_t pad8[0x50];

    hkaAnimation(const void* other)
    {
        hkaAnimation_ctor_hkaAnimation(this, other);
    }
};

struct hkaSplineCompressedAnimation : hkaAnimation {
    hkArray m_58;
    hkArray m_68;
    hkArray m_78;
    hkArray m_88;
    hkArray m_98;

    hkaSplineCompressedAnimation(const void* anim);
};

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const void* anim)
    : hkaAnimation(anim)
    , m_58((vftable = &hkaSplineCompressedAnimation_vftable, 0))
    , m_68()
    , m_78()
    , m_88()
    , m_98()
{
    TrackCompressionParams trackParams;
    AnimationCompressionParams animParams;
    hkaSplineCompressedAnimation_initialize(this, anim, &trackParams, &animParams);
}
}   // namespace ns_hkaSplineCompressedAnimation_ctor_hkaInterleavedUncompressedAnimation

// @f4 0x141ec7ca0
namespace ns_hkaSplineCompressedAnimation_ctor_hkaSplineCompressedAnimationCtor {
extern "C" unsigned char hkaSplineCompressedAnimation_vftable[];

struct hkArray {
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void init() {
        data = 0;
        size = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct hkaAnimation {
    void* vptr;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
};

struct hkaInterleavedUncompressedAnimation;

struct hkaSplineCompressedAnimation : public hkaAnimation {
    struct TrackCompressionParams;
    struct AnimationCompressionParams;

    hkArray a1;
    hkArray a2;
    hkArray a3;
    hkArray a4;
    hkArray a5;

    hkaSplineCompressedAnimation* ctor(const hkaInterleavedUncompressedAnimation& a, const TrackCompressionParams& b, const AnimationCompressionParams& c);
};

extern "C" void hkaAnimation_ctor_hkaAnimation(hkaAnimation* self, const hkaAnimation& other);
extern "C" void hkaSplineCompressedAnimation_initialize(hkaSplineCompressedAnimation* self, const hkaInterleavedUncompressedAnimation& a, const hkaSplineCompressedAnimation::TrackCompressionParams& b, const hkaSplineCompressedAnimation::AnimationCompressionParams& c);

struct hkaInterleavedUncompressedAnimation : public hkaAnimation {};

hkaSplineCompressedAnimation* hkaSplineCompressedAnimation::ctor(const hkaInterleavedUncompressedAnimation& a, const TrackCompressionParams& b, const AnimationCompressionParams& c)
{
    hkaAnimation_ctor_hkaAnimation(this, a);
    vptr = hkaSplineCompressedAnimation_vftable;
    a1.init();
    a2.init();
    a3.init();
    a4.init();
    a5.init();
    hkaSplineCompressedAnimation_initialize(this, a, b, c);
    return this;
}
}   // namespace ns_hkaSplineCompressedAnimation_ctor_hkaSplineCompressedAnimationCtor

// @f4 0x141ec7e40
namespace ns_hkaSplineCompressedAnimation_write8 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

Object2* hkaSplineCompressedAnimation_write8(unsigned char apArg1, Object* apArg2)
{
    if (apArg2->m8 == (apArg2->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg2, 1);
    }
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + (__int64)apArg2->m8);
    sub->m0 = apArg1;
    ++apArg2->m8;
    return sub;
}
}   // namespace ns_hkaSplineCompressedAnimation_write8

// @f4 0x141ec7e90
namespace ns_hkaSplineCompressedAnimation_write16 {
struct Object {
    uint16_t* data;
    uint32_t size;
};

void hkaSplineCompressedAnimation_writeZeros(int count);

void hkaSplineCompressedAnimation_write16(uint16_t value, Object* buffer)
{
    hkaSplineCompressedAnimation_writeZeros(2);
    int index = buffer->size - 2;
    *(uint16_t*)((char*)buffer->data + index) = value;
}
}   // namespace ns_hkaSplineCompressedAnimation_write16

// @f4 0x141ec7ed0
namespace ns_hkaSplineCompressedAnimation_writeReal {
typedef float hkReal;
typedef unsigned char hkUint8;

template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkaSplineCompressedAnimation {
private:
    static void writeZeros(int n, hkArray<hkUint8, hkContainerHeapAllocator>& data);
    static void writeReal(hkReal f, hkArray<hkUint8, hkContainerHeapAllocator>& data);
};

// src: PC_PDB_2019 0x141ec7ed0
void hkaSplineCompressedAnimation::writeReal(hkReal f, hkArray<hkUint8, hkContainerHeapAllocator>& data) {
    writeZeros(sizeof(hkReal), data);
    *reinterpret_cast<hkReal*>(&data[static_cast<int>(data.getSize() - sizeof(hkReal))]) = f;
}
}   // namespace ns_hkaSplineCompressedAnimation_writeReal

// @f4 0x141ec7f10
namespace ns_hkaSplineCompressedAnimation_writeZeros {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	private:
		static void writeZeros( int, hkArray< hkUint8 >& );
};

// src: PC_PDB_2019 0x141ec7f10
void hkaSplineCompressedAnimation::writeZeros( int n, hkArray< hkUint8 >& dataInOut )
{
	for ( int i = 0; i < n; i++ )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace ns_hkaSplineCompressedAnimation_writeZeros

// @f4 0x141ec7f70
namespace ns_hkaSplineCompressedAnimation_writeAlign {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	public:
		static void writeAlign( int, hkArray< hkUint8 >& );
};

// src: PC_PDB_2019 0x141ec7f70
void hkaSplineCompressedAnimation::writeAlign( int align, hkArray< hkUint8 >& dataInOut )
{
	while ( dataInOut.getSize() & ( align - 1 ) )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace ns_hkaSplineCompressedAnimation_writeAlign

// @f4 0x141ec7fe0
namespace ns_hkaSplineCompressedAnimation_writeAlignQuaternion {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	public:
		struct TrackCompressionParams
		{
			enum RotationQuantization
			{
				POLAR32 = 0,
				THREECOMP40 = 1,
				THREECOMP48 = 2,
				THREECOMP24 = 3,
				STRAIGHT16 = 4,
				UNCOMPRESSED = 5
			};
		};

	private:
		static void writeAlignQuaternion( TrackCompressionParams::RotationQuantization type, hkArray< hkUint8 >& );
};

// byte alignment mask per rotation quantization type (local table of writeAlignQuaternion)
extern "C" const int s_writeAlignQuaternion_mask[];

// src: PC_PDB_2019 0x141ec7fe0
void hkaSplineCompressedAnimation::writeAlignQuaternion( TrackCompressionParams::RotationQuantization type, hkArray< hkUint8 >& dataInOut )
{
	while ( dataInOut.getSize() & s_writeAlignQuaternion_mask[type] )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace ns_hkaSplineCompressedAnimation_writeAlignQuaternion
