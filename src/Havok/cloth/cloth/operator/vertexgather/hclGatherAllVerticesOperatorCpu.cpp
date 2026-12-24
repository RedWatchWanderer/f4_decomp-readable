// Functions of Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e25d50
namespace ns_hclGatherAllVerticesOperator_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    uint8_t pad30[0x8];
    unsigned char m38; // +0x38
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclGatherAllVerticesOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclGatherAllVerticesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 2;
    apArg1->m0 = hclGatherAllVerticesOperator_vftable;
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Gather All Vertices");
    apArg1->m38 = 0;
    return apArg1;
}
}   // namespace ns_hclGatherAllVerticesOperator_ctor_void

// @f4 0x141e25dd0
namespace ns_hclGatherAllVerticesOperator_spuElfsSupported {
class hclGatherAllVerticesOperator;

unsigned int hclGatherAllVerticesOperator_spuElfsSupported(const hclGatherAllVerticesOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclGatherAllVerticesOperator_spuElfsSupported

// @f4 0x141e25de0
namespace ns_hclGatherAllVerticesOperator_spuSupported {
// A one-byte result returned through memory.
struct Result
{
    Result(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object
{
    Result hclGatherAllVerticesOperator_spuSupported();
};

// Always returns 1.
Result Object::hclGatherAllVerticesOperator_spuSupported()
{
    return Result(1);
}
}   // namespace ns_hclGatherAllVerticesOperator_spuSupported

// @f4 0x141e25df0
namespace ns_hclGatherAllVerticesOperator_getBufferUsage {
extern "C" void hclBufferUsageTracker_flagVertexRead(void* self, int a, int b, int c);
extern "C" void hclBufferUsageTracker_flagVertexWritten(void* self, int a, int b, int c);

struct Cls {
    uint8_t unk00[0x20];
    int16_t* unk20;
    int32_t unk28;
    uint8_t unk2c[4];
    int32_t unk30;
    int32_t unk34;
    uint8_t unk38;
};

extern "C" void hclGatherAllVerticesOperator_getBufferUsage(Cls* self, void* arg)
{
    int32_t i = 0;
    if (self->unk28 <= 0) {
        return;
    }
    int32_t off = 0;
    do {
        int32_t val = self->unk20[off];
        if (val >= 0) {
            hclBufferUsageTracker_flagVertexRead(arg, self->unk30, val, 0);
            hclBufferUsageTracker_flagVertexWritten(arg, self->unk34, i, 0);
            if (self->unk38 != 0) {
                hclBufferUsageTracker_flagVertexRead(arg, self->unk30, val, 1);
                hclBufferUsageTracker_flagVertexWritten(arg, self->unk34, i, 1);
            }
        }
        ++i;
        off += 1;
    } while (i < self->unk28);
}
}   // namespace ns_hclGatherAllVerticesOperator_getBufferUsage

// @f4 0x141e25eb0
namespace ns_hclGatherAllVerticesOperator_getTransformSetUsage {
class hclGatherAllVerticesOperator;

// src: RTTI (slot 8 of hclGatherAllVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclGatherAllVerticesOperator_getTransformSetUsage(hclGatherAllVerticesOperator* object)
{
}
}   // namespace ns_hclGatherAllVerticesOperator_getTransformSetUsage

// @f4 0x141e25ec0
namespace ns_hclGatherAllVerticesOperator_executeCpu {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];

struct hkMonitorStreamTimerEvent
{
    const char* m_commandAndMonitor;
    uint32_t m_time;

    void setTime() { m_time = static_cast<uint32_t>(__rdtsc()); }
};

struct hkMonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* pos) { m_end = pos; }

    static hkMonitorStream* getInstance()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void mark(const char* command)
    {
        if (memoryAvailable())
        {
            hkMonitorStreamTimerEvent* event = reinterpret_cast<hkMonitorStreamTimerEvent*>(getEnd());
            event->m_commandAndMonitor = command;
            event->setTime();
            setEnd(reinterpret_cast<char*>(event + 1));
        }
    }
};

struct hclVectorBuffer
{
    void* m_data;
    uint32_t m_numVectors;
    uint32_t m_stride;
    uint32_t m_flags;
    uint32_t m_pad14;
};

struct hclTriangleBuffer
{
    void* m_data;
    uint32_t m_numTriangles;
    uint32_t m_stride;
};

class hclBuffer
{
public:
    void* m_vtable;
    uint64_t m_refCountAndSize;
    hclVectorBuffer m_positions;   // 0x10
    hclTriangleBuffer m_triangles; // 0x28
    hclVectorBuffer m_normals;     // 0x38
};

class hclGatherAllVerticesOperator
{
public:
    void* m_vtable;
    uint64_t m_refCountAndSize;
    uint64_t m_operatorName;
    uint64_t m_operatorId;
    void* m_vertexInputData;
    uint32_t m_vertexInputSize;
    uint32_t m_vertexInputCapacity;
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    bool m_gatherNormals;          // 0x38
    bool m_partialGather;          // 0x39

    void executeCpu(hclBuffer const& meshIn, hclBuffer const& meshOut) const;

protected:
    void _execute_simd_P(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_simd_PN(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_float_P(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_float_PN(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
};

// src: PC_PDB_2019 0x141e25ec0
void hclGatherAllVerticesOperator::executeCpu(hclBuffer const& meshIn, hclBuffer const& meshOut) const
{
    hkMonitorStream* monitor = hkMonitorStream::getInstance();
    monitor->mark("TtGather All Vertices");

    if (m_gatherNormals && meshIn.m_normals.m_data && meshOut.m_normals.m_data)
    {
        if ((meshIn.m_positions.m_flags & 1) && (meshIn.m_normals.m_flags & 1) &&
            (meshOut.m_positions.m_flags & 1) && (meshOut.m_normals.m_flags & 1))
        {
            _execute_simd_PN(meshIn, meshOut);
        }
        else
        {
            _execute_float_PN(meshIn, meshOut);
        }
    }
    else
    {
        if ((meshIn.m_positions.m_flags & 1) && (meshOut.m_positions.m_flags & 1))
        {
            _execute_simd_P(meshIn, meshOut);
        }
        else
        {
            _execute_float_P(meshIn, meshOut);
        }
    }

    monitor->mark(string_92);
}
}   // namespace ns_hclGatherAllVerticesOperator_executeCpu

// @f4 0x141e25fd0
namespace ns_hclGatherAllVerticesOperator_execute_simd_P {
class hclVectorBuffer
{
public:
    hkVector4f* m_data;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint8_t m_flags;
    uint16_t m_offset;
    uint64_t m_bufferUsage;
};

class hclTriangleBuffer
{
public:
    void* m_triangles;
    uint64_t m_numTriangles;
};

class hclBuffer
{
public:
    virtual ~hclBuffer();

    uint64_t m_memSizeAndRefCount;
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};

class hclOperator
{
public:
    virtual ~hclOperator();

    uint64_t m_memSizeAndRefCount;
    const char* m_name;
    uint32_t m_operatorID;
    uint32_t m_type;
};

class hclGatherAllVerticesOperator : public hclOperator
{
public:
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    hkBool m_gatherNormals;
    hkBool m_partialGather;

    void _execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e25fd0
void hclGatherAllVerticesOperator::_execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const uint8_t* src = reinterpret_cast<const uint8_t*>(meshIn.m_positions.m_data);
    const uint8_t srcStride = meshIn.m_positions.m_stride;
    uint8_t* dst = reinterpret_cast<uint8_t*>(meshOut.m_positions.m_data);
    const uint8_t dstStride = meshOut.m_positions.m_stride;
    const unsigned int numVertices = m_vertexInputFromVertexOutput.getSize();

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
    for (unsigned int i = 0; i < numVertices; i++)
    {
        const int idx = m_vertexInputFromVertexOutput[i];
        if (idx >= 0)
        {
            const hkVector4f& vIn = *reinterpret_cast<const hkVector4f*>(src + idx * srcStride);
            transform.transformPosition(vIn, *reinterpret_cast<hkVector4f*>(dst));
        }
        dst += dstStride;
    }
}
}   // namespace ns_hclGatherAllVerticesOperator_execute_simd_P
