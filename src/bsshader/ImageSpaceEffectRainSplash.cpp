// Functions of bsshader/ImageSpaceEffectRainSplash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14287c900
namespace ns_ImageSpaceEffectRainSplash_Setup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);

struct ImageSpaceEffectParam {};
struct ImageSpaceShaderParam : ImageSpaceEffectParam {};
ImageSpaceShaderParam* ImageSpaceShaderParam_ctor(void*);
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam*, int, int);

inline ImageSpaceShaderParam* CreateShaderParam() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x90, 0, false);
    return memory ? ImageSpaceShaderParam_ctor(memory) : 0;
}

template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    unsigned short capacity, size, used, growBy;

    void SetAt(unsigned short index, T value) {
        if (index >= size) {
            size = index + 1;
            if (value)
                ++used;
        } else if (value) {
            if (!data[index])
                ++used;
        } else if (data[index]) {
            --used;
        }
        data[index] = value;
    }
};

struct ImageSpaceManager;
class ImageSpaceEffect {
public:
    void SetEffectCount(unsigned);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    bool bIsActive, bParamsChanged;
    EffectArray<ImageSpaceEffect*> pEffectList;
    EffectArray<ImageSpaceEffectParam*> pEffectParamList;
    char textureAndOutputState[112];
};
struct ImageSpaceEffectOption : ImageSpaceEffect {
    EffectArray<bool> pEffectOn;
};
struct ShaderBase { virtual void Bind(); char shaderState[0x110]; };
struct RainShader : ShaderBase, ImageSpaceEffect {
    char constantGroupState[0x1f0 - 0x118 - 176];
    int vertexConstants;
    char pixelGroupState[0x14];
    int pixelConstants;
};
struct ImageSpaceManager {
    int ScissorRect[4];
    EffectArray<ImageSpaceEffect*> pEffectList;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator*, unsigned, unsigned);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
struct SplashArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetSize(unsigned count) {
        if (!count) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool resized;
            if (!capacity)
                resized = BSTArrayHeapAllocator_Allocate(this, count, 8);
            else
                resized = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, 8);
            if (!resized)
                return;
        }
        size = count;
    }
};
struct SplashArrayList : BSTArrayHeapAllocator, BSTArrayBase {};
void BSTArray_SetSize_ImageSpaceEffectRainSplash_2(SplashArrayList*, unsigned);
extern unsigned uRainSplashBufferSize_uValue_str, uMaxRainSplashPerFrame_uValue_str;

class ImageSpaceEffectRainSplash : public ImageSpaceEffectOption {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);
    SplashArrayList SplashSizes;
    __m128 RainDir;
    unsigned NextSlot;
};
void ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(ImageSpaceEffect*, unsigned, ImageSpaceEffect*, ImageSpaceShaderParam*, unsigned);

// src: PC_PDB_2019 0x14287c900
void ImageSpaceEffectRainSplash::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*) {
    SetEffectCount(3);
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[200]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(0, param);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 0, shader, param, 0);
    }
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[201]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(1, param);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 1, shader, param, 0);
    }
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[202]);
        ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(2, param);
        ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 2, shader, param, 0);
    }
    NextSlot = 0;
    unsigned slots = uRainSplashBufferSize_uValue_str;
    unsigned count = uMaxRainSplashPerFrame_uValue_str;
    BSTArray_SetSize_ImageSpaceEffectRainSplash_2(&SplashSizes, slots);
    for (unsigned i = 0; i < slots; ++i)
        static_cast<SplashArray*>(SplashSizes.data)[i].SetSize(count);
}
}   // namespace ns_ImageSpaceEffectRainSplash_Setup

// @f4 0x14287cc70
namespace ns_ImageSpaceEffectRainSplash_Render {
class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectRainSplash {
public:
    virtual void Render(BSTriShape* geometry, ImageSpaceEffectParam* parameters);
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectRainSplash::Render(BSTriShape* geometry, ImageSpaceEffectParam* parameters)
{
}
}   // namespace ns_ImageSpaceEffectRainSplash_Render

// @f4 0x14287cc80
namespace ns_lambda_5141b553_ctor {
// A 32-bit handle value.
struct Handle32
{
    uint32_t value;

