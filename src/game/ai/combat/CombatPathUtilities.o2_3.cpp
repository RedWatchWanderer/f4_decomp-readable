// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <float.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <type_traits>

// @f4 0x14121f7a0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_73 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_130(void* memory);  // CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_130(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_73

// @f4 0x14121f7f0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_74 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_void_CombatPathUtilities(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1e8, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_void_CombatPathUtilities(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_74

// @f4 0x14121f840
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_75 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_void_CombatBehaviorCloseMovement(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x198, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_void_CombatBehaviorCloseMovement(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_75

// @f4 0x14121f890
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_76 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() : path(0) {}
    virtual ~CombatPathController();

    void* path;
};

// Moves a combat actor toward its target.  src: RTTI (vtable name); layout src: reasoned
class CombatApproachTargetPathController : public CombatPathController {
public:
    CombatApproachTargetPathController()
    {
    }
    ~CombatApproachTargetPathController();

    Counter state;
    uint8_t unknown1c[0x10];
    FloatRange distance;
    Counter count;
};

// Allocates and constructs a new CombatApproachTargetPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x38, 0, false);  // sizeof(CombatApproachTargetPathController)
    return memory ? new (memory) CombatApproachTargetPathController : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_76

// @f4 0x14121f920
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_77 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;


extern long NiRefObject_ms_uiObjects;
void MemoryManager_UpdateInitState(void* manager, int* state);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() : v10(0) {}
    void* v10;
    virtual ~CombatObjectBase() throw();
};

struct Follow
{
    Follow() throw() : v18(0), minA(-3.402823466e+38f), minB(-3.402823466e+38f), v28(0), v30(0) {}
    uint32_t v18;
    uint32_t pad1c;
    float minA;
    float minB;
    void* v28;
    uint32_t v30;
};

// src: RTTI (vtable ??_7CombatFollowTargetPathController@@6B@)
class CombatFollowTargetPathController : public CombatObjectBase
{
public:
    CombatFollowTargetPathController() {}
    virtual ~CombatFollowTargetPathController() throw();

    Follow f;
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x38, 0, false);
    return memory ? new (memory) CombatFollowTargetPathController() : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_77

// @f4 0x14121f9b0
namespace ns_BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// Smooths the path of a combat actor.  src: RTTI (vtable name); layout src: reasoned
class CombatPathingTweener : public CombatObjectBase {
public:
    CombatPathingTweener()
    {
    }
    ~CombatPathingTweener();

    Counter state;
    uint8_t unknown14[0x1c];
};

// Allocates and constructs a new CombatPathingTweener.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(CombatPathingTweener)
    return memory ? new (memory) CombatPathingTweener : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Create

