// Functions of gamebryo/corelibs/niparticle/NiPSysPositionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c76ee0
namespace ns_NiPSysPositionModifier_ctor_char {
struct Object;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
};

extern void* NiPSysPositionModifier_vftable[];
void NiPSysModifier_ctor_BSFixedString_u_int(Object*, const BSFixedString&, unsigned int);

Object* NiPSysPositionModifier_ctor_char(Object* apThis, const char* apArg1)
{
	NiPSysModifier_ctor_BSFixedString_u_int(apThis, BSFixedString(apArg1), 0x1770);
	apThis->pVtable = NiPSysPositionModifier_vftable;
	return apThis;
}
}   // namespace ns_NiPSysPositionModifier_ctor_char
