// Functions of Scaleform/gfx/GFx_FontCompactor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x142423e50
namespace ns_Scaleform_HashSetBase_Get_u_short {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_u_short();

void* Scaleform_HashSetBase_Get_u_short(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_u_short();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_u_short

// @f4 0x142423e80
namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_FontCompactor_ContourKeyType {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x10];
};

struct Object
{
    Element* unknown000;
};

struct Source
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontCompactor_ContourKeyType_u_int64(Object* object, const Source* source, uint64_t mask);

Element* Scaleform_HashSetBase_Get_Scaleform_GFx_FontCompactor_ContourKeyType(Object* object, const Source* source)
{
    if (object->unknown000)
    {
        uint64_t mask = source->unknown008 & object->unknown000->unknown008;
        int64_t index = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontCompactor_ContourKeyType_u_int64(object, source, mask);
        if (index >= 0)
            return &object->unknown000[index + 1];
    }
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_FontCompactor_ContourKeyType

// @f4 0x142423ec0
namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_FontCompactor_GlyphKeyType {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x10];
};

struct Object
{
    Element* unknown000;
};

struct Source
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontCompactor_GlyphKeyType_u_int64(Object* object, const Source* source, uint64_t mask);

Element* Scaleform_HashSetBase_Get_Scaleform_GFx_FontCompactor_GlyphKeyType(Object* object, const Source* source)
{
    if (object->unknown000)
    {
        uint64_t mask = source->unknown008 & object->unknown000->unknown008;
        int64_t index = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_FontCompactor_GlyphKeyType_u_int64(object, source, mask);
        if (index >= 0)
            return &object->unknown000[index + 1];
    }
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_FontCompactor_GlyphKeyType
