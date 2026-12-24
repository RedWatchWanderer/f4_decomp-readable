// Functions of Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141f72310
namespace ns_BSRagdollContactListenerModifier_update {
class hkbEvent
{
public:
    int m_id;        // 0x00
    void* m_payload; // 0x08
    void* m_sender;  // 0x10
};

template <class T>
struct hkQueue
{
    void enqueue(const T& element);
};

struct hkbCharacter
{
    uint8_t unk00[0xb8];
    hkQueue<hkbEvent>* m_eventQueue; // 0xb8
};

struct hkbSymbolIdMap
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual int getExternal(int id); // 0x20
};

struct hkbBehaviorGraph
{
    uint8_t unk00[0xf0];
    hkbSymbolIdMap* m_eventIdMap; // 0xf0
};

struct hkbContext
{
    hkbCharacter* m_character;        // 0x00
    hkbBehaviorGraph* m_rootBehavior; // 0x08
    hkbBehaviorGraph* m_behavior;     // 0x10
    uint8_t unk18[8];
    hkQueue<hkbEvent>* m_eventQueue;  // 0x20
};

struct hkbEventProperty
{
    int m_id;        // 0x58
    void* m_payload; // 0x60
};

// src: PC_PDB_2019 0x141f72310
class BSRagdollContactListenerModifier
{
public:
    virtual void update(const hkbContext& arContext, float);

    uint8_t unk08[0x50];             // hkbModifier base
    hkbEventProperty m_contactEvent; // 0x58
    uint8_t unk68[8];                // m_bones
    hkBool m_throwEvent;             // 0x70
};

void BSRagdollContactListenerModifier::update(const hkbContext& arContext, float)
{
    int m_id;
    hkQueue<hkbEvent>* m_eventQueue;
    hkbSymbolIdMap* m_pntr;
    void* m_payload;
    hkbEvent element;

    if (m_throwEvent && (m_id = m_contactEvent.m_id) != -1)
    {
        m_eventQueue = arContext.m_eventQueue;
        m_pntr = arContext.m_behavior->m_eventIdMap;
        if (m_eventQueue == nullptr)
            m_eventQueue = arContext.m_character->m_eventQueue;
        m_payload = m_contactEvent.m_payload;
        element.m_id = m_id;
        element.m_sender = this;
        element.m_payload = m_payload;
        if (m_pntr != nullptr)
            element.m_id = m_pntr->getExternal(m_id);
        m_eventQueue->enqueue(element);
        m_throwEvent = false;
    }
    else
    {
        m_throwEvent = false;
    }
}
}   // namespace ns_BSRagdollContactListenerModifier_update

// @f4 0x141f72590
namespace ns_BSRagdollContactListenerModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSRagdollContactListenerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSRagdollContactListenerModifier_operator_new

// @f4 0x141f725c0
namespace ns_BSRagdollContactListenerModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSRagdollContactListenerModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSRagdollContactListenerModifier_operator_delete

// @f4 0x141f72610
namespace ns_BSRagdollContactListenerModifier_scalar_deleting_dtor {
void BSRagdollContactListenerModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSRagdollContactListenerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSRagdollContactListenerModifier(void* object, uint32_t flags) {
    BSRagdollContactListenerModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSRagdollContactListenerModifier_scalar_deleting_dtor
