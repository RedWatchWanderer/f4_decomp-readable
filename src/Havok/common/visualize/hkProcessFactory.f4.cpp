// Functions of Havok/common/visualize/hkProcessFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419d0d90
namespace ns_hkProcessFactory_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount);
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char cs[0x28];
};

class hkReferencedObject
{
public:
    hkReferencedObject() throw() : m_refAndSize(0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t m_refAndSize;      // 0x08
};

template <class T>
class hkSingleton
{
};

struct ProcessIdPair
{
    void* a;
    void* b;
};

template <class T>
struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: RTTI (class name)
class hkProcessFactory : public hkReferencedObject, public hkSingleton<hkProcessFactory>
{
public:
    hkProcessFactory();

    int m_freeTag;                                  // 0x10
    hkArray<ProcessIdPair> m_name2creationFunction; // 0x18
    hkCriticalSection* m_criticalSection;           // 0x28
};

// src: PC_PDB_2019 0x1419d0d90
hkProcessFactory::hkProcessFactory()
    : m_freeTag(0)
{
    m_criticalSection = new hkCriticalSection(2000);
}
}   // namespace ns_hkProcessFactory_ctor

// @f4 0x1419d0e20
namespace ns_hkProcessFactory_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    __forceinline ~hkArray() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;   // 08
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
class hkCriticalSection {
public:
    ~hkCriticalSection() { DeleteCriticalSection(&m_section); }
    static void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCriticalSection)); }
    struct { uint64_t a, b, c, d, e; } m_section;
};
class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};
class hkProcessFactory : public hkReferencedObject {
public:
    struct ProcessIdPair {
        hkStringPtr m_name;   // 00
        int m_id;             // 08
        void* m_processCreationFunction;   // 10
    };
    virtual ~hkProcessFactory();
    int m_freeTag;                                       // 10
    hkArray<ProcessIdPair> m_name2creationFunction;      // 18
    hkCriticalSection* m_criticalSection;                // 28
};

// src: PC_PDB_2019 0x1419d0e20
hkProcessFactory::~hkProcessFactory() {
    delete m_criticalSection;
}
}   // namespace ns_hkProcessFactory_dtor

// @f4 0x1419d0ef0
namespace ns_hkProcessFactory_registerProcess {
// hkProcessFactory::registerProcess
// src: PC_PDB_2019 0x1419d0ef0

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

class hkCriticalSection {
public:
    void enter() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
    void leave() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
};

class hkProcess;
class hkProcessContext;
typedef hkProcess* (__cdecl* hkProcessCreationFunction)(const hkArray<hkProcessContext*>& contexts);

class hkProcessFactory : public hkReferencedObject {
public:
    struct ProcessIdPair {
        hkStringPtr m_name;                                   // 00
        hkProcessCreationFunction m_processCreationFunction;  // 08
        int m_tag;                                            // 10
    };

    int registerProcess(const char* viewerName, hkProcessCreationFunction creationFunction);

    int m_freeTag;                                   // 10
    hkArray<ProcessIdPair> m_name2creationFunction;  // 18
    hkCriticalSection* m_criticalSection;            // 28
};

int hkProcessFactory::registerProcess(const char* viewerName, hkProcessCreationFunction creationFunction)
{
    m_criticalSection->enter();
    ProcessIdPair* pair = 0;
    for (int i = 0; i < m_name2creationFunction.getSize(); ++i) {
        if (m_name2creationFunction[i].m_name == viewerName) {
            pair = &m_name2creationFunction[i];
            break;
        }
    }
    if (pair == 0) {
        pair = m_name2creationFunction.expandBy(1);
        pair->m_name = viewerName;
        pair->m_processCreationFunction = creationFunction;
        pair->m_tag = m_freeTag++;
    }
    m_criticalSection->leave();
    return pair->m_tag;
}
}   // namespace ns_hkProcessFactory_registerProcess
