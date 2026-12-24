// Functions of gamebryo/corelibs/nimain/NiStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141ba9df0
namespace ns_NiStringExtraData_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiExtraData_ctor_void{virtual ~Ctor_NiExtraData_ctor_void();void* field8;void* field10;Ctor_NiExtraData_ctor_void();void NiExtraData_CopyMembers(Ctor_NiExtraData_ctor_void*,Clone*);};struct Ctor_BSFixedString_ctor_void{const char* value;Ctor_BSFixedString_ctor_void();void BSFixedString_operator_assign_BSFixedString(const Ctor_BSFixedString_ctor_void*);};struct NiStringExtraData:Ctor_NiExtraData_ctor_void{Ctor_BSFixedString_ctor_void value;NiStringExtraData(){}virtual ~NiStringExtraData();NiStringExtraData* CreateClone(Clone&);};
NiStringExtraData* NiStringExtraData::CreateClone(Clone& clone){Tag tag(0x3c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiStringExtraData),0,false);NiStringExtraData* result=memory?new(memory)NiStringExtraData:0;NiExtraData_CopyMembers(result,&clone);result->value.BSFixedString_operator_assign_BSFixedString(&value);return result;}
}   // namespace ns_NiStringExtraData_CreateClone
