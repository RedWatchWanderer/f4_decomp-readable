// Functions of Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141eb0060
namespace ns_hclBlendSomeVerticesOperator_ctor_void {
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
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclBlendSomeVerticesOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclBlendSomeVerticesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 0xa;
    apArg1->m0 = hclBlendSomeVerticesOperator_vftable;
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Blend Some Vertices");
    return apArg1;
}
}   // namespace ns_hclBlendSomeVerticesOperator_ctor_void

// @f4 0x141eb00d0
namespace ns_hclBlendSomeVerticesOperator_spuElfsSupported {
class hclBlendSomeVerticesOperator;

unsigned int hclBlendSomeVerticesOperator_spuElfsSupported(const hclBlendSomeVerticesOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclBlendSomeVerticesOperator_spuElfsSupported

// @f4 0x141eb00e0
namespace ns_hclBlendSomeVerticesOperator_spuSupported {
unsigned char* hclBlendSomeVerticesOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclBlendSomeVerticesOperator_spuSupported

// @f4 0x141eb00f0
namespace ns_hclBlendSomeVerticesOperator_getBufferUsage {
struct Context;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t* values;
    int count;
    uint32_t unk2c;
    uint32_t field30;
    uint32_t field34;
    uint32_t field38;
};

void hclBufferUsageTracker_flagVertexRead(void* context, uint32_t a, uint32_t b, uint8_t flag);
void hclBufferUsageTracker_flagVertexWritten(Context*,int,uint32_t,int);

void hclBlendSomeVerticesOperator_getBufferUsage(Owner* owner, void* context)
{
    for (int index = 0; index < owner->count; ++index)
    {
        uint16_t value = *(uint16_t*)((uintptr_t)(index * 8) + (uintptr_t)owner->values);
        hclBufferUsageTracker_flagVertexRead(context, owner->field30, value, 0);
        hclBufferUsageTracker_flagVertexRead(context, owner->field34, value, 0);
        hclBufferUsageTracker_flagVertexWritten((Context*)context, owner->field38, value, 0);
    }
}
}   // namespace ns_hclBlendSomeVerticesOperator_getBufferUsage

// @f4 0x141eb0190
namespace ns_hclBlendSomeVerticesOperator_getTransformSetUsage {
class hclBlendSomeVerticesOperator;

// src: RTTI (slot 8 of hclBlendSomeVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclBlendSomeVerticesOperator_getTransformSetUsage(hclBlendSomeVerticesOperator* object)
{
}
}   // namespace ns_hclBlendSomeVerticesOperator_getTransformSetUsage

// @f4 0x141eb0e50
namespace ns_hclBlendSomeVerticesOperator_blend_buffers_1 {
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
    bool isAligned() const { return (m_flags & 1) != 0; }
};
enum hclOperatorType : unsigned int;
class hclOperator : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, hkUint32> m_type;
};
class hclBlendSomeVerticesOperator : public hclOperator {
    struct BlendEntry {
        hkUint16 m_vertexIndex;
        float m_blendWeight;
    };
    hkArray<BlendEntry> m_blendEntries;

  protected:
    template <int Direction>
    __forceinline void _blend_vectors_simd(const hkUint8 *inputBufA, const hkUint8 *inputBufB,
                                           hkUint8 *outputBufC, hkUint8 strideA, hkUint8 strideB,
                                           hkUint8 strideC, const hkMatrix4f &cFromA,
                                           const hkMatrix4f &cFromB) const;
    template <int Direction>
    __forceinline void _blend_vectors(const hkUint8 *inputBufA, const hkUint8 *inputBufB,
                                      hkUint8 *outputBufC, hkUint8 strideA, hkUint8 strideB,
                                      hkUint8 strideC, const hkMatrix4f &cFromA,
                                      const hkMatrix4f &cFromB) const;

