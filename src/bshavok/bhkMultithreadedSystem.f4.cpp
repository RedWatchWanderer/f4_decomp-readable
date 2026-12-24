// Functions of bshavok/bhkMultithreadedSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x141db8f30
namespace ns_bhkMultithreadedSystem_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int manualReset, int initiallySignaled, const char*);

class ThreadPool
{
public:
	ThreadPool* bhkMultithreadedSystem_ctor();

	uint64_t pad00;                              // 0x00
	SettingT<INISettingCollection> iNumThreads;  // 0x08
	uint32_t field20;                            // 0x20
	uint64_t field28;                            // 0x28
	uint64_t field30;                            // 0x30
	void* event;                                 // 0x38
	uint64_t field40;                            // 0x40
};

extern ThreadPool* BSTSingletonSDMBase_pinstanceS_90;

ThreadPool* ThreadPool::bhkMultithreadedSystem_ctor()
{
	BSTSingletonSDMBase_pinstanceS_90 = this;
	iNumThreads.SettingT<INISettingCollection>::SettingT("iNumThreads:HAVOK", 7);
	field20 = 0;
	field28 = 0;
	field30 = 0;
	event = CreateEventA(0, 0, 0, 0);
	field40 = 0;
	return this;
}
}   // namespace ns_bhkMultithreadedSystem_ctor
