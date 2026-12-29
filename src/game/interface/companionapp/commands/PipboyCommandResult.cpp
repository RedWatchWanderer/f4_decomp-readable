// Functions of game/interface/companionapp/commands/PipboyCommandResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409f99a0
namespace ns_PipboyCommandResult_ctor {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
};

extern void* PipboyCommandResult_vftable[];

Object* PipboyCommandResult_ctor(Object* apThis, unsigned int auiArg1, unsigned char auiArg2, unsigned char auiArg3)
{
	apThis->u8 = (unsigned int)auiArg1;
	apThis->uc = (unsigned char)auiArg2;
	apThis->pVtable = PipboyCommandResult_vftable;
	apThis->ud = (unsigned char)auiArg3;
	return apThis;
}
}   // namespace ns_PipboyCommandResult_ctor

// @f4 0x1409f99c0
namespace ns_PipboyCommandResult_Serialize {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
};

struct Localm38
{
	char pad00[0x30];
};

extern char PipboyCommandResult_CommandIdKeySC[];
extern char PipboyCommandResult_CommandSuccessKeySC[];
unsigned __int64 BSFixedStringCS_QString(void*);
unsigned __int64 Json_Value_ctor_uint(void*, unsigned int);
unsigned __int64 Json_Value_operator_index_char_jsoncpp(unsigned __int64, unsigned __int64);
void Json_Value_operator_assign(unsigned __int64, unsigned __int64);
unsigned __int64 Json_Value_ctor_bool(void*, unsigned int);

void PipboyCommandResult_Serialize(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	unsigned __int64 string = BSFixedStringCS_QString(PipboyCommandResult_CommandIdKeySC);
	unsigned __int64 r1 = Json_Value_ctor_uint(&kLocalm38, apThis->u8);
	unsigned __int64 jsoncpp = Json_Value_operator_index_char_jsoncpp(auiArg1, string);
	Json_Value_operator_assign(jsoncpp, r1);
	unsigned __int64 string2 = BSFixedStringCS_QString(PipboyCommandResult_CommandSuccessKeySC);
	unsigned __int64 r5 = Json_Value_ctor_bool(&kLocalm38, apThis->uc);
	unsigned __int64 jsoncpp2 = Json_Value_operator_index_char_jsoncpp(auiArg1, string2);
	Json_Value_operator_assign(jsoncpp2, r5);
}
}   // namespace ns_PipboyCommandResult_Serialize

// @f4 0x142a764c0
namespace ns_init_PipboyCommandResult_CommandIdKeySC {
extern unsigned char PipboyCommandResult_CommandIdKeySC[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyCommandResult_CommandIdKeySC();

void init_PipboyCommandResult_CommandIdKeySC()
{
    BSFixedStringCS_ctor_char(PipboyCommandResult_CommandIdKeySC, "id");
    atexit_atonexit(atexit_PipboyCommandResult_CommandIdKeySC);
}
}   // namespace ns_init_PipboyCommandResult_CommandIdKeySC

// @f4 0x142a764f0
namespace ns_init_PipboyCommandResult_CommandSuccessKeySC {
class BSFixedString;

extern BSFixedString PipboyCommandResult_CommandSuccessKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCommandResult_CommandSuccessKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCommandResult_CommandSuccessKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCommandResult_CommandSuccessKeySC, "success");
    atexit_atonexit(atexit_PipboyCommandResult_CommandSuccessKeySC);
}
}   // namespace ns_init_PipboyCommandResult_CommandSuccessKeySC

// @f4 0x142bc74e0
namespace ns_atexit_PipboyCommandResult_CommandIdKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCommandResult_CommandIdKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCommandResult_CommandIdKeySC() { BSFixedStringCS_dtor(&PipboyCommandResult_CommandIdKeySC); }
}   // namespace ns_atexit_PipboyCommandResult_CommandIdKeySC

// @f4 0x142bc74f0
namespace ns_atexit_PipboyCommandResult_CommandSuccessKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCommandResult_CommandSuccessKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCommandResult_CommandSuccessKeySC() { BSFixedStringCS_dtor(&PipboyCommandResult_CommandSuccessKeySC); }
}   // namespace ns_atexit_PipboyCommandResult_CommandSuccessKeySC
