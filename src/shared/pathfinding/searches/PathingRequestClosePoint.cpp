// Functions of shared/pathfinding/searches/PathingRequestClosePoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include "shared/Factory.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "shared/RefObject.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSTDerivedCreator.h"
#include "types/IValidateGoalFunctor.h"
#include "enums/BSCRC32.h"
#include "BSPathingLocation.h"
#include "layout/BSTSmartPointer_IValidateGoalFunctor.h"
#include "layout/PathingRequestClosePoint.h"

// @f4 0x14078e5e0  shared/pathfinding/searches/PathingRequestClosePoint.cpp:35
namespace ns_PathingRequestClosePoint_ctor {

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : _ptr(0) {}

    T* _ptr;
};

// src: PC_PDB_2019 0x142488da0
class BSPathingLocation
{
public:
    BSPathingLocation();

    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t pNavMesh;             // 10
    uint64_t pNavMeshes;             // 18
    uint64_t spCell_pPtr;             // 20
    uint16_t usTriangle;             // 28
    uint8_t unk2A_0 : 1;        // 2A
    uint8_t bPreferred : 1;
    uint8_t unk2A_2 : 6;
    uint8_t uiClientData;              // 2B
    uint32_t unk2C;             // 2C
};

// src: PC_PDB_2019 0x14077b570
class PathingRequest
{
public:
    PathingRequest();
    virtual void Unk00();

    uint8_t unk08[0x7A];        // 08
    uint8_t unk82_0 : 1;        // 82
    uint8_t bClosePoint : 1;
    uint8_t unk82_2 : 6;
    uint8_t unk83[0xBD];        // 83
};

class PathingRequestClosePoint : public PathingRequest
{
public:
    PathingRequestClosePoint();
    virtual void Unk00();

    BSTSmartPointer<IValidateGoalFunctor> spValidGoalFunc;  // 140
    BSPathingLocation MinDistLoc;                           // 148
    float fMinDistance;                                     // 178
    float fMaxDistance;                                     // 17C
    bool bPreferredTrisOnly;                                // 180
    bool NonPreferredTrisOnly;                              // 181
    bool bStochastic;                                       // 182
    bool bSucceeded;                                        // 183
};

// src: PC_PDB_2019 0x14078e5e0
PathingRequestClosePoint::PathingRequestClosePoint() :
    fMinDistance(128.0f),
    fMaxDistance(2048.0f),
    bPreferredTrisOnly(false),
    NonPreferredTrisOnly(false),
    bStochastic(false),
    bSucceeded(false)
{
    BSPathingLocation* location = &MinDistLoc;
    location->bPreferred = 1;
    PathingRequest* request = this;
    request->bClosePoint = 1;
}
}   // namespace ns_PathingRequestClosePoint_ctor

// @f4 0x14078e650  shared/pathfinding/searches/PathingRequestClosePoint.cpp:55
extern "C" void PathingRequest_ctor_2(void* self, void* other);
extern "C" void BSPathingLocation_ctor_2(void* dst, void* src);
extern "C" void* PathingRequestClosePoint_vftable;

struct Cls {
    uint8_t unk00[0x140];
    void* spValidGoalFunc;
    uint8_t unk148[0x30];
    float fMinDistance;
    float fMaxDistance;
    uint8_t bPreferredTrisOnly;
    uint8_t NonPreferredTrisOnly;
    uint8_t bStochastic;
    uint8_t bSucceeded;
};

extern "C" Cls* PathingRequestClosePoint_ctor_2(Cls* self, Cls* other)
{
    PathingRequest_ctor_2(self, other);
    *reinterpret_cast<void**>(self) = &PathingRequestClosePoint_vftable;
    self->spValidGoalFunc = other->spValidGoalFunc;
    void* rax = other->spValidGoalFunc;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
    }
    BSPathingLocation_ctor_2(&self->unk148, &other->unk148);
    self->fMinDistance = other->fMinDistance;
    self->fMaxDistance = other->fMaxDistance;
    self->bPreferredTrisOnly = other->bPreferredTrisOnly;
    self->NonPreferredTrisOnly = other->NonPreferredTrisOnly;
    self->bStochastic = other->bStochastic;
    self->bSucceeded = other->bSucceeded;
    return self;
}

// @f4 0x14078e700  shared/pathfinding/searches/PathingRequestClosePoint.cpp:64
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer& operator=(const NiPointer& rhs) {
        T* other = rhs.pPtr;
        T* old = pPtr;
        if (other != old) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            pPtr = other;
            if (old && !_InterlockedDecrement(&old->refCount)) {
                delete old;
            }
        }
        return *this;
    }

    T* pPtr;
};

