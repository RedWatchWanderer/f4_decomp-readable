// Functions of bspathfinding/MovementLargeDelta in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1424f3260
namespace ns_MovementLargeDelta_CurrentState_SaveGame {
struct Src {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" void MovementLargeDelta_CurrentState_SaveGame(Src* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, uint32_t);
    Func f = reinterpret_cast<Func>(vtable[4]);
    f(obj, self->unk00);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    Func f2 = reinterpret_cast<Func>(vtable2[4]);
    f2(obj, self->unk04);
}
}   // namespace ns_MovementLargeDelta_CurrentState_SaveGame

// @f4 0x1424f32a0
namespace ns_MovementLargeDelta_CurrentState_LoadGame {
struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*func20)(void* self, uint32_t* out);
};

struct Object {
    VTable* vtable;
};

extern "C" void MovementLargeDelta_CurrentState_LoadGame(uint32_t* out, Object* obj)
{
    uint32_t value;
    obj->vtable->func20(obj, &value);
    out[0] = value;
    obj->vtable->func20(obj, &value);
    out[1] = value;
}
}   // namespace ns_MovementLargeDelta_CurrentState_LoadGame

// @f4 0x1424f32f0
namespace ns_MovementLargeDelta_DesiredState_Clear {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows MovementLargeDelta::DesiredState here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// Clears a spin lock, releasing its owning thread and lock count.
void MovementLargeDelta_DesiredState_Clear(PairOfUInt32* lock)
{
    lock->first = 0;
    lock->second = 0;
}
}   // namespace ns_MovementLargeDelta_DesiredState_Clear

// @f4 0x1424f3300
namespace ns_MovementLargeDelta_DesiredState_SaveGame {
struct Src {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" void MovementLargeDelta_DesiredState_SaveGame(Src* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, uint32_t);
    Func f = reinterpret_cast<Func>(vtable[4]);
    f(obj, self->unk00);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    Func f2 = reinterpret_cast<Func>(vtable2[4]);
    f2(obj, self->unk04);
}
}   // namespace ns_MovementLargeDelta_DesiredState_SaveGame

// @f4 0x1424f3340
namespace ns_MovementLargeDelta_DesiredState_LoadGame {
struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*func20)(void* self, uint32_t* out);
};

struct Object {
    VTable* vtable;
};

extern "C" void MovementLargeDelta_DesiredState_LoadGame(uint32_t* out, Object* obj)
{
    uint32_t value;
    obj->vtable->func20(obj, &value);
    out[0] = value;
    obj->vtable->func20(obj, &value);
    out[1] = value;
}
}   // namespace ns_MovementLargeDelta_DesiredState_LoadGame

// @f4 0x1424f3390
namespace ns_MovementLargeDelta_IdleSelectionData_Clear {
struct Object
{
    void MovementLargeDelta_IdleSelectionData_Clear();

    void* first; // 0x00
    void* second; // 0x08
};

// Clears both pointers.
void Object::MovementLargeDelta_IdleSelectionData_Clear()
{
    first = NULL;
    second = NULL;
}
}   // namespace ns_MovementLargeDelta_IdleSelectionData_Clear

// @f4 0x1424f33a0
namespace ns_MovementLargeDelta_IdleSelectionData_SaveGame {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

// Writes the record's four 32-bit values to the stream (its fifth virtual function), one after the other.
void MovementLargeDelta_IdleSelectionData_SaveGame(const uint32_t* record, Stream* stream)
{
    stream->Write(record[0]);
    stream->Write(record[1]);
    stream->Write(record[2]);
    stream->Write(record[3]);
}
}   // namespace ns_MovementLargeDelta_IdleSelectionData_SaveGame

// @f4 0x1424f33f0
namespace ns_MovementLargeDelta_IdleSelectionData_LoadGame {
class DispatchInterface_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t MovementLargeDelta_IdleSelectionData_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface_1b*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1) = value3;
    reinterpret_cast<DispatchInterface_2f*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value7;
    reinterpret_cast<DispatchInterface_44*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value11 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value11;
    reinterpret_cast<DispatchInterface_59*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value15 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value15;
    return value15;
}
}   // namespace ns_MovementLargeDelta_IdleSelectionData_LoadGame

// @f4 0x1424f3490
namespace ns_MovementLargeDelta_SetFromStateFromUInt32 {
bool MovementLargeDelta_SetFromStateFromUInt32(uint32_t packed, uint32_t* out)
{
    uint32_t group = packed >> 16;
    bool valid = group < 3 && (packed & 0xffff) < 4;
    if (valid) {
        out[0] = group;
        out[1] = packed & 0xffff;
    }
    return valid;
}
}   // namespace ns_MovementLargeDelta_SetFromStateFromUInt32

// @f4 0x1424f34c0
namespace ns_MovementLargeDelta_SetToStateFromUInt32 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

uint8_t MovementLargeDelta_SetToStateFromUInt32(uint32_t argument1, uint32_t *argument2)
{
    uint8_t valid = (argument1 >> 0x10) < 3 && (argument1 & 0xffff) < 7;
    if (valid) {
        *argument2 = argument1 >> 0x10;
        *(argument2 + 1) = argument1 & 0xffff;
    }
    return valid;
}
}   // namespace ns_MovementLargeDelta_SetToStateFromUInt32

// @f4 0x1424f3830
namespace ns_MovementLargeDelta_GenerateIdleSelectionString_CurrentState {
extern "C" unsigned char __ImageBase[];
extern const char str_empty[];
extern const char str_empty_15[];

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

    bool moving = arFromState.eFromSpeed != 0;
    BSsprintf(apBuffer, auiMaxBufferSize, "%s%s%s", speedNames[arFromState.eFromSpeed],
              moving ? str_empty_15 : str_empty,
              moving ? directionNames[arFromState.eFromDirection] : str_empty);
}
}   // namespace ns_MovementLargeDelta_GenerateIdleSelectionString_CurrentState

// @f4 0x1424f38b0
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
    const bool bMoving = arToState.eToSpeed != STANDING;
    const bool bNotStrafing = arToState.eToDirection < TO_STRAFING_RIGHT || arToState.eToDirection > TO_STRAFING_LEFT;
    const char* pszDirection = (bMoving || bNotStrafing) ? ToDirectionNames[arToState.eToDirection] : "";
    const char* pszSeparator = (bMoving || bNotStrafing) ? "_" : "";
    BSsprintf(apBuffer, auiMaxBufferSize, "%s%s%s", SpeedNames[arToState.eToSpeed], pszSeparator, pszDirection);
}
}
}   // namespace ns_MovementLargeDelta_GenerateIdleSelectionString_DesiredState

// @f4 0x1424f3950
namespace ns_MovementLargeDelta_IEnumVisitor_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char MovementLargeDelta_IEnumVisitor_vftable[];
}

void MovementLargeDelta_IEnumVisitor_dtor(void* self)
{
    *(void**)self = MovementLargeDelta_IEnumVisitor_vftable;
}
}   // namespace ns_MovementLargeDelta_IEnumVisitor_dtor

// @f4 0x1424f3970
namespace ns_MovementLargeDelta_ForEachPossibleFromState {
struct SearchState
{
    uint32_t first;
    uint32_t second;
};

struct SearchObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual int unk10(SearchState* state) = 0;
};

void MovementLargeDelta_ForEachPossibleFromState(SearchObject* object)
{
    SearchState state = {0, 0};
    int result = object->unk10(&state);
    if (result == 1)
    {
        for (uint32_t first = 1; result == 1 && first < 3; ++first)
        {
            state.first = first;
            for (uint32_t second = 0; result == 1 && second < 4; ++second)
            {
                state.second = second;
                result = object->unk10(&state);
            }
        }
    }
}
}   // namespace ns_MovementLargeDelta_ForEachPossibleFromState

// @f4 0x1424f39f0
namespace ns_MovementLargeDelta_ForEachPossibleToState {
namespace MovementLargeDelta
{
// src: reasoned names for the two indices of a destination state
struct ToState
{
    unsigned int group;
    unsigned int index;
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
        unsigned int group = 1;
        for (unsigned int index = 4; result == kContinue && index < 7; ++index)
        {
            toState.index = index;
            result = arVisitor.Visit(toState);
        }

        VisitResult groupResult = result;
        for (; groupResult == kContinue && group < 3; ++group)
        {
            toState.group = group;
            for (unsigned int index = 0; groupResult == kContinue && index < 7; ++index)
            {
                toState.index = index;
                groupResult = arVisitor.Visit(toState);
            }
        }
    }
}
}   // namespace ns_MovementLargeDelta_ForEachPossibleToState

// @f4 0x1424f3ab0
namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_FROM_DIRECTION {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementLargeDelta_FROM_DIRECTION(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_FROM_DIRECTION

// @f4 0x1424f3ad0
namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_SPEED {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementLargeDelta_SPEED(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_SPEED

// @f4 0x1424f3af0
namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_TO_DIRECTION {
struct ValueReader
{
    void** dispatch;

    int Read(uint32_t& value)
    {
        typedef int (*ReadValue)(ValueReader*, uint32_t&);
        return reinterpret_cast<ReadValue>(dispatch[4])(this, value);
    }
};

int BSPathingStreamRead_ReadEnum_MovementLargeDelta_TO_DIRECTION(ValueReader* reader, uint32_t& result)
{
    uint32_t value;
    const int status = reader->Read(value);
    result = value;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementLargeDelta_TO_DIRECTION

// @f4 0x142b39a00
namespace ns_init_DEG_135_MovementLargeDelta {
extern float DEG_1_MovementLargeDelta;
extern float real_43070000;
extern float DEG_135_MovementLargeDelta;

void init_DEG_135_MovementLargeDelta()
{
	DEG_135_MovementLargeDelta = real_43070000 * DEG_1_MovementLargeDelta;
}
}   // namespace ns_init_DEG_135_MovementLargeDelta

// @f4 0x142b39a20
namespace ns_init_DEG_15_MovementLargeDelta {
extern float DEG_1_MovementLargeDelta;
extern float real_41700000;
extern float DEG_15_MovementLargeDelta;

void init_DEG_15_MovementLargeDelta()
{
	DEG_15_MovementLargeDelta = real_41700000 * DEG_1_MovementLargeDelta;
}
}   // namespace ns_init_DEG_15_MovementLargeDelta

// @f4 0x142b39a40
namespace ns_init_DEG_1_MovementLargeDelta {
extern float DEG_TO_RAD_MovementLargeDelta;
extern float DEG_1_MovementLargeDelta;

void init_DEG_1_MovementLargeDelta()
{
    DEG_1_MovementLargeDelta = DEG_TO_RAD_MovementLargeDelta;
}
}   // namespace ns_init_DEG_1_MovementLargeDelta

// @f4 0x142b39a60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementLargeDelta {
extern float DEG_15_MovementLargeDelta;
extern float fMaxAngleToConsiderForwardC_MovementLargeDelta;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementLargeDelta()
{
    fMaxAngleToConsiderForwardC_MovementLargeDelta = DEG_15_MovementLargeDelta;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementLargeDelta

// @f4 0x142b39a80
namespace ns_init_fMaxForwardAngleSC {
extern float DEG_TO_RAD_MovementLargeDelta;
extern float real_41700000;
extern float fMaxForwardAngleSC;

void init_fMaxForwardAngleSC()
{
	fMaxForwardAngleSC = real_41700000 * DEG_TO_RAD_MovementLargeDelta;
}
}   // namespace ns_init_fMaxForwardAngleSC

// @f4 0x142b39aa0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementLargeDelta {
extern float DEG_1_MovementLargeDelta;
extern float fSmallAngleS_MovementLargeDelta;

void init_Movement_Constants_fSmallAngleS_MovementLargeDelta()
{
    fSmallAngleS_MovementLargeDelta = DEG_1_MovementLargeDelta;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementLargeDelta

// @f4 0x142b39ac0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementLargeDelta {
extern float DEG_1_MovementLargeDelta;
extern float fSmallAngleSpeedS_MovementLargeDelta;

void init_Movement_Constants_fSmallAngleSpeedS_MovementLargeDelta()
{
    fSmallAngleSpeedS_MovementLargeDelta = DEG_1_MovementLargeDelta;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementLargeDelta
