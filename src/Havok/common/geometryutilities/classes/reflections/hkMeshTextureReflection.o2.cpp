// Functions of Havok/common/geometryutilities/classes/reflections/hkMeshTextureReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b057d0
namespace ns_init_hkMeshTextureClass {
extern char hkMeshTextureEnums[];
extern char hkReferencedObjectClass_2[];
extern char hkMeshTextureClass[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkMeshTexture (hkClass_ctor).
void init_hkMeshTextureClass()
{
    hkClass_ctor(hkMeshTextureClass, "hkMeshTexture", hkReferencedObjectClass_2, 0x10, 0, 0, hkMeshTextureEnums, 3, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMeshTextureClass

// @f4 0x142b05830
namespace ns_init_hkMeshTextureRawBufferDescriptorClass {
extern unsigned char hkMeshTexture_RawBufferDescriptorClass_Members[];
extern unsigned char hkMeshTextureRawBufferDescriptorClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMeshTextureRawBufferDescriptorClass()
{
    hkClass_ctor(hkMeshTextureRawBufferDescriptorClass, "hkMeshTextureRawBufferDescriptor", 0, 16, 0, 0, 0, 0, hkMeshTexture_RawBufferDescriptorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMeshTextureRawBufferDescriptorClass
