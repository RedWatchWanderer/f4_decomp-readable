// Functions of Havok/common/serialize/util/hkStaticClassNameRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkClass.h"

// @f4 0x1417fb400  Havok/common/serialize/util/hkStaticClassNameRegistry.cpp:20
namespace ns_hkStaticClassNameRegistry_ctor {
struct hkStaticClassNameRegistry;

struct hkStaticClassNameRegistry
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_name; // +0x10
    void* m_classes; // +0x18
    int m_classVersion; // +0x20
    int m_ready; // +0x24
};

extern unsigned char hkStaticClassNameRegistry_vftable[];

hkStaticClassNameRegistry* hkStaticClassNameRegistry_ctor(hkStaticClassNameRegistry* apArg1, void* classes, int classVersion, void* name)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_classes = classes;
    apArg1->m0 = hkStaticClassNameRegistry_vftable;
    apArg1->m_classVersion = classVersion;
    apArg1->m_ready = 1;
    apArg1->m_name = name;
    return apArg1;
}
}   // namespace ns_hkStaticClassNameRegistry_ctor

// @f4 0x1417fb430  Havok/common/serialize/util/hkStaticClassNameRegistry.cpp:25
uint64_t hkStaticClassNameRegistry_getName(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1417fb440  Havok/common/serialize/util/hkStaticClassNameRegistry.cpp:45
namespace ns_hkStaticClassNameRegistry_getClassByName {

class hkStaticClassNameRegistry
{
public:
    virtual const hkClass* getClassByName(const char* className) const; // src: PC_PDB_2019 0x1417fb440

private:
    unsigned int m_memSizeAndRefCount;
    unsigned char pad[4];
    const char* m_name;
    const hkClass* const* m_classes;
    int m_classVersion;
    unsigned int m_ready;
};

extern "C" {
void hkStaticClassNameRegistry_checkIfReady(void* thisPtr); // hkStaticClassNameRegistry::checkIfReady
const char* hkClass_getName(const hkClass* cls); // hkClass::getName
int hkString_strCmp(const char* lhs, const char* rhs); // hkString::strCmp
}

const hkClass* hkStaticClassNameRegistry::getClassByName(const char* className) const
{
    hkStaticClassNameRegistry_checkIfReady(const_cast<hkStaticClassNameRegistry*>(this));
    int index = 0;
    while (m_classes[index] != nullptr)
    {
        const char* name = hkClass_getName(m_classes[index]);
        if (hkString_strCmp(className, name) == 0)
            return m_classes[index];
        ++index;
    }
    return nullptr;
}
}   // namespace ns_hkStaticClassNameRegistry_getClassByName

// @f4 0x1417fb4d0  Havok/common/serialize/util/hkStaticClassNameRegistry.cpp:30
namespace ns_hkStaticClassNameRegistry_getClasses {
// src: PC_PDB_2019 0x1417fb4d0

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int n, int elemSize);
};

template <typename T, typename A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkStaticClassNameRegistry {
    char pad[8];
    const char* m_name;
    const hkClass** m_classes;
    int m_classVersion;
    unsigned int m_ready;
    void checkIfReady() const;
public:
    virtual void getClasses(hkArray<const hkClass*, hkContainerHeapAllocator>& classes) const;
};

void hkStaticClassNameRegistry::getClasses(hkArray<const hkClass*, hkContainerHeapAllocator>& classes) const
{
    checkIfReady();

    int n = 0;
    const hkClass* const* p = m_classes;
    while (*p)
    {
        ++p;
        ++n;
    }

    int oldSize = classes.m_size;
    int needed = oldSize + n;
    int cap = classes.m_capacityAndFlags & 0x3fffffff;
    if (cap < needed)
    {
        int newCap = cap * 2;
        if (needed < newCap)
            needed = newCap;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &classes, needed, 8);
    }

    classes.m_size += n;

    const hkClass** dst = classes.m_data + oldSize;
    for (int i = 0; m_classes[i]; ++i)
        dst[i] = m_classes[i];
}
}   // namespace ns_hkStaticClassNameRegistry_getClasses

// @f4 0x1417fb5a0  Havok/common/serialize/util/hkStaticClassNameRegistry.cpp:58
namespace ns_hkStaticClassNameRegistry_checkIfReady {
struct hkStaticClassNameRegistry;

struct hkStaticClassNameRegistry
{
    uint8_t pad0[0x18];
    void* m_classes; // +0x18
    int m_classVersion; // +0x20
    int m_ready; // +0x24
    void checkIfReady();
};

void hkVersionUtil_recomputeClassMemberOffsets(void*, int);

void hkStaticClassNameRegistry::checkIfReady()
{
    if (m_ready == 0)
    {
        hkVersionUtil_recomputeClassMemberOffsets(m_classes, m_classVersion);
        m_ready = 1;
    }
}
}   // namespace ns_hkStaticClassNameRegistry_checkIfReady

// @f4 0x1417fb5d0  Havok/common/serialize/util/hkStaticClassNameRegistry.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkStaticClassNameRegistry_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x1417fb620
namespace ns_hkStaticClassNameRegistry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkStaticClassNameRegistry_scalar_deleting_dtor

// @f4 0x1417fb680  Havok/common/base/container/array/hkarray.inl:351
template const hkClass** hkArrayBase<hkClass const*>::_expandBy(hkMemoryAllocator&, int);

// @f4 0x1417fb6f0  Havok/common/base/container/array/hkarray.inl:76
template hkResult hkArrayBase<hkClass const*>::_reserve(hkMemoryAllocator&, int);

// @f4 0x1417fb740  Havok/common/base/container/array/hkarray.h:352
template const hkClass** hkArray<hkClass const*, hkContainerHeapAllocator>::expandBy(int);
