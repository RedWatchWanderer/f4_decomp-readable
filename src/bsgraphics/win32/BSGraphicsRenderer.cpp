// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <atomic>

// @f4 0x141d0c160
namespace ns_BSGraphics_Renderer_DrawTriShape_BSGraphics_TriShape_u_int_u_int_BSGraphics_IndexBuffer {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShape(TriShape*, unsigned int, unsigned int, IndexBuffer*);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c160
void BSGraphics::Renderer::DrawTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTriangles, IndexBuffer* apAlternateIndexBuffer)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();
    const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);

    IndexBuffer* indices = apAlternateIndexBuffer ? apAlternateIndexBuffer : apTriShape->pIB;
    WaitBufferUntilReady(indices, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(indices->buffer, DXGI_FORMAT_R16_UINT, indices->GetByteOffset());

    unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apTriShape->pVB->GetByteOffset();
    WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawTriShape_BSGraphics_TriShape_u_int_u_int_BSGraphics_IndexBuffer

// @f4 0x141d0c2a0
namespace ns_BSGraphics_Renderer_DrawTriShapeLargeIndices {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShapeLargeIndices(TriShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c2a0
void BSGraphics::Renderer::DrawTriShapeLargeIndices(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTriangles)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();
    const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apTriShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apTriShape->pIB->buffer, DXGI_FORMAT_R32_UINT, apTriShape->pIB->GetByteOffset());

    unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apTriShape->pVB->GetByteOffset();
    WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawTriShapeLargeIndices

// @f4 0x141d0c3d0
namespace ns_BSGraphics_Renderer_DrawInstancedTriShape {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawInstancedTriShape(TriShape*, unsigned int, unsigned int, unsigned int, unsigned __int64, VertexBuffer*);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0c3d0
void BSGraphics::Renderer::DrawInstancedTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTrianglesPerInstance, unsigned int auiNumInstances,
                                               unsigned __int64 uiVertexDesc, VertexBuffer* apInstanceVB)
{
    ShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();

    if (state.VertexDesc() != uiVertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = uiVertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apTriShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apTriShape->pIB->buffer, DXGI_FORMAT_R16_UINT, apTriShape->pIB->GetByteOffset());

    if (apInstanceVB) {
        unsigned int uistride[2] = {
            static_cast<unsigned int>((uiVertexDesc << 2) & 0x3C),
            static_cast<unsigned int>((uiVertexDesc >> 2) & 0x3C)
        };
        unsigned int uioffset[2] = {apTriShape->pVB->GetByteOffset(), apInstanceVB->GetByteOffset()};
        WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
        WaitBufferUntilReady(apInstanceVB, BSGraphics_pContext);
        ID3D11Buffer* pbuffers[2] = {apTriShape->pVB->buffer, apInstanceVB->buffer};
        BSGraphics_pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    } else {
        unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
        unsigned int uioffset = apTriShape->pVB->GetByteOffset();
        WaitBufferUntilReady(apTriShape->pVB, BSGraphics_pContext);
        BSGraphics_pContext->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    }
    BSGraphics_pContext->DrawIndexedInstanced(auiNumTrianglesPerInstance * 3, auiNumInstances, auiStartIndex, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawInstancedTriShape

// @f4 0x141d0c5c0
namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_TriShape {
// Object whose reference count is bumped; only the count field is known.
struct RefCountTarget {
    void* unk00;
    void* unk08;
    void* unk10;
    volatile long refCount; // 0x18
};

// src: reasoned name -- atomically increments the second argument's reference count
void BSGraphics_Renderer_IncRef_BSGraphics_TriShape(void* context, RefCountTarget* target)
{
    _InterlockedIncrement(&target->refCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_TriShape

// @f4 0x141d0c5d0
namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_TriShape {
struct Arg1;
struct Object;
struct Type2_10;
struct Type3_8;

struct Arg1
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	volatile long u18;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x38];
	volatile long u38;
};

struct Type3_8
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 BSGraphics_TriShapeCache_pAlloc;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(unsigned __int64, Arg1*);

void BSGraphics_Renderer_DecRef_BSGraphics_TriShape(Object* apThis, Arg1* apArg1)
{
	if (!_InterlockedDecrement(&apArg1->u18))
	{
	Type2_10* v0 = (Type2_10*)apArg1->p10;
	if (!_InterlockedDecrement(&apArg1->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v0);
	}
	Type3_8* v1 = (Type3_8*)apArg1->p8;
	if (!_InterlockedDecrement(&apArg1->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(BSGraphics_TriShapeCache_pAlloc, apArg1);
	}
}
}   // namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_TriShape

// @f4 0x141d0c640
namespace ns_BSGraphics_Renderer_CreateDynamicTriShape_void_u_int_u_int64_u_int_u_short_u_int {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* BSGraphics_DynamicTriShapeCache_pAlloc;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class DynamicTriShape : public TriShape
    {
    public:
        DynamicTriShape() : uiDynamicBufferSize(0) {}
        unsigned int uiDynamicBufferSize;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        DynamicTriShape* CreateDynamicTriShape(void*, unsigned int, unsigned __int64, unsigned int, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0c640
BSGraphics::DynamicTriShape* BSGraphics::Renderer::CreateDynamicTriShape(void* apStaticData, unsigned int auiStaticDataSize,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    DynamicTriShape* shape = new (BSGraphics_DynamicTriShapeCache_pAlloc->Allocate()) DynamicTriShape;
    shape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    shape->uiDynamicBufferSize = static_cast<unsigned int>((auiVertexDesc >> 2) & 0x3C) * auiVertexCount;
    return shape;
}
}   // namespace ns_BSGraphics_Renderer_CreateDynamicTriShape_void_u_int_u_int64_u_int_u_short_u_int

// @f4 0x141d0c740
namespace ns_BSGraphics_Renderer_CreateDynamicTriShape_u_int64_u_int {
inline void* operator new(size_t, void* where) { return where; }

struct Pool {
    uint8_t unk00[0x10];
    void* allocator;
};

struct Allocator;
extern Allocator* BSGraphics_DynamicTriShapeCache_pAlloc;
void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_2(Allocator* allocator);

struct CacheNode {
    CacheNode() : key(0), value(0), owner(0), refs(0), cost(0) {}

    void* key;
    void* value;
    void* owner;
    uint32_t refs;
    uint32_t unk1c;
    uint32_t cost;
};

struct Cache {
    CacheNode* BSGraphics_Renderer_CreateDynamicTriShape(void* key, uint32_t scale);
    Pool* BSGraphics_Renderer_GetParticlesDynamicTriShape();
    void* BSGraphics_Renderer_CreateVertexBuffer(uint32_t* status, void* a, void* b, void* key);
};

// Creates a cache node for key.
CacheNode* Cache::BSGraphics_Renderer_CreateDynamicTriShape(void* key, uint32_t scale) {
    Pool* pool = BSGraphics_Renderer_GetParticlesDynamicTriShape();
    CacheNode* node = new (BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_2(BSGraphics_DynamicTriShapeCache_pAlloc)) CacheNode();
    uint32_t status = 0;
    node->value = BSGraphics_Renderer_CreateVertexBuffer(&status, 0, 0, key);
    node->owner = pool->allocator;
    node->key = key;
    node->refs = 1;
    node->cost = ((reinterpret_cast<uintptr_t>(key) >> 2) & 0x3c) * scale;
    return node;
}
}   // namespace ns_BSGraphics_Renderer_CreateDynamicTriShape_u_int64_u_int

// @f4 0x141d0c7f0
namespace ns_BSGraphics_Renderer_GetParticlesDynamicTriShape {
// src: PC_PDB_2019 0x141d0c7f0

namespace BSGraphics {

// A dynamic vertex or index buffer: the resource data the renderer owns plus the description it was created from.
class Buffer
{
public:
    void SetData(void* pData)
    {
        uiOffset = 0xFFFFFFFF;
        this->pData = pData;
    }

    void*    pData;          // +0x00  the copy in system memory
    void*    pUnknown08;     // +0x08
    void*    pUnknown10;     // +0x10
    void*    pUnknown18;     // +0x18
    void*    pUnknown20;     // +0x20
    void*    pUnknown28;     // +0x28
    unsigned int uiFlags;    // +0x30  0xFFFFFFFF while the buffer has no resource
    unsigned int uiSize;     // +0x34
    unsigned int uiOffset;   // +0x38  0xFFFFFFFF while the buffer is unbound
    unsigned int uiUnknown3c;// +0x3c
    unsigned int uiCount;    // +0x40
    unsigned int uiUnknown44;// +0x44
    unsigned int uiUnknown48;// +0x48
    unsigned short usUnknown4c; // +0x4c
    unsigned char  ucUnknown4e; // +0x4e
};

// A triangle list kept in the renderer's dynamic buffers.
class DynamicTriShape
{
public:
    unsigned long long uiVertexDesc;        // +0x00  the vertex description the shape needs
    Buffer*            pVertexBuffer;       // +0x08
    Buffer*            pIndexBuffer;        // +0x10
    unsigned int       uiBufferIndex;       // +0x18  0xFFFFFFFF while the shape has no buffer
    unsigned int       uiUnknown1c;         // +0x1c
    unsigned int       uiDynamicBufferSize; // +0x20
    unsigned int       uiUnknown24;         // +0x24
};

class Renderer
{
public:
    DynamicTriShape* GetParticlesDynamicTriShape();
};

}  // namespace BSGraphics

// The renderer's thread-local state: the particle geometry the renderer keeps bound.
struct RENDERER_STATE
{
    unsigned char aucUnknown[0x2e38];   // +0x0000
    void*         pParticleIndexBuffer; // +0x2e38
    void*         pParticleVertexBuffer;// +0x2e40
};

// The particle geometry. The getter fills them in on first use; the mask records which of them are ready.
extern __declspec(align(16)) BSGraphics::Buffer vb_BSGraphicsRenderer;   // vb
extern __declspec(align(16)) BSGraphics::Buffer ib_BSGraphicsRenderer;   // ib
extern BSGraphics::DynamicTriShape  trishape_BSGraphicsRenderer;   // trishape
extern unsigned int                 S19_BSGraphicsRenderer;   // initialised mask (bit 0 vb, bit 1 ib, bit 2 trishape)
extern __declspec(thread) RENDERER_STATE* BSGraphics_pCurContext;

BSGraphics::DynamicTriShape* BSGraphics::Renderer::GetParticlesDynamicTriShape()
{
    unsigned int uiMask = S19_BSGraphicsRenderer;

    if (!(uiMask & 1))
    {
        vb_BSGraphicsRenderer.uiFlags = 0xFFFFFFFF;
        vb_BSGraphicsRenderer.pData = 0;
        vb_BSGraphicsRenderer.pUnknown08 = 0;
        vb_BSGraphicsRenderer.pUnknown10 = 0;
        vb_BSGraphicsRenderer.pUnknown18 = 0;
        vb_BSGraphicsRenderer.pUnknown20 = 0;
        vb_BSGraphicsRenderer.pUnknown28 = 0;
        vb_BSGraphicsRenderer.uiSize = 0;
        vb_BSGraphicsRenderer.uiOffset = 0;
        vb_BSGraphicsRenderer.uiUnknown3c = 0;
        vb_BSGraphicsRenderer.uiCount = 0;
        uiMask |= 1;
        S19_BSGraphicsRenderer = uiMask;
        vb_BSGraphicsRenderer.uiUnknown44 = 0;
        vb_BSGraphicsRenderer.uiUnknown48 = 0;
        vb_BSGraphicsRenderer.usUnknown4c = 0;
        vb_BSGraphicsRenderer.ucUnknown4e = 0;
    }

    if (!(uiMask & 2))
    {
        ib_BSGraphicsRenderer.uiFlags = 0xFFFFFFFF;
        ib_BSGraphicsRenderer.pData = 0;
        ib_BSGraphicsRenderer.pUnknown08 = 0;
        ib_BSGraphicsRenderer.pUnknown10 = 0;
        ib_BSGraphicsRenderer.pUnknown18 = 0;
        ib_BSGraphicsRenderer.pUnknown20 = 0;
        ib_BSGraphicsRenderer.pUnknown28 = 0;
        ib_BSGraphicsRenderer.uiSize = 0;
        ib_BSGraphicsRenderer.uiOffset = 0;
        ib_BSGraphicsRenderer.uiUnknown3c = 0;
        ib_BSGraphicsRenderer.uiCount = 0;
        uiMask |= 2;
        S19_BSGraphicsRenderer = uiMask;
        ib_BSGraphicsRenderer.uiUnknown44 = 0;
        ib_BSGraphicsRenderer.uiUnknown48 = 0;
        ib_BSGraphicsRenderer.usUnknown4c = 0;
        ib_BSGraphicsRenderer.ucUnknown4e = 0;
    }

    RENDERER_STATE* pState = BSGraphics_pCurContext;

    vb_BSGraphicsRenderer.SetData(pState->pParticleVertexBuffer);
    ib_BSGraphicsRenderer.SetData(pState->pParticleIndexBuffer);

    if (!(uiMask & 4))
    {
        trishape_BSGraphicsRenderer.uiBufferIndex = 0xFFFFFFFF;
        trishape_BSGraphicsRenderer.uiVertexDesc = 0x4840203002000041ULL;
        uiMask |= 4;
        S19_BSGraphicsRenderer = uiMask;
        trishape_BSGraphicsRenderer.pVertexBuffer = &vb_BSGraphicsRenderer;
        trishape_BSGraphicsRenderer.uiDynamicBufferSize = 1;
        trishape_BSGraphicsRenderer.pIndexBuffer = &ib_BSGraphicsRenderer;
    }

    return &trishape_BSGraphicsRenderer;
}
}   // namespace ns_BSGraphics_Renderer_GetParticlesDynamicTriShape

// @f4 0x141d0c960
namespace ns_BSGraphics_Renderer_MapDynamicTriShapeDynamicData {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

extern uint32_t BSGraphics_FrameIndex;

struct ID3D11DeviceContext {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual uint32_t Map(void* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, void* mapped) = 0;
};

class BufferWrapper {
public:
    void* buffer;           // 0x00
    char pad0[0x1c];
    void** waitHandle;      // 0x28
    char pad1[0x14];
    uint32_t waitCount;     // 0x44
};

class BSDynamicTriShape {
public:
    char pad0[0x190];
    BufferWrapper* dynamicData;   // 0x190
    uint32_t uiOffset;            // 0x198
};

namespace BSGraphics {

class DynamicTriShapeDrawData {
public:
    void* pBuffer;          // 0x00
    uint32_t Offset;        // 0x08
};

class DynamicTriShape {
public:
    char pad0[0x20];
    uint32_t uiDynamicBufferSize;   // 0x20
};

class RendererData {
public:
    char pad0[0x2d90];
    void* buffers[8];       // 0x2d90
};

void* AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext* context, uint32_t size, uint32_t& offset, uint32_t& bufferIndex);

class Renderer {
public:
    // src: PC_PDB_2019 0x141d0c960
    void* MapDynamicTriShapeDynamicData(BSDynamicTriShape* apDynTriShape, DynamicTriShape* apTriShape, DynamicTriShapeDrawData& arDrawData, uint32_t auiSize);
};

} // namespace BSGraphics

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern __declspec(thread) BSGraphics::RendererData* BSGraphics_pCurContext;

struct MappedSubresource {
    void* pData;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

// src: PC_PDB_2019 0x141d0c960
void* BSGraphics::Renderer::MapDynamicTriShapeDynamicData(BSDynamicTriShape* apDynTriShape, DynamicTriShape* apTriShape, DynamicTriShapeDrawData& arDrawData, uint32_t auiSize)
{
    if (apDynTriShape) {
        if (apDynTriShape->dynamicData && apDynTriShape->dynamicData->waitCount > 0)
            WaitForSingleObjectEx(*apDynTriShape->dynamicData->waitHandle, 0xFFFFFFFFu, 0);

        arDrawData.pBuffer = apDynTriShape->dynamicData->buffer;
        arDrawData.Offset = apDynTriShape->uiOffset * BSGraphics_FrameIndex;

        MappedSubresource mapped;
        BSGraphics_pContext->Map(arDrawData.pBuffer, 0, 5, 0, &mapped);
        return (char*)mapped.pData + arDrawData.Offset;
    }

    uint32_t size = auiSize;
    if (size == 0 && apTriShape)
        size = apTriShape->uiDynamicBufferSize;

    uint32_t bufferIndex = 0;
    void* mapped = AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, size, arDrawData.Offset, bufferIndex);
    arDrawData.pBuffer = BSGraphics_pCurContext->buffers[bufferIndex];
    return mapped;
}
}   // namespace ns_BSGraphics_Renderer_MapDynamicTriShapeDynamicData

// @f4 0x141d0ca80
namespace ns_BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern __declspec(thread) uint32_t BSGraphics_pContext;

void BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &BSGraphics_pContext;
                     ((Callback3V)(*(uint64_t *)(*value1 + 0x78)))((uint64_t)(value1), (uint64_t)(*argument3), (uint64_t)(0));
  return;
}
}   // namespace ns_BSGraphics_Renderer_UnmapDynamicTriShapeDynamicData

// @f4 0x141d0cac0
namespace ns_BSGraphics_Renderer_DrawDynamicTriShape {
struct D3DBuffer;
struct Context;
struct ContextMethods {
  void *deviceMethods[12];
  void (*DrawIndexed)(Context *, unsigned, unsigned, int);
  void *more1[5];
  void (*IASetVertexBuffers)(Context *, unsigned, unsigned, D3DBuffer **,
                             unsigned *, unsigned *);
  void (*IASetIndexBuffer)(Context *, D3DBuffer *, unsigned, unsigned);
};
struct Context {
  ContextMethods *methods;
};
struct GPUBuffer {
  D3DBuffer *buffer;
  char data[0x40];
  unsigned offset;
};
struct DrawState {
  unsigned dirtyFlags;
  char pad0[0x67c];
  unsigned long long vertexDesc;
  char pad1[0x20];
  unsigned topology;
};
struct RenderState {
  char deviceData[0x1b70];
  DrawState draw;
};
struct DynamicTriShape {
  unsigned long long vertexDesc;
  GPUBuffer *vertexBuffer;
  GPUBuffer *indexBuffer;
};
struct DynamicTriShapeDrawData {
  D3DBuffer *buffer;
  unsigned offset;
};
extern __declspec(thread) Context *BSGraphics_pContext;
extern __declspec(thread) RenderState *BSGraphics_pCurContext;
extern RenderState *BSGraphics_pDefaultContext;
extern void BSGraphics_SetDirtyStates(bool abFlush, bool abIsComputeShader);

namespace BSGraphics {
struct Renderer {
  void DrawDynamicTriShape(DynamicTriShape *apTriShape,
                           DynamicTriShapeDrawData &arDrawData,
                           unsigned auiStartIndex, unsigned auiNumTriangles,
                           GPUBuffer *apAlternateIndexBuffer);
};
// src: PC_PDB_2019 0x141d0cac0
void Renderer::DrawDynamicTriShape(DynamicTriShape *apTriShape,
                                   DynamicTriShapeDrawData &arDrawData,
                                   unsigned auiStartIndex,
                                   unsigned auiNumTriangles,
                                   GPUBuffer *apAlternateIndexBuffer) {
  DrawState &state =
      BSGraphics_pCurContext ? BSGraphics_pCurContext->draw : BSGraphics_pDefaultContext->draw;
  unsigned long long desc = apTriShape->vertexDesc;
  if (state.vertexDesc != desc) {
    state.dirtyFlags |= 0x20;
    state.vertexDesc = desc;
  }
  if (state.topology != 4) {
    state.dirtyFlags |= 0x40;
    state.topology = 4;
  }
  BSGraphics_SetDirtyStates(false, false);
  GPUBuffer *ib = apAlternateIndexBuffer ? apAlternateIndexBuffer
                                         : apTriShape->indexBuffer;
  BSGraphics_pContext->methods->IASetIndexBuffer(BSGraphics_pContext, ib->buffer, 0x39,
                                           ib->offset);
  unsigned uioffset[2];
  unsigned uistride[2];
  D3DBuffer *pbuffers[2];
  uistride[0] = (unsigned)(apTriShape->vertexDesc << 2) & 0x3c;
  uistride[1] = (unsigned)(apTriShape->vertexDesc >> 2) & 0x3c;
  uioffset[0] = apTriShape->vertexBuffer->offset;
  uioffset[1] = arDrawData.offset;
  pbuffers[0] = apTriShape->vertexBuffer->buffer;
  pbuffers[1] = arDrawData.buffer;
  BSGraphics_pContext->methods->IASetVertexBuffers(BSGraphics_pContext, 0, 2, pbuffers,
                                             uistride, uioffset);
  BSGraphics_pContext->methods->DrawIndexed(BSGraphics_pContext, auiNumTriangles * 3,
                                      auiStartIndex, 0);
}
}
}   // namespace ns_BSGraphics_Renderer_DrawDynamicTriShape

// @f4 0x141d0cc10
namespace ns_BSGraphics_Renderer_DrawParticleShaderTriShape {
struct ID3D11InputLayout;
struct ID3D11Device;

enum DXGI_FORMAT {
  DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
  DXGI_FORMAT_R32G32B32_FLOAT = 6,
  DXGI_FORMAT_R8G8B8A8_UINT = 30,
  DXGI_FORMAT_R8G8B8A8_SINT = 32,
  DXGI_FORMAT_R16_UINT = 57,
  DXGI_FORMAT_R8G8B8A8_UNORM = 28,
  DXGI_FORMAT_R16G16_FLOAT = 34,
  DXGI_FORMAT_R32_FLOAT = 41
};

enum D3D11_INPUT_CLASSIFICATION {
  D3D11_INPUT_PER_VERTEX_DATA,
  D3D11_INPUT_PER_INSTANCE_DATA
};

struct D3D11_INPUT_ELEMENT_DESC {
  const char *SemanticName;
  unsigned int SemanticIndex;
  DXGI_FORMAT Format;
  unsigned int InputSlot;
  unsigned int AlignedByteOffset;
  D3D11_INPUT_CLASSIFICATION InputSlotClass;
  unsigned int InstanceDataStepRate;
};

struct DeviceMethods {
  void *earlierMethods[11];
  long (*CreateInputLayout)(ID3D11Device *, const D3D11_INPUT_ELEMENT_DESC *,
                            unsigned int, const void *, unsigned __int64,
                            ID3D11InputLayout **);
};

struct ID3D11Device {
  const DeviceMethods *methods;
};

struct VertexShaderRecord {
  unsigned char header[0x10];
  unsigned int bytecodeLength;
  unsigned char shaderData[0x74];
  unsigned char bytecode[1];
};

struct PipelineState {
  unsigned dirty;
  unsigned char state[0x684];
  VertexShaderRecord *vertexShader;
  char shaderState[0x18];
  unsigned topology;
};

struct RenderContext {
  unsigned char contextData[0x1b70];
  PipelineState pipeline;
  char renderTargets[0x2d90 - 0x1b70 - sizeof(PipelineState)];
  struct ID3D11Buffer *dynamicBuffers[8];
  struct ID3D11Query *completionQueries[8];
  unsigned queryResults[8];
  unsigned currentBuffer, writeOffset;
  ID3D11Buffer *quadIndexBuffer;
  char shaderResources[0x2fe0 - 0x2e40];
  ID3D11InputLayout *quadLayout;
};

extern __declspec(thread) RenderContext *BSGraphics_pCurContext;
extern RenderContext *BSGraphics_pDefaultContext;
extern ID3D11Device *BSGraphics_pDevice;

struct ID3D11DeviceContext;
struct ContextMethods {
  void *deviceMethods[12];
  void (*drawIndexed)(ID3D11DeviceContext *, unsigned, unsigned, int);
  void *misc[2];
  void (*unmap)(ID3D11DeviceContext *, ID3D11Buffer *, unsigned);
  void *setConstantBuffers;
  void (*setLayout)(ID3D11DeviceContext *, ID3D11InputLayout *);
  void (*setVertexBuffers)(ID3D11DeviceContext *, unsigned, unsigned,
                           ID3D11Buffer *const *, const unsigned *,
                           const unsigned *);
  void (*setIndexBuffer)(ID3D11DeviceContext *, ID3D11Buffer *, DXGI_FORMAT,
                         unsigned);
};
struct ID3D11DeviceContext {
  const ContextMethods *methods;
};
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern void *BSGraphics_AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext *, unsigned, unsigned &,
                           unsigned &);
extern void BSGraphics_SetDirtyStates(unsigned, unsigned);
struct QuadVertex {
  float position[4], normal[4], texcoord[3];
  unsigned color;
};
void BSGraphics_Renderer_DrawParticleShaderTriShape(void *, const QuadVertex *vertices, unsigned count) {
  PipelineState *pipeline =
      BSGraphics_pCurContext ? &BSGraphics_pCurContext->pipeline : &BSGraphics_pDefaultContext->pipeline;
  unsigned stride = sizeof(QuadVertex), offset = 0, buffer = 0;
  unsigned bytes = count * stride;
  void *target = BSGraphics_AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, bytes, offset, buffer);
  memcpy_s(target, bytes, vertices, bytes);
  const size_t vertexBuffer = buffer;
  BSGraphics_pContext->methods->unmap(BSGraphics_pContext,
                                BSGraphics_pCurContext->dynamicBuffers[vertexBuffer], 0);
  if (pipeline->topology != 4) {
    pipeline->dirty |= 0x40;
    pipeline->topology = 4;
  }
  pipeline->dirty &= ~0x20u;
  BSGraphics_SetDirtyStates(0, 0);
  ID3D11InputLayout *layout = BSGraphics_pCurContext->quadLayout;
  if (!layout) {
    D3D11_INPUT_ELEMENT_DESC elements[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"NORMAL", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 32,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 1, DXGI_FORMAT_R8G8B8A8_SINT, 0, 44,
         D3D11_INPUT_PER_VERTEX_DATA, 0}};
    VertexShaderRecord *shader = pipeline->vertexShader;
    BSGraphics_pDevice->methods->CreateInputLayout(BSGraphics_pDevice, elements, 4,
                                              shader->bytecode,
                                              shader->bytecodeLength, &layout);
  }
  BSGraphics_pContext->methods->setLayout(BSGraphics_pContext, layout);
  pipeline->dirty |= 0x20;
  BSGraphics_pContext->methods->setIndexBuffer(
      BSGraphics_pContext, BSGraphics_pCurContext->quadIndexBuffer, DXGI_FORMAT_R16_UINT, 0);
  BSGraphics_pContext->methods->setVertexBuffers(
      BSGraphics_pContext, 0, 1, &BSGraphics_pCurContext->dynamicBuffers[vertexBuffer],
      &stride, &offset);
  BSGraphics_pContext->methods->drawIndexed(BSGraphics_pContext, (count / 4) * 6, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawParticleShaderTriShape

// @f4 0x141d0ce60
namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_DynamicTriShape {
struct CounterContext
{
    long* Count()
    {
        return reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x18);
    }
};

void BSGraphics_Renderer_IncRef_BSGraphics_DynamicTriShape(void*, CounterContext* context)
{
    _InterlockedIncrement(context->Count());
}
}   // namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_DynamicTriShape

// @f4 0x141d0ce70
namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_DynamicTriShape {
struct Arg1;
struct Object;
struct Type2_10;
struct Type3_8;

struct Arg1
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	volatile long u18;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x38];
	volatile long u38;
};

struct Type3_8
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 BSGraphics_DynamicTriShapeCache_pAlloc;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_2(unsigned __int64, Arg1*);

void BSGraphics_Renderer_DecRef_BSGraphics_DynamicTriShape(Object* apThis, Arg1* apArg1)
{
	if (!_InterlockedDecrement(&apArg1->u18))
	{
	Type2_10* v0 = (Type2_10*)apArg1->p10;
	if (!_InterlockedDecrement(&apArg1->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v0);
	}
	Type3_8* v1 = (Type3_8*)apArg1->p8;
	if (!_InterlockedDecrement(&apArg1->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_2(BSGraphics_DynamicTriShapeCache_pAlloc, apArg1);
	}
}
}   // namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_DynamicTriShape

// @f4 0x141d0cee0
namespace ns_BSGraphics_Renderer_CreateLineShape {
struct JobManager;
struct JobQueue;
struct JobPool;
struct JobInput;
struct JobPayload;
struct JobTicket;
struct JobCompletion;

struct JobEntry
{
    uintptr_t identifier;
    JobPayload* payload;
    JobTicket* ticket;
    uint32_t state;

    JobEntry() : identifier(0), payload(0), ticket(0), state(0) {}
};

struct JobSubmitOptions
{
    void* context;
    uint32_t mode;
    uint32_t batchSize;
    uint8_t threadFlags;
};

struct JobManager
{
    void* dispatch;
    JobPool* entries;
    JobCompletion* completion;
    JobQueue* queue;
};

extern JobPool* BSGraphics_LineShapeCache_pAlloc;
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer(JobPool* pool);
JobPayload* BSGraphics_Renderer_CreateVertexBuffer(JobManager* manager, uint32_t* requestKey,
                          JobInput* input, uint32_t slotOffset, uintptr_t identifier);
JobTicket* BSD3DResourceCreator_AddBufferToCreate(JobQueue* queue, const JobSubmitOptions& options, JobCompletion* completion);

JobEntry* BSGraphics_Renderer_CreateLineShape(JobManager* manager, JobInput* input, uint32_t requestKey,
                     uintptr_t identifier, void*, JobCompletion* completion, uint32_t count)
{
    const size_t slotOffset = (identifier * 4) & 0x3c;
    void* memory = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer(BSGraphics_LineShapeCache_pAlloc);
    JobEntry* entry = memory ? new (memory) JobEntry : 0;
    entry->payload = BSGraphics_Renderer_CreateVertexBuffer(manager, &requestKey, input, static_cast<uint32_t>(slotOffset), identifier);
    JobSubmitOptions options;
    options.mode = 1;
    options.batchSize = count * 2;
    options.threadFlags = BSD3DResourceCreator_bCreateBypassHeap;
    JobTicket* ticket = BSD3DResourceCreator_AddBufferToCreate(manager->queue, options, completion);
    entry->identifier = identifier;
    entry->ticket = ticket;
    entry->state = 1;
    return entry;
}
}   // namespace ns_BSGraphics_Renderer_CreateLineShape

// @f4 0x141d0cfd0
namespace ns_BSGraphics_Renderer_DrawLineShape {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class LineShape : public TriShape {};

    struct __declspec(align(16)) RendererShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawLineShape(LineShape*, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0cfd0
void BSGraphics::Renderer::DrawLineShape(LineShape* apLineShape, unsigned int auiNumLines)
{
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    const unsigned __int64 vertexDesc = apLineShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apLineShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apLineShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apLineShape->pIB->DataOffset);

    unsigned int uistride = static_cast<unsigned int>((apLineShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apLineShape->pVB->DataOffset;
    WaitBufferUntilReady(apLineShape->pVB, BSGraphics_pContext);
    BSGraphics_pContext->IASetVertexBuffers(0, 1, &apLineShape->pVB->pBuffer, &uistride, &uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumLines * 2, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_DrawLineShape

// @f4 0x141d0d0f0
namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_LineShape {
// Object whose word at offset 0x18 is bumped atomically by BSGraphics_Renderer_IncRef_BSGraphics_LineShape.
struct UnkObject18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
};

// 32-bit atomic increment intrinsic.
extern "C" long _InterlockedIncrement(int volatile*);

void BSGraphics_Renderer_IncRef_BSGraphics_LineShape(void* context, UnkObject18* object)
{
    _InterlockedIncrement(&object->unk18);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_LineShape

// @f4 0x141d0d100
namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_LineShape {
struct Arg1;
struct Object;
struct Type2_10;
struct Type3_8;

struct Arg1
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	volatile long u18;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x38];
	volatile long u38;
};

struct Type3_8
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 BSGraphics_LineShapeCache_pAlloc;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(unsigned __int64, Arg1*);

void BSGraphics_Renderer_DecRef_BSGraphics_LineShape(Object* apThis, Arg1* apArg1)
{
	if (!_InterlockedDecrement(&apArg1->u18))
	{
	Type2_10* v0 = (Type2_10*)apArg1->p10;
	if (!_InterlockedDecrement(&apArg1->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v0);
	}
	Type3_8* v1 = (Type3_8*)apArg1->p8;
	if (!_InterlockedDecrement(&apArg1->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(BSGraphics_LineShapeCache_pAlloc, apArg1);
	}
}
}   // namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_LineShape

// @f4 0x141d0d170
namespace ns_BSGraphics_Renderer_CreateDynamicLineShape_NiStream_u_int64_u_int_u_int {
// Returns a null pointer.
void *BSGraphics_Renderer_CreateDynamicLineShape()
{
    return 0;
}
}   // namespace ns_BSGraphics_Renderer_CreateDynamicLineShape_NiStream_u_int64_u_int_u_int

// @f4 0x141d0d180
namespace ns_BSGraphics_Renderer_CreateDynamicLineShape_void_u_int_u_int64_u_int_u_short_u_int {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* BSGraphics_DynamicLineShapeCache_pAlloc;
extern __declspec(thread) unsigned char BSD3DResourceCreator_bCreateBypassHeap;

namespace BSGraphics
{
    class LineShape
    {
    public:
        LineShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class DynamicLineShape : public LineShape
    {
    public:
        DynamicLineShape() : uiDynamicBufferOffset(0), uiDynamicBufferSize(0), DynamicBufferIndex(~0u) {}
        unsigned int uiDynamicBufferOffset;
        unsigned int uiDynamicBufferSize;
        unsigned int DynamicBufferIndex;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        DynamicLineShape* CreateDynamicLineShape(void*, unsigned int, unsigned __int64, unsigned int, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0d180
BSGraphics::DynamicLineShape* BSGraphics::Renderer::CreateDynamicLineShape(void* apStaticData, unsigned int auiStaticDataSize,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    DynamicLineShape* shape = new (BSGraphics_DynamicLineShapeCache_pAlloc->Allocate()) DynamicLineShape;
    shape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = BSD3DResourceCreator_bCreateBypassHeap;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    shape->uiDynamicBufferOffset = ~0u;
    shape->uiDynamicBufferSize = static_cast<unsigned int>((auiVertexDesc >> 2) & 0x3C) * auiVertexCount;
    return shape;
}
}   // namespace ns_BSGraphics_Renderer_CreateDynamicLineShape_void_u_int_u_int64_u_int_u_short_u_int

// @f4 0x141d0d290
namespace ns_BSGraphics_Renderer_MapDynamicLineShapeDynamicData {
struct Context;
struct Params
{
	char pad[0x20];
	uint32_t a;     // 0x20
	uint32_t count; // 0x24
	uint32_t b;     // 0x28
};

extern __declspec(thread) Context* BSGraphics_pContext;

void BSGraphics_AllocateAndMapDynamicVertexBuffer(Context* ctx, uint32_t count, uint32_t* a, uint32_t* b);

void BSGraphics_Renderer_MapDynamicLineShapeDynamicData(void* unused, Params* params, uint32_t count)
{
	if (!count)
		count = params->count;
	BSGraphics_AllocateAndMapDynamicVertexBuffer(BSGraphics_pContext, count, &params->a, &params->b);
}
}   // namespace ns_BSGraphics_Renderer_MapDynamicLineShapeDynamicData

// @f4 0x141d0d2d0
namespace ns_BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData {
// Caller-supplied record whose dispatch index lives at +0x28.
struct DispatchArgs {
    uint8_t reserved00[0x28];
    uint32_t index;
};

struct Dispatcher;

// Vtable of the per-thread dispatcher; the handler slot is at +0x78.
struct DispatcherVtbl {
    uint8_t reserved00[0x78];
    void (*handler)(Dispatcher* self, void* element, int zero);
};

// The dispatcher object exposes its vtable as the first field.
struct Dispatcher {
    DispatcherVtbl* vtable;
};

// Table whose pointer array begins at +0x2d90.
struct HandlerTable {
    uint8_t reserved00[0x2d90];
    void* items[1];
};

// Per-thread slots at TLS offsets 0xb18 and 0xb20.
extern "C" __declspec(thread) Dispatcher* BSGraphics_pContext_global;
extern "C" __declspec(thread) HandlerTable* BSGraphics_pCurContext_global;

// Routes one element from the per-thread table through the per-thread dispatcher.
void BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData(void* unused, DispatchArgs* args)
{
    uint32_t index = args->index;
    Dispatcher* dispatcher = BSGraphics_pContext_global;
    HandlerTable* table = BSGraphics_pCurContext_global;
    void* element = table->items[index];
    dispatcher->vtable->handler(dispatcher, element, 0);
}
}   // namespace ns_BSGraphics_Renderer_UnmapDynamicLineShapeDynamicData

// @f4 0x141d0d320
namespace ns_BSGraphics_Renderer_DrawDynamicLineShape {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class LineShape : public TriShape {};

    class DynamicLineShape : public LineShape
    {
    public:
        unsigned int uiDynamicBufferOffset, uiDynamicBufferSize, DynamicBufferIndex;
    };

    struct __declspec(align(16)) RendererShadowState
    {
    public:
        union {
            unsigned int dirtyFlags;
            unsigned char storage[0x910];
        };

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState, lastDrawCallShadowState;
        ID3D11Buffer* dynamicVertexBuffer[8];
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawDynamicLineShape(DynamicLineShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d0d320
void BSGraphics::Renderer::DrawDynamicLineShape(DynamicLineShape* apLineShape, unsigned int auiStartIndex,
                                                unsigned int auiNumLines)
{
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    const unsigned __int64 vertexDesc = apLineShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apLineShape->pIB, BSGraphics_pContext);
    BSGraphics_pContext->IASetIndexBuffer(apLineShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apLineShape->pIB->DataOffset);

    unsigned int uistride[2] = {
        static_cast<unsigned int>((apLineShape->uiVertexDesc << 2) & 0x3C),
        static_cast<unsigned int>((apLineShape->uiVertexDesc >> 2) & 0x3C)
    };
    unsigned int uioffset[2] = {apLineShape->pVB->DataOffset, apLineShape->uiDynamicBufferOffset};
    WaitBufferUntilReady(apLineShape->pVB, BSGraphics_pContext);
    ID3D11Buffer* pbuffers[2] = {
        apLineShape->pVB->pBuffer,
        BSGraphics_pCurContext->dynamicVertexBuffer[apLineShape->DynamicBufferIndex]
    };
    BSGraphics_pContext->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    BSGraphics_pContext->DrawIndexed(auiNumLines * 2, auiStartIndex, 0);
    apLineShape->uiDynamicBufferOffset = ~0u;
}
}   // namespace ns_BSGraphics_Renderer_DrawDynamicLineShape

// @f4 0x141d0d4b0
namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_DynamicLineShape {
struct ReferencePolicy;

struct SharedState
{
    uintptr_t ownerState;
    uintptr_t resourceState;
    uintptr_t cleanupState;
    volatile long referenceCount;
};

void BSGraphics_Renderer_IncRef_BSGraphics_DynamicLineShape(ReferencePolicy*, SharedState* state)
{
    _InterlockedIncrement(&state->referenceCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_DynamicLineShape

// @f4 0x141d0d4c0
namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_DynamicLineShape {
struct Arg1;
struct Object;
struct Type2_10;
struct Type3_8;

struct Arg1
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	volatile long u18;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x38];
	volatile long u38;
};

struct Type3_8
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 BSGraphics_DynamicLineShapeCache_pAlloc;
void BSD3DResourceCreator_AddBufferToRelease(unsigned __int64, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_3(unsigned __int64, Arg1*);

void BSGraphics_Renderer_DecRef_BSGraphics_DynamicLineShape(Object* apThis, Arg1* apArg1)
{
	if (!_InterlockedDecrement(&apArg1->u18))
	{
	Type2_10* v0 = (Type2_10*)apArg1->p10;
	if (!_InterlockedDecrement(&apArg1->p10->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v0);
	}
	Type3_8* v1 = (Type3_8*)apArg1->p8;
	if (!_InterlockedDecrement(&apArg1->p8->u38))
	{
	BSD3DResourceCreator_AddBufferToRelease(apThis->u18, v1);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_3(BSGraphics_DynamicLineShapeCache_pAlloc, apArg1);
	}
}
}   // namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_DynamicLineShape

// @f4 0x141d0d890
namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_VertexBuffer {
// Object whose shared counter lives at offset 0x38.
struct RefCountedObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    long refCount;
};

// Atomically raises the object's reference count.
void BSGraphics_Renderer_IncRef_BSGraphics_VertexBuffer(void* unused, RefCountedObject* obj)
{
    _InterlockedIncrement(&obj->refCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_VertexBuffer

// @f4 0x141d0d8a0
namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_VertexBuffer {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_BSGraphics_VertexBuffer(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_VertexBuffer

// @f4 0x141d0d910
namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_IndexBuffer {
// A reference-counted object: its reference count is the 32-bit field at offset
// 0x38. The fields before it are not identified yet.
struct RefCountedObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    volatile long refCount;
};
static_assert(offsetof(RefCountedObject, refCount) == 0x38, "");

// A handle that owns a reference to a RefCountedObject (its pointer sits at
// offset 0x18). Sibling functions in this block add and drop the reference
// count; when the count reaches zero the object is handed to its manager for
// deletion.
class RefCountedObjectHandle {
public:
    void BSGraphics_Renderer_IncRef_BSGraphics_IndexBuffer(RefCountedObject* object);
};

// Takes an additional reference on the object.
void RefCountedObjectHandle::BSGraphics_Renderer_IncRef_BSGraphics_IndexBuffer(RefCountedObject* object)
{
    _InterlockedIncrement(&object->refCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_IndexBuffer

// @f4 0x141d0d920
namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_IndexBuffer

// @f4 0x141d0d940
namespace ns_BSGraphics_Renderer_CSSetBufferUAV_u_int_BSGraphics_VertexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_CSSetBufferUAV(int, void*);

void BSGraphics_Renderer_CSSetBufferUAV_u_int_BSGraphics_VertexBuffer(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_CSSetBufferUAV(apArg2, apArg3);
}
}   // namespace ns_BSGraphics_Renderer_CSSetBufferUAV_u_int_BSGraphics_VertexBuffer

// @f4 0x141d0d980
namespace ns_BSGraphics_Renderer_CSSetBufferSR_u_int_BSGraphics_VertexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_CSSetBufferSR(int, void*);

void BSGraphics_Renderer_CSSetBufferSR_u_int_BSGraphics_VertexBuffer(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_CSSetBufferSR(apArg2, apArg3);
}
}   // namespace ns_BSGraphics_Renderer_CSSetBufferSR_u_int_BSGraphics_VertexBuffer

// @f4 0x141d0d9c0
namespace ns_BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_VertexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_VertexBuffer(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_VSSetBufferSR(apArg2, apArg3);
}
}   // namespace ns_BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_VertexBuffer

// @f4 0x141d0da00
namespace ns_BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_IndexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_IndexBuffer(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_VSSetBufferSR(apArg2, apArg3);
}
}   // namespace ns_BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_IndexBuffer

// @f4 0x141d0da40
namespace ns_BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_ByteBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_VSSetBufferSR(int, void*);

void BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_ByteBuffer(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_VSSetBufferSR(apArg2, apArg3);
}
}   // namespace ns_BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_ByteBuffer

// @f4 0x141d0da80
namespace ns_BSGraphics_Renderer_CreateByteBuffer {
class BSD3DResourceCreator;
namespace BSGraphics {
class Buffer;
class ByteBuffer;
class Renderer;
}
namespace BSGraphics {
class Renderer {
public:
    BSGraphics::ByteBuffer * CreateByteBuffer(unsigned int aDataSize, void const * apData);
};
}
class BSD3DResourceCreator {
public:
    struct BufferCreationRequest;
public:
    BSGraphics::Buffer * AddBufferToCreate(BSD3DResourceCreator::BufferCreationRequest const &, void const *);
};

extern int64_t BSGraphics_pData;
extern __declspec(thread) uint8_t BSD3DResourceCreator_bCreateBypassHeap;

void BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141d0da80
BSGraphics::ByteBuffer * BSGraphics::Renderer::CreateByteBuffer(unsigned int aDataSize, void const * apData)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a2 = (uint8_t *)apData;
    uint8_t *v1;
    struct { uint8_t f0[8]; uint32_t f1; uint32_t f2; uint8_t f3; } m_s28;

    m_s28.f1 = 2;
    m_s28.f2 = aDataSize;
    m_s28.f3 = BSD3DResourceCreator_bCreateBypassHeap;
    v1 = ((uint8_t *)(((BSD3DResourceCreator *)(*(uint8_t **)(self + 0x18)))->AddBufferToCreate(*(BSD3DResourceCreator::BufferCreationRequest const *)(m_s28.f0), (void const *)(a2))));
    BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(*(uint8_t **)(BSGraphics_pData + 8),v1);
    return (BSGraphics::ByteBuffer *)((uint8_t *)v1);
}
}   // namespace ns_BSGraphics_Renderer_CreateByteBuffer

// @f4 0x141d0daf0
namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_ByteBuffer {
// Object handed over in the second argument register; only its counter field is known here.
struct RefCountedTarget {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    long refCount;
};

static_assert(offsetof(RefCountedTarget, refCount) == 0x38, "counter sits at 0x38");

// Atomically bumps the target's reference counter.
void BSGraphics_Renderer_IncRef_BSGraphics_ByteBuffer(void* self, RefCountedTarget* target) {
    _InterlockedIncrement(&target->refCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_ByteBuffer

// @f4 0x141d0db00
namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_ByteBuffer {
void BSD3DResourceCreator_AddBufferToRelease(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void BSGraphics_Renderer_DecRef_BSGraphics_ByteBuffer(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        BSD3DResourceCreator_AddBufferToRelease(owner->target);
}
}   // namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_ByteBuffer

// @f4 0x141d0db20
namespace ns_BSGraphics_Renderer_CreateBufferSR_BSGraphics_ByteBuffer {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(void* rcx);

void BSGraphics_Renderer_CreateBufferSR_BSGraphics_ByteBuffer() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);

    BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(target);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferSR_BSGraphics_ByteBuffer

// @f4 0x141d0db40
namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_ByteBuffer {
void BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(void* manager);
void BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_ByteBuffer(void* source, Context* context)
{
    if (context->firstCount > 0u)
        BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(BSGraphics_pData->unknown008);
    if (context->secondCount > 0u)
        BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(BSGraphics_pData->unknown008, context);
}
}   // namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_ByteBuffer

// @f4 0x141d0db90
namespace ns_BSGraphics_Renderer_CreateBufferSR_BSGraphics_VertexBuffer {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(void* rcx);

void BSGraphics_Renderer_CreateBufferSR_BSGraphics_VertexBuffer() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);

    BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(target);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferSR_BSGraphics_VertexBuffer

// @f4 0x141d0dbb0
namespace ns_BSGraphics_Renderer_CreateBufferUAV_BSGraphics_VertexBuffer {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Buffer(void* rcx);

void BSGraphics_Renderer_CreateBufferUAV_BSGraphics_VertexBuffer() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);

    BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Buffer(target);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferUAV_BSGraphics_VertexBuffer

// @f4 0x141d0dbd0
namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_VertexBuffer {
void BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(void* manager);
void BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_VertexBuffer(void* source, Context* context)
{
    if (context->firstCount > 0u)
        BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(BSGraphics_pData->unknown008);
    if (context->secondCount > 0u)
        BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(BSGraphics_pData->unknown008, context);
}
}   // namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_VertexBuffer

// @f4 0x141d0dc20
namespace ns_BSGraphics_Renderer_CSSetBufferUAV_u_int_BSGraphics_IndexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_CSSetBufferUAV(int, void*);

void BSGraphics_Renderer_CSSetBufferUAV_u_int_BSGraphics_IndexBuffer(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_CSSetBufferUAV(apArg2, apArg3);
}
}   // namespace ns_BSGraphics_Renderer_CSSetBufferUAV_u_int_BSGraphics_IndexBuffer

// @f4 0x141d0dc60
namespace ns_BSGraphics_Renderer_CSSetBufferSR_u_int_BSGraphics_IndexBuffer {
extern void* BSGraphics_pImmediateContext;
void BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(void*, void*, void*);
void BSGraphics_CSSetBufferSR(int, void*);

void BSGraphics_Renderer_CSSetBufferSR_u_int_BSGraphics_IndexBuffer(void* apArg1, int apArg2, void* apArg3)
{
    BSGraphics_WaitBufferUntilReady_BSGraphics_Buffer_ID3D11DeviceContext(apArg3, BSGraphics_pImmediateContext, apArg3);
    BSGraphics_CSSetBufferSR(apArg2, apArg3);
}
}   // namespace ns_BSGraphics_Renderer_CSSetBufferSR_u_int_BSGraphics_IndexBuffer

// @f4 0x141d0dca0
namespace ns_BSGraphics_Renderer_CreateBufferSR_BSGraphics_IndexBuffer {
// BSGraphics_Renderer_CreateBufferSR_BSGraphics_IndexBuffer: 16 bytes.
// src: disasm analysis - global pointer chain tail call
extern "C" void* BSGraphics_pData;
extern "C" void BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(void*);

void BSGraphics_Renderer_CreateBufferSR_BSGraphics_IndexBuffer(void)
{
    void* rcx = *reinterpret_cast<void**>(&BSGraphics_pData);
    rcx = *reinterpret_cast<void**>(reinterpret_cast<char*>(rcx) + 8);
    BSD3DResourceCreator_AddSRVToCreate_BSGraphics_Buffer(rcx);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferSR_BSGraphics_IndexBuffer

// @f4 0x141d0dcc0
namespace ns_BSGraphics_Renderer_CreateBufferUAV_BSGraphics_IndexBuffer {
extern "C" {
    extern void* BSGraphics_pData;
}

extern "C" void BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Buffer(void* rcx);

void BSGraphics_Renderer_CreateBufferUAV_BSGraphics_IndexBuffer() {
    void* base = BSGraphics_pData;
    void* target = *(void**)((uint8_t*)base + 0x8);

    BSD3DResourceCreator_AddUAVToCreate_BSGraphics_Buffer(target);
}
}   // namespace ns_BSGraphics_Renderer_CreateBufferUAV_BSGraphics_IndexBuffer

// @f4 0x141d0dce0
namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer {
void BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(void* manager);
void BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* BSGraphics_pData;
}

void BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer(void* source, Context* context)
{
    if (context->firstCount > 0u)
        BSD3DResourceCreator_AddSRVToRelease_BSGraphics_Buffer(BSGraphics_pData->unknown008);
    if (context->secondCount > 0u)
        BSD3DResourceCreator_AddUAVToRelease_BSGraphics_Buffer(BSGraphics_pData->unknown008, context);
}
}   // namespace ns_BSGraphics_Renderer_ClearBufferUAVSRV_BSGraphics_IndexBuffer

// @f4 0x141d0dd30
namespace ns_BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void BSGraphics_CreateTriShapeDataAccess(unsigned __int64, unsigned __int64);

void BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool(void*, Arg1* apArg1)
{
	BSGraphics_CreateTriShapeDataAccess(apArg1->u8, apArg1->u10);
}
}   // namespace ns_BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool

// @f4 0x141d0dd50
namespace ns_BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void BSGraphics_CreateTriShapeDataAccess(unsigned __int64, unsigned __int64);

void BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(void*, Arg1* apArg1)
{
	BSGraphics_CreateTriShapeDataAccess(apArg1->u8, apArg1->u10);
}
}   // namespace ns_BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess

// @f4 0x141d0dd70
namespace ns_BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_IndexBuffer_bool {
void BSGraphics_CreateTriShapeDataAccess(int);

void BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_IndexBuffer_bool()
{
    BSGraphics_CreateTriShapeDataAccess(0);
}
}   // namespace ns_BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_IndexBuffer_bool

// @f4 0x141d0dd80
namespace ns_BSGraphics_Renderer_GetTriShapeDataIsReady {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
        bool invalidCpuData, heapAllocated;
        volatile bool pendingCopy;
    };


    class TriShapeDataAccess
    {
    public:
        ID3D11Query* pQuery;
        ID3D11Buffer* pBuffer;
        Buffer* pVB;
        Buffer* pIB;
        unsigned int uiVBSize;
        void* pData;
        unsigned short* pIndices;
    };

    struct RendererData
    {
        char unk0000[0x2580];
        CRITICAL_SECTION rendererLock;
    };

    class Renderer
    {
    public:
        bool GetTriShapeDataIsReady(TriShapeDataAccess* apTSDA);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11DeviceContext* BSGraphics_pImmediateContext;

// src: PC_PDB_2019 0x141d0dd80
bool BSGraphics::Renderer::GetTriShapeDataIsReady(TriShapeDataAccess* apTSDA)
{
    if (!apTSDA->pQuery || apTSDA->pData)
        return true;

    EnterCriticalSection(&Data.rendererLock);
    BOOL bdata;
    bool ready = BSGraphics_pImmediateContext->GetData(apTSDA->pQuery, &bdata, sizeof(bdata), 0) == S_OK && bdata == TRUE;
    if (ready) {
        D3D11_MAPPED_SUBRESOURCE msr;
        BSGraphics_pImmediateContext->Map(apTSDA->pBuffer, 0, D3D11_MAP_READ, 0, &msr);
        apTSDA->pData = msr.pData;
        if (apTSDA->pVB && apTSDA->pVB->invalidCpuData && apTSDA->pVB->pData) {
            memcpy_s(apTSDA->pVB->pData, apTSDA->pVB->uiDataSize, msr.pData, apTSDA->pVB->uiDataSize);
            apTSDA->pVB->invalidCpuData = false;
        }
        if (apTSDA->pIB && apTSDA->pIB->invalidCpuData && apTSDA->pIB->pData) {
            memcpy_s(apTSDA->pIB->pData, apTSDA->pIB->uiDataSize,
                     static_cast<unsigned char*>(msr.pData) + apTSDA->uiVBSize, apTSDA->pIB->uiDataSize);
            apTSDA->pIB->invalidCpuData = false;
        }
    }
    LeaveCriticalSection(&Data.rendererLock);
    return ready;
}
}   // namespace ns_BSGraphics_Renderer_GetTriShapeDataIsReady

// @f4 0x141d0dec0
namespace ns_BSGraphics_Renderer_ReleaseTriShapeDataAccess {
struct Arg1;
struct Object;
class Type2_0;
class Type;
class Type4_8;

struct Arg1
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Member2590_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x2590];
	Member2590_Object k2590;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15(Type4_8*, unsigned int);
};

class Type4_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern Type* BSGraphics_pImmediateContext;
extern unsigned __int64 BSGraphics_TriShapeDataAccessCache_pAlloc;
extern char EventQueryPool_2[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
unsigned char BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(void*, Type2_0*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_4(unsigned __int64, Arg1*);

void BSGraphics_Renderer_ReleaseTriShapeDataAccess(Object* apThis, Arg1* apArg1)
{
	if (apArg1->p0)
	{
	EnterCriticalSection(&apThis->k2590);
	Type2_0* v0 = apArg1->p0;
	unsigned char r1 = BSTLocklessQueue_PtrMultiProdCons_ID3D11Query_256_0_TryAdd(EventQueryPool_2, apArg1->p0);
	if (!(unsigned char)r1)
	{
	v0->V2();
	}
	BSGraphics_pImmediateContext->V15(apArg1->p8, 0);
	apArg1->p8->V2();
	LeaveCriticalSection(&apThis->k2590);
	}
	BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer_4(BSGraphics_TriShapeDataAccessCache_pAlloc, apArg1);
}
}   // namespace ns_BSGraphics_Renderer_ReleaseTriShapeDataAccess

// @f4 0x141d0df60
namespace ns_BSGraphics_Renderer_InvalidateBuffer {
// Object whose flag byte at 0x4c is set; the rest of the layout is not known yet.
struct FlagWriteTarget {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uint32_t unk48;
    uint8_t unk4C;
};

static_assert(offsetof(FlagWriteTarget, unk4C) == 0x4c, "flag byte offset");

void BSGraphics_Renderer_InvalidateBuffer(void* unused, FlagWriteTarget* target) {
    target->unk4C = 1;
}
}   // namespace ns_BSGraphics_Renderer_InvalidateBuffer

// @f4 0x141d0df70
namespace ns_BSGraphics_Renderer_ConvertTriShapeToDynamicTriShape {
class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int N, class A, class L>
    class TLockingUserPool
    {
    public:
        void* Allocate() throw();
    };
}

extern BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* BSGraphics_DynamicTriShapeCache_pAlloc;

namespace BSGraphics
{
    struct ResourceCacheAllocator {};

    struct VertexBuffer { char pad[0x38]; long uiRefCount; };
    struct IndexBuffer { char pad[0x38]; long uiRefCount; };

    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}
        uint64_t uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        uint32_t uiRefCount;
    };

    class DynamicTriShape : public TriShape
    {
    public:
        DynamicTriShape() : uiDynamicBufferSize(0) {}
        static void* operator new(size_t) { return BSGraphics_DynamicTriShapeCache_pAlloc->Allocate(); }
        uint32_t uiDynamicBufferSize;
    };

    class Renderer
    {
    public:
        DynamicTriShape* ConvertTriShapeToDynamicTriShape(TriShape* apTriShape, unsigned int auiVertexCount);
    };

    // src: PC_PDB_2019 0x141d0df70
    DynamicTriShape* Renderer::ConvertTriShapeToDynamicTriShape(TriShape* apTriShape, unsigned int auiVertexCount)
    {
        DynamicTriShape* pDynamic = new DynamicTriShape();
        pDynamic->pIB = apTriShape->pIB;
        pDynamic->pVB = apTriShape->pVB;
        pDynamic->uiRefCount = 1;
        pDynamic->uiVertexDesc = apTriShape->uiVertexDesc;
        pDynamic->uiDynamicBufferSize = (uint32_t)((apTriShape->uiVertexDesc >> 2) & 0x3c) * auiVertexCount;
        _InterlockedIncrement(&apTriShape->pIB->uiRefCount);
        _InterlockedIncrement(&apTriShape->pVB->uiRefCount);
        return pDynamic;
    }
}
}   // namespace ns_BSGraphics_Renderer_ConvertTriShapeToDynamicTriShape

// @f4 0x141d0f050
namespace ns_BSGraphics_Renderer_CreateTextureFromFile {
struct ID3D11Device;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Texture2D;

namespace DirectX
{
    struct TexMetadata { uint64_t data[7]; };
    struct Image { uint64_t data[10]; };
    class ScratchImage
    {
    public:
        uint64_t data[12];
        ScratchImage() { data[0]=0; data[1]=0; data[9]=0; data[10]=0; }
        ~ScratchImage() { Release(); }
        void Release();
    };
    long LoadFromDDSFile(const wchar_t*, unsigned long, TexMetadata*, ScratchImage&);
    long LoadFromTGAFile(const wchar_t*, TexMetadata*, ScratchImage&);
    long LoadFromWICFile(const wchar_t*, unsigned long, TexMetadata*, ScratchImage&);
    long CreateShaderResourceView(ID3D11Device*, const Image*, size_t, const TexMetadata&, ID3D11ShaderResourceView**);
}

namespace BSGraphics
{
    enum class TextureFileFormat { Unknown = -1, Other = 0, PNG = 1, TGA = 2, WIC = 3, DDS = 4 };

    struct Texture
    {
        void* fields[6];
        unsigned int pendingRequests;
        unsigned int uiRefCount;
        unsigned int uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RendererData
    {
        void* poolHolder;
        uint8_t pad[0x40];
        void* device;
    };

    struct Renderer
    {
        bool bSkipNextPresent;
        uint8_t pad01[7];
        void* ResetRenderTargets;
        RendererData Data;
        Texture* CreateTextureFromFile(char const*, TextureFileFormat, bool);
    };
}

extern unsigned int BSGraphics_gState_uiFrameCount;
extern void* BSGraphics_pDevice;
extern "C" __declspec(dllimport) size_t __stdcall mbstowcs(wchar_t*, const char*, size_t);
extern "C" void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_5(void*);

// src: PC_PDB_2019 0x141d0f050
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromFile(char const* apFilename, BSGraphics::TextureFileFormat eFormat, bool abSupportUnorderedAccess)
{
    wchar_t pfilenameW[0x104];
    mbstowcs(pfilenameW, apFilename, 0x104);
    DirectX::ScratchImage image;
    DirectX::TexMetadata data;
    memset(&data, 0, sizeof(data));

    switch (eFormat)
    {
    case TextureFileFormat::DDS: DirectX::LoadFromDDSFile(pfilenameW, 0, &data, image); break;
    case TextureFileFormat::TGA: DirectX::LoadFromTGAFile(pfilenameW, &data, image); break;
    case TextureFileFormat::WIC:
    case TextureFileFormat::PNG:
    case TextureFileFormat::Other: DirectX::LoadFromWICFile(pfilenameW, 0, &data, image); break;
    default: break;
    }

    ID3D11ShaderResourceView* pview = 0;
    BSGraphics::Texture* presource = 0;
    ID3D11Device* dev = *(ID3D11Device**)((char*)this + 0x58);
    if (DirectX::CreateShaderResourceView(dev, (const DirectX::Image*)image.data[9], image.data[0], data, &pview) >= 0)
    {
        void* pool = *(void**)((char*)this + 0x18);
        void* raw = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer_5(*(void**)((char*)pool + 0x90));
        if (raw)
        {
            ((unsigned long long*)raw)[0] = 0;
            ((unsigned long long*)raw)[1] = 0;
            ((unsigned long long*)raw)[2] = 0;
            ((unsigned long long*)raw)[3] = 0;
            ((unsigned long long*)raw)[4] = 0;
            ((unsigned long long*)raw)[5] = 0;
            ((unsigned long long*)raw)[6] = 0;
            Texture* tex = (Texture*)raw;
            tex->uiCreationFrame = BSGraphics_gState_uiFrameCount;
            tex->uiMinLOD = 0; tex->uiDegradeLevel = 0; tex->usDesiredDegradeLevel = 0; tex->usFlags = 0;
            presource = (BSGraphics::Texture*)raw;
        }
        *(unsigned int*)((char*)presource + 0x34) = 1;
        *(void**)presource = pview;
        if (abSupportUnorderedAccess)
        {
            void* deviceChild;
            void** manager;
            ((void(__fastcall**)(ID3D11ShaderResourceView*, void**))*(void**)pview)[7](pview, &deviceChild);
            manager = (void**)BSGraphics_pDevice;
            ((void(__fastcall**)(void*, void*, void*, void*))*manager)[8](manager, deviceChild, 0, (char*)presource + 0x10);
            ((void(__fastcall**)(void*))*(void**)deviceChild)[2](deviceChild);
        }
    }
    return presource;
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureFromFile

// @f4 0x141d0f210
namespace ns_BSGraphics_Renderer_GetTextureInfoFromFile {
// BSGraphics::Renderer::GetTextureInfoFromFile  // src: PDB 1.10.155
// Reads a texture file's metadata (DDS, TGA or WIC) into arInfo_out.

namespace DirectX {
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    uint32_t miscFlags2;
    uint32_t format;
    uint32_t dimension;
};
}

struct TextureInfo {  // src: PDB 1.10.155
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiMipmapLevels;
};

extern "C" int DirectX_GetMetadataFromDDSFile(const wchar_t* filename, int flags, DirectX::TexMetadata* metadata);   // DirectX::GetMetadataFromDDSFile
extern "C" int DirectX_GetMetadataFromTGAFile(const wchar_t* filename, DirectX::TexMetadata* metadata);               // DirectX::GetMetadataFromTGAFile
extern "C" int DirectX_GetMetadataFromWICFile(const wchar_t* filename, int flags, DirectX::TexMetadata* metadata);   // DirectX::GetMetadataFromWICFile

extern "C" char BSGraphics_Renderer_GetTextureInfoFromFile(void* renderer, const char* filename, int format, TextureInfo* info)
{
    wchar_t filenameW[264];
    mbstowcs(filenameW, filename, 0x104);

    DirectX::TexMetadata data = { 0 };

    size_t width = 0;
    size_t height = 0;
    size_t mipLevels = 0;

    int result = 0;
    switch (format) {
    case 0:
    case 1:
    case 3:
        result = DirectX_GetMetadataFromWICFile(filenameW, 0, &data);
        break;
    case 2:
        result = DirectX_GetMetadataFromTGAFile(filenameW, &data);
        break;
    case 4:
        result = DirectX_GetMetadataFromDDSFile(filenameW, 0, &data);
        break;
    }
    if (result >= 0) {
        mipLevels = data.mipLevels;
        height = data.height;
        width = data.width;
    } else {
        return 0;
    }

    info->uiHeight = (uint32_t)height;
    info->uiWidth = (uint32_t)width;
    info->uiMipmapLevels = (uint32_t)mipLevels;
    return 1;
}
}   // namespace ns_BSGraphics_Renderer_GetTextureInfoFromFile

// @f4 0x141d0f2f0
namespace ns_BSGraphics_Renderer_MapTexture {
struct Arg1;
class Type;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned int V14(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) Type* BSGraphics_pContext;

unsigned char BSGraphics_Renderer_MapTexture(void*, Arg1* apArg1, unsigned int auiArg2, unsigned __int64 auiArg3)
{
	if (apArg1)
	{
	unsigned int r0 = BSGraphics_pContext->V14(apArg1->u8, 0, (unsigned int)auiArg2, 0, auiArg3);
	return !(unsigned int)r0;
	}
	return 0;
}
}   // namespace ns_BSGraphics_Renderer_MapTexture

// @f4 0x141d0f350
namespace ns_BSGraphics_Renderer_UnmapTexture {
class DispatchInterface_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern __declspec(thread) uint64_t BSGraphics_pContext;

void BSGraphics_Renderer_UnmapTexture(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint64_t value341 = BSGraphics_pContext;
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value341);
        reinterpret_cast<DispatchInterface_2c*>(value341)->Invoke(value201, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_UnmapTexture

// @f4 0x141d0f390
namespace ns_BSGraphics_Renderer_CopyTexture {
struct Node
{
    int minX;
    int minY;
    int unused;
    int maxX;
    int maxY;
    int flag;
};

struct Source
{
    void* vtable;
    void* handle;
};

class Dispatcher;
extern __declspec(thread) Dispatcher* BSGraphics_pContext;

class Dispatcher
{
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void dispatch(void* a, int b, int c, int d, int e, void* f, int g, Node* h) = 0;
};

void BSGraphics_Renderer_CopyTexture(void* self, Source* src, Source* dst, int a4, int a5, int a6, int a7)
{
    Node node;
    node.minX = a4;
    node.minY = a5;
    node.unused = 0;
    node.maxX = a6 + a4;
    node.maxY = a7 + a5;
    node.flag = 1;

    BSGraphics_pContext->dispatch(dst->handle, 0, a4, a5, 0, src->handle, 0, &node);
}
}   // namespace ns_BSGraphics_Renderer_CopyTexture

// @f4 0x141d0f440
namespace ns_BSGraphics_Renderer_SaveTextureToFile {
// Asks the source for an object (virtual slot 7 hands it back through an out pointer), passes it on with the
// caller's arguments to BSGraphics_SaveD3D11TextureToFile, then lets it go (virtual slot 2).
struct Handle
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Release();
};

struct Source
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Acquire(Handle** a_out);
};

void BSGraphics_SaveD3D11TextureToFile(Handle* a_handle, void* a_data, uint32_t a_index, bool a_flag1, bool a_flag2);

struct Forwarder
{
	void BSGraphics_Renderer_SaveTextureToFile(Source** a_source, void* a_data, uint32_t a_index, bool a_flag1, bool a_flag2);
};

void Forwarder::BSGraphics_Renderer_SaveTextureToFile(Source** a_source, void* a_data, uint32_t a_index, bool a_flag1, bool a_flag2)
{
	Handle* handle;
	(*a_source)->Acquire(&handle);
	BSGraphics_SaveD3D11TextureToFile(handle, a_data, a_index, a_flag1, a_flag2);
	handle->Release();
}
}   // namespace ns_BSGraphics_Renderer_SaveTextureToFile

// @f4 0x141d0f4a0
namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_Texture {
// A reference-counted object. The 32-bit reference count sits at offset 0x34; the
// state that precedes it is unknown.
struct RefObject {
    const void* vtable;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    volatile long refCount; // 0x34
};

static_assert(offsetof(RefObject, refCount) == 0x34, "refCount is at 0x34");

// Windows atomic increment; the compiler lowers a call to it to a locked increment.
extern "C" long __cdecl _InterlockedIncrement(volatile long* Addend);

// BSGraphics_Renderer_IncRef_BSGraphics_Texture: 5 bytes. Adds one reference to the object.
void BSGraphics_Renderer_IncRef_BSGraphics_Texture(void* owner, RefObject* object) {
    _InterlockedIncrement(&object->refCount);
}
}   // namespace ns_BSGraphics_Renderer_IncRef_BSGraphics_Texture

// @f4 0x141d0f4b0
namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_Texture {
uint64_t BSD3DResourceCreator_AddTextureToRelease(uint64_t);

void BSGraphics_Renderer_DecRef_BSGraphics_Texture(uint64_t arg1, uint64_t arg2)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg2 + 0x34)->fetch_sub(1) - 1);
    if (atomicValue1 != 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    BSD3DResourceCreator_AddTextureToRelease(value2);
    return;
}
}   // namespace ns_BSGraphics_Renderer_DecRef_BSGraphics_Texture

// @f4 0x141d0f4d0
namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphics_Texture_u_int_u_int {
struct Pair { uint32_t first; uint32_t second; char pad[0x20]; };

struct Inner
{
	virtual void v00(); virtual void v01();
	virtual void Release();                         // +0x10 (slot 2)
	virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09();
	virtual void GetSize(Pair* out);      // +0x50 (slot 10)... fixed below
};

struct Outer
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6();
	virtual void GetInner(Inner** out);   // +0x38 (slot 7)
};

void BSGraphics_Renderer_GetTextureDimensions_BSGraphics_Texture_u_int_u_int(void* unused, Outer** holder, uint32_t* a, uint32_t* b)
{
	Outer* outer = *holder;
	if (outer) {
		Inner* inner;
		outer->GetInner(&inner);
		Pair p;
		inner->GetSize(&p);
		*a = p.first;
		*b = p.second;
		inner->Release();
	}
}
}   // namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphics_Texture_u_int_u_int

// @f4 0x141d0f530
namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphics_Texture_u_int_u_int_u_int {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* apTexture, unsigned int& arWidth, unsigned int& arHeight, unsigned int& arMipCount);
    };
}

// src: PC_PDB_2019 0x141d0f530
void BSGraphics::Renderer::GetTextureDimensions(Texture* apTexture, unsigned int& arWidth,
                                               unsigned int& arHeight, unsigned int& arMipCount)
{
    if (apTexture->pSRView) {
        ID3D11Resource* resource;
        apTexture->pSRView->GetResource(&resource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D*>(resource)->GetDesc(&desc);
        arWidth = desc.Width;
        arHeight = desc.Height;
        arMipCount = desc.MipLevels;
        resource->Release();
    }
}
}   // namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphics_Texture_u_int_u_int_u_int

// @f4 0x141d0f5a0
namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphics_Texture_u_int_u_int_u_int_u_int {
// D3D11 type declarations // src: reasoned

struct ID3D11Resource
{
    void **vtable;
};

struct ID3D11ShaderResourceView
{
    void **vtable;
};

struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;
    unsigned int Height;
    unsigned int MipLevels;
    unsigned int ArraySize;
    unsigned int Format;
    unsigned short Count;
    unsigned short Quality;
    unsigned int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
};

struct BSGraphics_Texture // src: PDB 1.10.155
{
    ID3D11ShaderResourceView *pSRView;
};

// BSGraphics::Renderer::GetTextureDimensions // src: PDB 1.10.155
void __fastcall BSGraphics_Renderer_GetTextureDimensions_BSGraphics_Texture_u_int_u_int_u_int_u_int(
    void *thisPtr,
    BSGraphics_Texture *apTexture,
    unsigned int *arWidth,
    unsigned int *arHeight,
    unsigned int *arMipCount,
    unsigned int *arArrayCount)
{
    D3D11_TEXTURE2D_DESC desc;
    ID3D11Resource *presource;
    if (apTexture->pSRView != nullptr)
    {
        ((void(__fastcall *)(ID3D11ShaderResourceView *, ID3D11Resource **))apTexture->pSRView->vtable[7])(
            apTexture->pSRView, &presource);
        ((void(__fastcall *)(ID3D11Resource *, D3D11_TEXTURE2D_DESC *))presource->vtable[10])(
            presource, &desc);
        *arWidth = desc.Width;
        *arHeight = desc.Height;
        *arMipCount = desc.MipLevels;
        *arArrayCount = desc.ArraySize;
        ((void(__fastcall *)(ID3D11Resource *))presource->vtable[2])(presource);
    }
}
}   // namespace ns_BSGraphics_Renderer_GetTextureDimensions_BSGraphics_Texture_u_int_u_int_u_int_u_int

// @f4 0x141d0f620
namespace ns_BSGraphics_Renderer_GetTextureFormat {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    enum Format : int { FORMAT_UNKNOWN = 0 };

    class Renderer
    {
    public:
        Format GetTextureFormat(Texture* apTexture);
    };
}

// src: PC_PDB_2019 0x141d0f620
BSGraphics::Format BSGraphics::Renderer::GetTextureFormat(Texture* apTexture)
{
    Format format = FORMAT_UNKNOWN;
    if (apTexture->pSRView) {
        ID3D11Resource* resource;
        apTexture->pSRView->GetResource(&resource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D*>(resource)->GetDesc(&desc);
        format = static_cast<Format>(desc.Format);
        resource->Release();

    }
    return format;
}
}   // namespace ns_BSGraphics_Renderer_GetTextureFormat

// @f4 0x141d0f680
namespace ns_BSGraphics_Renderer_GetTextureDataSize {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData
    {
        struct MipRecord { unsigned char data[24]; };
        unsigned char unk00[5];
        unsigned char mipCount;
        unsigned char unk06[2];
        MipRecord mips[1];

        const unsigned int* MipSizes() const
        {
            return reinterpret_cast<const unsigned int*>(mips + mipCount);
        }
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    void GetMipSizes(unsigned int*, const TextureHeader&);
    class Renderer
    {
    public:
        unsigned int GetTextureDataSize(const Texture* apTexture);
    };
}

// src: PC_PDB_2019 0x141d0f680
unsigned int BSGraphics::Renderer::GetTextureDataSize(const Texture* apTexture)
{
    unsigned int total = 0;
    if (apTexture) {
        if (apTexture->pStreamData) {
            const unsigned int* sizes = apTexture->pStreamData->MipSizes();
            for (unsigned int mip = apTexture->uiDegradeLevel; mip < apTexture->pStreamData->mipCount; ++mip)
                total += sizes[mip];
        } else {
            unsigned int uimipsizes[16];
            GetMipSizes(uimipsizes, apTexture->Header);
            for (unsigned int mip = 0; mip < apTexture->Header.mipCount; ++mip)
                total += uimipsizes[mip];
            if (apTexture->pTexture2D) {
                D3D11_TEXTURE2D_DESC desc;
                apTexture->pTexture2D->GetDesc(&desc);
                total *= desc.ArraySize;
            }
        }
    }
    return total;
}
}   // namespace ns_BSGraphics_Renderer_GetTextureDataSize

// @f4 0x141d0f7e0
namespace ns_BSGraphics_Renderer_GetTextureTotalSize {
void BSGraphics_Renderer_GetTextureDataSize();

void BSGraphics_Renderer_GetTextureTotalSize(void)
{
    BSGraphics_Renderer_GetTextureDataSize();
    return;
}
}   // namespace ns_BSGraphics_Renderer_GetTextureTotalSize

// @f4 0x141d0f7f0
namespace ns_BSGraphics_Renderer_GetTextureMinLOD {
// movzx eax, byte ptr [rdx + 0x3c]. // src: reasoned name

unsigned char BSGraphics_Renderer_GetTextureMinLOD(void* self, void* a2)
{
    return *(unsigned char*)((char*)a2 + 0x3c);
}
}   // namespace ns_BSGraphics_Renderer_GetTextureMinLOD

// @f4 0x141d0fd70
namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_Texture_u_int_u_int {
// src: PC_PDB_2019 0x141d0fd70
struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;
    unsigned int Height;
    unsigned int MipLevels;
    unsigned int ArraySize;
    unsigned int Format;
    unsigned int SampleCount;
    unsigned int SampleQuality;
    unsigned int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
};

struct ID3D11Texture2DStandIn
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetDevice() = 0;
    virtual void GetPrivateData() = 0;
    virtual void SetPrivateData() = 0;
    virtual void SetPrivateDataInterface() = 0;
    virtual void GetType() = 0;
    virtual void SetEvictionPriority() = 0;
    virtual void GetEvictionPriority() = 0;
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc) = 0;
};

namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short uiHeight;
        unsigned short uiWidth;
        unsigned char ucMipCount;
        unsigned char ucFormat;
        unsigned short usFlags;
    };

    class Texture
    {
    public:
        void* pTexture00;
        ID3D11Texture2DStandIn* pTexture;
        void* pResource10;
        void* pResource18;
        void* pResource20;
        TextureHeader Header;
    };

    Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& arDesc, const TextureHeader& arHeader);

    class Renderer
    {
    public:
        Texture* CreateTextureArrayEmpty(Texture* apTexture, unsigned int auiCount, unsigned int auiMipCount);
    };

    Texture* Renderer::CreateTextureArrayEmpty(Texture* apTexture, unsigned int auiCount, unsigned int auiMipCount)
    {
        if (auiCount)
        {
            D3D11_TEXTURE2D_DESC desc;
            apTexture->pTexture->GetDesc(&desc);
            desc.ArraySize *= auiCount;
            TextureHeader hdr = apTexture->Header;
            desc.MipLevels = auiMipCount;
            hdr.ucMipCount = static_cast<unsigned char>(auiMipCount);
            return CreateTextureArrayHelper(desc, hdr);
        }
        return 0;
    }
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_Texture_u_int_u_int

// @f4 0x141d0fdf0
namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_Texture_u_int {
struct Arg1;
struct Localm38;
class Type2_8;

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Type2_8* p8;
	char pad10[0x18];
	Member28_Arg1 k28;
};

struct Localm38
{
	char pad00[0xc];
	unsigned int uc;
	char pad10[0x20];
};

class Type2_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(void*);
};

unsigned int BSGraphics_CreateTextureArrayHelper(void*, void*);

unsigned int BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_Texture_u_int(void*, Arg1* apArg1, unsigned int auiArg2)
{
	Localm38 kLocalm38;
	if ((unsigned int)auiArg2)
	{
	apArg1->p8->V10(&kLocalm38);
	kLocalm38.uc = kLocalm38.uc * (unsigned int)auiArg2;
	unsigned int r1 = BSGraphics_CreateTextureArrayHelper(&kLocalm38, &apArg1->k28);
	return (unsigned int)r1;
	}
	return 0;
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_Texture_u_int

// @f4 0x141d0fe50
namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_TextureHeader_u_int_u_int {
struct DXGI_SAMPLE_DESC
{
    uint32_t Count;
    uint32_t Quality;
};

struct D3D11_TEXTURE2D_DESC
{
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    DXGI_SAMPLE_DESC SampleDesc;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

namespace BSGraphics
{
    class Texture;

    struct TextureHeader
    {
        uint16_t uiHeight;      // 0
        uint16_t uiWidth;       // 2
        uint8_t uiMipCount;     // 4
        uint8_t uiFormat;       // 5
        uint8_t uiFlags;        // 6
        uint8_t uiTilemode;     // 7
    };

    Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& arDesc, const TextureHeader& arHeader);

    class Renderer
    {
    public:
        Texture* CreateTextureArrayEmpty(const TextureHeader& arHeader, unsigned int auiSliceCount, unsigned int auiMipCount);
    };

    // src: PC_PDB_2019 0x141d0fe50
    Texture* Renderer::CreateTextureArrayEmpty(const TextureHeader& arHeader, unsigned int auiSliceCount, unsigned int auiMipCount)
    {
        Texture* result = 0;
        if (auiSliceCount)
        {
            D3D11_TEXTURE2D_DESC desc;
            desc.Width = arHeader.uiWidth;
            desc.Height = arHeader.uiHeight;
            desc.MipLevels = auiMipCount;
            desc.ArraySize = ((arHeader.uiFlags & 1) ? 6 : 1) * auiSliceCount;
            desc.Format = arHeader.uiFormat;
            desc.SampleDesc.Count = 1;
            desc.SampleDesc.Quality = 0;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = (arHeader.uiFlags & 1) << 2;
            result = CreateTextureArrayHelper(desc, arHeader);
        }
        return result;
    }
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_TextureHeader_u_int_u_int

// @f4 0x141d0fee0
namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_TextureHeader_u_int {
struct Arg1;

struct Arg1
{
	char pad00[0x4];
	unsigned char u4;
};

void BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_TextureHeader_u_int_u_int(unsigned __int64, Arg1*, unsigned __int64, unsigned int);

void BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_TextureHeader_u_int(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_TextureHeader_u_int_u_int(auiArg0, apArg1, auiArg2, apArg1->u4);
}
}   // namespace ns_BSGraphics_Renderer_CreateTextureArrayEmpty_BSGraphics_TextureHeader_u_int

// @f4 0x141d0fef0
namespace ns_BSGraphics_Renderer_CreateStreamingTextureArraySlice {
namespace BSTextureStreamer
{
struct ChunkDesc
{
    unsigned char pad0[0x12];
    unsigned short usMipLevel;   // 0x12
    unsigned char pad14[4];
};

struct TextureDescHeader
{
    unsigned char pad0[0xc];
    unsigned char ucDataFileIndex;  // 0x0c
    unsigned char ucChunkCount;     // 0x0d
    unsigned char pad0e[2];

    ChunkDesc* QChunkA();     // QChunkA
};

struct ChunkReadDesc
{
    unsigned int* puiUncompressedSizesA;
    void* pDestinationBase;
    unsigned short usChunkCount;
    unsigned short usDataFileIndex;
    unsigned short usFirstDesiredChunk;
    unsigned short usLastDesiredChunk;
};
}

namespace BSGraphics
{
struct TextureHeader
{
    unsigned char pad0[4];
    unsigned char ucMipCount;
    unsigned char pad5[3];
};

struct Texture
{
    void* pSRView;
    void* pTexture2D;
    void* pUAView;
    void* pStreamData;
    void* pRequestEventToWait;
    TextureHeader Header;
};

void GetChunkSizes(unsigned int* apuiSizes, const BSTextureStreamer::ChunkDesc* apChunks, unsigned int auiCount);

struct Renderer
{
    bool CreateStreamingTextureArraySlice(Texture* apTexture, const BSTextureStreamer::TextureDescHeader& arInDesc, BSTextureStreamer::ChunkReadDesc& arOutDesc, unsigned int auiSlice);
};

// src: PC_PDB_2019 0x141d0fef0
bool Renderer::CreateStreamingTextureArraySlice(Texture* apTexture, const BSTextureStreamer::TextureDescHeader& arInDesc, BSTextureStreamer::ChunkReadDesc& arOutDesc, unsigned int auiSlice)
{
    GetChunkSizes(arOutDesc.puiUncompressedSizesA, const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).QChunkA(), arInDesc.ucChunkCount);
    arOutDesc.pDestinationBase = 0;
    arOutDesc.usChunkCount = arInDesc.ucChunkCount;
    arOutDesc.usDataFileIndex = arInDesc.ucDataFileIndex;
    unsigned int last = arInDesc.ucChunkCount - 1;
    unsigned int mips = apTexture->Header.ucMipCount - 1;
    unsigned int level = const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).QChunkA()[last].usMipLevel;
    if (level < mips)
        mips = level;
    while (last != 0)
    {
        if (const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).QChunkA()[last - 1].usMipLevel < mips)
            break;
        --last;
    }
    arOutDesc.usLastDesiredChunk = (unsigned short)last;
    arOutDesc.usFirstDesiredChunk = 0;
    return true;
}
}
}   // namespace ns_BSGraphics_Renderer_CreateStreamingTextureArraySlice

// @f4 0x141d0ffc0
namespace ns_BSGraphics_Renderer_AddTextureToArray {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* a_section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* a_section);

struct D3D11_TEXTURE2D_DESC
{
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    uint32_t SampleCount;
    uint32_t SampleQuality;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct D3D11_BOX;

struct ID3D11Resource
{
    virtual long __stdcall QueryInterface(const void* a_iid, void** a_object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice(void** a_device) = 0;
    virtual long __stdcall GetPrivateData(const void* a_guid, uint32_t* a_size, void* a_data) = 0;
    virtual long __stdcall SetPrivateData(const void* a_guid, uint32_t a_size, const void* a_data) = 0;
    virtual long __stdcall SetPrivateDataInterface(const void* a_guid, const void* a_data) = 0;
    virtual void __stdcall GetType(uint32_t* a_type) = 0;
    virtual void __stdcall SetEvictionPriority(uint32_t a_priority) = 0;
    virtual uint32_t __stdcall GetEvictionPriority() = 0;
};

struct ID3D11Texture2D : ID3D11Resource
{
    virtual void __stdcall GetDesc(D3D11_TEXTURE2D_DESC* a_desc) = 0;
};

struct ID3D11DeviceContext
{
    virtual long __stdcall QueryInterface(const void* a_iid, void** a_object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice(void** a_device) = 0;
    virtual long __stdcall GetPrivateData(const void* a_guid, uint32_t* a_size, void* a_data) = 0;
    virtual long __stdcall SetPrivateData(const void* a_guid, uint32_t a_size, const void* a_data) = 0;
    virtual long __stdcall SetPrivateDataInterface(const void* a_guid, const void* a_data) = 0;
    virtual void __stdcall VSSetConstantBuffers() = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual void __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers() = 0;
    virtual void __stdcall IASetInputLayout() = 0;
    virtual void __stdcall IASetVertexBuffers() = 0;
    virtual void __stdcall IASetIndexBuffer() = 0;
    virtual void __stdcall DrawIndexedInstanced() = 0;
    virtual void __stdcall DrawInstanced() = 0;
    virtual void __stdcall GSSetConstantBuffers() = 0;
    virtual void __stdcall GSSetShader() = 0;
    virtual void __stdcall IASetPrimitiveTopology() = 0;
    virtual void __stdcall VSSetShaderResources() = 0;
    virtual void __stdcall VSSetSamplers() = 0;
    virtual void __stdcall Begin() = 0;
    virtual void __stdcall End() = 0;
    virtual void __stdcall GetData() = 0;
    virtual void __stdcall SetPredication() = 0;
    virtual void __stdcall GSSetShaderResources() = 0;
    virtual void __stdcall GSSetSamplers() = 0;
    virtual void __stdcall OMSetRenderTargets() = 0;
    virtual void __stdcall OMSetRenderTargetsAndUnorderedAccessViews() = 0;
    virtual void __stdcall OMSetBlendState() = 0;
    virtual void __stdcall OMSetDepthStencilState() = 0;
    virtual void __stdcall SOSetTargets() = 0;
    virtual void __stdcall DrawAuto() = 0;
    virtual void __stdcall DrawIndexedInstancedIndirect() = 0;
    virtual void __stdcall DrawInstancedIndirect() = 0;
    virtual void __stdcall Dispatch() = 0;
    virtual void __stdcall DispatchIndirect() = 0;
    virtual void __stdcall RSSetState() = 0;
    virtual void __stdcall RSSetViewports() = 0;
    virtual void __stdcall RSSetScissorRects() = 0;
    virtual void __stdcall CopySubresourceRegion(ID3D11Resource* a_dst, uint32_t a_dstSubresource, uint32_t a_dstX,
        uint32_t a_dstY, uint32_t a_dstZ, ID3D11Resource* a_src, uint32_t a_srcSubresource, const D3D11_BOX* a_srcBox) = 0;
};

struct RendererThreadContext
{
    ID3D11DeviceContext* context;
};

extern __declspec(thread) RendererThreadContext BSGraphics_pContext;

struct Texture
{
    void* unk00;
    ID3D11Texture2D* texture;
};

struct TextureArrayOwner
{
    uint64_t unk0000;
    uint64_t unk0008;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    uint64_t unk2018;
    uint64_t unk2020;
    uint64_t unk2028;
    uint64_t unk2030;
    uint64_t unk2038;
    uint64_t unk2040;
    uint64_t unk2048;
    uint64_t unk2050;
    uint64_t unk2058;
    uint64_t unk2060;
    uint64_t unk2068;
    uint64_t unk2070;
    uint64_t unk2078;
    uint64_t unk2080;
    uint64_t unk2088;
    uint64_t unk2090;
    uint64_t unk2098;
    uint64_t unk20A0;
    uint64_t unk20A8;
    uint64_t unk20B0;
    uint64_t unk20B8;
    uint64_t unk20C0;
    uint64_t unk20C8;
    uint64_t unk20D0;
    uint64_t unk20D8;
    uint64_t unk20E0;
    uint64_t unk20E8;
    uint64_t unk20F0;
    uint64_t unk20F8;
    uint64_t unk2100;
    uint64_t unk2108;
    uint64_t unk2110;
    uint64_t unk2118;
    uint64_t unk2120;
    uint64_t unk2128;
    uint64_t unk2130;
    uint64_t unk2138;
    uint64_t unk2140;
    uint64_t unk2148;
    uint64_t unk2150;
    uint64_t unk2158;
    uint64_t unk2160;
    uint64_t unk2168;
    uint64_t unk2170;
    uint64_t unk2178;
    uint64_t unk2180;
    uint64_t unk2188;
    uint64_t unk2190;
    uint64_t unk2198;
    uint64_t unk21A0;
    uint64_t unk21A8;
    uint64_t unk21B0;
    uint64_t unk21B8;
    uint64_t unk21C0;
    uint64_t unk21C8;
    uint64_t unk21D0;
    uint64_t unk21D8;
    uint64_t unk21E0;
    uint64_t unk21E8;
    uint64_t unk21F0;
    uint64_t unk21F8;
    uint64_t unk2200;
    uint64_t unk2208;
    uint64_t unk2210;
    uint64_t unk2218;
    uint64_t unk2220;
    uint64_t unk2228;
    uint64_t unk2230;
    uint64_t unk2238;
    uint64_t unk2240;
    uint64_t unk2248;
    uint64_t unk2250;
    uint64_t unk2258;
    uint64_t unk2260;
    uint64_t unk2268;
    uint64_t unk2270;
    uint64_t unk2278;
    uint64_t unk2280;
    uint64_t unk2288;
    uint64_t unk2290;
    uint64_t unk2298;
    uint64_t unk22A0;
    uint64_t unk22A8;
    uint64_t unk22B0;
    uint64_t unk22B8;
    uint64_t unk22C0;
    uint64_t unk22C8;
    uint64_t unk22D0;
    uint64_t unk22D8;
    uint64_t unk22E0;
    uint64_t unk22E8;
    uint64_t unk22F0;
    uint64_t unk22F8;
    uint64_t unk2300;
    uint64_t unk2308;
    uint64_t unk2310;
    uint64_t unk2318;
    uint64_t unk2320;
    uint64_t unk2328;
    uint64_t unk2330;
    uint64_t unk2338;
    uint64_t unk2340;
    uint64_t unk2348;
    uint64_t unk2350;
    uint64_t unk2358;
    uint64_t unk2360;
    uint64_t unk2368;
    uint64_t unk2370;
    uint64_t unk2378;
    uint64_t unk2380;
    uint64_t unk2388;
    uint64_t unk2390;
    uint64_t unk2398;
    uint64_t unk23A0;
    uint64_t unk23A8;
    uint64_t unk23B0;
    uint64_t unk23B8;
    uint64_t unk23C0;
    uint64_t unk23C8;
    uint64_t unk23D0;
    uint64_t unk23D8;
    uint64_t unk23E0;
    uint64_t unk23E8;
    uint64_t unk23F0;
    uint64_t unk23F8;
    uint64_t unk2400;
    uint64_t unk2408;
    uint64_t unk2410;
    uint64_t unk2418;
    uint64_t unk2420;
    uint64_t unk2428;
    uint64_t unk2430;
    uint64_t unk2438;
    uint64_t unk2440;
    uint64_t unk2448;
    uint64_t unk2450;
    uint64_t unk2458;
    uint64_t unk2460;
    uint64_t unk2468;
    uint64_t unk2470;
    uint64_t unk2478;
    uint64_t unk2480;
    uint64_t unk2488;
    uint64_t unk2490;
    uint64_t unk2498;
    uint64_t unk24A0;
    uint64_t unk24A8;
    uint64_t unk24B0;
    uint64_t unk24B8;
    uint64_t unk24C0;
    uint64_t unk24C8;
    uint64_t unk24D0;
    uint64_t unk24D8;
    uint64_t unk24E0;
    uint64_t unk24E8;
    uint64_t unk24F0;
    uint64_t unk24F8;
    uint64_t unk2500;
    uint64_t unk2508;
    uint64_t unk2510;
    uint64_t unk2518;
    uint64_t unk2520;
    uint64_t unk2528;
    uint64_t unk2530;
    uint64_t unk2538;
    uint64_t unk2540;
    uint64_t unk2548;
    uint64_t unk2550;
    uint64_t unk2558;
    uint64_t unk2560;
    uint64_t unk2568;
    uint64_t unk2570;
    uint64_t unk2578;
    uint64_t unk2580;
    uint64_t unk2588;
    _RTL_CRITICAL_SECTION textureLock;

    void BSGraphics_Renderer_AddTextureToArray(Texture* a_source, Texture* a_destination, uint32_t a_slice);
};

void TextureArrayOwner::BSGraphics_Renderer_AddTextureToArray(Texture* a_source, Texture* a_destination, uint32_t a_slice)
{
    ID3D11Texture2D* destination = a_destination->texture;
    ID3D11Texture2D* source = a_source->texture;

    D3D11_TEXTURE2D_DESC desc;
    destination->GetDesc(&desc);

    uint32_t count = desc.MipLevels;
    uint32_t subresource = count * a_slice;
    if (desc.MiscFlags & 4) {
        count *= 6;
    }

    EnterCriticalSection(&textureLock);
    for (uint32_t i = 0; i < count; ++i) {
        BSGraphics_pContext.context->CopySubresourceRegion(destination, subresource, 0, 0, 0, source, i, 0);
        ++subresource;
    }
    LeaveCriticalSection(&textureLock);
}
}   // namespace ns_BSGraphics_Renderer_AddTextureToArray

// @f4 0x141d100d0
namespace ns_BSGraphics_Renderer_RemoveTextureArraySlice {
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_RemoveTextureArraySlice()
{
}
}   // namespace ns_BSGraphics_Renderer_RemoveTextureArraySlice

// @f4 0x141d100e0
namespace ns_BSGraphics_Renderer_RunComputeShader {
struct Arg1;
class Type_146a8cb18;
struct Type_146a8cb20;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41(unsigned int, unsigned int, unsigned int);
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69(unsigned __int64, unsigned int, unsigned int);
	virtual void V70();
	virtual void V71(unsigned int, unsigned int, void*);
};

struct Member1b40_Type
{
	char data[0x8];
};

struct Type_146a8cb20
{
	char pad00[0x1b40];
	Member1b40_Type k1b40;
};

extern __declspec(thread) Type_146a8cb18* BSGraphics_pContext;
extern __declspec(thread) Type_146a8cb20* BSGraphics_pCurContext;
void BSGraphics_SetDirtyStates(unsigned int, unsigned char);

void BSGraphics_Renderer_RunComputeShader(void*, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	BSGraphics_SetDirtyStates(0, 1);
	BSGraphics_pContext->V69(apArg1->u8, 0, 0);
	BSGraphics_pContext->V71(0, 1, &BSGraphics_pCurContext->k1b40);
	BSGraphics_pContext->V41((unsigned int)auiArg2, (unsigned int)auiArg3, (unsigned int)auiArg4);
}
}   // namespace ns_BSGraphics_Renderer_RunComputeShader

// @f4 0x141d101a0
namespace ns_BSGraphics_Renderer_CopyTexturesOffline {
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R8G8B8A8_UNORM = 28 };
enum D3D11_SRV_DIMENSION {
  D3D11_SRV_DIMENSION_UNKNOWN = 0,
  D3D11_SRV_DIMENSION_TEXTURE2D = 4
};
struct D3D11_TEXTURE2D_DESC {
  unsigned Width, Height, MipLevels, ArraySize;
  DXGI_FORMAT Format;
  struct {
    unsigned Count, Quality;
  } SampleDesc;
  unsigned Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_TEX2D_SRV {
  unsigned MostDetailedMip, MipLevels;
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  DXGI_FORMAT Format;
  D3D11_SRV_DIMENSION ViewDimension;
  union {
    D3D11_TEX2D_SRV Texture2D;
    struct {
      unsigned MostDetailedMip, MipLevels, FirstArraySlice, ArraySize;
    } Texture2DArray;
  };
};
struct _GUID;
struct IUnknown {
  virtual long QueryInterface(const _GUID &, void **) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Device;
struct ID3D11Buffer;
struct ID3D11Texture1D;
struct ID3D11Texture2D;
struct ID3D11Texture3D;
struct D3D11_BUFFER_DESC;
struct D3D11_TEXTURE1D_DESC;
struct D3D11_TEXTURE3D_DESC;
struct D3D11_SUBRESOURCE_DATA;
enum D3D11_RESOURCE_DIMENSION : unsigned;
struct ID3D11DeviceChild : IUnknown {
  virtual void GetDevice(ID3D11Device **) = 0;
  virtual long GetPrivateData(const _GUID &, unsigned *, void *) = 0;
  virtual long SetPrivateData(const _GUID &, unsigned, const void *) = 0;
  virtual long SetPrivateDataInterface(const _GUID &, const IUnknown *) = 0;
};
struct ID3D11Resource : ID3D11DeviceChild {
  virtual void GetType(D3D11_RESOURCE_DIMENSION *) = 0;
  virtual void SetEvictionPriority(unsigned) = 0;
  virtual unsigned GetEvictionPriority() = 0;
};
struct ID3D11Texture2D : ID3D11Resource {
  virtual void GetDesc(D3D11_TEXTURE2D_DESC *) = 0;
};
struct ID3D11ShaderResourceView : ID3D11DeviceChild {
  virtual void GetResource(ID3D11Resource **) = 0;
};
struct ID3D11Device : IUnknown {
  virtual long CreateBuffer(const D3D11_BUFFER_DESC *,
                            const D3D11_SUBRESOURCE_DATA *,
                            ID3D11Buffer **) = 0;
  virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture1D **) = 0;
  virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture2D **) = 0;
  virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture3D **) = 0;
  virtual long CreateShaderResourceView(ID3D11Resource *,
                                        const D3D11_SHADER_RESOURCE_VIEW_DESC *,
                                        ID3D11ShaderResourceView **) = 0;
};
struct ID3D11DeviceContext;

namespace DirectX {
struct Image;
struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  unsigned dimension;
};
struct Rect {
  size_t x, y, w, h;
  Rect(size_t left, size_t top, size_t width, size_t height)
      : x(left), y(top), w(width), h(height) {}
};
class ScratchImage {
public:
  size_t imageCount, allocationSize;
  TexMetadata metadata;
  Image *images;
  unsigned char *pixels;
  ScratchImage() : imageCount(0), allocationSize(0), images(0), pixels(0) {}
  const Image *GetImage(size_t, size_t, size_t) const;
  void Release();
  ~ScratchImage() { Release(); }
};
} // namespace DirectX

namespace DirectX {
long CaptureTexture(ID3D11Device *, ID3D11DeviceContext *, ID3D11Resource *,
                    ScratchImage &);
long CopyRectangle(const Image &, const Rect &, const Image &, unsigned long,
                   size_t, size_t);
long CreateTexture(ID3D11Device *, const Image *, size_t, const TexMetadata &,
                   ID3D11Resource **);
} // namespace DirectX
namespace BSGraphics {
class Texture {
public:
  ID3D11ShaderResourceView *view;
};
struct RendererData {
  char deviceState[0x48];
  ID3D11Device *device;
  ID3D11DeviceContext *context;
};
class Renderer {
public:
  bool bSkipNextPresent;
  void (*ResetRenderTargets)();
  RendererData Data;
  void GetTextureDimensions(Texture *texture, unsigned &width,
                            unsigned &height) {
    if (texture->view) {
      ID3D11Resource *resource;
      texture->view->GetResource(&resource);
      D3D11_TEXTURE2D_DESC desc;
      static_cast<ID3D11Texture2D *>(resource)->GetDesc(&desc);
      width = desc.Width;
      height = desc.Height;
      resource->Release();
    }
  }
  void CopyTexturesOffline(Texture *, unsigned, Texture **, const int *,
                           const int *);
};
} // namespace BSGraphics
extern ID3D11Device *BSGraphics_pDevice;

// src: PC_PDB_2019 0x141d101a0
void BSGraphics::Renderer::CopyTexturesOffline(Texture *apDst,
                                               unsigned auiTextureCount,
                                               Texture **apSrc,
                                               const int *aiDstX,
                                               const int *aiDstY) {
  ID3D11Resource *pdst;
  apDst->view->GetResource(&pdst);
  DirectX::ScratchImage dst;
  DirectX::CaptureTexture(Data.device, Data.context, pdst, dst);
  const DirectX::Image *destination = dst.GetImage(0, 0, 0);
  unsigned src_w, src_h;
  for (unsigned i = 0; i < auiTextureCount; ++i) {
    ID3D11Resource *psrc;
    apSrc[i]->view->GetResource(&psrc);
    DirectX::ScratchImage src;
    DirectX::CaptureTexture(Data.device, Data.context, psrc, src);
    const DirectX::Image *image = src.GetImage(0, 0, 0);
    GetTextureDimensions(apSrc[i], src_w, src_h);
    DirectX::Rect rect(0, 0, src_w, src_h);
    DirectX::CopyRectangle(*image, rect, *destination, 0x100000, aiDstX[i],
                           aiDstY[i]);
    psrc->Release();
  }
  ID3D11Resource *pnewTex = 0;
  DirectX::CreateTexture(Data.device, destination, 1, dst.metadata, &pnewTex);
  D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
  memset(static_cast<void *>(&SRVDesc), 0, sizeof(SRVDesc));
  SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
  SRVDesc.Texture2D.MipLevels = 1;
  BSGraphics_pDevice->CreateShaderResourceView(pnewTex, &SRVDesc, &apDst->view);
  pnewTex->Release();
  pdst->Release();
}
}   // namespace ns_BSGraphics_Renderer_CopyTexturesOffline

// @f4 0x141d10400
namespace ns_BSGraphics_Renderer_SetShaders {
namespace BSGraphics {
class DomainShader;
class HullShader;
class PixelShader;
class Renderer;
class VertexShader;
}
namespace BSGraphics {
class Renderer {
public:
    void SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader);
};
}

extern int64_t BSGraphics_pDefaultContext;
extern __declspec(thread) int64_t * BSGraphics_pContext;
extern __declspec(thread) int64_t BSGraphics_pCurContext;

// src: PC_PDB_2019 0x141d10400
void BSGraphics::Renderer::SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apVShader;
    uint8_t * a2 = (uint8_t *)apHShader;
    uint8_t * a3 = (uint8_t *)apDShader;
    uint8_t * a4 = (uint8_t *)apPShader;
    uint64_t v2;
    uint32_t *v3;
    uint64_t v5;
    int64_t v4;

        v4 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
    v3 = (uint32_t *)(v4);
    v5 = 0;
    if (a1 != *(uint8_t **)(v4 + 0x688)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x58))(BSGraphics_pContext,(a1 != (uint8_t *)0x0 ? *(uint64_t *)(a1 + 8) : v2),0,0);
        *v3 = *v3 | 0x20;
        *(uint8_t **)(v4 + 0x688) = a1;
    }
    if (a2 != *(uint8_t **)(v4 + 0x698)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x1e0))(BSGraphics_pContext,(a2 != (uint8_t *)0x0 ? *(uint64_t *)(a2 + 8) : v2),0,0);
        *(uint8_t **)(v4 + 0x698) = a2;
    }
    if (a3 != *(uint8_t **)(v4 + 0x690)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x200))(BSGraphics_pContext,(a3 != (uint8_t *)0x0 ? *(uint64_t *)(a3 + 8) : v2),0,0);
        *(uint8_t **)(v4 + 0x690) = a3;
    }
    if (a4 != *(uint8_t **)(v4 + 0x6a0)) {
        if (a4 != (uint8_t *)0x0) {
            v5 = *(uint64_t *)(a4 + 8);
        }
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*BSGraphics_pContext + 0x48))(BSGraphics_pContext,v5,0,0);
        *(uint8_t **)(v4 + 0x6a0) = a4;
    }
    if ((a2 == (uint8_t *)0x0) && (a3 == (uint8_t *)0x0)) {
        if (*(int *)(v4 + 0x6a8) == 4) {
            return;
        }
        *(uint32_t *)(v4 + 0x6a8) = 4;
    }
    else {
        if (*(int *)(v4 + 0x6a8) == 0x23) {
            return;
        }
        *(uint32_t *)(v4 + 0x6a8) = 0x23;
    }
    *v3 = *v3 | 0x40;
    return;
}
}   // namespace ns_BSGraphics_Renderer_SetShaders