struct AnimState {
    void BSPathingLocation_operator_assign(const AnimState& other);

    uint8_t data[0x30];
};

struct GraphBase {
    void BSPathingRequest_CopyTo(GraphBase* target);

    uint8_t unk00[0x140];
};

struct GraphData : GraphBase {
    void PathingRequestClosePoint_CopyTo(GraphData* target);

    __forceinline void SetFirst(bool value) {
        bPreferredTrisOnly = value;
        if (value) {
            NonPreferredTrisOnly = false;
        }
    }
    __forceinline void SetSecond(bool value) {
        NonPreferredTrisOnly = value;
        if (value) {
            bPreferredTrisOnly = false;
        }
    }

    NiPointer<NiRefObject> graph;
    AnimState MinDistLoc;
    float fMinDistance;
    float fMaxDistance;
    bool bPreferredTrisOnly;
    bool NonPreferredTrisOnly;
    bool bStochastic;
    bool bSucceeded;
};

// Copies this graph's data into another.
void GraphData::PathingRequestClosePoint_CopyTo(GraphData* target) {
    BSPathingRequest_CopyTo(target);
    target->graph = graph;
    target->MinDistLoc.BSPathingLocation_operator_assign(MinDistLoc);
    target->fMinDistance = fMinDistance;
    target->fMaxDistance = fMaxDistance;
    target->SetFirst(bPreferredTrisOnly);
    target->SetSecond(NonPreferredTrisOnly);
    target->bStochastic = bStochastic;
    target->bSucceeded = bSucceeded;
}

// @f4 0x14078e7e0  shared/pathfinding/searches/PathingRequestClosePoint.cpp:138
class PathingRequestClosePoint_ValidateGoal_Check
{
public:
    virtual void Unk00();
    virtual bool ValidateGoalCandidate(); // 0x08
};

// Reasoned: the check at 0x140 (true without one).
struct PathingRequestClosePoint_ValidateGoal_Owner
{
    bool PathingRequestClosePoint_ValidateGoal();

    uint8_t               unk000[0x140];
    PathingRequestClosePoint_ValidateGoal_Check* check; // 0x140
};

bool PathingRequestClosePoint_ValidateGoal_Owner::PathingRequestClosePoint_ValidateGoal()
{
    if (check)
        return check->ValidateGoalCandidate();
    return true;
}

// @f4 0x14078e800  shared/pathfinding/searches/PathingRequestClosePoint.cpp:83
namespace ns_PathingRequestClosePoint_GetType {
extern int icrc_PathingRequestClosePoint;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestClosePoint_GetType()
{
    if (icrc_PathingRequestClosePoint == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosePoint, "PathingRequestClosePoint", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestClosePoint;
}
}   // namespace ns_PathingRequestClosePoint_GetType

// @f4 0x14078e840  shared/pathfinding/searches/PathingRequestClosePoint.cpp:90
namespace ns_PathingRequestClosePoint_GetClassType {
extern int icrc_PathingRequestClosePoint;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestClosePoint_GetClassType()
{
    if (icrc_PathingRequestClosePoint == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosePoint, "PathingRequestClosePoint", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestClosePoint;
}
}   // namespace ns_PathingRequestClosePoint_GetClassType

// @f4 0x14078e880  shared/pathfinding/searches/PathingRequestClosePoint.cpp:101
uint64_t PathingRequest_Write();
class DispatchInterface_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual bool DoWrite(uint32_t) = 0;
};
class DispatchInterface_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual bool DoWrite(uint32_t) = 0;
};
uint64_t BSPathingLocation_Write(uint64_t, uint64_t);
class DispatchInterface_73 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual bool DoWrite(uint32_t) = 0;
};
class DispatchInterface_8d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t DoWrite(uint32_t) = 0;
};

void PathingRequestClosePoint_Write(uint64_t self, uint64_t arStream)
{
    PathingRequest_Write();
    const float value3 = *reinterpret_cast<const float*>(self + 0x178);
    reinterpret_cast<DispatchInterface_23*>(arStream)->DoWrite(value3);
    const float value6 = *reinterpret_cast<const float*>(self + 0x17c);
    reinterpret_cast<DispatchInterface_34*>(arStream)->DoWrite(value6);
    const uint8_t preferredTrisOnly = *reinterpret_cast<const uint8_t*>(self + 0x180);
    reinterpret_cast<DispatchInterface_44*>(arStream)->DoWrite(static_cast<uint32_t>(preferredTrisOnly));
    const uint8_t nonPreferredTrisOnly = *reinterpret_cast<const uint8_t*>(self + 0x181);
    reinterpret_cast<DispatchInterface_54*>(arStream)->DoWrite(static_cast<uint32_t>(nonPreferredTrisOnly));
    BSPathingLocation_Write(self + 0x148, arStream);
    const uint8_t stochastic = *reinterpret_cast<const uint8_t*>(self + 0x182);
    reinterpret_cast<DispatchInterface_73*>(arStream)->DoWrite(static_cast<uint32_t>(stochastic));
    const uint8_t succeeded = *reinterpret_cast<const uint8_t*>(self + 0x183);
    reinterpret_cast<DispatchInterface_8d*>(arStream)->DoWrite(static_cast<uint32_t>(succeeded));
}

