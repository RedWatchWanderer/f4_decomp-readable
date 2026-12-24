// Functions of bspathfinding/MovementDefines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x14255ab20
namespace ns_Movement_MaxSpeeds_Write {
class FloatSink {
public:
    virtual void unk00();
    virtual void unk08(float value);
};

void Movement_MaxSpeeds_Write(const float* values, FloatSink* sink)
{
    for (uint64_t outer = 7; outer != 0; --outer) {
        for (uint64_t inner = 4; inner != 0; --inner) {
            sink->unk08(*values);
            values += 1;
        }
    }
}
}   // namespace ns_Movement_MaxSpeeds_Write

// @f4 0x14255ab90
namespace ns_Movement_MaxSpeeds_Read {
class Source;

class Source
{
public:
    virtual void unk00();
    virtual void unk08(void* dest);
};

void Movement_MaxSpeeds_Read(void* dest, Source* source)
{
    uint32_t* out = (uint32_t*)dest;
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j < 4; ++j)
            source->unk08(&out[j]);
        out += 4;
    }
}
}   // namespace ns_Movement_MaxSpeeds_Read

// @f4 0x14255ac00
namespace ns_Movement_TypeData_Write {
struct Cls {
    uint8_t unk00[8];
    float unk08[28];
    float unk78;
    float unk7c;
};

struct Vtbl {
    void (*unk00)(void* self, void* arg);
    void (*unk08)(void* self, float value);
};

extern "C" void Movement_TypeData_Write(Cls* self, Vtbl** obj)
{
    Vtbl* v = *obj;
    v->unk00(obj, self);
    float* p = self->unk08;
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            Vtbl* v2 = *obj;
            v2->unk08(obj, *p);
            ++p;
        }
    }
    Vtbl* v3 = *obj;
    v3->unk08(obj, self->unk78);
    Vtbl* v4 = *obj;
    v4->unk08(obj, self->unk7c);
}
}   // namespace ns_Movement_TypeData_Write

// @f4 0x14255acb0
namespace ns_Movement_TypeData_Read {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);

void Movement_TypeData_Read(int64_t argument1,int64_t *argument2)

