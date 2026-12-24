// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>

// @f4 0x141f5dab0
namespace ns_hkMemoryMeshVertexBuffer_ctor {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    unsigned int m_memSizeAndRefCount;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
};

class hkVertexFormat
{
public:
    hkVertexFormat() throw();
    char data[0x104];
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }
    char m_bool;
};

template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMemoryMeshVertexBuffer();

    hkVertexFormat m_format;                // 0x10
    int m_elementOffsets[32];               // 0x114
    hkArray<unsigned char> m_memory;        // 0x198
    int m_vertexStride;                     // 0x1a8
    hkBool m_locked;                          // 0x1ac
    int m_numVertices;                      // 0x1b0
    hkBool m_isBigEndian;                     // 0x1b4
    hkBool m_isSharable;                      // 0x1b5
};

// src: PC_PDB_2019 0x141f5dab0
hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer()
    : m_locked(false), m_numVertices(0), m_isBigEndian(false), m_isSharable(true)
{
    m_vertexStride = 0;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_ctor

// @f4 0x141f5dbb0
namespace ns_hkMemoryMeshVertexBuffer_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x190];
    void* m198; // +0x198
    int m1a0; // +0x1a0
    int m1a4; // +0x1a4
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkMemoryMeshVertexBuffer_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkMemoryMeshVertexBuffer_dtor(Object* apArg1)
{
    apArg1->m0 = hkMemoryMeshVertexBuffer_vftable;
    int value = (&apArg1->m1a4)[0];
    apArg1->m1a0 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m198, value & 0x3fffffff);
    }
    apArg1->m198 = 0;
    apArg1->m1a4 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_dtor

// @f4 0x141f5dc30
namespace ns_hkMemoryMeshVertexBuffer_lock {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac; // +0x1ac
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

void hkMemoryMeshVertexBuffer_getLockedVertices(Object*, int, int, void*);

int hkMemoryMeshVertexBuffer_lock(Object* apArg1, Object2* apArg2, void* apArg3)
{
    if (apArg1->m1ac != 0)
    {
        return 0;
    }
    hkMemoryMeshVertexBuffer_getLockedVertices(apArg1, apArg2->m0, apArg2->m4, apArg3);
    apArg1->m1ac = 1;
    return 1;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_lock

// @f4 0x141f5dc70
namespace ns_hkMemoryMeshVertexBuffer_partialLock {
struct hkVertexFormat
{
	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint32 m_flags;
	};

	Element m_elements[32];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
	enum LockResult
	{
		RESULT_FAILURE = 0,
		RESULT_OK = 1
	};

	struct LockInput
	{
		int m_startVertex;
		int m_numVertices;
		hkBool m_noWait;
		hkBool m_contiguousAccess;
		int m_lockFlags;
	};

	struct PartialLockInput
	{
		int m_numLockFlags;
		int m_elementIndices[32];
		hkUint8 m_lockFlags[32];
	};

	struct LockedVertices
	{
		struct Buffer
		{
			void* m_start;
			int m_stride;
			hkVertexFormat::Element m_element;
		};

		Buffer m_buffers[32];
		int m_numBuffers;
		int m_numVertices;
		hkBool m_isInterleaved;
	};

	virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput,
	                               LockedVertices& lockedOut) = 0;
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
	virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput,
	                               LockedVertices& lockedOut);

private:
	hkVertexFormat m_format;
	int m_elementOffsets[32];
	hkArray<hkUint8, hkContainerHeapAllocator> m_memory;
	int m_vertexStride;
	hkBool m_locked;
	int m_numVertices;
	hkBool m_isBigEndian;
	hkBool m_isSharable;
};

