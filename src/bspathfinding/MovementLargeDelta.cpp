// Functions of bspathfinding/MovementLargeDelta in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "enums/MovementLargeDelta.h"
#include "enums/BSContainer.h"
#include "layout/MovementLargeDelta_CurrentState.h"
#include "layout/MovementLargeDelta_DesiredState.h"
#include "layout/MovementLargeDelta_IdleSelectionData.h"

// @f4 0x1424f3260  bspathfinding/MovementLargeDelta.cpp:94
namespace ns_MovementLargeDelta_CurrentState_SaveGame {
struct CurrentState {
    uint32_t eFromSpeed;
    uint32_t eFromDirection;
};

extern "C" void MovementLargeDelta_CurrentState_SaveGame(CurrentState* self, void* arStream)
{
    void** vtable = *reinterpret_cast<void***>(arStream);
    typedef void (*Func)(void*, uint32_t);
    Func f = reinterpret_cast<Func>(vtable[4]);
    f(arStream, self->eFromSpeed);
    void** vtable2 = *reinterpret_cast<void***>(arStream);
    Func f2 = reinterpret_cast<Func>(vtable2[4]);
    f2(arStream, self->eFromDirection);
}
}   // namespace ns_MovementLargeDelta_CurrentState_SaveGame

// @f4 0x1424f32a0  bspathfinding/MovementLargeDelta.cpp:101
namespace ns_MovementLargeDelta_CurrentState_LoadGame {
struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* VTMethods_Data_Policy_Capacity;
    void (*func20)(void* self, uint32_t* out);
};

struct BSPathingStreamRead {
    VTable* vtable;
};

extern "C" void MovementLargeDelta_CurrentState_LoadGame(layout::MovementLargeDelta_CurrentState* out, BSPathingStreamRead& arStream)
{
    uint32_t value;
    arStream.vtable->func20(&arStream, &value);
    out->eFromSpeed = value;
    arStream.vtable->func20(&arStream, &value);
    out->eFromDirection = value;
}
}   // namespace ns_MovementLargeDelta_CurrentState_LoadGame

// @f4 0x1424f32f0  bspathfinding/MovementLargeDelta.cpp:118
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows MovementLargeDelta::DesiredState here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t eToSpeed;
    uint32_t eToDirection;
};

// Clears a spin lock, releasing its owning thread and lock count.
void MovementLargeDelta_DesiredState_Clear(PairOfUInt32* lock)
{
    lock->eToSpeed = 0;
    lock->eToDirection = 0;
}

// @f4 0x1424f3300  bspathfinding/MovementLargeDelta.cpp:125
namespace ns_MovementLargeDelta_DesiredState_SaveGame {
struct DesiredState {
    uint32_t eToSpeed;
    uint32_t eToDirection;
};

extern "C" void MovementLargeDelta_DesiredState_SaveGame(DesiredState* self, void* arStream)
{
    void** vtable = *reinterpret_cast<void***>(arStream);
    typedef void (*Func)(void*, uint32_t);
    Func f = reinterpret_cast<Func>(vtable[4]);
    f(arStream, self->eToSpeed);
    void** vtable2 = *reinterpret_cast<void***>(arStream);
    Func f2 = reinterpret_cast<Func>(vtable2[4]);
    f2(arStream, self->eToDirection);
}
}   // namespace ns_MovementLargeDelta_DesiredState_SaveGame

// @f4 0x1424f3340  bspathfinding/MovementLargeDelta.cpp:132
namespace ns_MovementLargeDelta_DesiredState_LoadGame {
struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* VTMethods_Data_Policy_Capacity;
    void (*func20)(void* self, uint32_t* out);
};

struct BSPathingStreamRead {
    VTable* vtable;
};

extern "C" void MovementLargeDelta_DesiredState_LoadGame(layout::MovementLargeDelta_DesiredState* out, BSPathingStreamRead& arStream)
{
    uint32_t value;
    arStream.vtable->func20(&arStream, &value);
    out->eToSpeed = value;
    arStream.vtable->func20(&arStream, &value);
    out->eToDirection = value;
}
}   // namespace ns_MovementLargeDelta_DesiredState_LoadGame

// @f4 0x1424f3390  bspathfinding/MovementLargeDelta.cpp:148
struct IdleSelectionData
{
    void MovementLargeDelta_IdleSelectionData_Clear();

    void* FromState; // 0x00
    void* ToState; // 0x08
};

