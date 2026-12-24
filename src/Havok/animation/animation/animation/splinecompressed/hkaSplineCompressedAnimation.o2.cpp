// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec5450
namespace ns_hkaSplineCompressedAnimation_getSizeInBytes {
int64_t hkaSplineCompressedAnimation_getSizeInBytes(int64_t argument1)
{
  return (uint64_t)*(uint32_t *)(argument1 + 0xa0) +
         (uint64_t)
         (uint32_t)(*(int *)(argument1 + 0x90) + *(int *)(argument1 + 0x80) + *(int *)(argument1 + 0x60)) * 4
         + 0xb0;
}
}   // namespace ns_hkaSplineCompressedAnimation_getSizeInBytes

// @f4 0x141ec55f0
namespace ns_hkaSplineCompressedAnimation_readKnots {
class hkaSplineCompressedAnimation
{
private:
	static inline hkUint8 read8(const hkUint8* __restrict & dataInOut)
	{
		hkUint8 v = *dataInOut;
		dataInOut += 1;
		return v;
	}

	static inline hkUint16 read16(const hkUint8* __restrict & dataInOut)
	{
		hkUint16 v = *reinterpret_cast<const hkUint16*>(dataInOut);
		dataInOut += 2;
		return v;
	}

	// Binary search for the knot span containing u in the quantized knot vector U[0..n+p+1].
	static inline int findSpan(int n, int p, hkUint8 u, const hkUint8* U)
	{
		if (u >= U[n + 1]) return n;
		if (u <= U[0]) return p;

		int low = p;
		int high = n + 1;
		int mid = (low + high) / 2;
		while (u < U[mid] || u >= U[mid + 1])
		{
			if (u < U[mid]) high = mid;
			else low = mid;
			mid = (low + high) / 2;
		}
		return mid;
	}

	static int readKnots(const hkUint8* __restrict & dataInOut, int* __restrict _n, int* __restrict _p, hkUint8 quantizedTime, hkReal frameDuration, hkReal* __restrict U);
};

// src: PC_PDB_2019 0x141ec55f0
int hkaSplineCompressedAnimation::readKnots(const hkUint8* __restrict & dataInOut, int* __restrict _n, int* __restrict _p, hkUint8 quantizedTime, hkReal frameDuration, hkReal* __restrict U)
{
	int n = read16(dataInOut);
	int p = read8(dataInOut);
	int m = n + p + 1;

	int span = findSpan(n, p, quantizedTime, dataInOut);

	hkSimdFloat32 d;
	d.setFromFloat(frameDuration);

	int i = 0;
	for (; i < 2 * p - 3; i += 4)
	{
		hkIntVector v;
		v.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&dataInOut[span - p + 1 + i]));
		v.setSplit8To32(v);
		hkVector4f vf;
		v.convertS32ToF32(vf);
		vf.mul(d);
		vf.store<4>(&U[i]);
	}
	for (; i < 2 * p; ++i)
	{
		hkSimdFloat32 f;
		f.setFromUint8(dataInOut[span - p + 1 + i]);
		f.mul(d);
		f.store<1>(&U[i]);
	}

	*_p = p;
	*_n = n;
	dataInOut += m + 1;
	return span;
}
}   // namespace ns_hkaSplineCompressedAnimation_readKnots

