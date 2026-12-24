// Functions of Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x14222c460
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_toString {
// Same code as 0x14019c020 (matched). Original name unknown.
void Scaleform_GFx_AS3_Instances_fl_events_Event_toString();

void Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_toString(void)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_toString();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_toString

// @f4 0x14222d090
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDGet {
struct Record
{
    unsigned char unknown[0xa8];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDGet(const Record* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDGet

// @f4 0x14222d0a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDSet {
struct Record
{
    unsigned char unknown[0xa8];
    unsigned value;
};

void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDSet(Record* self, void*, unsigned value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDSet

// @f4 0x14222d0b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_typeGet {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted* target;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

void Scaleform_GFx_AS3_Instances_fl_events_Event_typeGet(Owner* owner, RefCounted** slot)
{
    RefCounted* incoming = owner->target;
    ++incoming->refCount;

    RefCounted* previous = *slot;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_typeGet

// @f4 0x14222d0f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_updateAfterEvent {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class GestureEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::GestureEvent::updateAfterEvent() is not implemented"
void GestureEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::GestureEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_updateAfterEvent

// @f4 0x14222d120
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_updateAfterEvent {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method KeyboardEvent::updateAfterEvent() is not implemented"
void KeyboardEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method KeyboardEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_updateAfterEvent

// @f4 0x14222d150
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_updateAfterEvent {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method MouseEvent::updateAfterEvent() is not implemented"
void MouseEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method MouseEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_updateAfterEvent

// @f4 0x14222d180
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_updateAfterEvent {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class TimerEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method TimerEvent::updateAfterEvent() is not implemented"
void TimerEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method TimerEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_updateAfterEvent

// @f4 0x14222d1b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_updateAfterEvent {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class TouchEvent
{
public:
    void updateAfterEvent(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::TouchEvent::updateAfterEvent() is not implemented"
void TouchEvent::updateAfterEvent(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::TouchEvent::updateAfterEvent() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_updateAfterEvent

// @f4 0x14222d1e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracyGet {
struct Record
{
    unsigned char unknown[0x80];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracyGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracyGet

// @f4 0x14222d1f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracySet {
struct Source { unsigned char unknown[0x10]; uint64_t value; };
struct Target { unsigned char unknown[0x80]; uint64_t value; };

void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracySet(Target* target, const Source* source)
{
    target->value = source->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracySet

// @f4 0x142b1b140
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Events_All {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Events_All()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Events_All

// @f4 0x142b1b180
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_166)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_166 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All

// @f4 0x142b1b1b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_2 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_167)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_167 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_2

// @f4 0x142b1b1e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_3 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_168)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_168 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_3

// @f4 0x142b1b210
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_4 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_169)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_169 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_4

// @f4 0x142b1b240
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_5 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_170)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_170 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_5

// @f4 0x142b1b270
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_6 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_165)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_165 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_6

// @f4 0x142b1b2a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_7 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_297)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_7()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_297 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_7

// @f4 0x142b1b2d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_8 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_298)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_298 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_8

// @f4 0x142b1b300
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_9 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_statusGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_296;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_296 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_statusGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_9

// @f4 0x142b1b330
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_clone();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_172)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_172 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_10

// @f4 0x142b1b360
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_11 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_173)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_173 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_11

// @f4 0x142b1b390
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_12 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_errorIDGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_171;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_171 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_errorIDGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_12

// @f4 0x142b1b3c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_13 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_cancelableGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_175;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_175 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_cancelableGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_13

// @f4 0x142b1b3f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_14 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_currentTargetGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_176;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_176 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_currentTargetGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_14

// @f4 0x142b1b420
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_15 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_eventPhaseGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_177;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_177 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_eventPhaseGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_15

// @f4 0x142b1b450
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_16 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_targetGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_178;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_178 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_targetGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_16

// @f4 0x142b1b480
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_17 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_typeGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_179)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_11()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_179 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_typeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_17

// @f4 0x142b1b4b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_18 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_180)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_180 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_18

// @f4 0x142b1b4e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_19 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_isDefaultPrevented(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_181;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_181 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_isDefaultPrevented;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_19

// @f4 0x142b1b510
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_20 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_preventDefault();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_182)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_13()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_182 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_preventDefault;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_20

// @f4 0x142b1b540
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_21 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_stopImmediatePropagation(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_183;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_183 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_stopImmediatePropagation;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_21

// @f4 0x142b1b570
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_22 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_bubblesGet(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_174;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_174 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_bubblesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_22

// @f4 0x142b1b5a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_23 {
// The two bases make this a multiple-inheritance class, so its member function pointers are 16 bytes
// (code pointer + this adjustment), which is what the initializer writes.
class ScaleformObjectBase
{
public:
    virtual ~ScaleformObjectBase();
};

class ScaleformInterfaceBase
{
public:
    virtual ~ScaleformInterfaceBase();
};

class ScaleformInstance : public ScaleformObjectBase, public ScaleformInterfaceBase
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_stopPropagation(void* result);  // reads the field at +0x50 into result
};

typedef void (ScaleformInstance::*ScaleformInstanceMethod)(void* result);

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_184;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_184 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_stopPropagation;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_23

// @f4 0x142b1b5d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_24 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_185)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_14()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_185 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_24

// @f4 0x142b1b600
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_25 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_187)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_187 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_25

// @f4 0x142b1b630
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_26 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_188)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_188 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_26

// @f4 0x142b1b660
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_27 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeyGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_189)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_189 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_27

// @f4 0x142b1b690
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_28 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_190)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_190 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_28

// @f4 0x142b1b6c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_29 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_191)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_19()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_191 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_29

// @f4 0x142b1b6f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_30 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_186)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_20()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_186 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_30

// @f4 0x142b1b720
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_31 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_193)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_21()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_193 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_31

// @f4 0x142b1b750
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_32 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_194)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_22() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_194 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_32

// @f4 0x142b1b780
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_33 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_195)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_23() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_195 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_33

// @f4 0x142b1b7b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_34 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_196)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_24() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_196 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_34

// @f4 0x142b1b7e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_35 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_197)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_25() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_197 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_35

// @f4 0x142b1b810
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_36 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_192)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_26() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_192 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_36

// @f4 0x142b1b840
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_37 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_200)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_27()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_200 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_37

// @f4 0x142b1b870
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_38 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_201)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_28()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_201 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_38

// @f4 0x142b1b8a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_39 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_198)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_29() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_198 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_39

// @f4 0x142b1b8d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_40 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_199)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_30() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_199 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_40

// @f4 0x142b1b900
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_41 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_252)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_31() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_252 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_41

// @f4 0x142b1b930
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_42 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_253)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_32() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_253 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_42

// @f4 0x142b1b960
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_43 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_254)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_33() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_254 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_43

// @f4 0x142b1b990
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_44 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_255)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_34()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_255 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_44

// @f4 0x142b1b9c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_45 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_256)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_35()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_256 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_45

// @f4 0x142b1b9f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_46 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_251)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_36() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_251 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_46

// @f4 0x142b1ba20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_47 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_259)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_37() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_259 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_47

// @f4 0x142b1ba50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_48 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageYGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_260)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_38() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_260 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_48

// @f4 0x142b1ba80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_49 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_261)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_39()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_261 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_49

// @f4 0x142b1bab0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_50 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_262)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_40()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_262 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_50

// @f4 0x142b1bae0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_51 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_263)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_41() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_263 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_51

// @f4 0x142b1bb10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_52 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_257)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_42()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_257 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_52

// @f4 0x142b1bb40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_53 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_258)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_43() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_258 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_53

// @f4 0x142b1bb70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_54 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_toString(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_203)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_44() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_203 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_54

// @f4 0x142b1bba0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_55 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_clone(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_202)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_45() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_202 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_55

// @f4 0x142b1bbd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_56 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_205)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_46()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_205 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_56

// @f4 0x142b1bc00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_57 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_206)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_47()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_206 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_57

// @f4 0x142b1bc30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_58 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_204)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_48()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_204 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_58

// @f4 0x142b1bc60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_59 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_208)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_49() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_208 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_59

// @f4 0x142b1bc90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_60 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_209)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_50() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_209 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_60

// @f4 0x142b1bcc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_61 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_210)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_51() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_210 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_61

// @f4 0x142b1bcf0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_62 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_211)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_52() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_211 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_62

// @f4 0x142b1bd20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_63 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_212)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_53() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_212 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_63

// @f4 0x142b1bd50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_64 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_207)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_54() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_207 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_64

// @f4 0x142b1bd80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_65 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_215)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_55()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_215 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_65

// @f4 0x142b1bdb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_66 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_216)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_56()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_216 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_66

// @f4 0x142b1bde0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_67 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_217)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_57() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_217 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_67

// @f4 0x142b1be10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_68 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_213)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_58() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_213 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_68

// @f4 0x142b1be40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_69 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_214)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_59() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_214 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_69

// @f4 0x142b1be70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_70 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_219)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_60() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_219 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_70

// @f4 0x142b1bea0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_71 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clickCountGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_220)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_61() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_220 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clickCountGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_71

// @f4 0x142b1bed0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_72 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_221)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_62() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_221 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_72

// @f4 0x142b1bf00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_73 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_222)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_63() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_222 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_73

// @f4 0x142b1bf30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_74 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_223)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_64() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_223 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_74

// @f4 0x142b1bf60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_75 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_218)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_65() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_218 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_75

// @f4 0x142b1bf90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_76 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_227)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_66()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_227 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_76

// @f4 0x142b1bfc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_77 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_228)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_67() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_228 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_77

// @f4 0x142b1bff0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_78 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_229)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_68()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_229 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_78

// @f4 0x142b1c020
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_79 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageYGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_230)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_69()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_230 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_79

// @f4 0x142b1c050
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_231)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_70()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_231 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_80

// @f4 0x142b1c080
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_81 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_232)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_71()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_232 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_81

// @f4 0x142b1c0b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_82 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_233)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_72() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_233 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_82

// @f4 0x142b1c0e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_83 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_224)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_73() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_224 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_83

// @f4 0x142b1c110
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_84 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_225)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_74() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_225 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_84

// @f4 0x142b1c140
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_85 {
// A callback entry: the function and the value pair it carries.  src: reasoned name
struct CallbackEntry {
    void* fn;       // 0x00
    int32_t value;  // 0x08
    int32_t kind;   // 0x0c
};

extern "C" CallbackEntry Scaleform_GFx_AS3_ThunkFunc0_Method_226;
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYGet();

// Builds the entry and installs it.  src: reasoned name
void InitCallbackEntry()
{
    CallbackEntry entry;
    entry.value = 0;
    entry.fn = (void*)&Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYGet;
    Scaleform_GFx_AS3_ThunkFunc0_Method_226 = entry;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_85

// @f4 0x142b1c170
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_86 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_235)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_75()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_235 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_86

// @f4 0x142b1c1a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_87 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_236)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_76()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_236 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_87

// @f4 0x142b1c1d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_88 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_234)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_77()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_234 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_88

// @f4 0x142b1c200
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_89 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_272)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_78()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_272 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_89

// @f4 0x142b1c230
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_90 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_273)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_79() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_273 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_90

// @f4 0x142b1c260
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_91 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageYGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_274)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_80() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_274 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_91

// @f4 0x142b1c290
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_92 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_275)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_81()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_275 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_92

// @f4 0x142b1c2c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_93 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_276)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_82()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_276 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_93

// @f4 0x142b1c2f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_94 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_271)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_83()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_271 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_94

// @f4 0x142b1c320
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_95 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_238)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_84() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_238 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_95

// @f4 0x142b1c350
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_96 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_239)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_85()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_239 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_96

// @f4 0x142b1c380
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_97 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_240)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_86()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_240 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_97

// @f4 0x142b1c3b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_98 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_237)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_87() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_237 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_98

// @f4 0x142b1c3e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_99 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_beforeOrientationGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_300)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_88()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_300 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_beforeOrientationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_99

// @f4 0x142b1c410
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_100 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_301)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_89()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_301 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_100

// @f4 0x142b1c440
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_101 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_302)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_90()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_302 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_101

// @f4 0x142b1c470
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_102 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_afterOrientationGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_299)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_91()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_299 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_afterOrientationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_102

// @f4 0x142b1c4a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_103 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_242)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_92()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_242 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_103

// @f4 0x142b1c4d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_104 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_243)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_93()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_243 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_104

// @f4 0x142b1c500
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_105 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_244)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_94()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_244 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_105

// @f4 0x142b1c530
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_106 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_241)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_95()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_241 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_106

// @f4 0x142b1c560
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_107 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_246)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_96()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_246 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_107

// @f4 0x142b1c590
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_108 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_247)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_97()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_247 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TextEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_108

// @f4 0x142b1c5c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_109 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_245)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_98()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_245 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_109

// @f4 0x142b1c5f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_110 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_toString(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_249)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_99() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_249 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_110

// @f4 0x142b1c620
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_111 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_250)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_100() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_250 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_111

// @f4 0x142b1c650
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_112 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_AS3_Obj_Events_All(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_248)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_101() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_248 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_112

// @f4 0x142b1c680
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_113 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_278)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_102() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_278 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_113

// @f4 0x142b1c6b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_114 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_279)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_103() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_279 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_114

// @f4 0x142b1c6e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_115 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_280)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_104() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_280 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_115

// @f4 0x142b1c710
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_116 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_281)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_105() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_281 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_116

// @f4 0x142b1c740
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_117 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_282)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_106() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_282 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_117

// @f4 0x142b1c770
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_118 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_277)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_107() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_277 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_118

// @f4 0x142b1c7a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_119 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_285)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_108()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_285 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_119

// @f4 0x142b1c7d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_120 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_286)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_109()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_286 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_120

// @f4 0x142b1c800
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_121 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_287)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_110() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_287 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_121

// @f4 0x142b1c830
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_122 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_288)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_111()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_288 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_122

// @f4 0x142b1c860
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_123 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_289)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_112()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_289 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_123

// @f4 0x142b1c890
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_124 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_290)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_113() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_290 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_124

// @f4 0x142b1c8c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_125 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageYGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_291)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_114() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_291 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_125

// @f4 0x142b1c8f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_126 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_292)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_115() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_292 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_126

// @f4 0x142b1c920
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_127 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_clone();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_293)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_116()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_293 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_127

// @f4 0x142b1c950
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_128 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_294)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_117()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_294 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_128

// @f4 0x142b1c980
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_129 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_295)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_118() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_295 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_129

// @f4 0x142b1c9b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_130 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_283)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_119()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_283 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_130

// @f4 0x142b1c9e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_131 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_284)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_120()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_284 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_131

// @f4 0x142b1ca10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_132 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_265)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_121()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_265 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_132

// @f4 0x142b1ca40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_133 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_266)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_122() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_266 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_133

// @f4 0x142b1ca70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_134 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_267)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_123() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_267 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_134

// @f4 0x142b1caa0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_135 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_268)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_124() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_268 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_135

// @f4 0x142b1cad0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_136 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_clone_AS3_Obj_Events_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_269)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_125()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_269 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_clone_AS3_Obj_Events_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_136

// @f4 0x142b1cb00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_137 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_264)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_126()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_264 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_137

// @f4 0x142b1cb30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_138 {
// One slot of the static dispatch table: a target function and the offset
// that its caller adds to the this pointer before calling it.
struct DispatchEntry {
    void (*target)();
    int32_t thisOffset;
};

extern DispatchEntry Scaleform_GFx_AS3_ThunkFunc0_Method_270;
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_toString();

// Initialize the dispatch slot for the TransformGestureEvent handler.
// src: reasoned name - the installed function reads "TransformGestureEvent"
void InitTransformGestureEventDispatchEntry()
{
    DispatchEntry entry;
    entry.thisOffset = 0;
    entry.target = &Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_toString;
    Scaleform_GFx_AS3_ThunkFunc0_Method_270 = entry;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Events_All_138

// @f4 0x142b1cb60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_119)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_119 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All

// @f4 0x142b1cb90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_120)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_2() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_120 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_2

// @f4 0x142b1cbc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_121)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_121 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_3

// @f4 0x142b1cbf0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_122)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_4() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_122 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_4

// @f4 0x142b1cc20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_5 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dispatchEvent();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_123)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_5()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_123 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dispatchEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_5

// @f4 0x142b1cc50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_6 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_hasEventListener();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_124)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_6()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_124 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_hasEventListener;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_6

// @f4 0x142b1cc80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_7 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_willTrigger_bool_Scaleform_GFx_ASString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_125)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_7()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_125 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_willTrigger_bool_Scaleform_GFx_ASString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_7

// @f4 0x142b1ccb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_126)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_8() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_126 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_8

// @f4 0x142b1cce0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_9 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_127)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_9() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_127 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_9

// @f4 0x142b1cd10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_128)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_10() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_128 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_10

// @f4 0x142b1cd40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_11 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_129)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_11() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_129 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_11

// @f4 0x142b1cd70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_12 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_130)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_12() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_130 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_12

// @f4 0x142b1cda0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_13 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_131)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_13() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_131 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_13

// @f4 0x142b1cdd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_14 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_132)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_14() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_132 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_14

// @f4 0x142b1ce00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_15 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_133)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_15() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_133 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_15

// @f4 0x142b1ce30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_16 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_134)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_16() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_134 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_16

// @f4 0x142b1ce60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_17 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_135)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_17() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_135 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_17

// @f4 0x142b1ce90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_18 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_136)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_18() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_136 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_18

// @f4 0x142b1cec0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_19 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_137)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_19() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_137 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_19

// @f4 0x142b1cef0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_20 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_163)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_20() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_163 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_20

// @f4 0x142b1cf20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_21 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_164)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_21() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_164 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_21

// @f4 0x142b1cf50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_22 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_165)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_22() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_165 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_22

// @f4 0x142b1cf80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_23 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_166)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_23() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_166 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_23

// @f4 0x142b1cfb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_24 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_167)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_24()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_167 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_24

// @f4 0x142b1cfe0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_25 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_168)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_25()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_168 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_25

// @f4 0x142b1d010
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_26 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_169)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_26()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_169 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_26

// @f4 0x142b1d040
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_27 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_170)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_27() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_170 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_27

// @f4 0x142b1d070
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_28 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_138)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_28()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_138 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_28

// @f4 0x142b1d0a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_29 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_139)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_29() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_139 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_29

// @f4 0x142b1d0d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_30 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_140)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_30() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_140 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_30

// @f4 0x142b1d100
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_31 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_141)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_31() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_141 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_31

// @f4 0x142b1d130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_32 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_142)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_32() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_142 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_32

// @f4 0x142b1d160
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_33 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_143)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_33() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_143 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_33

// @f4 0x142b1d190
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_34 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_144)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_34() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_144 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_34

// @f4 0x142b1d1c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_35 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_145)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_35() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_145 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_35

// @f4 0x142b1d1f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_36 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_146)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_36() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_146 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_36

// @f4 0x142b1d220
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_37 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_147)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_37() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_147 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_37

// @f4 0x142b1d250
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_38 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_148)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_38() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_148 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_38

// @f4 0x142b1d280
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_39 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_149)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_39() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_149 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_39

