// Functions of Havok/common/serialize/resourcedatabase/hkResourceHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ef82b0
namespace ns_hkMemoryResourceContainer_ctor_char {
extern uint8_t hkMemoryResourceContainer_vftable[];
extern void hkStringPtr_ctor_char(uint64_t);

uint64_t * hkMemoryResourceContainer_ctor_char(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(hkMemoryResourceContainer_vftable);
  hkStringPtr_ctor_char((uint64_t)(argument1 + 2));
  argument1[3] = 0;
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x2c) = 0x80000000;
  argument1[6] = 0;
  *(uint32_t *)(argument1 + 7) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x3c) = 0x80000000;
  return argument1;
}
}   // namespace ns_hkMemoryResourceContainer_ctor_char

// @f4 0x141ef84f0
namespace ns_hkMemoryResourceContainer_getName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryResourceContainer_getName(UnkObject* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace ns_hkMemoryResourceContainer_getName

// @f4 0x141ef88c0
namespace ns_hkMemoryResourceContainer_destroyResource {
class hkResourceHandle;

// Havok 2014.1 hkResourceHandle.h, only what this function uses
class hkResourceBase : public hkReferencedObject
{
	public:

		enum Type
		{
			TYPE_RESOURCE,
			TYPE_CONTAINER
		};

		virtual Type getType() const = 0;
		virtual const char* getName(hkStringBuf& buffer) const = 0;
};

class hkResourceHandle : public hkResourceBase
{
};

class hkMemoryResourceHandle : public hkResourceHandle
{
};

class hkResourceContainer : public hkResourceBase
{
	public:

		virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
		virtual void destroyResource( hkResourceHandle* handle ) = 0;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
	public:

		void destroyResource(hkResourceHandle* resourceHandle);

	protected:

		hkStringPtr m_name;
		hkMemoryResourceContainer* m_parent;
		hkArray< hkRefPtr<hkMemoryResourceHandle> > m_resourceHandles;
		hkArray< hkRefPtr<hkMemoryResourceContainer> > m_children;
};

// src: PC_PDB_2019 0x141ef88c0
void hkMemoryResourceContainer::destroyResource(hkResourceHandle* resourceHandle)
{
	int index = m_resourceHandles.indexOf( static_cast<hkMemoryResourceHandle*>(resourceHandle) );
	if ( index > -1 )
	{
		m_resourceHandles.removeAtAndCopy(index);
	}
}
}   // namespace ns_hkMemoryResourceContainer_destroyResource

// @f4 0x141ef8b90
namespace ns_hkMemoryResourceContainer_destroyContainer {
class hkResourceContainer : public hkReferencedObject
{
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    virtual void destroyContainer(hkResourceContainer* container2);

    void* m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;
};

void hkMemoryResourceContainer::destroyContainer(hkResourceContainer* container2)
{
    int idx = m_children.indexOf(static_cast<hkMemoryResourceContainer*>(container2));
    if (idx > -1)
    {
        m_children.removeAt(idx);
    }
}
}   // namespace ns_hkMemoryResourceContainer_destroyContainer

// @f4 0x141ef8cc0
namespace ns_hkMemoryResourceContainer_getNumContainers {
// src: PC_PDB_2019 0x141ef8cc0
class hkMemoryResourceContainer {
public:
    virtual int getNumContainers();
};

int hkMemoryResourceContainer::getNumContainers()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace ns_hkMemoryResourceContainer_getNumContainers