// @f4 0x141d10580
namespace ns_BSGraphics_Renderer_CreateVertexShaderFromStream {
struct BSIStream_141d10580 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern void* VS_CB_SCRATCH[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10580
    Shader* CreateShaderFromStream(BSIStream_141d10580* stream);
};

Shader* Renderer::CreateShaderFromStream(BSIStream_141d10580* stream) {
    Shader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = VS_CB_SCRATCH;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = VS_CB_SCRATCH;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = VS_CB_SCRATCH;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[12]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreateVertexShaderFromStream

// @f4 0x141d10700
namespace ns_BSGraphics_Renderer_CreateVertexShaderFromBuffer {
// src: PC_PDB_2019 0x141d10700
//
// Creates a vertex shader object from a compiled byte-code buffer. The object and
// its copy of the byte code are one allocation; the constant groups fall back to
// the scratch buffer when the constant-buffer description does not ask for one.

namespace BSGraphics {
    struct ConstantGroup {
        unsigned __int64 uiData;   // +0x00
        void* pBuffer;             // +0x08
        unsigned __int64 uiUnused; // +0x10
    };

    struct VertexShader {
        unsigned int uiID;                    // +0x00
        void* pShader;                        // +0x08
        unsigned int uiByteCodeSize;          // +0x10
        ConstantGroup ConstantBuffers[3];     // +0x18
        unsigned __int64 uiShaderDesc;        // +0x60
        unsigned char ConstantTable[32];      // +0x68
    };

    class Renderer {
    public:
        VertexShader* CreateVertexShaderFromBuffer(void const* apBuffer, unsigned __int64 auiBufferSize,
                                                   unsigned int auiID, unsigned __int64 auiShaderDesc,
                                                   unsigned char* apConstantBuffer, unsigned char* apConstantTable);
    };

    void* AllocateUCodeBuffer(unsigned int auiSize);
}

extern char VS_CB_SCRATCH;
extern void* BSGraphics_pDevice;

typedef long (*CreateVertexShaderProc)(void* apDevice, void const* apBuffer, unsigned __int64 auiBufferSize,
                                       void* apClassLinkage, void** appShader);

BSGraphics::VertexShader* BSGraphics::Renderer::CreateVertexShaderFromBuffer(void const* apBuffer, unsigned __int64 auiBufferSize,
                                                                            unsigned int auiID, unsigned __int64 auiShaderDesc,
                                                                            unsigned char* apConstantBuffer, unsigned char* apConstantTable)
{
    BSGraphics::VertexShader* pShader = nullptr;
    if (apBuffer && auiBufferSize) {
        pShader = (BSGraphics::VertexShader*)BSGraphics::AllocateUCodeBuffer(
            (unsigned int)(auiBufferSize + sizeof(BSGraphics::VertexShader)));
        pShader->uiByteCodeSize = (unsigned int)auiBufferSize;
        memcpy_s(pShader + 1, auiBufferSize, apBuffer, auiBufferSize);

        pShader->uiID = auiID;
        pShader->uiShaderDesc = auiShaderDesc;
        if (apConstantTable) {
            memcpy_s(pShader->ConstantTable, sizeof(pShader->ConstantTable), apConstantTable, sizeof(pShader->ConstantTable));
        } else {
            memset(pShader->ConstantTable, 0, sizeof(pShader->ConstantTable));
        }

        if (apConstantBuffer) {
            for (int i = 0; i < 3; ++i) {
                if (apConstantBuffer[i]) {
                    pShader->ConstantBuffers[i].uiData = apConstantBuffer[i];
                } else {
                    pShader->ConstantBuffers[i].uiData = 0;
                    pShader->ConstantBuffers[i].pBuffer = &VS_CB_SCRATCH;
                }
            }
        } else {
            for (int i = 0; i < 3; ++i) {
                pShader->ConstantBuffers[i].uiData = 0;
                pShader->ConstantBuffers[i].pBuffer = &VS_CB_SCRATCH;
            }
        }

        void** ppVtbl = *(void***)BSGraphics_pDevice;
        ((CreateVertexShaderProc)ppVtbl[12])(BSGraphics_pDevice, apBuffer, auiBufferSize, nullptr, &pShader->pShader);
    }

    return pShader;
}
}   // namespace ns_BSGraphics_Renderer_CreateVertexShaderFromBuffer

// @f4 0x141d10860
namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_VertexShader {
struct Listener {
    virtual void OnAttach();
    virtual void OnDetach();
    virtual void Notify();
};
struct ListenerEntry {
    const void* owner;
    Listener* listener;
};
struct NotificationDispatcher {
    void BSGraphics_Renderer_DestroyShader_BSGraphics_VertexShader(const ListenerEntry& entry);
};

void NotificationDispatcher::BSGraphics_Renderer_DestroyShader_BSGraphics_VertexShader(const ListenerEntry& entry)
{
    if (entry.listener)
        entry.listener->Notify();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_VertexShader

// @f4 0x141d10880
namespace ns_BSGraphics_Renderer_CreateHullShaderFromStream {
struct BSIStream_141d10880 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH_BSGraphicsRenderer[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10880
    Shader* CreateShaderFromStream(BSIStream_141d10880* stream);
};

Shader* Renderer::CreateShaderFromStream(BSIStream_141d10880* stream) {
    Shader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH_BSGraphicsRenderer;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH_BSGraphicsRenderer;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH_BSGraphicsRenderer;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[16]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreateHullShaderFromStream

// @f4 0x141d10a10
namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_HullShader {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Container
{
    uint8_t unknown000[8];
    VirtualObject* object;
};

void BSGraphics_Renderer_DestroyShader_BSGraphics_HullShader(void* context, Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        object->unknown010();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_HullShader

// @f4 0x141d10a30
namespace ns_BSGraphics_Renderer_CreateDomainShaderFromStream {
struct BSIStream_141d10a30 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH_BSGraphicsRenderer_2[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10a30
    Shader* CreateShaderFromStream(BSIStream_141d10a30* stream);
};

Shader* Renderer::CreateShaderFromStream(BSIStream_141d10a30* stream) {
    Shader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH_BSGraphicsRenderer_2;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH_BSGraphicsRenderer_2;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH_BSGraphicsRenderer_2;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[17]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreateDomainShaderFromStream

// @f4 0x141d10bc0
namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_DomainShader {
// Forwards to the held object's third virtual when one is attached.
struct HeldObject
{
    virtual ~HeldObject();
    virtual void Unk01();
    virtual void Unk02();
};

struct Holder
{
    void* unk00;
    HeldObject* object;
};

void BSGraphics_Renderer_DestroyShader_BSGraphics_DomainShader(void* context, Holder* holder)
{
    if (holder->object)
        holder->object->Unk02();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_DomainShader

// @f4 0x141d10be0
namespace ns_BSGraphics_Renderer_CreatePixelShaderFromBuffer {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern ID3D11Device* BSGraphics_pDevice;
extern float PS_CB_SCRATCH[];

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

class PixelShader {
public:
    unsigned int uiID;
    ID3D11PixelShader* pShader;
    ConstantGroup ConstantBuffers[3];
    unsigned char ConstantTable[32]; // Shader constant lookup table.
};

class Renderer {
public:
    PixelShader* CreatePixelShaderFromBuffer(const void* apBuffer, size_t auiBufferSize,
        unsigned int auiID, unsigned char* apConstantBuffers, unsigned char* apConstantTable);
};

// src: PC_PDB_2019 0x141d10be0
PixelShader* Renderer::CreatePixelShaderFromBuffer(const void* apBuffer, size_t auiBufferSize,
    unsigned int auiID, unsigned char* apConstantBuffers, unsigned char* apConstantTable)
{
    PixelShader* shader = 0;
    if (apBuffer && auiBufferSize) {
        shader = static_cast<PixelShader*>(
            MemoryManager::GetSingleton().Allocate(sizeof(PixelShader), 0, false));
        shader->uiID = auiID;
        if (apConstantTable)
            memcpy_s(shader->ConstantTable, sizeof(shader->ConstantTable), apConstantTable, sizeof(shader->ConstantTable));
        else
            memset(shader->ConstantTable, 0, sizeof(shader->ConstantTable));

        if (apConstantBuffers) {
            for (unsigned int i = 0; i < 3; ++i) {
                if (apConstantBuffers[i]) {
                    shader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer*>(static_cast<uintptr_t>(apConstantBuffers[i]));
                } else {
                    shader->ConstantBuffers[i].pBuffer = 0;
                    shader->ConstantBuffers[i].pData = PS_CB_SCRATCH;
                }
            }
        } else {
            for (unsigned int i = 0; i < 3; ++i) {
                shader->ConstantBuffers[i].pBuffer = 0;
                shader->ConstantBuffers[i].pData = PS_CB_SCRATCH;
            }
        }

        BSGraphics_pDevice->CreatePixelShader(apBuffer, auiBufferSize, 0, &shader->pShader);
    }
    return shader;
}
}
}   // namespace ns_BSGraphics_Renderer_CreatePixelShaderFromBuffer

// @f4 0x141d10d40
namespace ns_BSGraphics_Renderer_CreatePixelShaderFromStream {
struct BSIStream {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct PixelShader {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint64_t f10;
    void* f18;
    uint64_t pad20;
    uint64_t f28;
    void* f30;
    uint64_t pad38;
    uint64_t f40;
    void* f48;
    uint64_t pad50;
    uint8_t f58[0x20];
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern void* PS_CB_SCRATCH[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    PixelShader* BSGraphics_CreatePixelShader();
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* MemoryManager_GetThreadScrapHeap(void* mgr);
    void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, size_t align);
    void ScrapHeap_Deallocate(void* heap, void* ptr);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct Renderer {
    // src: PC_PDB_2019 0x141d10d40
    PixelShader* CreatePixelShaderFromStream(BSIStream* stream);
};

PixelShader* Renderer::CreatePixelShaderFromStream(BSIStream* stream) {
    PixelShader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            s = BSGraphics_CreatePixelShader();
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, s->f58, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            void* bc = ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(GetMemMgr()), size, 8);
            BSIOStreamTraits_Read(traits, bc, size);
            if (flags[0]) {
                s->f10 = flags[0];
            } else {
                s->f10 = 0;
                s->f18 = PS_CB_SCRATCH;
            }
            if (flags[1]) {
                s->f28 = flags[1];
            } else {
                s->f28 = 0;
                s->f30 = PS_CB_SCRATCH;
            }
            if (flags[2]) {
                s->f40 = flags[2];
            } else {
                s->f40 = 0;
                s->f48 = PS_CB_SCRATCH;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[15]))(BSGraphics_pDevice, bc, size, 0, &s->dxShader);
            ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(GetMemMgr()), bc);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreatePixelShaderFromStream

// @f4 0x141d10f10
namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_PixelShader {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Container
{
    uint8_t unknown000[8];
    VirtualObject* object;
};

void BSGraphics_Renderer_DestroyShader_BSGraphics_PixelShader(void* context, Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        object->unknown010();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_PixelShader

// @f4 0x141d10f30
namespace ns_BSGraphics_Renderer_ClearPixelShader {
struct ThreadLocalObject
{
    void** vtable;
};

extern __declspec(thread) ThreadLocalObject* BSGraphics_pContext;

void BSGraphics_Renderer_ClearPixelShader()
{
    ((void (*)(ThreadLocalObject*, uint64_t, uint64_t, uint32_t))BSGraphics_pContext->vtable[9])(BSGraphics_pContext, 0, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_ClearPixelShader

// @f4 0x141d10f70
namespace ns_BSGraphics_Renderer_ClearComputeShader {
class Type_146a8cb18;

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69(unsigned int, unsigned int, unsigned int);
};

extern __declspec(thread) Type_146a8cb18* BSGraphics_pContext;

void BSGraphics_Renderer_ClearComputeShader()
{
	BSGraphics_pContext->V69(0, 0, 0);
}
}   // namespace ns_BSGraphics_Renderer_ClearComputeShader

// @f4 0x141d10fb0
namespace ns_BSGraphics_Renderer_CreateComputeShaderFromStream {
struct BSIStream_141d10fb0 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice {
    void** vtbl;
};

extern "C" {
    extern void* SCRATCH_BSGraphicsRenderer_3[];
    extern D3DDevice* BSGraphics_pDevice;
    uint32_t BSIOStreamTraits_Read(void* traits, void* dst, uint32_t bytes);
    Shader* BSGraphics_AllocateUCodeBuffer(uint32_t bytes);
}

struct Renderer {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10fb0
    Shader* CreateShaderFromStream(BSIStream_141d10fb0* stream);
};

Shader* Renderer::CreateShaderFromStream(BSIStream_141d10fb0* stream) {
    Shader* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        BSIOStreamTraits_Read(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            BSIOStreamTraits_Read(traits, &size, 4);
            s = BSGraphics_AllocateUCodeBuffer(size + 0x88);
            s->size = size;
            BSIOStreamTraits_Read(traits, s, 4);
            BSIOStreamTraits_Read(traits, &s->f60, 8);
            BSIOStreamTraits_Read(traits, s->f68, 0x20);
            uint8_t flags[4];
            BSIOStreamTraits_Read(traits, flags, 4);
            BSIOStreamTraits_Read(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = SCRATCH_BSGraphicsRenderer_3;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = SCRATCH_BSGraphicsRenderer_3;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = SCRATCH_BSGraphicsRenderer_3;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(BSGraphics_pDevice->vtbl[18]))(BSGraphics_pDevice, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace ns_BSGraphics_Renderer_CreateComputeShaderFromStream

// @f4 0x141d11140
namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_ComputeShader {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Container
{
    uint8_t unknown000[8];
    VirtualObject* object;
};

void BSGraphics_Renderer_DestroyShader_BSGraphics_ComputeShader(void* context, Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        object->unknown010();
}
}   // namespace ns_BSGraphics_Renderer_DestroyShader_BSGraphics_ComputeShader

// @f4 0x141d11a40
namespace ns_BSGraphics_Renderer_SetComputeConstants {
struct MappedSubresource
{
    void* pData;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct Buffer;

struct Context
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void Map(Buffer* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, MappedSubresource* mapped);
    virtual void Unmap(Buffer* resource, uint32_t subresource);
};

struct RenderThread
{
    char pad[0x1b40];
    Buffer* buffer;   // 0x1b40
};

extern __declspec(thread) Context* BSGraphics_pContext;
extern __declspec(thread) RenderThread* BSGraphics_pCurContext;

void BSGraphics_Renderer_SetComputeConstants(void* unused, const void* src, uint32_t size)
{
    if (src)
    {
        MappedSubresource mapped;
        BSGraphics_pContext->Map(BSGraphics_pCurContext->buffer, 0, 4, 0, &mapped);
        memcpy_s(mapped.pData, 0x240, src, size);
        BSGraphics_pContext->Unmap(BSGraphics_pCurContext->buffer, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_SetComputeConstants

// @f4 0x141d11b00
namespace ns_BSGraphics_Renderer_SetInstanceTransformConstants {
struct Localm18;
class Type_146a8cb18;
struct Type_146a8cb20;

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15(unsigned __int64, unsigned int);
};

struct Type_146a8cb20
{
	char pad00[0x1b48];
	unsigned __int64 u1b48;
};

extern unsigned char BSGraphics_gState_bInsideFrame;
extern __declspec(thread) Type_146a8cb18* BSGraphics_pContext;
extern __declspec(thread) Type_146a8cb20* BSGraphics_pCurContext;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSGraphics_Renderer_SetInstanceTransformConstants(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	if (BSGraphics_gState_bInsideFrame)
	{
	if (auiArg1)
	{
	BSGraphics_pContext->V14(BSGraphics_pCurContext->u1b48, 0, 4, 0, &kLocalm18);
	memcpy_s((void*)kLocalm18.u0, 0xfff0, (const void*)auiArg1, (unsigned int)auiArg2);
	BSGraphics_pContext->V15(BSGraphics_pCurContext->u1b48, 0);
	}
	}
}
}   // namespace ns_BSGraphics_Renderer_SetInstanceTransformConstants

// @f4 0x141d11bd0
namespace ns_BSGraphics_Renderer_RasterStateSetScissorRect_u_int_u_int_u_int_u_int {
struct Localm18;
class Type_146a8cb18;

struct Localm18
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned int, void*);
};

extern __declspec(thread) Type_146a8cb18* BSGraphics_pContext;

void BSGraphics_Renderer_RasterStateSetScissorRect_u_int_u_int_u_int_u_int(void*, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = (unsigned int)auiArg1;
	kLocalm18.u8 = (unsigned int)auiArg1 + (unsigned int)auiArg3;
	kLocalm18.uc = (unsigned int)auiArg4 + (unsigned int)auiArg2;
	kLocalm18.u4 = (unsigned int)auiArg2;
	BSGraphics_pContext->V45(1, &kLocalm18);
}
}   // namespace ns_BSGraphics_Renderer_RasterStateSetScissorRect_u_int_u_int_u_int_u_int

// @f4 0x141d11c30
namespace ns_BSGraphics_Renderer_CreateOcclusionQuery {
extern uint8_t BSGraphics_OcclusionQueryPool;
void* BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Next(void*);

void* BSGraphics_Renderer_CreateOcclusionQuery(void) {
    return BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Next(&BSGraphics_OcclusionQueryPool);
}
}   // namespace ns_BSGraphics_Renderer_CreateOcclusionQuery

// @f4 0x141d11c50
namespace ns_BSGraphics_Renderer_DestroyOcclusionQuery {
extern unsigned char BSGraphics_OcclusionQueryPool[];

void BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Add(void*);

void BSGraphics_Renderer_DestroyOcclusionQuery(void*, void* value2)
{
    if (value2 != 0) {
        BSTLocklessQueue_PtrMultiProdCons_BSGraphics_OcclusionQuery_512_0_Add(BSGraphics_OcclusionQueryPool);
    }
}
}   // namespace ns_BSGraphics_Renderer_DestroyOcclusionQuery

// @f4 0x141d11c70
namespace ns_BSGraphics_Renderer_BeginOcclusionQuery {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern __declspec(thread) uint32_t BSGraphics_pContext;

void BSGraphics_Renderer_BeginOcclusionQuery(uint64_t argument1,uint64_t *argument2)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &BSGraphics_pContext;
                     ((Callback2V)(*(uint64_t *)(*value1 + 0xd8)))((uint64_t)(value1), (uint64_t)(*argument2));
  return;
}
}   // namespace ns_BSGraphics_Renderer_BeginOcclusionQuery

// @f4 0x141d11ca0
namespace ns_BSGraphics_Renderer_EndOcclusionQuery {
struct Context
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void Handle(void* value);
};

extern __declspec(thread) Context* BSGraphics_pContext;

void BSGraphics_Renderer_EndOcclusionQuery(void* unused, void** value)
{
    BSGraphics_pContext->Handle(*value);
}
}   // namespace ns_BSGraphics_Renderer_EndOcclusionQuery

// @f4 0x141d11cd0
namespace ns_BSGraphics_Renderer_GetOcclusionQueryResults {
extern "C" __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

namespace BSGraphics {
    class OcclusionQuery {
    public:
        ID3D11Query* pOcclusionQuery;
        unsigned int uiInUse;
    };

    class Renderer {
    public:
        unsigned int GetOcclusionQueryResults(OcclusionQuery* apQuery, bool abWait, bool abFlush);
    };
}

// src: PC_PDB_2019 0x141d11cd0
unsigned int BSGraphics::Renderer::GetOcclusionQueryResults(
    OcclusionQuery* apQuery, bool abWait, bool abFlush)
{
    if (abWait)
        abFlush = true;
    const unsigned int flags = abFlush ? 0 : D3D11_ASYNC_GETDATA_DONOTFLUSH;
    UINT64 uiqueryData;
    HRESULT result = BSGraphics_pContext->GetData(apQuery->pOcclusionQuery, &uiqueryData, sizeof(uiqueryData), flags);
    while (abWait && result != S_OK) {
        Sleep(0);
        result = BSGraphics_pContext->GetData(apQuery->pOcclusionQuery, &uiqueryData, sizeof(uiqueryData), flags);
    }
    if (result == S_OK)
        return static_cast<unsigned int>(uiqueryData);
    return ~0u;
}
}   // namespace ns_BSGraphics_Renderer_GetOcclusionQueryResults

// @f4 0x141d11da0
namespace ns_BSGraphics_Renderer_ResetState {
struct Buffer;
struct DeviceContext;
typedef void (*SetConstantBuffers)(DeviceContext*, uint32_t startSlot, uint32_t count, Buffer* const* buffers);

// ID3D11DeviceContext methods used here, in Windows SDK vtable order.
struct DeviceContextMethods {
    void* inheritedMethods[7];
    SetConstantBuffers vsSetConstantBuffers;
    void* beforePS[8];
    SetConstantBuffers psSetConstantBuffers;
    void* beforeDS[49];
    SetConstantBuffers dsSetConstantBuffers;
    void* beforeCS[4];
    SetConstantBuffers csSetConstantBuffers;
};
struct DeviceContext {
    const DeviceContextMethods* methods;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unknown04[0x24];
    bool state28, state29, state2a;
    uint8_t unknown2b[0x7d];
    uint32_t depthMode, stencilMode, unknownB0, stencilRef;
    uint32_t rasterOption0, rasterOption1, rasterOption2, rasterOption3;
    uint32_t blendMode, alphaToCoverage, writeMode;
    uint8_t remaining[0x910 - 0xd4];

    void Set(uint32_t& field, uint32_t value, uint32_t mask)
    {
        if (field != value) {
            dirty |= mask;
            field = value;
        }
    }
};
struct RenderContext {
    uint8_t unknown00[0x1b38];
    Buffer* perFrame;
    Buffer* compute;
    Buffer* instanceTransforms;
    uint8_t miscConstants[0x20];
    RenderState shadowState, lastDrawCallShadowState;
};
static_assert(sizeof(RenderState) == 0x910, "render state layout");

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern RenderContext* BSGraphics_pDefaultContext;
void BSGraphics_RendererShadowState_Invalidate(RenderState* state);

static inline RenderState* CurrentState()
{
    return BSGraphics_pCurContext ? &BSGraphics_pCurContext->shadowState : &BSGraphics_pDefaultContext->shadowState;
}

static inline RenderState* PreviousState()
{
    return BSGraphics_pCurContext ? &BSGraphics_pCurContext->lastDrawCallShadowState : &BSGraphics_pDefaultContext->lastDrawCallShadowState;
}
// src: CommonLibF4 BSGraphics::Context layout and Direct3D 11 shader constant-buffer methods.
void ResetRenderContextState()
{
    RenderState* state = CurrentState();
    BSGraphics_RendererShadowState_Invalidate(state);
    BSGraphics_RendererShadowState_Invalidate(PreviousState());
    state->state28 = false;
    state->state2a = true;
    BSGraphics_pContext->methods->vsSetConstantBuffers(BSGraphics_pContext, 12, 1, &BSGraphics_pCurContext->perFrame);
    BSGraphics_pContext->methods->vsSetConstantBuffers(BSGraphics_pContext, 13, 1, &BSGraphics_pCurContext->instanceTransforms);
    BSGraphics_pContext->methods->psSetConstantBuffers(BSGraphics_pContext, 12, 1, &BSGraphics_pCurContext->perFrame);
    BSGraphics_pContext->methods->psSetConstantBuffers(BSGraphics_pContext, 13, 1, &BSGraphics_pCurContext->instanceTransforms);
    BSGraphics_pContext->methods->dsSetConstantBuffers(BSGraphics_pContext, 12, 1, &BSGraphics_pCurContext->perFrame);
    BSGraphics_pContext->methods->csSetConstantBuffers(BSGraphics_pContext, 0, 1, &BSGraphics_pCurContext->compute);
    BSGraphics_pContext->methods->csSetConstantBuffers(BSGraphics_pContext, 12, 1, &BSGraphics_pCurContext->perFrame);

    state = CurrentState();
    state->Set(state->blendMode, 0, 16);
    state = CurrentState();
    state->Set(state->alphaToCoverage, 0, 16);
    state = CurrentState();
    state->Set(state->writeMode, 1, 16);
    state = CurrentState();
    state->Set(state->depthMode, 3, 4);
    state = CurrentState();
    if (state->stencilMode != 0 || state->stencilRef != 255) {
        state->dirty |= 4;
        state->stencilMode = 0;
        state->stencilRef = 255;
    }
    state = CurrentState();
    state->Set(state->rasterOption0, 0, 8);
    state = CurrentState();
    state->Set(state->rasterOption1, 1, 8);
    state = CurrentState();
    state->Set(state->rasterOption2, 0, 8);
    state = CurrentState();
    state->Set(state->rasterOption3, 0, 8);
}
}   // namespace ns_BSGraphics_Renderer_ResetState

// @f4 0x141d15160
namespace ns_BSGraphics_Renderer_CreateDepthStencilTarget {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0> FreeDepthStencilTargets_Queued_QueueA_0, FreeDepthStencilTargets_Free_QueueA_0;
extern volatile long DepthStencilTargetCount;
extern __declspec(thread) unsigned int etMemContextS_2;
extern ID3D11Device* BSGraphics_pDevice;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
private:
    unsigned int previous;
};
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    struct DepthStencilTargetProperties
    {
        unsigned int uiWidth, uiHeight, uiArraySize, uiMultiSample;
        int iAlias;
        bool bSampleable, bHTILE, Stencil, Use16BitsDepth;
    };
    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
    protected:
        unsigned int CreateDepthStencilTarget(int aId, const wchar_t* apName, const DepthStencilTargetProperties& aProperties);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d15160
unsigned int BSGraphics::Renderer::CreateDepthStencilTarget(int aId, const wchar_t* apName,
                                                           const DepthStencilTargetProperties& aProperties)
{
    MemoryContextScope tempMemContext24(0x25);
    unsigned int index;
    unsigned int* entry = FreeDepthStencilTargets_Queued_QueueA_0.Next();
    if (entry) {
        index = *entry;
        FreeDepthStencilTargets_Free_QueueA_0.Add(entry);
    } else {
        index = InterlockedExchangeAdd(&DepthStencilTargetCount, 1);
    }

    DXGI_FORMAT textureFormat, viewFormat, sampleFormat;
    if (aProperties.Use16BitsDepth) {
        textureFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R16_TYPELESS;
        viewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D16_UNORM;
        sampleFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R16_UNORM;
    } else {
        textureFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R32_TYPELESS;
        viewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D32_FLOAT;
        sampleFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R32_FLOAT;
    }

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = aProperties.uiArraySize;
    desc.Format = textureFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_DEPTH_STENCIL;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    Data.device->CreateTexture2D(&desc, 0, &Data.depthStencilTargets[index].texture);

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvd = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, 0};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrod = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_DEPTH};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvros = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_STENCIL};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrods = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_DEPTH};
    if (aProperties.Stencil)
        dsvrods.Flags |= D3D11_DSV_READ_ONLY_STENCIL;

    for (unsigned int slice = 0; slice < aProperties.uiArraySize; ++slice) {
        if (aProperties.uiArraySize > 1) {
            dsvd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvd.Texture2DArray.MipSlice = 0;
            dsvd.Texture2DArray.ArraySize = 1;
            dsvd.Texture2DArray.FirstArraySlice = slice;
            dsvrod.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvrod.Texture2DArray.MipSlice = 0;
            dsvrod.Texture2DArray.ArraySize = 1;
            dsvrod.Texture2DArray.FirstArraySlice = slice;
        }
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvd, &Data.depthStencilTargets[index].dsView[slice]);
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvrod, &Data.depthStencilTargets[index].dsViewReadOnlyDepth[slice]);
        if (aProperties.Stencil)
            BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvros, &Data.depthStencilTargets[index].dsViewReadOnlyStencil[slice]);
        BSGraphics_pDevice->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvrods, &Data.depthStencilTargets[index].dsViewReadOnlyDepthStencil[slice]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd = {sampleFormat, D3D11_SRV_DIMENSION_TEXTURE2D, {0, 1}};
    if (aProperties.uiArraySize > 1) {
        dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        dsrvd.Texture2DArray.MostDetailedMip = 0;
        dsrvd.Texture2DArray.MipLevels = 1;
        dsrvd.Texture2DArray.FirstArraySlice = 0;
        dsrvd.Texture2DArray.ArraySize = aProperties.uiArraySize;
    } else {
        dsrvd.Texture2D.MipLevels = 1;
    }
    BSGraphics_pDevice->CreateShaderResourceView(Data.depthStencilTargets[index].texture, &dsrvd, &Data.depthStencilTargets[index].srViewDepth);
    if (aProperties.Stencil) {
        dsrvd.Format = DXGI_FORMAT_X24_TYPELESS_G8_UINT;
        BSGraphics_pDevice->CreateShaderResourceView(Data.depthStencilTargets[index].texture, &dsrvd, &Data.depthStencilTargets[index].srViewStencil);
    }
    return index;
}

}   // namespace ns_BSGraphics_Renderer_CreateDepthStencilTarget

// @f4 0x141d154c0
namespace ns_BSGraphics_Renderer_CreateCubeMapRenderTarget {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0> FreeCubeMapRenderTargets_Queued_QueueA_0, FreeCubeMapRenderTargets_Free_QueueA_0;
extern volatile long CubeMapRenderTargetCount;
extern __declspec(thread) unsigned int etMemContextS_2;
extern ID3D11Device* BSGraphics_pDevice;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
private:
    unsigned int previous;
};
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int;
    struct CubeMapRenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bSampleable;
        int iAlias, i360Alias, i360Group, i360TileHeight;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
    protected:
        unsigned int CreateCubeMapRenderTarget(int aId, const wchar_t* apName, const CubeMapRenderTargetProperties& aProperties);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d154c0
unsigned int BSGraphics::Renderer::CreateCubeMapRenderTarget(int aId, const wchar_t* apName,
                                                           const CubeMapRenderTargetProperties& aProperties)
{
    MemoryContextScope tempMemContext25(0x25);
    unsigned int index;
    unsigned int* entry = FreeCubeMapRenderTargets_Queued_QueueA_0.Next();
    if (entry) {
        index = *entry;
        FreeCubeMapRenderTargets_Free_QueueA_0.Add(entry);
    } else {
        index = InterlockedExchangeAdd(&CubeMapRenderTargetCount, 1);
    }
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 6;
    desc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;
    Data.device->CreateTexture2D(&desc, 0, &Data.cubeMapRenderTargets[index].texture);

    D3D11_RENDER_TARGET_VIEW_DESC descRT;
    descRT.Format = desc.Format;
    descRT.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
    descRT.Texture2DArray.MipSlice = 0;
    descRT.Texture2DArray.ArraySize = 1;
    for (int face = 0; face < 6; ++face) {
        descRT.Texture2DArray.FirstArraySlice = face;
        BSGraphics_pDevice->CreateRenderTargetView(Data.cubeMapRenderTargets[index].texture, &descRT,
                                              &Data.cubeMapRenderTargets[index].rtView[face]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd = {};
    dsrvd.Format = desc.Format;
    dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
    dsrvd.TextureCube.MostDetailedMip = 0;
    dsrvd.TextureCube.MipLevels = 1;
    BSGraphics_pDevice->CreateShaderResourceView(Data.cubeMapRenderTargets[index].texture, &dsrvd,
                                            &Data.cubeMapRenderTargets[index].srView);
    return index;
}
}   // namespace ns_BSGraphics_Renderer_CreateCubeMapRenderTarget

// @f4 0x141d15680
namespace ns_BSGraphics_Renderer_DestroyRenderTarget {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> FreeRenderTargets_Free_QueueA_0, FreeRenderTargets_Queued_QueueA_0;
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };


    class Renderer
    {
    public:
    protected:
        void DestroyRenderTarget(unsigned int aTarget);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

template <class T>
static void ReleaseView(T*& view)
{
    if (view) {
        view->Release();
        view = 0;
    }
}

// src: PC_PDB_2019 0x141d15680
void BSGraphics::Renderer::DestroyRenderTarget(unsigned int aTarget)
{
    ReleaseView(Data.renderTargets[aTarget].rtView);
    ReleaseView(Data.renderTargets[aTarget].srView);
    ReleaseView(Data.renderTargets[aTarget].uaView);
    ReleaseView(Data.renderTargets[aTarget].copySRView);
    ReleaseView(Data.renderTargets[aTarget].copyTexture);
    ReleaseView(Data.renderTargets[aTarget].texture);
    unsigned int* index = FreeRenderTargets_Free_QueueA_0.Next();
    if (index) {
        *index = aTarget;
        FreeRenderTargets_Queued_QueueA_0.Add(index);
    }
}
}   // namespace ns_BSGraphics_Renderer_DestroyRenderTarget

// @f4 0x141d157a0
namespace ns_BSGraphics_Renderer_DestroyDepthStencilTarget {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    uint8_t pad0[0x1d58];
    Object9* m1d58; // +0x1d58
    uint8_t pad1d60[0x20];
    unsigned char m1d80; // +0x1d80
    uint8_t pad1d81[0x5f];
    Object7* m1de0; // +0x1de0
    Object8* m1de8; // +0x1de8
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x18];
    Object4* m20; // +0x20
    uint8_t pad28[0x18];
    Object5* m40; // +0x40
    uint8_t pad48[0x18];
    Object6* m60; // +0x60
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object9
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object10
{
    int m0; // +0x0
};

extern unsigned char FreeDepthStencilTargets_Queued_QueueA_0[];
extern unsigned char FreeDepthStencilTargets_Free_QueueA_0[];
void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(void*, Object10*);
Object10* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(void*);

struct Renderer
{
    void DestroyDepthStencilTarget(int aTarget);
};

// src: PC_PDB_2019 0x141d157a0
void Renderer::DestroyDepthStencilTarget(int aTarget)
{
    Object* sub = (Object*)((uint8_t*)this + (((unsigned __int64)(unsigned int)aTarget) * 0x98));
    Object2* cur = (Object2*)&sub->m1d80;
    __int64 cur2 = 4;
    do
    {
        if ((((Object2*)((uint8_t*)cur - 0x20))->m0) != 0)
        {
            (((Object2*)((uint8_t*)cur - 0x20))->m0)->vf2();
            ((Object2*)((uint8_t*)cur - 0x20))->m0 = 0;
        }
        if ((((Object2*)((uint8_t*)cur - 0x20))->m20) != 0)
        {
            (((Object2*)((uint8_t*)cur - 0x20))->m20)->vf2();
            ((Object2*)((uint8_t*)cur - 0x20))->m20 = 0;
        }
        if ((((Object2*)((uint8_t*)cur - 0x20))->m40) != 0)
        {
            (((Object2*)((uint8_t*)cur - 0x20))->m40)->vf2();
            ((Object2*)((uint8_t*)cur - 0x20))->m40 = 0;
        }
        if ((((Object2*)((uint8_t*)cur - 0x20))->m60) != 0)
        {
            (((Object2*)((uint8_t*)cur - 0x20))->m60)->vf2();
            ((Object2*)((uint8_t*)cur - 0x20))->m60 = 0;
        }
        cur = (Object2*)((uint8_t*)cur + 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    if (sub->m1de0 != 0)
    {
        sub->m1de0->vf2();
        sub->m1de0 = 0;
    }
    if (sub->m1de8 != 0)
    {
        sub->m1de8->vf2();
        sub->m1de8 = 0;
    }
    if (sub->m1d58 != 0)
    {
        sub->m1d58->vf2();
        sub->m1d58 = 0;
    }
    Object10* result8 = (Object10*)BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Next(FreeDepthStencilTargets_Free_QueueA_0);
    if (result8 != 0)
    {
        result8->m0 = aTarget;
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_32_0_Add(FreeDepthStencilTargets_Queued_QueueA_0, result8);
    }
}
}   // namespace ns_BSGraphics_Renderer_DestroyDepthStencilTarget

// @f4 0x141d158c0
namespace ns_BSGraphics_Renderer_DestroyCubeMapRenderTarget {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(void* self, void* ptr);
extern "C" uint8_t FreeCubeMapRenderTargets_Free_QueueA_0[];
extern "C" uint8_t FreeCubeMapRenderTargets_Queued_QueueA_0[];

struct Cls {
    uint8_t unk00[0x2510];
    void* unk2510;
    uint8_t unk2518[0x30];
};

extern "C" void BSGraphics_Renderer_DestroyCubeMapRenderTarget(Cls* self, uint32_t index)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + (static_cast<uint64_t>(index) << 6);
    void* p2548 = *reinterpret_cast<void**>(base + 0x2548);
    void** vtbl = *reinterpret_cast<void***>(p2548);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(p2548);

    uint8_t* slot = base + 0x2518;
    uint64_t i = 6;
    do {
        void* p = *reinterpret_cast<void**>(slot);
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
        *reinterpret_cast<void**>(slot) = nullptr;
        slot += 8;
        --i;
    } while (i != 0);

    void* p2510 = *reinterpret_cast<void**>(base + 0x2510);
    if (p2510 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p2510);
        reinterpret_cast<void(*)(void*)>(vt[2])(p2510);
        *reinterpret_cast<void**>(base + 0x2510) = nullptr;
    }

    void* r = BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Next(FreeCubeMapRenderTargets_Free_QueueA_0);
    if (r != nullptr) {
        *reinterpret_cast<uint32_t*>(r) = index;
        BSTLocklessQueue_PtrMultiProdCons_unsigned_int_4_0_Add(FreeCubeMapRenderTargets_Queued_QueueA_0, r);
    }
}
}   // namespace ns_BSGraphics_Renderer_DestroyCubeMapRenderTarget

// @f4 0x141d15980
namespace ns_BSGraphics_Renderer_SaveRenderTargetToFile {
// Windows CRITICAL_SECTION (winnt.h layout; the SDK headers are not part of this build).
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

struct Channel;

// One channel slot: the channel and its bookkeeping.
struct ChannelSlot
{
    Channel* channel;
    uint8_t slotData[0x28];
};

// Owner of the channel slots, guarded by one critical section.
struct ChannelSet
{
    uint8_t headerData[0xa68];
    ChannelSlot slots[0x2a];      // 0xa68
    uint8_t pad1288[0x2590 - 0xa68 - 0x2a * 0x30];
    _RTL_CRITICAL_SECTION lock;   // 0x2590
};

void BSGraphics_SaveD3D11TextureToFile(Channel* channel, void* data, uint32_t size, bool flag, bool immediate);

// Forwards the data to the indexed channel while holding the set's lock.
void BSGraphics_Renderer_SaveRenderTargetToFile(ChannelSet* set, uint32_t index, void* data, uint32_t size, bool flag)
{
    Channel* channel = set->slots[index].channel;
    EnterCriticalSection(&set->lock);
    BSGraphics_SaveD3D11TextureToFile(channel, data, size, flag, false);
    LeaveCriticalSection(&set->lock);
}
}   // namespace ns_BSGraphics_Renderer_SaveRenderTargetToFile

// @f4 0x141d15a00
namespace ns_BSGraphics_Renderer_SaveRenderTargetToTexture {
class BSEventFlag;
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int;
    enum Usage : int { Staging = 3 };
    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
        CRITICAL_SECTION rendererLock;
    };


    class Renderer
    {
    public:
        Texture* CreateTextureFromBuffer(unsigned int, unsigned int, char*, bool, bool, Usage, Format, bool);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;

    protected:
        Texture* SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB, bool abMipMaps, Usage aeUsage);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

// src: PC_PDB_2019 0x141d15a00
BSGraphics::Texture* BSGraphics::Renderer::SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB,
                                                                     bool abMipMaps, Usage aeUsage)
{
    if (!Data.renderTargets[auiTarget].texture)
        return 0;

    D3D11_TEXTURE2D_DESC desc;
    Data.renderTargets[auiTarget].texture->GetDesc(&desc);
    Texture* texture = BSGraphics_gRenderer.CreateTextureFromBuffer(desc.Width, desc.Height, 0, abForceSRGB, false,
                                                            aeUsage, static_cast<Format>(desc.Format), abMipMaps);
    if (aeUsage != Staging) {
        ID3D11Resource* presource;
        texture->pSRView->GetResource(&presource);
        EnterCriticalSection(&Data.rendererLock);
        BSGraphics_pContext->CopyResource(presource, Data.renderTargets[auiTarget].texture);
        LeaveCriticalSection(&Data.rendererLock);
        presource->Release();
    } else {
        EnterCriticalSection(&Data.rendererLock);
        BSGraphics_pContext->CopyResource(texture->pTexture2D, Data.renderTargets[auiTarget].texture);
        LeaveCriticalSection(&Data.rendererLock);
    }
    return texture;
}
}   // namespace ns_BSGraphics_Renderer_SaveRenderTargetToTexture

// @f4 0x141d15b70
namespace ns_BSGraphics_Renderer_CopyRenderTargetToRenderTargetCopy {
// Thread-local slot holding the active graphics device context.
extern __declspec(thread) struct DeviceContext* BSGraphics_pContext; // src: reasoned

struct ID3D11Resource;
struct ID3D11Texture2D;

struct ShaderResourceView
{
    void* vtable;
    // virtual slot 7: GetResource
};

struct RenderTarget
{
    ID3D11Texture2D* pTexture;   // +0x00
    char pad08[0x10];
    ShaderResourceView* pSRView; // +0x18
    char pad20[0x10];
};

struct DeviceContext
{
    void* vtable;
    // virtual slot 47: CopyResource
};

struct Renderer
{
    char pad0[0xa68];
    RenderTarget pRenderTargetsA[1]; // src: PDB 1.10.155
};

// GetResource is virtual slot 7 on the shader-resource view.
typedef void (*GetResourceFn)(ShaderResourceView*, ID3D11Resource**);
// CopyResource is virtual slot 47 on the device context.
typedef void (*CopyResourceFn)(DeviceContext*, ID3D11Resource*, ID3D11Texture2D*);

void BSGraphics_Renderer_CopyRenderTargetToRenderTargetCopy(Renderer* pRenderer, unsigned int auiTarget, unsigned int auiTargetCopy) // src: PDB 1.10.155
{
    ID3D11Resource* presource;
    ShaderResourceView* pSRView = pRenderer->pRenderTargetsA[auiTargetCopy].pSRView;
    ((GetResourceFn)((void**)pSRView->vtable)[7])(pSRView, &presource);

    DeviceContext* pContext = BSGraphics_pContext;
    ((CopyResourceFn)((void**)pContext->vtable)[47])(pContext, presource,
                                                     pRenderer->pRenderTargetsA[auiTarget].pTexture);
}
}   // namespace ns_BSGraphics_Renderer_CopyRenderTargetToRenderTargetCopy

// @f4 0x141d15bf0
namespace ns_BSGraphics_Renderer_AliasRenderTarget {
// Does nothing (an empty override or callback).
void BSGraphics_Renderer_AliasRenderTarget()
{
}
}   // namespace ns_BSGraphics_Renderer_AliasRenderTarget

// @f4 0x141d15c00
namespace ns_BSGraphics_Renderer_CopyRenderTargetToTexture {
struct RenderResource;
struct RenderView;
struct RenderContext;
struct ResourceProvider;

struct ResourceProviderMethods
{
    void (*precedingMethods[7])(ResourceProvider*);
    void (*GetResource)(ResourceProvider*, RenderResource**);
};

struct ResourceProvider
{
    ResourceProviderMethods* methods;
};

struct RenderContextMethods
{
    void (*precedingMethods[46])(RenderContext*);
    void (*SetResourceRange)(RenderContext*, RenderResource*, uint32_t, uint32_t,
                             uint32_t, uint32_t, RenderView*, uint32_t, void*);
    void (*SetResource)(RenderContext*, RenderResource*, RenderView*);
};

struct RenderContext
{
    RenderContextMethods* methods;
};

struct RenderSlot
{
    RenderView* view;
    void* resource;
    void* state;
    uint32_t width;
    uint32_t height;
    uint32_t format;
    uint32_t flags;
    void* owner;
};

struct RenderBindings
{
    uint8_t bindingState[0xa68];
    RenderSlot slots[1];
};

extern __declspec(thread) RenderContext* BSGraphics_pContext;

void BSGraphics_Renderer_CopyRenderTargetToTexture(RenderBindings* bindings, uint32_t slot, ResourceProvider* const* provider, bool immediate)
{
    RenderResource* resource;
    ResourceProvider* source = *provider;
    source->methods->GetResource(source, &resource);
    if (immediate)
    {
        RenderContext* context = BSGraphics_pContext;
        context->methods->SetResource(context, resource, bindings->slots[slot].view);
    }
    else
    {
        RenderContext* context = BSGraphics_pContext;
        context->methods->SetResourceRange(context, resource, 0, 0, 0, 0, bindings->slots[slot].view, 0, 0);
    }
}
}   // namespace ns_BSGraphics_Renderer_CopyRenderTargetToTexture

// @f4 0x141d15ce0
namespace ns_BSGraphics_Renderer_CopyRenderTargetToClipboard {
struct Object;

struct Object
{
    uint8_t pad0[0x2590];
    unsigned char m2590; // +0x2590
};

extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned int, int, int, int, int, __int64);
extern "C" __declspec(dllimport) void* __stdcall DeleteFileA(const char*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* BSGraphics_SaveD3D11TextureToFile(void*, const char*, int, unsigned char, unsigned char);
void* BSGraphics_DebugPrintLastComError();
unsigned char BSGraphics_CopyBitmapToClipboard(void*, int);
extern "C" __declspec(dllimport) int __stdcall GetFileSize(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void*, int, int);
extern "C" __declspec(dllimport) void* __stdcall HeapFree(void*, int, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*, void*, int, void*, __int64);

void BSGraphics_Renderer_CopyRenderTargetToClipboard(Object* apArg1, int apArg2)
{
    int tmp;
    void* value = ((void**)apArg1)[(((unsigned __int64)(unsigned int)apArg2) * 3) + (((unsigned __int64)(unsigned int)apArg2) * 3) + 333];
    EnterCriticalSection(&apArg1->m2590);
    BSGraphics_SaveD3D11TextureToFile(value, "clip.bmp", 0, 1, 0);
    LeaveCriticalSection(&apArg1->m2590);
    void* result4 = CreateFileA("clip.bmp", 0x80000000, 0, 0, 3, 0x80, 0);
    int result5 = GetFileSize(result4, 0);
    void* result6 = GetProcessHeap();
    void* result7 = HeapAlloc(result6, 0, result5);
    int result8 = ReadFile(result4, result7, result5, &tmp, 0);
    if (result8 != 0)
    {
        CloseHandle(result4);
    }
    unsigned char result10 = BSGraphics_CopyBitmapToClipboard(result7, result5);
    if (result10 == 0)
    {
        BSGraphics_DebugPrintLastComError();
    }
    void* result12 = GetProcessHeap();
    HeapFree(result12, 0, result7);
    DeleteFileA("clip.bmp");
}
}   // namespace ns_BSGraphics_Renderer_CopyRenderTargetToClipboard

// @f4 0x141d15e00
namespace ns_BSGraphics_Renderer_GenerateMipsForRenderTarget {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern __declspec(thread) uint32_t BSGraphics_pContext;

void BSGraphics_Renderer_GenerateMipsForRenderTarget(int64_t argument1,uint64_t argument2)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &BSGraphics_pContext;
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x1b0)))((uint64_t)(value1), (uint64_t)(*(uint64_t *)(argument1 + ((argument2 & 0xffffffff) + 0x38) * 0x30)));
  return;
}
}   // namespace ns_BSGraphics_Renderer_GenerateMipsForRenderTarget

// @f4 0x141d15e50
namespace ns_BSGraphics_ShutdownOcclusionQueries {
extern "C" uint8_t BSGraphics_OcclusionQueryA[];

extern "C" void BSGraphics_ShutdownOcclusionQueries()
{
    uint8_t* entry = BSGraphics_OcclusionQueryA;
    uint64_t count = 0x100;
    do {
        void* obj = *reinterpret_cast<void**>(entry);
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[2])(obj);
        }
        entry += 0x10;
    } while (--count);
}
}   // namespace ns_BSGraphics_ShutdownOcclusionQueries

// @f4 0x141d15e90
namespace ns_BSGraphics_CreateInputLayout {
struct ID3D11InputLayout;
struct ID3D11Device;

enum DXGI_FORMAT {
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R32_FLOAT = 41
};

enum D3D11_INPUT_CLASSIFICATION {
    D3D11_INPUT_PER_VERTEX_DATA,
    D3D11_INPUT_PER_INSTANCE_DATA
};

struct D3D11_INPUT_ELEMENT_DESC {
    const char* SemanticName;
    unsigned int SemanticIndex;
    DXGI_FORMAT Format;
    unsigned int InputSlot;
    unsigned int AlignedByteOffset;
    D3D11_INPUT_CLASSIFICATION InputSlotClass;
    unsigned int InstanceDataStepRate;
};

struct DeviceMethods {
    void* earlierMethods[11];
    long (*CreateInputLayout)(ID3D11Device*, const D3D11_INPUT_ELEMENT_DESC*, unsigned int,
        const void*, unsigned __int64, ID3D11InputLayout**);
};

struct ID3D11Device {
    const DeviceMethods* methods;
};

typedef unsigned __int64 VertexDescriptor;

struct VertexShaderRecord {
    unsigned char header[0x10];
    unsigned int bytecodeLength;
    unsigned char shaderData[0x74];
    unsigned char bytecode[1];
};

struct PipelineState {
    unsigned char state[0x688];
    VertexShaderRecord* vertexShader;
};

struct RenderContext {
    unsigned char contextData[0x1b70];
    PipelineState pipeline;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
extern ID3D11Device* BSGraphics_pDevice;

ID3D11InputLayout* BSGraphics_CreateInputLayout(VertexDescriptor descriptor)
{
    D3D11_INPUT_ELEMENT_DESC elements[16];

    const VertexDescriptor positionMask = (1ULL << 44) | (1ULL << 54);
    D3D11_INPUT_ELEMENT_DESC& position = elements[0];
    position.SemanticName = "POSITION";
    position.SemanticIndex = 0;
    const VertexDescriptor positionFlags = descriptor & positionMask;
    const unsigned int fullPosition = positionFlags == positionMask || positionFlags == 0;
    position.Format = fullPosition ? DXGI_FORMAT_R32G32B32A32_FLOAT : DXGI_FORMAT_R16G16B16A16_FLOAT;
    position.InputSlot = (descriptor & (1ULL << 44)) ? 0 : 1;
    position.AlignedByteOffset = 0;
    position.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    position.InstanceDataStepRate = 0;
    unsigned int count = 1;

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 45))
            slot = 0;
        else if (descriptor & (1ULL << 55))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 6) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R16G16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 46))
            slot = 0;
        else if (descriptor & (1ULL << 56))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 10) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 1;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 47))
            slot = 0;
        else if (descriptor & (1ULL << 57))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 14) & 0x3c;
        elements[count].SemanticName = "NORMAL";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 48))
            slot = 0;
        else if (descriptor & (1ULL << 58))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 18) & 0x3c;
        elements[count].SemanticName = "BINORMAL";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 49))
            slot = 0;
        else if (descriptor & (1ULL << 59))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 22) & 0x3c;
        elements[count].SemanticName = "COLOR";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 50))
            slot = 0;
        else if (descriptor & (1ULL << 60))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 26) & 0x3c;
        elements[count].SemanticName = "BLENDWEIGHT";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
        elements[count].SemanticName = "BLENDINDICES";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 8;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 51))
            slot = 0;
        else if (descriptor & (1ULL << 61))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 30) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 3;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 52))
            slot = 0;
        else if (descriptor & (1ULL << 62))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 34) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 2;
        elements[count].Format = DXGI_FORMAT_R32_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 53))
            slot = 0;
        else if (descriptor & (1ULL << 63))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 38) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 4;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 5;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 8;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 6;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 16;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 7;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 24;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
    } while (false);

    PipelineState* pipeline = BSGraphics_pCurContext ? &BSGraphics_pCurContext->pipeline : &BSGraphics_pDefaultContext->pipeline;
    VertexShaderRecord* shader = pipeline->vertexShader;
    ID3D11InputLayout* layout;
    BSGraphics_pDevice->methods->CreateInputLayout(BSGraphics_pDevice, elements, count, shader->bytecode, shader->bytecodeLength, &layout);
    return layout;
}
}   // namespace ns_BSGraphics_CreateInputLayout

