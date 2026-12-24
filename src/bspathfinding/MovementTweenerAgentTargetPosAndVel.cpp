// Functions of bspathfinding/MovementTweenerAgentTargetPosAndVel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x14254f480
namespace ns_MovementTweenerAgentTargetPosAndVel_ctor {
// src: PC_PDB_2019 0x14254f480
extern "C" {
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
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

extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_MovementAgent[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_IMovementTweenerAgent[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_IMovementSetCorrectionData[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_IMovementQueryTweenerState[];
extern unsigned char IMovementSetCorrectionData_TypeString[];
extern unsigned char IMovementQueryTweenerState_TypeString[];

uint64_t MovementTweenerAgentTargetPosAndVel_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_MovementAgent);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_IMovementTweenerAgent);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_IMovementSetCorrectionData);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_IMovementQueryTweenerState);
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
extern "C" float NiPoint3_ZERO;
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
		x = NiPoint3_ZERO;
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

// @f4 0x142550140
namespace ns_MovementTweenerAgentTargetPosAndVel_LoadGame {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);
    virtual void ReadUInt64(unsigned __int64& arValue);
    virtual void ReadInt64(__int64& arValue);
    virtual void ReadUInt32(unsigned int& arValue);
    virtual void ReadInt32(int& arValue);
    virtual void ReadUInt16(unsigned short& arValue);
    virtual void ReadInt16(short& arValue);
    virtual void ReadUInt8(unsigned char& arValue);
    virtual void ReadInt8(char& arValue);
    virtual void ReadBool(bool& arValue);
};

inline void LoadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

class IMovementControllerRegisterInterface;

class MovementTweenerAgent
{
public:
    virtual ~MovementTweenerAgent();

protected:
    unsigned int uiRefCount;
    void* pMovementController;
    void* pMovementAgentData;
};

