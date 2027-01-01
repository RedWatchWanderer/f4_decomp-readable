#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_lambda_52f4adbe[];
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
	void* spsourceObject;
	void* arVM;
	void* aEventSource;
	void* sprootType;
	void* aArguments;
};
struct FuncImpl
{
	void** vptr;
	Lambda kLambda;
	void* pAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_lambda_52f4adbe), kLambda(a) {}
};

inline void Reset(char* apThis, Lambda aLambda)
{
	*reinterpret_cast<FuncImpl**>(apThis + 0x18) = new (MemoryManager::Instance().GetThreadScrapHeap()) FuncImpl(aLambda, Allocator());
}

void* BSCore_CreateThreadScrapFunction_lambda_52f4adbe(char* apThis, const Lambda* arFunctor)
{
	Reset(apThis, *arFunctor);
	return apThis;
}
