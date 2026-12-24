// Functions of bsgraphics/win32/directxtex/DirectXTexMipmaps in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <vector>
#include <stdexcept>

// @f4 0x141d53100
namespace ns_DirectX_Generate3DMipsBoxFilter {
// src: PC_PDB_2019 0x141d53100 DirectX::_Generate3DMipsBoxFilter (BSGraphics/Win32/DirectXTex/DirectXTexMipmaps.cpp)
// src: DirectXTex jan2013 DirectXTexMipmaps.cpp, _Generate3DMipsBoxFilter (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

extern const __m128 s_boxScale;
extern const __m128 s_boxScale3D;

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};

namespace DirectX
{

typedef __m128 XMVECTOR;

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    int dimension;
};

class ScratchImage
{
public:
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;
    const Image* GetImages() const { return _image; }
    const TexMetadata& GetMetadata() const { return _metadata; }
private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);

class ScopedAlignedArrayXMVECTOR
{
public:
    explicit ScopedAlignedArrayXMVECTOR(XMVECTOR* p) : _pointer(p) {}
    ~ScopedAlignedArrayXMVECTOR()
    {
        if (_pointer)
            MemoryManager::GetSingleton().Deallocate(_pointer, true);
    }

    bool operator!() const { return (_pointer == 0); }
    XMVECTOR* get() const { return _pointer; }

private:
    XMVECTOR* _pointer;
};

long _Generate3DMipsBoxFilter(size_t depth, size_t levels, const ScratchImage& mipChain)
{
    if (!depth || !mipChain.GetImages())
        return 0x80070057;

    size_t width = mipChain.GetMetadata().width;
    size_t height = mipChain.GetMetadata().height;

    ScopedAlignedArrayXMVECTOR scanline(reinterpret_cast<XMVECTOR*>(MemoryManager::GetSingleton().Allocate((sizeof(XMVECTOR) * width * 5), 16, true)));
    if (!scanline)
        return 0x8007000e;

    XMVECTOR* target = scanline.get();

    XMVECTOR* urow0 = target + width;
    XMVECTOR* urow1 = target + width * 2;
    XMVECTOR* vrow0 = target + width * 3;
    XMVECTOR* vrow1 = target + width * 4;

    const XMVECTOR* urow2 = urow0 + 1;
    const XMVECTOR* urow3 = urow1 + 1;
    const XMVECTOR* vrow2 = vrow0 + 1;
    const XMVECTOR* vrow3 = vrow1 + 1;

    for (size_t level = 1; level < levels; ++level)
    {
        if (height == 1)
        {
            urow0 = vrow0;
            urow1 = vrow1;
        }

        if (width == 1)
        {
            urow2 = urow0;
            urow3 = urow1;
            vrow2 = vrow0;
            vrow3 = vrow1;
        }

        if (depth > 1)
        {
            for (size_t slice = 0; slice < depth; slice += 2)
            {
                const Image* srca = mipChain.GetImage(level - 1, 0, slice);
                const Image* srcb = mipChain.GetImage(level - 1, 0, slice + 1);
                const Image* dest = mipChain.GetImage(level, 0, slice >> 1);

                if (!srca || !srcb || !dest)
                    return 0x80004003;

                const uint8_t* pSrc1 = srca->pixels;
                const uint8_t* pSrc2 = srcb->pixels;
                uint8_t* pDest = dest->pixels;

                size_t aRowPitch = srca->rowPitch;
                size_t bRowPitch = srcb->rowPitch;

                size_t nheight = height >> 1;

                for (size_t y = 0; y < nheight; ++y)
                {
                    if (!_LoadScanline(urow0, width, pSrc1, aRowPitch, srca->format))
                        return 0x80004005;
                    pSrc1 += aRowPitch;

                    if (urow0 != urow1)
                    {
                        if (!_LoadScanline(urow1, width, pSrc1, aRowPitch, srca->format))
                            return 0x80004005;
                        pSrc1 += aRowPitch;
                    }

                    if (urow0 != vrow0)
                    {
                        if (!_LoadScanline(vrow0, width, pSrc2, bRowPitch, srcb->format))
                            return 0x80004005;
                        pSrc2 += bRowPitch;
                    }

                    if (urow0 != vrow1 && vrow0 != vrow1)
                    {
                        if (!_LoadScanline(vrow1, width, pSrc2, bRowPitch, srcb->format))
                            return 0x80004005;
                        pSrc2 += bRowPitch;
                    }

                    size_t nwidth = width >> 1;

                    for (size_t x = 0; x < nwidth; ++x)
                    {
                        size_t x2 = x * 2;

                        XMVECTOR v = _mm_add_ps(urow0[x2], urow1[x2]);
                        v = _mm_add_ps(v, urow2[x2]);
                        v = _mm_add_ps(v, urow3[x2]);
                        v = _mm_add_ps(v, vrow0[x2]);
                        v = _mm_add_ps(v, vrow1[x2]);
                        v = _mm_add_ps(v, vrow2[x2]);
                        v = _mm_add_ps(v, vrow3[x2]);

                        target[x] = _mm_mul_ps(v, s_boxScale3D);
                    }

                    if (!_StoreScanline(pDest, dest->rowPitch, dest->format, target, nwidth))
                        return 0x80004005;
                    pDest += dest->rowPitch;
                }
            }
        }
        else
        {
            const Image* src = mipChain.GetImage(level - 1, 0, 0);
            const Image* dest = mipChain.GetImage(level, 0, 0);

            if (!src || !dest)
                return 0x80004003;

            const uint8_t* pSrc = src->pixels;
            uint8_t* pDest = dest->pixels;

            size_t rowPitch = src->rowPitch;

            size_t nheight = height >> 1;

            for (size_t y = 0; y < nheight; ++y)
            {
                if (!_LoadScanline(urow0, width, pSrc, rowPitch, src->format))
                    return 0x80004005;
                pSrc += rowPitch;

                if (urow0 != urow1)
                {
                    if (!_LoadScanline(urow1, width, pSrc, rowPitch, src->format))
                        return 0x80004005;
                    pSrc += rowPitch;
                }

                size_t nwidth = width >> 1;

                for (size_t x = 0; x < nwidth; ++x)
                {
                    size_t x2 = x * 2;

                    XMVECTOR v = _mm_add_ps(urow0[x2], urow1[x2]);
                    v = _mm_add_ps(v, urow2[x2]);
                    v = _mm_add_ps(v, urow3[x2]);

                    target[x] = _mm_mul_ps(v, s_boxScale);
                }

                if (!_StoreScanline(pDest, dest->rowPitch, dest->format, target, nwidth))
                    return 0x80004005;
                pDest += dest->rowPitch;
            }
        }

        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        if (depth > 1)
            depth >>= 1;
    }

    return 0;
}

}
}   // namespace ns_DirectX_Generate3DMipsBoxFilter

// @f4 0x141d537b0
namespace ns_std_Allocate_DirectX_Image {
// std_Allocate_DirectX_Image: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_DirectX_Image(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_DirectX_Image

// @f4 0x141d53cc0
namespace ns_ScopedObject_IWICBitmapLock_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICBitmapLock_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICBitmapLock_dtor

// @f4 0x141d53cf0
namespace ns_ScopedObject_IWICPixelFormatInfo2_dtor {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void ScopedObject_IWICPixelFormatInfo2_dtor(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace ns_ScopedObject_IWICPixelFormatInfo2_dtor

// @f4 0x141d53d20
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_DirectX_Image_std_allocator_DirectX_Image_dtor(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_dtor

// @f4 0x141d53e20
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to {
struct Elem { uint64_t a, b, c, d, e, f; };
struct Vec {
    Elem* first;
    Elem* last;
    Elem* endCap;
    size_t std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to(size_t count) const;
};
size_t Vec::std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to(size_t count) const {
    size_t cap = (size_t)(endCap - first);
    size_t maxSz = 0x555555555555555ULL;
    cap = (maxSz - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to

// @f4 0x141d53e80
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Inside {
struct Range
{
    uint64_t lower;
    uint64_t upper;
};

bool std_vector_DirectX_Image_std_allocator_DirectX_Image_Inside(const Range* range, uint64_t value)
{
    if (value < range->upper && range->lower <= value)
        return true;
    return false;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Inside

// @f4 0x141d53ea0
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Orphan_range {
// Does nothing (an empty override or callback).
void std_vector_DirectX_Image_std_allocator_DirectX_Image_Orphan_range()
{
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Orphan_range

// @f4 0x141d53eb0
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t flags, bool aligned);
void MemoryManager_Deallocate(uint64_t* heap, void* memory, int flags);

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Vector : std::_Container_base0 {
    Element* begin;
    Element* end;
    Element* capacity;
};

void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(Vector* vector, size_t requested)
{
    Element* buffer = 0;
    if (requested != 0) {
        void* raw = 0;
        if (requested <= 0x555555555555555ULL) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            raw = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, requested * sizeof(Element), 0, false);
            buffer = static_cast<Element*>(raw);
        }
        if (!raw)
            std::_Xbad_alloc();
    }

    Element* last = vector->end;
    Element* current = vector->begin;
    Element* destination = buffer;
    while (current != last) {
        if (destination)
            *destination = *current;
        ++current;
        ++destination;
    }

    Element* oldBegin = vector->begin;
    ptrdiff_t oldCount = vector->end - oldBegin;

    if (oldBegin) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldBegin, 0);
    }

    vector->_Orphan_all();
    vector->begin = buffer;
    vector->capacity = buffer + requested;
    vector->end = buffer + oldCount;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate

// @f4 0x141d54020
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve_u_int64 {
namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

// A three-pointer view of the vector's storage. Each element occupies 48 bytes.
struct ElementVector {
    char* first;       // +0x00
    char* last;        // +0x08
    char* storageEnd;  // +0x10
};

void* std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to(ElementVector* self, size_t count);
void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(ElementVector* self, void* fresh);

// std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve_u_int64: reserve room for `count` additional elements when the current
// capacity is too small, then grow through the two helper routines.
// src: reasoned name from the MSVC std::vector<T>::reserve shape (max_size magic
// and the "vector<T> too long" length check).
void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve_u_int64(ElementVector* self, size_t count)
{
    ptrdiff_t availableBytes = self->storageEnd - self->last;
    size_t available = (size_t)(availableBytes / (ptrdiff_t)48);
    if (available >= count)
        return;

    ptrdiff_t usedBytes = self->last - self->first;
    size_t used = (size_t)(usedBytes / (ptrdiff_t)48);
    if (0x555555555555555ULL - used < count)
        std::_Xlength_error("vector<T> too long");

    void* fresh = std_vector_DirectX_Image_std_allocator_DirectX_Image_Grow_to(self, used + count);
    std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(self, fresh);
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve_u_int64

// @f4 0x141d540c0
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Tidy {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_DirectX_Image_std_allocator_DirectX_Image_Tidy(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Tidy

// @f4 0x141d54160
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Xlen {
// std_vector_DirectX_Image_std_allocator_DirectX_Image_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_DirectX_Image_std_allocator_DirectX_Image_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_Xlen

// @f4 0x141d54180
namespace ns_std_Wrap_alloc_std_allocator_DirectX_Image_allocate {
// std_Wrap_alloc_std_allocator_DirectX_Image_allocate: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_Wrap_alloc_std_allocator_DirectX_Image_allocate(size_t a_count);
};

Item* Allocator::std_Wrap_alloc_std_allocator_DirectX_Image_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_DirectX_Image_allocate

// @f4 0x141d541f0
namespace ns_std_allocator_DirectX_Image_allocate {
// std_allocator_DirectX_Image_allocate: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_DirectX_Image_allocate(size_t a_count);
};

Item* Allocator::std_allocator_DirectX_Image_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_DirectX_Image_allocate

// @f4 0x141d54290
namespace ns_std_Wrap_alloc_std_allocator_DirectX_Image_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_DirectX_Image_deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_DirectX_Image_deallocate

// @f4 0x141d542d0
namespace ns_std_allocator_DirectX_Image_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_DirectX_Image_deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_allocator_DirectX_Image_deallocate

// @f4 0x141d54350
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_push_back {
extern "C" void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve_u_int64(void* self, uint32_t count);

struct Elem {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
};

struct Cls {
    Elem* begin;
    Elem* end;
    Elem* capacityEnd;
};

extern "C" void std_vector_DirectX_Image_std_allocator_DirectX_Image_push_back(Cls* self, Elem* pos)
{
    Elem* end = self->end;
    if (pos < end && self->begin <= pos) {
        int64_t diff = reinterpret_cast<int64_t>(pos) - reinterpret_cast<int64_t>(self->begin);
        int64_t idx = diff / 0x30;
        if (end == self->capacityEnd) {
            std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve_u_int64(self, 1);
        }
        Elem* dst = self->end;
        Elem* src = self->begin + idx;
        if (dst != nullptr) {
            dst->f00 = src->f00;
            dst->f08 = src->f08;
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            dst->f20 = src->f20;
            dst->f28 = src->f28;
        }
        self->end = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(self->end) + 0x30);
        return;
    }
    if (end == self->capacityEnd) {
        std_vector_DirectX_Image_std_allocator_DirectX_Image_Reserve_u_int64(self, 1);
    }
    Elem* dst = self->end;
    if (dst != nullptr) {
        dst->f00 = pos->f00;
        dst->f08 = pos->f08;
        dst->f10 = pos->f10;
        dst->f18 = pos->f18;
        dst->f20 = pos->f20;
        dst->f28 = pos->f28;
    }
    self->end = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(self->end) + 0x30);
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_push_back

// @f4 0x141d54460
namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_reserve_DirectXTexMipmaps {
// src: reasoned (a 48-byte element)
struct Element
{
    uint64_t q[6];
};

// src: reasoned (VS2012 std::vector layout)
struct Vector
{
    void std_vector_DirectX_Image_std_allocator_DirectX_Image_reserve_DirectXTexMipmaps(size_t count);
    void std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(size_t count); // _Reallocate

    Element* first; // 0x00
    Element* last;  // 0x08
    Element* end;   // 0x10
};

// reserve(count).
void Vector::std_vector_DirectX_Image_std_allocator_DirectX_Image_reserve_DirectXTexMipmaps(size_t count)
{
    if ((size_t)(end - first) < count)
    {
        if (count > (size_t)-1 / sizeof(Element))
            std::_Xlength_error("vector<T> too long");
        std_vector_DirectX_Image_std_allocator_DirectX_Image_Reallocate(count);
    }
}
}   // namespace ns_std_vector_DirectX_Image_std_allocator_DirectX_Image_reserve_DirectXTexMipmaps
