// Functions of lib/expat-2.1.0/xmlparse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14235e0f0
namespace ns_externalParEntInitProcessor {
struct Object;

extern void entityValueInitProcessor_2(Object* object, void* arg2, void* arg3, void* arg4);
extern void externalParEntProcessor_2(Object* object, void* arg2, void* arg3, void* arg4);

struct Sub {
    uint8_t unk000[0x103];
    uint8_t flag103;
};

struct Object {
    uint8_t unk000[0x210];
    uint32_t mode210;
    uint8_t unk214[0x4];
    void* handler218;
    uint8_t unk220[0x88];
    Sub* sub2a8;
};

int initializeEncoding_2(Object* object);

void externalParEntInitProcessor_2(Object* object, void* arg2, void* arg3, void* arg4)
{
    if (initializeEncoding_2(object) != 0)
        return;

    object->sub2a8->flag103 = 1;

    if (object->mode210 != 0)
    {
        object->handler218 = (void*)entityValueInitProcessor_2;
        entityValueInitProcessor_2(object, arg2, arg3, arg4);
    }
    else
    {
        object->handler218 = (void*)externalParEntProcessor_2;
        externalParEntProcessor_2(object, arg2, arg3, arg4);
    }
}
}   // namespace ns_externalParEntInitProcessor

// @f4 0x14235e750
namespace ns_XML_ParserCreate_MM {
void parserCreate_2(void*, void*, void*, int);

void XML_ParserCreate_MM_2(void* apArg1, void* apArg2, void* apArg3)
{
    parserCreate_2(apArg1, apArg2, apArg3, 0);
}
}   // namespace ns_XML_ParserCreate_MM

// @f4 0x14235e760
namespace ns_XML_ParserCreate {
void XML_ParserCreate_MM_2(void*, int, int);

void XML_ParserCreate_2(void* apArg1)
{
    XML_ParserCreate_MM_2(apArg1, 0, 0);
}
}   // namespace ns_XML_ParserCreate

// @f4 0x14235e770
namespace ns_XML_ParserCreateNS {
// Reasoned: XML_ParserCreate_MM_2 with no first value and the byte passed by address.
struct XML_ParserCreateNS_2_Object
{
    void* XML_ParserCreate_MM_2(void* first, const uint8_t* value);
    void* XML_ParserCreateNS_2(uint8_t value);
};

void* XML_ParserCreateNS_2_Object::XML_ParserCreateNS_2(uint8_t value)
{
    uint8_t copy = value;
    return XML_ParserCreate_MM_2(NULL, &copy);
}
}   // namespace ns_XML_ParserCreateNS
