// Functions of gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141c38bc0  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:142
// src: checked FO4 clone template; target RTTI identifies NiBSplinePoint3Interpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct NiCloningProcess;struct Ctor_NiBSplineInterpolator_ctor{virtual ~Ctor_NiBSplineInterpolator_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_NiBSplineInterpolator_ctor(void*,void*);void NiBSplineInterpolator_CopyMembers(Ctor_NiBSplineInterpolator_ctor*,NiCloningProcess*);};struct NiPoint3{float x,y,z;NiPoint3(float v):x(v),y(v),z(v){}NiPoint3& operator=(const NiPoint3& c){x=c.x;y=c.y;z=c.z;return *this;}};
struct NiBSplinePoint3Interpolator:Ctor_NiBSplineInterpolator_ctor{NiPoint3 m_kPoint3Value;unsigned m_kPoint3CPHandle;NiBSplinePoint3Interpolator():Ctor_NiBSplineInterpolator_ctor(0,0),m_kPoint3Value(0.f),m_kPoint3CPHandle(0xffff){}virtual ~NiBSplinePoint3Interpolator();NiBSplinePoint3Interpolator* CreateClone(NiCloningProcess&);};
NiBSplinePoint3Interpolator* NiBSplinePoint3Interpolator::CreateClone(NiCloningProcess& kCloning){Tag tag(0x74);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBSplinePoint3Interpolator),0,false);NiBSplinePoint3Interpolator* result=memory?new(memory)NiBSplinePoint3Interpolator:0;NiBSplineInterpolator_CopyMembers(result,&kCloning);result->m_kPoint3Value=m_kPoint3Value;result->m_kPoint3CPHandle=m_kPoint3CPHandle;return result;}
