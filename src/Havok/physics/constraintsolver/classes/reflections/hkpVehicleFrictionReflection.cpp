// Functions of Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141dfebf0
namespace ns_cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription()
{
}
}   // namespace ns_cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription

// @f4 0x141dfec00
namespace ns_finishLoadedObjecthkpVehicleFrictionDescription {
extern void* hkpVehicleFrictionDescription_vftable[]; // ??_7hkpVehicleFrictionDescription@@6B@

// src: RTTI (hkpVehicleFrictionDescription, finished in place after loading: only the vtable is set)
struct LocalHkpVehicleFrictionDescription
{
    void** vtable;
};

void finishLoadedObjecthkpVehicleFrictionDescription(LocalHkpVehicleFrictionDescription* object)
{
    if (object)
        object->vtable = hkpVehicleFrictionDescription_vftable;
}
}   // namespace ns_finishLoadedObjecthkpVehicleFrictionDescription

// @f4 0x141dfec20
namespace ns_cleanupLoadedObjecthkpVehicleFrictionDescription {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkpVehicleFrictionDescription();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthkpVehicleFrictionDescription()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthkpVehicleFrictionDescription

// @f4 0x141dfec30
namespace ns_getVtablehkpVehicleFrictionDescription {
// src: reasoned name

extern unsigned char hkpVehicleFrictionDescription_vftable[];

void* getVtablehkpVehicleFrictionDescription()
{
    return hkpVehicleFrictionDescription_vftable;
}
}   // namespace ns_getVtablehkpVehicleFrictionDescription

// @f4 0x141dfec40
namespace ns_finishLoadedObjecthkpVehicleFrictionStatusAxisStatus {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpVehicleFrictionStatusAxisStatus()
{
}
}   // namespace ns_finishLoadedObjecthkpVehicleFrictionStatusAxisStatus

// @f4 0x141dfec50
namespace ns_cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus()
{
}
}   // namespace ns_cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus

// @f4 0x141dfec60
namespace ns_finishLoadedObjecthkpVehicleFrictionStatus {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpVehicleFrictionStatus()
{
}
}   // namespace ns_finishLoadedObjecthkpVehicleFrictionStatus

// @f4 0x141dfec70
namespace ns_cleanupLoadedObjecthkpVehicleFrictionStatus {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionStatus()
{
}
}   // namespace ns_cleanupLoadedObjecthkpVehicleFrictionStatus

// @f4 0x141dfec80
namespace ns_hkpVehicleFrictionStatus_AxisStatus_ctor_hkFinishLoadedObjectFlag {
// Returns its argument unchanged.
void* hkpVehicleFrictionStatus_AxisStatus_ctor_hkFinishLoadedObjectFlag(void* object)
{
    return object;
}
}   // namespace ns_hkpVehicleFrictionStatus_AxisStatus_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfec90
namespace ns_hkpVehicleFrictionStatus_AxisStatus_ctor_hkpVehicleFrictionReflection {
void* hkpVehicleFrictionStatus_AxisStatus_ctor_hkpVehicleFrictionReflection(void* value)
{
    return value;
}
}   // namespace ns_hkpVehicleFrictionStatus_AxisStatus_ctor_hkpVehicleFrictionReflection

// @f4 0x141dfeca0
namespace ns_hkpVehicleFrictionDescription_ctor {
struct DispatchObject { const void* dispatch; };
extern const char hkpVehicleFrictionDescription_vftable[];

DispatchObject* hkpVehicleFrictionDescription_ctor(DispatchObject* self)
{
    self->dispatch = hkpVehicleFrictionDescription_vftable;
    return self;
}
}   // namespace ns_hkpVehicleFrictionDescription_ctor

// @f4 0x141dfecb0
namespace ns_hkpVehicleFrictionStatus_ctor {
void* hkpVehicleFrictionStatus_ctor(void* value)
{
    return value;
}
}   // namespace ns_hkpVehicleFrictionStatus_ctor

// @f4 0x141dfecc0
namespace ns_hkpVehicleFrictionDescription_dtor {
extern void* hkBaseObject_vftable[];

void hkpVehicleFrictionDescription_dtor(void** apObject)
{
	*apObject = hkBaseObject_vftable;
}
}   // namespace ns_hkpVehicleFrictionDescription_dtor

// @f4 0x141dfecd0
namespace ns_hkpVehicleFrictionStatus_AxisStatus_operator_new {
void* hkpVehicleFrictionStatus_AxisStatus_operator_new(const void* context, void* value)
{
    return value;
}
}   // namespace ns_hkpVehicleFrictionStatus_AxisStatus_operator_new

// @f4 0x141dfece0
namespace ns_hkpVehicleFrictionDescription_operator_new {
// Returns its second argument unchanged.
void* hkpVehicleFrictionDescription_operator_new(void* object, void* value)
{
    return value;
}
}   // namespace ns_hkpVehicleFrictionDescription_operator_new

