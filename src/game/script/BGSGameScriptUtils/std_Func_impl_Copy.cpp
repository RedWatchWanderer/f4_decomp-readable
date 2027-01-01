#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_6[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int _Object_Arg1Converter;
	int _Object_Arg2Converter;
	int _Object_Arg3Converter;
	int _Object_Arg4Converter;
	int _Object_Arg5Converter;
	void* _Object_TheEvent;
	void* _Object_rVM;
	int _Object_uiArgCount;
	Lambda(const Lambda& o) : _Object_Arg1Converter(o._Object_Arg1Converter), _Object_Arg2Converter(o._Object_Arg2Converter), _Object_Arg3Converter(o._Object_Arg3Converter), _Object_Arg4Converter(o._Object_Arg4Converter), _Object_Arg5Converter(o._Object_Arg5Converter), _Object_TheEvent(o._Object_TheEvent), _Object_rVM(o._Object_rVM), _Object_uiArgCount(o._Object_uiArgCount) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda _Callee;
	Allocator _Myal;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_6), _Callee(a) {}
};

void* std_Func_impl_Copy_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_10(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->_Callee, Allocator());
	return _Where;
}
