// Functions of Scaleform/render/d3d1x/D3D1x_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x142145990
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL {
struct RefObject {
    virtual void unk00();
    virtual void unk08();
};

struct Source {
    RefObject* ref;
};

struct Holder {
    RefObject* ref;
};

Holder* Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL(Holder* holder, Source* source)
{
    RefObject* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL

// @f4 0x142145a60
namespace ns_Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_Render_RenderTarget {
struct RefCounted {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

void Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_Render_RenderTarget(RefCounted** first, RefCounted** second)
{
    if (*first)
        (*first)->unk08();

    RefCounted* oldFirst = *first;

    if (*second)
        (*second)->unk08();

    if (*first)
        (*first)->unk10();

    *first = *second;

    if (oldFirst)
        oldFirst->unk08();

    if (*second)
        (*second)->unk10();

    *second = oldFirst;

    if (oldFirst)
        oldFirst->unk10();
}
}   // namespace ns_Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_Render_RenderTarget

// @f4 0x142145bf0
namespace ns_Scaleform_Render_Matrix2x4_float_ctor_D3D1x_HAL {
void Scaleform_Render_Matrix2x4_float_SetToAppend_Render_Matrix2x4(void*);

void* Scaleform_Render_Matrix2x4_float_ctor_D3D1x_HAL(void* apArg1)
{
    Scaleform_Render_Matrix2x4_float_SetToAppend_Render_Matrix2x4(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_ctor_D3D1x_HAL

// @f4 0x142145c10
namespace ns_Scaleform_Render_Matrix2x4_float_ctor_D3D1x_HAL_2 {
void Scaleform_Render_Matrix2x4_float_SetToAppend_Render_Matrix2x4_2(void*);

void* Scaleform_Render_Matrix2x4_float_ctor_D3D1x_HAL_2(void* apArg1)
{
    Scaleform_Render_Matrix2x4_float_SetToAppend_Render_Matrix2x4_2(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_ctor_D3D1x_HAL_2

// @f4 0x142145c70
namespace ns_Scaleform_Render_Matrix3x4_float_ctor_D3D1x_HAL {
void Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Render_Matrix3x4_2(void*);

void* Scaleform_Render_Matrix3x4_float_ctor_D3D1x_HAL(void* apArg1)
{
    Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Render_Matrix3x4_2(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_ctor_D3D1x_HAL

// @f4 0x142145d00
namespace ns_Scaleform_Render_Matrix4x4_float_ctor_D3D1x_HAL {
void Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Render_Matrix4x4_2(void*);

void* Scaleform_Render_Matrix4x4_float_ctor_D3D1x_HAL(void* apArg1)
{
    Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Render_Matrix4x4_2(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_ctor_D3D1x_HAL

// @f4 0x142145d20
namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_ctor {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11DepthStencilView_ctor(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_ctor

// @f4 0x142145da0
namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_ctor {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11RenderTargetView_ctor(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_ctor

// @f4 0x142145e00
namespace ns_Scaleform_Ptr_Scaleform_Render_BlendPrimitive_ctor_Scaleform_Ptr_Scaleform_Render_BlendPrimitive {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_BlendPrimitive_ctor_Scaleform_Ptr_Scaleform_Render_BlendPrimitive(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_BlendPrimitive_ctor_Scaleform_Ptr_Scaleform_Render_BlendPrimitive

// @f4 0x142145e40
namespace ns_Scaleform_Ptr_Scaleform_Render_BlendPrimitive_ctor_Scaleform_Render_BlendPrimitive {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_BlendPrimitive_ctor_Scaleform_Render_BlendPrimitive(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_BlendPrimitive_ctor_Scaleform_Render_BlendPrimitive

// @f4 0x142145e90
namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_ctor

// @f4 0x142145ee0
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL_2 {
struct RefObject {
    virtual void unk00();
    virtual void unk08();
};

struct Source {
    RefObject* ref;
};

struct Holder {
    RefObject* ref;
};

Holder* Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL_2(Holder* holder, Source* source)
{
    RefObject* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL_2

// @f4 0x142145f20
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_Scaleform_Render_RenderTarget {
namespace Scaleform {
namespace Render {
class RenderTarget {
public:
    virtual ~RenderTarget();
    virtual void AddRef();
    virtual void Release();
};
}
template <class C>
class Ptr {
public:
    Ptr(C* pobj);
    C* pObject;
};
}

// src: PC_PDB_2019 0x142145f20
template <>
Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Render::RenderTarget* pobj) {
    if (pobj)
        pobj->AddRef();
    pObject = pobj;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_Scaleform_Render_RenderTarget

// @f4 0x142145f70
namespace ns_Scaleform_Ptr_Scaleform_Render_StereoImplBase_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_StereoImplBase_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_StereoImplBase_ctor

// @f4 0x14214d080
namespace ns_Scaleform_Render_Color_GetRGBAFloat_float {
extern void Scaleform_Render_Color_GetRGBAFloat_float_float_float_float(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Render_Color_GetRGBAFloat_float(uint64_t argument1,int64_t argument2)
{
  Scaleform_Render_Color_GetRGBAFloat_float_float_float_float((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument2 + 4), (uint64_t)(argument2 + 8), (uint64_t)(argument2 + 0xc));
  return;
}
}   // namespace ns_Scaleform_Render_Color_GetRGBAFloat_float

// @f4 0x14214d110
namespace ns_Scaleform_Render_HAL_GetRQCacheInterface {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};


void* Scaleform_Render_HAL_GetRQCacheInterface(Object* apArg1)
{
    return &apArg1->mb0;
}
}   // namespace ns_Scaleform_Render_HAL_GetRQCacheInterface

// @f4 0x14214d120
namespace ns_Scaleform_Render_HAL_GetRQProcessor {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};


void* Scaleform_Render_HAL_GetRQProcessor(Object* apArg1)
{
    return &apArg1->ma8;
}
}   // namespace ns_Scaleform_Render_HAL_GetRQProcessor

// @f4 0x14214d130
namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_GetRawRef {
struct ID3D11View
{
    void* pVTable;
};

struct ID3D11RenderTargetView : ID3D11View
{
};

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pObject;
    T*& GetRawRef();
};

template <class T>
T*& Ptr<T>::GetRawRef()
{
    return pObject;
}

template class Ptr<ID3D11RenderTargetView>;
}

// src: PC_PDB_2019 0x14214d130
}   // namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_GetRawRef

// @f4 0x14214d140
namespace ns_Scaleform_Ptr_ID3D11Query_GetRawRef {
struct ID3D11Query;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    T*& GetRawRef();
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214d140
ID3D11Query*& Scaleform::Ptr<ID3D11Query>::GetRawRef()
{
    return pObject;
}
}   // namespace ns_Scaleform_Ptr_ID3D11Query_GetRawRef

// @f4 0x14214d150
namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_GetRawRef {
struct ID3D11Resource;
struct ID3D11Texture2D;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;

    // src: PC_PDB_2019 0x14214d150
    T*& GetRawRef()
    {
        return pObject;
    }
};

} // namespace Scaleform

template class Scaleform::Ptr<ID3D11Texture2D>;
}   // namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_GetRawRef

// @f4 0x14214d160
namespace ns_Scaleform_Ptr_ID3D11Texture2D_GetRawRef {
// Minimal stand-ins for the Direct3D types; only the pointer's shape matters here.
struct ID3D11Resource {};
struct ID3D11Texture2D : ID3D11Resource {};

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;  // offset 0

    T*& GetRawRef()  // src: PC_PDB_2019 0x14214d160
    {
        return pObject;
    }
};

}  // namespace Scaleform

template class Scaleform::Ptr<ID3D11Texture2D>;
}   // namespace ns_Scaleform_Ptr_ID3D11Texture2D_GetRawRef

// @f4 0x14214d170
namespace ns_Scaleform_Render_RenderTarget_GetRect {
struct Obj
{
    char pad[48];
    char f;
};

void* Scaleform_Render_RenderTarget_GetRect(Obj* p)
{
    return &p->f;
}
}   // namespace ns_Scaleform_Render_RenderTarget_GetRect

// @f4 0x14214d180
namespace ns_Scaleform_Render_Color_GetRed {
struct Obj
{
    char pad[2];
    unsigned char f;
    unsigned char Scaleform_Render_Color_GetRed();
};

unsigned char Obj::Scaleform_Render_Color_GetRed()
{
    return f;
}
}   // namespace ns_Scaleform_Render_Color_GetRed

// @f4 0x14214d190
namespace ns_Scaleform_RefCountImplCore_GetRefCount {
// src: PC_PDB_2019 0x14214d190
namespace Scaleform {
class RefCountImplCore {
public:
    int GetRefCount() const;
};
}

int Scaleform::RefCountImplCore::GetRefCount() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x8);
}
}   // namespace ns_Scaleform_RefCountImplCore_GetRefCount

// @f4 0x14214d1a0
namespace ns_Scaleform_Render_HAL_GetRenderBufferManager {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};


void* Scaleform_Render_HAL_GetRenderBufferManager(Object* apArg1)
{
    return apArg1->ma0;
}
}   // namespace ns_Scaleform_Render_HAL_GetRenderBufferManager

// @f4 0x14214d1b0
namespace ns_Scaleform_Render_D3D1x_HAL_GetRenderSync {
struct Object;

struct Object
{
    uint8_t pad0[0x388c8];
    unsigned char m388c8; // +0x388c8
};


void* Scaleform_Render_D3D1x_HAL_GetRenderSync(Object* apArg1)
{
    return &apArg1->m388c8;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_GetRenderSync

// @f4 0x14214d1c0
namespace ns_Scaleform_Render_HAL_GetRenderSync {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_HAL_GetRenderSync();
};

int BGSActionData::Scaleform_Render_HAL_GetRenderSync() {
    return 0;
}
}   // namespace ns_Scaleform_Render_HAL_GetRenderSync

// @f4 0x14214d1d0
namespace ns_Scaleform_Render_StaticShaderManager_GetShaderVersion {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_StaticShaderManager_GetShaderVersion();
};

int BGSActionData::Scaleform_Render_StaticShaderManager_GetShaderVersion() {
    return 0;
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_GetShaderVersion

// @f4 0x14214d1e0
namespace ns_Scaleform_ArrayBase_GetSize_D3D1x_HAL {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_D3D1x_HAL();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_D3D1x_HAL()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_D3D1x_HAL

// @f4 0x14214d1f0
namespace ns_Scaleform_ArrayBase_GetSize_D3D1x_HAL_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_D3D1x_HAL_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_D3D1x_HAL_2()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_D3D1x_HAL_2

// @f4 0x14214d200
namespace ns_Scaleform_ArrayBase_GetSize_D3D1x_HAL_3 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_D3D1x_HAL_3();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_D3D1x_HAL_3()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_D3D1x_HAL_3

// @f4 0x14214d210
namespace ns_Scaleform_ArrayBase_GetSize_D3D1x_HAL_4 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_D3D1x_HAL_4();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_D3D1x_HAL_4()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_D3D1x_HAL_4

// @f4 0x14214d220
namespace ns_Scaleform_Render_StrideArray_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_StrideArray_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_StrideArray_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_Render_StrideArray_GetSize

// @f4 0x14214d230
namespace ns_Scaleform_Render_RenderTarget_GetSize {
int * Scaleform_Render_RenderTarget_GetSize(int64_t argument1,int *argument2)
{
  *argument2 = *(int *)(argument1 + 0x38) - *(int *)(argument1 + 0x30);
  argument2[1] = *(int *)(argument1 + 0x3c) - *(int *)(argument1 + 0x34);
  return argument2;
}
}   // namespace ns_Scaleform_Render_RenderTarget_GetSize

// @f4 0x14214d250
namespace ns_Scaleform_Render_PrimitiveFill_GetSolidColor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    int m0; // +0x0
};


Object2* Scaleform_Render_PrimitiveFill_GetSolidColor(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m14;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetSolidColor

// @f4 0x14214d260
namespace ns_Scaleform_Render_RenderTarget_GetStatus {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Scaleform_Render_RenderTarget_GetStatus()
{
    return 3;
}
}   // namespace ns_Scaleform_Render_RenderTarget_GetStatus

// @f4 0x14214d270
namespace ns_Scaleform_Render_DepthStencilBuffer_GetSurface {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DepthStencilBuffer_GetSurface();
};

int BGSActionData::Scaleform_Render_DepthStencilBuffer_GetSurface() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DepthStencilBuffer_GetSurface

// @f4 0x14214d280
namespace ns_Scaleform_Render_PrimitiveFill_GetTexture {
namespace Scaleform { namespace Render {

class Texture;
class VertexFormat;
class PrimitiveFillManager;

struct PrimitiveFillData
{
    unsigned int        Type;
    const VertexFormat* pFormat;
    Texture*            Textures[2];
    unsigned int        FillModes[2];
};

class PrimitiveFill
{
public:
    Texture* GetTexture(unsigned int index) const;

    void*                 RefCountBaseVtable;  // RefCountBaseNTS base: vtable + count
    int                   RefCount;
    const PrimitiveFillData Data;
    PrimitiveFillManager* pManager;
};

// src: PC_PDB_2019 0x14214d280
// Returns texture slot index of the fill.
Texture* PrimitiveFill::GetTexture(unsigned int index) const
{
    return Data.Textures[index];
}

} }
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetTexture

// @f4 0x14214d290
namespace ns_Scaleform_Render_RenderTarget_GetTexture {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_RenderTarget_GetTexture();
};

int BGSActionData::Scaleform_Render_RenderTarget_GetTexture() {
    return 0;
}
}   // namespace ns_Scaleform_Render_RenderTarget_GetTexture

// @f4 0x14214d2a0
namespace ns_Scaleform_Render_PrimitiveFill_GetTextureCount {
// src: PC_PDB_2019 0x14214d2a0
namespace Scaleform { namespace Render {

struct PrimitiveFillData
{
    int Type;
};

class PrimitiveFill
{
public:
    unsigned int unk00, unk04, unk08, unk0c;
    const PrimitiveFillData Data;
    unsigned char GetTextureCount() const;
};

}}

unsigned char Scaleform::Render::PrimitiveFill::GetTextureCount() const
{
    unsigned char count = 0;
    if (Data.Type >= 5)
        count = (Data.Type - 9 <= 1u) + 1;
    return count;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetTextureCount

// @f4 0x14214d2c0
namespace ns_Scaleform_Render_PrimitiveFillData_GetTextureCount {
// src: PC_PDB_2019 0x14214d2c0

namespace Scaleform
{
namespace Render
{
class PrimitiveFillData
{
public:
    unsigned char GetTextureCount() const;

private:
    // The primitive fill kinds are not described by the shared headers; 9 and 10
    // are the two-texture fills, 5 and up the single-texture ones.
    int m_type;
};
}
}

unsigned char Scaleform::Render::PrimitiveFillData::GetTextureCount() const
{
    if (m_type >= 5)
    {
        return (unsigned char)((m_type == 9 || m_type == 10) ? 2 : 1);
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_GetTextureCount

// @f4 0x14214d2e0
namespace ns_Scaleform_Render_D3D1x_HAL_GetTextureManager {
struct Object;

struct Object
{
    uint8_t pad0[0x389b8];
    void* m389b8; // +0x389b8
};


void* Scaleform_Render_D3D1x_HAL_GetTextureManager(Object* apArg1)
{
    return apArg1->m389b8;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_GetTextureManager

// @f4 0x14214d2f0
namespace ns_Scaleform_Render_D3D1x_HALInitParams_GetTextureManager {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* Scaleform_Render_D3D1x_HALInitParams_GetTextureManager();
};

void* Unk::Scaleform_Render_D3D1x_HALInitParams_GetTextureManager() {
    return unk18;
}
}   // namespace ns_Scaleform_Render_D3D1x_HALInitParams_GetTextureManager

// @f4 0x14214d300
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetTextureMatrix {
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];
extern const unsigned char Scaleform_Render_Matrix2x4_float_Identity[];

struct EntryHandle { char unk00[0xf]; unsigned char flags; unsigned char Get() const { return flags; } };
struct HMatrix { EntryHandle** pHandle; const char* Scaleform_Render_MatrixPoolImpl_HMatrix_GetTextureMatrix(unsigned int index) const; };

// src: PC_PDB_2019 0x14214d300
const char* HMatrix::Scaleform_Render_MatrixPoolImpl_HMatrix_GetTextureMatrix(unsigned int index) const
{
    int bit = (int)index + 1;
    if (!((*pHandle)->flags & (1 << bit)))
        return (const char*)Scaleform_Render_Matrix2x4_float_Identity;
    EntryHandle* h = *pHandle;
    return (const char*)h + 0x10 + (Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[(h->flags & 0xf) * 5 + bit] << 4);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetTextureMatrix

// @f4 0x14214d350
namespace ns_Scaleform_Render_PrimitiveFill_GetTextureMatrixCount {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render {

struct PrimitiveFillData
{
    uint32_t unknown000;
    uint8_t unknown004[0x24];
};

struct PrimitiveFill
{
    uint8_t unknown000[0x10];
    PrimitiveFillData Data;
    uint8_t unknown038[0x8];
};

}}

unsigned char Scaleform_Render_PrimitiveFill_GetTextureMatrixCount(const Scaleform::Render::PrimitiveFill* object)
{
    uint32_t kind = object->Data.unknown000;
    if (kind - 5 <= 5)
    {
        if (kind - 9 <= 1)
            return 2;
        return 1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetTextureMatrixCount

// @f4 0x14214d370
namespace ns_Scaleform_Render_PrimitiveFillData_GetTextureMatrixCount {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace Render
{
struct PrimitiveFillData
{
    uint32_t Type;
    uint8_t unknown004[0x1c];
};
}
}

unsigned char Scaleform_Render_PrimitiveFillData_GetTextureMatrixCount(const Scaleform::Render::PrimitiveFillData* object)
{
    uint32_t type = object->Type;
    if (type - 5 <= 5)
    {
        uint32_t value = type + 0xfffffff7;
        return (value <= 1 ? 1 : 0) + 1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_GetTextureMatrixCount

// @f4 0x14214d390
namespace ns_Scaleform_Render_MatrixPoolImpl_DataHeader_GetTextureMatrixPtr {
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

int64_t Scaleform_Render_MatrixPoolImpl_DataHeader_GetTextureMatrixPtr(int64_t argument1,int argument2)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable)
                           [(uint64_t)(*(uint8_t *)(argument1 + 0xf) & 0xf) * 5 + (int64_t)argument2] <<
              4) + 0x10 + argument1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_DataHeader_GetTextureMatrixPtr

// @f4 0x14214d3c0
namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandle_GetTextureMatrixPtr {
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

int64_t Scaleform_Render_MatrixPoolImpl_EntryHandle_GetTextureMatrixPtr(int64_t *argument1,int argument2)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable)
                           [(uint64_t)(*(uint8_t *)(*argument1 + 0xf) & 0xf) * 5 + (int64_t)argument2] <<
              4) + 0x10 + *argument1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandle_GetTextureMatrixPtr

// @f4 0x14214d3f0
namespace ns_Scaleform_Render_Texture_GetTextureStageCount {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned int unk38;
    unsigned char unk3c;
    unsigned char value;
};
unsigned char Scaleform_Render_Texture_GetTextureStageCount(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_Render_Texture_GetTextureStageCount

// @f4 0x14214d400
namespace ns_Scaleform_Render_PrimitiveFill_GetType {
namespace Scaleform {
namespace Render {

enum RenderBufferType {
    RenderBufferType_Invalid = 0,
    RenderBufferType_Normal = 1
};

class RenderBufferManager;
struct RenderTargetData;

class RenderBuffer {
public:
    unsigned long unk00;
    unsigned long unk04;
    unsigned long unk08;
    unsigned long unk0C;
    const RenderBufferType Type;
    unsigned long unk14;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    unsigned long BufferWidth;
    unsigned long BufferHeight;

    RenderBufferType Scaleform_Render_PrimitiveFill_GetType() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14214d400
Scaleform::Render::RenderBufferType Scaleform::Render::RenderBuffer::Scaleform_Render_PrimitiveFill_GetType() const
{
    return Type;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetType

// @f4 0x14214d410
namespace ns_Scaleform_Render_RenderBuffer_GetType {
// src: PC_PDB_2019 0x14214d410
namespace Scaleform {
namespace Render {

enum RenderBufferType
{
    RBT_Unknown = 0,
    RBT_Vertex,
    RBT_Index,
    RBT_Texture
};

class RenderBuffer
{
public:
    // Scaleform::NewOverrideBase<72> base, 16 bytes at offset 0
    int unk00;
    int unk04;
    int unk08;
    int unk0C;

    const RenderBufferType Type;            // 0x10
    void* pManager;                         // 0x18
    void* pRenderTargetData;                // 0x20
    unsigned long BufferSizeWidth;          // 0x28
    unsigned long BufferSizeHeight;         // 0x2C

    RenderBufferType GetType() const;
};

RenderBufferType RenderBuffer::GetType() const
{
    return Type;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_RenderBuffer_GetType

// @f4 0x14214d420
namespace ns_Scaleform_Render_ShaderInterfaceBase_GetUniformSize {
namespace Scaleform { namespace Render {
class Texture;
class VertexFormat;
namespace D3D1x {
class VertexShader;
class FragShader;
struct Uniform { enum { SU_Last = 24, SU_Count }; };
struct UniformVar {
    short Location, ShadowOffset;
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount, BatchSize;
};
struct BatchVar {
    signed char Array, Offset;
    unsigned char Size;
};
struct ShaderDesc {
    unsigned char shaderInfo[32];
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
};
struct VertexShaderDesc : ShaderDesc {};
struct FragShaderDesc : ShaderDesc {};
struct ShaderPair {
    const VertexShader* pVS;
    const VertexShaderDesc* pVDesc;
    const FragShader* pFS;
    const FragShaderDesc* pFDesc;
    const VertexFormat* pVFormat;
};
}
template<class Uniform, class ShaderPair> class ShaderInterfaceBase {
    float UniformData[1088];
    bool UniformSet[Uniform::SU_Count];
    Texture* Textures[4];
    bool PrimitiveOpen;
public:
    unsigned GetUniformSize(const ShaderPair& sd, unsigned i);
};

// src: PC_PDB_2019 0x14214d420
template<> unsigned ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::GetUniformSize(
    const D3D1x::ShaderPair& sd, unsigned i) {
    // Q14: Accumulate the selected size and return it after both stage checks.
    unsigned size = 0;
    const D3D1x::VertexShaderDesc* vertex = sd.pVDesc;
    if (vertex->BatchUniforms[i].Array <= D3D1x::Uniform::SU_Last) {
        size = vertex->Uniforms[vertex->BatchUniforms[i].Array].ElementSize * vertex->BatchUniforms[i].Size;
    } else if (vertex->Uniforms[i].Location >= 0) {
        size = vertex->Uniforms[i].Size;
    } else {
        const D3D1x::FragShaderDesc* frag = sd.pFDesc;
        if (frag->BatchUniforms[i].Array <= D3D1x::Uniform::SU_Last)
            size = frag->Uniforms[frag->BatchUniforms[i].Array].ElementSize * frag->BatchUniforms[i].Size;
        else if (frag->Uniforms[i].Location >= 0)
            size = frag->Uniforms[i].Size;
    }
    return size;
}
} }
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_GetUniformSize

// @f4 0x14214d4b0
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserData {
// addr: 0x14214d4b0
// src: reasoned

struct DataA
{
    uint8_t pad[0xf];
    uint8_t flags;
};

struct DataB
{
    uint8_t pad[0xf];
    volatile uint8_t flags;
};

struct Holder
{
    DataA* data;
};

extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

void* Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserData(Holder** holder)
{
    DataA* data = (*holder)->data;
    if ((data->flags & 8) == 0)
        return nullptr;
    DataB* other = (DataB*)data;
    uint32_t entry = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[(other->flags & 0xf) * 5];
    return (uint8_t*)data + ((int64_t)(int32_t)(entry << 4) + 0x10);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserData

// @f4 0x14214d4f0
namespace ns_Scaleform_Render_MatrixPoolImpl_DataHeader_GetUserDataPtr {
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

int64_t Scaleform_Render_MatrixPoolImpl_DataHeader_GetUserDataPtr(int64_t argument1)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3)[(uint64_t)(*(uint8_t *)(argument1 + 0xf) & 0xf) * 5] << 4) +
         0x10 + argument1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_DataHeader_GetUserDataPtr

// @f4 0x14214d520
namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandle_GetUserDataPtr {
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

int64_t Scaleform_Render_MatrixPoolImpl_EntryHandle_GetUserDataPtr(int64_t *argument1)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3)[(uint64_t)(*(uint8_t *)(*argument1 + 0xf) & 0xf) * 5] << 4)
         + 0x10 + *argument1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandle_GetUserDataPtr

// @f4 0x14214d550
namespace ns_Scaleform_Render_ComplexMesh_GetVertexMatrix {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};


void* Scaleform_Render_ComplexMesh_GetVertexMatrix(Object* apArg1)
{
    return &apArg1->md0;
}
}   // namespace ns_Scaleform_Render_ComplexMesh_GetVertexMatrix

// @f4 0x14214d560
namespace ns_Scaleform_Render_HAL_GetViewportScaling {
float Scaleform_Render_HAL_GetViewportScaling()
{
    return -1.0f;
}
}   // namespace ns_Scaleform_Render_HAL_GetViewportScaling

// @f4 0x14214d570
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_Has3D {
// Scaleform's pooled matrix handles: an HMatrix is a thin handle that reaches the
// pooled matrix block through an EntryHandle, and the block records its own format.

namespace Scaleform {
namespace Render {

class MatrixPoolImpl
{
public:
    // A pooled matrix block. The coefficients fill the block up to the format
    // byte; bit 4 of that byte marks a transform that carries a 3D row.
    struct Entry
    {
        uint8_t Payload[15];    // +0x00: matrix coefficients
        uint8_t Flags;          // +0x0F: block format bits
    };

    // Handle kept by an HMatrix while it owns a pooled block.
    struct EntryHandle
    {
        Entry* pEntry;          // +0x00
    };

    // Common base of the matrix handle variants; contributes no storage.
    class HMatrixConstants
    {
    };

    class HMatrix : public HMatrixConstants
    {
    public:
        EntryHandle* pHandle;   // +0x00

        bool Has3D() const;
    };
};

}
}

// src: PC_PDB_2019 0x14214d570
bool Scaleform::Render::MatrixPoolImpl::HMatrix::Has3D() const
{
    return (pHandle->pEntry->Flags >> 4) & 1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_Has3D

// @f4 0x14214d590
namespace ns_Scaleform_Render_Rect_int_Height {
// src: PC_PDB_2019 0x14214d590

namespace Scaleform
{
namespace Render
{

template<class T>
class RectData
{
public:
    T x1;   // 0x00
    T y1;   // 0x04
    T x2;   // 0x08
    T y2;   // 0x0c
};

template<class T>
class Rect : public RectData<T>
{
public:
    T Height() const;
};

template<>
int Rect<int>::Height() const
{
    return this->y2 - this->y1;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_Rect_int_Height

// @f4 0x14214d5a0
namespace ns_Scaleform_Render_D3D1x_HAL_InitHAL {
struct Interface;
struct Object1478a0;

struct Hal;
struct Device;
struct Context;
struct ShaderManager;
struct MeshCache;
struct RenderSync;
struct TextureManager;
struct Factory;

extern Context* Scaleform_Render_D3D1x_RenderEvent_pContext;
extern Object1478a0* Scaleform_Memory_pGlobalHeap;

struct HalVTable {
    uint8_t unk00[8];
    bool (*unk08)(Hal*);
    uint8_t unk10[0xc0];
    bool (*unkD0)(Hal*);
    uint8_t unkD8[0x230];
    void (*unk308)(Hal*);
};

struct DeviceVTable {
    uint8_t unk00[8];
    void (*unk08)(Device*);
    void (*unk10)(Device*);
    uint8_t unk18[0x128];
    void (*unk140)(Device*, Context**);
};

struct ContextVTable {
    uint8_t unk00[8];
    void (*unk08)(Context*);
    void (*unk10)(Context*);
};

struct FactoryVTable {
    uint8_t unk00[0x70];
    void* (*unk70)(Factory*, Hal*, uint32_t, uint32_t*);
};

struct Device {
    DeviceVTable* vtable;
};

struct Context {
    ContextVTable* vtable;
};

struct Factory {
    FactoryVTable* vtable;
};

struct ShaderManager {
    uint8_t unk00[0x38330];
};

struct MeshCache {
    uint8_t unk00[0x220];
};

struct RenderSync {
    uint8_t unk00[0xf0];
};

struct Hal {
    HalVTable* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint8_t unk14[0x64];
    void* unk78;
    uint8_t unk80[0x20];
    void* unkA0;
    uint8_t unkA8[0x2b0];
    ShaderManager shaderManager;
    Device* device;
    Context* context;
    uint8_t unk38698[0x10];
    MeshCache meshCache;
    RenderSync renderSync;
    TextureManager* textureManager;
};

struct Params {
    uint8_t unk00[0x10];
    void* unk10;
    TextureManager* textureManager;
    void* unk20;
    uint8_t unk28[8];
    Device* device;
    Context* context;
};

bool Scaleform_Render_D3D1x_RenderSync_SetDevice(RenderSync* sync, Device* device, Context* context);
bool Scaleform_Render_D3D1x_HAL_createBlendStates(Hal* hal);
bool Scaleform_Render_D3D1x_HAL_createDepthStencilStates(Hal* hal);
bool Scaleform_Render_D3D1x_HAL_createRasterStates(Hal* hal);
bool Scaleform_Render_D3D1x_HAL_createConstantBuffers(Hal* hal);
bool Scaleform_Render_D3D1x_ShaderManager_Initialize(ShaderManager* manager, Hal* hal);
bool Scaleform_Render_D3D1x_MeshCache_Initialize(MeshCache* cache, Device* device, Context* context, ShaderManager* manager);
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(Interface*);
TextureManager* Scaleform_Render_D3D1x_TextureManager_ctor(TextureManager* self, Device* device, Context* context, void* unk, void* queue, void* cache);
void Scaleform_Render_D3D1x_MeshCache_Reset(MeshCache* cache);
void Scaleform_Render_D3D1x_ShaderManager_Reset(ShaderManager* manager);
void* Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor(void* object, uint32_t count, uint64_t flags, uint32_t mode);
void Scaleform_Render_HAL_notifyHandlers(Hal* hal, uint32_t mode);

bool Scaleform_Render_D3D1x_HAL_InitHAL(Hal* hal, const Params* params)
{
    Device* device;
    Context* context;
    TextureManager* textureManager;
    void* cache;
    uint32_t allocFlags;

    if (!hal->vtable->unk08(hal))
        return false;

    device = params->device;
    if (!device)
        return false;
    hal->device = device;

    context = params->context;
    if (!context)
        device->vtable->unk140(device, &context);
    hal->context = context;
    Scaleform_Render_D3D1x_RenderEvent_pContext = context;

    context->vtable->unk08(context);
    hal->device->vtable->unk08(hal->device);
    hal->context->vtable->unk08(hal->context);

    if (!Scaleform_Render_D3D1x_RenderSync_SetDevice(&hal->renderSync, hal->device, hal->context)) {
        hal->vtable->unk308(hal);
        return false;
    }

    if (!Scaleform_Render_D3D1x_HAL_createBlendStates(hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_HAL_createDepthStencilStates(hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_HAL_createRasterStates(hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_HAL_createConstantBuffers(hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_ShaderManager_Initialize(&hal->shaderManager, hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_MeshCache_Initialize(&hal->meshCache, hal->device, hal->context, &hal->shaderManager))
        goto cleanup;

    textureManager = params->textureManager;
    if (textureManager) {
        Scaleform_RefCountImpl_AddRef(textureManager);
        if (hal->textureManager)
            Scaleform_RefCountImpl_Release((Interface*)hal->textureManager);
        hal->textureManager = textureManager;
    } else {
        allocFlags = 0x48;
        void* memory = (*reinterpret_cast<Factory**>(&Scaleform_Memory_pGlobalHeap))->vtable->unk70((*reinterpret_cast<Factory**>(&Scaleform_Memory_pGlobalHeap)), hal, 0x228, &allocFlags);
        textureManager = memory ? Scaleform_Render_D3D1x_TextureManager_ctor((TextureManager*)memory, hal->device, hal->context,
                                                params->unk10, hal->unk78, 0) : 0;
        if (hal->textureManager)
            Scaleform_RefCountImpl_Release((Interface*)hal->textureManager);
        hal->textureManager = textureManager;
        if (!textureManager) {
            Scaleform_Render_D3D1x_MeshCache_Reset(&hal->meshCache);
            Scaleform_Render_D3D1x_ShaderManager_Reset(&hal->shaderManager);
        }
    }

    cache = params->unk20;
    if (cache) {
        Scaleform_RefCountImpl_AddRef(cache);
        if (hal->unkA0)
            Scaleform_RefCountImpl_Release((Interface*)hal->unkA0);
        hal->unkA0 = params->unk20;
    } else {
        allocFlags = 0x48;
        void* memory = (*reinterpret_cast<Factory**>(&Scaleform_Memory_pGlobalHeap))->vtable->unk70((*reinterpret_cast<Factory**>(&Scaleform_Memory_pGlobalHeap)), hal, 0xb8, &allocFlags);
        cache = memory ? Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor(memory, 1, (uint64_t)-1, 0) : 0;
        if (hal->unkA0)
            Scaleform_RefCountImpl_Release((Interface*)hal->unkA0);
        hal->unkA0 = cache;
        if (!cache || !hal->vtable->unkD0(hal)) {
            hal->vtable->unk308(hal);
            return false;
        }
    }

    if (!hal->textureManager)
        goto cleanup;
    if (!hal->unkA0)
        goto cleanup;
    hal->flags |= 1;
    Scaleform_Render_HAL_notifyHandlers(hal, 0);
    return true;

cleanup:
    hal->device->vtable->unk10(hal->device);
    hal->context->vtable->unk10(hal->context);
    hal->device = 0;
    hal->context = 0;
    return false;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_InitHAL

// @f4 0x14214d8d0
namespace ns_Scaleform_Render_FenceWrapperList_Initialize {
// src: PC_PDB_2019 0x14214d8d0
// Pre-allocates ReservePoolSize FenceWrapper nodes and appends them to WrapperList.

namespace Scaleform
{
    namespace Render
    {
        struct FenceWrapper
        {
            uint64_t pad00;
            uint64_t pad08;
            FenceWrapper* pPrev;
            FenceWrapper* pNext;
        };

        struct FenceWrapperNodeList
        {
            FenceWrapper* pPrev;
            FenceWrapper* pNext;

            void PushBack(FenceWrapper* p)
            {
                p->pPrev = pPrev;
                p->pNext = reinterpret_cast<FenceWrapper*>(reinterpret_cast<uint8_t*>(this) - 0x10);
                pPrev->pNext = p;
                pPrev = p;
            }
        };

        class FenceWrapperList
        {
        public:
            virtual ~FenceWrapperList();
            virtual void Initialize();
            virtual void Shutdown();
            virtual FenceWrapper* allocWrapper();

            FenceWrapperNodeList WrapperList;
            unsigned int ReservePoolSize;
        };

        void FenceWrapperList::Initialize()
        {
            for (unsigned int i = 0; i < ReservePoolSize; ++i)
            {
                WrapperList.PushBack(allocWrapper());
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_FenceWrapperList_Initialize

// @f4 0x14214d960
namespace ns_Scaleform_Render_ProfileViews_IsBlendCachingEnabled {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_ProfileViews_IsBlendCachingEnabled()
{
    return true;
}
}   // namespace ns_Scaleform_Render_ProfileViews_IsBlendCachingEnabled

// @f4 0x14214d970
namespace ns_Scaleform_Render_ShaderInterfaceBase_IsBuiltinUniform {
extern uint8_t Scaleform_Render_D3D1x_Uniform_UniformFlags[];

uint32_t Scaleform_Render_ShaderInterfaceBase_IsBuiltinUniform(uint32_t index)
{
    return Scaleform_Render_D3D1x_Uniform_UniformFlags[index] & 1;
}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_IsBuiltinUniform

// @f4 0x14214d990
namespace ns_Scaleform_Render_ProfileModifier_IsCxformChanged {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_ProfileModifier_IsCxformChanged()
{
    return true;
}
}   // namespace ns_Scaleform_Render_ProfileModifier_IsCxformChanged

// @f4 0x14214d9a0
namespace ns_Scaleform_Render_ProfileViews_IsCxformChanged {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileViews_IsCxformChanged()
{
    return false;
}
}   // namespace ns_Scaleform_Render_ProfileViews_IsCxformChanged

// @f4 0x14214d9b0
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_D3D1x_HAL {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_D3D1x_HAL(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_D3D1x_HAL

// @f4 0x14214d9c0
namespace ns_Scaleform_List_IsEmpty_D3D1x_HAL {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty_D3D1x_HAL(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace ns_Scaleform_List_IsEmpty_D3D1x_HAL

// @f4 0x14214d9d0
namespace ns_Scaleform_List_IsEmpty_D3D1x_HAL_2 {
namespace Scaleform {
namespace Render {
class FenceWrapper;
}

template <class T, class S = T>
class ListNode {
public:
    ListNode* pPrev;   // +0x00
    ListNode* pNext;   // +0x08
};

// A circular list: the root node is embedded in the list object.
template <class T, class S = T>
class List {
public:
    bool IsEmpty() const;

private:
    ListNode<T, S> Root;   // +0x00
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214d9d0
template <class T, class S>
bool Scaleform::List<T, S>::IsEmpty() const
{
    return Root.pNext == (this ? (Scaleform::ListNode<T, S>*)this - 1 : 0);
}

template bool Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::IsEmpty() const;
}   // namespace ns_Scaleform_List_IsEmpty_D3D1x_HAL_2

// @f4 0x14214d9f0
namespace ns_Scaleform_Render_D3D1x_FenceWrapper_IsFencePending {
namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class FenceWrapper
        {
        public:
            virtual ~FenceWrapper();

            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
        };

        namespace D3D1x
        {
            class FenceWrapper : public Render::FenceWrapper
            {
            public:
                bool IsFencePending();

                Ptr<ID3D11DeviceContext> pDeviceContext;
                Ptr<ID3D11Query>         pQuery;
            };

            // The query's data is not ready (S_FALSE) while the GPU has not reached the fence.
            // src: PC_PDB_2019 0x14214d9f0
            bool FenceWrapper::IsFencePending()
            {
                return pDeviceContext->GetData(pQuery.GetPtr(), 0, 0, D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapper_IsFencePending

// @f4 0x14214da20
namespace ns_Scaleform_Render_ProfileViews_IsFilterCachingEnabled {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_ProfileViews_IsFilterCachingEnabled()
{
    return true;
}
}   // namespace ns_Scaleform_Render_ProfileViews_IsFilterCachingEnabled

// @f4 0x14214da30
namespace ns_Scaleform_Render_HAL_IsInitialized {
// src: PC_PDB_2019 0x14214da30

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    virtual bool IsInitialized() const;

private:
    __int64 unk08;          // 0x08
    unsigned int HALState;  // 0x10
};

bool HAL::IsInitialized() const
{
    return (HALState & 1) != 0;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_HAL_IsInitialized

// @f4 0x14214da40
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_BlendStackEntry_IsMovable {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_Render_HAL_BlendStackEntry_IsMovable()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_BlendStackEntry_IsMovable

// @f4 0x14214da50
namespace ns_Scaleform_ConstructorMov_IsMovable_D3D1x_HAL {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_D3D1x_HAL()
{
    return true;
}
}   // namespace ns_Scaleform_ConstructorMov_IsMovable_D3D1x_HAL

// @f4 0x14214da60
namespace ns_Scaleform_List_IsNull_Scaleform_Render_HALNotify {
// src: PC_PDB_2019 0x14214da60

struct MovieDefRootNode
{
    void* m_pValue; // 0x00
};

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool IsNull(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::IsNull(MovieDefRootNode const* pNode) const
{
    return pNode == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace ns_Scaleform_List_IsNull_Scaleform_Render_HALNotify

// @f4 0x14214da80
namespace ns_Scaleform_Render_D3D1x_RenderSync_IsPending {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

enum FenceType
{
};

class FenceFrame
{
public:
    uint8_t unknown000[0x20];
    void* unknown020;
    void* unknown028;
};

namespace D3D1x {

class FenceManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual uint32_t unknown0e8(void* argument, uint8_t second, uint8_t third, uint32_t fourth);
};

struct Fence
{
    uint8_t unknown000[0x20];
    FenceManager* unknown020;
    void* unknown028;
};

struct List
{
    List* unknown000;
    List* unknown008;
};

class RenderSync
{
public:
    uint8_t unknown000[0x10];
    List unknown010;
    uint8_t unknown020[0x88];
    uint64_t unknown0a8;
};

bool Scaleform_Render_D3D1x_RenderSync_IsPending(RenderSync* object, FenceType type, uint64_t index, const FenceFrame& frame)
{
    if (index == 0)
        return false;
    List* list = &object->unknown010;
    if (list->unknown008 == list)
        return false;
    if (index == object->unknown0a8)
        return true;
    Fence* fence = (Fence*)index;
    FenceManager* manager = fence->unknown020;
    void* argument = fence->unknown028;
    uint32_t flag = 1;
    return manager->unknown0e8(argument, 0, 0, flag) != 0;
}

}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_IsPending

// @f4 0x14214dae0
namespace ns_Scaleform_Render_HAL_IsPrepassRequired {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_HAL_IsPrepassRequired()
{
    return false;
}
}   // namespace ns_Scaleform_Render_HAL_IsPrepassRequired

// @f4 0x14214daf0
namespace ns_Scaleform_Render_D3D1x_HAL_IsRasterModeSupported {
// src: PC_PDB_2019 0x14214daf0

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    // Raster modes the renderer distinguishes; the D3D1x backend rejects the third one.
    enum RasterModeType
    {
        RasterMode_None     = 0,
        RasterMode_Line     = 1,
        RasterMode_LineAA   = 2,
        RasterMode_Triangle = 3
    };
};

namespace D3D1x
{

class HAL : public Scaleform::Render::HAL
{
public:
    virtual bool IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType mode) const;
};

bool HAL::IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType mode) const
{
    return mode != RasterMode_LineAA;
}

}   // namespace D3D1x
}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_HAL_IsRasterModeSupported

// @f4 0x14214db00
namespace ns_Scaleform_Render_HAL_IsRasterModeSupported {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_HAL_IsRasterModeSupported()
{
    return true;
}
}   // namespace ns_Scaleform_Render_HAL_IsRasterModeSupported

// @f4 0x14214db10
namespace ns_Scaleform_Render_D3D1x_RenderSync_KickOffFences {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_D3D1x_RenderSync_KickOffFences() {
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_KickOffFences

// @f4 0x14214db20
namespace ns_Scaleform_Render_D3D1x_HAL_MapVertexFormat {
struct Object;

struct Object
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
};

void Scaleform_Render_D3D1x_ShaderManager_MapVertexFormat(void*);

void Scaleform_Render_D3D1x_HAL_MapVertexFormat(Object* apArg1)
{
    Scaleform_Render_D3D1x_ShaderManager_MapVertexFormat(&apArg1->m358);
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_MapVertexFormat

// @f4 0x14214db30
namespace ns_Scaleform_Render_MeshCacheItem_MoveToCacheListFront {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.h, MeshCacheItem::MoveToCacheListFront
// src: PC_PDB_2019 0x14214db30

typedef size_t UPInt;

namespace Scaleform {
namespace Render {

enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCacheListSet;

class MeshCacheItem {
public:
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    MeshCacheListSet* pCacheList;
    MeshCacheListType ListType;
    unsigned int Type;
    uint64_t unk20, unk28, unk30, unk38;
    UPInt AllocSize;
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<MeshCacheItem*>(~UPInt(0));
        pNext = reinterpret_cast<MeshCacheItem*>(~UPInt(0));
    }
    void MoveToCacheListFront(MeshCacheListType list);
};

class MeshCacheListRoot {
public:
    MeshCacheItem* RootPrev;
    MeshCacheItem* RootNext;
    UPInt Size;
    void PushFront(MeshCacheItem* p)
    {
        p->pNext = RootNext;
        p->pPrev = (MeshCacheItem*)this;
        RootNext->pPrev = p;
        RootNext = p;
    }
};

class MeshCacheListSet {
public:
    void* pCache;
    MeshCacheListRoot Slots[MCL_ItemCount];
    void PushFront(MeshCacheListType type, MeshCacheItem* p)
    {
        p->ListType = type;
        Slots[type].PushFront(p);
        Slots[type].Size += p->AllocSize;
    }
    void RemoveNode(MeshCacheItem* p)
    {
        p->RemoveNode();
        Slots[p->ListType].Size -= p->AllocSize;
    }
};

void MeshCacheItem::MoveToCacheListFront(MeshCacheListType list)
{
    pCacheList->RemoveNode(this);
    pCacheList->PushFront(list, this);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshCacheItem_MoveToCacheListFront

// @f4 0x14214dbb0
namespace ns_Scaleform_ArrayConstPolicy_0_8_1_NeverShrinking {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ArrayConstPolicy_0_8_1_NeverShrinking()
{
    return true;
}
}   // namespace ns_Scaleform_ArrayConstPolicy_0_8_1_NeverShrinking

// @f4 0x14214dbc0
namespace ns_Scaleform_Render_Rect_int_Offset {
namespace Scaleform { namespace Render {
template <class T>
struct RectData {
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T> {
public:
    Rect& Offset(T x, T y);
};
}}

// src: PC_PDB_2019 0x14214dbc0
template <>
Scaleform::Render::Rect<int>& Scaleform::Render::Rect<int>::Offset(int x, int y) {
    this->x1 += x;
    this->x2 += x;
    this->y1 += y;
    this->y2 += y;
    return *this;
}
}   // namespace ns_Scaleform_Render_Rect_int_Offset

// @f4 0x14214dbe0
namespace ns_Scaleform_ArrayBase_PopBack_D3D1x_HAL {
void Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL(void* self, void* arg, uint64_t count);

struct Element32 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ArrayOwner {
    Element32* data;
    uint64_t size;
};

void Scaleform_ArrayBase_PopBack_D3D1x_HAL(ArrayOwner* owner, uint64_t newSize)
{
    uint64_t oldSize = owner->size;
    uint64_t removed = oldSize - newSize;

    Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL(owner, owner, removed);

    if (removed > oldSize) {
        Element32* element = &owner->data[oldSize];
        uint64_t count = removed - oldSize;
        if (count != 0) {
            do {
                if (element != 0) {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--count != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_D3D1x_HAL

// @f4 0x14214dc50
namespace ns_Scaleform_ArrayBase_PopBack_D3D1x_HAL_2 {
struct Container_14214f5a0;

struct Container_14214dc50 {
    void* data;
    uint64_t count;
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL_2(Container_14214f5a0*,Container_14214f5a0*,uint64_t);
void Scaleform_ConstructorMov_ConstructArray_D3D1x_HAL(void* element, uint64_t count);

void Scaleform_ArrayBase_PopBack_D3D1x_HAL_2(Container_14214dc50* container, uint64_t newCount)
{
    uint64_t oldCount = container->count;
    uint64_t removed = oldCount - newCount;

    Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL_2((Container_14214f5a0*)container, (Container_14214f5a0*)container, removed);

    if (removed > oldCount)
    {
        uint64_t extra = removed - oldCount;
        void* element = reinterpret_cast<char*>(container->data) + oldCount * 0x310;
        Scaleform_ConstructorMov_ConstructArray_D3D1x_HAL(element, extra);
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_D3D1x_HAL_2

// @f4 0x14214f0c0
namespace ns_Scaleform_Render_RenderBuffer_Release {
// src: PC_PDB_2019 0x14214f0c0

namespace Scaleform
{
namespace Render
{

class RenderBuffer
{
public:
    virtual ~RenderBuffer();
    virtual void Release();

    volatile long m_refCount;   // +0x08
};

void RenderBuffer::Release()
{
    if (_InterlockedDecrement(&m_refCount) == 0)
        delete this;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_RenderBuffer_Release

// @f4 0x14214f0e0
namespace ns_Scaleform_Render_D3D1x_RenderSync_ReleaseFence {
extern "C" void Scaleform_RefCountImpl_Release(void* pFence);

struct FenceWrapper
{
    uint8_t pad0[0x8];
    volatile int refCount;
    uint8_t padc[0x4];
    void* pNext;
    void* pPrev;
};

struct RenderSync
{
    uint8_t pad0[0xb8];
    void* pDeviceContext;
    uint8_t padc0[0x8];
    FenceWrapper* pNextEndFrameFence;

    void ReleaseFence(uint64_t handle);
};

void RenderSync::ReleaseFence(uint64_t handle)
{
    if (handle != 0)
    {
        Scaleform_RefCountImpl_Release((FenceWrapper*)handle);
        if (((FenceWrapper*)handle)->refCount == 1)
        {
            ((FenceWrapper*)handle)->pNext = pNextEndFrameFence;
            ((FenceWrapper*)handle)->pPrev = &pDeviceContext;
            pNextEndFrameFence->pPrev = (FenceWrapper*)handle;
            pNextEndFrameFence = (FenceWrapper*)handle;
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_ReleaseFence

// @f4 0x14214f140
namespace ns_Scaleform_Render_RenderSync_ReleaseFence {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_RenderSync_ReleaseFence() {
}
}   // namespace ns_Scaleform_Render_RenderSync_ReleaseFence

// @f4 0x14214f150
namespace ns_Scaleform_ListNode_Scaleform_Render_FenceWrapper_RemoveNode {
void Scaleform_ListNode_Scaleform_Render_FenceWrapper_RemoveNode(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 0x18) = argument1[1];
  *(int64_t *)(argument1[1] + 0x10) = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace ns_Scaleform_ListNode_Scaleform_Render_FenceWrapper_RemoveNode

// @f4 0x14214f180
namespace ns_Scaleform_ListNode_Scaleform_Render_MeshCacheItem_RemoveNode {
void Scaleform_ListNode_Scaleform_Render_MeshCacheItem_RemoveNode(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 8) = argument1[1];
  *(int64_t *)argument1[1] = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace ns_Scaleform_ListNode_Scaleform_Render_MeshCacheItem_RemoveNode

// @f4 0x14214f1b0
namespace ns_Scaleform_Render_MeshCacheListSet_RemoveNode {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct MeshCacheItem
{
    MeshCacheItem* previous;
    MeshCacheItem* next;
    uint8_t unknown010[0x08];
    int32_t slotIndex;
    uint8_t unknown01c[0x04];
    uint8_t unknown020[0x20];
    int64_t size;
};

struct MeshCacheListSet
{
    uint8_t unknown000[0x08];
    struct ListSlot
    {
        uint8_t unknown000[0x10];
        int64_t unknown010;
    } Slots[6];
};

}

}

void Scaleform_Render_MeshCacheListSet_RemoveNode(Scaleform::Render::MeshCacheListSet* object, Scaleform::Render::MeshCacheItem* item)
{
    item->previous->next = item->next;
    item->next->previous = item->previous;
    int32_t slot = item->slotIndex;
    item->previous = (Scaleform::Render::MeshCacheItem*)(intptr_t)-1;
    item->next = (Scaleform::Render::MeshCacheItem*)(intptr_t)-1;
    object->Slots[slot].unknown010 -= item->size;
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_RemoveNode

// @f4 0x14214f1f0
namespace ns_Scaleform_Render_Cxform_RequiresBlend {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

class Cxform
{
public:
    float M[2][4];
    bool RequiresBlend() const;
};

}

}

extern float real_3f800000;

bool Scaleform_Render_Cxform_RequiresBlend(const Scaleform::Render::Cxform* object)
{
    return real_3f800000 > object->M[0][3];
}
}   // namespace ns_Scaleform_Render_Cxform_RequiresBlend

// @f4 0x14214f200
namespace ns_Scaleform_Render_PrimitiveFill_RequiresBlend {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_Render_PrimitiveFillData_RequiresBlend(void*);

void Scaleform_Render_PrimitiveFill_RequiresBlend(Object* apArg1)
{
    Scaleform_Render_PrimitiveFillData_RequiresBlend(&apArg1->m10);
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_RequiresBlend

// @f4 0x14214f210
namespace ns_Scaleform_Render_PrimitiveFillData_RequiresBlend {
struct Image {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual int GetFormat();
};

struct PrimitiveFillData {
    int type;
    unsigned char unk04[3];
    unsigned char unk07;
    char unk08[8];
    Image* textures[2];

    bool RequiresBlend() const;
};

// src: PC_PDB_2019 0x14214f210
bool PrimitiveFillData::RequiresBlend() const {
    switch (type) {
    case 0:
    case 1:
        return false;
    case 2:
        return unk07 != 0xff;
    case 5:
    case 9:
    case 11:
        for (int i = 0; i < 2; ++i) {
            if (textures[i]) {
                switch (textures[i]->GetFormat()) {
                case 3:
                case 4:
                case 54:
                case 56:
                case 63:
                case 200:
                    break;
                default:
                    return true;
                }
            }
        }
        return false;
    default:
        return true;
    }
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_RequiresBlend

// @f4 0x14214f3d0
namespace ns_Scaleform_ArrayDataBase_Reserve_D3D1x_HAL {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
class BlendPrimitive;

class RenderTarget;

class HAL
{
public:
    struct BlendStackEntry
    {
        Scaleform::Ptr<Scaleform::Render::BlendPrimitive> pPrimitive;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pLayerAlpha;
        bool LayerAlphaCleared;
        bool NoLayerParent;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14214f3d0
template <>
void ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::HAL::BlendStackEntry*)Allocator::Realloc(Data, sizeof(Scaleform::Render::HAL::BlendStackEntry) * newCapacity);
        } else {
            Data = (Scaleform::Render::HAL::BlendStackEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::HAL::BlendStackEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_D3D1x_HAL

// @f4 0x14214f480
namespace ns_Scaleform_ArrayDataBase_Reserve_D3D1x_HAL_2 {
// src: PC_PDB_2019 0x14214f480 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Realloc are named by their position only)
    class MemoryHeap
    {
    public:
        virtual void slot0() = 0;
        virtual void slot1() = 0;
        virtual void slot2() = 0;
        virtual void slot3() = 0;
        virtual void slot4() = 0;
        virtual void slot5() = 0;
        virtual void slot6() = 0;
        virtual void slot7() = 0;
        virtual void slot8() = 0;
        virtual void slot9() = 0;
        virtual void slot10() = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the static allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(oldPtr, newSize); }
        static void Free(void* ptr) { Scaleform_Memory_pGlobalHeap->Free(ptr); }
    };

    // src: PDB 1.10.155 (struct template, allocation through the local heap)
    template <class T, int StatTag>
    struct AllocatorLH
    {
        static void* Alloc(const void* heapAddr, size_t size) { return Memory::AllocAutoHeap(heapAddr, size, AllocInfo(StatTag)); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Memory::Realloc(oldPtr, newSize); }
        static void Free(void* ptr) { Memory::Free(ptr); }
        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template, member Capacity)
    template <int MinCap, int Gran, bool NoShrink>
    struct ArrayConstPolicy
    {
        size_t GetMinCapacity() const { return MinCap; }
        size_t GetGranularity() const { return Gran; }
        bool NeverShrinking() const { return NoShrink; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    namespace Render
    {
        class HAL
        {
        public:
            // src: PDB 1.10.155 (struct, size 0x310; the members are not used here)
            struct RenderTargetEntry
            {
                unsigned char unknown000[0x310];
            };
        };
    }

    template <>
    void ArrayDataBase<Render::HAL::RenderTargetEntry, AllocatorLH<Render::HAL::RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, true> >::Reserve(const void* pheapAddr, size_t newCapacity)
    {
        typedef AllocatorLH<Render::HAL::RenderTargetEntry, 2> Allocator;

        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
                Data = (Render::HAL::RenderTargetEntry*)Allocator::Realloc(Data, sizeof(Render::HAL::RenderTargetEntry) * newCapacity);
            else
                Data = (Render::HAL::RenderTargetEntry*)Allocator::Alloc(pheapAddr, sizeof(Render::HAL::RenderTargetEntry) * newCapacity);
            Policy.SetCapacity(newCapacity);
        }
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_D3D1x_HAL_2

// @f4 0x14214f530
namespace ns_Scaleform_ArrayData_Resize_D3D1x_HAL {
void Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL(void* array, void* self, uint64_t newSize);

struct Element32 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ArrayOwner {
    Element32* data;
    uint64_t size;
};

void Scaleform_ArrayData_Resize_D3D1x_HAL(ArrayOwner* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL(array, array, newSize);

    if (newSize > oldSize) {
        Element32* element = &array->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        if (remaining != 0) {
            do {
                if (element != 0) {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_D3D1x_HAL

// @f4 0x14214f5a0
namespace ns_Scaleform_ArrayData_Resize_D3D1x_HAL_2 {
struct Container {
    uint8_t* data;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL_2(Container* container, Container* unused, uint64_t newCount);
void Scaleform_ConstructorMov_ConstructArray_D3D1x_HAL(void* element, uint64_t count);

void Scaleform_ArrayData_Resize_D3D1x_HAL_2(Container* container, uint64_t newCount)
{
    uint64_t oldCount = container->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL_2(container, container, newCount);
    if (newCount > oldCount)
        Scaleform_ConstructorMov_ConstructArray_D3D1x_HAL(container->data + oldCount * 0x310, newCount - oldCount);
}
}   // namespace ns_Scaleform_ArrayData_Resize_D3D1x_HAL_2

// @f4 0x14214f6e0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL_2 {
namespace Scaleform {
    typedef unsigned __int64 UPInt;

    namespace Render { namespace HAL { struct RenderTargetEntry { char data[0x310]; }; } }

    template <class T, int Stat>
    struct AllocatorLH {};

    template <int MinCap, int Gran, int NoShrink>
    struct ArrayConstPolicy {
        UPInt Capacity;
        UPInt GetCapacity() const { return Capacity; }
    };

    template <class T>
    struct ConstructorMov {
        static void DestructArray(T* p, UPInt count);
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase {
        T* Data;
        UPInt Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, UPInt newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    };

    // src: PC_PDB_2019 0x14214f6e0
    template <>
    void ArrayDataBase<Render::HAL::RenderTargetEntry, AllocatorLH<Render::HAL::RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, 1> >::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            ConstructorMov<Render::HAL::RenderTargetEntry>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL_2

// @f4 0x14214f790
namespace ns_Scaleform_Render_D3D1x_HAL_RestoreAfterReset {
struct Node
{
    virtual void unk00();
    virtual void unk08(int code);
    uint64_t unk08Data;
    Node* next;
};

struct Result
{
    uint8_t unk00[0x20];
    void* firstValue;
    void* secondValue;
};

struct Intermediate
{
    uint8_t unk00[0x20];
    Result* result;
};

struct Holder
{
    Intermediate* unk00;
};

struct Manager
{
    virtual void unk00() = 0; virtual void unk08() = 0; virtual void unk10() = 0; virtual void unk18() = 0;
    virtual void unk20() = 0; virtual void unk28() = 0; virtual void unk30() = 0; virtual void unk38() = 0;
    virtual void unk40() = 0; virtual void unk48() = 0; virtual void unk50() = 0; virtual void unk58() = 0;
    virtual void unk60() = 0; virtual void unk68() = 0; virtual void unk70() = 0; virtual void unk78() = 0;
    virtual void unk80() = 0; virtual void unk88() = 0; virtual void unk90() = 0; virtual void unk98() = 0;
    virtual void unka0() = 0; virtual void unka8() = 0; virtual void unkb0() = 0; virtual void unkb8() = 0;
    virtual void unkc0() = 0; virtual void unkc8() = 0; virtual void unkd0() = 0; virtual void unkd8() = 0;
    virtual void unke0() = 0; virtual void unke8() = 0; virtual void unkf0() = 0; virtual void unkf8() = 0;
    virtual void unk100() = 0; virtual void unk108() = 0; virtual void unk110() = 0; virtual void unk118() = 0;
    virtual void unk120() = 0; virtual void unk128() = 0; virtual void unk130() = 0; virtual void unk138() = 0;
    virtual void unk140() = 0; virtual void unk148() = 0; virtual void unk150() = 0; virtual void unk158() = 0;
    virtual void unk160() = 0; virtual void unk168() = 0; virtual void unk170() = 0; virtual void unk178() = 0;
    virtual void unk180() = 0; virtual void unk188() = 0; virtual void unk190() = 0; virtual void unk198() = 0;
    virtual void unk1a0() = 0; virtual void unk1a8() = 0; virtual void unk1b0() = 0; virtual void unk1b8() = 0;
    virtual void unk1c0() = 0; virtual void unk1c8() = 0; virtual void unk1d0() = 0; virtual void unk1d8() = 0;
    virtual void unk1e0() = 0; virtual void unk1e8() = 0; virtual void unk1f0() = 0; virtual void unk1f8() = 0;
    virtual void unk200() = 0; virtual void unk208() = 0; virtual void unk210() = 0; virtual void unk218() = 0;
    virtual void unk220() = 0; virtual void unk228() = 0; virtual void unk230() = 0; virtual void unk238() = 0;
    virtual void unk240() = 0; virtual void unk248() = 0; virtual void unk250() = 0; virtual void unk258() = 0;
    virtual void unk260() = 0; virtual void unk268() = 0; virtual void unk270() = 0; virtual void unk278() = 0;
    virtual void unk280() = 0; virtual void unk288() = 0; virtual void unk290() = 0; virtual void unk298() = 0;
    virtual void unk2a0() = 0; virtual void unk2a8() = 0; virtual void unk2b0() = 0; virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8(int code, void** first, void** second) = 0;
};

struct Object
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool unk20() = 0;
    uint64_t unk08Data;
    uint32_t flags;
    uint32_t unk14;
    uint64_t marker;
    Node* head;
    uint8_t unk28[0x250];
    Holder* holder;
    uint64_t count;
    uint8_t unk288[0x38408];
    Manager* manager;
};

static inline Node* End(uint64_t* marker)
{
    return marker ? reinterpret_cast<Node*>(marker - 1) : 0;
}

bool Scaleform_Render_D3D1x_HAL_RestoreAfterReset(Object* object)
{
    if (!object->unk20())
        return false;

    if (object->flags & 0x2000)
    {
        if (object->count > 0)
        {
            Manager* manager = object->manager;
            Holder* holder = object->holder;
            void* first;
            void* second;
            manager->unk2c8(1, &first, &second);

            Intermediate* intermediate = holder->unk00;
            if (intermediate && first)
            {
                Result* result = intermediate->result;
                result->firstValue = first;
                if (second)
                    result->secondValue = second;
            }
        }

        Node* node = object->head;
        while (node != End(&object->marker))
        {
            Node* next = node->next;
            node->unk08(3);
            node = next;
        }

        object->flags &= ~0x2000u;
    }

    return true;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_RestoreAfterReset

// @f4 0x14214f860
namespace ns_Scaleform_Render_ProfileModifier_SetBatch_D3D1x_HAL {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileModifier_SetBatch_D3D1x_HAL() {
}
}   // namespace ns_Scaleform_Render_ProfileModifier_SetBatch_D3D1x_HAL

// @f4 0x14214f870
namespace ns_Scaleform_Render_ProfileModifier_SetBatch_D3D1x_HAL_2 {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileModifier_SetBatch_D3D1x_HAL_2() {
}
}   // namespace ns_Scaleform_Render_ProfileModifier_SetBatch_D3D1x_HAL_2

// @f4 0x14214f880
namespace ns_Scaleform_Render_ProfileViews_SetBatch_Scaleform_Render_HAL_Scaleform_Render_ComplexMesh_u_int {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileViews_SetBatch_Scaleform_Render_HAL_Scaleform_Render_ComplexMesh_u_int() {
}
}   // namespace ns_Scaleform_Render_ProfileViews_SetBatch_Scaleform_Render_HAL_Scaleform_Render_ComplexMesh_u_int

// @f4 0x14214f890
namespace ns_Scaleform_Render_ProfileViews_SetBatch_Scaleform_Render_HAL_Scaleform_Render_Primitive_u_int {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileViews_SetBatch_Scaleform_Render_HAL_Scaleform_Render_Primitive_u_int() {
}
}   // namespace ns_Scaleform_Render_ProfileViews_SetBatch_Scaleform_Render_HAL_Scaleform_Render_Primitive_u_int

// @f4 0x14214f8a0
namespace ns_Scaleform_Render_StaticShaderManager_SetBlendFill {
extern unsigned char Scaleform_Render_StaticShaderManager_warned;
namespace Scaleform {
namespace Render {
enum BlendMode { BlendLayer=2, BlendLighten=5, BlendDarken, BlendDifference, BlendOverlay=13, BlendHardLight };
template<class T> class Matrix2x4 { public: T M[2][4]; };
class Texture;
struct VertexFormat;
struct ImageFillMode {
  unsigned char Fill;
  explicit ImageFillMode(unsigned char mode) : Fill(mode) {}
  ImageFillMode(const ImageFillMode &other) : Fill(other.Fill) {}
};
namespace D3D1x {
struct ShaderDesc { enum ShaderType { DefaultShader=0x20000 }; };
struct VertexShaderDesc;
struct Uniform;
struct ShaderPair {
  const void *pVS, *pVDesc, *pFS, *pFDesc;
  const VertexFormat *pVFormat;
};
class Texture;
}
template<class U, class S> class ShaderInterfaceBase {
public:
  float UniformData[1088];
  bool UniformSet[25];
  Texture *Textures[4];
  bool PrimitiveOpen;
  void BeginPrimitive() {
    if (!PrimitiveOpen) {
      PrimitiveOpen=true;
      memset(UniformSet,0,sizeof(UniformSet));
      memset(Textures,0,sizeof(Textures));
    }
  }
  void SetUniform(const S&, unsigned, const float *, unsigned, unsigned, unsigned);
};
namespace D3D1x {
class ShaderInterface : public ShaderInterfaceBase<Uniform,ShaderPair> {
public:
  void *pHal;
  ShaderPair CurShaders;
  bool SetStaticShader(ShaderDesc::ShaderType, const VertexFormat *);
  void SetTexture(ShaderPair, unsigned, Render::Texture *, ImageFillMode, unsigned);
  void Finish(unsigned);
};
}
template<class S, class V, class U, class I, class T> class StaticShaderManager {
public:
  void SetBlendFill(BlendMode mode, const Matrix2x4<float>& mvp, Texture **ptextures, const Matrix2x4<float>* texgen, const VertexFormat *pvf, I *psi);
};
template<class S, class V, class U, class I, class T>
// src: PC_PDB_2019 0x14214f8a0
void StaticShaderManager<S,V,U,I,T>::SetBlendFill(BlendMode mode, const Matrix2x4<float>& mvp, Texture **ptextures, const Matrix2x4<float>* texgen, const VertexFormat *pvf, I *psi) {
  int shader=S::DefaultShader;
  switch(mode) {
  case BlendLayer: shader=0x160001; break;
  case BlendLighten: shader=0x160000; break;
  case BlendDarken: shader=0x160010; break;
  case BlendDifference: shader=0x160002; break;
  case BlendOverlay: shader=0x160008; break;
  case BlendHardLight: shader=0x160004; break;
  default: if (!Scaleform_Render_StaticShaderManager_warned) Scaleform_Render_StaticShaderManager_warned=1; break;
  }
  psi->SetStaticShader(static_cast<typename S::ShaderType>(shader),pvf);
  psi->BeginPrimitive();
  const D3D1x::ShaderPair &shaders=psi->CurShaders;
  psi->SetUniform(shaders,12,mvp.M[0],8,0,0);
  psi->SetUniform(shaders,20,texgen[0].M[0],8,0,0);
  psi->SetTexture(shaders,17,ptextures[0],ImageFillMode(1),0);
  if (ptextures[1]) {
    psi->SetUniform(shaders,20,texgen[1].M[0],8,2,0);
    psi->SetTexture(shaders,7,ptextures[1],ImageFillMode(1),0);
  }
  if (ptextures[2]) {
    psi->SetUniform(shaders,20,texgen[2].M[0],8,2,0);
    psi->SetTexture(shaders,0,ptextures[2],ImageFillMode(1),0);
  }
  psi->Finish(1);
}
template class StaticShaderManager<D3D1x::ShaderDesc,D3D1x::VertexShaderDesc,D3D1x::Uniform,D3D1x::ShaderInterface,D3D1x::Texture>;
}
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetBlendFill

// @f4 0x14214fb90
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetColor {
// Scaleform::Render::ShaderInterfaceBase<D3D1x::Uniform,D3D1x::ShaderPair>::SetColor
// src: PC_PDB_2019 0x14214fb90
namespace Scaleform {
namespace Render {

class Color
{
public:
    unsigned char Blue, Green, Red, Alpha;
    Color(const Color& c) : Blue(c.Blue), Green(c.Green), Red(c.Red), Alpha(c.Alpha) {}
    unsigned char GetRed() const { return Red; }
    unsigned char GetGreen() const { return Green; }
    unsigned char GetBlue() const { return Blue; }
    unsigned char GetAlpha() const { return Alpha; }
    void GetRGBAFloat(float* r, float* g, float* b, float* a) const
    {
        const float scale = 1.0f / 255.0f;
        *r = GetRed() * scale;
        *g = GetGreen() * scale;
        *b = GetBlue() * scale;
        *a = GetAlpha() * scale;
    }
};

namespace D3D1x { struct Uniform; struct ShaderPair; }

struct ShaderInterface
{
    void Scaleform_Render_ShaderInterfaceBase_SetUniform(const D3D1x::ShaderPair& sd, unsigned int var, const float* v, unsigned int n, unsigned int index, unsigned int batch); // SetUniform
    void Scaleform_Render_ShaderInterfaceBase_SetColor(const D3D1x::ShaderPair& sd, unsigned int var, Color c, unsigned int index, unsigned int batch);
};

void ShaderInterface::Scaleform_Render_ShaderInterfaceBase_SetColor(const D3D1x::ShaderPair& sd, unsigned int var, Color c, unsigned int index, unsigned int batch)
{
    float rgba[4];
    c.GetRGBAFloat(&rgba[0], &rgba[1], &rgba[2], &rgba[3]);
    Scaleform_Render_ShaderInterfaceBase_SetUniform(sd, var, rgba, 4, index, batch);
}

}
}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetColor

// @f4 0x14214fc20
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetCxform {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_Render_ShaderInterfaceBase_SetUniform(void*, void*, int, void*, int, int, int);

void Scaleform_Render_ShaderInterfaceBase_SetCxform(void* apArg1, void* apArg2, Object* apArg3, int apArg4, int apArg5)
{
    Scaleform_Render_ShaderInterfaceBase_SetUniform(apArg1, apArg2, 5, apArg3, 4, apArg4, apArg5);
    Scaleform_Render_ShaderInterfaceBase_SetUniform(apArg1, apArg2, 4, &apArg3->m10, 4, apArg4, apArg5);
}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetCxform

// @f4 0x14214fcb0
namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_SetDevice {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void unk0();
    virtual void unk8(Object*, void*);
};

struct Object2
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    uint8_t pad8[0x18];
    union {
        struct {
            Object3* m20;
            Object5* m28;
        };
        void* slots[2];
    };
};

struct Object3
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
};

struct Object4
{
    virtual void unk0();
    virtual void unk8();
};

struct Object5
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
};


void Scaleform_Render_D3D1x_FenceWrapperList_SetDevice(Object2* apArg1, Object* apArg2, Object4* apArg3)
{
    if (apArg2 != 0)
    {
        apArg2->unk8(apArg2, apArg3);
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->unk10();
    }
    apArg1->m20 = (Object3*)apArg2;
    if (apArg3 != 0)
    {
        apArg3->unk8();
    }
    if (apArg1->m28 != 0)
    {
        apArg1->m28->unk10();
    }
    apArg1->slots[1] = apArg3;
    if (apArg1->m20 != 0 && apArg3 != 0)
    {
        apArg1->unk8();
        return;
    }
    apArg1->unk10();
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_SetDevice

// @f4 0x14214fd50
namespace ns_Scaleform_Render_D3D1x_RenderSync_SetDevice {
namespace Scaleform {
namespace Render {
class RenderSync {
protected:
    void ReleaseOutstandingFrames();

private:
    unsigned char FrameState[0xb0];
};

namespace D3D1x {
class FenceWrapperList {
public:
    void SetDevice(ID3D11Device* device, ID3D11DeviceContext* context);
};

template <class T> class DevicePtr {
public:
    DevicePtr& operator=(T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }

private:
    T* pObject;
};

class RenderSync : public Render::RenderSync {
public:
    bool SetDevice(ID3D11Device* device, ID3D11DeviceContext* context);

private:
    DevicePtr<ID3D11Device> pDevice;
    DevicePtr<ID3D11DeviceContext> pDeviceContext;
    FenceWrapperList Fences;
};

// src: PC_PDB_2019 0x14214fd50
bool RenderSync::SetDevice(ID3D11Device* device, ID3D11DeviceContext* context)
{
    if (device && context) {
        D3D11_QUERY_DESC desc = {};
        desc.Query = D3D11_QUERY_EVENT;
        ID3D11Query* query = nullptr;
        const HRESULT result = device->CreateQuery(&desc, &query);
        if (query) {
            query->Release();
            pDevice = device;
            pDeviceContext = context;
        }
        if (FAILED(result))
            return false;
    } else {
        pDevice = nullptr;
        pDeviceContext = nullptr;
        ReleaseOutstandingFrames();
    }
    Fences.SetDevice(device, context);
    return true;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_SetDevice

// @f4 0x14214fe70
namespace ns_Scaleform_Render_HAL_SetDisplayPass {
struct Obj
{
    char pad[20];
    int f;
    void Scaleform_Render_HAL_SetDisplayPass(int v);
};

void Obj::Scaleform_Render_HAL_SetDisplayPass(int v)
{
    f = v;
}
}   // namespace ns_Scaleform_Render_HAL_SetDisplayPass

// @f4 0x14214fe80
namespace ns_Scaleform_Render_ProfileViews_SetDrawMode {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileViews_SetDrawMode() {
}
}   // namespace ns_Scaleform_Render_ProfileViews_SetDrawMode

// @f4 0x14214fe90
namespace ns_Scaleform_Render_StaticShaderManager_SetDrawableCompare {
// ---------------------------------------------------------------------------
// Scaleform render types the target touches. These stand in for the Scaleform
// headers that are not part of the shared set.
// ---------------------------------------------------------------------------

namespace Scaleform
{
namespace Render
{

class Texture;
struct VertexFormat;

template <class T>
class Size
{
public:
    Size() { }
    Size(T width, T height) : Width(width), Height(height) { }
    Size(const Size& src) : Width(src.Width), Height(src.Height) { }

    T Width;
    T Height;
};

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

// The SIMD build gives the matrix rows 16-byte alignment.
template <>
class __declspec(align(16)) Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    enum NoInitType { NoInit };

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(NoInitType) { }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7);
    }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        M[0][0] = v0;
        M[0][1] = v1;
        M[0][2] = v2;
        M[0][3] = v3;
        M[1][0] = v4;
        M[1][1] = v5;
        M[1][2] = v6;
        M[1][3] = v7;
    }

    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }

    // Concatenate m and the current matrix: m happens first, then the original.
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4<T> t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    friend const Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
    {
        return Matrix2x4<T>(m1).Prepend(m2);
    }

    static Matrix2x4 Translation(T dx, T dy)
    {
        return Matrix2x4<T>(1.0, 0.0, 0.0, dx,
                            0.0, 1.0, 0.0, dy);
    }

    static Matrix2x4 Scaling(T sx, T sy)
    {
        return Matrix2x4<T>(sx,  0.0, 0.0, 0.0,
                            0.0, sy,  0.0, 0.0);
    }
};

typedef Matrix2x4<float> Matrix2F;

namespace D3D1x
{

struct ShaderDesc
{
    enum ShaderType
    {
        ST_DrawableCompare = 1179648,
    };
};

struct VertexShaderDesc
{
};

struct Uniform
{
};

class ShaderPair;
class Texture;
class ShaderInterface;

} // namespace D3D1x

// Common base of the platform shader interfaces: the uniform shadow block, the
// "uniform was set" flags, the bound textures and the open-primitive flag.
template <class UniformT, class ShaderPairT>
class ShaderInterfaceBase
{
protected:
    // Stand-in for the uniform shadow block that precedes the tracked state.
    char      pad_UniformData[0x1100];
    bool      UniformSet[25];
    Texture*  Textures[4];
    bool      PrimitiveOpen;

public:
    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
        memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }
};

template <class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
class StaticShaderManager
{
public:
    bool SetDrawableCompare(Texture** tex, const Matrix2F* texgen, const Size<int> texsize,
                            const VertexFormat* pvf, ShaderInterfaceT* psi, unsigned flags = 0);

    bool DrawableFinish(unsigned srcCount, Texture** tex, const Matrix2F* texgen, const Size<int> texsize,
                        const Matrix2F& mvpOriginal, ShaderInterfaceT* psi, unsigned flags = 0);
};

namespace D3D1x
{

class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
{
public:
    bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
};

} // namespace D3D1x

// src: PC_PDB_2019 0x14214fe90
// Selects the drawable-compare shader, opens the primitive, builds the matrix
// that maps the unit quad over the whole viewport and finishes the drawable.
template <class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
bool StaticShaderManager<ShaderDescT, VertexShaderDescT, UniformT, ShaderInterfaceT, TextureT>::SetDrawableCompare(
    Texture** tex, const Matrix2F* texgen, const Size<int> texsize, const VertexFormat* pvf,
    ShaderInterfaceT* psi, unsigned flags)
{
    if (!psi->SetStaticShader(ShaderDescT::ST_DrawableCompare, pvf))
        return false;
    psi->BeginPrimitive();

    // Make the mvp cover the entire viewport.
    Matrix2F mvp = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
    return DrawableFinish(2, tex, texgen, texsize, mvp, psi, flags);
}

template bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform,
                                   D3D1x::ShaderInterface, D3D1x::Texture>::SetDrawableCompare(
    Texture** tex, const Matrix2F* texgen, const Size<int> texsize, const VertexFormat* pvf,
    D3D1x::ShaderInterface* psi, unsigned flags);

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetDrawableCompare
