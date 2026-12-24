// Functions of Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae9be0
namespace ns_init_hkxVertexBufferClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkxVertexBufferClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkxVertexBuffer_Members;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClassInterface* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkxVertexBufferClass()
{
    hkClass_ctor(&hkxVertexBufferClass, "hkxVertexBuffer", &hkReferencedObjectClass_2,
                  0x88, 0, 0, 0, 0, &hkxVertexBuffer_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxVertexBufferClass

// @f4 0x142ae9c50
namespace ns_init_hkxVertexBufferTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkxVertexBuffer();
void finishLoadedObjecthkxVertexBuffer();
void cleanupLoadedObjecthkxVertexBuffer();

extern const char* hkxVertexBufferTypeInfo;
extern const char* hkxVertexBufferTypeInfo_m_scopedName;
extern void (*hkxVertexBufferTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxVertexBufferTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkxVertexBufferTypeInfo_m_vtable;
extern uint64_t hkxVertexBufferTypeInfo_m_size;

void init_hkxVertexBufferTypeInfo()
{
    void* parent = getVtablehkxVertexBuffer();
    hkxVertexBufferTypeInfo_m_size = 0x88;
    hkxVertexBufferTypeInfo = "hkxVertexBuffer";
    hkxVertexBufferTypeInfo_m_scopedName = "!hkxVertexBuffer";
    hkxVertexBufferTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxVertexBuffer;
    hkxVertexBufferTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxVertexBuffer;
    hkxVertexBufferTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkxVertexBufferTypeInfo

// @f4 0x142ae9cb0
namespace ns_init_hkxVertexBufferVertexDataClass {
extern unsigned char hkxVertexBuffer_VertexDataClass_Members[];
extern unsigned char hkxVertexBufferVertexDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexBufferVertexDataClass()
{
    hkClass_ctor(hkxVertexBufferVertexDataClass, "hkxVertexBufferVertexData", 0, 104, 0, 0, 0, 0, hkxVertexBuffer_VertexDataClass_Members, 11, 0, 0, 0, 2);
}
}   // namespace ns_init_hkxVertexBufferVertexDataClass
