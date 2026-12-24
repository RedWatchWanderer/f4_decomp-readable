// Functions of Havok/common/serialize/util/hkNativePackfileUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x14174b030
namespace ns_applyLocalFixups {
struct hkPackfileSectionHeader
{
    char pad[0x14];
    int localFixupsOffset;      // 0x14
    int globalFixupsOffset;     // 0x18
    int virtualFixupsOffset;    // 0x1c
};

// src: PC_PDB_2019 0x14174b030
void _applyLocalFixups(const hkPackfileSectionHeader& inSection, int* outSection, int outCurOffset, char* packfileData, char* outBuffer)
{
    char* base = outBuffer + outCurOffset;
    const int* fixups = (const int*)(packfileData + inSection.localFixupsOffset + inSection.globalFixupsOffset);
    for (int i = 0; i < (inSection.virtualFixupsOffset - inSection.globalFixupsOffset) / 4; i += 2)
    {
        int src = fixups[0];
        if (src != -1)
        {
            *(char**)(base + src) = base + fixups[1];
        }
        fixups += 2;
    }
}
}   // namespace ns_applyLocalFixups

// @f4 0x14174b0a0
namespace ns_applyGlobalFixups {
struct hkPackfileSectionHeader
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;

    int getGlobalSize() const { return m_virtualFixupsOffset - m_globalFixupsOffset; }
};

// src: PC_PDB_2019 0x14174b0a0
void _applyGlobalFixups(
    hkPackfileSectionHeader& inSection,
    hkPackfileSectionHeader& outSection,
    char* packfileData,
    char* outBuffer,
    hkPackfileSectionHeader*** outSectionAddresses)
{
    int startOffset = inSection.m_absoluteDataStart + inSection.m_globalFixupsOffset;
    char* dataSection = outBuffer + outSection.m_absoluteDataStart;
    const int* globalFixups = (const int*)(packfileData + startOffset);
    for (int i = 0; i < inSection.getGlobalSize() / (int)sizeof(int); i += 3)
    {
        int srcOff = globalFixups[i];
        if (srcOff == -1)
            continue;
        int dstSec = globalFixups[i + 1];
        hkPackfileSectionHeader* section = (*outSectionAddresses)[dstSec];
        char* value;
        if (section->m_localFixupsOffset != 0)
            value = outBuffer + (section->m_absoluteDataStart + globalFixups[i + 2]);
        else
            value = nullptr;
        *(char**)(dataSection + srcOff) = value;
    }
}
}   // namespace ns_applyGlobalFixups

