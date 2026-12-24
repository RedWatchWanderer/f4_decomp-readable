// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14252e1a0
namespace ns_MovementPathManagerAgentStaticAvoider_ctor {
struct Object;

struct Member40_Object
{
	char data[0x38];
};

struct Membera8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	void** pVtable20;
	void** pVtable28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	Member40_Object k40;
	unsigned int u78;
	char pad7c[0x2c];
	Membera8_Object ka8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned int uc0;
};

extern void* MovementPathManagerAgentStaticAvoider_vftable[];
extern void* MovementPathManagerAgentStaticAvoider_vftable_2[];
extern void* MovementPathManagerAgentStaticAvoider_vftable_3[];
extern void* MovementPathManagerAgentStaticAvoider_vftable_4[];
void MovementPathManagerAgent_ctor();
void MovementErrorTracker_ctor(void*);
void BSTArrayBase_ctor(void*);

Object* MovementPathManagerAgentStaticAvoider_ctor(Object* apThis)
{
	MovementPathManagerAgent_ctor();
	apThis->pVtable = MovementPathManagerAgentStaticAvoider_vftable;
	apThis->pVtable18 = MovementPathManagerAgentStaticAvoider_vftable_2;
	apThis->pVtable20 = MovementPathManagerAgentStaticAvoider_vftable_3;
	apThis->u30 = 0;
	apThis->pVtable28 = MovementPathManagerAgentStaticAvoider_vftable_4;
	apThis->u38 = 0;
	MovementErrorTracker_ctor(&apThis->k40);
	apThis->u78 = 0x80000000;
	BSTArrayBase_ctor(&apThis->ka8);
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	return apThis;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_ctor

// @f4 0x14252e350
namespace ns_MovementPathManagerAgentStaticAvoider_GetAgentType {
extern int S4_MovementPathManagerAgentStaticAvoider;
extern unsigned char typeString_MovementPathManagerAgentStaticAvoider[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString();

void* MovementPathManagerAgentStaticAvoider_GetAgentType()
{
    if ((S4_MovementPathManagerAgentStaticAvoider & 1) == 0)
    {
        S4_MovementPathManagerAgentStaticAvoider = S4_MovementPathManagerAgentStaticAvoider | 1;
        BSFixedString_ctor_char(typeString_MovementPathManagerAgentStaticAvoider, "Static Avoider");
        atexit_atonexit(atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString);
    }
    return typeString_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_GetAgentType

// @f4 0x14252e3b0
namespace ns_MovementPathManagerAgentStaticAvoider_QClassAgentType {
extern int S4_MovementPathManagerAgentStaticAvoider;
extern unsigned char typeString_MovementPathManagerAgentStaticAvoider[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString();

void* MovementPathManagerAgentStaticAvoider_QClassAgentType()
{
    if ((S4_MovementPathManagerAgentStaticAvoider & 1) == 0)
    {
        S4_MovementPathManagerAgentStaticAvoider = S4_MovementPathManagerAgentStaticAvoider | 1;
        BSFixedString_ctor_char(typeString_MovementPathManagerAgentStaticAvoider, "Static Avoider");
        atexit_atonexit(atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString);
    }
    return typeString_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_QClassAgentType

// @f4 0x14252e410
namespace ns_MovementPathManagerAgentStaticAvoider_GetAgentSaveType {
unsigned char MovementPathManagerAgentStaticAvoider_GetAgentSaveType()
{
    return 18;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_GetAgentSaveType

// @f4 0x14252e420
namespace ns_MovementPathManagerAgentStaticAvoider_QClassAgentSaveType {
// Returns a small constant tag.
unsigned char MovementPathManagerAgentStaticAvoider_QClassAgentSaveType()
{
    return 0x12;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_QClassAgentSaveType

// @f4 0x14252e430
namespace ns_MovementPathManagerAgentStaticAvoider_Activate {
class MovementPathManagerAgentStaticAvoider;

struct Source {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x30.
void MovementPathManagerAgentStaticAvoider_Activate(MovementPathManagerAgentStaticAvoider* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x30) = (*reinterpret_cast<Source**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_Activate

// @f4 0x14252e460
namespace ns_MovementPathManagerAgentStaticAvoider_Init {
class MovementPathManagerAgentStaticAvoider_Init_Interface
{
public:
    virtual void Unk00();
    virtual void Run(); // 0x08
};

// Reasoned: forwards to the interface member at 0x28.
struct MovementPathManagerAgentStaticAvoider_Init_Owner
{
    void MovementPathManagerAgentStaticAvoider_Init();

    uint8_t           unk00[0x28];
    MovementPathManagerAgentStaticAvoider_Init_Interface part; // 0x28
};

void MovementPathManagerAgentStaticAvoider_Init_Owner::MovementPathManagerAgentStaticAvoider_Init()
{
    part.Run();
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_Init

// @f4 0x14252e480
namespace ns_MovementPathManagerAgentStaticAvoider_RegisterWithController {
class MovementPathManagerAgentStaticAvoider;

extern const void* IMovementQueryStaticAvoider_TypeString;  // an interface id
extern const void* IMovementSetStaticAvoider_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Keeps the
// registry at +0x38 and asks it for its two interfaces, stored at +0x20 and +0x28.
void MovementPathManagerAgentStaticAvoider_RegisterWithController(MovementPathManagerAgentStaticAvoider* object, Registry* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry**>(bytes + 0x38) = registry;
    registry->Find(&IMovementQueryStaticAvoider_TypeString, bytes + 0x20);
    (*reinterpret_cast<Registry**>(bytes + 0x38))->Find(&IMovementSetStaticAvoider_TypeString, bytes + 0x28);
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_RegisterWithController

// @f4 0x14252e4d0
namespace ns_MovementPathManagerAgentStaticAvoider_UnregisterWithController {
class MovementPathManagerAgentStaticAvoider;

extern const void* IMovementQueryStaticAvoider_TypeString;  // an interface id
extern const void* IMovementSetStaticAvoider_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Withdraws
// its two interfaces from the registry kept at +0x38 and forgets the registry.
void MovementPathManagerAgentStaticAvoider_UnregisterWithController(MovementPathManagerAgentStaticAvoider* object)
{
    Registry*& registry = *reinterpret_cast<Registry**>(reinterpret_cast<char*>(object) + 0x38);
    if (registry) {
        registry->Remove(&IMovementQueryStaticAvoider_TypeString);
        registry->Remove(&IMovementSetStaticAvoider_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_UnregisterWithController

// @f4 0x14252e520
namespace ns_MovementPathManagerAgentStaticAvoider_SetNewPath {
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Acquire(T *p) { _InterlockedIncrement(&p->uiRefCount); }
  template <class T> static void Release(T *p) {
    if (_InterlockedDecrement(&p->uiRefCount) == 0)
      delete p;
  }
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) {
    T *pNew = aRhs.pObject;
    T *pOld = pObject;
    if (pNew != pOld) {
      if (pNew)
        RefCount::Acquire(pNew);
      pObject = pNew;
      if (pOld)
        RefCount::Release(pOld);
    }
    return *this;
  }
  T *pObject;
};

class IMovementParameters {
public:
  virtual ~IMovementParameters();
  virtual float GetDefaultSpeed() const;
  virtual float GetAcceleration() const;
  virtual float GetDeceleration() const;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long uiRefCount;
  char requestData[0x100 - 0xc];
  IMovementParameters *pMovementParameters;
};
class BSPathingSolution;

namespace Movement {
struct MaxSpeeds {
  MaxSpeeds() {
    for (int i = 0; i < 7; ++i)
      for (int j = 0; j < 4; ++j)
        speeds[i][j] = 0.0f;
  }
  float speeds[7][4];
};
}
namespace MovementUtils {
float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC);
float DenormalizeAcceleration(float afAcceleration, const Movement::MaxSpeeds &arCurrentMaxSpeeds);
bool EstimateTransitionDistance(float afCurrentSpeed, float afTargetSpeed, float afAcceleration,
                                float afDeceleration, float &arOutDistance, float &arOutTime);
}

class IMovementInterface {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual float GetCurrentSpeed() const;
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void GetMaxSpeeds(Movement::MaxSpeeds &arMaxSpeeds) const;
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual float GetScale() const;
};

extern const float fTotalDisplacementThresholdRadiusMultC_uValue_str;
extern const float fTotalTimeThresholdC_uValue_str;

class MovementAgent {
public:
  virtual ~MovementAgent();
  long uiRefCount;
  IMovementInterface *pMovementController;
};
class IMovementPathManagerAgent {
public:
  virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const BSTSmartPointer<BSPathingSolution> &aspPath) = 0;
};
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {};
class IMovementQueryStaticAvoider {
public:
  virtual ~IMovementQueryStaticAvoider();
};
class IMovementSetStaticAvoider {
public:
  virtual ~IMovementSetStaticAvoider();
  virtual void UpdateAvoidance();
};
class MovementPathManagerAgentStaticAvoider : public MovementPathManagerAgent,
                                              public IMovementQueryStaticAvoider,
                                              public IMovementSetStaticAvoider {
public:
  unsigned MyID;
  void *pRegisterInterface;
  char ErrorTracker[0x38];
  char AvoidNodes[0x38];
  BSTSmartPointer<BSPathingRequest> spRequest;
  float fErrorDistanceThreshold;
  float fErrorTimeThreshold;
  int eState;
  virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const BSTSmartPointer<BSPathingSolution> &);
};

// src: PC_PDB_2019 0x14252e520
void MovementPathManagerAgentStaticAvoider::SetNewPath(
    const BSTSmartPointer<BSPathingRequest> &aspRequest,
    const BSTSmartPointer<BSPathingSolution> &) {
  spRequest = aspRequest;
  float fScale = pMovementController->GetScale();
  float fMinDistance = fTotalDisplacementThresholdRadiusMultC_uValue_str * fScale;
  IMovementParameters *pParameters =
      spRequest.pObject ? spRequest.pObject->pMovementParameters : 0;
  Movement::MaxSpeeds maxSpeeds;
  pMovementController->GetMaxSpeeds(maxSpeeds);
  if (pParameters) {
    float fSpeed = MovementUtils::DenormalizeSpeed(pParameters->GetDefaultSpeed(), maxSpeeds, false);
    float fAcceleration = MovementUtils::DenormalizeAcceleration(pParameters->GetAcceleration(), maxSpeeds);
    float fDeceleration = MovementUtils::DenormalizeAcceleration(pParameters->GetDeceleration(), maxSpeeds);
    if (fAcceleration > 0.0f && fDeceleration > 0.0f) {
      MovementUtils::EstimateTransitionDistance(pMovementController->GetCurrentSpeed(), fSpeed,
                                                fAcceleration, fDeceleration,
                                                fErrorDistanceThreshold, fErrorTimeThreshold);
      if (fMinDistance > fErrorDistanceThreshold)
        fErrorDistanceThreshold = fMinDistance;
      if (fTotalTimeThresholdC_uValue_str > fErrorTimeThreshold)
        fErrorTimeThreshold = fTotalTimeThresholdC_uValue_str;
      UpdateAvoidance();
      return;
    }
  }
  fErrorDistanceThreshold = fMinDistance;
  fErrorTimeThreshold = fTotalTimeThresholdC_uValue_str;
  UpdateAvoidance();
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_SetNewPath

// @f4 0x14252ebb0
namespace ns_MovementPathManagerAgentStaticAvoider_ClearPath {
// src: modding community (a reference-counted object, deleting destructor in slot 0)
struct Object
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: RTTI
class MovementPathManagerAgentStaticAvoider
{
public:
    void ClearPath();

    uint8_t           unk00[0x98];
    Object* path; // 0x98
};

// Virtual slot 6: drops the path.
void MovementPathManagerAgentStaticAvoider::ClearPath()
{
    Object* old = path;
    if (old)
    {
        path = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_ClearPath

// @f4 0x14252ebf0
namespace ns_MovementPathManagerAgentStaticAvoider_GetErrorTracker {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* MovementPathManagerAgentStaticAvoider_GetErrorTracker(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_GetErrorTracker

// @f4 0x14252ec00
namespace ns_MovementPathManagerAgentStaticAvoider_GetIsBlocked {
class MovementPathManagerAgentStaticAvoider;

extern const float fAcceptableErrorRatioC_uValue_str;  // a scale factor (0.9)

// src: RTTI (slot 2 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Answers true
// while the value at +0x9C is below +0x3C and the scaled value at +0x48 is below +0x40.
bool MovementPathManagerAgentStaticAvoider_GetIsBlocked(MovementPathManagerAgentStaticAvoider* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    if (fields[0x9C / 4] >= fields[0x3C / 4] || fAcceptableErrorRatioC_uValue_str * fields[0x48 / 4] >= fields[0x40 / 4]) {
        return false;
    }
    return true;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_GetIsBlocked

// @f4 0x14252ec30
namespace ns_MovementPathManagerAgentStaticAvoider_GetHadTimeToFindErrors {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    int f50;
    unsigned char value54;
};

unsigned char MovementPathManagerAgentStaticAvoider_GetHadTimeToFindErrors(Getter* self) {
    return self->value54;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_GetHadTimeToFindErrors

// @f4 0x14252ec40
namespace ns_MovementPathManagerAgentStaticAvoider_ResetErrorTracker {
extern const float fTotalTimePaddingC_uValue_str;  // the extra avoidance radius

struct Owner {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void GetPosition(__m128* position);
};

void MovementErrorTracker_Reset(void* avoider, const __m128* position, float radius);

// src: RTTI (slot 1 of MovementPathManagerAgentStaticAvoider's vtable, a base at +0x18); the function's name is not
// known. Restarts the avoidance at the owner's position with the radius (+0x94 plus fTotalTimePaddingC_uValue_str).
void MovementPathManagerAgentStaticAvoider_ResetErrorTracker(char* base)
{
    __m128 position;
    (*reinterpret_cast<Owner**>(base - 0x18))->GetPosition(&position);
    MovementErrorTracker_Reset(base + 0x18, &position, fTotalTimePaddingC_uValue_str + *reinterpret_cast<float*>(base + 0x94));
    *reinterpret_cast<uint32_t*>(base + 0x98) = 0;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_ResetErrorTracker

// @f4 0x14252ec90
namespace ns_MovementPathManagerAgentStaticAvoider_SetTriggerPathFailure {
struct Cls {
    void* vtable;
    uint8_t unk00[0x90];
    uint32_t unk98;
};

extern "C" void MovementPathManagerAgentStaticAvoider_SetTriggerPathFailure(Cls* self, uint8_t flag)
{
    uint8_t cur = (self->unk98 == 0) ? 1 : 0;
    if (flag != cur) {
        reinterpret_cast<void(*)(Cls*)>(reinterpret_cast<void**>(self->vtable)[1])(self);
        self->unk98 = (flag == 0) ? 1 : 0;
    }
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_SetTriggerPathFailure

// @f4 0x14252ece0
namespace ns_MovementPathManagerAgentStaticAvoider_SaveGame {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 a 32-bit value, 12 a
// handle)
class StaticAvoiderSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void WriteHandle(const void* handle);
};

// src: RTTI (.?AVMovementPathManagerAgentStaticAvoider@@); fields from this function
struct MovementPathManagerAgentStaticAvoiderView {
    uint8_t unk00[0x40];
    uint8_t unk40[0x38];   // 40
    uint8_t unk78[0x38];   // 78
    uint8_t unkB0[8];      // B0 (a handle)
    float unkB8;           // B8
    float unkBC;           // BC
    uint32_t unkC0;        // C0
};

void MovementErrorTracker_Write(void* value, StaticAvoiderSaveStream* stream);   // saves the member at +0x40
void BSPathingStream_Trait_Write_MovementPathManagerAgentStaticAvoider(StaticAvoiderSaveStream* stream, void* value);   // saves the member at +0x78

// src: RTTI (slot 11 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Saves the
// members at +0x40 and +0x78, the handle at +0xB0, the floats at +0xB8 and +0xBC and the value at +0xC0.
void MovementPathManagerAgentStaticAvoider_SaveGame(MovementPathManagerAgentStaticAvoiderView* agent, StaticAvoiderSaveStream* stream)
{
    MovementErrorTracker_Write(agent->unk40, stream);
    BSPathingStream_Trait_Write_MovementPathManagerAgentStaticAvoider(stream, agent->unk78);
    stream->WriteHandle(agent->unkB0);
    stream->WriteFloat(agent->unkB8);
    stream->WriteFloat(agent->unkBC);
    stream->WriteUInt32(agent->unkC0);
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_SaveGame

// @f4 0x14252ed60
namespace ns_MovementPathManagerAgentStaticAvoider_LoadGame {
// src: reasoned layout from this function: the load stream's virtual readers (slot 1 a float, 4 a 32-bit value,
// 13 a handle)
class StaticAvoiderLoadStream {
public:
    virtual void v00();
    virtual void ReadFloat(float* value);
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void ReadHandle(void* handle);
};

// src: RTTI (.?AVMovementPathManagerAgentStaticAvoider@@); fields from this function
struct MovementPathManagerAgentStaticAvoiderLoadView {
    uint8_t unk00[0x40];
    uint8_t unk40[0x38];   // 40
    uint8_t unk78[0x38];   // 78
    uint8_t unkB0[8];      // B0 (a handle)
    float unkB8;           // B8
    float unkBC;           // BC
    uint32_t unkC0;        // C0
};

void MovementErrorTracker_Read(void* value, StaticAvoiderLoadStream* stream);   // loads the member at +0x40
void BSPathingStream_Trait_Read_MovementPathManagerAgentStaticAvoider(StaticAvoiderLoadStream* stream, void* value);   // loads the member at +0x78

// src: RTTI (slot 12 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Loads what
// slot 11 saves: the members at +0x40 and +0x78, the handle at +0xB0, the floats at +0xB8 and +0xBC and the value at
// +0xC0.
void MovementPathManagerAgentStaticAvoider_LoadGame(MovementPathManagerAgentStaticAvoiderLoadView* agent, StaticAvoiderLoadStream* stream)
{
    MovementErrorTracker_Read(agent->unk40, stream);
    BSPathingStream_Trait_Read_MovementPathManagerAgentStaticAvoider(stream, agent->unk78);
    stream->ReadHandle(agent->unkB0);
    stream->ReadFloat(&agent->unkB8);
    stream->ReadFloat(&agent->unkBC);
    uint32_t value;
    stream->ReadUInt32(&value);
    agent->unkC0 = value;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_LoadGame

// @f4 0x14252ee10
namespace ns_BSPathingStreamRead_ReadEnum_MovementPathManagerAgentStaticAvoider_STATE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementPathManagerAgentStaticAvoider_STATE(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementPathManagerAgentStaticAvoider_STATE

// @f4 0x14252ee50
namespace ns_AutoRegisterCreator_ctor_MovementPathManagerAgentStaticAvoider {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentStaticAvoider;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent > {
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
class AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252eea0
namespace ns_AutoRegisterFactory_ctor_MovementPathManagerAgentStaticAvoider {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentStaticAvoider;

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
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252eef0
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentStaticAvoider {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_570;
extern void* AutoRegisterMovementAgentCreator_vftable_13;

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
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentStaticAvoider(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_570;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_13;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252ef60
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_ctor

// @f4 0x14252efa0
namespace ns_BSTSmallArray_BSPathingAvoidNode_1_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_BSPathingAvoidNode_1_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTSmallArray_BSPathingAvoidNode_1_ctor
