// Functions of gamebryo/corelibs/nimain/NiFloatsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141bd15d0  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:87
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};
extern void* NiFloatsExtraData_vftable[];
struct Base_NiExtraData_ctor {void** vtable;char fields[0x10];Base_NiExtraData_ctor();};
struct NiFloatsExtraData:Base_NiExtraData_ctor {unsigned m_uiSize;void* m_pfValue;NiFloatsExtraData(){m_pfValue=0;vtable=NiFloatsExtraData_vftable;m_uiSize=0;}static void* operator new(size_t n){return MemoryManager::Instance().Allocate(n,0,false);}void NiFloatsExtraData_CopyMembers(NiFloatsExtraData*,void*);NiFloatsExtraData* NiFloatsExtraData_CreateClone(void*);};
NiFloatsExtraData* NiFloatsExtraData::NiFloatsExtraData_CreateClone(void* kCloning){Context context(0x3c);NiFloatsExtraData* pkObject=new NiFloatsExtraData;NiFloatsExtraData_CopyMembers(pkObject,kCloning);return pkObject;}