// @f4 0x14174b150
namespace ns_applyVirtualFixups {
struct hkPackfileSectionHeader {
    char m_sectionTag[19], m_nullByte;
    int m_absoluteDataStart, m_localFixupsOffset, m_globalFixupsOffset;
    int m_virtualFixupsOffset, m_exportsOffset, m_importsOffset, m_endOffset;
    int m_pad[4];
    int numVirtualFixupWords() const { return (m_exportsOffset-m_virtualFixupsOffset)/int(sizeof(int)); }
};
struct hkTypeInfo {
    const char *m_typeName;
};
struct PackfileObjectEntry {
    const hkTypeInfo *type;
    int offset;
};
struct NativePackfileHeader {
    int magic, contentsOffset;
    char sectionsAndClassName[32];
    const hkTypeInfo *contentsType;
};
extern const hkVariant *hkClass_getAttribute(const hkClass *, const char *);
class hkTypeInfoRegistry : public hkReferencedObject {
public:
    virtual void registerTypeInfo();
    virtual const hkTypeInfo *finishLoadedObject(void *,const char *) const;
};
class hkClassNameRegistry : public hkReferencedObject {
public:
    virtual void getName();
    virtual const hkClass *getClassByName(const char *) const;
};
// src: PC_PDB_2019 0x14174b150
void _applyVirtualFixups(const hkPackfileSectionHeader &inSection,
                         const hkPackfileSectionHeader &outSection,
                         const char *packfileData, char *outBuffer,
                         const hkArray<const hkPackfileSectionHeader *> &outSectionAddresses,
                         hkArray<PackfileObjectEntry> *map,
                         const hkTypeInfoRegistry *finishRegistry,
                         const hkClassNameRegistry *classNameRegistry,
                         hkArray<hkVariant> &postFinishObjects) {
    char *data=outBuffer+outSection.m_absoluteDataStart;
    const int *fixups=reinterpret_cast<const int *>(packfileData+ (inSection.m_absoluteDataStart+inSection.m_virtualFixupsOffset));
    NativePackfileHeader *header=reinterpret_cast<NativePackfileHeader *>(outBuffer);
    void *contents=outBuffer+header->contentsOffset;
    for (int i=0; i<inSection.numVirtualFixupWords(); i+=3) {
        int offset=fixups[i];
        if (offset == -1) continue;
        const hkPackfileSectionHeader *section=outSectionAddresses[fixups[i+1]];
        const char *typeName=section->m_localFixupsOffset ? outBuffer+(section->m_absoluteDataStart+fixups[i+2]) : 0;
        void *object=data+offset;
        const hkTypeInfo *type=finishRegistry->finishLoadedObject(object,typeName);
        if (type) {
            if (map) {
                PackfileObjectEntry e={type,outSection.m_absoluteDataStart+offset};
                map->pushBack(e);
                if (object==contents) header->contentsType=type;
            } else {
                int *out=reinterpret_cast<int *>(outBuffer+(outSection.m_absoluteDataStart+outSection.m_virtualFixupsOffset));
                hkUlong address=reinterpret_cast<hkUlong>(type);
                out[i+1]=static_cast<int>(address>>32);
                out[i+2]=static_cast<int>(address);
            }
            if (classNameRegistry) {
                const hkClass *klass=classNameRegistry->getClassByName(type->m_typeName);
                if (klass && hkClass_getAttribute(klass,"hk.PostFinish")) {
                    hkVariant v={object,klass};
                    postFinishObjects.pushBack(v);
                }
            }
        }
    }
}
}   // namespace ns_applyVirtualFixups

// @f4 0x14174b3f0
namespace ns_getImportsExportsInPlace {
struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int32_t count;
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int32_t offset;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

Item* hkPackfileHeader_getSectionHeader_hkPackfileHeader(Container* container, Container* other, void* unused);
void hkPackfileSectionHeader_getExports(Item* item, void* target, void* arg);
void hkPackfileSectionHeader_getImports(Item* item, void* target, void* arg);

void getImportsExportsInPlace(Container* container, void* arg2, void* arg3)
{
    int i = 0;
    Item* item;
    if (i < container->count)
        item = hkPackfileHeader_getSectionHeader_hkPackfileHeader(container, container, 0);
    else
        item = (Item*)i;

    for (; i < container->count; ++i) {
        uint8_t* target = (uint8_t*)container + item->offset;
        hkPackfileSectionHeader_getExports(item, target, arg2);
        hkPackfileSectionHeader_getImports(item, target, arg3);
        ++item;
    }
}
}   // namespace ns_getImportsExportsInPlace

