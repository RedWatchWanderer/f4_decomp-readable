// Functions of gamebryo/corelibs/nimain/BSLODTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141bd87f0
namespace ns_BSLODTriShape_CreateClone {
// src: checked FO4 clone template; target RTTI identifies BSLODTriShape. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct __declspec(align(16)) Ctor_NiTriShape_ctor_void{virtual ~Ctor_NiTriShape_ctor_void();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;Ctor_NiTriShape_ctor_void();void NiTriShape_CopyMembers(Ctor_NiTriShape_ctor_void*,Clone*);};struct BSLODTriShape:Ctor_NiTriShape_ctor_void{unsigned field150,field154,field158;BSLODTriShape(){}virtual ~BSLODTriShape();BSLODTriShape* CreateClone(Clone&);};
BSLODTriShape* BSLODTriShape::CreateClone(Clone& clone){Tag tag(0x3b);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(BSLODTriShape),16,true);BSLODTriShape* result=memory?new(memory)BSLODTriShape:0;NiTriShape_CopyMembers(result,&clone);result->field150=field150;result->field154=field154;result->field158=field158;return result;}
}   // namespace ns_BSLODTriShape_CreateClone