    template <int Direction>
    void _blend_buffers(const hclVectorBuffer &, const hclVectorBuffer &, hclVectorBuffer &,
                        const hkMatrix4f &, const hkMatrix4f &) const;
};

template <>
__forceinline void hclBlendSomeVerticesOperator::_blend_vectors_simd<1>(
    const hkUint8 *inputBufA, const hkUint8 *inputBufB, hkUint8 *outputBufC, hkUint8 strideA,
    hkUint8 strideB, hkUint8 strideC, const hkMatrix4f &cFromA, const hkMatrix4f &cFromB) const {
    for (unsigned i = 0, count = m_blendEntries.getSize(); i < count; ++i) {
        const hkArray<BlendEntry> &entries = m_blendEntries;
        const hkUint16 idx = entries[i].m_vertexIndex;
        hkVector4f &dst = *reinterpret_cast<hkVector4f *>(outputBufC + idx * strideC);
        const hkVector4f srcA =
            *reinterpret_cast<const hkVector4f *>(inputBufA + m_blendEntries[i].m_vertexIndex * strideA);
        const hkVector4f srcB =
            *reinterpret_cast<const hkVector4f *>(inputBufB + m_blendEntries[i].m_vertexIndex * strideB);
        hkVector4f va, vb;
        const hkSimdFloat32 xA = srcA.getComponent<0>();
        va.setMul(xA, cFromA.getColumn<0>());
        const hkSimdFloat32 yA = srcA.getComponent<1>();
        va.addMul(yA, cFromA.getColumn<1>());
        const hkSimdFloat32 zA = srcA.getComponent<2>();
        va.addMul(zA, cFromA.getColumn<2>());

        cFromB.transformDirection(srcB, vb);
        const float w = m_blendEntries[i].m_blendWeight;
        hkVector4f wa, wb;
        wa.setAll(w);
        wb.setAll(1.0f - w);
        dst.setMul(va, wa);
        dst.addMul(vb, wb);
    }
}

template <>
__forceinline void hclBlendSomeVerticesOperator::_blend_vectors<1>(
    const hkUint8 *inputBufA, const hkUint8 *inputBufB, hkUint8 *outputBufC, hkUint8 strideA,
    hkUint8 strideB, hkUint8 strideC, const hkMatrix4f &cFromA, const hkMatrix4f &cFromB) const {
    for (unsigned i = 0, count = m_blendEntries.getSize(); i < count; ++i) {
        const BlendEntry *data = m_blendEntries.begin();
        const hkUint16 idx = data[i].m_vertexIndex;
        const float *pa = reinterpret_cast<const float *>(inputBufA + idx * strideA);
        const float *pb = reinterpret_cast<const float *>(inputBufB + idx * strideB);
        float *pc = reinterpret_cast<float *>(outputBufC + idx * strideC);
        hkVector4f va, vb, ta, tb;
        va.set(pa[0], pa[1], pa[2], 0.0f);
        vb.set(pb[0], pb[1], pb[2], 0.0f);
        cFromA.transformDirection(va, ta);
        cFromB.transformDirection(vb, tb);
        const float w = m_blendEntries[i].m_blendWeight;
        pc[0] = ta(0) * w + tb(0) * (1.0f - w);
        pc[1] = ta(1) * w + tb(1) * (1.0f - w);
        pc[2] = ta(2) * w + tb(2) * (1.0f - w);
    }
}

// src: PC_PDB_2019 0x141eb0e50
template <>
void hclBlendSomeVerticesOperator::_blend_buffers<1>(const hclVectorBuffer &bufferA,
                                                     const hclVectorBuffer &bufferB,
                                                     hclVectorBuffer &bufferC, const hkMatrix4f &cFromA,
                                                     const hkMatrix4f &cFromB) const {
    const hkUint8 *a = static_cast<const hkUint8 *>(bufferA.m_bufferStart);
    hkUint8 sa = bufferA.m_stride;
    const hkUint8 *b = static_cast<const hkUint8 *>(bufferB.m_bufferStart);
    hkUint8 sb = bufferB.m_stride;
    hkUint8 *c = static_cast<hkUint8 *>(bufferC.m_bufferStart);
    hkUint8 sc = bufferC.m_stride;
    if (bufferA.isAligned() && bufferB.isAligned() && bufferC.isAligned()) {
        _blend_vectors_simd<1>(a, b, c, sa, sb, sc, cFromA, cFromB);
    } else {
        _blend_vectors<1>(a, b, c, sa, sb, sc, cFromA, cFromB);
    }
}
}   // namespace ns_hclBlendSomeVerticesOperator_blend_buffers_1