// @f4 0x14174b570
namespace ns_hkAllocateStack_hkPackfileSectionHeader {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14174b570)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkPackfileSectionHeader(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkPackfileSectionHeader

// @f4 0x14174b5c0
namespace ns_hkDeallocateStack_hkPackfileSectionHeader {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14174b5c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkPackfileSectionHeader(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkPackfileSectionHeader

// @f4 0x14174b7e0
namespace ns_LOCALNAMESPACE_hkNativeResource_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

extern unsigned char LOCALNAMESPACE_hkNativeResource_vftable[];
void hkArray_char_hkContainerHeapAllocator_swap(Object2*, void*, void*, void*);

Object* LOCALNAMESPACE_hkNativeResource_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = LOCALNAMESPACE_hkNativeResource_vftable;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->mc = 0x80000000;
    sub->m0 = 0;
    sub->m8 = 0;
    apArg1->m20 = apArg3;
    apArg1->m28 = apArg4;
    hkArray_char_hkContainerHeapAllocator_swap(sub, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_ctor

// @f4 0x14174b850
namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_dtor_hkNativePackfileUtils {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b850)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_dtor_hkNativePackfileUtils

// @f4 0x14174b8b0
namespace ns_hkArray_dtor_hkNativePackfileUtils {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b8b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkNativePackfileUtils

// @f4 0x14174b910
namespace ns_hkArray_hkVariant_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b910)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkVariant_hkContainerHeapAllocator_dtor

// @f4 0x14174b970
namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_dtor_hkNativePackfileUtils_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b970)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_dtor_hkNativePackfileUtils_2

// @f4 0x14174bad0
namespace ns_LOCALNAMESPACE_InplaceDataHeader_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct TrackedObjectsArray_Element
{
    uint8_t data[16];
};

struct hkPackfileSectionHeader
{
    uint8_t data[64];
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace LOCALNAMESPACE
{

struct hkTypeInfo;

struct InplaceDataHeader
{
    int m_copy_loaded_flag;
    int m_contentsOffset;
    hkArray<TrackedObjectsArray_Element> m_trackedObjects;
    hkArray<hkPackfileSectionHeader> m_sections;
    hkTypeInfo* m_contentsType;

    ~InplaceDataHeader();
};

// src: PC_PDB_2019 0x14174bad0
InplaceDataHeader::~InplaceDataHeader()
{
    m_sections.clearAndDeallocate();
    m_trackedObjects.clearAndDeallocate();
}

}
}   // namespace ns_LOCALNAMESPACE_InplaceDataHeader_dtor

// @f4 0x14174bb60
namespace ns_LOCALNAMESPACE_hkNativeResource_dtor {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkNativePackfileUtils
{
    void unload(void* buffer, int bufferSize);
}

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkResource : public hkReferencedObject
{
public:
    virtual ~hkResource() throw() {}
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace LOCALNAMESPACE
{
// src: PC_PDB_2019 0x14174bb60
class hkNativeResource : public hkResource
{
public:
    virtual ~hkNativeResource() throw();

    hkArray<char> m_data;           // 0x10
    void* m_contents;               // 0x20
    const char* m_contentsTypeName; // 0x28
};

hkNativeResource::~hkNativeResource() throw()
{
    if (m_contents)
    {
        hkNativePackfileUtils::unload(m_data.m_data, m_data.m_size);
        m_contents = 0;
        m_contentsTypeName = 0;
    }
}
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_dtor

// @f4 0x14174bc10
namespace ns_hkResource_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkResource_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkResource_operator_new

// @f4 0x14174bc40
namespace ns_hkResource_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkResource_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkResource_operator_delete

// @f4 0x14174bce0
namespace ns_LOCALNAMESPACE_InplaceDataHeader_scalar_deleting_dtor {
void operator_delete_void(void*);
void LOCALNAMESPACE_InplaceDataHeader_dtor(void*, int);

void* LOCALNAMESPACE_InplaceDataHeader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LOCALNAMESPACE_InplaceDataHeader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_LOCALNAMESPACE_InplaceDataHeader_scalar_deleting_dtor

// @f4 0x14174bd10
namespace ns_LOCALNAMESPACE_hkNativeResource_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void LOCALNAMESPACE_hkNativeResource_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    LOCALNAMESPACE_hkNativeResource_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_scalar_deleting_dtor

// @f4 0x14174bd70
namespace ns_hkResource_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkResource_scalar_deleting_dtor

// @f4 0x14174bdd0
namespace ns_hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate_hkNativePackfileUtils {
// addr: 0x14174bdd0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate_hkNativePackfileUtils

// @f4 0x14174be30
namespace ns_hkArrayBase_clearAndDeallocate_hkNativePackfileUtils {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174be30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkNativePackfileUtils

// @f4 0x14174be90
namespace ns_hkArrayBase_hkVariant_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174be90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkVariant_clearAndDeallocate

// @f4 0x14174bef0
namespace ns_hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate_hkNativePackfileUtils_2 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174bef0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate_hkNativePackfileUtils_2

// @f4 0x14174bf50
namespace ns_hkArrayBase_hkPackfileSectionHeader_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkPackfileSectionHeader;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14174bf50
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkPackfileSectionHeader*>::_pushBack(hkMemoryAllocator& alloc, hkPackfileSectionHeader* const& t);
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_pushBack

// @f4 0x14174bfa0
namespace ns_hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_pushBack {
struct UShortArray;

struct TwoQwordEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TwoQwordEntry* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,UShortArray*,uint32_t);

void hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_pushBack(TwoQwordEntryArray* array, void* lock, const TwoQwordEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (UShortArray*)array, 0x10);

    TwoQwordEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_pushBack
