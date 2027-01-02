#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_GameScript_SingleSimpleArgument[];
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
	char _Object_TheValue;
	void* _Object_rVM;
	Lambda(const Lambda& o) : _Object_TheValue(o._Object_TheValue), _Object_rVM(o._Object_rVM) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda _Callee;
	Allocator _Myal;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_GameScript_SingleSimpleArgument), _Callee(a) {}
};

void* std_Func_impl_Move_GameScript_SingleSimpleArgument(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->_Callee, Allocator());
	return _Where;
}