    Handle32& lambda_5141b553_ctor(const Handle32& other);
};

// Copy assignment.
Handle32& Handle32::lambda_5141b553_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_lambda_5141b553_ctor

// @f4 0x14287cc90
namespace ns_lambda_5141b553_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5141b553_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_5141b553_operator_call

// @f4 0x14287cd20
namespace ns_lambda_3938c51d_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_3938c51d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_3938c51d_operator_call

// @f4 0x14287cd40
namespace ns_lambda_3938c51d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_3938c51d_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_3938c51d_helper_func_cdecl

// @f4 0x14287cd70
namespace ns_BSTArray_ctor_ImageSpaceEffectRainSplash {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_ImageSpaceEffectRainSplash(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_ImageSpaceEffectRainSplash

// @f4 0x14287cd90
namespace ns_BSTArray_ctor_ImageSpaceEffectRainSplash_2 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_ImageSpaceEffectRainSplash_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_ImageSpaceEffectRainSplash_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_ImageSpaceEffectRainSplash_2

// @f4 0x14287cdb0
namespace ns_BSTArray_dtor_ImageSpaceEffectRainSplash {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ImageSpaceEffectRainSplash();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor_ImageSpaceEffectRainSplash()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ImageSpaceEffectRainSplash

// @f4 0x14287cdf0
namespace ns_BSTArray_dtor_ImageSpaceEffectRainSplash_2 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block, empties the count, then destroys the base and the allocator.
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// BSTArray of BSTArrays.
struct NestedArray : BSTArrayHeapAllocator, BSTArrayBase
{
    HeapArray* items() const { return static_cast<HeapArray*>(data); }

    void BSTArray_dtor_ImageSpaceEffectRainSplash_2();
};

// Destroys every inner array, then frees the outer block and destroys the outer array.
void NestedArray::BSTArray_dtor_ImageSpaceEffectRainSplash_2()
{
    HeapArray* inner = items();
    if (inner)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            inner[i].Destroy();
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ImageSpaceEffectRainSplash_2

// @f4 0x14287ce90
namespace ns_BSTArray_scalar_deleting_dtor_ImageSpaceEffectRainSplash {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_ImageSpaceEffectRainSplash(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_ImageSpaceEffectRainSplash

// @f4 0x14287cf10
namespace ns_ImageSpaceEffectRainSplash_scalar_deleting_dtor {
struct ImageSpaceEffectRainSplash_scalar_deleting_dtor_Object;

void ImageSpaceEffectRainSplash_dtor(ImageSpaceEffectRainSplash_scalar_deleting_dtor_Object* object);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor: runs the destructor body and releases the object on request.
ImageSpaceEffectRainSplash_scalar_deleting_dtor_Object* ImageSpaceEffectRainSplash_scalar_deleting_dtor(ImageSpaceEffectRainSplash_scalar_deleting_dtor_Object* object, uint32_t flags)
{
    ImageSpaceEffectRainSplash_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ImageSpaceEffectRainSplash_scalar_deleting_dtor

// @f4 0x14287cf70
namespace ns_BSTArray_Clear_ImageSpaceEffectRainSplash {
struct ImageSpaceEffectRainSplash_SplashSize;  // ImageSpaceEffectRainSplash::SplashSize

// BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>
struct ImageSpaceEffectRainSplash_SplashSizeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ImageSpaceEffectRainSplash_SplashSizeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ImageSpaceEffectRainSplash

// @f4 0x14287cfa0
namespace ns_BSTArray_Clear_ImageSpaceEffectRainSplash_2 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct InnerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct InnerArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_Clear_ImageSpaceEffectRainSplash(bool freeMemory);
};

// Destroys every inner array, optionally frees the block, and empties the array.
void InnerArrayArray::BSTArray_Clear_ImageSpaceEffectRainSplash(bool freeMemory)
{
    InnerArray* items = static_cast<InnerArray*>(data);
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].Destroy();
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ImageSpaceEffectRainSplash_2