// @f4 0x14078e920  shared/pathfinding/searches/PathingRequestClosePoint.cpp:119
class BSPathingStreamRead;
struct Object;
class Type2_140;

class BSPathingStreamRead
{

public:
	virtual void V0();
	virtual void DoRead(void*);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(void*);
};

struct Member148_Object
{
	char data[0x30];
};

struct Member178_Object
{
	char data[0x4];
};

struct Member17c_Object
{
	char data[0x4];
};

struct Member180_Object
{
	char data[0x1];
};

struct Member181_Object
{
	char data[0x1];
};

struct Member182_Object
{
	char data[0x1];
};

struct Member183_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Type2_140* spValidGoalFunc;
	Member148_Object MinDistLoc;
	Member178_Object fMinDistance;
	Member17c_Object fMaxDistance;
	Member180_Object bPreferredTrisOnly;
	Member181_Object NonPreferredTrisOnly;
	Member182_Object bStochastic;
	Member183_Object k183;
};

class Type2_140
{

public:
	virtual ~Type2_140();
	volatile long uiRefCount;
};

void PathingRequest_Read();
void BSPathingLocation_Read(void*, BSPathingStreamRead*);

void PathingRequestClosePoint_Read(Object* apThis, BSPathingStreamRead* apArg1)
{
	PathingRequest_Read();
	Type2_140* p1402 = apThis->spValidGoalFunc;
	if (p1402)
	{
	apThis->spValidGoalFunc = 0;
	if (!_InterlockedDecrement(&p1402->uiRefCount))
	{
	delete p1402;
	}
	}
	apArg1->DoRead(&apThis->fMinDistance);
	apArg1->DoRead(&apThis->fMaxDistance);
	apArg1->V10(&apThis->bPreferredTrisOnly);
	apArg1->V10(&apThis->NonPreferredTrisOnly);
	BSPathingLocation_Read(&apThis->MinDistLoc, apArg1);
	apArg1->V10(&apThis->bStochastic);
	apArg1->V10(&apThis->k183);
}

// @f4 0x14078e9e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestClosePoint {
class PathingRequestClosePoint;

template<class Goal, class Search> class CombatPathingRequestGeneric;

struct CreatorTable {};
struct PathingFactoryManager
{
    void* dispatch;
    CreatorTable creators;
};

template<class Request, unsigned Capacity> class BSTSmartPointerPathingFactoryManager;

PathingFactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual BSPathingRequest* Create();

    explicit AutoRegisterFactory(const uint32_t& type)
    {
        AutoRegisterFactory* factory = this;
        BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(&BSTSingletonImplicit_QInstance_BSPathingRequest()->creators, &type, &factory);
    }

private:
    friend void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(CreatorTable*, const uint32_t*, AutoRegisterFactory**);
};

template<class Request, class Manager>
struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager>
{
    typedef AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager> Base;
public:
    virtual BSPathingRequest* Create();
    explicit AutoRegisterCreator(const uint32_t& type) : Base(type) {}
};

typedef BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> PathingManager;
typedef AutoRegisterCreator<PathingRequestClosePoint, PathingManager> ClosePointCreator;

