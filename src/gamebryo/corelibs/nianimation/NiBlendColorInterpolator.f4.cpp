// Functions of gamebryo/corelibs/nianimation/NiBlendColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141c31990
namespace ns_NiBlendColorInterpolator_CreateClone {
extern __declspec(thread) int etMemContextS_2;
struct Context { int previous;Context(int value):previous(etMemContextS_2){etMemContextS_2=value;}~Context(){etMemContextS_2=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* NiBlendColorInterpolator_vftable[];struct Values {unsigned x,y,z,w;};extern Values NiInterpolator_INVALID_COLORA;
struct Base_NiBlendInterpolator_ctor_void {void** vtable;char rest[0x40];Base_NiBlendInterpolator_ctor_void();};
struct Object_NiBlendColorInterpolator_CreateClone:Base_NiBlendInterpolator_ctor_void { Values value;bool enabled;Object_NiBlendColorInterpolator_CreateClone(){vtable=NiBlendColorInterpolator_vftable;value=NiInterpolator_INVALID_COLORA;enabled=false;}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiBlendInterpolator_CopyMembers(Object_NiBlendColorInterpolator_CreateClone*,void*);Object_NiBlendColorInterpolator_CreateClone* NiBlendColorInterpolator_CreateClone(void*);};
Object_NiBlendColorInterpolator_CreateClone* Object_NiBlendColorInterpolator_CreateClone::NiBlendColorInterpolator_CreateClone(void* args){Context context(0x74);Object_NiBlendColorInterpolator_CreateClone* result=new Object_NiBlendColorInterpolator_CreateClone;NiBlendInterpolator_CopyMembers(result,args);result->value=value;result->enabled=enabled;return result;}
}   // namespace ns_NiBlendColorInterpolator_CreateClone

// @f4 0x141c31c50
namespace ns_NiBlendColorInterpolator_CreateObject {
extern __declspec(thread) int etMemContextS_2;
struct Context { int previous;Context(int value):previous(etMemContextS_2){etMemContextS_2=value;}~Context(){etMemContextS_2=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
extern void* NiBlendColorInterpolator_vftable[];struct Values {unsigned x,y,z,w;};extern Values NiInterpolator_INVALID_COLORA;
struct Base_NiBlendInterpolator_ctor_void {void** vtable;char rest[0x40];Base_NiBlendInterpolator_ctor_void();};
struct Object_NiBlendColorInterpolator_CreateClone:Base_NiBlendInterpolator_ctor_void { Values value;bool enabled;Object_NiBlendColorInterpolator_CreateClone(){vtable=NiBlendColorInterpolator_vftable;value=NiInterpolator_INVALID_COLORA;enabled=false;}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiBlendInterpolator_CopyMembers(Object_NiBlendColorInterpolator_CreateClone*,void*);Object_NiBlendColorInterpolator_CreateClone* NiBlendColorInterpolator_CreateClone(void*);};
Object_NiBlendColorInterpolator_CreateClone* NiBlendColorInterpolator_CreateObject(){Context context(0x74);return new Object_NiBlendColorInterpolator_CreateClone;}
}   // namespace ns_NiBlendColorInterpolator_CreateObject