// src: PC_PDB_2019 0x141f5dc70
hkMeshVertexBuffer::LockResult hkMemoryMeshVertexBuffer::partialLock(const LockInput& input,
                                                                     const PartialLockInput& partialInput,
                                                                     LockedVertices& lockedOut)
{
	if (m_locked)
	{
		return RESULT_FAILURE;
	}

	int numVertices = input.m_numVertices;
	if (numVertices < 0)
	{
		numVertices = m_numVertices - input.m_startVertex;
	}

	hkUint8* base = m_memory.begin() + m_vertexStride * input.m_startVertex;
	lockedOut.m_isInterleaved = true;
	lockedOut.m_numVertices = numVertices;
	int numBuffers = partialInput.m_numLockFlags;
	lockedOut.m_numBuffers = numBuffers;

	for (int i = 0; i < numBuffers; ++i)
	{
		int idx = partialInput.m_elementIndices[i];
		LockedVertices::Buffer& buf = lockedOut.m_buffers[i];
		buf.m_start = base + m_elementOffsets[idx];
		buf.m_stride = m_vertexStride;
		buf.m_element = m_format.m_elements[idx];
	}

	m_locked = true;
	return RESULT_OK;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_partialLock

// @f4 0x141f5dd30
namespace ns_hkMemoryMeshVertexBuffer_getElementVectorArray {
// Result of an operation that can fail.
struct hkResult
{
    hkResult() {}
    ~hkResult() {}

    unsigned char m_result;   // 0x00
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

// Helpers that read and write vertex arrays.
class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                          int elementIndex, float* data);
};

// Vertex buffer held in main memory.
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                       int elementIndex, const float* data);
};

// src: PC_PDB_2019 0x141f5dd30
void hkMemoryMeshVertexBuffer::setElementVectorArray(
    const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const float* data)
{
    hkMeshVertexBufferUtil::getElementVectorArray(lockedVertices, elementIndex, const_cast<float*>(data));
}
}   // namespace ns_hkMemoryMeshVertexBuffer_getElementVectorArray

// @f4 0x141f5dd50
namespace ns_hkMemoryMeshVertexBuffer_setElementVectorArray {
// src: PC_PDB_2019 0x141f5dd50
// Forwards to the shared vertex-buffer utility; the returned hkResult is ignored.

namespace hkMeshVertexBuffer
{
    struct LockedVertices
    {
        int m_numBuffers;
        int m_numVertices;
    };
}

struct hkResult
{
    enum Result
    {
        HK_FAILURE = 0,
        HK_SUCCESS = 1
    };

    Result m_result;

    hkResult() : m_result(HK_SUCCESS) {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}
};

struct hkMeshVertexBufferUtil
{
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                          int elementIndex, const float* data);
};

class hkMemoryMeshVertexBuffer
{
public:
    void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                       int elementIndex, const float* data);
};

void hkMemoryMeshVertexBuffer::setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                             int elementIndex, const float* data)
{
    hkMeshVertexBufferUtil::setElementVectorArray(lockedVertices, elementIndex, data);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_setElementVectorArray

// @f4 0x141f5dd70
namespace ns_hkMemoryMeshVertexBuffer_getElementIntArray {
// Result of an operation that can fail.
struct hkResult
{
    hkResult() {}
    ~hkResult() {}

    unsigned char m_result;   // 0x00
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

// Helpers that read and write vertex arrays.
class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                       int elementIndex, int* data);
};

// Vertex buffer held in main memory.
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual void setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                    int elementIndex, const int* data);
};

// src: PC_PDB_2019 0x141f5dd70
void hkMemoryMeshVertexBuffer::setElementIntArray(
    const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data)
{
    hkMeshVertexBufferUtil::getElementIntArray(lockedVertices, elementIndex, const_cast<int*>(data));
}
}   // namespace ns_hkMemoryMeshVertexBuffer_getElementIntArray

// @f4 0x141f5dd90
namespace ns_hkMemoryMeshVertexBuffer_setElementIntArray {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data);
};

class hkMemoryMeshVertexBuffer
{
public:
    void setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data);
};