// @f4 0x141ec5930
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaSplineCompressedAnimation_evaluateSimple1 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
// The shared reciprocal helper reads the float-two vector at this address.
class hkaSplineCompressedAnimation {static void evaluateSimple1(float,int,float const*,hkVector4f const*,hkVector4f&);};
// src: PC_PDB_2019 0x141ec5930
void hkaSplineCompressedAnimation::evaluateSimple1(float uR,int,float const* U,hkVector4f const* P,hkVector4f& out){hkVector4f knots;knots.load<2,HK_IO_NATIVE_ALIGNED>(U);hkSimdFloat32 u=hkSimdFloat32::fromFloat(uR);hkSimdFloat32 left=u-knots.getComponent<0>();hkSimdFloat32 right=knots.getComponent<1>()-u;hkSimdFloat32 width=right+left;hkSimdFloat32 alpha;alpha.setDiv(left,width);out.setInterpolate(P[0],P[1],alpha);}
}   // namespace ns_hkaSplineCompressedAnimation_evaluateSimple1
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ec6620
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_1 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion40(const hkUint8* __restrict in, hkQuaternionf* __restrict out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<1>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        hkaSignedQuaternion::unpackSignedQuaternion40(dataInOut, &out);
        dataInOut += 5;
    } else {
        out.setIdentity();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_1

// @f4 0x141ec6790
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_2 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion48(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void sampleRotation(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::sampleRotation(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<2>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        dataInOut = reinterpret_cast<const hkUint8*>((reinterpret_cast<hkUlong>(dataInOut) + 1) & ~(hkUlong)1);
        hkaSignedQuaternion::unpackSignedQuaternion48(dataInOut, &out);
        dataInOut += 6;
    } else {
        out.setIdentity();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_2

// @f4 0x141ec6900
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_3 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion24(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<3>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        hkaSignedQuaternion::unpackSignedQuaternion24(dataInOut, &out);
        dataInOut += 3;
    } else {
        out.setIdentity();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_3

// @f4 0x141ec6a70
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_4 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion16(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const {
    if (flags & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, mask, u, U);
        int deg = p;
        readPackedQuaternions<4>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u2, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u2, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u2, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (flags & 0x0f) {
        dataInOut = reinterpret_cast<const hkUint8*>((reinterpret_cast<hkUlong>(dataInOut) + 1) & ~(hkUlong)1);
        hkaSignedQuaternion::unpackSignedQuaternion16(dataInOut, &out);
        dataInOut += 2;
    } else {
        out.setIdentity();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_4

// @f4 0x141ec6be0
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_5 {
// src: PC_PDB_2019 0x141ec6be0

extern "C" const __m128 g_vectorfConstants_32_m128_f32_0;   // identity quaternion {0,0,0,1}

class hkaSignedQuaternion
{
public:
    static void __cdecl unpackSignedQuaternion128(const unsigned char* data, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation
{
private:
    template <int N>
    void __cdecl readNURBSQuaternion(const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime, float frameDuration, float u,
        unsigned char mask, hkQuaternionf& out) const;

    static int __cdecl readKnots(const unsigned char* __restrict& dataInOut,
        int* __restrict n, int* __restrict numKnots, unsigned char quantizedTime,
        float frameDuration, float* __restrict U);

    template <int N>
    void __cdecl readPackedQuaternions(const unsigned char* __restrict& dataInOut,
        int n, int numKnots, int packed, hkQuaternionf* __restrict P) const;

    static void __cdecl evaluateSimple1(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple2(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple3(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
};

template <>
void hkaSplineCompressedAnimation::readNURBSQuaternion<5>(const unsigned char* __restrict& dataInOut,
    unsigned char quantizedTime, float frameDuration, float u,
    unsigned char mask, hkQuaternionf& out) const
{
    if ((mask & 0xf0) != 0)
    {
        hkVector4f U[2];
        int n;
        int numKnots;
        hkQuaternionf P[3 + 1];

        int packed = readKnots(dataInOut, &n, &numKnots, quantizedTime, frameDuration, reinterpret_cast<float*>(U));
        int k = numKnots;
        readPackedQuaternions<5>(dataInOut, n, numKnots, packed, P);

        switch (k)
        {
        case 1:
            evaluateSimple1(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    }
    else if ((mask & 0x0f) != 0)
    {
        dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<unsigned long long>(dataInOut) + 3) & ~3ULL);
        hkaSignedQuaternion::unpackSignedQuaternion128(dataInOut, &out);
        dataInOut += 16;
    }
    else
    {
        out.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_5

// @f4 0x141ec6ec0
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_1 {
struct SourceElement
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BufferState
{
    uint8_t* data;
};

void hkaSignedQuaternion_unpackSignedQuaternion40(uint8_t* destination, SourceElement* source);

void hkaSplineCompressedAnimation_readPackedQuaternions_1(void* unused, BufferState* state, int32_t index, int32_t count, int32_t offset, SourceElement* source)
{
    if (count >= 0)
    {
        SourceElement* current = source;
        int64_t byteOffset = (offset - count) * 5;
        uint64_t remaining = (uint32_t)count + 1;
        do
        {
            hkaSignedQuaternion_unpackSignedQuaternion40(state->data + byteOffset, current);
            byteOffset += 5;
            ++current;
        } while (--remaining != 0);
    }
    ++index;
    state->data += index * 5;
}
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_1

// @f4 0x141ec6f50
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_2 {
class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion48(const unsigned char* in, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    char pad[56];
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec6f50
template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<2>(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    dataInOut = (const unsigned char*)(((uintptr_t)dataInOut + 1) & ~(uintptr_t)1);
    if (p >= 0)
    {
        for (int i = 0; i <= p; i++)
            hkaSignedQuaternion::unpackSignedQuaternion48(dataInOut + (span - p + i) * 6, &P[i]);
    }
    dataInOut += (n + 1) * 6;
}
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_2

// @f4 0x141ec6ff0
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_3 {
class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion24(const unsigned char* in, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    char pad[56];
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec6ff0
template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<3>(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    if (p >= 0)
    {
        for (int i = 0; i <= p; i++)
            hkaSignedQuaternion::unpackSignedQuaternion24(dataInOut + (span - p + i) * 3, &P[i]);
    }
    dataInOut += (n + 1) * 3;
}
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_3
