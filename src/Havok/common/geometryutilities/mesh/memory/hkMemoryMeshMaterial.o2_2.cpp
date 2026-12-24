// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f59970
namespace ns_hkMemoryMeshMaterial_ctor_char {
extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern "C" {
    extern void* hkMemoryMeshMaterial_vftable[];
}

void hkStringPtr_ctor_char(void* base);

struct BaseSubobject
{
    uint64_t unk00;
};

struct MeshMaterial
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    BaseSubobject base;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    __m128 unk60;
    uint64_t unk70;
    uint64_t unk78;
};

MeshMaterial* hkMemoryMeshMaterial_ctor_char(MeshMaterial* material)
{
    material->vtable = hkMemoryMeshMaterial_vftable;
    material->unk08 = 0xffff0001;
    hkStringPtr_ctor_char(&material->base);
    material->unk24 = 0x80000000;
    memset(&material->unk18, 0, 8);
    material->unk20 = 0;
    memset(&material->unk70, 0, 8);
    memset(&material->unk78, 0, 8);
    material->unk30 = g_vectorfConstants_3_m128_f32_0;
    material->unk40 = g_vectorfConstants_32_m128_f32_0;
    material->unk50 = g_vectorfConstants_32_m128_f32_0;
    material->unk60 = _mm_setzero_ps();
    return material;
}
}   // namespace ns_hkMemoryMeshMaterial_ctor_char

// @f4 0x141f59b10
namespace ns_hkMemoryMeshMaterial_operator_assign {
// Assigning a memory mesh material: name, colors, displacement and tessellation settings, then the texture list
// is emptied and refilled with the source's textures.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkMeshTexture : public hkReferencedObject
{
};

class hkMeshMaterial : public hkReferencedObject
{
};

class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    hkMemoryMeshMaterial& operator=(const hkMemoryMeshMaterial& other);

    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture>, ContainerHeap> m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkUlong m_userData;
    hkReal m_tesselationFactor;
    hkReal m_displacementAmount;
};

// src: PC_PDB_2019 0x141f59b10
hkMemoryMeshMaterial& hkMemoryMeshMaterial::operator=(const hkMemoryMeshMaterial& other)
{
    m_materialName = other.m_materialName;
    m_diffuseColor = other.m_diffuseColor;
    m_ambientColor = other.m_ambientColor;
    m_specularColor = other.m_specularColor;
    m_emissiveColor = other.m_emissiveColor;
    m_displacementAmount = other.m_displacementAmount;
    m_tesselationFactor = other.m_tesselationFactor;

    m_textures.setSize(0);
    m_textures.append(other.m_textures);
    return *this;
}
}   // namespace ns_hkMemoryMeshMaterial_operator_assign

// @f4 0x141f59c70
namespace ns_hkMemoryMeshMaterial_createCompatibleVertexFormat {
struct Object;

struct Object
{
    int m0; // +0x0
};

void hkVertexFormat_operator_assign(void*, void*, void*, void*);

void* hkMemoryMeshMaterial_createCompatibleVertexFormat(void* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    hkVertexFormat_operator_assign(apArg4, apArg3, apArg3, apArg4);
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkMemoryMeshMaterial_createCompatibleVertexFormat

// @f4 0x141f59ca0
namespace ns_hkMemoryMeshMaterial_createCompatibleVertexBuffer {
struct Obj
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

// src: PC_PDB_2019 0x141f59ca0
Obj* hkMemoryMeshMaterial_createCompatibleVertexBuffer(void* self, Obj* value)
{
    if (value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    return value;
}
}   // namespace ns_hkMemoryMeshMaterial_createCompatibleVertexBuffer

// @f4 0x141f59ce0
namespace ns_hkMemoryMeshMaterial_isCompatible {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t hkMemoryMeshVertexBufferClass[];
extern void hkClass_equals(uint64_t, uint64_t);

void hkMemoryMeshMaterial_isCompatible(uint64_t argument1,int64_t *argument2)
{
  uint64_t value1;

  value1 = ((Callback1R)(*(uint64_t *)(*argument2 + 0x10)))((uint64_t)(argument2));
  hkClass_equals((uint64_t)(hkMemoryMeshVertexBufferClass), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkMemoryMeshMaterial_isCompatible

// @f4 0x141f59e50
namespace ns_hkMemoryMeshMaterial_setName {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_operator_assign_char(void*);

void hkMemoryMeshMaterial_setName(Object* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m10);
}
}   // namespace ns_hkMemoryMeshMaterial_setName

// @f4 0x141f59e60
namespace ns_hkMemoryMeshMaterial_getName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryMeshMaterial_getName(UnkObject* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace ns_hkMemoryMeshMaterial_getName

// @f4 0x141f59e70
namespace ns_hkMemoryMeshMaterial_getNumTextures {
// src: PC_PDB_2019 0x141f59e70
class hkMemoryMeshMaterial {
public:
    virtual int getNumTextures() const;
};

int hkMemoryMeshMaterial::getNumTextures() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace ns_hkMemoryMeshMaterial_getNumTextures

// @f4 0x141f59e80
namespace ns_hkMemoryMeshMaterial_getTexture {
struct TableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** items;
};

void* hkMemoryMeshMaterial_getTexture(TableHolder* holder, int index)
{
    return holder->items[index];
}
}   // namespace ns_hkMemoryMeshMaterial_getTexture

// @f4 0x141f59ea0
namespace ns_hkMemoryMeshMaterial_addTexture {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkMemoryMeshMaterial_reserveTextureSlot(void);

void hkMemoryMeshMaterial_addTexture(int64_t *argument1,uint64_t argument2)
{
  uint32_t value1;

  value1 = (uint32_t)hkMemoryMeshMaterial_reserveTextureSlot();
                     ((Callback3V)(*(uint64_t *)(*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkMemoryMeshMaterial_addTexture

// @f4 0x141f59ee0
namespace ns_hkMemoryMeshMaterial_setTexture {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkMemoryMeshMaterial_setTexture(Object* apArg1, int apArg2, void* apArg3)
{
    Object2* value3 = (Object2*)((uint8_t*)apArg1->m18 + (__int64)apArg2 * 8);
    if (apArg3 != 0)
    {
        void* value2 = (uint8_t*)apArg1->m18 + (__int64)apArg2 * 8;
        HkAddReference(apArg3);
        value3 = (Object2*)value2;
    }
    if (value3->m0 != 0)
    {
        HkRemoveReference(value3->m0);
    }
    value3->m0 = apArg3;
}
}   // namespace ns_hkMemoryMeshMaterial_setTexture

// @f4 0x141f59f80
namespace ns_hkMemoryMeshMaterial_getColors {
struct Matrix
{
    uint8_t unk00[0x30];
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};

void hkMemoryMeshMaterial_getColors(const Matrix* src, __m128* out0, __m128* out1, __m128* out2, __m128* out3)
{
    *out0 = src->row0;
    *out1 = src->row1;
    *out2 = src->row2;
    *out3 = src->row3;
}
}   // namespace ns_hkMemoryMeshMaterial_getColors

// @f4 0x141f59fb0
namespace ns_hkMemoryMeshMaterial_setColors {
struct Target {
    uint8_t unk00[0x30];
    __m128 a;
    __m128 b;
    __m128 c;
    __m128 d;
};

void hkMemoryMeshMaterial_setColors(Target* target, const __m128* a, const __m128* b,
                   const __m128* c, const __m128* d)
{
    target->a = *a;
    target->b = *b;
    target->c = *c;
    target->d = *d;
}
}   // namespace ns_hkMemoryMeshMaterial_setColors