class IMovementSetCorrectionData
{
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState
{
public:
    virtual ~IMovementQueryTweenerState();
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent,
                                            public IMovementSetCorrectionData,
                                            public IMovementQueryTweenerState
{
public:
    struct StateData
    {
        NiPoint3 Location;
        NiPoint3 Rotation;
        float fTime;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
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
    IMovementControllerRegisterInterface* pRegisterInterface;
};

// src: PC_PDB_2019 0x142550140
void MovementTweenerAgentTargetPosAndVel::LoadGame(BSPathingStreamRead& arStream)
{
    LoadPoint(arStream, GoalLocation);
    LoadPoint(arStream, EndVelocity);
    LoadPoint(arStream, GoalRotation);
    LoadPoint(arStream, EndRotSpeed);
    arStream.ReadFloat(fStartTime);
    arStream.ReadFloat(fEndTime);
    arStream.ReadFloat(fClipTime);
    arStream.ReadFloat(State.fTime);
    LoadPoint(arStream, State.Location);
    LoadPoint(arStream, State.Rotation);
    arStream.ReadBool(UpdateToFaceTarget);
    arStream.ReadFloat(fStartTimeRotate);
    arStream.ReadFloat(fEndTimeRotate);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_LoadGame

// @f4 0x1425502d0
namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrectionData {
struct Vec3
{
    float x, y, z;
};

struct Params
{
    char pad00[0x0c];
    Vec3 position;        // 0x0c
    char pad18[0x3c - 0x18];
    Vec3 velocity;        // 0x3c
    char pad48[0x54 - 0x48];
    Vec3 target;          // 0x54
    float values[5];                // 0x60
};

struct LocalAgent
{
    char pad00[0x20];
};

void MovementTweenerAgentTargetPosAndVel_SetCorrection(LocalAgent* self, Params* params, Vec3* position,
                   Vec3* velocity, Vec3* target,
                   float a, float b, float c, float d, float e);

struct Tweener
{
    LocalAgent* Agent() { return (LocalAgent*)((char*)this - 0x20); }
    void MovementTweenerAgentTargetPosAndVel_SetCorrectionData(Params* p);
};

void Tweener::MovementTweenerAgentTargetPosAndVel_SetCorrectionData(Params* p)
{
    MovementTweenerAgentTargetPosAndVel_SetCorrection(Agent(), p, &p->position, &p->velocity, &p->target,
                  p->values[0], p->values[1], p->values[2], p->values[3], p->values[4]);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrectionData

// @f4 0x142550330
namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerActive {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 1 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Answers whether
// the time at +0x20 lies in the window [+0x58, +0x5C).
bool MovementTweenerAgentTargetPosAndVel_GetTweenerActive(MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float time = fields[0x20 / 4];
    return time >= fields[0x58 / 4] && !(time >= fields[0x5C / 4]);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerActive

// @f4 0x142550350
namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 2 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Returns the time
// left until the end of the window (+0x5C minus +0x20), or 0 when none is left.
float MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining(MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float left = fields[0x5C / 4] - fields[0x20 / 4];
    if (left > 0.0f) {
        return left;
    }
    return 0.0f;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining

// @f4 0x142550370
namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrection {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    int m0;
    int m4;
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object6* m10;
    uint8_t pad18[0x18];
    unsigned char m30;
    uint8_t pad31[0xb];
    unsigned char m3c;
    uint8_t pad3d[0xf];
    int m4c;
    int m50;
    int m54;
    int m58;
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    int m74;
    int m78;
    uint8_t pad7c[0x4];
    float m80;
    float m84;
    float m88;
    float m8c;
    float m90;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
};

struct Object4
{
    int m0;
    int m4;
    int m8;
};

struct Object5
{
    int m0;
    int m4;
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, Object3*, Object4*);
    virtual void vf4(void*);
};

void MovementTweenerAgentTargetPosAndVel_SetCorrection(Object2* apArg1, Object* apArg2, Object3* apArg3, Object4* apArg4, Object5* apArg5, float apArg6, float apArg7, float apArg8, float apArg9, float apArg10)
{
    apArg1->m4c = apArg2->m0;
    apArg1->m50 = apArg2->m4;
    apArg1->m54 = apArg2->m8;
    apArg1->m64 = apArg3->m0;
    apArg1->m68 = apArg3->m4;
    apArg1->m6c = apArg3->m8;
    apArg1->m58 = apArg4->m0;
    apArg1->m5c = apArg4->m4;
    apArg1->m60 = apArg4->m8;
    apArg1->m70 = apArg5->m0;
    apArg1->m74 = apArg5->m4;
    (&apArg1->m78)[0] = apArg5->m8;
    Object6* value2 = apArg1->m10;
    apArg1->m80 = apArg6;
    apArg1->m84 = apArg7;
    apArg1->m88 = apArg8;
    apArg1->m8c = apArg9;
    apArg1->m90 = apArg10;
    value2->vf3(&apArg1->m30, apArg3, apArg4);
    apArg1->m10->vf4(&apArg1->m3c);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrection

// @f4 0x142550440
namespace ns_MovementTweenerAgentTargetPosAndVel_GetCorrectionLocations {
extern "C" {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern char  IMovementQueryAnimDeltas_TypeString;
}

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

static inline NiPoint3A operator-(NiPoint3A a, const NiPoint3A& b)
{
    *reinterpret_cast<__m128*>(&a) =
        _mm_sub_ps(*reinterpret_cast<const __m128*>(&a),
                   *reinterpret_cast<const __m128*>(&b));
    return a;
}

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface() {}
    virtual void* vf1() = 0;
    virtual void* vf2() = 0;
    virtual void* GetController(const char* a) = 0;   // +0x18
};

class IAnimDeltaInterface {
public:
    virtual ~IAnimDeltaInterface() {}
    virtual void vf1() = 0;
    virtual void GetAnimDeltas(float time, NiPoint3A& outDelta, NiPoint3A& outRotDelta) = 0;  // +0x10
};

class IMovementQueryInterface {
public:
    virtual ~IMovementQueryInterface() {}
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void GetCurrentLocation(NiPoint3A& out) = 0;  // +0x18
    virtual void GetCurrentEuler(NiPoint3A& out) = 0;     // +0x20
};

class MovementTweenerAgent {
public:
    virtual ~MovementTweenerAgent() {}
    uint64_t field08;
    IMovementQueryInterface* pQuery;
    uint64_t field18;
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData() {}
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState() {}
};

struct StateData {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t f12;
    uint32_t f16;
    uint32_t f20;
    float f24;
};

class MovementTweenerAgentTargetPosAndVel
    : public MovementTweenerAgent
    , public IMovementSetCorrectionData
    , public IMovementQueryTweenerState
{
public:
    StateData State;                                   // +0x30
    NiPoint3 GoalLocation;                             // +0x4C
    NiPoint3 EndVelocity;                              // +0x58
    NiPoint3 GoalRotation;                             // +0x64
    NiPoint3 EndRotSpeed;                              // +0x70
    uint32_t MyID;                                     // +0x7C
    float fStartTime;                                  // +0x80
    float fEndTime;                                    // +0x84
    float fStartTimeRotate;                            // +0x88
    float fEndTimeRotate;                              // +0x8C
    float fClipTime;                                   // +0x90
    bool UpdateToFaceTarget;                           // +0x94
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x98

    // src: PC_PDB_2019 0x142550440
    void GetCorrectionLocations(NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal);
};

void MovementTweenerAgentTargetPosAndVel::GetCorrectionLocations(
    NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal)
{
    NiPoint3A remainingAnimDelta(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    NiPoint3A remainingAnimRotDelta(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);

    IMovementControllerRegisterInterface* const reg = pRegisterInterface;
    if (reg) {
        void* const controller = reg->GetController(&IMovementQueryAnimDeltas_TypeString);
        if (controller) {
            static_cast<IAnimDeltaInterface*>(controller)->GetAnimDeltas(
                fClipTime - State.f24, remainingAnimDelta, remainingAnimRotDelta);
        }
    }

    NiPoint3A currentLocation;
    pQuery->GetCurrentLocation(currentLocation);

    arOutDeltaToGoal.x = GoalLocation.x;
    arOutDeltaToGoal.y = GoalLocation.y;
    arOutDeltaToGoal.z = GoalLocation.z;
    arOutDeltaToGoal = arOutDeltaToGoal - currentLocation;
    arOutDeltaToGoal = arOutDeltaToGoal - remainingAnimDelta;

    NiPoint3A currentEuler;
    pQuery->GetCurrentEuler(currentEuler);

    arOutDeltaRotToGoal.x = GoalRotation.x;
    arOutDeltaRotToGoal.y = GoalRotation.y;
    arOutDeltaRotToGoal.z = GoalRotation.z;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - currentEuler;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - remainingAnimRotDelta;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetCorrectionLocations

// @f4 0x142550560
namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel[];
extern const void* const AutoRegisterCreator_vftable_MovementTweenerAgentTargetPosAndVel[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_MovementTweenerAgentTargetPosAndVel;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x1425505b0
namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentTargetPosAndVel {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentTargetPosAndVel;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550600
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel {
// src: RTTI - vtables of AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>,
// BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> and AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>
extern void* AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementTweenerAgentTargetPosAndVel;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering movement-agent creator: only the vtable pointer is touched here.
struct AutoRegisterMovementAgentCreator {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(AutoRegisterMovementAgentCreator* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, AutoRegisterMovementAgentCreator** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator for MovementTweenerAgentTargetPosAndVel: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel(AutoRegisterMovementAgentCreator* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel;
    AutoRegisterMovementAgentCreator* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementTweenerAgentTargetPosAndVel;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550740
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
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
//   AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550790
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x1425507e0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct MovementAgentCreatorDispatch;
extern const MovementAgentCreatorDispatch IBSTCreator_MovementAgent_vftable;

struct MovementAgentCreator {
    const MovementAgentCreatorDispatch* dispatch;
};

MovementAgentCreator* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(MovementAgentCreator* creator, uint32_t deleteFlags)
{
    creator->dispatch = &IBSTCreator_MovementAgent_vftable;
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550830
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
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
//   BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550880
namespace ns_MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerAgentTargetPosAndVel_dtor(void*, int);

void* MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementTweenerAgentTargetPosAndVel_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor

// @f4 0x1425508e0
namespace ns_BSTDerivedCreator_Create_MovementTweenerAgentTargetPosAndVel {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentTargetPosAndVel;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementTweenerAgentTargetPosAndVel_ctor(void* memory);  // MovementTweenerAgentTargetPosAndVel's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerAgentTargetPosAndVel on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return MovementTweenerAgentTargetPosAndVel_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550930
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_MovementTweenerAgentTargetPosAndVel {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_MovementTweenerAgentTargetPosAndVel(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementTweenerAgentTargetPosAndVel
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142550950
namespace ns_MovementTweenerAgentTargetPosAndVel_StateData_Init {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	unsigned int u18;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void MovementTweenerAgentTargetPosAndVel_StateData_Init(Object* apThis)
{
	apThis->u18 = 0;
	apThis->f0 = NiPoint3_ZERO;
	apThis->f4 = NiPoint3_ZERO_y;
	apThis->f8 = NiPoint3_ZERO_z;
	apThis->fc = NiPoint3_ZERO;
	float v0 = NiPoint3_ZERO_y;
	apThis->f10 = v0;
	apThis->f14 = NiPoint3_ZERO_z;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_StateData_Init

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

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bContinueTweeningAfterTweenerEndS;   // INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bContinueTweeningAfterTweenerEndS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at bContinueTweeningAfterTweenerEndS)
void InitINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bContinueTweeningAfterTweenerEndS);
    etMemContextS = uiSaved;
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
