// Functions of bsmovie/win32/MoviePlayer_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1424862c0
namespace ns_Close_RAD_3D_image_pow2 {
namespace BSGraphics
{
    class Texture;

    class Renderer
    {
    public:
        void DecRef(Texture* apTexture);
    };
}

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);

public:
    static MemoryManager& GetSingleton();
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSTriShape
{
public:
    virtual void* Destroy(uint32_t auiFlags);
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer
{
public:
    void Release()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long count = _InterlockedDecrement(&pObject->refCount);
            if (count == 0)
                pObject->DeleteThis();
        }
    }

    T* m_pObject;
};

struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear()
    {
        NiPointer<BSTriShape>* items = static_cast<NiPointer<BSTriShape>*>(data);
        if (items)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
            {
                items->Release();
                ++items;
            }
            Deallocate();
            size = 0;
        }
    }
};

struct BINKTEXTURESET
{
    unsigned int pixel_size;
    unsigned int width;
    unsigned int height;
    unsigned int texture_count;
    int lin_texture;
    unsigned int pitch;
    unsigned int total_textures;
    unsigned int textures_across;
    unsigned int textures_down;
    unsigned int remnant_width;
    unsigned int remnant_height;
    unsigned int remnant_input_width;
    unsigned int remnant_input_height;
    unsigned int maximum_texture_size;
    BSGraphics::Texture** d3d_textures;
    ShapeArray ShapesA;
    BSGraphics::Texture* texture;
};

// src: PC_PDB_2019 0x1424862c0
void Close_RAD_3D_image_pow2(BINKTEXTURESET* rad_image)
{
    if (rad_image->d3d_textures)
    {
        for (unsigned int i = 0; i < rad_image->total_textures; ++i)
        {
            if (rad_image->d3d_textures[i])
                BSGraphics_gRenderer.DecRef(rad_image->d3d_textures[i]);
        }
        rad_image->d3d_textures = 0;
        rad_image->ShapesA.Clear();
        MemoryManager::GetSingleton().Deallocate(rad_image, false);
    }
}
}   // namespace ns_Close_RAD_3D_image_pow2

// @f4 0x1424863b0
namespace ns_Lock_RAD_3D_image_pow2 {
// src: PC_PDB_2019 0x1424863b0

namespace BSGraphics {

class Texture;

enum Map {
    Map_WriteDiscard = 4
};

class TextureAccess {
public:
    void* data;
    uint32_t pitch;
    uint32_t reserved;
};

class Renderer {
public:
    bool MapTexture(Texture* tex, Map mapMode, TextureAccess& access);
};

} // namespace BSGraphics

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

struct BINKTEXTURESET {
    uint32_t unk00[3];
    uint32_t cur_idx;
    uint32_t unk10[2];
    uint32_t count;
    uint32_t full_cols;
    uint32_t full_rows;
    uint32_t rem_w;
    uint32_t rem_h;
    uint32_t unk2c[2];
    uint32_t tile_size;
    BSGraphics::Texture** textures;
};

int Lock_RAD_3D_image_pow2(BINKTEXTURESET* set, void* out_ptr, unsigned int* out_pitch,
                           unsigned int* out_x, unsigned int* out_y,
                           unsigned int* out_w, unsigned int* out_h) {
    if (set->cur_idx < set->count) {
        BSGraphics::TextureAccess access;
        if (BSGraphics_gRenderer.MapTexture(set->textures[set->cur_idx], BSGraphics::Map_WriteDiscard, access)) {
            if (out_ptr) {
                *reinterpret_cast<void**>(out_ptr) = access.data;
            }
            if (out_pitch) {
                *out_pitch = access.pitch;
            }
            uint32_t idx = set->cur_idx;
            uint32_t cols = (set->rem_w != 0 ? 1 : 0) + set->full_cols;
            uint32_t row = idx / cols;
            uint32_t col = idx - row * cols;
            if (out_x) {
                *out_x = col * set->tile_size;
            }
            if (out_y) {
                *out_y = row * set->tile_size;
            }
            if (out_w) {
                *out_w = (col >= set->full_cols) ? set->rem_w : set->tile_size;
            }
            if (out_h) {
                if (row >= set->full_rows) {
                    *out_h = set->rem_h;
                } else {
                    *out_h = set->tile_size;
                }
            }
            ++set->cur_idx;
            return 1;
        }
    }
    set->cur_idx = 0;
    return 0;
}
}   // namespace ns_Lock_RAD_3D_image_pow2