// @f4 0x141dfecf0
namespace ns_hkpVehicleFrictionStatus_operator_new {
void* hkpVehicleFrictionStatus_operator_new(const void* context, void* value)
{
    return value;
}
}   // namespace ns_hkpVehicleFrictionStatus_operator_new

// @f4 0x141dfed00
namespace ns_hkpVehicleFrictionDescription_operator_delete {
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
void hkpVehicleFrictionDescription_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkpVehicleFrictionDescription_operator_delete

// @f4 0x141dfed50
namespace ns_hkpVehicleFrictionDescription_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpVehicleFrictionDescription_scalar_deleting_dtor

// @f4 0x142b0d210
namespace ns_init_hkpVehicleFrictionDescriptionAxisDescriptionClass {
extern unsigned char hkpVehicleFrictionDescription_AxisDescriptionClass_Members[];
extern unsigned char hkpVehicleFrictionDescriptionAxisDescriptionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionDescriptionAxisDescriptionClass()
{
    hkClass_ctor(hkpVehicleFrictionDescriptionAxisDescriptionClass, "hkpVehicleFrictionDescriptionAxisDescription", 0, 100, 0, 0, 0, 0, hkpVehicleFrictionDescription_AxisDescriptionClass_Members, 10, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpVehicleFrictionDescriptionAxisDescriptionClass

// @f4 0x142b0d270
namespace ns_init_hkpVehicleFrictionDescriptionClass {
class hkClass;
class hkClassMember;

extern hkClass hkpVehicleFrictionDescriptionClass;                 // hkpVehicleFrictionDescription's class
extern hkClass hkReferencedObjectClass_2;                 // its parent class
extern const hkClassMember hkpVehicleFrictionDescriptionClass_Members[];   // its declared members
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkpVehicleFrictionDescription" (dynamic initializer of the class's reflection data)
void InitHkpVehicleFrictionDescriptionClass()
{
    hkClass_ctor(&hkpVehicleFrictionDescriptionClass, "hkpVehicleFrictionDescription", &hkReferencedObjectClass_2, 0xe0, nullptr, 0, nullptr, 0,
                  hkpVehicleFrictionDescriptionClass_Members, 3, nullptr, nullptr, 0, 1);
}
}   // namespace ns_init_hkpVehicleFrictionDescriptionClass

// @f4 0x142b0d2e0
namespace ns_init_hkpVehicleFrictionDescriptionTypeInfo {
extern const void* hkpVehicleFrictionDescriptionTypeInfo;
extern const void* hkpVehicleFrictionDescriptionTypeInfo_m_scopedName;
extern void (*hkpVehicleFrictionDescriptionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpVehicleFrictionDescriptionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpVehicleFrictionDescriptionTypeInfo_m_vtable;
extern unsigned __int64 hkpVehicleFrictionDescriptionTypeInfo_m_size;
extern char str_hkpVehicleFrictionDescription[];
extern char str_hkpVehicleFrictionDescription_2[];
void* getVtablehkpVehicleFrictionDescription();
void finishLoadedObjecthkpVehicleFrictionDescription();
void cleanupLoadedObjecthkpVehicleFrictionDescription();

void init_hkpVehicleFrictionDescriptionTypeInfo()
{
	void* pResult = getVtablehkpVehicleFrictionDescription();
	hkpVehicleFrictionDescriptionTypeInfo = str_hkpVehicleFrictionDescription;
	hkpVehicleFrictionDescriptionTypeInfo_m_scopedName = str_hkpVehicleFrictionDescription_2;
	hkpVehicleFrictionDescriptionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpVehicleFrictionDescription;
	hkpVehicleFrictionDescriptionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpVehicleFrictionDescription;
	hkpVehicleFrictionDescriptionTypeInfo_m_vtable = pResult;
	hkpVehicleFrictionDescriptionTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkpVehicleFrictionDescriptionTypeInfo

// @f4 0x142b0d340
namespace ns_init_hkpVehicleFrictionStatusAxisStatusClass {
extern unsigned char hkpVehicleFrictionStatus_AxisStatusClass_Members[];
extern unsigned char hkpVehicleFrictionStatusAxisStatusClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionStatusAxisStatusClass()
{
    hkClass_ctor(hkpVehicleFrictionStatusAxisStatusClass, "hkpVehicleFrictionStatusAxisStatus", 0, 36, 0, 0, 0, 0, hkpVehicleFrictionStatus_AxisStatusClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpVehicleFrictionStatusAxisStatusClass

// @f4 0x142b0d3a0
namespace ns_init_hkpVehicleFrictionStatusClass {
extern unsigned char hkpVehicleFrictionStatusClass_Members[];
extern unsigned char hkpVehicleFrictionStatusClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionStatusClass()
{
    hkClass_ctor(hkpVehicleFrictionStatusClass, "hkpVehicleFrictionStatus", 0, 72, 0, 0, 0, 0, hkpVehicleFrictionStatusClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpVehicleFrictionStatusClass
