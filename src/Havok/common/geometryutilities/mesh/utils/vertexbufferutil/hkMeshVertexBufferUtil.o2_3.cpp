// Functions of Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142002d60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMeshVertexBufferUtil_isBufferDataEqual_hkMeshVertexBufferUtil {
// src: hkMeshVertexBufferUtil::isBufferDataEqual(Buffer, Buffer, hkSimdRealParameter): shape per Havok 2014.1 SDK Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (enums) and PDB layouts (PC_PDB_2019 0x142002d60)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE = 0,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4,
        TYPE_LAST
    };
    enum ComponentUsage { USAGE_NONE = 0 };
    enum HintFlags { FLAG_READ = 1 };
    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;   // 0x0
        hkUint8 m_numValues;                         // 0x1
        hkEnum<ComponentUsage, hkUint8> m_usage;     // 0x2
        hkUint8 m_subUsage;                          // 0x3
        hkFlags<HintFlags, hkUint8> m_flags;         // 0x4
        hkUint8 m_pad[3];                            // 0x5
    };
};

struct hkMeshVertexBuffer
{
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;                           // 0x0
            int m_stride;                            // 0x8
            hkVertexFormat::Element m_element;       // 0xc
        };
    };
};

typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

extern const hkSimdFloat32 g_vectorfConstants_13_m128_f32_0;   // hkSimdReal_255

hkBool32 hkMeshVertexBufferUtil_isBufferDataEqual(const Buffer& bufferA, const Buffer& bufferB, const hkSimdFloat32& threshold)
{
    const hkVertexFormat::Element& eleA = bufferA.m_element;
    const hkVertexFormat::Element& eleB = bufferB.m_element;

    if (eleA.m_dataType != eleB.m_dataType ||
        eleA.m_numValues != eleB.m_numValues)
    {
        return hkFalse32;
    }

    const int numValues = eleA.m_numValues;
    switch (eleA.m_dataType)
    {
        case hkVertexFormat::TYPE_FLOAT32:
        {
            const hkFloat32* va = (const hkFloat32*)(bufferA.m_start);
            const hkFloat32* vb = (const hkFloat32*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                hkSimdReal vas; vas.load<1>(&va[j]);
                hkSimdReal vbs; vbs.load<1>(&vb[j]);
                hkSimdReal err; err.setAbs(vas - vbs);
                if (err.isGreaterEqual(threshold))
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_ARGB32:
        {
            const hkUint32* va = (const hkUint32*)(bufferA.m_start);
            const hkUint32* vb = (const hkUint32*)(bufferB.m_start);
            hkInt32 intThreshold; (threshold * g_vectorfConstants_13_m128_f32_0).storeSaturateInt32(&intThreshold);

            for (int j = 0; j < numValues; j++)
            {
                hkUint32 a = va[j];
                hkUint32 b = vb[j];

                if (a != b)
                {
                    if (threshold.isEqualZero())
                    {
                        return hkFalse32;
                    }

                    for (int i = 0; i < 4; i++)
                    {
                        hkInt32 diff = hkInt32(a & 0xff) - hkInt32(b & 0xff);
                        const hkInt32 mask = diff >> 31;
                        diff = (diff + mask) ^ mask;
                        if (diff > intThreshold)
                        {
                            return hkFalse32;
                        }
                        a = a >> 8;
                        b = b >> 8;
                    }
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT32:
        case hkVertexFormat::TYPE_UINT32:
        case hkVertexFormat::TYPE_UINT8_DWORD:
        {
            const hkUint32* va = (const hkUint32*)(bufferA.m_start);
            const hkUint32* vb = (const hkUint32*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT8:
        case hkVertexFormat::TYPE_UINT8:
        {
            const hkUint8* va = (const hkUint8*)(bufferA.m_start);
            const hkUint8* vb = (const hkUint8*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT16:
        case hkVertexFormat::TYPE_UINT16:
        {
            const hkUint16* va = (const hkUint16*)(bufferA.m_start);
            const hkUint16* vb = (const hkUint16*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_FLOAT16:
        {
            return hkFalse32;
        }
        default:
        {
            return hkFalse32;
        }
    }

    return 1;
}
}   // namespace ns_hkMeshVertexBufferUtil_isBufferDataEqual_hkMeshVertexBufferUtil
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142003ee0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMeshVertexBufferUtil_convertFloat32ToUint8 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (the members this file uses); private
// stand-ins until include/ has the types
struct hkVertexFormat
{
	enum ComponentType
	{
		TYPE_NONE = 0,
		TYPE_INT8,
		TYPE_UINT8,
		TYPE_INT16,
		TYPE_UINT16,
		TYPE_INT32,
		TYPE_UINT32,
		TYPE_UINT8_DWORD,
		TYPE_ARGB32,
		TYPE_FLOAT16,
		TYPE_FLOAT32,
		TYPE_VECTOR4,
		TYPE_LAST
	};

	enum ComponentUsage
	{
		USAGE_NONE = 0,
		USAGE_POSITION,
		USAGE_NORMAL,
		USAGE_COLOR,
		USAGE_TANGENT,
		USAGE_BINORMAL,
		USAGE_BLEND_MATRIX_INDEX,
		USAGE_BLEND_WEIGHTS,
		USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
		USAGE_TEX_COORD,
		USAGE_POINT_SIZE,
		USAGE_USER,
		USAGE_LAST
	};

	enum HintFlags
	{
		FLAG_READ = 1,
		FLAG_WRITE = 2,
		FLAG_DYNAMIC = 4,
		FLAG_NOT_SHARED = 8
	};

	struct Element
	{
		hkEnum<ComponentType, hkUint8> m_dataType;
		hkUint8 m_numValues;
		hkEnum<ComponentUsage, hkUint8> m_usage;
		hkUint8 m_subUsage;
		hkFlags<HintFlags, hkUint8> m_flags;
		hkUint8 m_pad[3];
	};
};

class hkMeshVertexBuffer
{
public:
	struct LockedVertices
	{
		struct Buffer
		{
			void* m_start;
			int m_stride;
			struct hkVertexFormat::Element m_element;
		};
	};
};

// src: Havok 2013.2.0 SDK, hkMeshVertexBufferUtil.cpp
// src: PDB 1.10.155 0x142003ee0 (the function's name and its parameters)
void hkMeshVertexBufferUtil_convertFloat32ToUint8(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices)
{
	const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
	const hkVertexFormat::Element& dstElement = dstBuffer.m_element;

	const int srcStride = srcBuffer.m_stride;
	const int dstStride = dstBuffer.m_stride;

	const hkUint8* srcV = (const hkUint8*)srcBuffer.m_start;
	hkUint8* dstV = (hkUint8*)dstBuffer.m_start;

	if (srcElement.m_numValues == dstElement.m_numValues)
	{
		const int numValues = srcElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			const hkFloat32* src = (const hkFloat32*)srcV;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				hkInt32 dstI32;
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
		}
		return;
	}

	if (srcElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS && dstElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED)
	{
		if (srcElement.m_numValues != dstElement.m_numValues - 1)
		{
			return;
		}
		const int numValues = dstElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			const hkFloat32* src = (const hkFloat32*)srcV;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				hkInt32 dstI32;
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
		}
		return;
	}

	if (srcElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED || dstElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS)
	{
		if (dstElement.m_numValues != srcElement.m_numValues - 1)
		{
			return;
		}
		const int numValues = dstElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			hkSimdReal sum;
			sum.setZero();
			const hkFloat32* src = (const hkFloat32*)srcV;
			hkInt32 dstI32;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				sum.add(v);
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
			(hkSimdReal::getConstant<HK_QUADREAL_255>() - sum).storeSaturateInt32(&dstI32);
			dstV[numValues] = hkUint8(dstI32);
		}
		return;
	}
}
}   // namespace ns_hkMeshVertexBufferUtil_convertFloat32ToUint8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142004230
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMeshVertexBufferUtil_convertFloat32ToVector4 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (the members this file uses); private
// stand-ins until include/ has the types
struct hkVertexFormat
{
	enum ComponentType
	{
		TYPE_NONE = 0,
		TYPE_INT8,
		TYPE_UINT8,
		TYPE_INT16,
		TYPE_UINT16,
		TYPE_INT32,
		TYPE_UINT32,
		TYPE_UINT8_DWORD,
		TYPE_ARGB32,
		TYPE_FLOAT16,
		TYPE_FLOAT32,
		TYPE_VECTOR4,
		TYPE_LAST
	};

	enum ComponentUsage
	{
		USAGE_NONE = 0,
		USAGE_POSITION,
		USAGE_NORMAL,
		USAGE_COLOR,
		USAGE_TANGENT,
		USAGE_BINORMAL,
		USAGE_BLEND_MATRIX_INDEX,
		USAGE_BLEND_WEIGHTS,
		USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
		USAGE_TEX_COORD,
		USAGE_POINT_SIZE,
		USAGE_USER,
		USAGE_LAST
	};

	enum HintFlags
	{
		FLAG_READ = 1,
		FLAG_WRITE = 2,
		FLAG_DYNAMIC = 4,
		FLAG_NOT_SHARED = 8
	};

	struct Element
	{
		hkEnum<ComponentType, hkUint8> m_dataType;
		hkUint8 m_numValues;
		hkEnum<ComponentUsage, hkUint8> m_usage;
		hkUint8 m_subUsage;
		hkFlags<HintFlags, hkUint8> m_flags;
		hkUint8 m_pad[3];
	};
};

class hkMeshVertexBuffer
{
public:
	struct LockedVertices
	{
		struct Buffer
		{
			void* m_start;
			int m_stride;
			struct hkVertexFormat::Element m_element;
		};
	};
};

// src: Havok 2013.2.0 SDK, hkMeshVertexBufferUtil.cpp
// src: PDB 1.10.155 0x142004230 (the function's name and its parameters)
void hkMeshVertexBufferUtil_convertFloat32ToVector4(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices)
{
	const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
	const hkVertexFormat::Element& dstElement = dstBuffer.m_element;

	if (srcElement.m_numValues != 3 ||
		dstElement.m_numValues != 1 ||
		srcElement.m_dataType != hkVertexFormat::TYPE_FLOAT32 ||
		dstElement.m_dataType != hkVertexFormat::TYPE_VECTOR4)
	{
		return;
	}

	hkFloat32* dstV = (hkFloat32*)dstBuffer.m_start;
	const hkFloat32* srcV = (const hkFloat32*)srcBuffer.m_start;

	const int srcStride = srcBuffer.m_stride / sizeof(hkFloat32);
	const int dstStride = dstBuffer.m_stride / sizeof(hkFloat32);

	for (int i = 0; i < numVertices; i++)
	{
		dstV[0] = srcV[0];
		dstV[1] = srcV[1];
		dstV[2] = srcV[2];
		dstV[3] = 0;

		srcV += srcStride;
		dstV += dstStride;
	}
}
}   // namespace ns_hkMeshVertexBufferUtil_convertFloat32ToVector4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