// @f4 0x141d17be0
namespace ns_BSGraphics_CreateSwapChainRenderTarget {
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };

    class RenderTargetManager
    {
    public:
        void SetFrameBufferProperties(const RenderTargetProperties&);
    };
    void CreateSwapChainRenderTarget(unsigned int auiIndex);
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::RendererData* BSGraphics_pData;
extern ID3D11Device* BSGraphics_pDevice;
extern const IID GUID_6f15aaf2_d208_4e89_9ab4_489535d34f9c; // IID_ID3D11Texture2D
extern unsigned int BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, BSGraphics_gState_uiScreenWidth, BSGraphics_gState_uiScreenHeight;

// src: PC_PDB_2019 0x141d17be0
void BSGraphics::CreateSwapChainRenderTarget(unsigned int auiIndex)
{
    ID3D11Texture2D* ptex;
    BSGraphics_pData->renderWindow[auiIndex].swapChain->GetBuffer(0, GUID_6f15aaf2_d208_4e89_9ab4_489535d34f9c, reinterpret_cast<void**>(&ptex));
    BSGraphics_pDevice->CreateRenderTargetView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.rtView);
    BSGraphics_pDevice->CreateShaderResourceView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.srView);
    BSGraphics_pDevice->CreateUnorderedAccessView(ptex, 0, &BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.uaView);
    D3D11_TEXTURE2D_DESC desc;
    ptex->GetDesc(&desc);
    if (auiIndex < 2) {
        BSGraphics_gState_uiBackBufferWidth = desc.Width;
        BSGraphics_gState_uiBackBufferHeight = desc.Height;
        BSGraphics_gState_uiScreenWidth = desc.Width;
        BSGraphics_gState_uiScreenHeight = desc.Height;
    } else {
        BSGraphics_gState_uiBackBufferWidth = desc.Width > BSGraphics_gState_uiBackBufferWidth ? desc.Width : BSGraphics_gState_uiBackBufferWidth;
        BSGraphics_gState_uiBackBufferHeight = desc.Height > BSGraphics_gState_uiBackBufferHeight ? desc.Height : BSGraphics_gState_uiBackBufferHeight;
    }
    RenderTargetProperties props;
    props.uiHeight = desc.Height;
    props.uiWidth = desc.Width;
    props.bCopyable = false;
    props.bSupportUnorderedAccess = true;
    props.eFormat = RGBA8;
    props.uiMultiSample = 0;
    BSGraphics_gRenderTargetManager.SetFrameBufferProperties(props);
    BSGraphics_pData->renderWindow[auiIndex].swapChainRenderTarget.copyTexture = 0;
    ptex->Release();
}
}   // namespace ns_BSGraphics_CreateSwapChainRenderTarget