ClosePointCreator* AutoRegisterCreator_ctor_PathingRequestClosePoint(ClosePointCreator* creator, const uint32_t& arIdentifier)
{
    creator->ClosePointCreator::AutoRegisterCreator(arIdentifier);
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestClosePoint

// @f4 0x14078ea30  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestClosePoint {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestClosePoint;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestClosePoint

// @f4 0x14078ea80  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestClosePoint;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestClosePoint;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* pTable;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;

    Factory* owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestClosePoint;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->pTable, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestClosePoint;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint

// @f4 0x14078ebd0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PathingRequestClosePoint {
// A reference-counted object; slot 0 is its deleting destructor.
struct IValidateGoalFunctor {
    virtual ~IValidateGoalFunctor();
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct BSTSmartPointer_IValidateGoalFunctor {
    IValidateGoalFunctor* pPtr;

    BSTSmartPointer_IValidateGoalFunctor* BSTSmartPointer_operator_assign_PathingRequestClosePoint(const BSTSmartPointer_IValidateGoalFunctor& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
BSTSmartPointer_IValidateGoalFunctor* BSTSmartPointer_IValidateGoalFunctor::BSTSmartPointer_operator_assign_PathingRequestClosePoint(const BSTSmartPointer_IValidateGoalFunctor& aRhs)
{
    IValidateGoalFunctor* newObject = aRhs.pPtr;
    IValidateGoalFunctor* ptmp = pPtr;
    if (newObject != ptmp)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        pPtr = newObject;
        if (ptmp != NULL && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
        {
            delete ptmp;
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequestClosePoint

// @f4 0x14078ec10  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* pPtr;

    RefPtr* BSTSmartPointer_operator_assign_PathingRequestClosePoint_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_PathingRequestClosePoint_2(RefObject* other)
{
    RefObject* ptmp = pPtr;
    if (other != ptmp) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        pPtr = other;
        if (ptmp && _InterlockedDecrement(&ptmp->refCount) == 0)
            delete ptmp;
    }
    return this;
}

// @f4 0x14078ec90
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosePoint {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosePoint(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosePoint

// @f4 0x14078ece0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosePoint {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosePoint(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosePoint

// @f4 0x14078ed30
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosePoint {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosePoint(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosePoint

// @f4 0x14078ed80

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestClosePoint_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x14078edd0
namespace ns_PathingRequestClosePoint_scalar_deleting_dtor {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct PathingRequestClosePoint_scalar_deleting_dtor_Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" void* PathingRequestClosePoint_scalar_deleting_dtor(layout::PathingRequestClosePoint* self, uint32_t flags)
{
    layout::PathingRequestClosePoint* p = self;
    BSPathingLocation_dtor(&p->MinDistLoc);

    PathingRequestClosePoint_scalar_deleting_dtor_Ref* ref = reinterpret_cast<PathingRequestClosePoint_scalar_deleting_dtor_Ref*>(p->spValidGoalFunc.pPtr);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(PathingRequestClosePoint_scalar_deleting_dtor_Ref*, int);
            ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(ref->vtable);
            fn(ref, 1);
        }
    }

    PathingRequest_dtor(self);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_PathingRequestClosePoint_scalar_deleting_dtor

// @f4 0x14078ee70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestClosePoint_BSPathingRequest_Create {
class MemoryManager;
class PathingRequestClosePoint;
class BSPathingRequest;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestClosePoint* PathingRequestClosePoint_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestClosePoint* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestClosePoint* BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x188;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return PathingRequestClosePoint_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestClosePoint_BSPathingRequest_Create

// @f4 0x14078eec0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestClosePoint_BSPathingRequest_Destroy(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14078eee0  shared/pathfinding/searches/PathingRequestClosePoint.h:67

extern "C" void PathingRequestClosePoint_SetValidateGoalFunctor(layout::PathingRequestClosePoint* self, RefCounted** src)
{
    RefCounted* incoming = *src;
    RefCounted* current = reinterpret_cast<RefCounted*>(self->spValidGoalFunc.pPtr);
    if (incoming == current) {
        return;
    }
    if (incoming != nullptr) {
        _InterlockedIncrement(&incoming->refCount);
    }
    self->spValidGoalFunc.pPtr = reinterpret_cast<IValidateGoalFunctor*>(incoming);
    if (current != nullptr) {
        if (_InterlockedDecrement(&current->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(RefCounted*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtbl[0]);
            release(current, 1);
        }
    }
}

// @f4 0x142a65e50  shared/pathfinding/searches/PathingRequestClosePoint.cpp:19
extern int icrc_PathingRequestClosePoint;
extern unsigned char autoRegisterPathingRequestClosePoint[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestClosePoint();

void init_autoRegisterPathingRequestClosePoint()
{
    if (icrc_PathingRequestClosePoint == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosePoint, "PathingRequestClosePoint", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosePoint(autoRegisterPathingRequestClosePoint, icrc_PathingRequestClosePoint);
    atexit_atonexit(atexit_autoRegisterPathingRequestClosePoint);
}

// @f4 0x142bbe340
namespace ns_atexit_autoRegisterPathingRequestClosePoint {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::autoRegisterPathingRequestClosePoint'

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestClosePoint;

void atexit_autoRegisterPathingRequestClosePoint()
{
    autoRegisterPathingRequestClosePoint = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestClosePoint
