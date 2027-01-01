#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_10[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int _Object_Arg1Converter, _Object_Arg2Converter, _Object_Arg3Converter, _Object_Arg4Converter; Conv _Object_Arg5Converter; void* _Object_TheEvent; void* _Object_rVM; int _Object_uiArgCount; };
struct FuncImpl
{
	void** vptr;
	Callable _Callee;
	Allocator _Myal;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_10), _Callee(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->_Callee, Allocator());
	return _Where;
}
