// Functions of gamebryo/corelibs/nimain/NiFloatsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stddef.h>

// @f4 0x141bd15d0
namespace ns_NiFloatsExtraData_CreateClone {
extern __declspec(thread) int etMemContextS_2;
struct Context { int previous;Context(int value):previous(etMemContextS_2){etMemContextS_2=value;}~Context(){etMemContextS_2=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* NiFloatsExtraData_vftable[];
struct Base_NiExtraData_ctor_void {void** vtable;char fields[0x10];Base_NiExtraData_ctor_void();};
struct Object:Base_NiExtraData_ctor_void {unsigned count;void* data;Object(){data=0;vtable=NiFloatsExtraData_vftable;count=0;}static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}void NiFloatsExtraData_CopyMembers(Object*,void*);Object* NiFloatsExtraData_CreateClone(void*);};
Object* Object::NiFloatsExtraData_CreateClone(void* args){Context context(0x3c);Object* result=new Object;NiFloatsExtraData_CopyMembers(result,args);return result;}
}   // namespace ns_NiFloatsExtraData_CreateClone
