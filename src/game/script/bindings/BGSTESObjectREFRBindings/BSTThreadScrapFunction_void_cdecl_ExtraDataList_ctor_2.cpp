#include "f4_common.h"
#include "MemoryManager.h"

#include "f4_common.h"

class ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_lambda_2836ae45[];
struct Lambda { void* arg1; void* apSelf; };
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kLambda;
	void* pAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_lambda_2836ae45), kLambda(a) {}
};

inline void Reset(char* apThis, Lambda aLambda)
{
	*reinterpret_cast<FuncImpl**>(apThis + 0x18) = new (MemoryManager::Instance().GetThreadScrapHeap()) FuncImpl(aLambda, Allocator());
}

void* BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_ad0c2d3e(char* apThis, const Lambda* aFunc)
{
	Reset(apThis, *aFunc);
	return apThis;
}