// @f4 0x142b1d2b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_40 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_150)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_40() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_150 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_40

// @f4 0x142b1d2e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_41 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_151)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_41() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_151 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_41

// @f4 0x142b1d310
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_42 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_154)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_42()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_154 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_42

// @f4 0x142b1d340
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_43 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_155)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_43()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_155 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_43

// @f4 0x142b1d370
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_44 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_156)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_44()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_156 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_44

// @f4 0x142b1d3a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_45 {
struct HandlerBase
{
    virtual void HandleEvent();
};

struct EventReceiver
{
    virtual void ReceiveEvent();
};

struct CallbackTarget : HandlerBase, EventReceiver
{
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaSet();
};

typedef void (CallbackTarget::*EventCallback)();
extern EventCallback Scaleform_GFx_AS3_ThunkFunc1_Method_152;

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_45()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_152 = &CallbackTarget::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_45

// @f4 0x142b1d3d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_46 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_153)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_46()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_153 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_46

// @f4 0x142b1d400
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_47 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_157)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_47()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_157 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_47

// @f4 0x142b1d430
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_48 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_176)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_48()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_176 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_48

// @f4 0x142b1d460
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_49 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_177)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_49()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_177 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_49

// @f4 0x142b1d490
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_50 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_158)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_50()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_158 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_50

// @f4 0x142b1d4c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_51 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_159)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_51()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_159 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_51

// @f4 0x142b1d4f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_52 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_160)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_52()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_160 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_52

// @f4 0x142b1d520
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_53 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_161)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_53()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_161 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_53

// @f4 0x142b1d550
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_54 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_162)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_54()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_162 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_54

// @f4 0x142b1d580
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_55 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_178)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_55()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_178 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_55

// @f4 0x142b1d5b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_56 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_179)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_56()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_179 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_56

// @f4 0x142b1d5e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_57 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_180)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_57()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_180 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_57

// @f4 0x142b1d610
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_58 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_181)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_58()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_181 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_58

// @f4 0x142b1d640
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_59 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_182)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_59()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_182 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_59

// @f4 0x142b1d670
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_186)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_60()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_186 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_60

// @f4 0x142b1d6a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_61 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_187)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_61()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_187 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_61

// @f4 0x142b1d6d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_62 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_188)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_62()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_188 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_62

// @f4 0x142b1d700
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_63 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_189)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_63()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_189 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_63

// @f4 0x142b1d730
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_64 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_190)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_64()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_190 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_64

// @f4 0x142b1d760
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_65 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_191)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_65()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_191 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_65

// @f4 0x142b1d790
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_66 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_183)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_66()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_183 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_66

// @f4 0x142b1d7c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_67 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_184)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_67()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_184 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_67

// @f4 0x142b1d7f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_68 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_185)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_68()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_185 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_68

// @f4 0x142b1d820
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_69 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_171)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_69()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_171 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_69

// @f4 0x142b1d850
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_172)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_70()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_172 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_70

// @f4 0x142b1d880
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_71 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_173)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_71()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_173 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_71

// @f4 0x142b1d8b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_72 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_174)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_72()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_174 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_72

// @f4 0x142b1d8e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_73 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_175)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_73()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_175 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AS3_Obj_Events_All_73

// @f4 0x142b1d910
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Events_All {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_Event_formatToString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_72)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Events_All()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_72 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_formatToString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_AS3_Obj_Events_All

// @f4 0x142b1d940
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Events_All {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_removeEventListener();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc3_Method_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Events_All()
{
    Scaleform_GFx_AS3_ThunkFunc3_Method_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_removeEventListener;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_AS3_Obj_Events_All

// @f4 0x142b1d970
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc5_Method_AS3_Obj_Events_All {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc5_Method_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc5_Method_AS3_Obj_Events_All()
{
    Scaleform_GFx_AS3_ThunkFunc5_Method_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc5_Method_AS3_Obj_Events_All
