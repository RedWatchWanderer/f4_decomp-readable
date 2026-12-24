// Functions of bsresource/BSResourceCacheDrive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <new>

// @f4 0x141b887e0
namespace ns_BSResource_CacheDrive_RegisterTask {
// src: checked FO4 owned-reference replacement reference. Target worker wait/start flow, count50, constructor and virtual slots recovered independently.
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Owner;struct Request;struct Task{virtual void v0();virtual void Complete(unsigned,void*);};extern const char string_1920[];
struct Ctor_BSResource_CacheDrive_Impl_ctor{virtual void DeleteThis(unsigned);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;long count;unsigned field54;void* field58;HANDLE handle;Task* task;unsigned field70,token;void* field78;void* field80;void* field88;void* field90;Ctor_BSResource_CacheDrive_Impl_ctor(Owner*,Request*,unsigned);void BSThread_Initialize(unsigned,const char*);};
struct Owner{void* field0;void* field8;Ctor_BSResource_CacheDrive_Impl_ctor* worker;void* field18;void* field20;unsigned field28;unsigned char field2c;bool enabled;bool BSResource_CacheDrive_RegisterTask(Request*,unsigned);};
bool Owner::BSResource_CacheDrive_RegisterTask(Request* request,unsigned mode){if(worker)WaitForSingleObject(worker->handle,INFINITE);if(enabled){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(Ctor_BSResource_CacheDrive_Impl_ctor),0,false);Ctor_BSResource_CacheDrive_Impl_ctor* result=memory?new(memory)Ctor_BSResource_CacheDrive_Impl_ctor(this,request,mode):0;Ctor_BSResource_CacheDrive_Impl_ctor* old=worker;if(result!=old){if(result)_InterlockedIncrement(&result->count);worker=result;if(old&&_InterlockedExchangeAdd(&old->count,-1)-1==0)old->DeleteThis(1);}Ctor_BSResource_CacheDrive_Impl_ctor* p=worker;p->BSThread_Initialize(0x4000,string_1920);if(p->token!=0xffffffffu)p->task->Complete(p->token,&p->field78);}return enabled;}
}   // namespace ns_BSResource_CacheDrive_RegisterTask
