// Functions of bsmenu/BSGFxEventBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14211cda0  bsmenu/BSGFxEventBuffer.cpp:24
namespace ns_BSGFxEventBuffer_GetKeyEvent {
struct KeyEvent
{
    uint32_t Type;            // 0x00
    uint32_t pad04;
    uint32_t KeyCode;         // 0x08
    uint8_t AsciiCode;           // 0x0c
    char pad0d[3];
    uint32_t WcharCode;        // 0x10
    uint8_t KeyboardIndex;           // 0x14
    char pad15[3];
};

struct BSGFxEventBuffer
{
    uint32_t pad00;
    uint32_t uiTopKeyEventIndex;         // 0x04
    char pad08[0x14 - 0x8];
    KeyEvent KeyEventsA[32];    // 0x14

    KeyEvent* BSGFxEventBuffer_GetKeyEvent(uint32_t id, uint32_t first, uint8_t flag, unsigned long second, uint8_t mode);
};

// Appends an entry; null when the table is full.
KeyEvent* BSGFxEventBuffer::BSGFxEventBuffer_GetKeyEvent(uint32_t aeEventType, uint32_t aeCode, uint8_t aubyAsciiCode, unsigned long auiWCharCode, uint8_t auiKeyboardIndex)
{
    KeyEvent* preturn = 0;
    if (uiTopKeyEventIndex < 32)
    {
        KeyEventsA[uiTopKeyEventIndex].Type = aeEventType;
        KeyEventsA[uiTopKeyEventIndex].KeyCode = aeCode;
        KeyEventsA[uiTopKeyEventIndex].AsciiCode = aubyAsciiCode;
        KeyEventsA[uiTopKeyEventIndex].WcharCode = auiWCharCode;
        KeyEventsA[uiTopKeyEventIndex].KeyboardIndex = auiKeyboardIndex;
        preturn = &KeyEventsA[uiTopKeyEventIndex++];
    }
    return preturn;
}
}   // namespace ns_BSGFxEventBuffer_GetKeyEvent

// @f4 0x14211ce20  bsmenu/BSGFxEventBuffer.cpp:48
namespace ns_BSGFxEventBuffer_GetCharEvent {
// src: PC_PDB_2019 0x14211ce20 (declaration types; members are read and written at byte offsets)

struct CharEvent
{
    uint32_t Type;
    uint32_t unk4;
    uint32_t WcharCode;
    uint8_t KeyboardIndex;
};

struct BSGFxEventBuffer
{
    uint8_t pad0[8];
    uint32_t uiTopCharEventIndex;
    uint8_t padC[0x314 - 0xC];
    CharEvent CharEventsA[32];

    CharEvent* BSGFxEventBuffer_GetCharEvent(unsigned long value, uint8_t flag);
};

CharEvent* BSGFxEventBuffer::BSGFxEventBuffer_GetCharEvent(unsigned long auiWCharCode, uint8_t auiKeyboardIndex)
{
    CharEvent* result = 0;
    if (uiTopCharEventIndex < 32) {
        CharEventsA[uiTopCharEventIndex].WcharCode = auiWCharCode;
        CharEventsA[uiTopCharEventIndex].KeyboardIndex = auiKeyboardIndex;
        result = &CharEventsA[uiTopCharEventIndex++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetCharEvent

// @f4 0x14211ce70  bsmenu/BSGFxEventBuffer.cpp:73
namespace ns_BSGFxEventBuffer_GetMouseEvent {
// src: PC_PDB_2019 0x14211ce70 (declaration types; members are read and written at byte offsets)

struct MouseEvent
{
    int32_t Type;
    uint32_t unk4;
    float x;
    float y;
    float ScrollDelta;
    uint32_t Button;
    uint32_t MouseIndex;
};

struct BSGFxEventBuffer
{
    uint8_t pad0[0xc];
    uint32_t uiTopMouseEventIndex;
    uint8_t pad10[0x514 - 0x10];
    MouseEvent MouseEventsA[16];

    MouseEvent* BSGFxEventBuffer_GetMouseEvent(int32_t a1, uint32_t a2, int32_t a3, int32_t a4, float a5, uint32_t a6);
};

MouseEvent* BSGFxEventBuffer::BSGFxEventBuffer_GetMouseEvent(int32_t aeEventType, uint32_t auiButton, int32_t aiXPos, int32_t aiYPos, float afScrollVal, uint32_t auiMouseIdx)
{
    MouseEvent* result = 0;
    if (uiTopMouseEventIndex < 16) {
        MouseEventsA[uiTopMouseEventIndex].Type = aeEventType;
        MouseEventsA[uiTopMouseEventIndex].Button = auiButton;
        MouseEventsA[uiTopMouseEventIndex].x = (float)aiXPos;
        MouseEventsA[uiTopMouseEventIndex].y = (float)aiYPos;
        MouseEventsA[uiTopMouseEventIndex].ScrollDelta = afScrollVal;
        MouseEventsA[uiTopMouseEventIndex].MouseIndex = auiMouseIdx;
        result = &MouseEventsA[uiTopMouseEventIndex++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetMouseEvent

// @f4 0x14211cf20  bsmenu/BSGFxEventBuffer.cpp:99
namespace ns_BSGFxEventBuffer_GetGamePadAnalogEvent {
// src: PC_PDB_2019 0x14211cf20 (declaration types; members are read and written at byte offsets)

struct GamePadAnalogEvent
{
    uint32_t Type;
    uint32_t unk4;
    int32_t Code;
    uint32_t unkc;
    float AnalogX;
    float AnalogY;
};

struct BSGFxEventBuffer
{
    uint8_t pad0[0x10];
    uint32_t uiTopGamePadAnalogEventIndex;
    uint8_t pad14[0x6d4 - 0x14];
    GamePadAnalogEvent GamePadAnalogEventsA[4];

    GamePadAnalogEvent* BSGFxEventBuffer_GetGamePadAnalogEvent(int32_t a1, float a2, float a3);
};

GamePadAnalogEvent* BSGFxEventBuffer::BSGFxEventBuffer_GetGamePadAnalogEvent(int32_t aeCode, float afXValue, float afYValue)
{
    GamePadAnalogEvent* preturn = 0;
    if (uiTopGamePadAnalogEventIndex < 4) {
        GamePadAnalogEventsA[uiTopGamePadAnalogEventIndex].Code = aeCode;
        GamePadAnalogEventsA[uiTopGamePadAnalogEventIndex].AnalogX = afXValue;
        GamePadAnalogEventsA[uiTopGamePadAnalogEventIndex].AnalogY = afYValue;
        preturn = &GamePadAnalogEventsA[uiTopGamePadAnalogEventIndex++];
    }
    return preturn;
}
}   // namespace ns_BSGFxEventBuffer_GetGamePadAnalogEvent

// @f4 0x14211cf80  bsmenu/BSGFxEventBuffer.cpp:118
// src: PDB 1.10.155 name BSGFxEventBuffer::ClearEventBuffers.
// The event queue's counters, cleared together before the queue is processed.  src: F4SE 0.6.23 (Hooks_Threads.cpp)
#pragma pack(push, 4)
struct EventQueueState {
    uint32_t unk00;
    uint64_t unk04;
    uint64_t unk0C;
};
#pragma pack(pop)

void BSGFxEventBuffer_ClearEventBuffers(EventQueueState* state)
{
    state->unk0C = 0;
    state->unk04 = 0;
}
