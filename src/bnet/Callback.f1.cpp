// Functions of bnet/Callback in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>

// @f4 0x1425fd700
namespace ns_bnet_Callback_DefaultData {
void bnet_SessionAuthResult_operator_assign(void* self, void* arg);
void bnet_SessionAuthResult_dtor(void* obj);

struct _bnet_SessionAuthResult_ctor_void {
    char data[0xa30];
    _bnet_SessionAuthResult_ctor_void();
    ~_bnet_SessionAuthResult_ctor_void() { bnet_SessionAuthResult_dtor(this); }
    operator void*() { return this; }
};

struct Target {
    char pad[0x18];
    void* field;
};

void bnet_Callback_DefaultData(Target* self) {
    bnet_SessionAuthResult_operator_assign(&self->field, _bnet_SessionAuthResult_ctor_void());
}
}   // namespace ns_bnet_Callback_DefaultData

// @f4 0x1426bce70
namespace ns_bnet_Callback_DefaultData_8 {
typedef void (*FreeFunc)(void*);
extern FreeFunc bnet_impl_detail_ToValue_ctor_helper;

struct Pool
{
	void Reset()
	{
		next = 0;
		full = 0;
		cur = begin;
	}
	void bnet_impl_detail_FixedString_Append_3(char* a_buffer, uint64_t a_flags);

	char* begin;     // 00
	char* cur;       // 08
	char* end;       // 10
	void* next;      // 18
	uint8_t full;    // 20
};

struct Buffer
{
	Buffer() : data(0), unk10(0), unk14(0)
	{
		unk18 = 0;
		text[0] = 0;
		unk08 = 0;
	}
	~Buffer() { if (data) bnet_impl_detail_ToValue_ctor_helper(data); }

	void* data;    // 00
	void* unk08;   // 08
	uint32_t unk10;   // 10
	uint32_t unk14;
	void* unk18;   // 18
	char text[0x30];  // 20
};

class Object
{
public:
	void bnet_Callback_DefaultData_8();

	uint8_t unk00[0x18];
	Pool pool;  // 18
};

void Object::bnet_Callback_DefaultData_8()
{
	Buffer temp;
	pool.Reset();
	pool.bnet_impl_detail_FixedString_Append_3(temp.text, 0);
}
}   // namespace ns_bnet_Callback_DefaultData_8
