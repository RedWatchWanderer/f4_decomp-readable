// Functions of Havok/common/serialize/data/util/hkDataObjectUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417dbb30
namespace ns_hkDataObjectUtil_toObjectWithRegistry {
class hkObjectResource;
class hkDataObject;
class hkTypeInfoRegistry;

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
};

// Copier (hkDataObjectUtil.cpp): turns an hkDataObject tree into native objects.
struct Copier
{
	__forceinline Copier(const hkClassNameRegistry* classReg, hkBool32 destroyOnCopy)
		: m_doneObjectIndex(-1), m_classReg(classReg), m_vtableReg(0), m_pass(1), m_destroyOnCopy(destroyOnCopy)
	{
	}
	~Copier();

	hkObjectResource* toObject(const hkDataObject& src, const hkTypeInfoRegistry* typeReg);

	hkArray<void*> m_allocations;
	hkArray<void*> m_pendingObjects;
	hkPointerMap<const void*, void*> m_copyFromOriginal;
	int m_doneObjectIndex;
	hkPointerMap<const void*, int> m_classIndexFromName;
	hkArray<void*> m_exports;
	hkArray<void*> m_imports;
	hkRefPtr<const hkClassNameRegistry> m_classReg;
	void* m_vtableReg;
	int m_pass;
	hkBool32 m_destroyOnCopy;
};

// Havok 2014.1 hkDataObjectUtil.h
namespace hkDataObjectUtil
{
	hkObjectResource* __cdecl toObjectWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, hkBool32 destroyOnCopy);
}

// src: PC_PDB_2019 0x1417dbb30
hkObjectResource* __cdecl hkDataObjectUtil::toObjectWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, hkBool32 destroyOnCopy)
{
	Copier copier(classReg, destroyOnCopy);
	return copier.toObject(src, typeReg);
}
}   // namespace ns_hkDataObjectUtil_toObjectWithRegistry

// @f4 0x1417dc3e0
namespace ns_Copier_ctor {
class hkClassNameRegistry : public hkReferencedObject
{
};

class hkPackfileData : public hkReferencedObject
{
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <class K, class V>
class hkSerializeMultiMap
{
public:
    hkSerializeMultiMap() : m_freeChainStart(-1) {}

    hkArray<V> m_valueChain;
    hkMap<K, int> m_indexMap;
    int m_freeChainStart;
};

struct Copier
{
    struct PointerPatch
    {
        void* a;
        void* b;
    };
    struct LiveObjectInfo
    {
        void* a;
    };

    Copier(const hkClassNameRegistry* creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy);

    hkArray<hkDataObject_Handle> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch> m_pointerPatchesFromHandle;
    hkMap<hkDataObject_Handle, LiveObjectInfo> m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    unsigned int m_allocatedOnHeap;
    unsigned int m_destroyOnCopy;
};

// src: PC_PDB_2019 0x1417dc3e0
Copier::Copier(const hkClassNameRegistry* creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy)
    : m_classReg(creg), m_allocatedOnHeap(allocatedOnHeap), m_destroyOnCopy(destroyOnCopy)
{
}
}   // namespace ns_Copier_ctor
