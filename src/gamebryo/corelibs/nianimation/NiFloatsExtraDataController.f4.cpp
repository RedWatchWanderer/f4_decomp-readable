// Functions of gamebryo/corelibs/nianimation/NiFloatsExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x141c3a290
namespace ns_NiFloatsExtraDataController_CreateClone {
extern __declspec(thread) int etMemContextS_2;
struct Context { int previous;Context(int value):previous(etMemContextS_2){etMemContextS_2=value;}~Context(){etMemContextS_2=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;

extern void* NiFloatsExtraDataController_vftable[];
struct Base_NiExtraDataController_ctor_void {void** vtable;char rest[0x58];Base_NiExtraDataController_ctor_void();};
struct Member_BSFixedString_ctor_char {void* data;void BSFixedString_ctor_char(void*);};
struct Object_NiFloatsExtraDataController_CreateClone:Base_NiExtraDataController_ctor_void {int index;Member_BSFixedString_ctor_char member;Object_NiFloatsExtraDataController_CreateClone(){vtable=NiFloatsExtraDataController_vftable;index=-1;member.BSFixedString_ctor_char(0);}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiExtraDataController_CopyMembers(Object_NiFloatsExtraDataController_CreateClone*,void*);Object_NiFloatsExtraDataController_CreateClone* NiFloatsExtraDataController_CreateClone(void*);};
Object_NiFloatsExtraDataController_CreateClone* Object_NiFloatsExtraDataController_CreateClone::NiFloatsExtraDataController_CreateClone(void* args){Context context(0x74);Object_NiFloatsExtraDataController_CreateClone* result=new Object_NiFloatsExtraDataController_CreateClone;NiExtraDataController_CopyMembers(result,args);result->index=index;return result;}
}   // namespace ns_NiFloatsExtraDataController_CreateClone
