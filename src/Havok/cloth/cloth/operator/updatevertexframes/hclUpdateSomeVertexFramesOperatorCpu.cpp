// Functions of Havok/cloth/cloth/operator/updatevertexframes/hclUpdateSomeVertexFramesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e2f830
namespace ns_hclUpdateSomeVertexFramesOperator_ctor_void {
extern "C" {
extern void* hclOperator_vftable[];
extern void* hclUpdateSomeVertexFramesOperator_vftable[];
}

void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
    uint8_t pad11[0x7];
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    int m28;
    uint32_t m2c;
    void* m30;
    int m38;
    uint32_t m3c;
    void* m40;
    int m48;
    uint32_t m4c;
    void* m50;
    int m58;
    uint32_t m5c;
    void* m60;
    int m68;
    uint32_t m6c;
    void* m70;
    int m78;
    uint32_t m7c;
    void* m80;
    int m88;
    uint32_t m8c;
    void* m90;
    int m98;
    uint32_t m9c;
    void* ma0;
    int ma8;
    uint32_t mac;
    int mb0;
    uint8_t padb4[0x4];
    uint8_t mb8;
    uint8_t mb8_hi;
    uint8_t mba;
};

void* hclUpdateSomeVertexFramesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001u;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    apArg1->m18 = 0xd;
    apArg1->m0 = hclUpdateSomeVertexFramesOperator_vftable;
    (&apArg1->m2c)[0] = 0x80000000u;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000u;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    (&apArg1->m4c)[0] = 0x80000000u;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m5c)[0] = 0x80000000u;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0x80000000u;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    (&apArg1->m7c)[0] = 0x80000000u;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    (&apArg1->m8c)[0] = 0x80000000u;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    (&apArg1->m9c)[0] = 0x80000000u;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    (&apArg1->mac)[0] = 0x80000000u;
    apArg1->mb0 = 0;
    (&apArg1->mb8)[0] = 1;
    (&apArg1->mb8_hi)[0] = 1;
    apArg1->mba = 1;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Update Some Vertex Frames");
    return apArg1;
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_ctor_void

// @f4 0x141e2f940
namespace ns_hclUpdateSomeVertexFramesOperator_spuElfsSupported {
class hclUpdateSomeVertexFramesOperator;

unsigned int hclUpdateSomeVertexFramesOperator_spuElfsSupported(const hclUpdateSomeVertexFramesOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_spuElfsSupported

// @f4 0x141e2f950
namespace ns_hclUpdateSomeVertexFramesOperator_spuSupported {
extern const float real_3f8ccccd;
struct hkBool { char m_bool; };

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclClothInstance;

struct hclOperator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    char m_pad[24];
};

struct hclUpdateSomeVertexFramesOperator : hclOperator
{
    hkArray<char[12]> m_involvedTriangles;
    hkArray<unsigned short> m_involvedVertices;
    hkArray<unsigned short> m_selectionVertexToInvolvedVertex;
    hkArray<unsigned short> m_involvedVertexToNormalID;
    hkArray<unsigned char> m_triangleFlips;
    hkArray<unsigned short> m_referenceVertices;
    hkArray<float> m_tangentEdgeCosAngle;
    hkArray<float> m_tangentEdgeSinAngle;
    hkArray<float> m_biTangentFlip;
    unsigned int m_bufferIdx;
    unsigned int m_numUniqueNormalIDs;
    hkBool m_updateNormals;
    hkBool m_updateTangents;
    hkBool m_updateBiTangents;

    virtual hkBool spuSupported(const hclClothInstance*) const;
};

// src: PC_PDB_2019 0x141e2f950
hkBool hclUpdateSomeVertexFramesOperator::spuSupported(const hclClothInstance*) const
{
    int normalsSize = 0;
    int tangentsSize = 0;
    if (m_updateNormals.m_bool)
    {
        int sz = m_involvedVertexToNormalID.m_size
               + 2 * (m_involvedVertices.m_size + m_selectionVertexToInvolvedVertex.m_size + 4 * (m_numUniqueNormalIDs + 0x540))
               + 3 * m_involvedTriangles.m_size;
        normalsSize = (int)((float)(m_triangleFlips.m_size + 2 * sz) * real_3f8ccccd);
    }
    if (m_updateTangents.m_bool)
    {
        int sz = 4 * (m_tangentEdgeSinAngle.m_size + m_tangentEdgeCosAngle.m_size + m_referenceVertices.m_size
                      + m_selectionVertexToInvolvedVertex.m_size + m_involvedVertices.m_size) + 0x8400;
        if (m_updateBiTangents.m_bool)
            sz += 4 * m_biTangentFlip.m_size + 0x3800;
        tangentsSize = (int)((float)sz * real_3f8ccccd);
    }
    int total = normalsSize > tangentsSize ? normalsSize : tangentsSize;
    hkBool result;
    result.m_bool = (unsigned)total <= 0x1e000;
    return result;
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_spuSupported

// @f4 0x141e2fa30
namespace ns_hclUpdateSomeVertexFramesOperator_getBufferUsage {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    void* m30;
    uint8_t pad38[0x8];
    void* m40;
    int m48;
    uint8_t pad4c[0x64];
    int mb0;
    uint8_t padb4[0x4];
    unsigned char mb8;
    unsigned char mb9;
    unsigned char mba;
};

void* hclBufferUsageTracker_flagVertexRead(void*, int, int, int);
void* hclBufferUsageTracker_flagVertexWritten(void*, int, int, int);

void hclUpdateSomeVertexFramesOperator_getBufferUsage(Object* apArg1, void* apArg2)
{
    if (apArg1->mb8 != 0)
    {
        int value6 = 0;
        if (apArg1->m28 > 0)
        {
            __int64 cur = 0;
            do
            {
                void* value3 = (uint8_t*)apArg1->m20 + cur;
                __int64 cur3 = 0;
                do
                {
                    hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, ((unsigned short*)value3)[cur3], 0);
                    cur3 = cur3 + 1;
                } while (cur3 < 3);
                cur = cur + 6;
                value6 = value6 + 1;
            } while (value6 < apArg1->m28);
        }
    }
    int value18 = 0;
    if (apArg1->m48 > 0)
    {
        int cur4 = 0;
        __int64 cur5 = 0;
        int value11;
        do
        {
            value11 = ((unsigned short*)apArg1->m30)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m40 + cur5))];
            if (apArg1->mb8 != 0)
            {
                int value9 = ((unsigned short*)apArg1->m30)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m40 + cur5))];
                hclBufferUsageTracker_flagVertexWritten(apArg2, apArg1->mb0, ((unsigned short*)apArg1->m30)[(unsigned int)(*(unsigned short*)((uint8_t*)apArg1->m40 + cur5))], 1);
                value11 = value9;
            }
            if (apArg1->mb9 != 0)
            {
                hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, value11, 0);
                hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, value11, 1);
                hclBufferUsageTracker_flagVertexWritten(apArg2, apArg1->mb0, value11, 2);
            }
            if (apArg1->mba != 0)
            {
                hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, value11, 0);
                hclBufferUsageTracker_flagVertexRead(apArg2, apArg1->mb0, value11, 1);
                hclBufferUsageTracker_flagVertexWritten(apArg2, apArg1->mb0, value11, 3);
            }
            cur4 = cur4 + 1;
            cur5 = cur5 + 2;
        } while (cur4 < apArg1->m48);
        value18 = cur4;
    }
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_getBufferUsage

