// Functions of Scaleform/gfx/GFx_Event in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1421acf90
namespace ns_Scaleform_GFx_KeyboardState_KeyQueue_ctor {
// src: PC_PDB_2019 0x1421acf90
namespace Scaleform { namespace GFx {

class KeyboardState
{
public:
    class KeyQueue
    {
    public:
        struct KeyRecord
        {
            unsigned int  KeyCode;
            unsigned int  CharCode;
            unsigned int  Modifiers;
            unsigned char Flags;
            bool          Down;
            unsigned short Sequence;
        };

        enum { QueueSize = 100 };

        KeyRecord    Buffer[QueueSize];
        unsigned int PutIdx;
        unsigned int GetIdx;
        unsigned int Count;

        KeyQueue();
    };
};

KeyboardState::KeyQueue::KeyQueue()
{
    KeyRecord *p = Buffer;
    for (int i = QueueSize - 1; i >= 0; i--)
        (p++)->Down = false;

    PutIdx = GetIdx = 0;
    Count = 0;

    memset(Buffer, 0, sizeof(Buffer));
}

}}
}   // namespace ns_Scaleform_GFx_KeyboardState_KeyQueue_ctor

// @f4 0x1421acff0
namespace ns_Scaleform_GFx_KeyboardState_ctor {
extern void* Scaleform_GFx_KeyboardState_vftable;

namespace Scaleform {

class RefCountImplCore {
public:
	RefCountImplCore() : RefCount(1) {}
	virtual ~RefCountImplCore();
	volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
	RefCountImpl() { *reinterpret_cast<void**>(this) = &Scaleform_GFx_KeyboardState_vftable; }
};

template <class C, int Stat>
class __declspec(novtable) RefCountBase : public RefCountImpl {
public:
	RefCountBase() {}
};

namespace GFx {

class KeyModifiers {
public:
	unsigned char States;
	KeyModifiers() : States(0) {}
};

class __declspec(novtable) KeyboardState : public RefCountBase<KeyboardState, 2> {
public:
	class IListener;
	struct KeyRecord {
		unsigned int wcharCode;
		unsigned int code;
		unsigned int event;
		unsigned char ascii;
		KeyModifiers specialKeysState;
		unsigned char keyboardIndex;
	};
	class KeyQueue {
	public:
		enum { KeyQueueSize = 100 };
		KeyRecord Buffer[KeyQueueSize];
		unsigned PutIdx;
		unsigned GetIdx;
		unsigned Count;
		KeyQueue() { ResetState(); }
		void ResetState() { PutIdx = 0; GetIdx = 0; Count = 0; memset(Buffer, 0, sizeof(Buffer)); }
	};

	KeyboardState();
	void ResetState() { memset(Keymap, 0, sizeof(Keymap)); memset(Toggled, 0, sizeof(Toggled)); }

	IListener* pListener;
	KeyQueue KeyQueue;
	unsigned char KeyboardIndex;
	unsigned char Keymap[29];
	bool Toggled[3];
};

// src: PC_PDB_2019 0x1421acff0
KeyboardState::KeyboardState()
{
	pListener = 0;
	KeyboardIndex = 0;
	ResetState();
}

}
}
}   // namespace ns_Scaleform_GFx_KeyboardState_ctor

// @f4 0x142b19a70
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_Event {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_Event()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_GFx_Event
