// Functions of bspathfinding/MovementTweenerAgentTargetPosAndVel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x14254f480
namespace ns_MovementTweenerAgentTargetPosAndVel_ctor {
// src: PC_PDB_2019 0x14254f480
extern "C" {
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() : x(NiPoint3_ZERO_2), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    char unk08[0x10];
};

class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState();
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    MovementTweenerAgent();
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent {
public:
    NiPoint3 p30;
    NiPoint3 p3c;
    unsigned int u48;
    NiPoint3 p4c;
    NiPoint3 p58;
    NiPoint3 p64;
    NiPoint3 p70;
    unsigned int u7c;
    unsigned int u80;
    unsigned int u84;
    char unk88[8];
    unsigned int u90;
    unsigned char b94;
    char unk95[3];
    unsigned long long q98;

    MovementTweenerAgentTargetPosAndVel();
};

// src: PC_PDB_2019 0x14254f480
MovementTweenerAgentTargetPosAndVel::MovementTweenerAgentTargetPosAndVel()
    : u48(0), u7c(0), u80(0), u84(0), u90(0), b94(0), q98(0) {}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_ctor

// @f4 0x14254f5e0
namespace ns_MovementTweenerAgentTargetPosAndVel_dtor {
uint64_t IMovementQueryTweenerState_dtor(uint64_t);
uint64_t IMovementSetCorrectionData_dtor(uint64_t);
uint64_t MovementTweenerAgent_dtor(uint64_t);
class DispatchInterface_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_2[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_3[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_4[];
extern unsigned char IMovementSetCorrectionData_TypeString[];
extern unsigned char IMovementQueryTweenerState_TypeString[];

uint64_t MovementTweenerAgentTargetPosAndVel_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_4);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    if (value5 == 0) {
        const uint64_t callResult1 = IMovementQueryTweenerState_dtor(arg1 + 0x28);
        const uint64_t callResult2 = IMovementSetCorrectionData_dtor(arg1 + 0x20);
        return MovementTweenerAgent_dtor(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_53*>(value5)->Invoke(reinterpret_cast<uintptr_t>(IMovementSetCorrectionData_TypeString));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_67*>(value8)->Invoke(reinterpret_cast<uintptr_t>(IMovementQueryTweenerState_TypeString));
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = 0;
    IMovementQueryTweenerState_dtor(arg1 + 0x28);
    IMovementSetCorrectionData_dtor(arg1 + 0x20);
    return MovementTweenerAgent_dtor(arg1);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_dtor

// @f4 0x14254f690
namespace ns_MovementTweenerAgentTargetPosAndVel_Activate {
class MovementTweenerAgentTargetPosAndVel;

struct Source {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x7C.
void MovementTweenerAgentTargetPosAndVel_Activate(MovementTweenerAgentTargetPosAndVel* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x7C) = (*reinterpret_cast<Source**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_Activate

// @f4 0x14254f6c0
namespace ns_MovementTweenerAgentTargetPosAndVel_Init {
extern "C" float NiPoint3_ZERO_2;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

// src: PDB 1.10.155
struct NiPoint3
{
	float x;
	float y;
	float z;

	void SetToZero()
	{
		x = NiPoint3_ZERO_2;
		y = NiPoint3_ZERO_y;
		z = NiPoint3_ZERO_z;
	}
};

// src: PDB 1.10.155
struct MovementTweenerAgentTargetPosAndVelStateData
{
	NiPoint3 PreviousLocation;
	NiPoint3 PreviousEuler;
	float fCurrentTime;
};

// The read stream dispatches through its vtable; the read routine lives at +0x50.
// src: PDB 1.10.155
struct BSPathingStreamRead
{
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void DoRead_11(bool* value) = 0;
};

// src: PDB 1.10.155
struct MovementTweenerAgentTargetPosAndVel
{
	unsigned char baseClasses[0x30];
	MovementTweenerAgentTargetPosAndVelStateData State;
	NiPoint3 GoalLocation;
	NiPoint3 EndVelocity;
	NiPoint3 GoalRotation;
	NiPoint3 EndRotSpeed;
	unsigned int MyID;
	float fStartTime;
	float fEndTime;
	float fStartTimeRotate;
	float fEndTimeRotate;
	float fClipTime;
	bool UpdateToFaceTarget;

	void Init(BSPathingStreamRead* arInitStream);
};

// MovementTweenerAgentTargetPosAndVel::Init
void MovementTweenerAgentTargetPosAndVel::Init(BSPathingStreamRead* arInitStream)
{
	State.fCurrentTime = 0.0f;
	State.PreviousLocation.SetToZero();
	State.PreviousEuler.SetToZero();
	GoalLocation.SetToZero();
	GoalRotation.SetToZero();
	EndVelocity.SetToZero();
	EndRotSpeed.SetToZero();
	fStartTime = 0.0f;
	fEndTime = 0.0f;
	fStartTimeRotate = 0.0f;
	fEndTimeRotate = 0.0f;
	fClipTime = 0.0f;
	arInitStream->DoRead_11(&UpdateToFaceTarget);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_Init

// @f4 0x14254f7e0
namespace ns_MovementTweenerAgentTargetPosAndVel_RegisterWithController {
class MovementTweenerAgentTargetPosAndVel;

extern const void* IMovementSetCorrectionData_TypeString;  // an interface id
extern const void* IMovementQueryTweenerState_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Keeps the registry at +0x98 and asks it
// for its two interfaces, stored at +0x20 and +0x28.
void MovementTweenerAgentTargetPosAndVel_RegisterWithController(MovementTweenerAgentTargetPosAndVel* object, Registry* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry**>(bytes + 0x98) = registry;
    registry->Find(&IMovementSetCorrectionData_TypeString, bytes + 0x20);
    (*reinterpret_cast<Registry**>(bytes + 0x98))->Find(&IMovementQueryTweenerState_TypeString, bytes + 0x28);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_RegisterWithController

// @f4 0x14254f830
namespace ns_MovementTweenerAgentTargetPosAndVel_UnregisterWithController {
// UnregisterWithController: MovementTweenerAgentTargetPosAndVel, virtual function slot 10: removes the
// agent's two interfaces from the movement controller and detaches from it.

struct InterfaceID
{
    unsigned char data[0x8];
};

extern InterfaceID IMovementSetCorrectionData_TypeString;
extern InterfaceID IMovementQueryTweenerState_TypeString;

class MovementControllerHost
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void UnregisterInterface(InterfaceID* a_id);
};

class MovementTweenerAgentTargetPosAndVel
{
public:
    void UnregisterWithController();

    unsigned char pad00[0x98];
    MovementControllerHost* controller;
};

void MovementTweenerAgentTargetPosAndVel::UnregisterWithController()
{
    if (controller) {
        controller->UnregisterInterface(&IMovementSetCorrectionData_TypeString);
        controller->UnregisterInterface(&IMovementQueryTweenerState_TypeString);
        controller = 0;
    }
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_UnregisterWithController

// @f4 0x14254f880
namespace ns_MovementTweenerAgentTargetPosAndVel_GetAgentType {
extern uint32_t S4_MovementTweenerAgentTargetPosAndVel;  // initialization guard bits
extern BSFixedString typeString_MovementTweenerAgentTargetPosAndVel;

void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString_address();
int atexit_atonexit(void (*function)());

// src: STRING "Target Pos and Vel" (returns the shared name string, interning it on first use)
BSFixedString* GetTargetPosAndVelName()
{
    if (!(S4_MovementTweenerAgentTargetPosAndVel & 1)) {
        S4_MovementTweenerAgentTargetPosAndVel |= 1;
        BSFixedString_ctor_char(&typeString_MovementTweenerAgentTargetPosAndVel, "Target Pos and Vel");
        atexit_atonexit(atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString_address);
    }
    return &typeString_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetAgentType

// @f4 0x14254f8e0
namespace ns_MovementTweenerAgentTargetPosAndVel_QClassAgentType {
extern int S4_MovementTweenerAgentTargetPosAndVel;
extern unsigned char typeString_MovementTweenerAgentTargetPosAndVel[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString();

void* MovementTweenerAgentTargetPosAndVel_QClassAgentType()
{
    if ((S4_MovementTweenerAgentTargetPosAndVel & 1) == 0)
    {
        S4_MovementTweenerAgentTargetPosAndVel = S4_MovementTweenerAgentTargetPosAndVel | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerAgentTargetPosAndVel, "Target Pos and Vel");
        atexit_atonexit(atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString);
    }
    return typeString_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_QClassAgentType

// @f4 0x14254f940
namespace ns_MovementTweenerAgentTargetPosAndVel_GetAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementTweenerAgentTargetPosAndVel_GetAgentSaveType() { return 20; }
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetAgentSaveType

// @f4 0x14254f950
namespace ns_MovementTweenerAgentTargetPosAndVel_QClassAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementTweenerAgentTargetPosAndVel_QClassAgentSaveType() { return 20; }
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_QClassAgentSaveType

// @f4 0x14254ffb0
namespace ns_MovementTweenerAgentTargetPosAndVel_SaveGame {
struct Object;
class Arg1;

struct Object
{
	char pad00[0x30];
	float f30;
	float f34;
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	float f5c;
	float f60;
	float f64;
	float f68;
	float f6c;
	float f70;
	float f74;
	float f78;
	char pad7c[0x4];
	float f80;
	float f84;
	float f88;
	float f8c;
	float f90;
	unsigned char u94;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(unsigned int);
};

void MovementTweenerAgentTargetPosAndVel_SaveGame(Object* apThis, Arg1* apArg1)
{
	apArg1->V1(apThis->f4c);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f54);
	apArg1->V1(apThis->f58);
	apArg1->V1(apThis->f5c);
	apArg1->V1(apThis->f60);
	apArg1->V1(apThis->f64);
	apArg1->V1(apThis->f68);
	apArg1->V1(apThis->f6c);
	apArg1->V1(apThis->f70);
	apArg1->V1(apThis->f74);
	apArg1->V1(apThis->f78);
	apArg1->V1(apThis->f80);
	apArg1->V1(apThis->f84);
	apArg1->V1(apThis->f90);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f34);
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V10(apThis->u94);
	apArg1->V1(apThis->f88);
	apArg1->V1(apThis->f8c);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_SaveGame

// @f4 0x142b3f240
namespace ns_init_DEG_15_MovementTweenerAgentTargetPosAndVel {
extern float DEG_1_MovementTweenerAgentTargetPosAndVel;
extern float real_41700000;
extern float DEG_15_MovementTweenerAgentTargetPosAndVel;

void init_DEG_15_MovementTweenerAgentTargetPosAndVel()
{
	DEG_15_MovementTweenerAgentTargetPosAndVel = real_41700000 * DEG_1_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_DEG_15_MovementTweenerAgentTargetPosAndVel

// @f4 0x142b3f260
namespace ns_init_DEG_1_MovementTweenerAgentTargetPosAndVel {
extern float DEG_TO_RAD_MovementTweenerAgentTargetPosAndVel;
extern float DEG_1_MovementTweenerAgentTargetPosAndVel;

void init_DEG_1_MovementTweenerAgentTargetPosAndVel()
{
    DEG_1_MovementTweenerAgentTargetPosAndVel = DEG_TO_RAD_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_DEG_1_MovementTweenerAgentTargetPosAndVel

// @f4 0x142b3f3a0
namespace ns_init_bContinueTweeningAfterTweenerEndS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bContinueTweeningAfterTweenerEndS;   // INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bContinueTweeningAfterTweenerEndS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at bContinueTweeningAfterTweenerEndS)
void InitINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bContinueTweeningAfterTweenerEndS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bContinueTweeningAfterTweenerEndS);
}
}   // namespace ns_init_bContinueTweeningAfterTweenerEndS

// @f4 0x142b3f400
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel {
extern float DEG_15_MovementTweenerAgentTargetPosAndVel;
extern float fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel()
{
    fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel = DEG_15_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel

// @f4 0x142b3f420
namespace ns_init_fMaxTweeningRotSpeedSC {
extern float TWOPI_MovementTweenerAgentTargetPosAndVel;
extern float fMaxTweeningRotSpeedSC;

void init_fMaxTweeningRotSpeedSC()
{
    fMaxTweeningRotSpeedSC = TWOPI_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_fMaxTweeningRotSpeedSC

// @f4 0x142b3f440
namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAgentTargetPosAndVel {
extern float DEG_1_MovementTweenerAgentTargetPosAndVel;
extern float fSmallAngleS_MovementTweenerAgentTargetPosAndVel;

void init_Movement_Constants_fSmallAngleS_MovementTweenerAgentTargetPosAndVel()
{
    fSmallAngleS_MovementTweenerAgentTargetPosAndVel = DEG_1_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAgentTargetPosAndVel

// @f4 0x142b3f460
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentTargetPosAndVel {
extern float DEG_1_MovementTweenerAgentTargetPosAndVel;
extern float fSmallAngleSpeedS_MovementTweenerAgentTargetPosAndVel;

void init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentTargetPosAndVel()
{
    fSmallAngleSpeedS_MovementTweenerAgentTargetPosAndVel = DEG_1_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentTargetPosAndVel

// @f4 0x142c03c60
namespace ns_atexit_autoRegisterMovementTweenerAgentTargetPosAndVel {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementTweenerAgentTargetPosAndVel;

void atexit_autoRegisterMovementTweenerAgentTargetPosAndVel()
{
    autoRegisterMovementTweenerAgentTargetPosAndVel = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementTweenerAgentTargetPosAndVel

// @f4 0x142c03c70
namespace ns_atexit_bContinueTweeningAfterTweenerEndS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bContinueTweeningAfterTweenerEndS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at bContinueTweeningAfterTweenerEndS)
void DestroyINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
	bContinueTweeningAfterTweenerEndS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bContinueTweeningAfterTweenerEndS));
	Setting_dtor(&bContinueTweeningAfterTweenerEndS);
}
}   // namespace ns_atexit_bContinueTweeningAfterTweenerEndS

// @f4 0x142c03cb0
namespace ns_atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementTweenerAgentTargetPosAndVel;
void BSFixedString_dtor(void *object);

void atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementTweenerAgentTargetPosAndVel); }
}   // namespace ns_atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString
