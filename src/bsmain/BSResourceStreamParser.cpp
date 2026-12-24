// Functions of bsmain/BSResourceStreamParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142977150
namespace ns_BSResourceStreamParser_dtor {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	void** pVtable30;
};
extern void* BSResourceStreamParser_vftable_BSResourceNiBinaryStream[];
extern void* BSResourceStreamParser_vftable_BSStreamParserData[];
void BSStreamParserData_dtor(void* apThis);
void BSResourceNiBinaryStream_dtor(Object* apThis);

void BSResourceStreamParser_dtor(Object* apThis)
{
	apThis->pVtable = BSResourceStreamParser_vftable_BSResourceNiBinaryStream;
	apThis->pVtable30 = BSResourceStreamParser_vftable_BSStreamParserData;
	BSStreamParserData_dtor(&apThis->pVtable30);
	BSResourceNiBinaryStream_dtor(apThis);
}
}   // namespace ns_BSResourceStreamParser_dtor

// @f4 0x142977190
namespace ns_BSResourceStreamParser_Begin {
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
    char pad[0x28];
    bool IsValid();
};

class BSStreamParserData {
public:
    virtual ~BSStreamParserData();
    virtual bool Begin() = 0;
};

class BSResourceStreamParser : public BSResourceNiBinaryStream, public BSStreamParserData {
public:
    virtual bool Begin();
};

// src: PC_PDB_2019 0x142977190
bool BSResourceStreamParser::Begin() {
    return BSResourceNiBinaryStream::IsValid();
}
}   // namespace ns_BSResourceStreamParser_Begin

// @f4 0x1429771a0
namespace ns_BSResourceStreamParser_End {
class BSResourceStreamParser;

void BSResourceStreamParser_End(BSResourceStreamParser*)
{
}
}   // namespace ns_BSResourceStreamParser_End

// @f4 0x1429771b0
namespace ns_BSResourceStreamParser_GetStream {
void *BSResourceStreamParser_GetStream(void *object) { return static_cast<char *>(object) - 0x30; }
}   // namespace ns_BSResourceStreamParser_GetStream