// @f4 0x14121fa20
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathUtilities {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathUtilities(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathUtilities(this, arg1);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathUtilities(this, arg1);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathUtilities

// @f4 0x14121fa30
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_21;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities
{
    void* vtbl;
    Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities* owner;
};

struct Search_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathUtilities(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities* builder, Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities** owner);
Search_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities* CombatNavmeshSearchT_ctor_CombatPathUtilities_2(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities* builder, Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities** owner);

Search_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities* CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x250, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathUtilities_2(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            Search_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities* search = (Search_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x258, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathUtilities(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_21;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathUtilities

// @f4 0x1412202b0
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* CombatPathingRequestMultiGoal_ctor(void*);

struct Ref
{
    virtual void Release(int);
    long m8;
};

struct Object
{
    Ref* m0;
};

void* CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(Object* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1a0, 0, 0);
    Ref* req = (Ref*)mem;
    if (mem != 0)
    {
        req = (Ref*)CombatPathingRequestMultiGoal_ctor(mem);
    }
    Ref* old = apArg1->m0;
    if (req != old)
    {
        if (req != 0)
        {
            _InterlockedIncrement(&req->m8);
        }
        apArg1->m0 = req;
        if (old != 0)
        {
            if (_InterlockedDecrement(&old->m8) == 0)
            {
                old->Release(1);
            }
            return apArg1->m0;
        }
        return req;
    }
    return old;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest

// @f4 0x141220340
namespace ns_CombatPathRequest_CombatPathingRequestStandard_CreateRequest {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* CombatPathingRequestStandard_vftable[];

void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, unsigned int, bool) throw();
void CombatPathingRequest_ctor(void*) throw();

static inline void* AllocMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

struct CombatPathingRequest {
    virtual ~CombatPathingRequest() {}
    long refCount;
};

struct CombatPathingRequestStandard : CombatPathingRequest {
};

struct SmartPtr {
    CombatPathingRequest* ptr;

    SmartPtr& operator=(CombatPathingRequest* rhs)
    {
        CombatPathingRequest* old = ptr;
        if (rhs != old)
        {
            if (rhs)
            {
                _InterlockedIncrement(&rhs->refCount);
            }
            ptr = rhs;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct CombatPathRequest {
    SmartPtr spRequest;

    CombatPathingRequestStandard* CombatPathRequest_CombatPathingRequestStandard_CreateRequest();
};

CombatPathingRequestStandard* CombatPathRequest::CombatPathRequest_CombatPathingRequestStandard_CreateRequest()
{
    CombatPathingRequestStandard* req = (CombatPathingRequestStandard*)AllocMemory(0x168);
    if (req)
    {
        CombatPathingRequest_ctor(req);
        ((void**)req)[0] = CombatPathingRequestStandard_vftable;
    }
    else
    {
        req = nullptr;
    }
    spRequest = req;
    return (CombatPathingRequestStandard*)spRequest.ptr;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_CreateRequest

// @f4 0x141220400
namespace ns_CombatPathRequestAdapter_PathingRequestFly_CreateRequest {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Reference-counted object; the last reference deletes it.
struct NiRefObject
{
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    long refCount;  // 0x08
};

struct InnerObject;
struct OuterObject : NiRefObject
{
};

InnerObject* PathingRequestFly_ctor_void(void* memory);
OuterObject* CombatPathingRequestAdapter_ctor(void* memory, InnerObject* inner);

// Creates an inner object on the game heap.
inline InnerObject* CreateInner()
{
    void* memory = GameHeapAlloc(0x160);
    return memory ? PathingRequestFly_ctor_void(memory) : 0;
}

// Smart pointer to an outer object.
struct OuterObjectPtr
{
    OuterObject* object;

    OuterObjectPtr& operator=(OuterObject* other)
    {
        OuterObject* old = object;
        if (other != old)
        {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    OuterObject* CombatPathRequestAdapter_PathingRequestFly_CreateRequest();
};

// Creates a new outer object around a new inner object, stores it here and returns it.
OuterObject* OuterObjectPtr::CombatPathRequestAdapter_PathingRequestFly_CreateRequest()
{
    void* memory = GameHeapAlloc(0x170);
    *this = memory ? CombatPathingRequestAdapter_ctor(memory, CreateInner()) : 0;
    return object;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFly_CreateRequest

// @f4 0x1412204f0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest {
struct Object;
struct Object3;

struct Object
{
    Object3* m0;
};

struct Object3
{
    virtual void* vf0(int);
    int m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PathingRequestFlyAction_ctor_void(void*);
void* CombatPathingRequestAdapter_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

static inline void* alloc_fly_action()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* request = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x198, 0, 0);
    if (request != 0)
    {
        return PathingRequestFlyAction_ctor_void(request);
    }
    return request;
}

void* CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(Object* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* adapter = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x170, 0, 0);
    void* result;
    if (adapter != 0)
    {
        result = CombatPathingRequestAdapter_ctor(adapter, alloc_fly_action());
    }
    else
    {
        result = adapter;
    }
    Object3* oldPtr = apArg1->m0;
    if (result != oldPtr)
    {
        if (result != 0)
        {
            _InterlockedIncrement((long*)&((Object3*)result)->m8);
        }
        apArg1->m0 = (Object3*)result;
        if (oldPtr != 0)
        {
            if (_InterlockedDecrement((long*)&oldPtr->m8) == 0)
            {
                oldPtr->vf0(1);
            }
            return apArg1->m0;
        }
        return result;
    }
    return oldPtr;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest

// @f4 0x1412205e0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class Object
{
public:
    virtual ~Object();

    volatile long refCount;     // 0x08
};

struct Inner;

Inner* PathingRequestFlyHover_ctor_void(void* memory) throw();
Object* CombatPathingRequestAdapter_ctor(void* memory, Inner* inner) throw();

inline Inner* NewInner()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* innerMemory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x188, 0, false);
    return innerMemory ? PathingRequestFlyHover_ctor_void(innerMemory) : 0;
}

Object* CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(Object** slot)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x170, 0, false);
    Object* object = memory ? CombatPathingRequestAdapter_ctor(memory, NewInner()) : 0;
    Object* old = *slot;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        *slot = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *slot;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest

// @f4 0x1412207c0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

static inline void* Allocate_1412207c0(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

class Payload;

class Node
{
public:
    virtual void* Delete(uint32_t flags);   // 0x00
    volatile long refCount;                 // 0x08
};

Payload* PathingRequestFlyOrbit_ctor_void(void* memory) throw();
Node* CombatPathingRequestAdapter_ctor(void* memory, Payload* payload) throw();

static inline Node* Create(void* memory)
{
    void* payloadMemory = Allocate_1412207c0(0x168);
    Payload* payload = payloadMemory ? PathingRequestFlyOrbit_ctor_void(payloadMemory) : 0;
    return CombatPathingRequestAdapter_ctor(memory, payload);
}

Node* CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(Node** slot)
{
    void* memory = Allocate_1412207c0(0x170);
    Node* node = memory ? Create(memory) : 0;
    Node* old = *slot;
    if (node != old)
    {
        if (node)
            _InterlockedIncrement(&node->refCount);
        *slot = node;
        if (!old)
            return node;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->Delete(1);
        return *slot;
    }
    return old;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest

// @f4 0x1412208b0
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathUtilities {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct _1412208b0_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _1412208b0_Ref* __fastcall CombatPathingRequestGeneric_ctor_CombatPathUtilities(void* mem, void* a, void* b);

struct _1412208b0_Ptr {
    _1412208b0_Ref* p;
    void operator=(_1412208b0_Ref* rhs) {
        _1412208b0_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _1412208b0_Obj {
    _1412208b0_Ptr ptr;
    uint8_t pad8[0x68];
    uint8_t end40[8];

    // src: reasoned name
    _1412208b0_Ref* __fastcall InitPtr();
};

_1412208b0_Ref* __fastcall _1412208b0_Obj::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1e8, 0, false);
    _1412208b0_Ref* res = mem ? CombatPathingRequestGeneric_ctor_CombatPathUtilities(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathUtilities

// @f4 0x141220940
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities {
struct Object;

struct Object
{
    uint8_t pad0[0x118];
    unsigned char m8; // +0x8
};

void CombatPathRequestGeneric_CreateRequest_CombatPathUtilities(void*);

void CombatPathT_CreateRequest_CombatPathUtilities(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathUtilities(&apArg1->m8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities

// @f4 0x141220950
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_2(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_2

// @f4 0x141220960
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_3 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_3(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_3

// @f4 0x141220970
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_4(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m108);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_4

// @f4 0x141220980
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_5 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_5(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_5

// @f4 0x141220990
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_6 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_6(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_6

// @f4 0x1412209a0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_7 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_7(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_7

// @f4 0x1412209b0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_8 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_8(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_8

// @f4 0x1412209c0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_9 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_9(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m120);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_9

// @f4 0x1412209d0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_10 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_10(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_10

// @f4 0x1412209e0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_11 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_11(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_11

// @f4 0x1412209f0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_12 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_12(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_12

// @f4 0x141220a00
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_13 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_13(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_13

// @f4 0x141220a10
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_14 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_14(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m108);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_14

// @f4 0x141220a20
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_15 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_15(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_15

// @f4 0x141220a30
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_16 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_16(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_16

// @f4 0x141220a40
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_17 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_17(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m120);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_17

// @f4 0x141220a50
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_18 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathUtilities(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_18(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathUtilities(&apArg1->me0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_18

// @f4 0x141220a60
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_19 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_19(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_19

// @f4 0x141220a70
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_20 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_20(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_20

// @f4 0x141220a80
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_21 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_21(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_21

// @f4 0x141220a90
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_22 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_22(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_22

// @f4 0x141220aa0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_23 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_23(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_23

// @f4 0x141220ab0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_24 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_24(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_24

// @f4 0x141220ac0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_25 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_25(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_25

// @f4 0x141220ad0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_26 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_26(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->me8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_26

// @f4 0x141220ae0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_27 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_27(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_27

// @f4 0x141220af0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_28 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_28(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_28

// @f4 0x141220b00
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_29 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_29(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_29

// @f4 0x141220b10
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_30 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_30(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_30

// @f4 0x141220b20
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_31 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_31(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_31

// @f4 0x141220b30
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_32 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_32(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_32

// @f4 0x141220b40
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_33 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_33(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_33

// @f4 0x141220b50
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_34 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_34(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->me8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_34

// @f4 0x141220b60
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_35 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathUtilities(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_35(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathUtilities(&apArg1->mc0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_35

// @f4 0x141220b70
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_36 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_36(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_36

// @f4 0x141220b80
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_37 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_37(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_37

// @f4 0x141220b90
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_38 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_38(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->mb0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_38

// @f4 0x141220ba0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_39 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_39(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_39

// @f4 0x141220bb0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_40 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_40(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_40

// @f4 0x141220bc0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_41 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_41(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_41

// @f4 0x141220bd0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_42 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_42(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_42

// @f4 0x141220be0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_43 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_43(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->mc8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_43

// @f4 0x141220bf0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_44 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_44(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_44

// @f4 0x141220c00
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_45 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_45(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_45

// @f4 0x141220c10
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_46 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_46(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_46

// @f4 0x141220c20
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_47 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_47(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_47

// @f4 0x141220c30
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_48 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_48(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->mb0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_48

// @f4 0x141220c40
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_49 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_49(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_49

// @f4 0x141220c50
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_50 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_50(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_50

// @f4 0x141220c60
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_51 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_51(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->mc8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_51

// @f4 0x141220c70
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_52 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};

void CombatPathRequestGeneric_CreateRequest_CombatPathUtilities(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_52(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathUtilities(&apArg1->m88);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_52

// @f4 0x141220c80
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_53 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_53(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_53

// @f4 0x141220c90
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_54 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_54(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_54

// @f4 0x141220ca0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_55 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestAdapter_PathingRequestFly_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_55(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFly_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_55

// @f4 0x141220cb0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_56 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_56(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyAction_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_56

// @f4 0x141220cc0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_57 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_57(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyHover_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_57

// @f4 0x141220cd0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_58 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_58(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyLand_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_58

// @f4 0x141220ce0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_59 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_59(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_59

// @f4 0x141220cf0
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_60 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_60(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m90);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_60

// @f4 0x141220d00
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_61 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_61(Object* apArg1)
{
    CombatPathRequestAdapter_PathingRequestFlyOrbit_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_61

// @f4 0x141220d10
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_62 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_62(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_62

// @f4 0x141220d20
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_63 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_63(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_63

// @f4 0x141220d30
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_64 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_64(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_64

// @f4 0x141220d40
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_65 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_65(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_65

// @f4 0x141220d50
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_66 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_66(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_66

// @f4 0x141220d60
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_67 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_67(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_67

// @f4 0x141220d70
namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_68 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(void*);

void CombatPathT_CreateRequest_CombatPathUtilities_68(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CreateRequest(&apArg1->m90);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPathUtilities_68

// @f4 0x141220d80
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_MovementMessage {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void BSTDerivedCreator_Destroy_MovementMessage(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementMessage
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x141220da0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220dc0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_2 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_2(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_2
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220de0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_3 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_3(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_3
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e00
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_4 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_4(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_4
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e20
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_5 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_5(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_5
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e40
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_6 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_6(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_6
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e60
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_7 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_7(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_7
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e80
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_8 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_8(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_8
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ea0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_9 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_9(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_9
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ec0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ee0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_11 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_11(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_11
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f00
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_12 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_12(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_12
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f20
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_13 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_13(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_13
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f40
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_14 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_14(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_14
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f60
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_15 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_15(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_15
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f80
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_16 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_16(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_16
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fa0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_17 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_17(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_17
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fc0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_18 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_18(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_18
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fe0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_19 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_19(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_19
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221000
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_20(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_20
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221020
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_21 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_21(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_21
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221040
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_22 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_22(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_22
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221060
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_23 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_23(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_23
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221080
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_24 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_24(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_24
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_25 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_25(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_25
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210c0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_26 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_26(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_26
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_27 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_27(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_27
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221100
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_28 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_28(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_28
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221120
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_29 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_29(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_29
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221140
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221160
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_31 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_31(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_31
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221180
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_32 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_32(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_32
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_33 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_33(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_33
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211c0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_34 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_34(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_34
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_35 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_35(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_35
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221200
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_36 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_36(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_36
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221220
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_37 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_37(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_37
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221240
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_38 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_38(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_38
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221260
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_39 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_39(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_39
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221280
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_40(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_40
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_41 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_41(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_41
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212c0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_42 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_42(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_42
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_43 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_43(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_43
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221300
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_44 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_44(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_44
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221320
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_45 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_45(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_45
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221340
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_46 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_46(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_46
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221360
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_47 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_47(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_47
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221380
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_48 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_48(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_48
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_49 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_49(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_49
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213c0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_51 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_51(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_51
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221400
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_52 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_52(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_52
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221420
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_53 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_53(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_53
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221440
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_54 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_54(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_54
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221460
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_55 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_55(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_55
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221480
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_56 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_56(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_56
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_57 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_57(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_57
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214c0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_58 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_58(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_58
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_59 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_59(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_59
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221500
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_60 {
struct CleanupContext;
struct ManagedObject
{
    virtual void Delete(uint32_t flags);
};

void BSTDerivedCreator_Destroy_CombatPathUtilities_60(CleanupContext*, ManagedObject* object)
{
    if (object)
    {
        object->Delete(1);
    }
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_60

// @f4 0x141221520
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_61 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_61(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_61
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221540
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_62 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_62(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_62
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221560
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_63 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_63(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_63
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221580
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_64 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_64(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_64
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215a0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_65 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_65(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_65
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215c0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_66 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_66(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_66
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_67 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_67(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_67
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221600
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_68 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_68(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_68
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221620
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_69 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_69(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_69
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221640
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221660
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_71 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_71(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_71
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221680
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_72 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_72(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_72
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412216a0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_73 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_73(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_73
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1412216c0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_74 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_74(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_74
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1412216e0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_75 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_75(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_75
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221700
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_76 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatPathUtilities_76(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathUtilities_76
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221720
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221740
namespace ns_BSTArray_DestructItems_CombatPathUtilities {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatPathUtilities()
{
}
}   // namespace ns_BSTArray_DestructItems_CombatPathUtilities

// @f4 0x141221750
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathUtilities {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathUtilities(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathUtilities

// @f4 0x141221780
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathUtilities_2 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathUtilities_2(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathUtilities_2

// @f4 0x1412217b0
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathUtilities {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathUtilities(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathUtilities

// @f4 0x1412217c0
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetAt {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0Stride38(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0x38;
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetAt

// @f4 0x1412217d0
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathUtilities {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x1412217d0

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char string_515[];  // "CombatPathBuilderStandard"
extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiFirstClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiLastClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiNoneClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathUtilities

// @f4 0x1412218b0
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathUtilities {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t*, const char*, uint32_t, uint32_t);
uint32_t CombatObjectBase_GenerateClassType(const char*);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestGeneric_uiclassType_18;
extern uint32_t CombatPathRequestGeneric_local_static_guard_18;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathUtilities()
{
    uint32_t out1;
    uint32_t out2;
    uint32_t value1 = CombatPathRequestGeneric_local_static_guard_18;
    if ((value1 & 1) == 0) {
        uint32_t value3 = value1 | 1;
        CombatPathRequestGeneric_local_static_guard_18 = value3;
        uint32_t value4 = CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
        uint32_t m9;
        if ((value4 & 1) == 0) {
            uint32_t value6 = value4 | 1;
            out1 = 0;
            CombatPathingGoalPolicyFollow_GetClassType_local_static_guard = value6;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&out1, "CombatPathingGoalPolicyFollow", 0, 0);
            uint32_t value8 = out1;
            CombatPathingGoalPolicyFollow_GetClassType_uiclassType = value8;
            m9 = value8;
        } else {
            uint32_t value5 = CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
            m9 = value5;
        }
        uint32_t value11 = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
        uint32_t m17;
        if ((value11 & 1) == 0) {
            uint32_t value13 = value11 | 1;
            out2 = 0;
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard = value13;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&out2, "CombatPathingSearchPolicyStandard", 0, 0);
            uint32_t value15 = out2;
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = value15;
            m17 = value15;
        } else {
            uint32_t value12 = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
            m17 = value12;
        }
        uint32_t result18 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric");
        uint32_t value19 = result18 ^ m17;
        uint32_t value20 = value19 ^ m9;
        CombatPathRequestGeneric_uiclassType_18 = value20;
        return value20;
    }
    uint32_t value2 = CombatPathRequestGeneric_uiclassType_18;
    return value2;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathUtilities

// @f4 0x141221990
namespace ns_CombatPathT_GetClassType_CombatPathUtilities {
extern uint32_t CombatPathT_local_static_guard_140;
extern uint32_t CombatPathT_uiclassType_140;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatPathUtilities()
{
    if ((CombatPathT_local_static_guard_140 & 1) == 0) {
        CombatPathT_local_static_guard_140 |= 1;
        if ((CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
        }
        uint32_t base = CombatPathDestinationFollowActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathUtilities() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_140 = id;
        return id;
    }
    return CombatPathT_uiclassType_140;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities

// @f4 0x141221a20
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_2 {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_120;
extern uint32_t CombatPathT_local_static_guard_120;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_2()
{
    if ((CombatPathT_local_static_guard_120 & 1) == 0) {
        CombatPathT_local_static_guard_120 |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_120 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_120;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_2

// @f4 0x141221ad0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_3 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_112;
extern uint32_t CombatPathT_local_static_guard_112;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_3()
{
    if ((CombatPathT_local_static_guard_112 & 1) == 0) {
        CombatPathT_local_static_guard_112 |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_112 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_112;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_3

// @f4 0x141221b80
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_4 {
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_116;
extern uint32_t CombatPathT_local_static_guard_116;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_4()
{
    if ((CombatPathT_local_static_guard_116 & 1) == 0) {
        CombatPathT_local_static_guard_116 |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_116 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_116;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_4

// @f4 0x141221c30
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_5 {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_136;
extern uint32_t CombatPathT_local_static_guard_136;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_5()
{
    if ((CombatPathT_local_static_guard_136 & 1) == 0) {
        CombatPathT_local_static_guard_136 |= 1;
        if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
        }
        uint32_t value = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_136 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_136;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_5

// @f4 0x141221ce0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_6 {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_132;
extern uint32_t CombatPathT_local_static_guard_132;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_6()
{
    if ((CombatPathT_local_static_guard_132 & 1) == 0) {
        CombatPathT_local_static_guard_132 |= 1;
        if ((CombatPathRequestHover_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestHover_GetClassType_local_static_guard |= 1;
            CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
        }
        uint32_t value = CombatPathRequestHover_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_132 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_132;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_6

// @f4 0x141221d90
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_7 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_128;
extern uint32_t CombatPathT_local_static_guard_128;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_7()
{
    if ((CombatPathT_local_static_guard_128 & 1) == 0) {
        CombatPathT_local_static_guard_128 |= 1;
        if ((CombatPathRequestLanding_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
            CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestLanding");
        }
        uint32_t value = CombatPathRequestLanding_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_128 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_128;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_7

// @f4 0x141221e40
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_8 {
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_88;
extern uint32_t CombatPathT_local_static_guard_88;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_8()
{
    if ((CombatPathT_local_static_guard_88 & 1) == 0) {
        CombatPathT_local_static_guard_88 |= 1;
        if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        }
        uint32_t value = CombatPathRequestMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        uint32_t value2 = CombatPathDestinationLocations_GetClassType_uiclassType;
        CombatPathT_uiclassType_88 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_88;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_8

// @f4 0x141221ef0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_9 {
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_92;
extern uint32_t CombatPathT_local_static_guard_92;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_9()
{
    if ((CombatPathT_local_static_guard_92 & 1) == 0) {
        CombatPathT_local_static_guard_92 |= 1;
        if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        }
        uint32_t value = CombatPathRequestMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
        }
        uint32_t value2 = CombatPathDestinationRefs_GetClassType_uiclassType;
        CombatPathT_uiclassType_92 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_92;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_9

// @f4 0x141221fa0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_10 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_124;
extern uint32_t CombatPathT_local_static_guard_124;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_10()
{
    if ((CombatPathT_local_static_guard_124 & 1) == 0) {
        CombatPathT_local_static_guard_124 |= 1;
        if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
            CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
        }
        uint32_t value = CombatPathRequestOrbit_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_124 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_124;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_10

// @f4 0x141222050
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_11 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_108;
extern uint32_t CombatPathT_local_static_guard_108;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_11()
{
    if ((CombatPathT_local_static_guard_108 & 1) == 0) {
        CombatPathT_local_static_guard_108 |= 1;
        if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
            CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
        }
        uint32_t value = CombatPathRequestRotatePath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_108 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_108;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_11

// @f4 0x141222100
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_12 {
extern const char string_514[];  // "CombatPathDestinationActor"
extern const char string_982[];  // "CombatPathRequestStandard"
extern unsigned CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned CombatPathT_uiclassType_84;
extern unsigned CombatPathT_local_static_guard_84;

extern unsigned int CombatObjectBase_GenerateClassType(const char* name);  // CombatObjectBase::GenerateClassType
extern unsigned int CombatSharedPathT_CombatCoveredPath_GetClassType();  // CombatSharedPathT<CombatCoveredPath>::GetClassType

// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestStandard,CombatPathDestinationActor>::GetClassType  // src: PDB 1.10.155
unsigned int CombatPathT_GetClassType_CombatPathUtilities_12()
{
    if ((CombatPathT_local_static_guard_84 & 1u) == 0)
    {
        CombatPathT_local_static_guard_84 |= 1u;
        unsigned int classType;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1u) == 0)
        {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1u;
            classType = CombatObjectBase_GenerateClassType(string_982);
            CombatPathRequestStandard_GetClassType_uiclassType = classType;
        }
        else
        {
            classType = CombatPathRequestStandard_GetClassType_uiclassType;
        }
        unsigned int v1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1u) == 0)
        {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1u;
            v1 = CombatObjectBase_GenerateClassType(string_514);
            CombatPathDestinationActor_GetClassType_uiclassType = v1;
        }
        else
        {
            v1 = CombatPathDestinationActor_GetClassType_uiclassType;
        }
        unsigned int result = classType ^ v1 ^ CombatSharedPathT_CombatCoveredPath_GetClassType();
        CombatPathT_uiclassType_84 = result;
        return result;
    }
    return CombatPathT_uiclassType_84;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_12

// @f4 0x1412221b0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_13 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_76;
extern uint32_t CombatPathT_local_static_guard_76;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_13()
{
    if ((CombatPathT_local_static_guard_76 & 1) == 0) {
        CombatPathT_local_static_guard_76 |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_76 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_76;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_13

// @f4 0x141222260
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_14 {
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_80;
extern uint32_t CombatPathT_local_static_guard_80;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_14()
{
    if ((CombatPathT_local_static_guard_80 & 1) == 0) {
        CombatPathT_local_static_guard_80 |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_80 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_80;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_14

// @f4 0x141222310
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_15 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_104;
extern uint32_t CombatPathT_local_static_guard_104;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_15()
{
    if ((CombatPathT_local_static_guard_104 & 1) == 0) {
        CombatPathT_local_static_guard_104 |= 1;
        if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
            CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
        }
        uint32_t value = CombatPathRequestStraightPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_104 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_104;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_15

// @f4 0x1412223c0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_16 {
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_96;
extern uint32_t CombatPathT_local_static_guard_96;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_16()
{
    if ((CombatPathT_local_static_guard_96 & 1) == 0) {
        CombatPathT_local_static_guard_96 |= 1;
        if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        uint32_t value2 = CombatPathDestinationLocations_GetClassType_uiclassType;
        CombatPathT_uiclassType_96 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_96;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_16

// @f4 0x141222470
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_17 {
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_100;
extern uint32_t CombatPathT_local_static_guard_100;

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_17()
{
    if ((CombatPathT_local_static_guard_100 & 1) == 0) {
        CombatPathT_local_static_guard_100 |= 1;
        if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
        }
        uint32_t value2 = CombatPathDestinationRefs_GetClassType_uiclassType;
        CombatPathT_uiclassType_100 = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_100;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_17

// @f4 0x141222520
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_18 {

extern uint32_t CombatPathT_local_static_guard_139;
extern uint32_t CombatPathT_uiclassType_139;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatPathUtilities_18()
{
    if ((CombatPathT_local_static_guard_139 & 1) == 0) {
        CombatPathT_local_static_guard_139 |= 1;
        if ((CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
        }
        uint32_t base = CombatPathDestinationFollowActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathUtilities() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_139 = id;
        return id;
    }
    return CombatPathT_uiclassType_139;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_18

// @f4 0x1412225b0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_19 {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_119;
extern uint32_t CombatPathT_local_static_guard_119;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_19()
{
    if ((CombatPathT_local_static_guard_119 & 1) == 0) {
        CombatPathT_local_static_guard_119 |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_119 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_119;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_19

// @f4 0x141222660
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_20 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_111;
extern uint32_t CombatPathT_local_static_guard_111;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_20()
{
    if ((CombatPathT_local_static_guard_111 & 1) == 0) {
        CombatPathT_local_static_guard_111 |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_111 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_111;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_20

// @f4 0x141222710
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_21 {
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_115;
extern uint32_t CombatPathT_local_static_guard_115;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_21()
{
    if ((CombatPathT_local_static_guard_115 & 1) == 0) {
        CombatPathT_local_static_guard_115 |= 1;
        if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        }
        uint32_t value = CombatPathRequestFlight_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_115 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_115;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_21

// @f4 0x1412227c0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_22 {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_135;
extern uint32_t CombatPathT_local_static_guard_135;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_22()
{
    if ((CombatPathT_local_static_guard_135 & 1) == 0) {
        CombatPathT_local_static_guard_135 |= 1;
        if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
            CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
        }
        uint32_t value = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_135 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_135;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_22

// @f4 0x141222870
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_23 {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_131;
extern uint32_t CombatPathT_local_static_guard_131;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_23()
{
    if ((CombatPathT_local_static_guard_131 & 1) == 0) {
        CombatPathT_local_static_guard_131 |= 1;
        if ((CombatPathRequestHover_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestHover_GetClassType_local_static_guard |= 1;
            CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
        }
        uint32_t value = CombatPathRequestHover_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_131 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_131;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_23

// @f4 0x141222920
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_24 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_127;
extern uint32_t CombatPathT_local_static_guard_127;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_24()
{
    if ((CombatPathT_local_static_guard_127 & 1) == 0) {
        CombatPathT_local_static_guard_127 |= 1;
        if ((CombatPathRequestLanding_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
            CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestLanding");
        }
        uint32_t value = CombatPathRequestLanding_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_127 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_127;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_24

// @f4 0x1412229d0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_25 {
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_87;
extern uint32_t CombatPathT_local_static_guard_87;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_25()
{
    if ((CombatPathT_local_static_guard_87 & 1) == 0) {
        CombatPathT_local_static_guard_87 |= 1;
        if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        }
        uint32_t value = CombatPathRequestMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        uint32_t value2 = CombatPathDestinationLocations_GetClassType_uiclassType;
        CombatPathT_uiclassType_87 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_87;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_25

// @f4 0x141222a80
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_26 {
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_91;
extern uint32_t CombatPathT_local_static_guard_91;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_26()
{
    if ((CombatPathT_local_static_guard_91 & 1) == 0) {
        CombatPathT_local_static_guard_91 |= 1;
        if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
        }
        uint32_t value = CombatPathRequestMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
        }
        uint32_t value2 = CombatPathDestinationRefs_GetClassType_uiclassType;
        CombatPathT_uiclassType_91 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_91;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_26

// @f4 0x141222b30
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_27 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_123;
extern uint32_t CombatPathT_local_static_guard_123;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_27()
{
    if ((CombatPathT_local_static_guard_123 & 1) == 0) {
        CombatPathT_local_static_guard_123 |= 1;
        if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
            CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
        }
        uint32_t value = CombatPathRequestOrbit_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_123 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_123;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_27

// @f4 0x141222be0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_28 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestRotatePath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_107;
extern uint32_t CombatPathT_local_static_guard_107;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_28()
{
    if ((CombatPathT_local_static_guard_107 & 1) == 0) {
        CombatPathT_local_static_guard_107 |= 1;
        if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
            CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
        }
        uint32_t value = CombatPathRequestRotatePath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_107 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_107;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_28

// @f4 0x141222c90
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_29 {
extern uint32_t CombatPathT_local_static_guard_83;
extern uint32_t CombatPathT_uiclassType_83;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatSharedPathT_CombatPath_GetClassType();

inline uint32_t GetTypeId(uint32_t& guard, uint32_t& cachedId, const char* name)
{
    if (!(guard & 1))
    {
        guard |= 1;
        cachedId = CombatObjectBase_GenerateClassType(name);
    }
    return cachedId;
}

uint32_t CombatPathT_GetClassType_CombatPathUtilities_29()
{
    if (!(CombatPathT_local_static_guard_83 & 1))
    {
        CombatPathT_local_static_guard_83 |= 1;
        const uint32_t requestId = GetTypeId(CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType, "CombatPathRequestStandard");
        const uint32_t destinationId = GetTypeId(CombatPathDestinationActor_GetClassType_local_static_guard, CombatPathDestinationActor_GetClassType_uiclassType, "CombatPathDestinationActor");
        CombatPathT_uiclassType_83 = CombatSharedPathT_CombatPath_GetClassType() ^ destinationId ^ requestId;
    }
    return CombatPathT_uiclassType_83;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_29

// @f4 0x141222d40
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_30 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_75;
extern uint32_t CombatPathT_local_static_guard_75;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_30()
{
    if ((CombatPathT_local_static_guard_75 & 1) == 0) {
        CombatPathT_local_static_guard_75 |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_75 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_75;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_30

// @f4 0x141222df0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_31 {
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_79;
extern uint32_t CombatPathT_local_static_guard_79;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_31()
{
    if ((CombatPathT_local_static_guard_79 & 1) == 0) {
        CombatPathT_local_static_guard_79 |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_79 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_79;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_31

// @f4 0x141222ea0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_32 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStraightPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_103;
extern uint32_t CombatPathT_local_static_guard_103;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_32()
{
    if ((CombatPathT_local_static_guard_103 & 1) == 0) {
        CombatPathT_local_static_guard_103 |= 1;
        if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
            CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
        }
        uint32_t value = CombatPathRequestStraightPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_103 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_103;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_32

// @f4 0x141222f50
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_33 {
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_95;
extern uint32_t CombatPathT_local_static_guard_95;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_33()
{
    if ((CombatPathT_local_static_guard_95 & 1) == 0) {
        CombatPathT_local_static_guard_95 |= 1;
        if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        uint32_t value2 = CombatPathDestinationLocations_GetClassType_uiclassType;
        CombatPathT_uiclassType_95 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_95;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_33

// @f4 0x141223000
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_34 {

extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_99;
extern uint32_t CombatPathT_local_static_guard_99;

uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_34()
{
    if ((CombatPathT_local_static_guard_99 & 1) == 0) {
        CombatPathT_local_static_guard_99 |= 1;
        if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
            CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
        if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
        }
        uint32_t value2 = CombatPathDestinationRefs_GetClassType_uiclassType;
        CombatPathT_uiclassType_99 = CombatSharedPathT_CombatPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_99;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_34

// @f4 0x1412230b0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_35 {

extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_138;
extern uint32_t CombatPathT_local_static_guard_138;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPathUtilities_35()
{
    if ((CombatPathT_local_static_guard_138 & 1) == 0) {
        CombatPathT_local_static_guard_138 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
        }
        uint32_t value2 = CombatPathDestinationFollowActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_138 = CombatPathRequestGeneric_GetClassType_CombatPathUtilities() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_138;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_35

// @f4 0x141223160
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_36 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_118;
extern unsigned int CombatPathT_uiclassType_118;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_36()
{
    if ((CombatPathT_local_static_guard_118 & 1) == 0) {
        CombatPathT_local_static_guard_118 |= 1;
        CombatPathT_uiclassType_118 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_118;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_36

// @f4 0x141223240
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_37 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_110;
extern unsigned int CombatPathT_uiclassType_110;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_37()
{
    if ((CombatPathT_local_static_guard_110 & 1) == 0) {
        CombatPathT_local_static_guard_110 |= 1;
        CombatPathT_uiclassType_110 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_110;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_37

// @f4 0x141223320
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_38 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_114;
extern unsigned int CombatPathT_uiclassType_114;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_38()
{
    if ((CombatPathT_local_static_guard_114 & 1) == 0) {
        CombatPathT_local_static_guard_114 |= 1;
        CombatPathT_uiclassType_114 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_114;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_38

// @f4 0x141223400
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_39 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_134;
extern unsigned int CombatPathT_uiclassType_134;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_39()
{
    if ((CombatPathT_local_static_guard_134 & 1) == 0) {
        CombatPathT_local_static_guard_134 |= 1;
        CombatPathT_uiclassType_134 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_134;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_39

// @f4 0x1412234e0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_40 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestHover_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestHover_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_130;
extern unsigned int CombatPathT_uiclassType_130;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestHover_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_40()
{
    if ((CombatPathT_local_static_guard_130 & 1) == 0) {
        CombatPathT_local_static_guard_130 |= 1;
        CombatPathT_uiclassType_130 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_130;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_40

// @f4 0x1412235c0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_41 {
extern uint32_t CombatPathT_uiclassType_126;
extern uint32_t CombatPathT_local_static_guard_126;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t GetTypeId(uint32_t& typeId, uint32_t& initialization, const char* typeName)
{
    if (!(initialization & 1))
    {
        initialization |= 1;
        return typeId = CombatObjectBase_GenerateClassType(typeName);
    }
    return typeId;
}

uint32_t CombatPathT_GetClassType_CombatPathUtilities_41()
{
    if (!(CombatPathT_local_static_guard_126 & 1))
    {
        CombatPathT_local_static_guard_126 |= 1;
        const uint32_t coveredPath = GetTypeId(CombatCoveredPath_GetClassType_uiclassType, CombatCoveredPath_GetClassType_local_static_guard, "CombatCoveredPath");
        const uint32_t landing = GetTypeId(CombatPathRequestLanding_GetClassType_uiclassType, CombatPathRequestLanding_GetClassType_local_static_guard, "CombatPathRequestLanding");
        const uint32_t destination = GetTypeId(CombatPathDestinationLocation_GetClassType_uiclassType, CombatPathDestinationLocation_GetClassType_local_static_guard, "CombatPathDestinationLocation");
        return CombatPathT_uiclassType_126 = destination ^ landing ^ coveredPath;
    }
    return CombatPathT_uiclassType_126;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_41

// @f4 0x1412236a0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_42 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathT_local_static_guard_86;
extern uint32_t CombatPathT_uiclassType_86;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;

// Type id of the covered path object, looked up by name once.
inline uint32_t GetCoveredPathTypeID()
{
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

// Type id of the multi-goal path request, looked up by name once.
inline uint32_t GetMultiGoalRequestTypeID()
{
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

// Type id of the destination-locations path part, looked up by name once.
inline uint32_t GetDestinationLocationsTypeID()
{
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}

// Combined type id of the covered multi-goal path, computed once from its parts.
uint32_t CombatPathT_GetClassType_CombatPathUtilities_42()
{
    if (!(CombatPathT_local_static_guard_86 & 1)) {
        CombatPathT_local_static_guard_86 |= 1;
        CombatPathT_uiclassType_86 = GetCoveredPathTypeID() ^ GetMultiGoalRequestTypeID() ^ GetDestinationLocationsTypeID();
    }
    return CombatPathT_uiclassType_86;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_42

// @f4 0x141223780
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_43 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRefs_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRefs_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_90;
extern unsigned int CombatPathT_uiclassType_90;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_43()
{
    if ((CombatPathT_local_static_guard_90 & 1) == 0) {
        CombatPathT_local_static_guard_90 |= 1;
        CombatPathT_uiclassType_90 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_90;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_43

// @f4 0x141223860
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_44 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestOrbit_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestOrbit_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_122;
extern unsigned int CombatPathT_uiclassType_122;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_44()
{
    if ((CombatPathT_local_static_guard_122 & 1) == 0) {
        CombatPathT_local_static_guard_122 |= 1;
        CombatPathT_uiclassType_122 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_122;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_44

// @f4 0x141223940
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_45 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestRotatePath_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_106;
extern unsigned int CombatPathT_uiclassType_106;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_45()
{
    if ((CombatPathT_local_static_guard_106 & 1) == 0) {
        CombatPathT_local_static_guard_106 |= 1;
        CombatPathT_uiclassType_106 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_106;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_45

// @f4 0x141223a20
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_46 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_82;
extern unsigned int CombatPathT_uiclassType_82;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_46()
{
    if ((CombatPathT_local_static_guard_82 & 1) == 0) {
        CombatPathT_local_static_guard_82 |= 1;
        CombatPathT_uiclassType_82 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_82;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_46

// @f4 0x141223b00
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_47 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_74;
extern unsigned int CombatPathT_uiclassType_74;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_47()
{
    if ((CombatPathT_local_static_guard_74 & 1) == 0) {
        CombatPathT_local_static_guard_74 |= 1;
        CombatPathT_uiclassType_74 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_74;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_47

// @f4 0x141223be0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_48 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_78;
extern unsigned int CombatPathT_uiclassType_78;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_48()
{
    if ((CombatPathT_local_static_guard_78 & 1) == 0) {
        CombatPathT_local_static_guard_78 |= 1;
        CombatPathT_uiclassType_78 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_78;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_48

// @f4 0x141223cc0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_49 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStraightPath_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_102;
extern unsigned int CombatPathT_uiclassType_102;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_49()
{
    if ((CombatPathT_local_static_guard_102 & 1) == 0) {
        CombatPathT_local_static_guard_102 |= 1;
        CombatPathT_uiclassType_102 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_102;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_49

// @f4 0x141223da0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_50 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocations_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocations_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_94;
extern unsigned int CombatPathT_uiclassType_94;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_50()
{
    if ((CombatPathT_local_static_guard_94 & 1) == 0) {
        CombatPathT_local_static_guard_94 |= 1;
        CombatPathT_uiclassType_94 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_94;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_50

// @f4 0x141223e80
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_51 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRefs_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRefs_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_98;
extern unsigned int CombatPathT_uiclassType_98;

inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_51()
{
    if ((CombatPathT_local_static_guard_98 & 1) == 0) {
        CombatPathT_local_static_guard_98 |= 1;
        CombatPathT_uiclassType_98 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_98;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_51

// @f4 0x141223f60
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_52 {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_GetClassType_CombatPathUtilities(void);

extern uint32_t CombatPathT_uiclassType_137;
extern uint32_t CombatPathT_local_static_guard_137;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;

uint32_t CombatPathT_GetClassType_CombatPathUtilities_52(void)
{
    if (!(CombatPathT_local_static_guard_137 & 1)) {
        CombatPathT_local_static_guard_137 |= 1;

        uint32_t first;
        if (!(CombatPath_GetClassType_local_static_guard & 1)) {
            CombatPath_GetClassType_local_static_guard |= 1;
            first = CombatObjectBase_GenerateClassType("CombatPath");
            CombatPath_GetClassType_uiclassType = first;
        } else {
            first = CombatPath_GetClassType_uiclassType;
        }

        uint32_t second;
        if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
            CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
            second = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
            CombatPathDestinationFollowActor_GetClassType_uiclassType = second;
        } else {
            second = CombatPathDestinationFollowActor_GetClassType_uiclassType;
        }

        uint32_t combined = CombatPathRequestGeneric_GetClassType_CombatPathUtilities() ^ second ^ first;
        CombatPathT_uiclassType_137 = combined;
        return combined;
    }
    return CombatPathT_uiclassType_137;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_52

// @f4 0x141224010
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_53 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathT_local_static_guard_117;
extern uint32_t CombatPathT_uiclassType_117;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

// Returns the combined type id of the combat path request, computed once from the three component type ids.
uint32_t CombatPathT_GetClassType_CombatPathUtilities_53()
{
    if (!(CombatPathT_local_static_guard_117 & 1)) {
        CombatPathT_local_static_guard_117 |= 1;
        uint32_t first;
        if (!(CombatPath_GetClassType_local_static_guard & 1)) {
            CombatPath_GetClassType_local_static_guard |= 1;
            first = CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        } else {
            first = CombatPath_GetClassType_uiclassType;
        }
        uint32_t second;
        if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
            CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
            second = CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
        } else {
            second = CombatPathRequestFlight_GetClassType_uiclassType;
        }
        if (!(CombatPathDestinationActor_GetClassType_local_static_guard & 1)) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        CombatPathT_uiclassType_117 = CombatPathDestinationActor_GetClassType_uiclassType ^ second ^ first;
    }
    return CombatPathT_uiclassType_117;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_53

// @f4 0x1412240f0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_54 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_109;
extern unsigned int CombatPathT_uiclassType_109;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_54()
{
    if ((CombatPathT_local_static_guard_109 & 1) == 0) {
        CombatPathT_local_static_guard_109 |= 1;
        CombatPathT_uiclassType_109 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_109;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_54

// @f4 0x1412241d0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_55 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_113;
extern unsigned int CombatPathT_uiclassType_113;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_55()
{
    if ((CombatPathT_local_static_guard_113 & 1) == 0) {
        CombatPathT_local_static_guard_113 |= 1;
        CombatPathT_uiclassType_113 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_113;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_55

// @f4 0x1412242b0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_56 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_133;
extern unsigned int CombatPathT_uiclassType_133;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_56()
{
    if ((CombatPathT_local_static_guard_133 & 1) == 0) {
        CombatPathT_local_static_guard_133 |= 1;
        CombatPathT_uiclassType_133 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_133;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_56

// @f4 0x141224390
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_57 {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestHover_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathT_local_static_guard_129;
extern uint32_t CombatPathT_uiclassType_129;

inline uint32_t GetCombatPathTypeID()
{
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline uint32_t GetCombatPathRequestHoverNameID()
{
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}

inline uint32_t GetCombatPathDestinationNoneNameID()
{
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    return CombatPathDestinationNone_GetClassType_uiclassType;
}

// src: STRING "CombatPathRequestHover" (type id combined from the base path type, the request and the destination)
uint32_t CombatPathRequestHoverDestinationNone_GetTypeID()
{
    if (!(CombatPathT_local_static_guard_129 & 1)) {
        CombatPathT_local_static_guard_129 |= 1;
        CombatPathT_uiclassType_129 =
            GetCombatPathTypeID() ^ GetCombatPathRequestHoverNameID() ^ GetCombatPathDestinationNoneNameID();
    }
    return CombatPathT_uiclassType_129;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_57

// @f4 0x141224470
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_58 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestLanding_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestLanding_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_125;
extern unsigned int CombatPathT_uiclassType_125;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestLanding_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestLanding");
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_58()
{
    if ((CombatPathT_local_static_guard_125 & 1) == 0) {
        CombatPathT_local_static_guard_125 |= 1;
        CombatPathT_uiclassType_125 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_125;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_58

// @f4 0x141224550
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_59 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocations_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocations_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_85;
extern unsigned int CombatPathT_uiclassType_85;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_59()
{
    if ((CombatPathT_local_static_guard_85 & 1) == 0) {
        CombatPathT_local_static_guard_85 |= 1;
        CombatPathT_uiclassType_85 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_85;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_59

// @f4 0x141224630
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_60 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRefs_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRefs_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_89;
extern unsigned int CombatPathT_uiclassType_89;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_60()
{
    if ((CombatPathT_local_static_guard_89 & 1) == 0) {
        CombatPathT_local_static_guard_89 |= 1;
        CombatPathT_uiclassType_89 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_89;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_60

// @f4 0x141224710
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_61 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestOrbit_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestOrbit_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_121;
extern unsigned int CombatPathT_uiclassType_121;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_61()
{
    if ((CombatPathT_local_static_guard_121 & 1) == 0) {
        CombatPathT_local_static_guard_121 |= 1;
        CombatPathT_uiclassType_121 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_121;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_61

// @f4 0x1412247f0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_62 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestRotatePath_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_105;
extern unsigned int CombatPathT_uiclassType_105;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestRotatePath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_62()
{
    if ((CombatPathT_local_static_guard_105 & 1) == 0) {
        CombatPathT_local_static_guard_105 |= 1;
        CombatPathT_uiclassType_105 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_105;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_62

// @f4 0x1412248d0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_63 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_81;
extern unsigned int CombatPathT_uiclassType_81;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_63()
{
    if ((CombatPathT_local_static_guard_81 & 1) == 0) {
        CombatPathT_local_static_guard_81 |= 1;
        CombatPathT_uiclassType_81 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_81;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_63

// @f4 0x1412249b0
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_64 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_73;
extern unsigned int CombatPathT_uiclassType_73;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_64()
{
    if ((CombatPathT_local_static_guard_73 & 1) == 0) {
        CombatPathT_local_static_guard_73 |= 1;
        CombatPathT_uiclassType_73 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_73;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_64

// @f4 0x141224a90
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_65 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_77;
extern unsigned int CombatPathT_uiclassType_77;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_65()
{
    if ((CombatPathT_local_static_guard_77 & 1) == 0) {
        CombatPathT_local_static_guard_77 |= 1;
        CombatPathT_uiclassType_77 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_77;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_65

// @f4 0x141224b70
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_66 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStraightPath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStraightPath_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocation_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_101;
extern unsigned int CombatPathT_uiclassType_101;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestStraightPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_66()
{
    if ((CombatPathT_local_static_guard_101 & 1) == 0) {
        CombatPathT_local_static_guard_101 |= 1;
        CombatPathT_uiclassType_101 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_101;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_66

// @f4 0x141224c50
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_67 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationLocations_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationLocations_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_93;
extern unsigned int CombatPathT_uiclassType_93;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_67()
{
    if ((CombatPathT_local_static_guard_93 & 1) == 0) {
        CombatPathT_local_static_guard_93 |= 1;
        CombatPathT_uiclassType_93 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_93;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_67

// @f4 0x141224d30
namespace ns_CombatPathT_GetClassType_CombatPathUtilities_68 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* name);

extern unsigned int CombatPath_GetClassType_local_static_guard;
extern unsigned int CombatPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationRefs_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationRefs_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_97;
extern unsigned int CombatPathT_uiclassType_97;

inline unsigned int FirstKey()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}

inline unsigned int SecondKey()
{
    if ((CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}

inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int CombatPathT_GetClassType_CombatPathUtilities_68()
{
    if ((CombatPathT_local_static_guard_97 & 1) == 0) {
        CombatPathT_local_static_guard_97 |= 1;
        CombatPathT_uiclassType_97 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_97;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPathUtilities_68

// @f4 0x141224e10
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathUtilities {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_18;
extern uint32_t CombatPathingRequestGeneric_uiclassType_18;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char string_995[];
extern "C" const char string_537[];
extern "C" const char string_523[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = StringHash(string_995);
    }
    return CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(string_537);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathUtilities()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_18 & 1)) {
        CombatPathingRequestGeneric_local_static_guard_18 |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_18 = StringHash(string_523) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_18;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathUtilities

// @f4 0x141224f20
namespace ns_CombatPathDestinationFollowActor_GetClassType {
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard, CombatPathDestinationFollowActor_GetClassType_uiclassType;
extern const char string_994[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationFollowActor; caches the registered type ID.
uint32_t CombatPathDestinationFollowActor_GetClassType() {
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_994);
    }
    return CombatPathDestinationFollowActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationFollowActor_GetClassType

// @f4 0x141224f60
namespace ns_CombatPathDestinationLocations_GetClassType {
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard, CombatPathDestinationLocations_GetClassType_uiclassType;
extern const char string_991[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationLocations; caches the registered type ID.
uint32_t CombatPathDestinationLocations_GetClassType() {
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_991);
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationLocations_GetClassType

// @f4 0x141224fa0
namespace ns_CombatPathDestinationRef_GetClassType {
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard, CombatPathDestinationRef_GetClassType_uiclassType;
extern const char string_992[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationRef; caches the registered type ID.
uint32_t CombatPathDestinationRef_GetClassType() {
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_992);
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationRef_GetClassType

// @f4 0x141224fe0
namespace ns_CombatPathDestinationRefs_GetClassType {
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard, CombatPathDestinationRefs_GetClassType_uiclassType;
extern const char string_993[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationRefs; caches the registered type ID.
uint32_t CombatPathDestinationRefs_GetClassType() {
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_993);
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationRefs_GetClassType

// @f4 0x141225020
namespace ns_CombatPathRequestFlight_GetClassType {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
extern const char string_986[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathRequestFlight_GetClassType() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_986);
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestFlight_GetClassType

// @f4 0x141225060
namespace ns_CombatPathRequestFlyingAttack_GetClassType {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern const char string_990[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathRequestFlyingAttack_GetClassType() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_990);
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestFlyingAttack_GetClassType

// @f4 0x1412250a0
namespace ns_CombatPathRequestHover_GetClassType {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
extern const char string_989[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathRequestHover_GetClassType() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_989);
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestHover_GetClassType

// @f4 0x1412250e0
namespace ns_CombatPathRequestLanding_GetClassType {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
extern const char string_988[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathRequestLanding_GetClassType() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_988);
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestLanding_GetClassType

// @f4 0x141225120
namespace ns_CombatPathRequestMultiGoal_GetClassType {
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern const char string_983[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathRequestMultiGoal_GetClassType() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_983);
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestMultiGoal_GetClassType

// @f4 0x141225160
namespace ns_CombatPathRequestOrbit_GetClassType {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
extern const char string_987[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathRequestOrbit_GetClassType() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_987);
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestOrbit_GetClassType

// @f4 0x1412251a0
namespace ns_CombatPathRequestStandard_GetClassType {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
extern const char string_982[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathRequestStandard_GetClassType() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_982);
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestStandard_GetClassType

// @f4 0x1412251e0
namespace ns_CombatPathRequestStraightPath_GetClassType {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
extern const char string_985[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathRequestStraightPath_GetClassType() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_985);
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestStraightPath_GetClassType

// @f4 0x141225220
namespace ns_CombatPathRequestWeightedMultiGoal_GetClassType {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
extern const char string_984[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathRequestWeightedMultiGoal_GetClassType() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_984);
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_GetClassType

// @f4 0x141225260
namespace ns_CombatPathingGoalPolicyFollow_GetClassType {
extern unsigned int CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFollow", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFollow()
{
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&crc, "CombatPathingGoalPolicyFollow", 0, 0);
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFollow_GetClassType

// @f4 0x1412252b0
namespace ns_CombatPathingTweener_GetClassType {
extern uint32_t CombatPathingTweener_GetClassType_local_static_guard, CombatPathingTweener_GetClassType_uiclassType;
extern const char string_996[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingTweener; caches the registered type ID.
uint32_t CombatPathingTweener_GetClassType() {
    if (!(CombatPathingTweener_GetClassType_local_static_guard & 1)) {
        CombatPathingTweener_GetClassType_local_static_guard |= 1;
        return CombatPathingTweener_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_996);
    }
    return CombatPathingTweener_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingTweener_GetClassType

// @f4 0x141225320
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathUtilities {
// src: reasoned name - lazily resolved goal-policy type ID for a combat navmesh search.
// The search object embeds its follow goal policy at offset 0x1d0.
struct CombatNavmeshSearch
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    void* followGoalPolicy; // +0x1d0
};

// Cached hash of "CombatPathingGoalPolicyFollow" and the one-time initialization flag.
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;

// String hash: stores the hash of name into out and returns the number of characters consumed.
extern uint32_t BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const char* name, int caseMode, uint32_t seed);

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathUtilities(CombatNavmeshSearch* self, uint32_t policyId)
{
    uint32_t flags = CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
    uint32_t hash;
    if ((flags & 1u) == 0)
    {
        flags |= 1u;
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard = flags;
        uint32_t value = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&value, "CombatPathingGoalPolicyFollow", 0, 0);
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = value;
        hash = value;
    }
    else
    {
        hash = CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
    }

    if (hash == policyId && self != nullptr)
        return &self->followGoalPolicy;
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathUtilities

// @f4 0x1412253a0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathUtilities_2 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_995[];
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathUtilities_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_995, 0, 0);
        val = tmp;
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathUtilities_2

// @f4 0x141225ff0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities {
void CombatPathT_GetClassType_CombatPathUtilities();

void CombatPathT_GetObjectType_CombatPathUtilities(void)
{
    CombatPathT_GetClassType_CombatPathUtilities();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities

// @f4 0x141226000
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_2 {
void CombatPathT_GetClassType_CombatPathUtilities_2();

void CombatPathT_GetObjectType_CombatPathUtilities_2(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_2();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_2

// @f4 0x141226010
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_3 {
void CombatPathT_GetClassType_CombatPathUtilities_3();

void CombatPathT_GetObjectType_CombatPathUtilities_3(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_3();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_3

// @f4 0x141226020
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_4 {
void CombatPathT_GetClassType_CombatPathUtilities_4();

void CombatPathT_GetObjectType_CombatPathUtilities_4(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_4();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_4

// @f4 0x141226030
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_5 {
void CombatPathT_GetClassType_CombatPathUtilities_5();

void CombatPathT_GetObjectType_CombatPathUtilities_5(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_5();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_5

// @f4 0x141226040
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_6 {
void CombatPathT_GetClassType_CombatPathUtilities_6();

void CombatPathT_GetObjectType_CombatPathUtilities_6(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_6();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_6

// @f4 0x141226050
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_7 {
void CombatPathT_GetClassType_CombatPathUtilities_7();

void CombatPathT_GetObjectType_CombatPathUtilities_7(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_7();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_7

// @f4 0x141226060
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_8 {
void CombatPathT_GetClassType_CombatPathUtilities_8();

void CombatPathT_GetObjectType_CombatPathUtilities_8(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_8();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_8

// @f4 0x141226070
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_9 {
// src: PC_PDB_2019 0x141226070
class CombatCoveredPath;
template <class Path> class CombatSharedPathT;
class CombatPathRequestRotatePath;
class CombatPathDestinationLocation;
class CombatPathRequestMultiGoal;
class CombatPathDestinationRefs;

template <class Path, class Request, class Destination>
class CombatPathT
{
public:
    static unsigned int GetClassType();
    virtual unsigned int GetObjectType() const;
};

// src: PC_PDB_2019 0x141226070
template <>
unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath,
                         CombatPathDestinationLocation>::GetObjectType() const
{
    return CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
                       CombatPathDestinationRefs>::GetClassType();
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_9

// @f4 0x141226080
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_10 {
void CombatPathT_GetClassType_CombatPathUtilities_10();

void CombatPathT_GetObjectType_CombatPathUtilities_9(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_10();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_10

// @f4 0x141226090
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_11 {
void CombatPathT_GetClassType_CombatPathUtilities_11();

void CombatPathT_GetObjectType_CombatPathUtilities_10(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_11();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_11

// @f4 0x1412260a0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_12 {
void CombatPathT_GetClassType_CombatPathUtilities_12();

void CombatPathT_GetObjectType_CombatPathUtilities_11(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_12();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_12

// @f4 0x1412260b0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_13 {
void CombatPathT_GetClassType_CombatPathUtilities_13();

void CombatPathT_GetObjectType_CombatPathUtilities_12(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_13();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_13

// @f4 0x1412260c0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_14 {
void CombatPathT_GetClassType_CombatPathUtilities_14();

void CombatPathT_GetObjectType_CombatPathUtilities_13(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_14();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_14

// @f4 0x1412260d0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_15 {
void CombatPathT_GetClassType_CombatPathUtilities_15();

void CombatPathT_GetObjectType_CombatPathUtilities_14(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_15();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_15

// @f4 0x1412260e0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_16 {
void CombatPathT_GetClassType_CombatPathUtilities_16();

void CombatPathT_GetObjectType_CombatPathUtilities_15(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_16();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_16

// @f4 0x1412260f0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_17 {
void CombatPathT_GetClassType_CombatPathUtilities_17();

void CombatPathT_GetObjectType_CombatPathUtilities_16(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_17();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_17

// @f4 0x141226100
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_18 {
void CombatPathT_GetClassType_CombatPathUtilities_18();

void CombatPathT_GetObjectType_CombatPathUtilities_17(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_18();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_18

// @f4 0x141226110
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_19 {
void CombatPathT_GetClassType_CombatPathUtilities_19();

void CombatPathT_GetObjectType_CombatPathUtilities_18(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_19();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_19

// @f4 0x141226120
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_20 {
void CombatPathT_GetClassType_CombatPathUtilities_20();

void CombatPathT_GetObjectType_CombatPathUtilities_19(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_20();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_20

// @f4 0x141226130
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_21 {
void CombatPathT_GetClassType_CombatPathUtilities_21();

void CombatPathT_GetObjectType_CombatPathUtilities_20(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_21();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_21

// @f4 0x141226140
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_22 {
void CombatPathT_GetClassType_CombatPathUtilities_22();

void CombatPathT_GetObjectType_CombatPathUtilities_21(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_22();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_22

// @f4 0x141226150
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_23 {
void CombatPathT_GetClassType_CombatPathUtilities_23();

void CombatPathT_GetObjectType_CombatPathUtilities_22(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_23();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_23

// @f4 0x141226160
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_24 {
void CombatPathT_GetClassType_CombatPathUtilities_24();

void CombatPathT_GetObjectType_CombatPathUtilities_23(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_24();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_24

// @f4 0x141226170
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_25 {
void CombatPathT_GetClassType_CombatPathUtilities_25();

void CombatPathT_GetObjectType_CombatPathUtilities_24(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_25();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_25

// @f4 0x141226180
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_26 {
void CombatPathT_GetClassType_CombatPathUtilities_26();

void CombatPathT_GetObjectType_CombatPathUtilities_25(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_26();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_26

// @f4 0x141226190
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_27 {
void CombatPathT_GetClassType_CombatPathUtilities_27();

void CombatPathT_GetObjectType_CombatPathUtilities_26(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_27();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_27

// @f4 0x1412261a0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_28 {
void CombatPathT_GetClassType_CombatPathUtilities_28();

void CombatPathT_GetObjectType_CombatPathUtilities_27(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_28();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_28

// @f4 0x1412261b0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_29 {
void CombatPathT_GetClassType_CombatPathUtilities_29();

void CombatPathT_GetObjectType_CombatPathUtilities_28(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_29();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_29

// @f4 0x1412261c0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_30 {
void CombatPathT_GetClassType_CombatPathUtilities_30();

void CombatPathT_GetObjectType_CombatPathUtilities_29(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_30();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_30

// @f4 0x1412261d0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_31 {
void CombatPathT_GetClassType_CombatPathUtilities_31();

void CombatPathT_GetObjectType_CombatPathUtilities_30(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_31();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_31

// @f4 0x1412261e0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_32 {
void CombatPathT_GetClassType_CombatPathUtilities_32();

void CombatPathT_GetObjectType_CombatPathUtilities_31(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_32();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_32

// @f4 0x1412261f0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_33 {
void CombatPathT_GetClassType_CombatPathUtilities_33();

void CombatPathT_GetObjectType_CombatPathUtilities_32(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_33();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_33

// @f4 0x141226200
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_34 {
void CombatPathT_GetClassType_CombatPathUtilities_34();

void CombatPathT_GetObjectType_CombatPathUtilities_33(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_34();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_34

// @f4 0x141226210
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_35 {
void CombatPathT_GetClassType_CombatPathUtilities_35();

void CombatPathT_GetObjectType_CombatPathUtilities_34(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_35();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_35

// @f4 0x141226220
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_36 {
void CombatPathT_GetClassType_CombatPathUtilities_36();

void CombatPathT_GetObjectType_CombatPathUtilities_35(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_36();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_36

// @f4 0x141226230
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_37 {
void CombatPathT_GetClassType_CombatPathUtilities_37();

void CombatPathT_GetObjectType_CombatPathUtilities_36(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_37();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_37

// @f4 0x141226240
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_38 {
void CombatPathT_GetClassType_CombatPathUtilities_38();

void CombatPathT_GetObjectType_CombatPathUtilities_37(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_38();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_38

// @f4 0x141226250
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_39 {
void CombatPathT_GetClassType_CombatPathUtilities_39();

void CombatPathT_GetObjectType_CombatPathUtilities_38(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_39();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_39

// @f4 0x141226260
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_40 {
void CombatPathT_GetClassType_CombatPathUtilities_40();

void CombatPathT_GetObjectType_CombatPathUtilities_39(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_40();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_40

// @f4 0x141226270
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_41 {
void CombatPathT_GetClassType_CombatPathUtilities_41();

void CombatPathT_GetObjectType_CombatPathUtilities_40(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_41();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_41

// @f4 0x141226280
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_42 {
void CombatPathT_GetClassType_CombatPathUtilities_42();

void CombatPathT_GetObjectType_CombatPathUtilities_41(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_42();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_42

// @f4 0x141226290
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_43 {
void CombatPathT_GetClassType_CombatPathUtilities_43();

void CombatPathT_GetObjectType_CombatPathUtilities_42(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_43();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_43

// @f4 0x1412262a0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_44 {
void CombatPathT_GetClassType_CombatPathUtilities_44();

void CombatPathT_GetObjectType_CombatPathUtilities_43(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_44();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_44

// @f4 0x1412262b0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_45 {
void CombatPathT_GetClassType_CombatPathUtilities_45();

void CombatPathT_GetObjectType_CombatPathUtilities_44(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_45();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_45

// @f4 0x1412262c0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_46 {
void CombatPathT_GetClassType_CombatPathUtilities_46();

void CombatPathT_GetObjectType_CombatPathUtilities_45(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_46();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_46

// @f4 0x1412262d0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_47 {
void CombatPathT_GetClassType_CombatPathUtilities_47();

void CombatPathT_GetObjectType_CombatPathUtilities_46(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_47();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_47

// @f4 0x1412262e0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_48 {
void CombatPathT_GetClassType_CombatPathUtilities_48();

void CombatPathT_GetObjectType_CombatPathUtilities_47(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_48();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_48

// @f4 0x1412262f0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_49 {
void CombatPathT_GetClassType_CombatPathUtilities_49();

void CombatPathT_GetObjectType_CombatPathUtilities_48(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_49();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_49

// @f4 0x141226300
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_50 {
void CombatPathT_GetClassType_CombatPathUtilities_50();

void CombatPathT_GetObjectType_CombatPathUtilities_49(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_50();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_50

// @f4 0x141226310
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_51 {
void CombatPathT_GetClassType_CombatPathUtilities_51();

void CombatPathT_GetObjectType_CombatPathUtilities_50(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_51();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_51

// @f4 0x141226320
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_52 {
void CombatPathT_GetClassType_CombatPathUtilities_52();

void CombatPathT_GetObjectType_CombatPathUtilities_51(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_52();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_52

// @f4 0x141226330
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_53 {
void CombatPathT_GetClassType_CombatPathUtilities_53();

void CombatPathT_GetObjectType_CombatPathUtilities_52(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_53();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_53

// @f4 0x141226340
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_54 {
void CombatPathT_GetClassType_CombatPathUtilities_54();

void CombatPathT_GetObjectType_CombatPathUtilities_53(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_54();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_54

// @f4 0x141226350
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_55 {
void CombatPathT_GetClassType_CombatPathUtilities_55();

void CombatPathT_GetObjectType_CombatPathUtilities_54(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_55();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_55

// @f4 0x141226360
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_56 {
void CombatPathT_GetClassType_CombatPathUtilities_56();

void CombatPathT_GetObjectType_CombatPathUtilities_55(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_56();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_56

// @f4 0x141226370
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_57 {
void CombatPathT_GetClassType_CombatPathUtilities_57();

void CombatPathT_GetObjectType_CombatPathUtilities_56(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_57();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_57

// @f4 0x141226380
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_58 {
void CombatPathT_GetClassType_CombatPathUtilities_58();

void CombatPathT_GetObjectType_CombatPathUtilities_57(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_58();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_58

// @f4 0x141226390
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_59 {
void CombatPathT_GetClassType_CombatPathUtilities_59();

void CombatPathT_GetObjectType_CombatPathUtilities_58(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_59();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_59

// @f4 0x1412263a0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_60 {
void CombatPathT_GetClassType_CombatPathUtilities_60();

void CombatPathT_GetObjectType_CombatPathUtilities_59(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_60();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_60

// @f4 0x1412263b0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_61 {
void CombatPathT_GetClassType_CombatPathUtilities_61();

void CombatPathT_GetObjectType_CombatPathUtilities_60(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_61();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_61

// @f4 0x1412263c0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_62 {
void CombatPathT_GetClassType_CombatPathUtilities_62();

void CombatPathT_GetObjectType_CombatPathUtilities_61(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_62();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_62

// @f4 0x1412263d0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_63 {
void CombatPathT_GetClassType_CombatPathUtilities_63();

void CombatPathT_GetObjectType_CombatPathUtilities_62(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_63();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_63

// @f4 0x1412263e0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_64 {
void CombatPathT_GetClassType_CombatPathUtilities_64();

void CombatPathT_GetObjectType_CombatPathUtilities_63(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_64();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_64

// @f4 0x1412263f0
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_65 {
void CombatPathT_GetClassType_CombatPathUtilities_65();

void CombatPathT_GetObjectType_CombatPathUtilities_64(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_65();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_65

// @f4 0x141226400
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_66 {
void CombatPathT_GetClassType_CombatPathUtilities_66();

void CombatPathT_GetObjectType_CombatPathUtilities_65(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_66();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_66

// @f4 0x141226410
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_67 {
void CombatPathT_GetClassType_CombatPathUtilities_67();

void CombatPathT_GetObjectType_CombatPathUtilities_66(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_67();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_67

// @f4 0x141226420
namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_68 {
void CombatPathT_GetClassType_CombatPathUtilities_68();

void CombatPathT_GetObjectType_CombatPathUtilities_67(void)
{
    CombatPathT_GetClassType_CombatPathUtilities_68();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPathUtilities_68

// @f4 0x141226430
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities {
extern "C" uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
extern "C" const char string_994[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatPathUtilities(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_994);
        CombatPathDestinationFollowActor_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationFollowActor_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities

// @f4 0x1412264a0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_2 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_2(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_2

// @f4 0x141226510
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_3 {
extern int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern int CombatPathDestinationLocation_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_3(void* a1, int a2)
{
    int& flag = CombatPathDestinationLocation_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd8;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_3

// @f4 0x141226580
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_4 {
extern "C" uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern "C" const char string_992[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatPathUtilities_4(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_992);
        CombatPathDestinationRef_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_4

// @f4 0x1412265f0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_5 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_532[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_5(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 224;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_5

// @f4 0x141226660
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_6 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_532[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_6(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 240;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_6

// @f4 0x1412266d0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_7 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_7(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 232;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_7

// @f4 0x141226740
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_8 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_991[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_8(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_991);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 216;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_8

// @f4 0x1412267b0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_9 {
extern "C" uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern "C" const char string_993[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatPathUtilities_9(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_993);
        CombatPathDestinationRefs_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_9

// @f4 0x141226820
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_10 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_10(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 224;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_10

// @f4 0x141226890
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_11 {
extern int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern int CombatPathDestinationLocation_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_11(void* a1, int a2)
{
    int& flag = CombatPathDestinationLocation_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd8;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_11

// @f4 0x141226900
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_12 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_12(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_12

// @f4 0x141226970
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_13 {
extern int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern int CombatPathDestinationLocation_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_13(void* a1, int a2)
{
    int& flag = CombatPathDestinationLocation_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd8;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_13

// @f4 0x1412269e0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_14 {
extern "C" uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern "C" const char string_992[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatPathUtilities_14(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_992);
        CombatPathDestinationRef_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_14

// @f4 0x141226a50
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_15 {
extern int CombatPathDestinationLocation_GetClassType_local_static_guard;
extern int CombatPathDestinationLocation_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_15(void* a1, int a2)
{
    int& flag = CombatPathDestinationLocation_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd8;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_15

// @f4 0x141226ac0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_16 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_991[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_16(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_991);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 240;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_16

// @f4 0x141226b30
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_17 {
extern "C" uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern "C" const char string_993[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathDestination_CombatPathUtilities_17(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathDestinationRefs_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_993);
        CombatPathDestinationRefs_GetClassType_uiclassType = v;
    } else {
        v = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_17

// @f4 0x141226ba0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_18 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_994[];
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_18(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_994);
        CombatPathDestinationFollowActor_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationFollowActor_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_18

// @f4 0x141226c10
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_19 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_19(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_19

// @f4 0x141226c80
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_20 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_20(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 160;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_20

// @f4 0x141226cf0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_21 {
struct CombatPathDestinationRef {
    const void* dispatch;
};

struct CombatPath {
    std::aligned_storage<0x98, 8>::type pathState;
    CombatPathDestinationRef destination;
};

extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
uint32_t CombatObjectBase_GenerateClassType(const char* name);

CombatPathDestinationRef* CombatPathT_GetPathDestination_CombatPathUtilities_21(CombatPath* path, uint32_t requestedType)
{
    const uint32_t initialized = CombatPathDestinationRef_GetClassType_local_static_guard;
    uint32_t destinationType;
    if (!(initialized & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard = initialized | 1;
        destinationType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        CombatPathDestinationRef_GetClassType_uiclassType = destinationType;
    } else {
        destinationType = CombatPathDestinationRef_GetClassType_uiclassType;
    }

    if (destinationType == requestedType && path)
        return &path->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_21

// @f4 0x141226d60
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_22 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_532[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_22(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 168;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_22

// @f4 0x141226dd0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_23 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_532[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_23(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_23

// @f4 0x141226e40
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_24 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_24(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_24

// @f4 0x141226eb0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_25 {
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;  // guard bit of the type id
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;  // type id of CombatPathDestinationLocations

// Path destination made of a list of locations.  src: RTTI
class CombatPathDestinationLocations
{
public:
    // Type id, computed on first use.
    static uint32_t TypeID()
    {
        if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
            CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
        }
        return CombatPathDestinationLocations_GetClassType_uiclassType;
    }

    void* unk00;
};

// The path parts in front of the destination (0xa0 bytes).
class CombatPathBase
{
public:
    virtual ~CombatPathBase();
    uint8_t unk08[0x98];
};

// Combat path whose destination part sits at 0xa0.
class CombatPathToLocations : public CombatPathBase, public CombatPathDestinationLocations
{
public:
    virtual void* CombatPathT_GetPathDestination_CombatPathUtilities_25(uint32_t typeID);
};

// Returns the destination part when asked for its type, otherwise null.
void* CombatPathToLocations::CombatPathT_GetPathDestination_CombatPathUtilities_25(uint32_t typeID)
{
    if (CombatPathDestinationLocations::TypeID() == typeID)
        return static_cast<CombatPathDestinationLocations*>(this);
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_25

// @f4 0x141226f20
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_26 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_993[];
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_26(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_993);
        CombatPathDestinationRefs_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_26

// @f4 0x141226f90
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_27 {
// CombatPathT virtual function slot 8: returns the path's CombatPathDestinationLocation part when asked for that
// type id (looked up by name once), else null.  The path class is a stand-in for the CombatPathT specialisation.
// src: RTTI (owner and type name)

uint32_t CombatObjectBase_GenerateClassType(const char* a_typeName);  // type id for a name

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;  // guard of the cached type id
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;  // cached type id

class CombatPathDestinationLocation  // src: RTTI
{
public:
	uint64_t unk00;  // 00
};

class CombatPathCore
{
public:
	virtual void Unk00();

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
};

class CombatPathLocation : public CombatPathCore, public CombatPathDestinationLocation
{
public:
	void* CombatPathT_GetPathDestination_CombatPathUtilities_27(uint32_t a_typeID);
};

void* CombatPathLocation::CombatPathT_GetPathDestination_CombatPathUtilities_27(uint32_t a_typeID)
{
	uint32_t guard = CombatPathDestinationLocation_GetClassType_local_static_guard;
	uint32_t typeID;
	if (!(guard & 1)) {
		CombatPathDestinationLocation_GetClassType_local_static_guard = guard | 1;
		typeID = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
		CombatPathDestinationLocation_GetClassType_uiclassType = typeID;
	} else {
		typeID = CombatPathDestinationLocation_GetClassType_uiclassType;
	}
	if (typeID == a_typeID)
		return static_cast<CombatPathDestinationLocation*>(this);
	return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_27

// @f4 0x141227000
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_28 {
struct CombatPathDestinationLocation;

struct RotatingCombatPath
{
    CombatPathDestinationLocation* Destination()
    {
        const size_t destinationOffset = 0xa0;
        return reinterpret_cast<CombatPathDestinationLocation*>(reinterpret_cast<char*>(this) + destinationOffset);
    }
};

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t DestinationLocationType()
{
    uint32_t type;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        type = CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    else
    {
        type = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    return type;
}

CombatPathDestinationLocation* CombatPathT_GetPathDestination_CombatPathUtilities_28(RotatingCombatPath* path, uint32_t requestedType)
{
    if (DestinationLocationType() == requestedType && path)
        return path->Destination();
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_28

// @f4 0x141227070
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_29 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_29(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_29

// @f4 0x1412270e0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_30 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_30(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 160;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_30

// @f4 0x141227150
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_31 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_992[];
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_31(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_992);
        CombatPathDestinationRef_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_31

// @f4 0x1412271c0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_32 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_32(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 160;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_32

// @f4 0x141227230
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_33 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_991[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_33(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_991);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_33

// @f4 0x1412272a0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_34 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_993[];
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_34(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_993);
        CombatPathDestinationRefs_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_34

// @f4 0x141227310
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_35 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_994[];
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_35(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_994);
        CombatPathDestinationFollowActor_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationFollowActor_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_35

// @f4 0x141227380
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_36 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_36(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_36

// @f4 0x1412273f0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_37 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

struct Location
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatPathUtilities_37(Location* object, uint32_t typeId)
{
    uint32_t flags = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown080;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_37

// @f4 0x141227460
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_38 {
extern const char string_992[];  // "CombatPathDestinationRef"
extern unsigned int CombatPathDestinationRef_GetClassType_uiclassType;  // cached class type of the destination
extern unsigned int CombatPathDestinationRef_GetClassType_local_static_guard;  // local static guard of the class type

// CombatObjectBase::GenerateClassType  // src: PDB 1.10.155
unsigned int CombatObjectBase_GenerateClassType(const char* apName);

// CombatPathDestinationRef, embedded in the path object as a base subobject at +0x78.  // src: PDB 1.10.155
struct CombatPathDestinationRef
{
    virtual void UpdateRef(void* apPath, void* apTarget);
};

// CombatPathT<CombatCoveredPath,CombatPathRequestFlight,CombatPathDestinationRef>  // src: PDB 1.10.155
struct CombatPathT_FlightRef
{
    unsigned char coveredPathState[0x78];  // CombatCoveredPath base state
    CombatPathDestinationRef destination;  // embedded destination subobject
};

// Returns the destination subobject when auiType is the destination's class type, else null.
CombatPathDestinationRef* CombatPathT_GetPathDestination_CombatPathUtilities_38(CombatPathT_FlightRef* apPath, unsigned int auiType)
{
    unsigned int classType;
    if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        classType = CombatObjectBase_GenerateClassType(string_992);
        CombatPathDestinationRef_GetClassType_uiclassType = classType;
    }
    else
    {
        classType = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (classType == auiType && apPath != nullptr)
        return &apPath->destination;
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_38

// @f4 0x1412274d0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_39 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_532[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_39(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 136;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_39

// @f4 0x141227540
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_40 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_532[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_40(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 152;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_40

// @f4 0x1412275b0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_41 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_41(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 144;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_41

// @f4 0x141227620
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_42 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_991[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_42(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_991);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_42

// @f4 0x141227690
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_43 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_993[];
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_43(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_993);
        CombatPathDestinationRefs_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_43

// @f4 0x141227700
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_44 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_44(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 136;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_44

// @f4 0x141227770
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_45 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_45(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_45

// @f4 0x1412277e0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_46 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_46(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_46

// @f4 0x141227850
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_47 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_47(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_47

// @f4 0x1412278c0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_48 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_992[];
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_48(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_992);
        CombatPathDestinationRef_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_48

// @f4 0x141227930
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_49 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_49(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_49

// @f4 0x1412279a0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_50 {
// ?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations,
// virtual function slot 8.  Resolves the destination-locations subobject by its cached type id.
// src: RTTI (vtable/class key in the executable)

extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;  // one-time initialization flag
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;  // cached type id of "CombatPathDestinationLocations"

uint32_t CombatObjectBase_GenerateClassType(const char* name);

// The covered combat path and its destination block.  src: RTTI
struct CombatPathT {
    void* vftable;                  // +0x00
    uint64_t unk08;                 // +0x08
    uint64_t unk10;                 // +0x10
    uint64_t unk18;                 // +0x18
    uint64_t unk20;                 // +0x20
    uint64_t unk28;                 // +0x28
    uint64_t unk30;                 // +0x30
    uint64_t unk38;                 // +0x38
    uint64_t unk40;                 // +0x40
    uint64_t unk48;                 // +0x48
    uint64_t unk50;                 // +0x50
    uint64_t unk58;                 // +0x58
    uint64_t unk60;                 // +0x60
    uint64_t unk68;                 // +0x68
    uint64_t unk70;                 // +0x70
    void* destinationVftable;       // +0x78
    float unk80;                    // +0x80
    float unk84;                    // +0x84
    float unk88;                    // +0x88
    float unk8C;                    // +0x8C
    void* unk90;                    // +0x90
    void* destination;              // +0x98
};

void* CombatPathT_GetPathDestination_CombatPathUtilities_50(CombatPathT* self, uint32_t typeId)
{
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    if (CombatPathDestinationLocations_GetClassType_uiclassType == typeId && self)
        return &self->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_50

// @f4 0x141227a10
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_51 {
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType( const char* name ) throw();

struct CombatCoveredPath // src: RTTI
{
    uint64_t unk00[15];
};

struct CombatPathRequestWeightedMultiGoal // src: RTTI
{
};

struct CombatPathDestinationRefs // src: RTTI
{
    uint64_t unk00;
};

template <class Path, class Request, class Destination>
struct CombatPathT : public Path, public Destination // src: RTTI
{
    Destination* GetPathDestination( uint32_t typeId );
};

template <class Path, class Request, class Destination>
Destination* CombatPathT<Path, Request, Destination>::GetPathDestination( uint32_t typeId )
{
    if ( ( CombatPathDestinationRefs_GetClassType_local_static_guard & 1 ) == 0 )
    {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType( "CombatPathDestinationRefs" );
    }
    if ( CombatPathDestinationRefs_GetClassType_uiclassType == typeId )
    {
        return static_cast<Destination*>( this );
    }
    return nullptr;
}

template struct CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>;
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_51

// @f4 0x141227a80
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_52 {
// src: RTTI (naming pattern of the CombatPathDestination*_QueryDestination family)
struct CombatPathWithFollowActor;
struct CombatPathDestinationFollowActor;

extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern "C" uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathDestinationFollowActor_GetClassType_uiclassType;

// Returns the follow-actor destination subobject when the requested type ID matches.
CombatPathDestinationFollowActor* CombatPathDestinationFollowActor_QueryDestination(
    CombatPathWithFollowActor* path, uint32_t typeID)
{
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
    }
    if (CombatPathDestinationFollowActor_GetClassType_uiclassType == typeID && path)
        return (CombatPathDestinationFollowActor*)((char*)path + 0x40);
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_52

// @f4 0x141227af0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_53 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_52(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_53

// @f4 0x141227b60
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_54 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

struct Location
{
    uint8_t unknown000[0x48];
    uint8_t unknown048;
};

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint8_t* CombatPathT_GetPathDestination_CombatPathUtilities_53(Location* object, uint32_t typeId)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeID == typeId && object != NULL)
        return &object->unknown048;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_54

// @f4 0x141227bd0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_55 {
// One-bit initialization guard and the cached RTTI type id for CombatPathDestinationRef.
// src: the two adjacent data symbols hold the guard and the lazily registered type id.
extern "C" int CombatPathDestinationRef_GetClassType_uiclassType;
extern "C" int CombatPathDestinationRef_GetClassType_local_static_guard;

// Registers a class name with the runtime type registry and returns its type id.
extern "C" int CombatObjectBase_GenerateClassType(const char* className);

// Stand-in for ?$CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>.
// The destination reference owned by the path lives at offset 0x40.
struct CombatPathTStandIn {
    int unk00;
};

// Returns the destination reference at +0x40 when the requested type matches this path's destination.
void* CombatPathT_GetPathDestination_CombatPathUtilities_54(void* self, int requestedType)
{
    int flags = CombatPathDestinationRef_GetClassType_local_static_guard;
    void* path = self;
    int wanted = requestedType;
    int typeId;
    if ((flags & 1) == 0) {
        CombatPathDestinationRef_GetClassType_local_static_guard = flags | 1;
        typeId = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        CombatPathDestinationRef_GetClassType_uiclassType = typeId;
    } else {
        typeId = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (typeId != wanted || path == nullptr)
        return nullptr;
    return (char*)path + 0x40;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_55

// @f4 0x141227c40
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_56 {
// Combat path destination with no target point.
struct CombatPathDestinationNone
{
    uint64_t data;
};

// Combat path assembled from a request part and a destination part (CombatPathT<...>).
struct CombatPathFlyingAttack
{
    uint8_t pad00[0x50];
    CombatPathDestinationNone destination;  // 0x50

    void* CombatPathT_GetPathDestination_CombatPathUtilities_55(uint32_t typeID);
};

extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;  // cached type ID of CombatPathDestinationNone
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;  // guard bits for the cached ID

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// Returns the destination part when asked for CombatPathDestinationNone by type ID, else null.
void* CombatPathFlyingAttack::CombatPathT_GetPathDestination_CombatPathUtilities_55(uint32_t typeID)
{
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == typeID && this)
        return &destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_56

// @f4 0x141227cb0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_57 {
// src: PDB 1.10.155 CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>
struct CombatPathTHover;

unsigned __fastcall CombatObjectBase_GenerateClassType(const char* aName);  // CombatObjectBase::GenerateClassType  // src: PDB 1.10.155

extern const char string_532[];  // "CombatPathDestinationNone"
extern unsigned CombatPathDestinationNone_GetClassType_uiclassType;
extern unsigned CombatPathDestinationNone_GetClassType_local_static_guard;

// CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathDestination  // src: PDB 1.10.155
CombatPathTHover* __fastcall CombatPathT_GetPathDestination_CombatPathUtilities_56(CombatPathTHover* thisPtr, unsigned int auiType)
{
    unsigned int ClassType;

    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1u;
        ClassType = CombatObjectBase_GenerateClassType(string_532);
        CombatPathDestinationNone_GetClassType_uiclassType = ClassType;
    }
    else
    {
        ClassType = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (ClassType == auiType && thisPtr != nullptr)
        return (CombatPathTHover*)((char*)thisPtr + 0x60);
    else
        return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_57

// @f4 0x141227d20
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_58 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_57(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 88;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_58

// @f4 0x141227d90
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_59 {
extern const char string_991[];  // "CombatPathDestinationLocations"
extern unsigned CombatPathDestinationLocations_GetClassType_uiclassType;
extern unsigned CombatPathDestinationLocations_GetClassType_local_static_guard;

extern unsigned CombatObjectBase_GenerateClassType(const char* className);  // src: PDB 1.10.155 CombatObjectBase::GenerateClassType

struct CombatPathDestinationLocations {};  // src: PDB 1.10.155

struct CombatPathMultiGoalLayout {
    unsigned char reserved[0x48];
    CombatPathDestinationLocations destinationLocations;
};

// CombatPathT<CombatPath,CombatPathRequestMultiGoal,CombatPathDestinationLocations>::GetPathDestination  // src: PDB 1.10.155
CombatPathDestinationLocations* CombatPathT_GetPathDestination_CombatPathUtilities_58(CombatPathMultiGoalLayout* thisPtr, unsigned int auiType) {
    unsigned int classType;
    if ((CombatPathDestinationLocations_GetClassType_local_static_guard & 1u) == 0) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1u;
        classType = CombatObjectBase_GenerateClassType(string_991);
        CombatPathDestinationLocations_GetClassType_uiclassType = classType;
    } else {
        classType = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (classType == auiType && thisPtr != nullptr)
        return &thisPtr->destinationLocations;
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_59

// @f4 0x141227e00
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_60 {
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;

struct CombatPathDestinationRefs {
    uint32_t refCount;
};

struct CombatPathWithRefs {
    void* vtable;
    uint8_t pathData[0x38];
    CombatPathDestinationRefs destination;
};

inline uint32_t GetCombatPathDestinationRefsNameID()
{
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}

// src: STRING "CombatPathDestinationRefs" (returns the destination part when the requested type id matches)
CombatPathDestinationRefs* CombatPathDestinationRefs_QueryDestination(CombatPathWithRefs* path, uint32_t typeId)
{
    if (GetCombatPathDestinationRefsNameID() == typeId && path)
        return &path->destination;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_60

// @f4 0x141227e70
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_61 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_59(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 80;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_61

// @f4 0x141227ee0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_62 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_60(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 72;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_62

// @f4 0x141227f50
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_63 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPathUtilities_61(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_63

// @f4 0x141227fc0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_64 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_62(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 72;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_64

// @f4 0x141228030
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_65 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_992[];
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_63(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_992);
        CombatPathDestinationRef_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRef_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_65

// @f4 0x1412280a0
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_66 {
struct CombatPathT_GetPathDestination_CombatPathUtilities_64_Path {
    uint8_t base[0x48];
    uint8_t destination[1];
};

uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;

// Returns the embedded destination when the requested type id is CombatPathDestinationLocation, otherwise null.
void* CombatPathT_GetPathDestination_CombatPathUtilities_64(CombatPathT_GetPathDestination_CombatPathUtilities_64_Path* path, uint32_t typeId)
{
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
    }
    if (CombatPathDestinationLocation_GetClassType_uiclassType == typeId && path) {
        return path->destination;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_66

// @f4 0x141228110
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_67 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_991[];
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocations_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_65(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_991);
        CombatPathDestinationLocations_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocations_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 96;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_67

// @f4 0x141228180
namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_68 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_993[];
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationRefs_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatPathUtilities_66(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_993);
        CombatPathDestinationRefs_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationRefs_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPathUtilities_68

// @f4 0x1412281f0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x118];
	Member118_Object k118;
};

unsigned int CombatPathRequestGeneric_GetClassType_CombatPathUtilities();

unsigned int CombatPathT_GetPathRequest_CombatPathUtilities(Object* apThis, unsigned int auiArg1)
{
	unsigned int r0 = CombatPathRequestGeneric_GetClassType_CombatPathUtilities();
	if ((unsigned int)r0 == (unsigned int)auiArg1)
	{
	if (apThis)
	{
	return (unsigned int)&apThis->k118;
	}
	}
	return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities

// @f4 0x141228230
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_2 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_986[];
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 272;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_2

// @f4 0x1412282a0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_3 {
extern "C" uint32_t CombatPathRequestFlight_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestFlight_GetClassType_uiclassType;
extern "C" const char string_986[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_3(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestFlight_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_986);
        CombatPathRequestFlight_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestFlight_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_3

// @f4 0x141228310
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_4 {
// reasoned name: virtual slot 16 of a CombatPathT instantiation (RTTI); returns the sub-object at 0x108 when the type id matches
int CombatObjectBase_GenerateClassType(const char* name) throw();
extern int CombatPathRequestFlight_GetClassType_uiclassType;
extern unsigned int CombatPathRequestFlight_GetClassType_local_static_guard;

char* CombatPathT_GetPathRequest_CombatPathUtilities_4(char* self, int typeId)
{
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    if (CombatPathRequestFlight_GetClassType_uiclassType == typeId && self) {
        return self + 0x108;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_4

// @f4 0x141228380
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_5 {
extern "C" uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestFlyingAttack_GetClassType_uiclassType;
extern "C" const char string_990[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_5(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_990);
        CombatPathRequestFlyingAttack_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestFlyingAttack_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_5

// @f4 0x1412283f0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_6 {
extern "C" uint32_t CombatPathRequestHover_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestHover_GetClassType_uiclassType;
extern "C" const char string_989[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_6(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestHover_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_989);
        CombatPathRequestHover_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestHover_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_6

// @f4 0x141228460
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_7 {
extern "C" uint32_t CombatPathRequestLanding_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestLanding_GetClassType_uiclassType;
extern "C" const char string_988[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_7(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestLanding_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_988);
        CombatPathRequestLanding_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestLanding_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_7

// @f4 0x1412284d0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_8 {
extern "C" uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
extern "C" const char string_983[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_8(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_983);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_8

// @f4 0x141228540
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_9 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_983[];
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

void* CombatPathT_GetPathRequest_CombatPathUtilities_9(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_983);
        CombatPathRequestMultiGoal_GetClassType_uiclassType = val;
    } else {
        val = CombatPathRequestMultiGoal_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 288;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_9

// @f4 0x1412285b0
namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_10 {
extern "C" uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathRequestOrbit_GetClassType_uiclassType;
extern "C" const char string_987[];
extern "C" uint32_t CombatObjectBase_GenerateClassType(const char* name);
void* CombatPathT_GetPathRequest_CombatPathUtilities_10(char* self, uint32_t id) {
    uint32_t v;
    if ((CombatPathRequestOrbit_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        v = CombatObjectBase_GenerateClassType(string_987);
        CombatPathRequestOrbit_GetClassType_uiclassType = v;
    } else {
        v = CombatPathRequestOrbit_GetClassType_uiclassType;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPathUtilities_10