// @f4 0x141e2fbc0
namespace ns_hclUpdateSomeVertexFramesOperator_getTransformSetUsage {
class hclUpdateSomeVertexFramesOperator;

// src: RTTI (slot 8 of hclUpdateSomeVertexFramesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclUpdateSomeVertexFramesOperator_getTransformSetUsage(hclUpdateSomeVertexFramesOperator* object)
{
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_getTransformSetUsage

// @f4 0x141e2fbd0
namespace ns_hclUpdateSomeVertexFramesOperator_executeCpu {
struct Object
{
    uint8_t unk00[0x20];
    uint8_t inputAIsSimd;
    uint8_t unk21[0x27];
    uint8_t inputBIsSimd;
    uint8_t unk49[0x7];
    void* inputBBuffer;
    uint8_t unk58[0x8];
    uint8_t outputAIsSimd;
    uint8_t unk61[0x7];
    void* outputBBuffer;
    uint8_t unk70[0x8];
    uint8_t outputBIsSimd;
};

struct Operator
{
    uint8_t unk00[0xb8];
    uint8_t singleInput;
    uint8_t dualInput;
    uint8_t dualOutput;
};

void hclUpdateSomeVertexFramesOperator_execute_N_hclUpdateSomeVertexFramesOperatorCpu_2(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_N_hclUpdateSomeVertexFramesOperatorCpu(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu_4(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu_5(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu_2(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu_3(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_hclUpdateSomeVertexFramesOperatorCpu(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_hclUpdateSomeVertexFramesOperatorCpu_4(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_hclUpdateSomeVertexFramesOperatorCpu_2(Operator* op, Object* buffer);
void hclUpdateSomeVertexFramesOperator_execute_T_hclUpdateSomeVertexFramesOperatorCpu_3(Operator* op, Object* buffer);

static inline uint8_t AppendFlag(uint8_t index, uint8_t flag)
{
    return static_cast<uint8_t>(index * 2 + flag);
}

void hclUpdateSomeVertexFramesOperator_executeCpu(Operator* op, Object* buffer)
{
    uint8_t simdA = buffer->inputAIsSimd & 1;
    uint8_t simdB = buffer->inputBIsSimd & 1;

    if (op->singleInput)
    {
        uint8_t index = AppendFlag(simdA, simdB);
        switch (index)
        {
        case 0: hclUpdateSomeVertexFramesOperator_execute_N_hclUpdateSomeVertexFramesOperatorCpu(op, buffer); break;
        case 1: hclUpdateSomeVertexFramesOperator_execute_N_hclUpdateSomeVertexFramesOperatorCpu(op, buffer); break;
        case 2: hclUpdateSomeVertexFramesOperator_execute_N_hclUpdateSomeVertexFramesOperatorCpu(op, buffer); break;
        case 3: hclUpdateSomeVertexFramesOperator_execute_N_hclUpdateSomeVertexFramesOperatorCpu_2(op, buffer); break;
        }
    }

    if (!op->dualInput || !buffer->inputBBuffer)
        return;

    uint8_t simdC = buffer->outputAIsSimd & 1;

    if (op->dualOutput && buffer->outputBBuffer)
    {
        uint8_t index = simdA;
        index = AppendFlag(index, simdB);
        index = AppendFlag(index, simdC);
        index = AppendFlag(index, buffer->outputBIsSimd & 1);
        switch (index)
        {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu(op, buffer);
            break;
        case 8: case 9: case 10:
            hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu_4(op, buffer);
            break;
        case 11:
            hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu_5(op, buffer);
            break;
        case 12: case 13: case 14:
            hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu_2(op, buffer);
            break;
        case 15:
            hclUpdateSomeVertexFramesOperator_execute_TB_hclUpdateSomeVertexFramesOperatorCpu_3(op, buffer);
            break;
        }
    }
    else
    {
        uint8_t index = simdA;
        index = AppendFlag(index, simdB);
        index = AppendFlag(index, simdC);
        switch (index)
        {
        case 0: case 1: case 2: case 3:
            hclUpdateSomeVertexFramesOperator_execute_T_hclUpdateSomeVertexFramesOperatorCpu(op, buffer);
            break;
        case 4: case 5:
            hclUpdateSomeVertexFramesOperator_execute_T_hclUpdateSomeVertexFramesOperatorCpu_4(op, buffer);
            break;
        case 6:
            hclUpdateSomeVertexFramesOperator_execute_T_hclUpdateSomeVertexFramesOperatorCpu_2(op, buffer);
            break;
        case 7:
            hclUpdateSomeVertexFramesOperator_execute_T_hclUpdateSomeVertexFramesOperatorCpu_3(op, buffer);
            break;
        }
    }
}
}   // namespace ns_hclUpdateSomeVertexFramesOperator_executeCpu

// @f4 0x141e2fe10
namespace ns_hclNormalsFlipper_flip_8_normals_hclUpdateSomeVertexFramesOperatorCpu {
extern __declspec(align(16)) const hkInt32 xmm_40800000408000004080000040800000[4];

class hclNormalsFlipper {
public:
    static void flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                               hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7);
};

// src: PC_PDB_2019 0x141ebf770
void hclNormalsFlipper::flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                                       hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7)
{
    const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkQuadFloat32 twoQuad = *(__m128*)xmm_40800000408000004080000040800000;
    hkVector4f two; two.m_quad = twoQuad;

    hkVector4f f0; f0.setAll(hkFloat32(byte_flip >> 7));
    hkVector4f f1; f1.setAll(hkFloat32((byte_flip >> 6) & 1));
    hkVector4f f2; f2.setAll(hkFloat32((byte_flip >> 5) & 1));
    hkVector4f f3; f3.setAll(hkFloat32((byte_flip >> 4) & 1));
    hkVector4f f4; f4.setAll(hkFloat32((byte_flip >> 3) & 1));
    hkVector4f f5; f5.setAll(hkFloat32((byte_flip >> 2) & 1));
    hkVector4f f6; f6.setAll(hkFloat32((byte_flip >> 1) & 1));
    hkVector4f f7; f7.setAll(hkFloat32(byte_flip & 1));

    f0.mul(two); f0.setSub(one, f0);
    f1.mul(two); f1.setSub(one, f1);
    f2.mul(two); f2.setSub(one, f2);
    f3.mul(two); f3.setSub(one, f3);
    f4.mul(two); f4.setSub(one, f4);
    f5.mul(two); f5.setSub(one, f5);
    f6.mul(two); f6.setSub(one, f6);
    f7.mul(two); f7.setSub(one, f7);

    N0.mul(f0);
    N1.mul(f1);
    N2.mul(f2);
    N3.mul(f3);
    N4.mul(f4);
    N5.mul(f5);
    N6.mul(f6);
    N7.mul(f7);
}
}   // namespace ns_hclNormalsFlipper_flip_8_normals_hclUpdateSomeVertexFramesOperatorCpu
