// Functions of bspathfinding/MovementHandlerAgentDirectionPassThrough in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>

// @f4 0x142548490
namespace ns_MovementHandlerAgentDirectionPassThrough_ctor {
// src: RTTI (vtable symbol ??_7MovementHandlerAgentDirectionPassThrough@@6B@ at 0x1430349d8)
// Constructor of MovementHandlerAgentDirectionPassThrough: runs the base constructor, installs the
// class vtable in the first slot and stores the address of a second static table at offset 0x18.

void MovementHandlerAgent_ctor(void* self);

extern char MovementHandlerAgentDirectionPassThrough_vftable;
extern char MovementHandlerAgentDirectionPassThrough_vftable_2;

void* MovementHandlerAgentDirectionPassThrough_ctor(void* self)
{
    MovementHandlerAgent_ctor(self);
    *(void**)self = (void*)&MovementHandlerAgentDirectionPassThrough_vftable;
    *(void**)((char*)self + 0x18) = (void*)&MovementHandlerAgentDirectionPassThrough_vftable_2;
    return self;
}
}   // namespace ns_MovementHandlerAgentDirectionPassThrough_ctor

// @f4 0x1425484d0
namespace ns_MovementHandlerAgentDirectionPassThrough_GetAgentType {
extern int S4_MovementHandlerAgentDirectionPassThrough;
extern unsigned char typeString_MovementHandlerAgentDirectionPassThrough[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString();

void* MovementHandlerAgentDirectionPassThrough_GetAgentType()
{
    if ((S4_MovementHandlerAgentDirectionPassThrough & 1) == 0)
    {
        S4_MovementHandlerAgentDirectionPassThrough = S4_MovementHandlerAgentDirectionPassThrough | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentDirectionPassThrough, "Direction Pass Through");
        atexit_atonexit(atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentDirectionPassThrough;
}
}   // namespace ns_MovementHandlerAgentDirectionPassThrough_GetAgentType

// @f4 0x142548530
namespace ns_MovementHandlerAgentDirectionPassThrough_QClassAgentType {
extern int S4_MovementHandlerAgentDirectionPassThrough;
extern unsigned char typeString_MovementHandlerAgentDirectionPassThrough[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString();

void* MovementHandlerAgentDirectionPassThrough_QClassAgentType()
{
    if ((S4_MovementHandlerAgentDirectionPassThrough & 1) == 0)
    {
        S4_MovementHandlerAgentDirectionPassThrough = S4_MovementHandlerAgentDirectionPassThrough | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentDirectionPassThrough, "Direction Pass Through");
        atexit_atonexit(atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentDirectionPassThrough;
}
}   // namespace ns_MovementHandlerAgentDirectionPassThrough_QClassAgentType

// @f4 0x142548590
namespace ns_MovementHandlerAgentDirectionPassThrough_GetAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentDirectionPassThrough_GetAgentSaveType() { return 5; }
}   // namespace ns_MovementHandlerAgentDirectionPassThrough_GetAgentSaveType

// @f4 0x1425485a0
namespace ns_MovementHandlerAgentDirectionPassThrough_QClassAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentDirectionPassThrough_QClassAgentSaveType() { return 5; }
}   // namespace ns_MovementHandlerAgentDirectionPassThrough_QClassAgentSaveType

// @f4 0x1425485b0
namespace ns_MovementHandlerAgentDirectionPassThrough_UpdateSmallDelta {
struct IMovementState {
    void GetRotation(NiMatrix3& arRotation) const;
};

class ScrapHeap;
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

namespace VelocityObstacle {
    class ObstacleMovingSphere;
    class ObstaclePolygon;
}

class __declspec(align(16)) MovementVector {
public:
    NiPoint3A EulerAngles;
    float fSpeed;
};

struct MovementHandlerUpdateDataSmallDelta {
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> MovingSphereObstacles;
    BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> PolygonObstacles;
    MovementVector Translation;
    NiPoint3 Angle;
};

class __declspec(align(16)) MovementData {
public:
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

struct MovementHandlerOutputDataSmallDelta : MovementData {
    float fTimeDelta;
};

struct MovementHandlerAgentUpdateDataSmallDelta {
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned int uiUnknown08;
    const IMovementState* pMovementState;
};

class BSFixedString;

struct IMovementHandlerAgent {
    virtual ~IMovementHandlerAgent();
    virtual const BSFixedString& GetAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta&) = 0;
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

class MovementHandlerAgentDirectionPassThrough : public MovementHandlerAgent {
public:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

namespace MovementUtils {
    void ComputeRotationFromEulerAngles(float afZ, float afX, float afY, NiMatrix3& arResult);
}

// Q14: inline body of NiMatrix3::Transpose() (0x14013f260)
static inline NiMatrix3 TransposeNiMatrix3(const NiMatrix3& arMat)
{
    __m128 r0 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[0]);
    __m128 r1 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[1]);
    __m128 r2 = *reinterpret_cast<const __m128*>(&arMat.m_pEntry[2]);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    NiMatrix3 result;
    *reinterpret_cast<__m128*>(&result.m_pEntry[0]) = r0;
    *reinterpret_cast<__m128*>(&result.m_pEntry[1]) = r1;
    *reinterpret_cast<__m128*>(&result.m_pEntry[2]) = r2;
    return result;
}

// Q14: inline body of NiMatrix3::operator*(const NiMatrix3&) (0x14013e380),
// shaped with row-load staging for register coloring and addps operand tie-breaking
static inline NiMatrix3 MultiplyNiMatrix3(const NiMatrix3& arLhs, const NiMatrix3& arRhs)
{
    NiMatrix3 result;
    __m128 a0 = _mm_load_ps(arLhs.m_pEntry[0].m_pt);
    __m128 b0 = _mm_load_ps(arRhs.m_pEntry[0].m_pt);
    __m128 b1 = _mm_load_ps(arRhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0),
                _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), _mm_load_ps(arLhs.m_pEntry[1].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    __m128 b2 = _mm_load_ps(arRhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[1].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0),
                _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), _mm_load_ps(arLhs.m_pEntry[1].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    __m128 a1 = _mm_load_ps(arLhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[2].m_pt,
        _mm_add_ps(
            _mm_add_ps(
                _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1),
                _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), _mm_load_ps(arLhs.m_pEntry[0].m_pt))),
            _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xAA), _mm_load_ps(arLhs.m_pEntry[2].m_pt))));
    return result;
}

