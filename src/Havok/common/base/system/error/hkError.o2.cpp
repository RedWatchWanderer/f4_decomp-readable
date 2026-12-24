// Functions of Havok/common/base/system/error/hkError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1416ddf70
namespace ns_hkError_messageReport {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type* hkSingleton_hkError_s_instance;

void hkError_messageReport(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type* v0 = hkSingleton_hkError_s_instance;
	v0->V4(0, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace ns_hkError_messageReport

// @f4 0x1416ddfb0
namespace ns_hkError_messageWarning {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type* hkSingleton_hkError_s_instance;

void hkError_messageWarning(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type* v0 = hkSingleton_hkError_s_instance;
	v0->V4(1, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace ns_hkError_messageWarning

// @f4 0x1416ddff0
namespace ns_hkError_messageAssert {
// Minimal stand-in for the global object's vtable. The dispatch method lives at
// vtable offset 0x20 (fifth slot).  src: hkError_messageAssert (virtual call layout)
struct Vtbl {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*dispatch)(void* self, int, int, int64_t, void*, int);
};

struct Obj {
    Vtbl* vtbl;
};

extern Obj* hkSingleton_hkError_s_instance;

void hkError_messageAssert(int a, int64_t b, void* c, int d) // src: hkError_messageAssert
{
    Obj* obj = hkSingleton_hkError_s_instance;
    obj->vtbl->dispatch(obj, 2, a, b, c, d);
}
}   // namespace ns_hkError_messageAssert
