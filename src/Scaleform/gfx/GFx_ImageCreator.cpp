// Functions of Scaleform/gfx/GFx_ImageCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <math.h>

// @f4 0x1422fcdb4
namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_vector_deleting_dtor {
namespace Scaleform {
namespace GFx {

struct ImageFileHandlerRegistryPrimaryBase {
    virtual ~ImageFileHandlerRegistryPrimaryBase();
    char pad[0x10];
};

struct ImageFileHandlerRegistrySecondaryBase {
    virtual ~ImageFileHandlerRegistrySecondaryBase();
};

class ImageFileHandlerRegistry : public ImageFileHandlerRegistryPrimaryBase, public ImageFileHandlerRegistrySecondaryBase {
public:
    // src: RTTI 0x1422fcdb4
    virtual ~ImageFileHandlerRegistry();
};

} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::ImageFileHandlerRegistry>();
}   // namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_vector_deleting_dtor

// @f4 0x1422fcdc0
namespace ns_Scaleform_GFx_ImageCreator_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_ImageCreator_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m18, apArg2);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageCreator_scalar_deleting_dtor

// @f4 0x1422fce20
namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* Scaleform_GFx_ImageFileHandlerRegistry_scalar_deleting_dtor(int apArg2);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf3();
    virtual void vf2();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6() throw();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object2* __restrict Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char Scaleform_Render_ImageFileHandlerRegistry_vftable[];
void* Scaleform_RefCountImplCore_dtor(void*);

void* Object::Scaleform_GFx_ImageFileHandlerRegistry_scalar_deleting_dtor(int apArg2)
{
    this->m18 = Scaleform_Render_ImageFileHandlerRegistry_vftable;
    if ((&this->m20)[0] != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12((this->m20));
    }
    this->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(this);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_scalar_deleting_dtor

// @f4 0x1422fcea0
namespace ns_Scaleform_GFx_ImageCreator_CreateImage {
struct SourceData
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Param
{
    uint32_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct Target
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Param* param);
};

void Scaleform_GFx_ImageCreator_CreateImage(Holder* holder, SourceData* source, Target* target)
{
    Param param;
    param.unk08 = source->unk08;
    param.unk00 = source->unk10;
    param.unk18 = 0;
    param.unk10 = holder->unk18;
    param.unk20 = (source->unk14 == 3) ? 9 : 0;
    target->unk60(&param);
}
}   // namespace ns_Scaleform_GFx_ImageCreator_CreateImage

// @f4 0x1422fd360
namespace ns_Scaleform_GFx_ImageCreator_LoadProtocolImage {
// Name unknown; returns zero.
int Scaleform_GFx_ImageCreator_LoadProtocolImage()
{
    return 0;
}
}   // namespace ns_Scaleform_GFx_ImageCreator_LoadProtocolImage