// src: PC_PDB_2019 0x1425485b0
void MovementHandlerAgentDirectionPassThrough::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiMatrix3 targetRot;
    NiMatrix3 currentRot;
    pMovementState->GetRotation(currentRot);
    const NiPoint3 angles = arUpdateData.rUpdateData.Translation.EulerAngles; // Q14: stages euler loads with transpose
    NiMatrix3 invCurrentRot = TransposeNiMatrix3(currentRot);

    MovementUtils::ComputeRotationFromEulerAngles(angles.z, angles.x, angles.y, targetRot);

    NiMatrix3 deltaRot = MultiplyNiMatrix3(invCurrentRot, targetRot);
    deltaRot.ToEulerAnglesZXY(
        arUpdateData.rOutputDataSoFar.MovementRotation.z,
        arUpdateData.rOutputDataSoFar.MovementRotation.x,
        arUpdateData.rOutputDataSoFar.MovementRotation.y);
}
}   // namespace ns_MovementHandlerAgentDirectionPassThrough_UpdateSmallDelta

// @f4 0x142548710
namespace ns_MovementHandlerAgentDirectionPassThrough_UpdateLargeDelta {
class MovementHandlerAgentDirectionPassThrough;

void MovementHandlerAgentDirectionPassThrough_UpdateLargeDelta(MovementHandlerAgentDirectionPassThrough*)
{
}
}   // namespace ns_MovementHandlerAgentDirectionPassThrough_UpdateLargeDelta

// @f4 0x142548720
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentDirectionPassThrough {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectionPassThrough;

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
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentDirectionPassThrough

// @f4 0x142548770
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentDirectionPassThrough {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectionPassThrough;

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
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentDirectionPassThrough

// @f4 0x1425487c0
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentDirectionPassThrough {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_590;
extern void* AutoRegisterMovementAgentCreator_vftable_21;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentDirectionPassThrough(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_590;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_21;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentDirectionPassThrough

// @f4 0x1425488a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentDirectionPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough

// @f4 0x1425488f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough

// @f4 0x142548940
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough

// @f4 0x142548990
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough {
class MovementAgent;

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
//   BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentDirectionPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentDirectionPassThrough

// @f4 0x1425489e0
namespace ns_MovementHandlerAgentDirectionPassThrough_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentDirectionPassThrough_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementHandlerAgent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MovementHandlerAgentDirectionPassThrough_scalar_deleting_dtor

// @f4 0x142548a40
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentDirectionPassThrough {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentDirectionPassThrough@@6B@
extern const void* const MovementHandlerAgentDirectionPassThrough_vftable[];
// src: RTTI vtable ??_7MovementHandlerAgentDirectionPassThrough@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentDirectionPassThrough_vftable_2[];

// MovementHandlerAgentDirectionPassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentDirectionPassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentDirectionPassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentDirectionPassThrough)
MovementHandlerAgentDirectionPassThrough* CreateMovementHandlerAgentDirectionPassThrough()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementHandlerAgentDirectionPassThrough* object = static_cast<MovementHandlerAgentDirectionPassThrough*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentDirectionPassThrough), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = MovementHandlerAgentDirectionPassThrough_vftable;
        object->vtableIMovementHandlerAgent = MovementHandlerAgentDirectionPassThrough_vftable_2;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentDirectionPassThrough

// @f4 0x142548ab0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentDirectionPassThrough {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentDirectionPassThrough(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentDirectionPassThrough
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")
