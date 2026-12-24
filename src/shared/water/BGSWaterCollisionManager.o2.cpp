// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1407da040
namespace ns_BGSWaterCollisionManager_RefInWater_ctor {
struct hknpBodyId { unsigned int value; hknpBodyId() : value(0x7fffffff) {} };
template<int Size> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int capacity;
    union { void* heap; unsigned char local[Size]; } buffer;
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}
    unsigned int GetCapacity() const { return capacity & 0x7fffffff; }
    void* GetData() {return (capacity & 0x80000000) ? buffer.local : buffer.heap;}
};
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedArrayBase : BSTArrayBase {ConstructedArrayBase() {BSTArrayBase_ctor(this);}};
template<class T,int Count> class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T)*Count>, public ConstructedArrayBase
{
public:
    void push_back(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<sizeof(T)*Count> > allocator(this);
        unsigned int index=this->AddUninitialized(allocator,this->GetCapacity(),sizeof(T));
        if(index != 0xffffffff) new (static_cast<T*>(this->GetData())+index) T(value);
    }
};
template<int Bits,int GenerationBits> class BSUntypedPointerHandle {public: unsigned int value;};
template<class T,class Base> class BSPointerHandle : public Base {};
class TESObjectREFR;
class BGSWaterCollisionManager
{
public:
    class RefInWater
    {
        BSTSmallArray<hknpBodyId,1> BodyIdA;
        BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hRef;
        hknpBodyId CameraBodyId;
    public:
        RefInWater(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& ahRef,hknpBodyId aBodyId,bool aIsCamera);
    };
};
// src: PC_PDB_2019 0x1407da040
BGSWaterCollisionManager::RefInWater::RefInWater(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& ahRef,hknpBodyId aBodyId,bool aIsCamera) : hRef(ahRef), CameraBodyId(aIsCamera ? aBodyId : hknpBodyId()) { BodyIdA.push_back(aBodyId); }
}   // namespace ns_BGSWaterCollisionManager_RefInWater_ctor

// @f4 0x1407da100
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_dtor {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSWaterCollisionManager_RefInWaterPtrArray::BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_dtor

// @f4 0x1407da190
namespace ns_BGSWaterCollisionManager_RefInWater_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BGSWaterCollisionManager_RefInWater_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BGSWaterCollisionManager_RefInWater_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_dtor

// @f4 0x1407da1d0
namespace ns_hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual ~HavokAllocator();
    virtual void* Allocate(int32_t size);
};

struct MemoryRouter
{
    uint8_t routerState[0x58];
    HavokAllocator* heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void* hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager()
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t allocationSize = 0x28;
    return router->heap->Allocate(allocationSize);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager

// @f4 0x1407da200
namespace ns_hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager_2 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager_2

// @f4 0x1407da230
namespace ns_hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager_3 {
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager_3()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_BGSWaterCollisionManager_3

// @f4 0x1407da260
namespace ns_hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager

// @f4 0x1407da2a0
namespace ns_hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager_2 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager_2(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager_2

// @f4 0x1407da2e0
namespace ns_hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager_3 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager_3(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_BGSWaterCollisionManager_3

// @f4 0x1407da320
namespace ns_BGSWaterCollisionManager_AutoWater_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BGSWaterCollisionManager_AutoWater_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_operator_delete

// @f4 0x1407da420
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_88d50a50_operator_call {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_8;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned int u0;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	unsigned __int64 u0;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(unsigned __int64, unsigned int, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_88d50a50_operator_call(Object* apThis, Arg1* apArg1)
{
	BGSWaterCollisionManager_BGSWaterUpdateI_Remove(apThis->p0->u0, apArg1->u0, apThis->p0->p8->u0);
	return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_88d50a50_operator_call

// @f4 0x1407da460
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_BGSWaterCollisionManager {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfAutoWater; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfAutoWater(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_BGSWaterCollisionManager

// @f4 0x1407da4a0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_BGSWaterCollisionManager_2 {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkPlaceableWater; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkPlaceableWater(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_BGSWaterCollisionManager_2

// @f4 0x1407da4e0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_BGSWaterCollisionManager_3 {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkWaterfall; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkWaterfall(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_BGSWaterCollisionManager_3

// @f4 0x1407da520
namespace ns_BGSWaterCollisionManager_AutoWater_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSWaterCollisionManager_AutoWater_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSWaterCollisionManager_AutoWater_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSWaterCollisionManager_AutoWater_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_scalar_deleting_dtor

// @f4 0x1407da580
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_scalar_deleting_dtor {
// Forward declarations

struct BGSWaterCollisionManager_BGSWaterUpdateI { // src: PDB 1.10.155
    // BSIntrusiveRefCounted base (vtable pointer at offset 0)
};

extern void *MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void BGSWaterCollisionManager_BGSWaterUpdateI_dtor(BGSWaterCollisionManager_BGSWaterUpdateI *this_ptr);
void MemoryManager_UpdateInitState(void *a1, unsigned int *a2);
void MemoryManager_Deallocate(void *a1, void *a2, int a3);

BGSWaterCollisionManager_BGSWaterUpdateI *BGSWaterCollisionManager_BGSWaterUpdateI_scalar_deleting_dtor(
    BGSWaterCollisionManager_BGSWaterUpdateI *this_ptr, int flags)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_dtor(this_ptr);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this_ptr, 0);
    }
    return this_ptr;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_scalar_deleting_dtor

// @f4 0x1407da5e0
namespace ns_BGSWaterCollisionManager_RefInWater_scalar_deleting_dtor {
struct OwnedObject;

struct InnerArray
{
    uint32_t size;
    uint32_t unk04;
    void* data;
};

struct DataOwner
{
    uint32_t flags;
    uint32_t unk04;
    void* data;
    InnerArray array;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void BSTSmallArrayHeapAllocatorCore_Deallocate(DataOwner*);
void BSTArrayBase_dtor(InnerArray*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

DataOwner* BGSWaterCollisionManager_RefInWater_scalar_deleting_dtor(DataOwner* object, uint32_t flags)
{
    void* data = (object->flags & 0x80000000u) ? (void*)&object->data : object->data;
    if (data != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->array.size = 0;
    }
    BSTArrayBase_dtor(&object->array);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((uint64_t*)(reinterpret_cast<uint8_t*>(&MemoryManager_Instance_cbuffer)), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((uint64_t*)(reinterpret_cast<uint8_t*>(&MemoryManager_Instance_cbuffer)), (OwnedObject*)object, false);
    }

    return object;
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_scalar_deleting_dtor

// @f4 0x1407da660
namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class bhkPlaceableWater;

void BGSWaterCollisionManager_bhkPlaceableWater_dtor(bhkPlaceableWater* object);

// Placeable water collision object (BGSWaterCollisionManager::bhkPlaceableWater).
class bhkPlaceableWater
{
public:
    bhkPlaceableWater* BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
bhkPlaceableWater* bhkPlaceableWater::BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_dtor(uint32_t flags)
{
    BGSWaterCollisionManager_bhkPlaceableWater_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BGSWaterCollisionManager_bhkPlaceableWater_scalar_deleting_dtor

// @f4 0x1407da6c0
namespace ns_BGSWaterCollisionManager_bhkWaterfall_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSWaterCollisionManager_bhkWaterfall_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSWaterCollisionManager_bhkWaterfall_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSWaterCollisionManager_bhkWaterfall_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSWaterCollisionManager_bhkWaterfall_scalar_deleting_dtor

// @f4 0x1407da720
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Add

// @f4 0x1407da780
namespace ns_BGSWaterCollisionManager_RefInWater_AddIfNew {
template <uint32_t N>
class BSTSmallArrayHeapAllocator;

struct hknpBodyId
{
    uint32_t value;
};

uint32_t BSTArrayBase_AddUninitialized(void* arrayBase, void* functor, uint32_t capacity, uint32_t elemSize);

namespace BGSWaterCollisionManager {

struct RefInWater
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        uint32_t local[2];
        uint32_t* heap;
    } data;
    uint32_t size;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t cameraBodyId;

    uint32_t* GetData()
    {
        return (capacity & 0x80000000U) ? data.local : data.heap;
    }

    // src: PC_PDB_2019 0x1407da780
    bool AddIfNew(hknpBodyId aBodyId, bool aIsCamera);
};

bool RefInWater::AddIfNew(hknpBodyId aBodyId, bool aIsCamera)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        uint32_t* buf = (capacity & 0x80000000U) ? data.local : data.heap;
        if (buf[i] == aBodyId.value)
        {
            found = i;
        }
    }

    bool isNew = (found == 0xFFFFFFFF);
    if (isNew)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(reinterpret_cast<BSTSmallArrayHeapAllocator<4>*>(this));
        uint32_t idx = BSTArrayBase_AddUninitialized(&size, &functor, capacity & 0x7FFFFFFFU, sizeof(uint32_t));
        if (idx != 0xFFFFFFFF)
        {
            uint32_t* buf = (capacity & 0x80000000U) ? data.local : data.heap;
            uint32_t* slot = buf + idx;
            if (slot)
            {
                *slot = aBodyId.value;
            }
        }
        if (aIsCamera)
        {
            cameraBodyId = aBodyId.value;
        }
    }
    return isNew;
}

} // namespace BGSWaterCollisionManager
}   // namespace ns_BGSWaterCollisionManager_RefInWater_AddIfNew

// @f4 0x1407da870
namespace ns_BSTArray_AddUninitialized_BGSWaterCollisionManager {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSWaterCollisionManager_RefInWaterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSWaterCollisionManager_RefInWater*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSWaterCollisionManager

// @f4 0x1407da8b0
namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Clear {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSWaterCollisionManager_RefInWaterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSWaterCollisionManager_RefInWater_BSTArrayHeapAllocator_Clear

// @f4 0x1407da8e0
namespace ns_BGSWaterCollisionManager_RefInWater_ContainsBody {
struct hknpBodyId
{
    uint32_t value;
};

namespace BGSWaterCollisionManager
{
    class RefInWater
    {
    public:
        bool ContainsBody(hknpBodyId aBodyId) const;

        uint32_t capacity;          // 0x00 (top bit: inline storage in use)
        char pad04[4];
        union
        {
            hknpBodyId* heapData;   // 0x08
            hknpBodyId inlineData[1];
        };
        uint32_t size;              // 0x10
    };
}

// src: PC_PDB_2019 0x1407da8e0
bool BGSWaterCollisionManager::RefInWater::ContainsBody(hknpBodyId aBodyId) const
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i)
    {
        if (((capacity & 0x80000000) ? inlineData : heapData)[i].value == aBodyId.value)
            found = i;
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_ContainsBody

// @f4 0x1407da990
namespace ns_BSTScatterTableBase_GetAtImpl_hknpBodyId_hknpBodyId {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_hknpBodyId_hknpBodyId(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_hknpBodyId_hknpBodyId

// @f4 0x1407daa20
namespace ns_BSTSetBase_GetIsElement_hknpBodyId {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_hknpBodyId

// @f4 0x1407daae0
namespace ns_BSTArray_MoveItems_BGSWaterCollisionManager {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSWaterCollisionManager_RefInWaterPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSWaterCollisionManager_RefInWater*));
}
}   // namespace ns_BSTArray_MoveItems_BGSWaterCollisionManager

// @f4 0x1407dabb0
namespace ns_BSTScatterTableKernel_Remove_BGSWaterCollisionManager {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BGSWaterCollisionManager(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(table, entries, count, key, &removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSWaterCollisionManager

// @f4 0x1407dabd0
namespace ns_BGSWaterCollisionManager_RefInWater_Remove {
// src: PC_PDB_2019 0x1407dabd0

struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int v) : hkHandle(v) {}
    hknpBodyId(const hkHandle& o) : hkHandle(o) {}
};

template <class T, class Handle>
class BSPointerHandle {
public:
    unsigned int bits;
};

class TESObjectREFR;
template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle;

template <uint32_t NBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    };

    __forceinline void* Data() const {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T* QData() { return (T*)Allocator::Data(); }
    __forceinline const T* QData() const { return (const T*)Allocator::Data(); }

    __forceinline uint32_t Find(const T& val) const {
        uint32_t found = (uint32_t)-1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && found == (uint32_t)-1; ++i) {
            if (QData()[i] == val) {
                found = i;
            }
        }
        return found;
    }

    __forceinline void RemoveFast(uint32_t index, uint32_t count = 1) {
        uint32_t tail = size - index - count;
        uint32_t moveCount = (tail < count) ? tail : count;
        uint32_t srcIndex = size - moveCount;
        MoveItems(QData(), index, srcIndex, moveCount, sizeof(T));
        size -= count;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

namespace BGSWaterCollisionManager {
class RefInWater {
public:
    BSTSmallArray<hknpBodyId, 1> BodyIdA;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    hknpBodyId CameraBodyId;

    unsigned int Remove(hknpBodyId aBodyId);
};
}

unsigned int BGSWaterCollisionManager::RefInWater::Remove(hknpBodyId aBodyId) {
    uint32_t idx = BodyIdA.Find(aBodyId);
    if (idx != (uint32_t)-1) {
        BodyIdA.RemoveFast(idx, 1);
        if (aBodyId == CameraBodyId) {
            CameraBodyId = hknpBodyId::invalid();
        }
    }
    return BodyIdA.QSize();
}
}   // namespace ns_BGSWaterCollisionManager_RefInWater_Remove

// @f4 0x1407daca0
namespace ns_BSTSetBase_RemoveElement_hknpBodyId {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_hknpBodyId(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_hknpBodyId

// @f4 0x1407dacf0
namespace ns_BSTArray_RemoveFast_BGSWaterCollisionManager {
void BSTArray_RemoveFast_BGSWaterCollisionManager(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BGSWaterCollisionManager

// @f4 0x1407dad50
namespace ns_BSTScatterTableBase_RemoveImpl_hknpBodyId {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_hknpBodyId(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_hknpBodyId
