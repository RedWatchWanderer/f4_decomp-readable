// Functions of bsshader/ImageSpaceShaderParam in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14282c200
namespace ns_ImageSpaceShaderParam_ctor {
class NiTexture;
template <class T> class NiPointer {
    T* pointer;
};

namespace BSGraphics {
enum TextureFilterMode { UnknownTextureFilterMode };
}

// src: RTTI
template <class T> class NiTObjectArray {
public:
    NiTObjectArray() throw() : capacity(0), length(0), size(0), growth(1) { data = 0; }
    virtual ~NiTObjectArray() throw();

    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
template <class T> class NiTPrimitiveArray {
public:
    NiTPrimitiveArray() throw() : capacity(0), length(0), size(0), growth(1) { data = 0; }
    virtual ~NiTPrimitiveArray() throw();

    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
class ImageSpaceEffectParam {
public:
    ImageSpaceEffectParam() throw();
    virtual ~ImageSpaceEffectParam() throw();

    uint32_t field08;       // 0x08
    uint8_t field0c;        // 0x0c
    void* field10;          // 0x10
    void* field18;          // 0x18
    uint8_t field20;        // 0x20
    uint32_t field24;       // 0x24
    uint32_t field28;       // 0x28
    float field2c;          // 0x2c
    void* field30;          // 0x30
    uint32_t field38;       // 0x38
    void* field40;          // 0x40
    uint32_t field48;       // 0x48
};

// src: RTTI
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    ImageSpaceShaderParam() throw();
    virtual ~ImageSpaceShaderParam() throw();

    NiTObjectArray<NiPointer<NiTexture> > textures;                         // 0x50
    NiTPrimitiveArray<BSGraphics::TextureFilterMode> filters;               // 0x68
    uint32_t field80;
    uint32_t field84;
    uint32_t field88;
};

ImageSpaceEffectParam::ImageSpaceEffectParam() throw()
    : field08(0), field0c(0), field20(0), field24(0), field28(0), field2c(7.0f),
      field30(0), field38(0), field40(0), field48(0)
{
}

ImageSpaceShaderParam::ImageSpaceShaderParam() throw()
    : field80(0), field84(0), field88(0)
{
    field10 = 0;
    field18 = 0;
}
}   // namespace ns_ImageSpaceShaderParam_ctor

// @f4 0x14282c290
namespace ns_ImageSpaceShaderParam_dtor {
uint64_t ImageSpaceShaderParam_ClearConstantGroup();
uint64_t NiFree_void(uint64_t);
uint64_t NiTNewInterface_NiPointer_NiTexture_Deallocate(uint64_t);

extern unsigned char ImageSpaceShaderParam_vftable[];
extern unsigned char NiTArray_vftable_10[];
extern unsigned char NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable[];
extern unsigned char ImageSpaceEffectParam_vftable[];

uint64_t ImageSpaceShaderParam_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ImageSpaceShaderParam_vftable);
    ImageSpaceShaderParam_ClearConstantGroup();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(NiTArray_vftable_10);
    NiFree_void(value3);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable);
    NiTNewInterface_NiPointer_NiTexture_Deallocate(value6);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ImageSpaceEffectParam_vftable);
    return reinterpret_cast<uintptr_t>(ImageSpaceEffectParam_vftable);
}
}   // namespace ns_ImageSpaceShaderParam_dtor

// @f4 0x14282c2f0
namespace ns_ImageSpaceShaderParam_ClearConstantGroup {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void ImageSpaceShaderParam_ClearConstantGroup(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u30 = 0;
	apThis->u38 = 0;
	}
	unsigned __int64 v1 = apThis->u40;
	if (v1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	apThis->u40 = 0;
	apThis->u48 = 0;
	}
}
}   // namespace ns_ImageSpaceShaderParam_ClearConstantGroup

// @f4 0x14282c3e0
namespace ns_ImageSpaceShaderParam_SetVertexConstant {
struct ImageSpaceShaderParam_SetVertexConstant_Object
{
    uint8_t unknown000[0x30];
    float* values;
};

void ImageSpaceShaderParam_SetVertexConstant(ImageSpaceShaderParam_SetVertexConstant_Object* object, int index, float first, float second, float third, float fourth)
{
    float* slot = &object->values[index * 4];
    slot[0] = first;
    slot[1] = second;
    slot[2] = third;
    slot[3] = fourth;
}
}   // namespace ns_ImageSpaceShaderParam_SetVertexConstant

// @f4 0x14282c420
namespace ns_ImageSpaceShaderParam_SetPixelConstant_int_float {
struct Record { uint32_t tag; float x; float y; float z; };
struct Container { char header[0x40]; uint32_t* data; };
void ImageSpaceShaderParam_SetPixelConstant_int_float(Container* container, int index, const Record* source)
{
 uint32_t* base = container->data;
 float fx=source->x; float fy=source->y; float fz=source->z; uint32_t tag=source->tag; index=index*4;
 Record* dst=(Record*)&base[index];
 dst->tag=tag; dst->x=fx; dst->y=fy; dst->z=fz;
}
}   // namespace ns_ImageSpaceShaderParam_SetPixelConstant_int_float

// @f4 0x14282c460
namespace ns_ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float {
struct ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float_Object
{
    uint8_t unknown000[0x40];
    float* values;
};

void ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float_Object* object, int index, float first, float second, float third, float fourth)
{
    int64_t offset = index * 4;
    float* values = object->values;
    values[offset] = first;
    values[offset + 1] = second;
    values[offset + 2] = third;
    values[offset + 3] = fourth;
}
}   // namespace ns_ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float

// @f4 0x14282c4a0
namespace ns_ImageSpaceShaderParam_SetPixelConstant_int_float_int {
struct Object {
    char pad00[0x40];
    uint32_t* data;  // 40
};

// Copies size bytes into the data at row index (4 values per row).
void ImageSpaceShaderParam_SetPixelConstant_int_float_int(Object* object, int32_t row, const void* source, int32_t size)
{
    memcpy(&object->data[row * 4], source, size);
}
}   // namespace ns_ImageSpaceShaderParam_SetPixelConstant_int_float_int

// @f4 0x14282c4d0
namespace ns_ImageSpaceShaderParam_SetBlurClearMode {
extern bool BSShaderManager_bSLIMode;
struct Object {
    char pad00[0xc];
    bool enabled;  // 0C
};

// Copies the global flag at 0x146721acb into the object's flag at +0xc.
void ImageSpaceShaderParam_SetBlurClearMode(Object* object)
{
    object->enabled = BSShaderManager_bSLIMode != 0;
}
}   // namespace ns_ImageSpaceShaderParam_SetBlurClearMode

// @f4 0x14282c4e0
namespace ns_NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_ctor {
// The allocator used by NiTArray<T, NiTNewInterface<T> >: returns a pointer to
// an array of 8-byte element slots (a count header followed by the elements).
extern "C" {
extern char NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable;                  // vftable of NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > >
void* NiTNewInterface_NiPointer_NiTexture_Allocate(unsigned int count);
}

#pragma pack(push, 2)
typedef struct {
    void* vftable;            // 0x00
    void* items;              // 0x08
    uint16_t size;            // 0x10
    uint32_t allocatedSize;   // 0x12
    uint16_t growBy;          // 0x16
} NiTArrayNiTexture;
#pragma pack(pop)

// src: RTTI (the vftable symbol names NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > >)
NiTArrayNiTexture* ConstructNiTArrayNiTexture(NiTArrayNiTexture* self, uint16_t size, uint16_t growBy) {
    self->size = size;
    self->vftable = &NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable;
    self->growBy = growBy;
    self->allocatedSize = 0;
    self->items = size ? NiTNewInterface_NiPointer_NiTexture_Allocate(size) : nullptr;
    return self;
}
}   // namespace ns_NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_ctor

// @f4 0x14282c530
namespace ns_NiTArray_ctor_ImageSpaceShaderParam {
// Allocation service used by the array's allocator interface (src: callee at 0x141b3d6c0).
extern "C" void* NiMalloc_u_int64(size_t byteCount);

// Virtual dispatch table of NiTArray<BSGraphics::TextureFilterMode,
// NiTMallocInterface<BSGraphics::TextureFilterMode> > (src: RTTI/vtable name).
extern "C" char NiTArray_vftable_10;

// Stand-in for the fixed-size portion of the typed array object.
struct TypedArrayHeader {
    void* vtable;      // 0x00
    void* data;        // 0x08
    uint16_t capacity; // 0x10
    uint16_t zero1;    // 0x12
    uint16_t zero2;    // 0x14
    uint16_t growth;   // 0x16
};

// Constructs a typed array with the given initial capacity and growth increment.
TypedArrayHeader* NiTArray_ctor_ImageSpaceShaderParam(TypedArrayHeader* self, uint16_t capacity, uint16_t growth)
{
    self->capacity = capacity;
    self->vtable = (void*)&NiTArray_vftable_10;
    self->growth = growth;
    self->zero1 = 0;
    self->zero2 = 0;
    if (capacity != 0) {
        self->data = NiMalloc_u_int64((size_t)capacity * 4);
    } else {
        self->data = 0;
    }
    return self;
}
}   // namespace ns_NiTArray_ctor_ImageSpaceShaderParam

// @f4 0x14282c580
namespace ns_NiTObjectArray_NiPointer_NiTexture_ctor {
struct NiTArray_NiTexture { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable[]; extern const void* const NiTObjectArray_NiPointer_NiTexture_vftable[];
void* NiTNewInterface_NiPointer_NiTexture_Allocate(size_t count);
NiTArray_NiTexture* ConstructNiTObjectArray_NiPointer_NiTexture(NiTArray_NiTexture* a, uint16_t maxSize, uint16_t growBy) { a->vtable = NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)NiTNewInterface_NiPointer_NiTexture_Allocate(maxSize); else a->m_pBase = nullptr; a->vtable = NiTObjectArray_NiPointer_NiTexture_vftable; return a; }
}   // namespace ns_NiTObjectArray_NiPointer_NiTexture_ctor

// @f4 0x14282c5e0
namespace ns_NiTPrimitiveArray_BSGraphics_TextureFilterMode_ctor {
namespace BSGraphics {
// A texture filtering mode.  src: RTTI (template argument)
enum TextureFilterMode {
    TEXTURE_FILTER_MODE_NEAREST
};
}

void* NiMalloc_u_int64(size_t size);

// Allocates NiTArray storage with NiMalloc.  src: RTTI
template <class T>
class NiTMallocInterface {
public:
    static T* Allocate(uint32_t count) { return static_cast<T*>(NiMalloc_u_int64(count * sizeof(T))); }
};

// The engine's growable array.  src: RTTI
template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(uint16_t maxSize, uint16_t growBy) : maxSize(maxSize), size(0), effectiveSize(0), growBy(growBy) {
        if (maxSize) {
            data = Allocator::Allocate(maxSize);
        } else {
            data = 0;
        }
    }
    virtual ~NiTArray();

    T* data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;
};

// An NiTArray of plain values.  src: RTTI
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(uint16_t maxSize, uint16_t growBy) : NiTArray<T, NiTMallocInterface<T> >(maxSize, growBy) {}
    virtual ~NiTPrimitiveArray();
};

template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::NiTPrimitiveArray(uint16_t maxSize, uint16_t growBy);
}   // namespace ns_NiTPrimitiveArray_BSGraphics_TextureFilterMode_ctor

// @f4 0x14282c700
namespace ns_NiPointer_NiTexture_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_NiTexture_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiTexture_vector_deleting_dtor

// @f4 0x14282c7f0
namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceShaderParam {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiTexture_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_ImageSpaceShaderParam(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable;
    NiTNewInterface_NiPointer_NiTexture_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceShaderParam

// @f4 0x14282c860
namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceShaderParam_2 {
struct MemoryManager;
enum TextureFilterMode : uint32_t;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const NiTArray_vftable_10[];

void NiFree_void(TextureFilterMode* entries);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct TextureFilterArray
{
    const void* dispatch;
    TextureFilterMode* entries;

    TextureFilterArray* NiTArray_scalar_deleting_dtor_ImageSpaceShaderParam_2(uint32_t flags);
};

TextureFilterArray* TextureFilterArray::NiTArray_scalar_deleting_dtor_ImageSpaceShaderParam_2(uint32_t flags)
{
    dispatch = NiTArray_vftable_10;
    NiFree_void(entries);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_ImageSpaceShaderParam_2

// @f4 0x14282c8d0
namespace ns_NiTObjectArray_NiPointer_NiTexture_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiTexture_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_NiPointer_NiTexture_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_NiPointer_NiTexture_NiTNewInterface_NiPointer_NiTexture_vftable;
    NiTNewInterface_NiPointer_NiTexture_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTObjectArray_NiPointer_NiTexture_scalar_deleting_dtor

// @f4 0x14282c940
namespace ns_NiTPrimitiveArray_BSGraphics_TextureFilterMode_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_10;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_void(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTPrimitiveArray_BSGraphics_TextureFilterMode_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_10;
    NiFree_void(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTPrimitiveArray_BSGraphics_TextureFilterMode_scalar_deleting_dtor

// @f4 0x14282c9b0
namespace ns_ImageSpaceEffectParam_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ImageSpaceEffectParam, vtable slot 0 is its scalar deleting destructor)
class ImageSpaceEffectParam
{
public:
	virtual ~ImageSpaceEffectParam() {}

	void* ImageSpaceEffectParam_scalar_deleting_dtor(unsigned int flags);
};

void* ImageSpaceEffectParam::ImageSpaceEffectParam_scalar_deleting_dtor(unsigned int flags)
{
	this->ImageSpaceEffectParam::~ImageSpaceEffectParam();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ImageSpaceEffectParam_scalar_deleting_dtor

// @f4 0x14282ca00
namespace ns_ImageSpaceShaderParam_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void NiFree(void* memory) throw();

class NiTexture;
template <class T> class NiPointer {
    T* pointer;
};

namespace BSGraphics {
enum TextureFilterMode { UnknownTextureFilterMode };
}

void NiTNewInterface_NiPointer_NiTexture_Deallocate(NiPointer<NiTexture>* textures) throw();

template <class T> class NiTMallocInterface {
public:
    static void Destroy(T* values) throw() {
        NiFree(values);
    }
};

template <class T> class NiTNewInterface {
public:
    static void Destroy(T* values) throw() {
        NiTNewInterface_NiPointer_NiTexture_Deallocate(values);
    }
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray() throw() {
        Allocator::Destroy(data);
    }

private:
    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam() throw() {}

private:
    char reserved[0x48];
};

// src: RTTI
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }

    virtual ~ImageSpaceShaderParam() throw() {
        ImageSpaceShaderParam_ClearConstantGroup();
    }

    void* ImageSpaceShaderParam_scalar_deleting_dtor(unsigned int flags);

private:
    void ImageSpaceShaderParam_ClearConstantGroup() throw();

    NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > > textures;
    NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode> > filters;
};

void* ImageSpaceShaderParam::ImageSpaceShaderParam_scalar_deleting_dtor(unsigned int flags) {
    this->ImageSpaceShaderParam::~ImageSpaceShaderParam();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_ImageSpaceShaderParam_scalar_deleting_dtor

// @f4 0x14282cb60
namespace ns_NiTNewInterface_NiPointer_NiTexture_Deallocate {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_NiTexture_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_NiTexture_Deallocate
