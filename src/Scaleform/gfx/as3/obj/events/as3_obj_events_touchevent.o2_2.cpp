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
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_2 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_2)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_2

// @f4 0x142b1b1b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_4 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_4)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_4 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_4

// @f4 0x142b1b1e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_6 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_6)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_6 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_6

// @f4 0x142b1b210
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_Event

// @f4 0x142b1b240
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_9 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_9

// @f4 0x142b1b270
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_0)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_0 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AccelerometerEvent_0

// @f4 0x142b1b2a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Event

// @f4 0x142b1b2d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_2 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_2

// @f4 0x142b1b300
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Object {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Object;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Object = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_statusGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AppLifecycleEvent_Object

// @f4 0x142b1b330
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_Event {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_Event

// @f4 0x142b1b360
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_2 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_2

// @f4 0x142b1b390
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_long {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_long;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_long = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_errorIDGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ErrorEvent_long

// @f4 0x142b1b3c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_1 {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Event_1;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_1 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_cancelableGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_1

// @f4 0x142b1b3f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_2_Object {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Event_2_Object;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_2_Object = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_currentTargetGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_2_Object

// @f4 0x142b1b420
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_3 {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Event_3;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_3 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_eventPhaseGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_3

// @f4 0x142b1b450
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_4_Object {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Event_4_Object;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_4_Object = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_targetGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_4_Object

// @f4 0x142b1b480
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_5 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_typeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_5

// @f4 0x142b1b4b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_6 {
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
    void Scaleform_GFx_AS3_Instances_fl_events_Event_clone();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_6)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_6 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_6

// @f4 0x142b1b4e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_8 {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Event_8;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_8 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_isDefaultPrevented;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_8

// @f4 0x142b1b510
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_9 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_preventDefault;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_9

// @f4 0x142b1b540
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_10 {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Event_10;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_10 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_stopImmediatePropagation;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_10

// @f4 0x142b1b570
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_0 {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Event_0;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_0 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_bubblesGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_0

// @f4 0x142b1b5a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_11 {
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

extern ScaleformInstanceMethod Scaleform_GFx_AS3_ThunkFunc0_Method_Event_11;

// src: reasoned name. Static initializer (CRT .CRT$XC table entry) of a member function pointer global.
void InitMethodPointer()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_11 = &ScaleformInstance::Scaleform_GFx_AS3_Instances_fl_events_Event_stopPropagation;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_11

// @f4 0x142b1b5d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_12 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Event_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Event_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Event_12

// @f4 0x142b1b600
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_ulong {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_ulong)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_ulong = &Handler::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_ulong

// @f4 0x142b1b630
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_InteractiveObject {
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
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_InteractiveObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_InteractiveObject()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_InteractiveObject = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_InteractiveObject

// @f4 0x142b1b660
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_6 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeyGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_6)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_6 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_6

// @f4 0x142b1b690
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_Event

// @f4 0x142b1b6c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_9 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_9

// @f4 0x142b1b6f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_0 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_0)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_0 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_FocusEvent_0

// @f4 0x142b1b720
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_2 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_2)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_2 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_2

// @f4 0x142b1b750
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_4

// @f4 0x142b1b780
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_6

// @f4 0x142b1b7b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_8

// @f4 0x142b1b7e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_10 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_10

// @f4 0x142b1b810
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_0 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_0

// @f4 0x142b1b840
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_16 {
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
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_16)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_16 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_16

// @f4 0x142b1b870
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_17 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_17)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_17 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_17

// @f4 0x142b1b8a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_12 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_12() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_12 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_12

// @f4 0x142b1b8d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_14 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_14)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_14() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_14 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GeolocationEvent_14

// @f4 0x142b1b900
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_2

// @f4 0x142b1b930
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_4

// @f4 0x142b1b960
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_6

// @f4 0x142b1b990
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_8 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_8)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_8 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_8

// @f4 0x142b1b9c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_10 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_10

// @f4 0x142b1b9f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_0 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_0

// @f4 0x142b1ba20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_16 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_16)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_16() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_16 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_16

// @f4 0x142b1ba50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageYGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_stageYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_17

// @f4 0x142b1ba80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_18 {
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
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_18)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_18 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_18

// @f4 0x142b1bab0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_19 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_19)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_19()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_19 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_19

// @f4 0x142b1bae0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_20 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_20() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_20 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_20

// @f4 0x142b1bb10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_12 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_12

// @f4 0x142b1bb40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_14 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_14)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_14() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_14 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_GestureEvent_14

// @f4 0x142b1bb70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_toString(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_1() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_1

// @f4 0x142b1bba0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_Event {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_clone(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_Event)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_Event() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_Event = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IMEEvent_Event

// @f4 0x142b1bbd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_Event

// @f4 0x142b1bc00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_3 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_3

// @f4 0x142b1bc30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_0 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_0)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_0 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IOErrorEvent_0

// @f4 0x142b1bc60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_ulong {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_ulong)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_ulong() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_ulong = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_ulong

// @f4 0x142b1bc90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_4

// @f4 0x142b1bcc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_6

// @f4 0x142b1bcf0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_8

// @f4 0x142b1bd20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_10 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_10

// @f4 0x142b1bd50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_0

// @f4 0x142b1bd80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_16 {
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
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_16)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_16 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_16

// @f4 0x142b1bdb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_17 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_17)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_17 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_17

// @f4 0x142b1bde0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_18 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_18)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_18() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_18 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_18

// @f4 0x142b1be10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_12 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_12() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_12 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_12

// @f4 0x142b1be40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_14 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_14)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_14() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_14 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_KeyboardEvent_14

// @f4 0x142b1be70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_2

// @f4 0x142b1bea0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clickCountGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clickCountGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_4

// @f4 0x142b1bed0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_5

// @f4 0x142b1bf00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_7() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_7

// @f4 0x142b1bf30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_9 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_9() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_9

// @f4 0x142b1bf60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_0 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_0

// @f4 0x142b1bf90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject {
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
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_InteractiveObject

// @f4 0x142b1bfc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_19 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_19)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_19() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_19 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_19

// @f4 0x142b1bff0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_21 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_21)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_21()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_21 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_21

// @f4 0x142b1c020
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_22 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_22)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_22 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_stageYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_22

// @f4 0x142b1c050
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_23 {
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
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_23)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_23()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_23 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_23

// @f4 0x142b1c080
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_24 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_24)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_24()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_24 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_24

// @f4 0x142b1c0b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_25 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_25)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_25() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_25 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_25

// @f4 0x142b1c0e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_11 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_11() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_11 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_11

// @f4 0x142b1c110
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_13 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_13() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_13 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_13

// @f4 0x142b1c140
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_15 {
// A callback entry: the function and the value pair it carries.  src: reasoned name
struct CallbackEntry {
    void* fn;       // 0x00
    int32_t value;  // 0x08
    int32_t kind;   // 0x0c
};

extern "C" CallbackEntry Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_15;
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYGet();

// Builds the entry and installs it.  src: reasoned name
void InitCallbackEntry()
{
    CallbackEntry entry;
    entry.value = 0;
    entry.fn = (void*)&Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYGet;
    Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_15 = entry;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_MouseEvent_15

// @f4 0x142b1c170
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Event

// @f4 0x142b1c1a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_3 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_3

// @f4 0x142b1c1d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_NetStatusEvent_Object

// @f4 0x142b1c200
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_2 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_2

// @f4 0x142b1c230
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_4

// @f4 0x142b1c260
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageYGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_5() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapStageYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_5

// @f4 0x142b1c290
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_Event

// @f4 0x142b1c2c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_7 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_7)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_7()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_7 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_7

// @f4 0x142b1c2f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_0 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_0)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_0 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_PressAndTapGestureEvent_0

// @f4 0x142b1c320
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_2

// @f4 0x142b1c350
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_clone();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_Event

// @f4 0x142b1c380
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_5 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_5

// @f4 0x142b1c3b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_0 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_ProgressEvent_0

// @f4 0x142b1c3e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_1 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_1 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_beforeOrientationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_1

// @f4 0x142b1c410
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_Event

// @f4 0x142b1c440
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_3 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_3

// @f4 0x142b1c470
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_0 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_0)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_0 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_afterOrientationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StageOrientationEvent_0

// @f4 0x142b1c4a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_2 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_2

// @f4 0x142b1c4d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_Event

// @f4 0x142b1c500
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_5 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_5

// @f4 0x142b1c530
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_0 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_0)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_0 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_StatusEvent_0

// @f4 0x142b1c560
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event {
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
    void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TextEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_Event

// @f4 0x142b1c590
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_3 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TextEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_3

// @f4 0x142b1c5c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_0 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_0)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_0 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TextEvent_0

// @f4 0x142b1c5f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_toString(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_1() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_1

// @f4 0x142b1c620
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_2

// @f4 0x142b1c650
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_SPtr(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_clone_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TimerEvent_Event

// @f4 0x142b1c680
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_2 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_2

// @f4 0x142b1c6b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_4

// @f4 0x142b1c6e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_6

// @f4 0x142b1c710
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_8

// @f4 0x142b1c740
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_10 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_10

// @f4 0x142b1c770
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_0 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_0)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_0() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_0 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_0

// @f4 0x142b1c7a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_16 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_16)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_16 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_16

// @f4 0x142b1c7d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_18_InteractiveObject {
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
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_SPtr();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_18_InteractiveObject)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_18_InteractiveObject()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_18_InteractiveObject = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectGet_SPtr;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_18_InteractiveObject

// @f4 0x142b1c800
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_20 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeyGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_20() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_20 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeyGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_20

// @f4 0x142b1c830
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_22 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_22)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_22 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_22

// @f4 0x142b1c860
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_24 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_24)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_24()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_24 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_24

// @f4 0x142b1c890
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_26 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_26)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_26() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_26 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_26

// @f4 0x142b1c8c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_27 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageYGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_27)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_27() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_27 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_stageYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_27

// @f4 0x142b1c8f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_28 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_28)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_28() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_28 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_28

// @f4 0x142b1c920
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_30 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_30)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_30()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_30 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_30

// @f4 0x142b1c950
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_31 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_31)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_31()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_31 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_31

// @f4 0x142b1c980
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_32 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_updateAfterEvent(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_32)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_32() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_32 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_updateAfterEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_32

// @f4 0x142b1c9b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_12 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_12

// @f4 0x142b1c9e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_14 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_14)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_14()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_14 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TouchEvent_14

// @f4 0x142b1ca10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_2 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_2

// @f4 0x142b1ca40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_4 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_4() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_4 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_4

// @f4 0x142b1ca70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_6() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_6

// @f4 0x142b1caa0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_8() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_8

// @f4 0x142b1cad0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_10 {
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
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_clone();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_Event()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_10

// @f4 0x142b1cb00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_0 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_0)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_0 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_0

// @f4 0x142b1cb30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_11 {
// One slot of the static dispatch table: a target function and the offset
// that its caller adds to the this pointer before calling it.
struct DispatchEntry {
    void (*target)();
    int32_t thisOffset;
};

extern DispatchEntry Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_11;
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_toString();

// Initialize the dispatch slot for the TransformGestureEvent handler.
// src: reasoned name - the installed function reads "TransformGestureEvent"
void InitTransformGestureEventDispatchEntry()
{
    DispatchEntry entry;
    entry.thisOffset = 0;
    entry.target = &Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_toString;
    Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_11 = entry;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_TransformGestureEvent_11

// @f4 0x142b1cb60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_1

// @f4 0x142b1cb90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_3

// @f4 0x142b1cbc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_5() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_accelerationZSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_5

// @f4 0x142b1cbf0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_7() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_timestampSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_AccelerometerEvent_7

// @f4 0x142b1cc20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_Event {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_Event)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_Event()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_Event = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dispatchEvent;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_Event

// @f4 0x142b1cc50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_2 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_hasEventListener;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_2

// @f4 0x142b1cc80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_4 {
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
    void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_willTrigger();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_4()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_willTrigger;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_EventDispatcher_4

// @f4 0x142b1ccb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_directionSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_1

// @f4 0x142b1cce0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_keyCodeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_3

// @f4 0x142b1cd10
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_InteractiveObject {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_InteractiveObject)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_InteractiveObject() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_InteractiveObject = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_relatedObjectSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_InteractiveObject

// @f4 0x142b1cd40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_7() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_FocusEvent_7

// @f4 0x142b1cd70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_altitudeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_1

// @f4 0x142b1cda0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_headingSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_3

// @f4 0x142b1cdd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_5() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_horizontalAccuracySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_5

// @f4 0x142b1ce00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_7() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_latitudeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_7

// @f4 0x142b1ce30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_9 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_9() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_longitudeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_9

// @f4 0x142b1ce60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_11 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_11() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_11 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_speedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_11

// @f4 0x142b1ce90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_13 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_13() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_13 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_timestampSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_13

// @f4 0x142b1cec0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_15 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_15() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_15 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_verticalAccuracySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GeolocationEvent_15

// @f4 0x142b1cef0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_altKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_1

// @f4 0x142b1cf20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_commandKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_3

// @f4 0x142b1cf50
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_5() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_controlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_5

// @f4 0x142b1cf80
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_7() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctrlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_7

// @f4 0x142b1cfb0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_9 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_9()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_9

// @f4 0x142b1cfe0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_11 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_11()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_localYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_11

// @f4 0x142b1d010
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_13 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_13()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_phaseSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_13

// @f4 0x142b1d040
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_15 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_15() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_15 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_GestureEvent_15

// @f4 0x142b1d070
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_IOErrorEvent {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_IOErrorEvent)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_IOErrorEvent()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_IOErrorEvent = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_textSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_IOErrorEvent

// @f4 0x142b1d0a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_altKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_1

// @f4 0x142b1d0d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_charCodeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_3

// @f4 0x142b1d100
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_5 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_5() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_5 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_commandKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_5

// @f4 0x142b1d130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_7() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_controlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_7

// @f4 0x142b1d160
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_9 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_9() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_9 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctrlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_9

// @f4 0x142b1d190
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_11 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_11() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_11 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyCodeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_11

// @f4 0x142b1d1c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_13 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_13() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_13 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_keyLocationSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_13

// @f4 0x142b1d1f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_15 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_15() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_15 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_KeyboardEvent_15

// @f4 0x142b1d220
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_1 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_1)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_1() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_1 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_altKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_1

