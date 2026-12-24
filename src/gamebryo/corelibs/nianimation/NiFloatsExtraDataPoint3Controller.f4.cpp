// Functions of gamebryo/corelibs/nianimation/NiFloatsExtraDataPoint3Controller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x141c3a9e0
namespace ns_NiFloatsExtraDataPoint3Controller_CreateClone {
extern __declspec(thread) int etMemContextS_2;
struct Context { int previous;Context(int value):previous(etMemContextS_2){etMemContextS_2=value;}~Context(){etMemContextS_2=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;

extern void* NiFloatsExtraDataPoint3Controller_vftable[];
struct Base_NiExtraDataController_ctor_void {void** vtable;char rest[0x58];Base_NiExtraDataController_ctor_void();};
struct Member_BSFixedString_ctor_void {void* data;void BSFixedString_ctor_void();};
struct Object_NiFloatsExtraDataPoint3Controller_CreateClone:Base_NiExtraDataController_ctor_void {int index;Member_BSFixedString_ctor_void member;Object_NiFloatsExtraDataPoint3Controller_CreateClone(){vtable=NiFloatsExtraDataPoint3Controller_vftable;index=-1;member.BSFixedString_ctor_void();}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiExtraDataController_CopyMembers(Object_NiFloatsExtraDataPoint3Controller_CreateClone*,void*);Object_NiFloatsExtraDataPoint3Controller_CreateClone* NiFloatsExtraDataPoint3Controller_CreateClone(void*);};
Object_NiFloatsExtraDataPoint3Controller_CreateClone* Object_NiFloatsExtraDataPoint3Controller_CreateClone::NiFloatsExtraDataPoint3Controller_CreateClone(void* args){Context context(0x74);Object_NiFloatsExtraDataPoint3Controller_CreateClone* result=new Object_NiFloatsExtraDataPoint3Controller_CreateClone;NiExtraDataController_CopyMembers(result,args);result->index=index;return result;}
}   // namespace ns_NiFloatsExtraDataPoint3Controller_CreateClone
