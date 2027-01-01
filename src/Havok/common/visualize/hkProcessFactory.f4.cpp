// Functions of Havok/common/visualize/hkProcessFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x1419d0d90  Havok/common/visualize/hkProcessFactory.cpp:15
namespace ns_hkProcessFactory_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount);
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char m_section[0x28];
};



struct ProcessIdPair
{
    void* a;
    void* b;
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

// @f4 0x1419d0e20  Havok/common/visualize/hkProcessFactory.cpp:20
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
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
class hkCriticalSection {
public:
    ~hkCriticalSection() { DeleteCriticalSection(&m_section); }
    static void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCriticalSection)); }
    struct { uint64_t a, b, c, d, e; } m_section;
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

// @f4 0x1419d0ef0  Havok/common/visualize/hkProcessFactory.cpp:25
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

// @f4 0x1419d15e0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_expandBy {
namespace hkProcessFactory
{
    struct ProcessIdPair
    {
        hkStringPtr m_name;
        void* m_processCreationFunction;
        int m_tag;
    };
}
}   // namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_expandBy
template ns_hkArrayBase_hkProcessFactory_ProcessIdPair_expandBy::hkProcessFactory::ProcessIdPair* hkArrayBase<ns_hkArrayBase_hkProcessFactory_ProcessIdPair_expandBy::hkProcessFactory::ProcessIdPair>::_expandBy(hkMemoryAllocator&, int);

// @f4 0x1419d17a0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_expandBy {
class hkProcess;
class hkProcessFactory
{
public:
    struct ProcessIdPair
    {
        hkStringPtr m_name;
        hkProcess* (*m_processCreationFunction)(const void* contexts);
        int m_tag;
    };
};
}   // namespace ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_expandBy
template ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_expandBy::hkProcessFactory::ProcessIdPair* hkArray<ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_expandBy::hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator>::expandBy(int);