// Clears both pointers.
void IdleSelectionData::MovementLargeDelta_IdleSelectionData_Clear()
{
    FromState = NULL;
    ToState = NULL;
}

// @f4 0x1424f33a0  bspathfinding/MovementLargeDelta.cpp:156
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool DoWrite(uint32_t value);
};

// Writes the record's four 32-bit values to the stream (its fifth virtual function), one after the other.
void MovementLargeDelta_IdleSelectionData_SaveGame(const layout::MovementLargeDelta_IdleSelectionData* record, Stream* arStream)
{
    arStream->DoWrite(static_cast<uint32_t>(record->FromState.eFromSpeed));
    arStream->DoWrite(static_cast<uint32_t>(record->FromState.eFromDirection));
    arStream->DoWrite(static_cast<uint32_t>(record->ToState.eToSpeed));
    arStream->DoWrite(static_cast<uint32_t>(record->ToState.eToDirection));
}

// @f4 0x1424f33f0  bspathfinding/MovementLargeDelta.cpp:163
class DispatchInterface_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual bool DoRead(uint64_t) = 0;
};

void MovementLargeDelta_IdleSelectionData_LoadGame(layout::MovementLargeDelta_IdleSelectionData* self, uint64_t arStream)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface_1b*>(arStream)->DoRead(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    self->FromState.eFromSpeed = value3;
    reinterpret_cast<DispatchInterface_2f*>(arStream)->DoRead(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    self->FromState.eFromDirection = value7;
    reinterpret_cast<DispatchInterface_44*>(arStream)->DoRead(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value11 = outputValue1;
    self->ToState.eToSpeed = value11;
    reinterpret_cast<DispatchInterface_59*>(arStream)->DoRead(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value15 = outputValue1;
    self->ToState.eToDirection = value15;
}

// @f4 0x1424f3490  bspathfinding/MovementLargeDelta.cpp:299
bool MovementLargeDelta_SetFromStateFromUInt32(uint32_t auiID, layout::MovementLargeDelta_CurrentState* arFromState)
{
    uint32_t group = auiID >> 16;
    bool valid = group < 3 && (auiID & 0xffff) < 4;
    if (valid) {
        arFromState->eFromSpeed = group;
        arFromState->eFromDirection = auiID & 0xffff;
    }
    return valid;
}

// @f4 0x1424f34c0  bspathfinding/MovementLargeDelta.cpp:314
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

uint8_t MovementLargeDelta_SetToStateFromUInt32(uint32_t auiID, layout::MovementLargeDelta_DesiredState* arToState)
{
    uint8_t valid = (auiID >> 0x10) < 3 && (auiID & 0xffff) < 7;
    if (valid) {
        arToState->eToSpeed = auiID >> 0x10;
        arToState->eToDirection = auiID & 0xffff;
    }
    return valid;
}

// @f4 0x1424f3830  bspathfinding/MovementLargeDelta.cpp:326
namespace ns_MovementLargeDelta_GenerateIdleSelectionString_CurrentState {
extern "C" unsigned char __ImageBase[];

int BSsprintf(char*, unsigned long long, const char*, ...);

struct MovementLargeDelta {
    struct CurrentState {
        int eFromSpeed;      // SPEED of the state we are coming from
        int eFromDirection;  // FROM_DIRECTION of that state
    };

    static void GenerateIdleSelectionString(const CurrentState& arFromState, char* apBuffer,
                                            unsigned int auiMaxBufferSize);
};

// src: PC_PDB_2019 0x1424f3830
void MovementLargeDelta::GenerateIdleSelectionString(const CurrentState& arFromState, char* apBuffer,
                                                     unsigned int auiMaxBufferSize)
{
    const char* const* speedNames = (const char* const*)(&__ImageBase[0x38a4818]);
    const char* const* directionNames = (const char* const*)(&__ImageBase[0x38a4830]);

    bool bfromSpeedNotZero = arFromState.eFromSpeed != ::MovementLargeDelta::STANDING;
    BSsprintf(apBuffer, auiMaxBufferSize, "%s%s%s", speedNames[arFromState.eFromSpeed],
              bfromSpeedNotZero ? "_" : "",
              bfromSpeedNotZero ? directionNames[arFromState.eFromDirection] : "");
}
}   // namespace ns_MovementLargeDelta_GenerateIdleSelectionString_CurrentState

// @f4 0x1424f38b0  bspathfinding/MovementLargeDelta.cpp:336
namespace ns_MovementLargeDelta_GenerateIdleSelectionString_DesiredState {
// src: PC_PDB_2019 0x1424f38b0

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (BSsprintf and its parameters)
int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

// the two tables of names (speeds and directions), globals the shared map does not name
extern const char* const SpeedNames[];
extern const char* const ToDirectionNames[];

// src: PDB 1.10.155 (the scope's enumerations, DesiredState and GenerateIdleSelectionString)
namespace MovementLargeDelta
{
enum SPEED
{
    STANDING = 0,
    WALKING = 1,
    RUNNING = 2,
    SPEED_COUNT = 3
};

enum TO_DIRECTION
{
    TO_FACING_FORWARD = 0,
    TO_STRAFING_RIGHT = 1,
    TO_STRAFING_BACKWARD = 2,
    TO_STRAFING_LEFT = 3,
    TO_FACING_RIGHT = 4,
    TO_FACING_BACKWARD = 5,
    TO_FACING_LEFT = 6,
    TO_DIRECTION_COUNT = 7
};

struct DesiredState
{
    SPEED eToSpeed;
    TO_DIRECTION eToDirection;
};

void GenerateIdleSelectionString(const DesiredState& arToState, char* apBuffer, unsigned int auiMaxBufferSize);

void GenerateIdleSelectionString(const DesiredState& arToState, char* apBuffer, unsigned int auiMaxBufferSize)
{
    const bool btoSpeedNotZero = arToState.eToSpeed != STANDING;
    const bool btoDirectionNotStrafing = arToState.eToDirection < TO_STRAFING_RIGHT || arToState.eToDirection > TO_STRAFING_LEFT;
    const char* pszDirection = (btoSpeedNotZero || btoDirectionNotStrafing) ? ToDirectionNames[arToState.eToDirection] : "";
    const char* pszSeparator = (btoSpeedNotZero || btoDirectionNotStrafing) ? "_" : "";
    BSsprintf(apBuffer, auiMaxBufferSize, "%s%s%s", SpeedNames[arToState.eToSpeed], pszSeparator, pszDirection);
}
}
}   // namespace ns_MovementLargeDelta_GenerateIdleSelectionString_DesiredState

// @f4 0x1424f3950  bspathfinding/MovementLargeDelta.cpp:170
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char MovementLargeDelta_IEnumVisitor_vftable[];
}

void MovementLargeDelta_IEnumVisitor_dtor(void* self)
{
    *(void**)self = MovementLargeDelta_IEnumVisitor_vftable;
}

// @f4 0x1424f3970  bspathfinding/MovementLargeDelta.cpp:348
struct SearchState
{
    uint32_t eFromSpeed;
    uint32_t eFromDirection;
};

namespace MovementLargeDelta {
struct IEnumVisitor
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual int unk10(SearchState* state) = 0;
};
}

void MovementLargeDelta_ForEachPossibleFromState(MovementLargeDelta::IEnumVisitor* arVisitor)
{
    SearchState fromState = {0, 0};
    int eres = arVisitor->unk10(&fromState);
    if (eres == BSContainer::Continue)
    {
        for (uint32_t j = 1; eres == BSContainer::Continue && j < 3; ++j)
        {
            fromState.eFromSpeed = j;
            for (uint32_t i = 0; eres == BSContainer::Continue && i < 4; ++i)
            {
                fromState.eFromDirection = i;
                eres = arVisitor->unk10(&fromState);
            }
        }
    }
}

// @f4 0x1424f39f0  bspathfinding/MovementLargeDelta.cpp:373
namespace ns_MovementLargeDelta_ForEachPossibleToState {
namespace MovementLargeDelta
{
// src: reasoned names for the two indices of a destination state
struct ToState
{
    unsigned int eToSpeed;
    unsigned int eToDirection;
};

// src: reasoned name for the visitor's continuation result
enum VisitResult
{
    kContinue = 1
};

// src: PC_PDB_2019 0x1424f39f0
struct IEnumVisitor
{
    virtual ~IEnumVisitor() = 0;
    virtual VisitResult Visit(const ToState& state) = 0; // src: reasoned from the state callback
};

void ForEachPossibleToState(IEnumVisitor& arVisitor);
}

// src: PC_PDB_2019 0x1424f39f0
void MovementLargeDelta::ForEachPossibleToState(MovementLargeDelta::IEnumVisitor& arVisitor)
{
    ToState toState = { 0, 0 };
    VisitResult result = arVisitor.Visit(toState);
    if (result == kContinue)
    {
        unsigned int j = 1;
        for (unsigned int index = 4; result == kContinue && index < 7; ++index)
        {
            toState.eToDirection = index;
            result = arVisitor.Visit(toState);
        }

        VisitResult groupResult = result;
        for (; groupResult == kContinue && j < 3; ++j)
        {
            toState.eToSpeed = j;
            for (unsigned int index = 0; groupResult == kContinue && index < 7; ++index)
            {
                toState.eToDirection = index;
                groupResult = arVisitor.Visit(toState);
            }
        }
    }
}
}   // namespace ns_MovementLargeDelta_ForEachPossibleToState

// @f4 0x1424f3ab0  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_FROM_DIRECTION {
// An object; slot 4 writes a 32-bit value and returns a status.
struct BSPathingStreamRead {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
    void* ReadEnum(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead::ReadEnum(uint32_t* areRetValue)
{
    uint32_t ivalue;
    void* status = GetValue(&ivalue);
    *areRetValue = ivalue;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_FROM_DIRECTION

// @f4 0x1424f3ad0  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_SPEED {
// An object; slot 4 writes a 32-bit value and returns a status.
struct BSPathingStreamRead {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
    void* ReadEnum(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead::ReadEnum(uint32_t* areRetValue)
{
    uint32_t ivalue;
    void* status = GetValue(&ivalue);
    *areRetValue = ivalue;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_SPEED

// @f4 0x1424f3af0  bspathfinding/bspathingstream.h:142
struct ValueReader
{
    void** dispatch;

    int Read(uint32_t& value)
    {
        typedef int (*ReadValue)(ValueReader*, uint32_t&);
        return reinterpret_cast<ReadValue>(dispatch[4])(this, value);
    }
};

int BSPathingStreamRead_ReadEnum_MovementLargeDelta_TO_DIRECTION(ValueReader* reader, uint32_t& areRetValue)
{
    uint32_t ivalue;
    const int status = reader->Read(ivalue);
    areRetValue = ivalue;
    return status;
}

// @f4 0x142b39a00  bscore/bscoremath.h:54
extern float DEG_1_MovementLargeDelta;
extern float DEG_135_MovementLargeDelta;

void init_DEG_135_MovementLargeDelta()
{
	DEG_135_MovementLargeDelta = 135.0f * DEG_1_MovementLargeDelta;
}

// @f4 0x142b39a20  bscore/bscoremath.h:47
extern float DEG_1_MovementLargeDelta;
extern float DEG_15_MovementLargeDelta;

void init_DEG_15_MovementLargeDelta()
{
	DEG_15_MovementLargeDelta = 15.0f * DEG_1_MovementLargeDelta;
}

// @f4 0x142b39a40  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementLargeDelta;
extern float DEG_1_MovementLargeDelta;

void init_DEG_1_MovementLargeDelta()
{
    DEG_1_MovementLargeDelta = DEG_TO_RAD_MovementLargeDelta;
}

// @f4 0x142b39a60  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementLargeDelta;
extern float fMaxAngleToConsiderForwardC_MovementLargeDelta;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementLargeDelta()
{
    fMaxAngleToConsiderForwardC_MovementLargeDelta = DEG_15_MovementLargeDelta;
}

// @f4 0x142b39a80  bspathfinding/MovementLargeDelta.cpp:57
extern float DEG_TO_RAD_MovementLargeDelta;
extern float fMaxForwardAngleSC;

void init_fMaxForwardAngleSC()
{
	fMaxForwardAngleSC = 15.0f * DEG_TO_RAD_MovementLargeDelta;
}

// @f4 0x142b39aa0  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementLargeDelta;
extern float fSmallAngleS_MovementLargeDelta;

void init_Movement_Constants_fSmallAngleS_MovementLargeDelta()
{
    fSmallAngleS_MovementLargeDelta = DEG_1_MovementLargeDelta;
}

// @f4 0x142b39ac0  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementLargeDelta;
extern float fSmallAngleSpeedS_MovementLargeDelta;

void init_Movement_Constants_fSmallAngleSpeedS_MovementLargeDelta()
{
    fSmallAngleSpeedS_MovementLargeDelta = DEG_1_MovementLargeDelta;
}
