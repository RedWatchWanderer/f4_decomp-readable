// Functions of Havok/common/serialize/resourcedatabase/hkResourceHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <time.h>
#include "BSTArray.h"

// @f4 0x141ef7940
namespace ns_hkResourceContainer_findAllResourceRecursively {
class hkStringBuf;
class hkResourceMap;
class hkResourceHandle;

// Havok 2014.1 hkResourceHandle.h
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

// Havok 2014.1 hkResourceHandle.h
class hkResourceContainer : public hkResourceBase
{
public:
	virtual Type getType() const { return TYPE_RESOURCE; }
	virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
	virtual void destroyResource(hkResourceHandle* handle) = 0;
	virtual int getNumResources() = 0;
	virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = nullptr, const hkResourceHandle* prevObject = nullptr) const = 0;

	void findAllResourceRecursively(hkArray<hkResourceHandle*>& resourcesOut);

	virtual hkResourceContainer* getParent() = 0;
	virtual hkResourceContainer* createContainer(const char* path) = 0;
	virtual void destroyContainer(hkResourceContainer* container) = 0;
	virtual int getNumContainers() = 0;
	virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = nullptr) const = 0;
};

// src: PC_PDB_2019 0x141ef7940
void hkResourceContainer::findAllResourceRecursively(hkArray<hkResourceHandle*>& resourcesOut)
{
	for (hkResourceContainer* container = findContainerByName(nullptr); container; container = findContainerByName(nullptr, container))
	{
		container->findAllResourceRecursively(resourcesOut);
	}

	for (hkResourceHandle* handle = findResourceByName(nullptr); handle; handle = findResourceByName(nullptr, nullptr, handle))
	{
		resourcesOut.pushBack(handle);
	}
}
}   // namespace ns_hkResourceContainer_findAllResourceRecursively

// @f4 0x141ef7a10
namespace ns_hkResourceContainer_findAllContainersRecursively {
class hkStringBuf;
class hkResourceMap;
class hkResourceHandle;

// Havok 2014.1 hkResourceHandle.h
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

// Havok 2014.1 hkResourceHandle.h
class hkResourceContainer : public hkResourceBase
{
public:
	virtual Type getType() const { return TYPE_RESOURCE; }
	virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
	virtual void destroyResource(hkResourceHandle* handle) = 0;
	virtual int getNumResources() = 0;
	virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = nullptr, const hkResourceHandle* prevObject = nullptr) const = 0;

	void findAllContainersRecursively(hkArray<hkResourceContainer*>& resourcesOut);

	virtual hkResourceContainer* getParent() = 0;
	virtual hkResourceContainer* createContainer(const char* path) = 0;
	virtual void destroyContainer(hkResourceContainer* container) = 0;
	virtual int getNumContainers() = 0;
	virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = nullptr) const = 0;
};

// src: PC_PDB_2019 0x141ef7a10
void hkResourceContainer::findAllContainersRecursively(hkArray<hkResourceContainer*>& resourcesOut)
{
	resourcesOut.pushBack(this);

	for (hkResourceContainer* container = findContainerByName(nullptr); container; container = findContainerByName(nullptr, container))
	{
		container->findAllContainersRecursively(resourcesOut);
	}
}
}   // namespace ns_hkResourceContainer_findAllContainersRecursively

// @f4 0x141ef7ab0
namespace ns_hkResourceContainer_getPath {
struct Object
{
    uint8_t unk00[0x80];
};

struct Request
{
    Object* buffer;
    uint32_t count;
    uint32_t flags;
    Object data;
};

struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28(Request* request);
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual Node* unk50();
};

struct VTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void* self, Object* buffer, uint32_t flags);
};

struct Dispatch
{
    VTable* vtable;
};

extern uint8_t string_797;
extern Dispatch hkContainerTempAllocator_s_alloc;

void hkStringBuf_operator_add_assign(void* target, void* value);

void hkResourceContainer_getPath(Node* node, void* target)
{
    Node* child = node->unk50();
    if (child != 0)
        hkResourceContainer_getPath(child, target);

    Request request;
    request.buffer = &request.data;
    request.flags = 0x80000080;
    request.count = 1;
    request.data.unk00[0] = 0;

    void* result = node->unk28(&request);

    hkStringBuf_operator_add_assign(target, &string_797);
    hkStringBuf_operator_add_assign(target, result);

    uint32_t flags = request.flags;
    request.count = 0;
    if ((int32_t)flags >= 0)
    {
        VTable* vtable = hkContainerTempAllocator_s_alloc.vtable;
        vtable->unk20(&hkContainerTempAllocator_s_alloc, request.buffer, flags & 0x3fffffff);
    }
}
}   // namespace ns_hkResourceContainer_getPath

