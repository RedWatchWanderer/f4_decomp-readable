// Functions of Scaleform/render/d3d1x/D3D1x_Shader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <d3d11.h>

// @f4 0x14233b060
namespace ns_Scaleform_Render_PagedItemBuffer_AddItem_D3D1x_Shader {
extern void Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader(uint64_t, uint64_t);

int64_t Scaleform_Render_PagedItemBuffer_AddItem(int64_t argument1)
{
  int *value1;
  int64_t value2;

  Scaleform_Render_PagedItemBuffer_ensureCountAvailable_D3D1x_Shader((uint64_t)(argument1), (uint64_t)(1));
  value2 = *(int64_t *)(argument1 + 8) +
           ((uint64_t)*(uint32_t *)(*(int64_t *)(argument1 + 8) + 8) * 5 + 2) * 8;
  if (value2 != 0) {
    *(uint64_t *)(value2 + 0x20) = 0;
  }
  value1 = (int *)(*(int64_t *)(argument1 + 8) + 8);
  *value1 = *value1 + 1;
  return value2;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_AddItem_D3D1x_Shader

// @f4 0x14233b0b0
namespace ns_Scaleform_Render_PagedItemBuffer_AddItems {
// src: PC_PDB_2019 0x14233b0b0 (Scaleform::Render, PagedItemBuffer and VertexElement: names in the decorated names)
// src: PDB 1.10.155 (the layout of PagedItemBuffer and its Page)
namespace Scaleform
{
namespace Render
{

struct VertexElement
{
    uint8_t unknown000[0x8];
};

template <class T, unsigned int N>
class PagedItemBuffer
{
public:
    struct Page
    {
        uint8_t unknown000[0x8];
        unsigned int Count;
        T Items[N];
    };

    // src: PC_PDB_2019 0x14233b0b0
    T* AddItems(T* source, unsigned int count);

private:
    // src: PC_PDB_2019 0x14233c9c0
    void ensureCountAvailable(unsigned int count);

    uint8_t unknown000[0x8];
    Page* pLast;
};

template <>
VertexElement* PagedItemBuffer<VertexElement, 32>::AddItems(VertexElement* source, unsigned int count)
{
    ensureCountAvailable(count);
    VertexElement* start = pLast->Items + pLast->Count;
    if (count != 0)
    {
        VertexElement* dest = start;
        for (unsigned int i = 0; i < count; ++i)
        {
            new (dest) VertexElement(*source);
            ++dest;
            ++source;
        }
    }
    pLast->Count += count;
    return start;
}

}
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_AddItems

// @f4 0x14233b120
namespace ns_Scaleform_Render_D3D1x_ShaderInterface_BeginScene {
// Object whose virtual slots are reset below.  src: reasoned name
struct ResetTarget;

// Virtual table prefix of the reset target.  src: reasoned name
struct ResetTargetVtbl {
    void* pad000[23];                                  // +0x00 .. +0xb7
    void (*slot0b8)(ResetTarget*, int, int, int);      // +0xb8
    void* pad0c0[36];                                  // +0xc0 .. +0x1df
    void (*slot1e0)(ResetTarget*, int, int, int);      // +0x1e0
    void* pad1e8[3];                                   // +0x1e8 .. +0x1ff
    void (*slot200)(ResetTarget*, int, int, int);      // +0x200
    void* pad208[4];                                   // +0x208 .. +0x227
    void (*slot228)(ResetTarget*, int, int, int);      // +0x228
};

struct ResetTarget {
    ResetTargetVtbl* vtable;
};

// Owner of the reset target.  src: reasoned name
struct ResetOwner;

// Subsystem that holds the reset target.  src: reasoned name
struct ResetSubsystem {
    char pad000[0x38690];
    ResetTarget* target;
};

// Owner of the subsystem.  src: reasoned name
struct ResetOwner {
    char pad000[0x1148];
    ResetSubsystem* subsystem;
    char pad1150[0x28];
    void* handle1178;   // +0x1178
    void* handle1180;   // +0x1180
    void* handle1188;   // +0x1188
};

// Clears the target's virtual state and the owner's handles.  src: reasoned name
void Scaleform_Render_D3D1x_ShaderInterface_BeginScene(ResetOwner* self)
{
    ResetSubsystem* subsystem = *(ResetSubsystem**)((char*)self + 0x1148);
    ResetTarget* target = subsystem->target;

    target->vtable->slot228(target, 0, 0, 0);
    target->vtable->slot200(target, 0, 0, 0);
    target->vtable->slot0b8(target, 0, 0, 0);
    target->vtable->slot1e0(target, 0, 0, 0);

    self->handle1178 = 0;
    self->handle1188 = 0;
    self->handle1180 = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderInterface_BeginScene

// @f4 0x14233b1b0
namespace ns_Scaleform_Render_D3D1x_ShaderManager_BeginScene {
// Does nothing (an empty override or callback).
void Scaleform_Render_D3D1x_ShaderManager_BeginScene()
{
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_BeginScene

// @f4 0x14233b1c0
namespace ns_Scaleform_HashSetBase_CheckExpand_D3D1x_Shader {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_D3D1x_Shader(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_D3D1x_Shader(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_D3D1x_Shader(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_D3D1x_Shader(object, context, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_D3D1x_Shader

// @f4 0x14233b210
namespace ns_Scaleform_HashSetBase_Clear_D3D1x_Shader {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x20];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_D3D1x_Shader(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        Scaleform_Memory_pGlobalHeap->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_D3D1x_Shader

// @f4 0x14233b270
namespace ns_Scaleform_Render_MultiKeyCollection_Clear {
// The global memory manager singleton used to release list nodes.
extern void* Scaleform_Memory_pGlobalHeap;

// Clears the sub-object that follows the two list links.
extern void Scaleform_Render_PagedItemBuffer_freePages(void* subObject, uint32_t value);

// Virtual interface of the global memory manager; block release is the thirteenth slot.
struct MemoryManager {
    virtual void reserve00() = 0;
    virtual void reserve01() = 0;
    virtual void reserve02() = 0;
    virtual void reserve03() = 0;
    virtual void reserve04() = 0;
    virtual void reserve05() = 0;
    virtual void reserve06() = 0;
    virtual void reserve07() = 0;
    virtual void reserve08() = 0;
    virtual void reserve09() = 0;
    virtual void reserve10() = 0;
    virtual void reserve11() = 0;
    virtual void releaseBlock(void* block) = 0;
};

// A singly linked node: the next link is the first member.
struct ListNode {
    ListNode* next;
};

// A list holder: head and tail links followed by the sub-object to clear.
struct ListNodeHolder {
    ListNode* head;
    ListNode* tail;
    void* subObject;
};

// Scaleform_Render_MultiKeyCollection_Clear: releases every node of the linked list and clears the holder.
void Scaleform_Render_MultiKeyCollection_Clear(ListNodeHolder* self)
{
    ListNode* current = self->head;
    ListNode* previous = NULL;

    while (current != NULL) {
        if (previous != NULL) {
            ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->releaseBlock(previous);
        }
        previous = current;
        current = current->next;
    }
    if (previous != NULL) {
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->releaseBlock(previous);
        previous = NULL;
    }

    self->head = previous;
    self->tail = previous;
    Scaleform_Render_PagedItemBuffer_freePages(&self->subObject, 0);
}
}   // namespace ns_Scaleform_Render_MultiKeyCollection_Clear

// @f4 0x14233b330
namespace ns_Scaleform_Render_D3D1x_ShaderManager_EndScene {
// Does nothing (an empty override or callback).
void Scaleform_Render_D3D1x_ShaderManager_EndScene()
{
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_EndScene

// @f4 0x14233b340
namespace ns_Scaleform_Render_MultiKeyCollection_Find {
namespace Scaleform {

// src: Scaleform SDK (Ptr<C>)
template <class C> class Ptr
{
public:
    C* pObject;
};

namespace Render {

class SystemVertexFormat;

// src: PC_PDB_2019 (Scaleform::Render::VertexElement)
struct VertexElement
{
    bool operator==(const VertexElement& other) const { return Offset == other.Offset && Attribute == other.Attribute; }

    unsigned int Offset;      // 00
    unsigned int Attribute;   // 04
};

// src: PC_PDB_2019 (Scaleform::Render::VertexFormat)
struct VertexFormat
{
    unsigned int Size;                   // 00
    VertexElement* pElements;            // 08
    Ptr<SystemVertexFormat> pSysFormat;  // 10
};

// src: PC_PDB_2019 (Scaleform::Render::PagedItemBuffer)
template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;              // 00
        unsigned int Count;       // 08
        T Items[PageSize];        // 10
    };

    Page* pPages;   // 00
    Page* pLast;    // 08
};

// src: PC_PDB_2019 (Scaleform::Render::MultiKeyCollection)
template <class K, class V, int KeyPageSize, int ValuePageSize> class MultiKeyCollection
{
public:
    struct ValueItem
    {
        K* pKeys;               // 00
        unsigned int KeyCount;  // 08
        V Value;                // 10
    };

    V* Find(K* keys, unsigned int count);

    PagedItemBuffer<K, KeyPageSize> KeyBuffer;              // 00
    PagedItemBuffer<ValueItem, ValuePageSize> ValueBuffer;  // 10
};

// src: PC_PDB_2019 0x14233b340
template <class K, class V, int KeyPageSize, int ValuePageSize>
V* MultiKeyCollection<K, V, KeyPageSize, ValuePageSize>::Find(K* keys, unsigned int count)
{
    typename PagedItemBuffer<ValueItem, ValuePageSize>::Page* p = ValueBuffer.pPages;
    while (p)
    {
        for (unsigned int i = 0; i < p->Count; i++)
        {
            ValueItem& item = p->Items[i];
            if (item.KeyCount == count)
            {
                unsigned int j;
                for (j = 0; j < count; j++)
                {
                    if (!(item.pKeys[j] == keys[j]))
                        break;
                }
                if (j == count)
                    return &item.Value;
            }
        }
        p = p->pNext;
    }
    return 0;
}

template class MultiKeyCollection<VertexElement, VertexFormat, 32, 8>;

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_MultiKeyCollection_Find

// @f4 0x14233b400
namespace ns_Scaleform_Render_D3D1x_ShaderConstantRange_Finish {
class Manager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int zero, int one, void** entry);
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078(void* entry, int zero);
    virtual void unknown080(int zero, int one, void** entry);
};

struct Inner
{
    uint8_t unknown000[0x38690];
    Manager* unknown38690;
};

struct Object
{
    uint8_t unknown000[0x18];
    void* unknown018;
    Inner* unknown020;
};

void Scaleform_Render_D3D1x_ShaderConstantRange_Finish(Object* object, bool release)
{
    void* entry = object->unknown018;
    if (entry != NULL)
    {
        object->unknown020->unknown38690->unknown078(entry, 0);
        if (release)
            object->unknown020->unknown38690->unknown080(0, 1, &object->unknown018);
        else
            object->unknown020->unknown38690->unknown038(0, 1, &object->unknown018);
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderConstantRange_Finish

// @f4 0x14233b480
namespace ns_Scaleform_Render_D3D1x_ShaderInterface_Finish {
// src: PC_PDB_2019 0x14233b480 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (ShaderInterface::Finish and its local ShaderConstantRange), in our own words.
namespace Scaleform
{
    namespace Render
    {
        struct VertexFormat;

        // src: PDB 1.10.155 (class: the platform part of a vertex format)
        class SystemVertexFormat
        {
        public:
            virtual ~SystemVertexFormat();

            unsigned char unknownField008[8];
        };

        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            void* pElements;
            SystemVertexFormat* pSysFormat;
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class: the input layout the vertex format maps to)
            class SysVertexFormat : public SystemVertexFormat
            {
            public:
                ID3D11InputLayout* pVDecl;              // +0x10
            };

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform table is used here)
            struct VertexShaderDesc
            {
                unsigned char unknownField000[0x20];
                const UniformVar* Uniforms;             // +0x20
            };
            struct FragShaderDesc
            {
                unsigned char unknownField000[0x20];
                const UniformVar* Uniforms;             // +0x20
            };

            // src: PDB 1.10.155 (struct)
            struct VertexShader
            {
                const VertexShaderDesc* pDesc;          // +0x0
                ID3D11VertexShader* pProg;              // +0x8
                int UniformOffset[25];                  // +0x10
            };

            // src: PDB 1.10.155 (struct)
            struct FragShader
            {
                const FragShaderDesc* pDesc;            // +0x0
                ID3D11PixelShader* pProg;               // +0x8
                unsigned __int64 Offset;                // +0x10
                int UniformOffset[25];                  // +0x18
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };

            // src: PDB 1.10.155 (class; the context is the only member used here)
            class HAL
            {
            public:
                ID3D11Buffer* getNextConstantBuffer();

                unsigned char unknownField000[0x38690];
                ID3D11DeviceContext* pDeviceContext;    // +0x38690
            };

            // src: PDB 1.10.155 (struct: one stage's window into the mapped constant buffer)
            struct ShaderConstantRange
            {
                ShaderConstantRange(HAL* phal, float* data) : UniformData(data), pConstantBuffer(0), pHal(phal) {}

                void Update(int offset, int size, int shadowLocation)
                {
                    if (offset < 0)
                        return;

                    if (pConstantBuffer == 0)
                    {
                        pConstantBuffer = pHal->getNextConstantBuffer();
                        pHal->pDeviceContext->Map(pConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &MappedBuffer);
                    }
                    memcpy((float*)MappedBuffer.pData + (offset / sizeof(float)), UniformData + shadowLocation,
                           size * sizeof(float));
                }

                void Finish(bool bfragment)
                {
                    if (pConstantBuffer)
                    {
                        pHal->pDeviceContext->Unmap(pConstantBuffer, 0);
                        if (bfragment)
                            pHal->pDeviceContext->PSSetConstantBuffers(0, 1, &pConstantBuffer);
                        else
                            pHal->pDeviceContext->VSSetConstantBuffers(0, 1, &pConstantBuffer);
                    }
                }

                float* UniformData;                     // +0x0
                D3D11_MAPPED_SUBRESOURCE MappedBuffer;  // +0x8
                ID3D11Buffer* pConstantBuffer;          // +0x18
                HAL* pHal;                              // +0x20
            };

            // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform shadow data and the set flags)
            class ShaderInterfaceBase
            {
            public:
                void Finish(unsigned meshCount) { PrimitiveOpen = false; }

                float UniformData[1088];                // +0x0
                bool UniformSet[25];                    // +0x1100
                unsigned char unknownField1119[0x1140 - 0x1119];
                bool PrimitiveOpen;                     // +0x1140
                unsigned char unknownField1141[0x1148 - 0x1141];
            };

            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase
            {
            public:
                void Finish(unsigned meshCount);

                HAL* pHal;                              // +0x1148
                ShaderPair CurShaders;                  // +0x1150
                ID3D11VertexShader* pLastVS;            // +0x1178
                ID3D11PixelShader* pLastFS;             // +0x1180
                ID3D11InputLayout* pLastDecl;           // +0x1188
            };

            void ShaderInterface::Finish(unsigned meshCount)
            {
                ShaderInterfaceBase::Finish(meshCount);

                ShaderConstantRange shaderConstantRangeFS(pHal, UniformData);
                ShaderConstantRange shaderConstantRangeVS(pHal, UniformData);
                for (int i = 0; i < 25; i++)
                {
                    if (UniformSet[i])
                    {
                        if (CurShaders.pFS->UniformOffset[i] >= 0)
                        {
                            shaderConstantRangeFS.Update(CurShaders.pFS->UniformOffset[i],
                                                         CurShaders.pFDesc->Uniforms[i].Size,
                                                         CurShaders.pFDesc->Uniforms[i].ShadowOffset);
                        }
                        else if (CurShaders.pVS->UniformOffset[i] >= 0)
                        {
                            shaderConstantRangeVS.Update(CurShaders.pVS->UniformOffset[i],
                                                         CurShaders.pVDesc->Uniforms[i].Size,
                                                         CurShaders.pVDesc->Uniforms[i].ShadowOffset);
                        }
                    }
                }

                shaderConstantRangeVS.Finish(false);
                shaderConstantRangeFS.Finish(true);
                memset(UniformSet, 0, sizeof(UniformSet));

                ID3D11DeviceContext* pdevice = pHal->pDeviceContext;
                if (pLastVS != CurShaders.pVS->pProg)
                {
                    pdevice->VSSetShader(CurShaders.pVS->pProg, 0, 0);
                    pLastVS = CurShaders.pVS->pProg;
                }

                ID3D11InputLayout* pdecl = ((SysVertexFormat*)CurShaders.pVFormat->pSysFormat)->pVDecl;
                if (pLastDecl != pdecl)
                {
                    pdevice->IASetInputLayout(pdecl);
                    pLastDecl = pdecl;
                }

                if (pLastFS != CurShaders.pFS->pProg)
                {
                    pdevice->PSSetShader(CurShaders.pFS->pProg, 0, 0);
                    pLastFS = CurShaders.pFS->pProg;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderInterface_Finish

// @f4 0x14233b780
namespace ns_Scaleform_Hash_Get_D3D1x_Shader {
struct Entry
{
    char pad000[0x10];
    uint64_t first;     // 0x10
    uint64_t second;    // 0x18
    uint64_t third;     // 0x20
    char pad028[0x38 - 0x28];
};

struct Value
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Table
{
    char* data;         // 0x00
    int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_SourceFormatHash(void* key, Value* out);
    bool Scaleform_Hash_Get_D3D1x_Shader(void* key, Value* out);
};

bool Table::Scaleform_Hash_Get_D3D1x_Shader(void* key, Value* out)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Scaleform_Render_SourceFormatHash(key, out);
    if (index >= 0)
    {
        Entry* entry = (Entry*)(data + 0x20 + index * sizeof(Entry));
        if (entry)
        {
            if (out)
            {
                out->first = entry->first;
                out->second = entry->second;
                out->third = entry->third;
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_Hash_Get_D3D1x_Shader

// @f4 0x14233b8d0
namespace ns_Scaleform_Render_D3D1x_ShaderManager_GetShaderVersion {
struct Obj {
    char m_pad[0x37168];
    int m_value;
};

int Scaleform_Render_D3D1x_ShaderManager_GetShaderVersion(Obj* self) { return self->m_value; }
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_GetShaderVersion

// @f4 0x14233b8e0
namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetSize_D3D1x_Shader {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t Scaleform_Render_PagedItemBuffer_Page_GetSize_D3D1x_Shader(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetSize_D3D1x_Shader

// @f4 0x14233b8f0
namespace ns_Scaleform_Render_StaticShaderManager_GetVertexFormat {
namespace Scaleform
{
    namespace Render
    {
        struct VertexElement;
        class SystemVertexFormat;
        class ProfileViews;

        template <class C>
        class VFPtr
        {
        public:
            C* pObject;
        };

        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            VFPtr<SystemVertexFormat> pSysFormat;
        };

        template <class K, class V, int InitArraySize, int PageSize>
        class MultiKeyCollection
        {
        public:
            V* Find(K* pkeys, unsigned count);
            V* Add(K** pkeysCopy, K* pkeys, unsigned count);

            void* unk00;
            void* unk08;
            void* unk10;
            void* unk18;
        };

        inline unsigned AlignUp(unsigned v, unsigned a) { return (v + a - 1) & ~(a - 1); }

        namespace D3D1x
        {
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct Uniform;
            class ShaderInterface;
            class Texture;
        }

        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        class StaticShaderManager
        {
        public:
            virtual ~StaticShaderManager();

            const VertexFormat* GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned align);

            MultiKeyCollection<VertexElement, VertexFormat, 32, 8> VFormats;
            ProfileViews* Profiler;
            void* VertexFormatComputedHash;
        };

        // src: PC_PDB_2019 0x14233b8f0
        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        const VertexFormat* StaticShaderManager<ShaderDesc, VShaderDesc, Uniform, ShaderInterface, NativeTexture>::GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned align)
        {
            VertexElement* pkeys = pelements;
            VertexFormat* pformat = VFormats.Find(pkeys, count);
            if (pformat)
                return pformat;
            pformat = VFormats.Add(&pelements, pkeys, count);
            if (!pformat)
                return 0;
            VertexFormat* __restrict pf = pformat;
            pf->Size = (size + align - 1) & ~(align - 1);
            pf->pElements = pelements;
            return pformat;
        }

        template const VertexFormat* StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface, D3D1x::Texture>::GetVertexFormat(VertexElement*, unsigned, unsigned, unsigned);
    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_GetVertexFormat

// @f4 0x14233b970
namespace ns_Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport {
// Reasoned: whether the stage counter at 0x37168 has reached 2.
struct Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport_Object
{
    bool Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport() const;

    uint8_t unk00000[0x37168];
    int32_t stage; // 0x37168
};

bool Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport_Object::Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport() const
{
    return stage >= 2;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport

// @f4 0x14233b980
namespace ns_Scaleform_Render_D3D1x_FragShader_Init {
// src: PC_PDB_2019 0x14233b980 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
class ID3D11PixelShader;

class ID3D11Device
{
public:
        virtual void unknown000() = 0;
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void unknown058() = 0;
        virtual void unknown060() = 0;
        virtual void unknown068() = 0;
        virtual void unknown070() = 0;
        virtual long CreatePixelShader(const void* byteCode, size_t length, void* classLinkage, ID3D11PixelShader** shader) = 0;
};

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (struct, the uniform's location in the constant buffer)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct, the binary, its size and the uniform table; the other members are not used here)
            struct FragShaderDesc
            {
                unsigned char unknown000[0x10];
                const unsigned char* pBinary;
                int BinarySize;
                const UniformVar* Uniforms;
                unsigned char unknown028[8];
            };

            enum { SU_Count = 25 };

            // src: PDB 1.10.155 (struct, the pixel shader and the uniform offsets)
            struct FragShader
            {
                const FragShaderDesc* pDesc;
                ID3D11PixelShader* pProg;
                size_t Offset;
                int UniformOffset[SU_Count];

                bool Init(ID3D11Device* pdevice, const FragShaderDesc* pd);
            };

            bool FragShader::Init(ID3D11Device* pdevice, const FragShaderDesc* pd)
            {
                pDesc = pd;
                if (!(pdevice->CreatePixelShader(pDesc->pBinary, pDesc->BinarySize, 0, &pProg) >= 0))
                    return false;

                for (unsigned uniform = 0; uniform < SU_Count; ++uniform)
                {
                    UniformOffset[uniform] = pd->Uniforms[uniform].Location * 16;
                }
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_FragShader_Init

// @f4 0x14233ba40
namespace ns_Scaleform_Render_D3D1x_VertexShader_Init {
namespace Scaleform
{
// src: PC_PDB_2019 0x14233ba40
template <class T>
class Ptr
{
public:
    T*& GetRawRef() { return pObject; } // src: reasoned from the writable object reference

private:
    T* pObject; // src: reasoned from the stored object pointer
};

namespace Render
{
namespace D3D1x
{
// src: PC_PDB_2019 0x14233ba40
struct ShaderDesc
{
    enum ShaderType : int;
    enum ShaderVersion : int;
};

// src: PC_PDB_2019 0x14233ba40
struct UniformVar
{
    short Location; // src: reasoned from the shader register index
    short ShadowOffset; // src: reasoned from the uniform descriptor layout
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount;
    unsigned char BatchSize;
};

// src: PC_PDB_2019 0x14233ba40
struct BatchVar;

// src: PC_PDB_2019 0x14233ba40
struct VertexShaderDesc
{
    struct VertexAttrDesc
    {
        const char* Name; // src: reasoned from the input semantic name
        unsigned int Index; // src: reasoned from the input semantic index
    };

    ShaderDesc::ShaderType Type;
    ShaderDesc::ShaderVersion Version;
    unsigned int Flags;
    const unsigned char* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
    char NumAttribs;
    VertexAttrDesc Attributes[8];
};

// src: reasoned from the number of shader uniform offsets
struct Uniform
{
    enum UniformType
    {
        SU_Count = 25
    };
};

// src: PC_PDB_2019 0x14233ba40
struct VertexShader
{
    const VertexShaderDesc* pDesc;
    Ptr<ID3D11VertexShader> pProg;
    int UniformOffset[Uniform::SU_Count];

    bool Init(ID3D11Device* pdevice, const VertexShaderDesc* pd);
};

// src: PC_PDB_2019 0x14233ba40
bool VertexShader::Init(ID3D11Device* pdevice, const VertexShaderDesc* pd)
{
    pDesc = pd;
    if (FAILED(pdevice->CreateVertexShader(pDesc->pBinary, pDesc->BinarySize, nullptr,
                                          &pProg.GetRawRef())))
        return false;

    const int BytesPerRegister = 16; // src: reasoned from the shader register width
    for (unsigned int uniform = 0; uniform < Uniform::SU_Count; ++uniform)
        UniformOffset[uniform] = pd->Uniforms[uniform].Location * BytesPerRegister;
    return true;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_VertexShader_Init

// @f4 0x14233bb00
namespace ns_Scaleform_Render_D3D1x_ShaderManager_Initialize {
struct Device
{
    virtual void unk00_14233bb00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual uint32_t unk128() = 0;
};

struct HAL
{
    uint8_t unk00[0x38688];
    Device* device;
};

struct ShaderDesc
{
    uint8_t unk00[4];
    uint32_t level;
    uint8_t unk08[8];
    void* code;
};

struct VertexShader
{
    uint8_t unk00[0x78];
};

struct FragShader
{
    uint8_t unk00[0x80];
};

struct ShaderManager
{
    uint8_t unk00[0x38];
    FragShader fragShaders[0x507];
    VertexShader vertexShaders[0x1fb];
    Device* device;
    uint32_t level;
};

extern "C" ShaderDesc* Scaleform_Render_D3D1x_VertexShaderDesc_Descs[0x1fb];
extern "C" ShaderDesc* Scaleform_Render_D3D1x_FragShaderDesc_Descs[0x507];

bool Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(uint32_t level);
bool Scaleform_Render_D3D1x_VertexShader_Init(VertexShader* shader, Device* device, const ShaderDesc* desc);
bool Scaleform_Render_D3D1x_FragShader_Init(FragShader* shader, Device* device, const ShaderDesc* desc);

bool Scaleform_Render_D3D1x_ShaderManager_Initialize(ShaderManager* manager, HAL* hal)
{
    Device* device = hal->device;
    if (device)
        device->unk08();

    Device* oldDevice = manager->device;
    if (oldDevice)
        oldDevice->unk10();

    manager->device = device;
    manager->level = 3;

    switch (device->unk128())
    {
    case 0x9100:
    case 0x9200:
        manager->level = 0;
        break;
    case 0x9300:
        manager->level = 1;
        break;
    case 0xa000:
    case 0xa100:
        manager->level = 2;
        break;
    }

    if (manager->level == 3 && !Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(3))
        manager->level = 2;
    if (manager->level == 2 && !Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(2))
        manager->level = 1;
    if (manager->level == 1 && !Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(1))
        manager->level = 0;
    if (manager->level == 0 && !Scaleform_Render_D3D1x_ShaderDesc_IsShaderVersionSupported(0))
        return false;

    for (uint32_t vertexIndex = 0; vertexIndex < 0x1fb; ++vertexIndex)
    {
        ShaderDesc* desc = Scaleform_Render_D3D1x_VertexShaderDesc_Descs[vertexIndex];
        if (!desc)
            continue;
        if (desc->level != manager->level)
            continue;
        if (!desc->code)
            continue;
        if (!Scaleform_Render_D3D1x_VertexShader_Init(&manager->vertexShaders[vertexIndex], manager->device, desc))
            return false;
    }

    for (uint32_t fragIndex = 0; fragIndex < 0x507; ++fragIndex)
    {
        ShaderDesc* desc = Scaleform_Render_D3D1x_FragShaderDesc_Descs[fragIndex];
        if (!desc)
            continue;
        if (desc->level != manager->level)
            continue;
        if (!desc->code)
            continue;
        if (!Scaleform_Render_D3D1x_FragShader_Init(&manager->fragShaders[fragIndex], manager->device, desc))
            return false;
    }

    return true;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_Initialize