// src: PC_PDB_2019 0x141f5dd90
void hkMemoryMeshVertexBuffer::setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data)
{
    hkMeshVertexBufferUtil::setElementIntArray(lockedVertices, elementIndex, data);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_setElementIntArray

// @f4 0x141f5ddb0
namespace ns_hkMemoryMeshVertexBuffer_unlock {
struct Object;

struct Object
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac; // +0x1ac
};


void hkMemoryMeshVertexBuffer_unlock(Object* apArg1)
{
    apArg1->m1ac = 0;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_unlock

// @f4 0x141f5de90
namespace ns_hkMemoryMeshVertexBuffer_getLockedVerticesBuffer {
void hkMemoryMeshVertexBuffer_getLockedVerticesBuffer(int64_t argument1,int argument2,int64_t *argument3)
{
  *argument3 = (int64_t)*(int *)(argument1 + 0x114 + (int64_t)argument2 * 4) +
             *(int64_t *)(argument1 + 0x198);
  *(uint32_t *)(argument3 + 1) = *(uint32_t *)(argument1 + 0x1a8);
  *(uint64_t *)((int64_t)argument3 + 0xc) = *(uint64_t *)(argument1 + 0x10 + (int64_t)argument2 * 8)
  ;
  return;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_getLockedVerticesBuffer

// @f4 0x141f5dec0
namespace ns_hkMemoryMeshVertexBuffer_getLockedVertices {
struct Element { unsigned char unk00[8]; };
struct hkVertexFormat
{
    Element m_elements[32];
    int m_numElements;
};
struct hkMeshVertexBuffer
{
    struct LockedVertices
    {
        struct Buffer
        {
            const char* m_start;
            int m_strideInBytes;
            Element m_element;
        };
        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
    };
};
class hkMemoryMeshVertexBuffer
{
public:
    void* vtbl;
    char unk08[8];
    hkVertexFormat m_format;
    int m_elementOffsets[32];
    char unk194[4];
    char* m_memory;
    char unk1a0[8];
    int m_vertexStride;
    char unk1ac[4];
    int m_numVertices;
    void hkMemoryMeshVertexBuffer_getLockedVertices(int startVertex, int numVertices, hkMeshVertexBuffer::LockedVertices& lockedVerticesOut);
};
// src: PC_PDB_2019 0x141f5dec0
void hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer_getLockedVertices(int startVertex, int numVertices, hkMeshVertexBuffer::LockedVertices& lockedVerticesOut)
{
    if (numVertices < 0)
        numVertices = m_numVertices - startVertex;
    const char* base = m_memory + m_vertexStride * startVertex;
    lockedVerticesOut.m_isInterleaved = true;
    lockedVerticesOut.m_numVertices = numVertices;
    int n = m_format.m_numElements;
    lockedVerticesOut.m_numBuffers = n;
    for (int i = 0; i < n; i++)
    {
        hkMeshVertexBuffer::LockedVertices::Buffer& b = lockedVerticesOut.m_buffers[i];
        b.m_start = base + m_elementOffsets[i];
        b.m_strideInBytes = m_vertexStride;
        b.m_element = m_format.m_elements[i];
    }
}
}   // namespace ns_hkMemoryMeshVertexBuffer_getLockedVertices

// @f4 0x141f5df60
namespace ns_hkMemoryMeshVertexBuffer_setVertexFormat {
extern void hkVertexFormat_operator_assign(uint64_t);
extern uint64_t hkVertexFormat_calculateSharingType(uint64_t);
extern uint64_t hkMemoryMeshVertexBuffer_calculateElementOffsets(uint64_t, uint64_t);

void hkMemoryMeshVertexBuffer_setVertexFormat(int64_t argument1,uint64_t argument2)
{
  uint32_t value1;
  int value2;

  hkVertexFormat_operator_assign((uint64_t)(argument1 + 0x10));
  *(uint32_t *)(argument1 + 0x1b0) = 0;
  value1 = (uint32_t)hkMemoryMeshVertexBuffer_calculateElementOffsets((uint64_t)(argument2), (uint64_t)(argument1 + 0x114));
  *(uint32_t *)(argument1 + 0x1a8) = value1;
  value2 = (int)hkVertexFormat_calculateSharingType((uint64_t)(argument2));
  *(bool *)(argument1 + 0x1b5) = value2 == 0;
  return;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_setVertexFormat

// @f4 0x141f5dfc0
namespace ns_hkMemoryMeshVertexBuffer_setNumVerticesAndZero {
// Havok 2014.1: hkMeshVertexBuffer.h

struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint8 m_flags;
		hkUint8 m_pad[3];
	};

	hkVertexFormat();
	hkVertexFormat(const hkVertexFormat& rhs);

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices;
		struct LockInput;
		struct PartialLockInput;
		enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };

		hkMeshVertexBuffer() {}

		virtual hkMeshVertexBuffer* clone() = 0;
		virtual bool isSharable() = 0;
		virtual void getVertexFormat( hkVertexFormat& formatOut ) = 0;
		virtual int getNumVertices() = 0;
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut ) = 0;
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
		virtual void unlock( const LockedVertices& lockedVertices ) = 0;
};

// Havok 2014.1: hkMemoryMeshVertexBuffer.h
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
	public:
		hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);
		virtual ~hkMemoryMeshVertexBuffer();

		void setNumVerticesAndZero(int numVertices);


		virtual void getVertexFormat( hkVertexFormat& formatOut );
		virtual int getNumVertices() { return m_numVertices; }
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut );
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut);
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData);
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData);
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData);
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData);
		virtual void unlock( const LockedVertices& lockedVertices );
		virtual hkMeshVertexBuffer* clone();
		virtual bool isSharable() { return m_isSharable; }

	protected:
		struct hkVertexFormat m_format;
		int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
		hkArray<hkUint8> m_memory;
		int m_vertexStride;
		hkBool m_locked;
		int m_numVertices;
		hkBool m_isBigEndian;
		hkBool m_isSharable;
};