// @f4 0x142b1d250
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_3 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownSet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_3)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_3() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_3 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_buttonDownSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_3

// @f4 0x142b1d280
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_6 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_6() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_6 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_commandKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_6

// @f4 0x142b1d2b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_8 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_8() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_controlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_8

// @f4 0x142b1d2e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeySet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_10() {
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_10 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctrlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_10

// @f4 0x142b1d310
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_16 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_16)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_16()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_16 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_16

// @f4 0x142b1d340
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_18 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_18)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_18()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_18 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_relatedObjectSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_18

// @f4 0x142b1d370
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_20 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_20)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_20()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_20 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_20

// @f4 0x142b1d3a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_12 {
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
extern EventCallback Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_12;

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_12()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_12 = &CallbackTarget::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_deltaSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_12

// @f4 0x142b1d3d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_14 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_14)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_14()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_14 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_localXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_MouseEvent_14

// @f4 0x142b1d400
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetStatusEvent {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_NetStatusEvent)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetStatusEvent()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_NetStatusEvent = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_infoSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_NetStatusEvent

// @f4 0x142b1d430
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_1 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_1()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_1 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_1

// @f4 0x142b1d460
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_3 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_tapLocalYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_PressAndTapGestureEvent_3

// @f4 0x142b1d490
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_1 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_1)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_1()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_1 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesLoadedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_1

// @f4 0x142b1d4c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_3 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_3)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_3 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_bytesTotalSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_ProgressEvent_3

// @f4 0x142b1d4f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_1 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_1()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_1 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_codeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_1

// @f4 0x142b1d520
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_3 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_levelSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_StatusEvent_3

// @f4 0x142b1d550
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TextEvent {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextEvent)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TextEvent()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TextEvent = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TextEvent_textSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TextEvent

// @f4 0x142b1d580
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_1 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_1)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_1()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_1 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_altKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_1

// @f4 0x142b1d5b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_3 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_3)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_3 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_commandKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_3

// @f4 0x142b1d5e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_5 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_5)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_5()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_5 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_controlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_5

// @f4 0x142b1d610
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_7 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_7)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_7()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_7 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctrlKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_7

// @f4 0x142b1d640
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_9 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_9)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_9()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_9 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isPrimaryTouchPointSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_9

// @f4 0x142b1d670
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_17 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_17)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_17()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_17 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_pressureSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_17

// @f4 0x142b1d6a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_19 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_19)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_19()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_19 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_relatedObjectSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_19

// @f4 0x142b1d6d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_21 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeySet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_21)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_21()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_21 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_shiftKeySet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_21

// @f4 0x142b1d700
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_23 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_23)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_23()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_23 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_23

// @f4 0x142b1d730
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_25 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_25)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_25()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_25 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_sizeYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_25

// @f4 0x142b1d760
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_29 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_29)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_29()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_29 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_touchPointIDSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_29

// @f4 0x142b1d790
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_11 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_11)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_11()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_11 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_isRelatedObjectInaccessibleSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_11

// @f4 0x142b1d7c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_13 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_13()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_13

// @f4 0x142b1d7f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_15 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_15)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_15()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_15 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_localYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TouchEvent_15

// @f4 0x142b1d820
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_1 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_1()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_1 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_1

// @f4 0x142b1d850
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_3 {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_3()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_3 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_offsetYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_3

// @f4 0x142b1d880
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_5 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_5)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_5()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_5 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_rotationSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_5

// @f4 0x142b1d8b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_7 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_7)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_7()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_7 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleXSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_7

// @f4 0x142b1d8e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_9 {
// 43-byte pointer-to-member dynamic initializer (family M140/C100).
class HandlerBaseA { public: int field00; };
class HandlerBaseB { public: int field04; };
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYSet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_9)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_9()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_9 = &Handler::Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_scaleYSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_TransformGestureEvent_9

// @f4 0x142b1d910
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_events {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_events)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_events()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_fl_events = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_Event_formatToString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_fl_events

// @f4 0x142b1d940
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_events {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_events)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_events()
{
    Scaleform_GFx_AS3_ThunkFunc3_Method_fl_events = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_removeEventListener;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc3_Method_fl_events

// @f4 0x142b1d970
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc5_Method_fl_events {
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

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc5_Method_fl_events)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc5_Method_fl_events()
{
    Scaleform_GFx_AS3_ThunkFunc5_Method_fl_events = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc5_Method_fl_events
