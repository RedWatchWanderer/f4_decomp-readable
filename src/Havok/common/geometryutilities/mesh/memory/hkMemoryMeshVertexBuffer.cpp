// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f5dab0
namespace ns_hkMemoryMeshVertexBuffer_ctor_void {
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
}   // namespace ns_hkMemoryMeshVertexBuffer_ctor_void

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
