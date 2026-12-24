// Functions of Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141e27de0
namespace ns_hclUpdateAllVertexFramesOperator_ctor_void {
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
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    uint32_t m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    unsigned int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    unsigned int m7c; // +0x7c
    int m80; // +0x80
    uint8_t pad84[0x4];
    uint8_t m88;
    uint8_t m88_hi; // +0x88
    unsigned char m8a; // +0x8a
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclUpdateAllVertexFramesOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclUpdateAllVertexFramesOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    apArg1->m18 = 0xc;
    apArg1->m0 = hclUpdateAllVertexFramesOperator_vftable;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m5c = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m6c = 0x80000000;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m7c = 0x80000000;
    (&apArg1->m80)[0] = 0;
    (&apArg1->m88)[0] = 0x1; apArg1->m88_hi = 0x1;
    apArg1->m8a = 1;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Update All Vertex Frames");
    return apArg1;
}
}   // namespace ns_hclUpdateAllVertexFramesOperator_ctor_void

// @f4 0x141e27eb0
namespace ns_hclUpdateAllVertexFramesOperator_spuElfsSupported {
class hclUpdateAllVertexFramesOperator;

unsigned int hclUpdateAllVertexFramesOperator_spuElfsSupported(const hclUpdateAllVertexFramesOperator*)
{
    return 0x1u;
}
}   // namespace ns_hclUpdateAllVertexFramesOperator_spuElfsSupported

// @f4 0x141e27ec0
namespace ns_hclUpdateAllVertexFramesOperator_spuSupported {
extern "C" float real_3f8ccccd;

struct Cls {
    uint8_t unk00[0x28];
    int32_t unk28;
    uint8_t unk2c[0xc];
    int32_t unk38;
    uint8_t unk3c[0xc];
    int32_t unk48;
    uint8_t unk4c[0xc];
    int32_t unk58;
    uint8_t unk5c[0xc];
    int32_t unk68;
    uint8_t unk6c[0xc];
    int32_t unk78;
    uint8_t unk7c[8];
    int32_t unk84;
    uint8_t unk88;
    uint8_t unk89;
    uint8_t unk8a;
};

extern "C" uint8_t* hclUpdateAllVertexFramesOperator_spuSupported(Cls* self, uint8_t* out)
{
    float scale = real_3f8ccccd;
    uint32_t r8d = 0;
    uint32_t r10d = 0;
    if (self->unk88 != 0) {
        int32_t eax = self->unk28;
        int32_t r8v = self->unk84 + 0x500;
        int32_t r9d = eax + r8v * 8;
        int32_t eax2 = self->unk38;
        int32_t r8w = eax2 + r9d * 2;
        r8d = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(r8w) * scale));
    }
    if (self->unk89 != 0) {
        int32_t eax = self->unk68 + self->unk58 + self->unk48;
        int32_t edx = eax * 4 + 0x7400;
        if (self->unk8a != 0) {
            int32_t eax2 = self->unk78;
            edx = edx + eax2 * 4;
            edx += 0x2800;
        }
        r10d = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(edx) * scale));
    }
    if (static_cast<int32_t>(r8d) > static_cast<int32_t>(r10d)) {
        r10d = r8d;
    }
    *out = (r10d <= 0x1e000U) ? 1 : 0;
    return out;
}
}   // namespace ns_hclUpdateAllVertexFramesOperator_spuSupported

// @f4 0x141e27f70
namespace ns_hclUpdateAllVertexFramesOperator_getBufferUsage {
struct hclBufferUsage;

void hclBufferUsageTracker_flagTrianglesRead(hclBufferUsage* usage, uint32_t bufferIndex);
void hclBufferUsageTracker_flagAllVerticesRead(hclBufferUsage* usage, uint32_t bufferIndex, uint32_t component);
void hclBufferUsageTracker_flagAllVerticesWritten(hclBufferUsage* usage, uint32_t bufferIndex, uint32_t component);

// src: RTTI (class name)
class hclUpdateAllVertexFramesOperator {
public:
    void registerBufferUsage(hclBufferUsage* usage) const;

    char base[0x80];
    uint32_t bufferIdx;
    uint32_t pad84;
    bool updateNormals;
    bool updateTangents;
    bool updateBiTangents;
};

// src: reasoned name (virtual slot 7: declares which buffer components the operator reads and writes)
void hclUpdateAllVertexFramesOperator::registerBufferUsage(hclBufferUsage* usage) const
{
    if (updateNormals) {
        hclBufferUsageTracker_flagTrianglesRead(usage, bufferIdx);
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesWritten(usage, bufferIdx, 1);
    }
    if (updateTangents) {
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 1);
        hclBufferUsageTracker_flagAllVerticesWritten(usage, bufferIdx, 2);
    }
    if (updateBiTangents) {
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 0);
        hclBufferUsageTracker_flagAllVerticesRead(usage, bufferIdx, 1);
        hclBufferUsageTracker_flagAllVerticesWritten(usage, bufferIdx, 3);
    }
}
}   // namespace ns_hclUpdateAllVertexFramesOperator_getBufferUsage