// @f4 0x142486500
namespace ns_Setup_Renderstate {
struct F4Ctx {
    uint32_t flags00;       // +0x00
    uint8_t pad04[0x14];    // +0x04
    uint32_t flags18;       // +0x18
    uint8_t pad1c[0xac];    // +0x1c
    uint32_t f0c8;          // +0xc8
    uint8_t pad0cc[0x294];  // +0xcc
    uint32_t f360;          // +0x360
    uint8_t pad364[0x3c];   // +0x364
    uint32_t f3a0;          // +0x3a0
};

struct F4Base {
    uint8_t pad00[0x1b70];
    F4Ctx ctx;              // +0x1b70
};

extern __declspec(thread) F4Base* BSGraphics_pCurContext;
extern F4Base* BSGraphics_pDefaultContext;

namespace {

inline F4Ctx* F4GetCtx()
{
    if (BSGraphics_pCurContext != nullptr) {
        return &BSGraphics_pCurContext->ctx;
    }
    return &BSGraphics_pDefaultContext->ctx;
}

}  // namespace

void Setup_Renderstate()
{
    F4Ctx* ctx = F4GetCtx();
    if (ctx->f0c8 != 0) {
        ctx->flags00 |= 0x10;
        ctx->f0c8 = 0;
    }

    ctx = F4GetCtx();
    if (ctx->f3a0 != 2) {
        ctx->flags18 |= 1;
        ctx->f3a0 = 2;
    }

    ctx = F4GetCtx();
    if (ctx->f360 != 0) {
        ctx->flags18 |= 1;
        ctx->f360 = 0;
    }
}
}   // namespace ns_Setup_Renderstate

// @f4 0x142486970
namespace ns_Decompress_frame {
extern "C" __declspec(dllimport) void BinkDoFrame(void* bink);
extern "C" __declspec(dllimport) uint32_t BinkShouldSkip(void* bink);
extern "C" __declspec(dllimport) void BinkNextFrame(void* bink);
extern "C" __declspec(dllimport) uint32_t BinkCopyToBufferRect(void* bink, void* dest, uint32_t destPitch,
                                                               uint32_t destHeight, uint32_t destX, uint32_t destY,
                                                               uint32_t srcX, uint32_t srcY, uint32_t srcW,
                                                               uint32_t srcH, uint32_t flags);

extern uint8_t BSGraphics_gRenderer;

struct BinkHandle {
    uint32_t unk00;
    uint32_t height;
};

struct FrameState {
    uint8_t unk00[0xc];
    uint32_t frame;
    uint8_t unk10[8];
    uint32_t frameCount;
    uint32_t columns;
    uint32_t rows;
    uint32_t partialWidth;
    uint32_t partialHeight;
    uint8_t unk2c[8];
    uint32_t tileSize;
    void** frames;
};

struct BufferInfo {
    void* data;
    uint32_t pitch;
};

bool BSGraphics_Renderer_MapTexture(void* context, void* frameData, uint32_t mode, BufferInfo* out);
void BSGraphics_Renderer_UnmapTexture(void* context, void* frameData);

// src: PC_PDB_2019 0x142486970
uint32_t Decompress_frame(BinkHandle* bink, FrameState* state, bool enable)
{
    uint32_t flags = (enable ? 0x80000000u : 0u) | 3u;
    uint32_t skipped = 0;

    BinkDoFrame(bink);
    while (BinkShouldSkip(bink)) {
        BinkNextFrame(bink);
        BinkDoFrame(bink);
        ++skipped;
    }

    uint32_t zero = 0;
    while (state->frame < state->frameCount) {
        BufferInfo buffer;
        if (!BSGraphics_Renderer_MapTexture(&BSGraphics_gRenderer, state->frames[state->frame], 4, &buffer))
            break;

        uint32_t frame = state->frame;
        uint32_t divisor = state->columns + (state->partialWidth != 0);
        uint32_t row = frame / divisor;
        uint32_t column = frame - row * divisor;
        uint32_t tile = state->tileSize;
        uint32_t srcX = column * tile;
        uint32_t srcY = row * tile;
        uint32_t srcW = column >= state->columns ? state->partialWidth : tile;
        uint32_t srcH = row < state->rows ? tile : state->partialHeight;

        state->frame = frame + 1;
        bool succeeded = BinkCopyToBufferRect(bink, buffer.data, buffer.pitch, bink->height,
                                              zero, zero, srcX, srcY, srcW, srcH, flags) != 0;
        BSGraphics_Renderer_UnmapTexture(&BSGraphics_gRenderer, state->frames[state->frame - 1]);
        if (!succeeded)
            continue;
        return skipped;
    }

    state->frame = zero;
    return skipped;
}
}   // namespace ns_Decompress_frame

// @f4 0x142486b20
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Add_BSTriShape {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Add_BSTriShape(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_Add_BSTriShape

// @f4 0x142486bc0
namespace ns_BSAutoLock_BSGraphics_Renderer_BSAutoLockDefaultPolicy_ctor {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BSGraphics_Renderer_Lock(unsigned __int64);

Object* BSAutoLock_BSGraphics_Renderer_BSAutoLockDefaultPolicy_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = auiArg1;
	BSGraphics_Renderer_Lock(auiArg1);
	return apThis;
}
}   // namespace ns_BSAutoLock_BSGraphics_Renderer_BSAutoLockDefaultPolicy_ctor

// @f4 0x142486c20
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSTriShape;  // NiPointer<BSTriShape>

// BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTriShapeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTriShape>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_AddUninitialized
