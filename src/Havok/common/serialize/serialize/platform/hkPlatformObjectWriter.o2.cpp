// Functions of Havok/common/serialize/serialize/platform/hkPlatformObjectWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141934e00
namespace ns_hkPlatformObjectWriter_Cache_ctor {
// src: PC_PDB_2019 0x141934e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkPointerMap_void_const_void_hkContainerHeapAllo_3f5
{
    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676
{
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_void_hkContainerHeapAllocator
{
    hkArray_void_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkPlatformObjectWriter {
class Cache : public hkReferencedObject
{
public:
    Cache();

    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5 m_platformClassFromHostClass;   // 10 hkPointerMap<void const *,void *,hkContainerHeapAllocator>
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676 m_platformClassComputed;   // 20 hkPointerMap<hkClass const *,int,hkContainerHeapAllocator>
    hkArray_void_hkContainerHeapAllocator m_allocations;   // 30 hkArray<void *,hkContainerHeapAllocator>
};
}


hkPlatformObjectWriter::Cache::Cache()
    : m_platformClassFromHostClass(), m_platformClassComputed(), m_allocations()
{
}
}   // namespace ns_hkPlatformObjectWriter_Cache_ctor

// @f4 0x141934f30
namespace ns_hkPlatformObjectWriter_Cache_get {
// Havok 2014.1: hkObjectCopier.h
class hkObjectCopier
{
	public:
		enum ObjectCopierFlagBits
		{
			FLAG_NONE = 0,
			FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 1,
			FLAG_RESPECT_SERIALIZE_IGNORED = 2
		};
		typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

class hkTypeInfoRegistry;

// Havok 2014.1: hkDeepCopier.h
namespace hkDeepCopier
{
	typedef hkPointerMap<const void*, void*> CopyFromOriginal;

	void* __cdecl deepCopy( const void* dataIn, const hkClass& klassIn, CopyFromOriginal* copyFromOriginal,
		hkVtableClassRegistry* vtableClassRegistry = 0, hkTypeInfoRegistry* loadedObjectRegistry = 0,
		hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_NONE );
}

// Havok 2014.1: hkStructureLayout.h
class hkStructureLayout
{
	public:
		void computeMemberOffsetsInplace( hkClass& klass, hkPointerMap<const hkClass*, int>& classesDone, hkBool32 recurse = true ) const;
};

// hkClass reflection data for hkClass itself (hkClassClass)
extern "C" const hkClass hkClassClass_2;

// Havok 2014.1: hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache : public hkReferencedObject
		{
			public:
				virtual ~Cache();

				hkClass* get( const hkClass* klass, const hkStructureLayout& layout );

				hkPointerMap<const void*, void*> m_platformClassFromHostClass;
				hkPointerMap<const hkClass*, int> m_platformClassComputed;
				hkArray<void*> m_allocations;
		};
};

// src: PC_PDB_2019 0x141934f30
hkClass* hkPlatformObjectWriter::Cache::get( const hkClass* klass, const hkStructureLayout& layout )
{
	void* platformClass;
	if ( m_platformClassFromHostClass.get( klass, &platformClass ) == HK_SUCCESS )
	{
		return static_cast<hkClass*>( platformClass );
	}
	hkClass* k = static_cast<hkClass*>( hkDeepCopier::deepCopy( klass, hkClassClass_2, &m_platformClassFromHostClass ) );
	m_allocations.pushBack( k );
	layout.computeMemberOffsetsInplace( *k, m_platformClassComputed, true );
	return k;
}
}   // namespace ns_hkPlatformObjectWriter_Cache_get