// src: PC_PDB_2019 0x141f5dfc0
void hkMemoryMeshVertexBuffer::setNumVerticesAndZero(int numVertices)
{
	const int size = m_vertexStride * numVertices;
	const int alignedSize = (size + 15) & ~15;
	m_memory.setSize(alignedSize);
	hkString::memClear16(m_memory.begin(), alignedSize >> 4);
	m_numVertices = numVertices;
	m_memory.setSizeUnchecked(size);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_setNumVerticesAndZero

// @f4 0x141f5e0b0
namespace ns_hkMemoryMeshVertexBuffer_calculateElementOffsets {
typedef unsigned char hkUint8;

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

    struct Element
    {
        hkUint8 m_dataType;
        hkUint8 m_numValues;
        hkUint8 m_usage;
        hkUint8 m_subUsage;
        hkUint8 m_flags;
        hkUint8 m_pad[3];
    };

    enum { MAX_ELEMENTS = 32 };

    Element m_elements[MAX_ELEMENTS];
    int m_numElements;
};

// Size in bytes of one value of each component type.
extern const hkUint8 hkVertexFormat_s_dataTypeToSize[];

class hkMemoryMeshVertexBuffer
{
public:
    static int calculateElementOffsets(const hkVertexFormat& format, int offsets[]);
};

// src: PC_PDB_2019 0x141f5e0b0
int hkMemoryMeshVertexBuffer::calculateElementOffsets(const hkVertexFormat& format, int offsets[])
{
    const int numElements = format.m_numElements;
    int offset = 0;
    int maxAlign = 4;

    // Vector4 elements go first so they stay 16-byte aligned
    for (int i = 0; i < numElements; i++)
    {
        const hkVertexFormat::Element& ele = format.m_elements[i];
        if (ele.m_dataType == hkVertexFormat::TYPE_VECTOR4)
        {
            offsets[i] = offset;
            maxAlign = 16;
            offset += 16 * ele.m_numValues;
        }
    }

    for (int i = 0; i < numElements; i++)
    {
        const hkVertexFormat::Element& ele = format.m_elements[i];
        if (ele.m_dataType != hkVertexFormat::TYPE_VECTOR4)
        {
            offsets[i] = offset;
            int size;
            if (ele.m_dataType == hkVertexFormat::TYPE_ARGB32)
            {
                size = 4;
            }
            else
            {
                size = hkVertexFormat_s_dataTypeToSize[ele.m_dataType] * ele.m_numValues;
            }
            offset = (offset + size + 3) & ~3;
        }
    }

    return (offset + maxAlign - 1) & ~(maxAlign - 1);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_calculateElementOffsets

// @f4 0x141f5e170
namespace ns_hkMemoryMeshVertexBuffer_calculateElementOffset {
extern const unsigned char hkVertexFormat_s_dataTypeToSize[];
struct hkVertexFormat
{
    struct Element
    {
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char unk04[4];
    };
    Element m_elements[32];
    int m_numElements;
};
class hkMemoryMeshVertexBuffer
{
public:
    static int calculateElementOffset(const hkVertexFormat& format, unsigned char usage, int subUsage);
};
// src: PC_PDB_2019 0x141f5e170
int hkMemoryMeshVertexBuffer::calculateElementOffset(const hkVertexFormat& format, unsigned char usage, int subUsage)
{
    int offset = 0;
    int n = format.m_numElements;
    for (int i = 0; i < n; i++)
    {
        const hkVertexFormat::Element& e = format.m_elements[i];
        if (e.m_usage == usage && e.m_subUsage == subUsage)
            return offset;
        if (e.m_dataType == 0xb)
            offset += e.m_numValues << 4;
    }
    for (int i = 0; i < n; i++)
    {
        const hkVertexFormat::Element& e = format.m_elements[i];
        if (e.m_usage == usage && e.m_subUsage == subUsage)
            return offset;
        int size;
        if (e.m_dataType == 0xb)
            continue;
        if (e.m_dataType == 8)
            size = 4;
        else
            size = hkVertexFormat_s_dataTypeToSize[e.m_dataType] * e.m_numValues;
        offset = (offset + size + 3) & ~3;
    }
    return -1;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_calculateElementOffset

// @f4 0x141f5e250
namespace ns_hkMemoryMeshVertexBuffer_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1ac];
    unsigned char m1b4; // +0x1b4
};

extern unsigned char hkMemoryMeshVertexBuffer_vftable[];
void hkMemoryMeshVertexBuffer_handleEndian(Object*, int);

void* hkMemoryMeshVertexBuffer_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkMemoryMeshVertexBuffer_vftable;
    if (apArg2 != 0)
    {
        if (apArg1->m1b4 != 0)
        {
            hkMemoryMeshVertexBuffer_handleEndian(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f5e290
namespace ns_hkMemoryMeshVertexBuffer_handleEndian {
// src: PC_PDB_2019 0x141f5e290
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshVertexBuffer.cpp

class hkVertexFormat
{
public:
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

    enum { MAX_ELEMENTS = 32 };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkUint8 m_usage;
        hkUint8 m_subUsage;
        hkUint8 m_flags;
        hkUint8 m_pad[3];
    };

    Element m_elements[MAX_ELEMENTS];
    int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    void handleEndian();

    hkVertexFormat m_format;
    int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
    hkArray<hkUint8> m_memory;
    int m_vertexStride;
    hkBool m_locked;
    int m_numVertices;
    hkBool m_isBigEndian;
    hkBool m_isSharable;
};

void hkMemoryMeshVertexBuffer::handleEndian()
{
    hkUint8* vertex = m_memory.begin();
    for (int i = 0; i < m_numVertices; i++)
    {
        for (int j = 0; j < m_format.m_numElements; j++)
        {
            hkUint8* data = vertex + m_elementOffsets[j];

            for (int k = 0; k < m_format.m_elements[j].m_numValues; k++)
            {
                switch (m_format.m_elements[j].m_dataType)
                {
                    case hkVertexFormat::TYPE_INT16:
                    case hkVertexFormat::TYPE_UINT16:
                    case hkVertexFormat::TYPE_FLOAT16:
                        {
                            hkMath::swap(data[0], data[1]);
                            data += 2;
                            break;
                        }
                    case hkVertexFormat::TYPE_INT32:
                    case hkVertexFormat::TYPE_UINT32:
                    case hkVertexFormat::TYPE_UINT8_DWORD:
                    case hkVertexFormat::TYPE_ARGB32:
                    case hkVertexFormat::TYPE_FLOAT32:
                        {
                            hkMath::swap(data[0], data[3]);
                            hkMath::swap(data[1], data[2]);
                            data += 4;
                            break;
                        }
                    case hkVertexFormat::TYPE_VECTOR4:
                        {
                            hk_size_t n = 4;
                            do
                            {
                                hkMath::swap(data[0], data[3]);
                                hkMath::swap(data[1], data[2]);
                                data += 4;
                            } while (--n);
                            break;
                        }
                    default:
                        break;
                }
            }
        }
        vertex += m_vertexStride;
    }
}
}   // namespace ns_hkMemoryMeshVertexBuffer_handleEndian

// @f4 0x141f5e440
namespace ns_hkMemoryMeshVertexBuffer_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemoryMeshVertexBuffer_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkMemoryMeshVertexBuffer_operator_new

// @f4 0x141f5e470
namespace ns_hkMemoryMeshVertexBuffer_operator_delete {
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

void hkMemoryMeshVertexBuffer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_operator_delete

// @f4 0x141f5e4c0
namespace ns_hkMeshVertexBuffer_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    // The calling thread's router lives in a thread-local slot.
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack;               // 0x00
    void* m_stackEnd;            // 0x08
    void* m_unk10;               // 0x10
    void* m_unk18;               // 0x18
    void* m_unk20;               // 0x20
    void* m_unk28;               // 0x28
    void* m_unk30;               // 0x30
    void* m_unk38;               // 0x38
    void* m_unk40;               // 0x40
    void* m_unk48;               // 0x48
    void* m_temp;                // 0x50
    hkMemoryAllocator* m_heap;   // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    // Allocated size in the upper half; 0xffff when the object was not sized at allocation.
    uint16_t getMemorySize() const { return m_memSize; }

    uint16_t m_refCount;   // 0x08
    uint16_t m_memSize;    // 0x0A
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// Frees the object on the thread's heap, using its recorded size when it has one.
// src: PC_PDB_2019 0x141f5e4c0
void hkMeshVertexBuffer::operator delete(void* p, unsigned __int64 nbytes)
{
    hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
    int size = static_cast<int>(nbytes);
    if (object->getMemorySize() != 0xffff)
        size = object->getMemorySize();
    hkMemoryRouter::getInstance().heap().blockFree(p, size);
}
}   // namespace ns_hkMeshVertexBuffer_operator_delete

// @f4 0x141f5e520
namespace ns_hkMemoryMeshVertexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshVertexBuffer_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkMemoryMeshVertexBuffer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_scalar_deleting_dtor

// @f4 0x141f5e580
namespace ns_hkMeshVertexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMeshVertexBuffer_scalar_deleting_dtor

// @f4 0x141f5e610
namespace ns_hkMemoryMeshVertexBuffer_getNumVertices {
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
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    int value;
};
int hkMemoryMeshVertexBuffer_getNumVertices(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_getNumVertices

// @f4 0x141f5e620
namespace ns_hkMemoryMeshVertexBuffer_getVertexFormat {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkVertexFormat_operator_assign(void*, void*);

void hkMemoryMeshVertexBuffer_getVertexFormat(Object* apArg1, void* apArg2)
{
    hkVertexFormat_operator_assign(apArg2, &apArg1->m10);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_getVertexFormat

// @f4 0x141f5e630
namespace ns_hkMemoryMeshVertexBuffer_isSharable {
struct Object;

struct Object
{
    uint8_t pad0[0x1b5];
    unsigned char m1b5; // +0x1b5
};


bool hkMemoryMeshVertexBuffer_isSharable(Object* apArg1)
{
    return (apArg1->m1b5 != 0);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_isSharable
