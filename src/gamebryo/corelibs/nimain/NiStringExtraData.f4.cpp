// Functions of gamebryo/corelibs/nimain/NiStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141ba9df0
namespace ns_NiStringExtraData_CreateClone {
// src: checked FO4 clone template; target RTTI identifies NiStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiExtraData_ctor{virtual ~Ctor_NiExtraData_ctor();void* field8;void* field10;Ctor_NiExtraData_ctor();void NiExtraData_CopyMembers(Ctor_NiExtraData_ctor*,Clone*);};struct Ctor_BSFixedString_ctor{const char* value;Ctor_BSFixedString_ctor();void BSFixedString_operator_assign(const Ctor_BSFixedString_ctor*);};struct NiStringExtraData:Ctor_NiExtraData_ctor{Ctor_BSFixedString_ctor value;NiStringExtraData(){}virtual ~NiStringExtraData();NiStringExtraData* CreateClone(Clone&);};
NiStringExtraData* NiStringExtraData::CreateClone(Clone& clone){Tag tag(0x3c);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiStringExtraData),0,false);NiStringExtraData* result=memory?new(memory)NiStringExtraData:0;NiExtraData_CopyMembers(result,&clone);result->value.BSFixedString_operator_assign(&value);return result;}
}   // namespace ns_NiStringExtraData_CreateClone