// @f4 0x141ef7b70
namespace ns_hkResourceContainer_tryToResolveLinks {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Element {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70(void* arg);
};

struct Object {
    Element** data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkResourceContainer_findAllResourceRecursively(void* source, Object* array);

void hkResourceContainer_tryToResolveLinks(void* source, void* arg)
{
    Object array;
    array.data = 0;
    array.size = 0;
    array.capacity = 0x80000000;

    hkResourceContainer_findAllResourceRecursively(source, &array);

    for (int index = 0; index < (int)array.size; ++index) {
        Element* element = array.data[index];
        element->unk70(arg);
    }

    uint32_t capacity = array.capacity;
    array.size = 0;
    if ((int)capacity >= 0) {
        Allocator* allocator = reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->unk20(array.data, (capacity & 0x3fffffff) * 8);
    }
}
}   // namespace ns_hkResourceContainer_tryToResolveLinks

// @f4 0x141ef7c30
namespace ns_hkMemoryResourceHandle_ctor_void {
extern uint8_t hkMemoryResourceHandle_vftable[];
extern void hkStringPtr_ctor_void(uint64_t);

uint64_t * hkMemoryResourceHandle_ctor_void(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(hkMemoryResourceHandle_vftable);
  argument1[2] = 0;
  hkStringPtr_ctor_void((uint64_t)(argument1 + 3));
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 5) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x2c) = 0x80000000;
  return argument1;
}
}   // namespace ns_hkMemoryResourceHandle_ctor_void

// @f4 0x141ef7da0
namespace ns_hkMemoryResourceHandle_getName {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkStringBuf;

class hkMemoryResourceHandle
{
public:
    uint8_t unknown008[0x10];
    uint64_t unknown018;
    virtual char const* getName(hkStringBuf& string) const;
};

char const* hkMemoryResourceHandle_getName(hkMemoryResourceHandle const* object, hkStringBuf& string)
{
    uint64_t name = object->unknown018 & 0xfffffffffffffffeull;
    if (name != 0)
        return (char const*)name;
    return "null";
}
}   // namespace ns_hkMemoryResourceHandle_getName

// @f4 0x141ef7dc0
namespace ns_hkMemoryResourceHandle_setName {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkStringPtr_operator_assign_char(void*);

void hkMemoryResourceHandle_setName(Object* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m18);
}
}   // namespace ns_hkMemoryResourceHandle_setName

// @f4 0x141ef7dd0
namespace ns_hkMemoryResourceHandle_getObject {
// hkMemoryResourceHandle_getObject: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkMemoryResourceHandle_getObject(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkMemoryResourceHandle_getObject

// @f4 0x141ef7de0
namespace ns_hkMemoryResourceHandle_getClass {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkRefVariant_getClass(void*);

void hkMemoryResourceHandle_getClass(Object* apArg1)
{
    hkRefVariant_getClass(&apArg1->m10);
}
}   // namespace ns_hkMemoryResourceHandle_getClass

// @f4 0x141ef7df0
namespace ns_hkMemoryResourceHandle_setObject {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkRefVariant_set(void*);

void hkMemoryResourceHandle_setObject(Object* apArg1)
{
    hkRefVariant_set(&apArg1->m10);
}
}   // namespace ns_hkMemoryResourceHandle_setObject

// @f4 0x141ef7e00
namespace ns_hkMemoryResourceHandle_addExternalLink {
struct PairEntryArray;

struct PairEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray
{
    PairEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PairArray array;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PairEntryArray*,uint32_t);
void hkStringPtr_ctor_void(void* dst);
void hkStringPtr_operator_assign_char(void*,const char*);

void hkMemoryResourceHandle_addExternalLink(Owner* owner, const void* first, const void* second)
{
    PairArray* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PairEntryArray*)array, 0x10);

    PairEntry* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_void(&slot->unk00);
        hkStringPtr_ctor_void(&slot->unk08);
    }

    PairEntry* entry = array->data + array->size;
    array->size++;
    hkStringPtr_operator_assign_char(&entry->unk00, (const char*)first);
    hkStringPtr_operator_assign_char(&entry->unk08, (const char*)second);
}
}   // namespace ns_hkMemoryResourceHandle_addExternalLink
