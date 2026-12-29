// Functions of bsmenu/MenuCursor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include <string.h>
#include "shared/FixedString.h"
#include "shared/InputEvent.h"
#include "shared/Factory.h"

// @f4 0x142113b00
namespace ns_MenuCursor_ctor {
extern SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G;

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent) = 0;
    uint32_t m_receiverId;
    BSInputEventReceiver() : m_receiverId(0xffffffff) {}
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void OnKinectEvent(const InputEvent* apEvent);
    virtual void OnDeviceConnectEvent(const InputEvent* apEvent);
    virtual void OnThumbstickEvent(const InputEvent* apEvent);
    virtual void OnCursorMoveEvent(const InputEvent* apEvent);
    virtual void OnMouseMoveEvent(const InputEvent* apEvent);
    virtual void OnCharacterEvent(const InputEvent* apEvent);
    virtual void OnButtonEvent(const InputEvent* apEvent);

    bool m_inputEventHandlingEnabled;
    BSInputEventUser() : m_inputEventHandlingEnabled(true) {}
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent);
};

class MenuCursor;
extern "C" MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM {
    uint8_t pad;
    BSTSingletonSDM() {
        BSTSingletonSDMBase_pinstanceS_MenuCursor = static_cast<T*>(this);
    }
};

class MenuCursor :
    public BSTSingletonSDM<MenuCursor, BSTSingletonSDMOpStaticBuffer>,
    public BSInputEventSingleUser
{
public:
    int iCursorPosX;
    int iCursorPosY;
    int iMinCursorX;
    int iMinCursorY;
    int iMaxCursorX;
    int iMaxCursorY;
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
    float fGamepadCursorSpeed;
    unsigned int uiRegisteredCursors;
    bool bForceOSCursorPos;
    bool _AllowGamepadCursorOverride;

    MenuCursor();
    virtual ~MenuCursor();
};

// src: PC_PDB_2019 0x142113b00
MenuCursor::MenuCursor()
    : iCursorPosX(0),
      iCursorPosY(0),
      iMinCursorX(0),
      iMinCursorY(0),
      iMaxCursorX(0),
      iMaxCursorY(0),
      fLeftConstraintPct(0.0f),
      fRightConstraintPct(0.0f),
      fTopConstraintPct(0.0f),
      fBottomConstraintPct(0.0f),
      fGamepadCursorSpeed(fDefaultGamepadCursorSpeed_G.uValue.f),
      _AllowGamepadCursorOverride(false)
{
}
}   // namespace ns_MenuCursor_ctor

// @f4 0x142113b70
namespace ns_MenuCursor_CenterCursor {
struct MenuCursor;

struct MenuCursor
{
    void CenterCursor();

    uint8_t unknown000[0x2c];
    int iMinCursorX;
    int iMinCursorY;
    int iMaxCursorX;
    int iMaxCursorY;
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
};

void MenuCursor_SetCursorPos(MenuCursor*, int, int);  // MenuCursor::SetCursorPos (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names, member names)
void MenuCursor::CenterCursor()
{
    float amount;
    float scale;

    amount = (float)(this->iMaxCursorY - this->iMinCursorY);
    scale = (float)(this->iMaxCursorX - this->iMinCursorX);
    MenuCursor_SetCursorPos(this, ((int)((float)this->iMaxCursorX - scale * this->fRightConstraintPct) + (int)(scale * this->fLeftConstraintPct + (float)this->iMinCursorX)) / 2, ((int)((float)this->iMaxCursorY - amount * this->fBottomConstraintPct) + (int)(amount * this->fTopConstraintPct + (float)this->iMinCursorY)) / 2);
}
}   // namespace ns_MenuCursor_CenterCursor

// @f4 0x142113c20
namespace ns_MenuCursor_SetCursorBounds {
struct Object
{
    void MenuCursor_SetCursorBounds(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    void MenuCursor_CenterCursor(); // applies the settings

    uint8_t  unk00[0x2C];
    uint32_t unk2C; // 0x2C
    uint32_t unk30; // 0x30
    uint32_t unk34; // 0x34
    uint32_t unk38; // 0x38
};

// Stores the four settings and applies them.
void Object::MenuCursor_SetCursorBounds(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    unk2C = a;
    unk30 = b;
    unk38 = d;
    unk34 = c;
    MenuCursor_CenterCursor();
}
}   // namespace ns_MenuCursor_SetCursorBounds

// @f4 0x142113c40
namespace ns_MenuCursor_RefreshCursorPos {
class BSFixedString;  // src: PDB 1.10.155

namespace Scaleform {
namespace GFx {
class Event {
public:
    enum EventType { MouseMove = 1 };  // src: PDB 1.10.155
};
class MouseEvent : public Event {};
}  // namespace GFx
}  // namespace Scaleform

class BSGFxEventBuffer {  // src: PDB 1.10.155
public:
    Scaleform::GFx::MouseEvent* GetMouseEvent(Scaleform::GFx::Event::EventType eventType, unsigned int arg2, int cursorX, int cursorY, float arg5, unsigned int arg6);
};

extern "C" BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;  // BSGFxEventBuffer::pinstanceS

namespace InterfaceStrings {  // src: PDB 1.10.155
const BSFixedString& QTopMenu();  // src: PC_PDB_2019 0x14204c750
}  // namespace InterfaceStrings

class BSUIScaleformData {  // src: PDB 1.10.155
public:
    static void SendUIScaleformEvent(const BSFixedString& eventName, Scaleform::GFx::Event* event);  // src: PC_PDB_2019 0x14204fd90
};

class MenuCursor {  // src: PDB 1.10.155
public:
    void RefreshCursorPos();  // src: PC_PDB_2019 0x142113c40

private:
    char _pad0[0x24];
    int iCursorPosX;                 // 0x24
    int iCursorPosY;                 // 0x28
    int iMinCursorX;                 // 0x2c
    int iMinCursorY;                 // 0x30
    int iMaxCursorX;                 // 0x34
    int iMaxCursorY;                 // 0x38
    float fLeftConstraintPct;        // 0x3c
    float fRightConstraintPct;       // 0x40
    float fTopConstraintPct;         // 0x44
    float fBottomConstraintPct;      // 0x48
    float fGamepadCursorSpeed;       // 0x4c
    unsigned int uiRegisteredCursors;  // 0x50
    bool bForceOSCursorPos;          // 0x54
    bool _AllowGamepadCursorOverride;  // 0x55
};

void MenuCursor::RefreshCursorPos()
{
    if (uiRegisteredCursors > 0) {
        Scaleform::GFx::MouseEvent* mouseEvent = BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetMouseEvent(
            Scaleform::GFx::Event::MouseMove, 0, iCursorPosX, iCursorPosY, 0.0f, 0);
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), mouseEvent);
    }
}
}   // namespace ns_MenuCursor_RefreshCursorPos

// @f4 0x142113cb0
namespace ns_MenuCursor_ForceCursorPos {
// An object with a byte flag at +0x54.  src: reasoned name
struct Object {
    char unknown000[0x54];
    uint8_t flag;

    void MenuCursor_ForceCursorPos();
};

void MenuCursor_SetCursorPos(Object* object);

// Runs the shared step, then sets the flag to 1.
void Object::MenuCursor_ForceCursorPos()
{
    MenuCursor_SetCursorPos(this);
    flag = 1;
}
}   // namespace ns_MenuCursor_ForceCursorPos

// @f4 0x142113cd0
namespace ns_MenuCursor_ForceCenterCursor {
extern "C" void MenuCursor_SetCursorPos(void* self, int32_t x, int32_t y);

struct MenuCursor_ForceCenterCursor_Struct {
    uint8_t unk00[0x2c];
    int32_t unk2c;
    int32_t unk30;
    int32_t unk34;
    int32_t unk38;
    uint8_t unk3c[0x18];
    uint8_t unk54;
};

extern "C" void MenuCursor_ForceCenterCursor(MenuCursor_ForceCenterCursor_Struct* self)
{
    int32_t y = (self->unk38 + self->unk30) / 2;
    int32_t x = (self->unk34 + self->unk2c) / 2;
    MenuCursor_SetCursorPos(self, x, y);
    self->unk54 = 1;
}
}   // namespace ns_MenuCursor_ForceCenterCursor

// @f4 0x142113d10
namespace ns_MenuCursor_GetCursorConstraints {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;
struct Arg4;

struct Object
{
	char pad00[0x3c];
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};

Arg4* MenuCursor_GetCursorConstraints(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3, Arg4* apArg4)
{
	apArg1->u0 = apThis->u3c;
	apArg2->u0 = apThis->u40;
	apArg3->u0 = apThis->u44;
	apArg4->u0 = apThis->u48;
	return apArg4;
}
}   // namespace ns_MenuCursor_GetCursorConstraints

// @f4 0x142113d40
namespace ns_MenuCursor_SetCursorConstraints {
uint64_t MenuCursor_SetCursorPos(float, uint32_t, uint32_t);

uint64_t MenuCursor_SetCursorConstraints(uint64_t self, float afLeftPct, float afRightPct, float afTopPct, float afBottomPct)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x28);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x24);
    *reinterpret_cast<float*>(self + 0x3c) = afLeftPct;
    *reinterpret_cast<float*>(self + 0x40) = afRightPct;
    *reinterpret_cast<float*>(self + 0x44) = afTopPct;
    *reinterpret_cast<float*>(self + 0x48) = afBottomPct;
    return MenuCursor_SetCursorPos(afBottomPct, value2, value1);
}
}   // namespace ns_MenuCursor_SetCursorConstraints

// @f4 0x142113d70
namespace ns_MenuCursor_SetCursorConstraintsRaw {
struct MenuCursor;

struct MenuCursor
{
    void SetCursorConstraintsRaw(uint32_t, uint32_t, uint32_t, uint32_t);

    uint8_t unknown000[0x24];
    int iCursorPosX;
    int iCursorPosY;
    int iMinCursorX;
    int iMinCursorY;
    int iMaxCursorX;
    int iMaxCursorY;
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
};

void MenuCursor_SetCursorPos(MenuCursor*, int, int);  // MenuCursor::SetCursorPos (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void MenuCursor::SetCursorConstraintsRaw(uint32_t tLX, uint32_t tLY, uint32_t width, uint32_t height)
{
    float amount;

    amount = 1.0f / (float)(this->iMaxCursorX - this->iMinCursorX);
    this->fLeftConstraintPct = (float)(tLX - this->iMinCursorX) * amount;
    this->fRightConstraintPct = (float)(this->iMaxCursorX - tLX - width) * amount;
    amount = 1.0f / (float)(this->iMaxCursorY - this->iMinCursorY);
    this->fTopConstraintPct = (float)(tLY - this->iMinCursorY) * amount;
    this->fBottomConstraintPct = (float)(this->iMaxCursorY - tLY - height) * amount;
    MenuCursor_SetCursorPos(this, this->iCursorPosX, this->iCursorPosY);
}
}   // namespace ns_MenuCursor_SetCursorConstraintsRaw

// @f4 0x142113e30
namespace ns_MenuCursor_ClearConstraints {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x3c];
	unsigned __int64 u3c;
	unsigned __int64 u44;
};
#pragma pack(pop)

void MenuCursor_ClearConstraints(Object* apThis)
{
	apThis->u3c = 0;
	apThis->u44 = 0;
}
}   // namespace ns_MenuCursor_ClearConstraints

// @f4 0x142113e50
namespace ns_MenuCursor_ShouldHandleEvent {
// The function-local static BSFixedString "Cursor" and its guard bits.
extern FixedString UserEvents_QCursor_CursorStr;
extern uint32_t UserEvents_QCursor_local_static_guard;
// BSFixedString constructor from a C string.
void BSFixedString_ctor_char(FixedString* string, const char* text);
// At-exit destructor of the static string.
void atexit_UserEvents_QCursor_CursorStr();
int atexit_atonexit(void (*function)());

// An input event; slot 2 returns its user-event name.
struct InputEvent {
    virtual void Slot0();
    virtual void Slot1();
    virtual const FixedString* GetUserEvent();
    char pad08[8];
    uint32_t eventType;  // 10
};

struct LocalMenuCursor {
    bool MenuCursor_ShouldHandleEvent(InputEvent* event);
};

// src: RTTI - MenuCursor, virtual function slot 1: handle mouse-move events (type 2) and the "Cursor" user event.
bool LocalMenuCursor::MenuCursor_ShouldHandleEvent(InputEvent* event)
{
    if (event->eventType != 2)
    {
        if ((UserEvents_QCursor_local_static_guard & 1) == 0)
        {
            UserEvents_QCursor_local_static_guard |= 1;
            BSFixedString_ctor_char(&UserEvents_QCursor_CursorStr, "Cursor");
            atexit_atonexit(atexit_UserEvents_QCursor_CursorStr);
        }
        if (event->GetUserEvent()->data != UserEvents_QCursor_CursorStr.data)
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_MenuCursor_ShouldHandleEvent

// @f4 0x142113ec0
namespace ns_MenuCursor_HandleEvent_CursorMoveEvent {
class MenuCursor;
class BSInputDeviceManager;

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;  // the input device manager
extern int iGamepadCursorMouseOverride_uValue_str;                    // the dead zone, in pixels, for cursor moves

bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager* manager);         // whether the manager's test passes (cursor moves are filtered)
void MenuCursor_SetCursorPos(MenuCursor* cursor, int x, int y);      // moves the cursor to the position

// src: reasoned layout from this function: the mouse-move event (its position at +0x38)
struct CursorMouseMoveEvent {
    uint8_t unk00[0x38];
    int x;  // 38
    int y;  // 3C
};

// src: RTTI (.?AVMenuCursor@@: its BSInputEventUser part is at +0x10); fields from this function
struct MenuCursorInputView {
    void* vtable;          // MenuCursor + 10
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    int x;                 // 14 (MenuCursor + 24)
    int y;                 // 18 (MenuCursor + 28)
    uint8_t unk1C[0x45 - 0x1c];
    bool filterSmallMoves; // 45 (MenuCursor + 55)
};

// src: modding community (BSInputEventUser::OnMouseMoveEvent, slot 5) and RTTI (MenuCursor). Moves the cursor to
// the event's position unless the move is filtered and stays within the dead zone on both axes.
void OnMouseMoveEvent(MenuCursorInputView* input, CursorMouseMoveEvent* event)
{
    if (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
        if (!input->filterSmallMoves) {
            return;
        }
        if (abs(event->x - input->x) <= iGamepadCursorMouseOverride_uValue_str && abs(event->y - input->y) <= iGamepadCursorMouseOverride_uValue_str) {
            return;
        }
    }
    MenuCursor_SetCursorPos(reinterpret_cast<MenuCursor*>(reinterpret_cast<char*>(input) - 0x10), event->x, event->y);
}
}   // namespace ns_MenuCursor_HandleEvent_CursorMoveEvent

// @f4 0x142113f30
namespace ns_MenuCursor_HandleEvent_ThumbstickEvent {
extern float fGamepadCursorDeadzone_uValue_str;     // mouse dead zone
extern float appTimer_fDelta;     // mouse scale

struct MouseEvent
{
    char pad00[0x38];
    float deltaX;               // 0x38
    float deltaY;               // 0x3C
};

class MenuCursor;

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}
    void MenuCursor_HandleEvent(const MouseEvent* event);

    uint64_t pad08;
    char pad10[4];
    int32_t x;                      // 0x14 (MenuCursor 0x24)
    int32_t y;                      // 0x18 (MenuCursor 0x28)
};

// src: RTTI
class MenuCursor
{
public:
    virtual ~MenuCursor() {}

    char pad08[8];
    BSInputEventUser inputUser;     // 0x10 (x/y live at 0x24/0x28)
    char pad30[0x4c - 0x30];
    float sensitivity;              // 0x4C

protected:
    void SetCursorPos(int x, int y);
    friend class BSInputEventUser;
};

void BSInputEventUser::MenuCursor_HandleEvent(const MouseEvent* event)
{
    MenuCursor* cursor = (MenuCursor*)((char*)this - 0x10);
    float dx = event->deltaX;
    float dy = -event->deltaY;
    if (!((dx < 0.0f ? -dx : dx) >= fGamepadCursorDeadzone_uValue_str))
        dx = 0.0f;
    if (!((dy < 0.0f ? -dy : dy) >= fGamepadCursorDeadzone_uValue_str))
        dy = 0.0f;
    float newX = appTimer_fDelta * dx * cursor->sensitivity + (float)x;
    float newY = appTimer_fDelta * dy * cursor->sensitivity + (float)y;
    cursor->SetCursorPos((int)newX, (int)newY);
}
}   // namespace ns_MenuCursor_HandleEvent_ThumbstickEvent

// @f4 0x142113fc0
namespace ns_MenuCursor_RegisterCursor {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
extern "C" void* BSGFxEventBuffer_GetMouseEvent(void* a, int b, int c, int d, int e, float f, int g);
extern "C" void* InterfaceStrings_QTopMenu();
extern "C" void BSUIScaleformData_SendUIScaleformEvent(void* a, void* b);

struct Cls {
    uint8_t unk00[0x24];
    int unk24;
    int unk28;
    uint8_t unk2c[0x24];
    int unk50;
};

extern "C" void MenuCursor_RegisterCursor(Cls* self)
{
    if (++self->unk50 == 0) {
        return;
    }
    int eax = self->unk28;
    int r9d = self->unk24;
    void* rcx = BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
    void* rbx = BSGFxEventBuffer_GetMouseEvent(rcx, 1, 0, r9d, eax, 0.0f, 0);
    void* rax = InterfaceStrings_QTopMenu();
    BSUIScaleformData_SendUIScaleformEvent(rax, rbx);
}
}   // namespace ns_MenuCursor_RegisterCursor

// @f4 0x142114030
namespace ns_MenuCursor_UnregisterCursor {
extern void* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;

void* BSGFxEventBuffer_GetMouseEvent(void* manager, int a, int b, int c, int d, float e, int f);
void* InterfaceStrings_QTopMenu();
void BSUIScaleformData_SendUIScaleformEvent(void* menu, void* arg);

struct Counter
{
    char pad[0x50];
    uint32_t count;

    void MenuCursor_UnregisterCursor();
};

void Counter::MenuCursor_UnregisterCursor()
{
    if (count != 0) {
        --count;
        if (count == 0) {
            void* arg = BSGFxEventBuffer_GetMouseEvent(BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer, 1, 0, -1, -1, 0.0f, 0);
            BSUIScaleformData_SendUIScaleformEvent(InterfaceStrings_QTopMenu(), arg);
        }
    }
}
}   // namespace ns_MenuCursor_UnregisterCursor

// @f4 0x1421140b0
namespace ns_MenuCursor_RestoreDefaultGamepadCursorSpeed {
struct Object;

struct Object
{
	char pad00[0x4c];
	float f4c;
};

extern float fDefaultGamepadCursorSpeed_G_uValue_str;

void MenuCursor_RestoreDefaultGamepadCursorSpeed(Object* apThis)
{
	float v0 = fDefaultGamepadCursorSpeed_G_uValue_str;
	apThis->f4c = v0;
}
}   // namespace ns_MenuCursor_RestoreDefaultGamepadCursorSpeed

// @f4 0x1421140d0
namespace ns_MenuCursor_SetCursorPos {
struct Event;
struct Queue;

Event* BSGFxEventBuffer_GetMouseEvent(Factory* factory, int type, int flags, int x, int y, float value, int extra);
Queue* InterfaceStrings_QTopMenu();
void BSUIScaleformData_SendUIScaleformEvent(Queue* queue, Event* event);
extern Factory* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;

static inline int ClampToMargins(int value, int minimum, int maximum, float lowMargin, float highMargin)
{
    int range = maximum - minimum;
    int high = (int)((float)maximum - (float)range * highMargin);
    int low = (int)((float)range * lowMargin + (float)minimum);
    if (value > high)
        return high;
    if (value < low)
        return low;
    return value;
}

struct Cursor
{
    char pad00[0x24];
    int x;                      // 0x24
    int y;                      // 0x28
    int minX;                   // 0x2c
    int minY;                   // 0x30
    int maxX;                   // 0x34
    int maxY;                   // 0x38
    float lowMarginX;           // 0x3c
    float highMarginX;          // 0x40
    float lowMarginY;           // 0x44
    float highMarginY;          // 0x48
    char pad4c[0x50 - 0x4c];
    uint32_t listenerCount;     // 0x50

    void MenuCursor_SetCursorPos(int newX, int newY);
};

void Cursor::MenuCursor_SetCursorPos(int newX, int newY)
{
    x = ClampToMargins(newX, minX, maxX, lowMarginX, highMarginX);
    y = ClampToMargins(newY, minY, maxY, lowMarginY, highMarginY);
    if (listenerCount > 0)
    {
        Event* event = BSGFxEventBuffer_GetMouseEvent(BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer, 1, 0, x, y, 0.0f, 0);
        BSUIScaleformData_SendUIScaleformEvent(InterfaceStrings_QTopMenu(), event);
    }
}
}   // namespace ns_MenuCursor_SetCursorPos

// @f4 0x1421142b0
namespace ns_MenuCursor_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Singleton holder: clears the instance pointer when destroyed.
struct CursorSingleton
{
    ~CursorSingleton() { BSTSingletonSDMBase_pinstanceS_MenuCursor = 0; }
};

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}
    uint64_t pad2;
};

// src: RTTI
class MenuCursor : public CursorSingleton
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    virtual ~MenuCursor() {}

    void* MenuCursor_scalar_deleting_dtor(uint32_t flags);

    uint64_t pad08;                 // 0x08
    BSInputEventUser inputUser;     // 0x10
};

void* MenuCursor::MenuCursor_scalar_deleting_dtor(uint32_t flags)
{
    this->MenuCursor::~MenuCursor();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_MenuCursor_scalar_deleting_dtor
