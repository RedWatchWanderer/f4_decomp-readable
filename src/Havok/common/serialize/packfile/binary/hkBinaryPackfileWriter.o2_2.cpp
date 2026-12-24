// Functions of Havok/common/serialize/packfile/binary/hkBinaryPackfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417dfdc0
namespace ns_hkBinaryPackfileWriter_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBinaryPackfileWriter_vftable[];
extern unsigned char hkClassMemberClass_2[];
extern unsigned char hkClassEnumItemClass_2[];
extern unsigned char hkClassEnumClass_2[];
extern unsigned char hkClassClass_2[];
extern void* hkPackfileWriter_SECTION_TAG_TYPES;
extern void* hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES;
void hkPackfileWriter_ctor(void*);
void hkPackfileWriter_addSection(void*, void*);
void hkPackfileWriter_setSectionForClass(void*, void*, void*);

void* hkBinaryPackfileWriter_ctor(Object* apArg1)
{
    hkPackfileWriter_ctor(apArg1);
    apArg1->m0 = hkBinaryPackfileWriter_vftable;
    hkPackfileWriter_addSection(apArg1, hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassClass_2, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassMemberClass_2, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassEnumClass_2, hkPackfileWriter_SECTION_TAG_TYPES);
    hkPackfileWriter_setSectionForClass(apArg1, hkClassEnumItemClass_2, hkPackfileWriter_SECTION_TAG_TYPES);
    return apArg1;
}
}   // namespace ns_hkBinaryPackfileWriter_ctor

// @f4 0x1417dfe50
namespace ns_hkBinaryPackfileWriter_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBinaryPackfileWriter_vftable[];
void hkPackfileWriter_dtor(Object*);

void hkBinaryPackfileWriter_dtor(Object* apArg1)
{
    apArg1->m0 = hkBinaryPackfileWriter_vftable;
    hkPackfileWriter_dtor(apArg1);
}
}   // namespace ns_hkBinaryPackfileWriter_dtor
