// Functions of Havok/physics/internal/classes/reflections/InternalhkcdStaticMeshTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13900
namespace ns_init_hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass {
// Havok reflection metadata objects, declared as opaque types here.
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass_2;                 // hkcdStaticMeshTreeBasePrimitiveDataRunBase<...>DataClass
extern const char string_2280[];            // "hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunData"
extern const unsigned char hkcdStaticMeshTreeBase_PrimitiveDataRunBase_Members[];   // PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>::Members

// hkClass::hkClass  // src: PDB 1.10.155
extern void hkClass_ctor(
	hkClass* self,
	const char* className,
	const hkClass* parentClass,
	int objectSizeInBytes,
	const hkClass* const* implementedInterfaces,
	int numImplementedInterfaces,
	const hkClassEnum* declaredEnums,
	int numDeclaredEnums,
	const hkClassMember* declaredMembers,
	int numDeclaredMembers,
	const void* defaults,
	const hkCustomAttributes* attributes,
	unsigned int flags,
	unsigned int version);

// Dynamic initializer for
// hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass  // src: PDB 1.10.155
void init_hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass()
{
	hkClass_ctor(
		&hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass_2,
		string_2280,
		nullptr,
		4,
		nullptr,
		0,
		nullptr,
		0,
		(const hkClassMember*)hkcdStaticMeshTreeBase_PrimitiveDataRunBase_Members,
		3,
		nullptr,
		nullptr,
		0,
		0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBasePrimitiveDataRunBasehknpCompressedMeshShapeTreeDataRunDataClass

// @f4 0x142b13960
namespace ns_init_hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha {
extern unsigned char hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha_InternalhkcdStaticMeshTreeReflection[];
extern unsigned char hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha_InternalhkcdStaticMeshTreeReflection_2[];
extern unsigned char hkcdStaticMeshTreeBaseClass[];
extern unsigned char hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha()
{
    hkClass_ctor(hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha, "hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshShapeTreeDataRun", hkcdStaticMeshTreeBaseClass, 160, 0, 0, hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha_InternalhkcdStaticMeshTreeReflection, 1, hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha_InternalhkcdStaticMeshTreeReflection_2, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreehkcdStaticMeshTreeCommonConfigunsignedintunsignedlonglong1121hknpCompressedMeshSha
