// Functions of bsmenu/MenuCursor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>

// @f4 0x142114030
namespace ns_MenuCursor_UnregisterCursor {
extern void* BSTSingletonSDMBase_pinstanceS_284;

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
            void* arg = BSGFxEventBuffer_GetMouseEvent(BSTSingletonSDMBase_pinstanceS_284, 1, 0, -1, -1, 0.0f, 0);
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
struct Factory;

Event* BSGFxEventBuffer_GetMouseEvent(Factory* factory, int type, int flags, int x, int y, float value, int extra);
Queue* InterfaceStrings_QTopMenu();
void BSUIScaleformData_SendUIScaleformEvent(Queue* queue, Event* event);
extern Factory* BSTSingletonSDMBase_pinstanceS_284;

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
        Event* event = BSGFxEventBuffer_GetMouseEvent(BSTSingletonSDMBase_pinstanceS_284, 1, 0, x, y, 0.0f, 0);
        BSUIScaleformData_SendUIScaleformEvent(InterfaceStrings_QTopMenu(), event);
    }
}
}   // namespace ns_MenuCursor_SetCursorPos

// @f4 0x1421142b0
namespace ns_MenuCursor_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_254;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Singleton holder: clears the instance pointer when destroyed.
struct CursorSingleton
{
    ~CursorSingleton() { BSTSingletonSDMBase_pinstanceS_254 = 0; }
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
