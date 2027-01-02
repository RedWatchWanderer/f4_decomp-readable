#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_lambda_de5fa4cf[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* functionName;
	void* arspFunction;
	void* foundMultiple;
	void* arspObject;
};
struct FuncImpl
{
	void** vptr;
	Lambda kLambda;
	void* pAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_lambda_de5fa4cf), kLambda(a) {}
};

void* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_de5fa4cf(char* apThis, void* apA, void* _Ax, const Lambda* _Func)
{
	*reinterpret_cast<FuncImpl**>(apThis + 0x18) = new (MemoryManager::Instance().GetThreadScrapHeap()) FuncImpl(*_Func, Allocator());
	return apThis;
}