{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  (*reinterpret_cast<const StoredCallback1*>(*argument2))((uint64_t)(argument2), (uint64_t)(argument1));

  value1 = argument1 + 8;

  value2 = 7;

  do {

    value3 = 4;

    do {

      (*reinterpret_cast<const StoredCallback2*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(value1));

      value1 = value1 + 4;

      value3 = value3 + -1;

    } while (value3 != 0);

    value2 = value2 + -1;

  } while (value2 != 0);

  (*reinterpret_cast<const StoredCallback3*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(argument1 + 0x78));

  (*reinterpret_cast<const StoredCallback4*>((*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(argument1 + 0x7c));

  return;

}
}   // namespace ns_Movement_TypeData_Read

// @f4 0x14255ad60
namespace ns_IdleThresholds_Write {
struct IdleThresholds_Write_Struct {
    float unk00;
    float unk04;
    float unk08;
};

struct IdleThresholds_Write_VTable {
    void* unk00;
    void (*unk08)(void* self, float value);
};

struct IdleThresholds_Write_Target {
    IdleThresholds_Write_VTable* vtable;
};

extern "C" void IdleThresholds_Write(IdleThresholds_Write_Struct* self, IdleThresholds_Write_Target* target)
{
    IdleThresholds_Write_VTable* vtable = target->vtable;
    vtable->unk08(target, self->unk00);
    vtable = target->vtable;
    vtable->unk08(target, self->unk04);
    vtable = target->vtable;
    vtable->unk08(target, self->unk08);
}
}   // namespace ns_IdleThresholds_Write

// @f4 0x14255adb0
namespace ns_IdleThresholds_Read {
struct Stream {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the record's three 32-bit values through the stream's second virtual function, one after the other.
void IdleThresholds_Read(uint32_t* values, Stream* stream)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
}
}   // namespace ns_IdleThresholds_Read

// @f4 0x14255ae00
namespace ns_BSPathingStreamRead_Read_Movement_MaxSpeeds {
// Virtual-slot interface used by the walk below. The call site reads the
// vfptr at +0 and dispatches through slot 1 (offset +8) with the element
// pointer in the second argument.
class ElementVisitor {
public:
    virtual void v00();
    virtual void v01(int* element);
};

// Walks seven groups of four consecutive 32-bit elements and offers each
// element to the visitor. Always reports success.
bool BSPathingStreamRead_Read_Movement_MaxSpeeds(ElementVisitor* self, int* p) {
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            self->v01(p);
            ++p;
        }
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_Movement_MaxSpeeds

// @f4 0x14255ae70
namespace ns_BSPathingStreamWrite_Write_Movement_MaxSpeeds {
struct Cls {
    void** vtable;
};

extern "C" bool BSPathingStreamWrite_Write_Movement_MaxSpeeds(Cls* self, float* values)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            void** vtbl = *reinterpret_cast<void***>(self);
            float v = *values;
            typedef void (*Fn)(Cls*, float);
            reinterpret_cast<Fn>(vtbl[1])(self, v);
            ++values;
        }
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_Movement_MaxSpeeds

// @f4 0x14255aee0
namespace ns_BSPathingStream_Trait_Movement_MaxSpeeds_Read {
struct Cls {
    virtual bool FUN_0000(uint32_t* value);
};

extern "C" bool BSPathingStream_Trait_Movement_MaxSpeeds_Read(Cls* self, uint32_t* data)
{
    uint32_t* rbx = data;
    uint64_t ebp = 7;
    do {
        uint64_t edi = 4;
        do {
            void** vtable = *reinterpret_cast<void***>(self);
            typedef bool (*Fn)(Cls*, uint32_t*);
            Fn fn = reinterpret_cast<Fn>(vtable[1]);
            fn(self, rbx);
            rbx += 1;
            --edi;
        } while (edi != 0);
        --ebp;
    } while (ebp != 0);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Movement_MaxSpeeds_Read

// @f4 0x14255af50
namespace ns_BSPathingStream_Trait_Movement_MaxSpeeds_Write {
struct Cls {
    void** vtable;
};

extern "C" bool BSPathingStream_Trait_Movement_MaxSpeeds_Write(Cls* self, float* values)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            void** vtbl = *reinterpret_cast<void***>(self);
            float v = *values;
            typedef void (*Fn)(Cls*, float);
            reinterpret_cast<Fn>(vtbl[1])(self, v);
            ++values;
        }
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Movement_MaxSpeeds_Write

// @f4 0x142b401d0
namespace ns_init_DEG_15_MovementDefines {
extern float DEG_1_MovementDefines;
extern float DEG_15_MovementDefines;

// Derives one global setting from another at startup.
void init_DEG_15_MovementDefines()
{
    DEG_15_MovementDefines = DEG_1_MovementDefines * 15.0f;
}
}   // namespace ns_init_DEG_15_MovementDefines

// @f4 0x142b401f0
namespace ns_init_DEG_1_MovementDefines {
extern float DEG_TO_RAD_MovementDefines;
extern float DEG_1_MovementDefines;

void init_DEG_1_MovementDefines()
{
    DEG_1_MovementDefines = DEG_TO_RAD_MovementDefines;
}
}   // namespace ns_init_DEG_1_MovementDefines

// @f4 0x142b40210
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementDefines {
extern float DEG_15_MovementDefines;
extern float fMaxAngleToConsiderForwardC_MovementDefines;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementDefines()
{
    fMaxAngleToConsiderForwardC_MovementDefines = DEG_15_MovementDefines;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementDefines

// @f4 0x142b40230
namespace ns_init_Movement_Constants_fSmallAngleS_MovementDefines {
extern float DEG_1_MovementDefines;
extern float fSmallAngleS_MovementDefines;

void init_Movement_Constants_fSmallAngleS_MovementDefines()
{
    fSmallAngleS_MovementDefines = DEG_1_MovementDefines;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementDefines

// @f4 0x142b40250
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementDefines {
extern float DEG_1_MovementDefines;
extern float fSmallAngleSpeedS_MovementDefines;

void init_Movement_Constants_fSmallAngleSpeedS_MovementDefines()
{
    fSmallAngleSpeedS_MovementDefines = DEG_1_MovementDefines;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementDefines
