// Functions of gamebryo/corelibs/nianimation/NiLightColorController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141c3c120
namespace ns_NiLightColorController_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiLightColorController. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiPoint3InterpController_ctor{virtual ~Ctor_NiPoint3InterpController_ctor();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;Ctor_NiPoint3InterpController_ctor();void NiPoint3InterpController_CopyMembers(Ctor_NiPoint3InterpController_ctor*,Clone*);};struct NiLightColorController:Ctor_NiPoint3InterpController_ctor{unsigned short value;NiLightColorController():value(0){}virtual ~NiLightColorController();NiLightColorController* CreateClone(Clone&);};
NiLightColorController* NiLightColorController::CreateClone(Clone& clone){Tag tag(0x74);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiLightColorController),0,false);NiLightColorController* result=memory?new(memory)NiLightColorController:0;NiPoint3InterpController_CopyMembers(result,&clone);result->value=value;return result;}
}   // namespace ns_NiLightColorController_CreateClone
