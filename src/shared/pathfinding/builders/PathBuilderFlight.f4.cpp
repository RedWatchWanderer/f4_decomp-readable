// Functions of shared/pathfinding/builders/PathBuilderFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1407a10c0
namespace ns_PathBuilderFlight_ValidateFlightPathLocation {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* p) { _InterlockedIncrement(&p->uiRefCount); }
    template <class T> static void Release(T* p) { if (_InterlockedDecrement(&p->uiRefCount) == 0) delete p; }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pObject(rhs.pObject) { if (pObject) RefCountPolicy::Acquire(pObject); }
    ~BSTSmartPointer() { T* p = pObject; if (p) RefCountPolicy::Release(p); }
    T* operator->() const { return pObject; }
    T* pObject;
};

class IHeightQuery {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual bool GetHeight(const NiPoint3& arLocation, float afRadius, float* apHeight) const;
    virtual ~IHeightQuery();
    volatile long uiRefCount;   // 08
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void GetHeightQuery(BSTSmartPointer<IHeightQuery>& arspQuery) const;
    volatile long uiRefCount;   // 08
};

class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
};

class PathingRequest {
public:
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation Start;    // 10
};

class PathingRequestFly : public PathingRequest {
};

extern float real_ff7fffff;

namespace PathBuilderFlight {
bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
}

// src: PC_PDB_2019 0x1407a10c0
bool PathBuilderFlight::ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius) {
    float fnewHeight = real_ff7fffff;
    {
        BSTSmartPointer<BSPathingCell> spCell(arRequest.Start.GetCell());
        BSTSmartPointer<IHeightQuery> spQuery;
        spCell->GetHeightQuery(spQuery);
        spQuery->GetHeight(arLocation, afRadius, &fnewHeight);
    }
    fnewHeight += afRadius;
    if (fnewHeight > arLocation.z) {
        arLocation.z = fnewHeight;
        return true;
    }
    return false;
}
}   // namespace ns_PathBuilderFlight_ValidateFlightPathLocation

// @f4 0x1407a38e0
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight {
struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t PathingRequestFly_GetClassType();
bool PathBuilderFlight_BuildFlightPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFly_GetClassType()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = PathBuilderFlight_BuildFlightPath(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight

// @f4 0x1407a39b0
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_2 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t PathingRequestFlyAction_GetClassType();
bool PathBuilderFlight_BuildFlightActionPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_2(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyAction_GetClassType()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = PathBuilderFlight_BuildFlightActionPath(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_2

// @f4 0x1407a3a80
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_3 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t PathingRequestFlyHover_GetClassType();
bool PathBuilderFlight_BuildFlightHoverPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_3(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyHover_GetClassType()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = PathBuilderFlight_BuildFlightHoverPath(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_3

// @f4 0x1407a3b50
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_4 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t PathingRequestFlyLand_GetClassType();
bool PathBuilderFlight_BuildFlightLandPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_4(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyLand_GetClassType()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = PathBuilderFlight_BuildFlightLandPath(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_4

// @f4 0x1407a3c20
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_5 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t PathingRequestFlyOrbit_GetClassType();
bool PathBuilderFlight_BuildFlightOrbitPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_5(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyOrbit_GetClassType()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = PathBuilderFlight_BuildFlightOrbitPath(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_5

// @f4 0x1407a3cf0
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_6 {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);

struct SharedBlock {
    int32_t refCount;
};

struct SharedBlockRef {
    SharedBlock* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
    }

    ~SharedBlockRef()
    {
        SharedBlock* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct CountedObject {
    virtual ~CountedObject();
    virtual uint32_t GetTypeId();
    int32_t refCount;
};

struct CountedRef {
    CountedObject* object;
};

struct Handler {
    uint32_t field_00;
};

uint32_t PathingRequestFlyTakeOff_GetClassType();
bool PathBuilderFlight_BuildFlightTakeOffPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_6(Handler* handler, const CountedRef& request, SharedBlockRef source)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyTakeOff_GetClassType()) {
        CountedObject* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        handled = PathBuilderFlight_BuildFlightTakeOffPath(&copy, &source);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderFlight_6

// @f4 0x142bbe7a0
namespace ns_atexit_fFlightLandingSearchRadiusBaseDefault {
// src: PC_PDB_2019 0x142a66be0: fFlightLandingSearchRadiusBaseDefault. One definition, two functions: its dynamic initializer 0x142a66be0 and its atexit
// destructor 0x142bbe7a0.
SettingT<INISettingCollection> fFlightLandingSearchRadiusBaseDefault("fFlightLandingSearchRadiusBaseDefault:Pathfinding", 550.0f);
}   // namespace ns_atexit_fFlightLandingSearchRadiusBaseDefault
