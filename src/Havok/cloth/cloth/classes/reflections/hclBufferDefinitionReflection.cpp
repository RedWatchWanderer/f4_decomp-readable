// Functions of Havok/cloth/cloth/classes/reflections/hclBufferDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7f90
namespace ns_finishLoadedObjecthclBufferDefinition {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclBufferDefinition_vftable[];

void finishLoadedObjecthclBufferDefinition(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclBufferDefinition_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclBufferDefinition

// @f4 0x141df7fc0
namespace ns_cleanupLoadedObjecthclBufferDefinition {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBufferDefinition(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBufferDefinition

// @f4 0x141df7fd0
namespace ns_getVtablehclBufferDefinition {
// The hclBufferDefinition vtable, used as the class's key.  src: RTTI
extern "C" char hclBufferDefinition_vftable[];

// Returns the pointer it is given.  src: reasoned name
extern "C" char* hkStringPtr_ctor_hkFinishLoadedObjectFlag(char* object, int value);

// The temporary the class registration builds: its vtable slot and the buffer
// the helper fills.  src: reasoned name
struct TempDefinition {
    void* vtable;       // +0x00
    char pad08[8];
    char storage[0x40]; // +0x10
};

// Produces the vtable pointer the class registration stores.  src: reasoned name
void* getVtablehclBufferDefinition()
{
    TempDefinition temp;
    temp.vtable = hclBufferDefinition_vftable;

    hkStringPtr_ctor_hkFinishLoadedObjectFlag(temp.storage, 0);

    return temp.vtable;
}
}   // namespace ns_getVtablehclBufferDefinition

// @f4 0x142b0ba60
namespace ns_init_hclBufferDefinitionClass {
extern const char string_1608[];          // "hclBufferDefinition"
extern const unsigned char hclBufferDefinitionClass_Members[]; // member descriptions
extern unsigned char hkReferencedObjectClass_2[];       // hkReferencedObjectClass
extern unsigned char hclBufferDefinitionClass_2[];       // hclBufferDefinitionClass

extern "C" void* hkClass_ctor(const void* cls, const char* name, const void* parent,
                               int size, const void* a5, int a6, const void* a7, int a8,
                               const void* members, int memberCount, const void* a11,
                               const void* a12, int a13, unsigned int a14);

void* init_hclBufferDefinitionClass() // src: PDB 1.10.155 dynamic initializer for 'hclBufferDefinitionClass'
{
    return hkClass_ctor(hclBufferDefinitionClass_2, string_1608, hkReferencedObjectClass_2, 72,
                         nullptr, 0, nullptr, 0, hclBufferDefinitionClass_Members, 6,
                         nullptr, nullptr, 0, 1u);
}
}   // namespace ns_init_hclBufferDefinitionClass

// @f4 0x142b0bad0
namespace ns_init_hclBufferDefinitionTypeInfo {
extern const void* hclBufferDefinitionTypeInfo;
extern const void* hclBufferDefinitionTypeInfo_m_scopedName;
extern void (*hclBufferDefinitionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBufferDefinitionTypeInfo_m_vtable;
extern unsigned __int64 hclBufferDefinitionTypeInfo_m_size;
extern char string_1608[];
extern char string_2206[];
void* getVtablehclBufferDefinition();
void finishLoadedObjecthclBufferDefinition();
void cleanupLoadedObjecthclBufferDefinition();

void init_hclBufferDefinitionTypeInfo()
{
	void* pResult = getVtablehclBufferDefinition();
	hclBufferDefinitionTypeInfo = string_1608;
	hclBufferDefinitionTypeInfo_m_scopedName = string_2206;
	hclBufferDefinitionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBufferDefinition;
	hclBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBufferDefinition;
	hclBufferDefinitionTypeInfo_m_vtable = pResult;
	hclBufferDefinitionTypeInfo_m_size = 0x48;
}
}   // namespace ns_init_hclBufferDefinitionTypeInfo
