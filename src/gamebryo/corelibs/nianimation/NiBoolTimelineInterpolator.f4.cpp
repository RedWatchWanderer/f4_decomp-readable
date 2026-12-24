// Functions of gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141c347e0
namespace ns_NiBoolTimelineInterpolator_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiBoolTimelineInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiBoolInterpolator_ctor_NiBoolData{virtual ~Ctor_NiBoolInterpolator_ctor_NiBoolData();void* f8;void* f10;void* f18;void* f20;void* f28;Ctor_NiBoolInterpolator_ctor_NiBoolData(bool);void NiBoolInterpolator_CopyMembers(Ctor_NiBoolInterpolator_ctor_NiBoolData*,Clone*);};struct NiBoolTimelineInterpolator:Ctor_NiBoolInterpolator_ctor_NiBoolData{unsigned field30;bool field34;NiBoolTimelineInterpolator():Ctor_NiBoolInterpolator_ctor_NiBoolData(false),field30(0),field34(false){}virtual ~NiBoolTimelineInterpolator();NiBoolTimelineInterpolator* CreateClone(Clone&);};NiBoolTimelineInterpolator* NiBoolTimelineInterpolator::CreateClone(Clone& clone){Tag tag(0x74);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiBoolTimelineInterpolator),0,false);NiBoolTimelineInterpolator* result=memory?new(memory)NiBoolTimelineInterpolator:0;NiBoolInterpolator_CopyMembers(result,&clone);return result;}
}   // namespace ns_NiBoolTimelineInterpolator_CreateClone
