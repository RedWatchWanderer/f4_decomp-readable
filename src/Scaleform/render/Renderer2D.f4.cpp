// Functions of Scaleform/render/Renderer2D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142141f90
namespace ns_Scaleform_Render_Renderer2D_ctor {
// src: PC_PDB_2019 0x142141f90 Scaleform::Render::Renderer2D::Renderer2D(HAL*) (symbols file); stand-in class keeps the FUN_ name

extern const void* const Scaleform_RefCountImplCore_vftable[];   // Scaleform::RefCountImplCore vftable
extern const void* const Scaleform_Render_Renderer2D_vftable[];   // Renderer2D vftable

// Scaleform::AllocInfo (release build: stat id only)
struct AllocInfo142141f90
{
    unsigned StatId;
    AllocInfo142141f90(unsigned statId) : StatId(statId) {}
};

// Scaleform::MemoryHeap; AllocAutoHeap is vftable slot 14
class MemoryHeap142141f90
{
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Free(void* ptr) = 0;
    virtual void Slot0D() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo142141f90* info) = 0;
};

extern MemoryHeap142141f90* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render {

class HAL;

class Renderer2DImpl
{
public:
    Renderer2DImpl(HAL* hal);
    // auto-heap new: allocates from the heap that owns addr (StatRender_Mem)
    void* operator new(size_t sz, const void* addr)
    {
        AllocInfo142141f90 info(0x41);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, sz, &info);
    }
    void operator delete(void* p, const void*) { Scaleform_Memory_pGlobalHeap->Free(p); }
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
private:
    uint8_t Data[0xe68];
};

}}

// Scaleform::RefCountImplCore with its vftable pointer spelled out
struct RefCountImplCore142141f90
{
    const void* vt;
    volatile int RefCount;
    RefCountImplCore142141f90() : vt(Scaleform_RefCountImplCore_vftable), RefCount(1) {}
    ~RefCountImplCore142141f90();
};

// Scaleform::Render::Renderer2D
class Scaleform_Render_Renderer2D_ctor : public RefCountImplCore142141f90
{
public:
    Scaleform_Render_Renderer2D_ctor(Scaleform::Render::HAL* hal);
private:
    Scaleform::Render::Renderer2DImpl* pImpl;
};

Scaleform_Render_Renderer2D_ctor::Scaleform_Render_Renderer2D_ctor(Scaleform::Render::HAL* hal)
{
    vt = Scaleform_Render_Renderer2D_vftable;
    pImpl = new (this) Scaleform::Render::Renderer2DImpl(hal);
}
}   // namespace ns_Scaleform_Render_Renderer2D_ctor
