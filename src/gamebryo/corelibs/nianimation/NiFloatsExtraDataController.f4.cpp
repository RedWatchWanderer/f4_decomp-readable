// Functions of gamebryo/corelibs/nianimation/NiFloatsExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x141c3a290  gamebryo/corelibs/nianimation/NiFloatsExtraDataController.cpp:137
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;

extern void* NiFloatsExtraDataController_vftable[];
struct Base_NiExtraDataController_ctor {void** vtable;char rest[0x58];Base_NiExtraDataController_ctor();};
struct Member_BSFixedString_ctor_char {void* pData;void BSFixedString_ctor_char(void*);};
struct NiFloatsExtraDataController:Base_NiExtraDataController_ctor {int m_iFloatsExtraDataIndex;Member_BSFixedString_ctor_char m_kCtlrID;NiFloatsExtraDataController(){vtable=NiFloatsExtraDataController_vftable;m_iFloatsExtraDataIndex=-1;m_kCtlrID.BSFixedString_ctor_char(0);}static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}void NiExtraDataController_CopyMembers(NiFloatsExtraDataController*,void*);NiFloatsExtraDataController* NiFloatsExtraDataController_CreateClone(void*);};
NiFloatsExtraDataController* NiFloatsExtraDataController::NiFloatsExtraDataController_CreateClone(void* kCloning){Context context(0x74);NiFloatsExtraDataController* pkObject=new NiFloatsExtraDataController;NiExtraDataController_CopyMembers(pkObject,kCloning);pkObject->m_iFloatsExtraDataIndex=m_iFloatsExtraDataIndex;return pkObject;}
