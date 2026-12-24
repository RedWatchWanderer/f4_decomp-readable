// Functions of gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141c38bc0
namespace ns_NiBSplinePoint3Interpolator_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiBSplinePoint3Interpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiBSplineInterpolator_ctor{virtual ~Ctor_NiBSplineInterpolator_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_NiBSplineInterpolator_ctor(void*,void*);void NiBSplineInterpolator_CopyMembers(Ctor_NiBSplineInterpolator_ctor*,Clone*);};struct Color{float r,g,b;Color(float v):r(v),g(v),b(v){}Color& operator=(const Color& c){r=c.r;g=c.g;b=c.b;return *this;}};
struct NiBSplinePoint3Interpolator:Ctor_NiBSplineInterpolator_ctor{Color color;unsigned handle;NiBSplinePoint3Interpolator():Ctor_NiBSplineInterpolator_ctor(0,0),color(0.f),handle(0xffff){}virtual ~NiBSplinePoint3Interpolator();NiBSplinePoint3Interpolator* CreateClone(Clone&);};
NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator::CreateClone(Clone& clone){Tag tag(0x74);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBSplinePoint3Interpolator),0,false);NiBSplinePoint3Interpolator* result=memory?new(memory)NiBSplinePoint3Interpolator:0;NiBSplineInterpolator_CopyMembers(result,&clone);result->color=color;result->handle=handle;return result;}
}   // namespace ns_NiBSplinePoint3Interpolator_CreateClone
