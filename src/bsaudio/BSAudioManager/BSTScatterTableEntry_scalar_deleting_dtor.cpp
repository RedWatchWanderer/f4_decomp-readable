#include "f4_common.h"
#include "MemoryManager.h"

// Deleting destructor: clears the held pointer and frees the object to the game heap when asked to.  The class name is
// a stand-in (the real one is unknown); it is a template only so that instantiating its constructor emits the vtable
// and the deleting destructor here.

class __declspec(novtable) HeldPointerBase
{
public:
	virtual ~HeldPointerBase() { held = 0; }

	uint64_t unk08;  // 08
	void* held;      // 10
};

template <int SIZE>
class HeldPointerObject : public HeldPointerBase
{
public:
	HeldPointerObject() {}

	static void operator delete(void* a_memory)
	{
		MemoryManager::Instance().Deallocate(a_memory, false);
	}
};

template HeldPointerObject<0x18>::HeldPointerObject();
