// Functions of bsmenu/BSGFxEventBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14211cda0
namespace ns_BSGFxEventBuffer_GetKeyEvent {
struct KeyEvent
{
    uint32_t id;            // 0x00
    uint32_t pad04;
    uint32_t first;         // 0x08
    uint8_t flag;           // 0x0c
    char pad0d[3];
    uint32_t second;        // 0x10
    uint8_t mode;           // 0x14
    char pad15[3];
};

struct BSGFxEventBuffer
{
    uint32_t pad00;
    uint32_t uiTopKeyEventIndex;         // 0x04
    char pad08[0x14 - 0x8];
    KeyEvent entries[32];    // 0x14

    KeyEvent* BSGFxEventBuffer_GetKeyEvent(uint32_t id, uint32_t first, uint8_t flag, unsigned long second, uint8_t mode);
};

// Appends an entry; null when the table is full.
KeyEvent* BSGFxEventBuffer::BSGFxEventBuffer_GetKeyEvent(uint32_t id, uint32_t first, uint8_t flag, unsigned long second, uint8_t mode)
{
    KeyEvent* result = 0;
    if (uiTopKeyEventIndex < 32)
    {
        entries[uiTopKeyEventIndex].id = id;
        entries[uiTopKeyEventIndex].first = first;
        entries[uiTopKeyEventIndex].flag = flag;
        entries[uiTopKeyEventIndex].second = second;
        entries[uiTopKeyEventIndex].mode = mode;
        result = &entries[uiTopKeyEventIndex++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetKeyEvent

// @f4 0x14211ce20
namespace ns_BSGFxEventBuffer_GetCharEvent {
// src: PC_PDB_2019 0x14211ce20 (declaration types; members are read and written at byte offsets)

struct CharEvent
{
    uint32_t Type;
    uint32_t unk4;
    uint32_t value;
    uint8_t flag;
};

struct BSGFxEventBuffer
{
    uint8_t pad0[8];
    uint32_t uiTopCharEventIndex;
    uint8_t padC[0x314 - 0xC];
    CharEvent entries[32];

    CharEvent* BSGFxEventBuffer_GetCharEvent(unsigned long value, uint8_t flag);
};

CharEvent* BSGFxEventBuffer::BSGFxEventBuffer_GetCharEvent(unsigned long value, uint8_t flag)
{
    CharEvent* result = 0;
    if (uiTopCharEventIndex < 32) {
        entries[uiTopCharEventIndex].value = value;
        entries[uiTopCharEventIndex].flag = flag;
        result = &entries[uiTopCharEventIndex++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetCharEvent

// @f4 0x14211ce70
namespace ns_BSGFxEventBuffer_GetMouseEvent {
// src: PC_PDB_2019 0x14211ce70 (declaration types; members are read and written at byte offsets)

struct MouseEvent
{
    int32_t a;
    uint32_t unk4;
    float x;
    float y;
    float z;
    uint32_t b;
    uint32_t c;
};

struct BSGFxEventBuffer
{
    uint8_t pad0[0xc];
    uint32_t count;
    uint8_t pad10[0x514 - 0x10];
    MouseEvent entries[16];

    MouseEvent* BSGFxEventBuffer_GetMouseEvent(int32_t a1, uint32_t a2, int32_t a3, int32_t a4, float a5, uint32_t a6);
};

MouseEvent* BSGFxEventBuffer::BSGFxEventBuffer_GetMouseEvent(int32_t self, uint32_t aeEventType, int32_t auiButton, int32_t aiXPos, float aiYPos, uint32_t afScrollVal)
{
    MouseEvent* result = 0;
    if (count < 16) {
        entries[count].a = self;
        entries[count].b = aeEventType;
        entries[count].x = (float)auiButton;
        entries[count].y = (float)aiXPos;
        entries[count].z = aiYPos;
        entries[count].c = afScrollVal;
        result = &entries[count++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetMouseEvent

// @f4 0x14211cf20
namespace ns_BSGFxEventBuffer_GetGamePadAnalogEvent {
// src: PC_PDB_2019 0x14211cf20 (declaration types; members are read and written at byte offsets)

struct GamePadAnalogEvent
{
    uint32_t Type;
    uint32_t unk4;
    int32_t a;
    uint32_t unkc;
    float x;
    float y;
};

struct BSGFxEventBuffer
{
    uint8_t pad0[0x10];
    uint32_t uiTopGamePadAnalogEventIndex;
    uint8_t pad14[0x6d4 - 0x14];
    GamePadAnalogEvent entries[4];

    GamePadAnalogEvent* BSGFxEventBuffer_GetGamePadAnalogEvent(int32_t a1, float a2, float a3);
};

GamePadAnalogEvent* BSGFxEventBuffer::BSGFxEventBuffer_GetGamePadAnalogEvent(int32_t self, float aeCode, float afXValue)
{
    GamePadAnalogEvent* result = 0;
    if (uiTopGamePadAnalogEventIndex < 4) {
        entries[uiTopGamePadAnalogEventIndex].a = self;
        entries[uiTopGamePadAnalogEventIndex].x = aeCode;
        entries[uiTopGamePadAnalogEventIndex].y = afXValue;
        result = &entries[uiTopGamePadAnalogEventIndex++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetGamePadAnalogEvent

// @f4 0x14211cf80
// The event queue's counters, cleared together before the queue is processed.  src: F4SE 0.6.23 (Hooks_Threads.cpp)
#pragma pack(push, 4)
struct EventQueueState {
    uint32_t unk00;
    uint64_t unk04;
    uint64_t unk0C;
};
#pragma pack(pop)

void ProcessEventQueue_Internal(EventQueueState* state)
{
    state->unk0C = 0;
    state->unk04 = 0;
}
