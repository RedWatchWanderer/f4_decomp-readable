// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fa9a60
namespace ns_hkaQuantizedAnimationBuilder_getRange_hkaQuantizedAnimationBuilder_Range_float_int_int {
class hkSimdFloat32 {
public:
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

class hkaQuantizedAnimationBuilder {
public:
    struct Range {
        hkSimdFloat32 m_minimum; // +0x00
        hkSimdFloat32 m_span;    // +0x10
    };

    static void getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut,
                         const float* base, int stride, int n);

    static void getRange(Range& rangeOut, const float* base, int stride, int n);
};

// src: PC_PDB_2019 0x141fa9a60
void hkaQuantizedAnimationBuilder::getRange(Range& rangeOut, const float* base, int stride, int n) {
    getRange(rangeOut.m_minimum, rangeOut.m_span, base, stride, n);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_getRange_hkaQuantizedAnimationBuilder_Range_float_int_int

// @f4 0x141fa9a90
namespace ns_hkaQuantizedAnimationBuilder_getRange_hkSimdFloat32_hkSimdFloat32_float_int_int {
// src: PC_PDB_2019 0x141fa9a90
extern __m128 g_vectorfConstants_33_m128_f32_0; // ( FLT_MAX x4)
extern __m128 g_vectorfConstants_38_m128_f32_0; // (-FLT_MAX x4)

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkaQuantizedAnimationBuilder
{
public:
    static void getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut, const float* base, int stride, int n);
};

void hkaQuantizedAnimationBuilder::getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut, const float* base, int stride, int n)
{
    __m128 minimum = g_vectorfConstants_33_m128_f32_0;
    __m128 maximum = g_vectorfConstants_38_m128_f32_0;
    for (int i = 0; i < n; i++)
    {
        __m128 v = _mm_load_ss(base);
        v = _mm_shuffle_ps(v, v, 0);
        minimum = _mm_min_ps(v, minimum);
        maximum = _mm_max_ps(v, maximum);
        base += stride;
    }
    minimumOut.m_real = minimum;
    spanOut.m_real = _mm_sub_ps(maximum, minimum);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_getRange_hkSimdFloat32_hkSimdFloat32_float_int_int

// @f4 0x141fa9af0
namespace ns_hkaQuantizedAnimationBuilder_identifyScalarElements {
class hkaQuantizedAnimationBuilder
{
public:
	struct Range
	{
		hkSimdFloat32 m_minimum;
		hkSimdFloat32 m_span;
	};
	struct StaticScalar
	{
		hkSimdFloat32 m_value;
		hkUint16 m_element;
	};
	struct DynamicScalar
	{
		hkSimdFloat32 m_minimum;
		hkSimdFloat32 m_span;
		hkUint16 m_track;
		hkUint16 m_element;
	};

	static void identifyScalarElements(hkUint16 trackElement, hkUint16 boneElement, const Range* rangeBase,
		const float* referenceBase, float tol, hkArray<StaticScalar, hkContainerHeapAllocator>& staticElementsOut,
		hkArray<DynamicScalar, hkContainerHeapAllocator>& dynamicElementsOut);
};

// src: PC_PDB_2019 0x141fa9af0
void hkaQuantizedAnimationBuilder::identifyScalarElements(hkUint16 trackElement, hkUint16 boneElement,
	const Range* rangeBase, const float* referenceBase, float tol,
	hkArray<StaticScalar, hkContainerHeapAllocator>& staticElementsOut,
	hkArray<DynamicScalar, hkContainerHeapAllocator>& dynamicElementsOut)
{
	const Range& range = rangeBase[trackElement];
	hkSimdFloat32 reference;
	if (referenceBase)
		reference.load<1>(&referenceBase[boneElement]);
	else
		reference.setZero();
	hkSimdFloat32 tolerance;
	tolerance.setFromFloat(tol);

	if (range.m_span <= tolerance + tolerance)
	{
		if (!referenceBase || range.m_minimum < reference - tolerance ||
			range.m_minimum + range.m_span > reference + tolerance)
		{
			StaticScalar s;
			s.m_value.setAddMul(range.m_minimum, range.m_span, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
			s.m_element = boneElement;
			staticElementsOut.pushBack(s);
		}
	}
	else
	{
		DynamicScalar d;
		d.m_minimum = range.m_minimum;
		d.m_span = range.m_span;
		d.m_element = boneElement;
		d.m_track = trackElement;
		dynamicElementsOut.pushBack(d);
	}
}
}   // namespace ns_hkaQuantizedAnimationBuilder_identifyScalarElements

// @f4 0x141fa9ef0
namespace ns_hkaQuantizedAnimationBuilder_align_u_int_int {
void hkaQuantizedAnimationBuilder_align_u_int_int(uint32_t *argument1,int argument2)
{
  *argument1 = argument2 + -1 + *argument1 & ~(argument2 - 1U);
  return;
}
}   // namespace ns_hkaQuantizedAnimationBuilder_align_u_int_int

// @f4 0x141fa9f10
namespace ns_hkaQuantizedAnimationBuilder_align_int {
// Havok 2014.1 hkaQuantizedAnimation.h
class hkaQuantizedAnimationBuilder
{
	public:
		void align( const int size );

		hkArray< hkUint8 >& m_data;
};

// src: PC_PDB_2019 0x141fa9f10
void hkaQuantizedAnimationBuilder::align( const int size )
{
	const int newSize = ( m_data.getSize() + size - 1 ) & ~( size - 1 );
	for ( int i = m_data.getSize(); i < newSize; i++ )
	{
		m_data.pushBack( 0 );
	}
}
}   // namespace ns_hkaQuantizedAnimationBuilder_align_int

// @f4 0x141fa9fa0
namespace ns_hkaQuantizedAnimationBuilder_appendData_void_int {
class hkaSkeleton;

// src: PC_PDB_2019 0x141fa9fa0
class hkaAnimation
{
public:
    enum AnimationType : int;
};

// src: PC_PDB_2019 0x141fa9fa0
class hkaQuantizedAnimationBuilder
{
public:
    void align(int size);
    void appendData(const void* data, int size);

private:
    hkArray<unsigned char, hkContainerHeapAllocator>& m_data;
    unsigned int& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

void hkString_memCpy(void* destination, const void* source, int size);

// src: PC_PDB_2019 0x141fa9fa0
void hkaQuantizedAnimationBuilder::appendData(const void* data, int size)
{
    align(size);
    m_data.setSize(m_data.getSize() + size);
    hkString_memCpy(m_data.end() - size, data, size);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendData_void_int
