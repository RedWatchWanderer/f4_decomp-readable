// Functions of Havok/cloth/cloth/classes/reflections/hclSimpleWindActionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e01110
namespace ns_finishLoadedObjecthclSimpleWindAction {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hclSimpleWindAction_vftable;

void finishLoadedObjecthclSimpleWindAction(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hclSimpleWindAction_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthclSimpleWindAction

// @f4 0x141e01130
namespace ns_cleanupLoadedObjecthclSimpleWindAction {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimpleWindAction(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclSimpleWindAction

// @f4 0x141e01140
namespace ns_getVtablehclSimpleWindAction {
// src: reasoned name

extern unsigned char hclSimpleWindAction_vftable[];

void* getVtablehclSimpleWindAction()
{
    return hclSimpleWindAction_vftable;
}
}   // namespace ns_getVtablehclSimpleWindAction

// @f4 0x141e01150
namespace ns_hclAction_ctor_hkFinishLoadedObjectFlag {
struct DispatchObject { const void* dispatch; };
extern const char hclAction_vftable[];

DispatchObject* hclAction_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = hclAction_vftable;
    return self;
}
}   // namespace ns_hclAction_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e01160
namespace ns_hclSimpleWindAction_ctor_hkFinishLoadedObjectFlag {
struct DispatchObject { const void* dispatch; };
extern const char hclSimpleWindAction_vftable[];

DispatchObject* hclSimpleWindAction_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = hclSimpleWindAction_vftable;
    return self;
}
}   // namespace ns_hclSimpleWindAction_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e01170
namespace ns_hclSimpleWindAction_operator_new_hclSimpleWindActionReflection {
void* hclSimpleWindAction_operator_new_hclSimpleWindActionReflection(const void* context, void* value)
{
    return value;
}
}   // namespace ns_hclSimpleWindAction_operator_new_hclSimpleWindActionReflection

// @f4 0x141e01180
namespace ns_hclAction_operator_delete {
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
void hclAction_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclAction_operator_delete

// @f4 0x141e011d0
namespace ns_hclAction_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclAction_scalar_deleting_dtor

// @f4 0x141e01230
namespace ns_hclSimpleWindAction_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimpleWindAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimpleWindAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 80 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclSimpleWindAction_scalar_deleting_dtor

// @f4 0x142b0e4f0
namespace ns_init_hclSimpleWindActionClass {
extern unsigned char hclSimpleWindAction_Members[];
extern unsigned char hclActionClass[];
extern unsigned char hclSimpleWindActionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleWindActionClass()
{
    hkClass_ctor(hclSimpleWindActionClass, "hclSimpleWindAction", hclActionClass, 80, 0, 0, 0, 0, hclSimpleWindAction_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hclSimpleWindActionClass

// @f4 0x142b0e560
namespace ns_init_hclSimpleWindActionTypeInfo {
extern const void* hclSimpleWindActionTypeInfo;
extern const void* hclSimpleWindActionTypeInfo_m_scopedName;
extern void (*hclSimpleWindActionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclSimpleWindActionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclSimpleWindActionTypeInfo_m_vtable;
extern unsigned __int64 hclSimpleWindActionTypeInfo_m_size;
extern char str_hclSimpleWindAction[];
extern char str_hclSimpleWindAction_2[];
void* getVtablehclSimpleWindAction();
void finishLoadedObjecthclSimpleWindAction();
void cleanupLoadedObjecthclSimpleWindAction();

void init_hclSimpleWindActionTypeInfo()
{
	void* pResult = getVtablehclSimpleWindAction();
	hclSimpleWindActionTypeInfo = str_hclSimpleWindAction;
	hclSimpleWindActionTypeInfo_m_scopedName = str_hclSimpleWindAction_2;
	hclSimpleWindActionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSimpleWindAction;
	hclSimpleWindActionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSimpleWindAction;
	hclSimpleWindActionTypeInfo_m_vtable = pResult;
	hclSimpleWindActionTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hclSimpleWindActionTypeInfo
