// Functions of bsmenu/BSGFxEventBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14211cda0
namespace ns_BSGFxEventBuffer_GetKeyEvent {
struct Entry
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

struct EntryTable
{
    uint32_t pad00;
    uint32_t count;         // 0x04
    char pad08[0x14 - 0x8];
    Entry entries[32];    // 0x14

    Entry* BSGFxEventBuffer_GetKeyEvent(uint32_t id, uint32_t first, uint8_t flag, uint32_t second, uint8_t mode);
};

// Appends an entry; null when the table is full.
Entry* EntryTable::BSGFxEventBuffer_GetKeyEvent(uint32_t id, uint32_t first, uint8_t flag, uint32_t second, uint8_t mode)
{
    Entry* result = 0;
    if (count < 32)
    {
        entries[count].id = id;
        entries[count].first = first;
        entries[count].flag = flag;
        entries[count].second = second;
        entries[count].mode = mode;
        result = &entries[count++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetKeyEvent

// @f4 0x14211ce20
namespace ns_BSGFxEventBuffer_GetCharEvent {
// src: PC_PDB_2019 0x14211ce20 (declaration types; members are read and written at byte offsets)

struct Entry
{
    uint32_t unk0;
    uint32_t unk4;
    uint32_t value;
    uint8_t flag;
};

struct Owner
{
    uint8_t pad0[8];
    uint32_t count;
    uint8_t padC[0x314 - 0xC];
    Entry entries[32];

    Entry* BSGFxEventBuffer_GetCharEvent(uint32_t value, uint8_t flag);
};

Entry* Owner::BSGFxEventBuffer_GetCharEvent(uint32_t value, uint8_t flag)
{
    Entry* result = 0;
    if (count < 32) {
        entries[count].value = value;
        entries[count].flag = flag;
        result = &entries[count++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetCharEvent

// @f4 0x14211ce70
namespace ns_BSGFxEventBuffer_GetMouseEvent {
// src: PC_PDB_2019 0x14211ce70 (declaration types; members are read and written at byte offsets)

struct Entry
{
    int32_t a;
    uint32_t unk4;
    float x;
    float y;
    float z;
    uint32_t b;
    uint32_t c;
};

struct Owner
{
    uint8_t pad0[0xc];
    uint32_t count;
    uint8_t pad10[0x514 - 0x10];
    Entry entries[16];

    Entry* BSGFxEventBuffer_GetMouseEvent(int32_t a1, uint32_t a2, int32_t a3, int32_t a4, float a5, uint32_t a6);
};

Entry* Owner::BSGFxEventBuffer_GetMouseEvent(int32_t self, uint32_t aeEventType, int32_t auiButton, int32_t aiXPos, float aiYPos, uint32_t afScrollVal)
{
    Entry* result = 0;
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

struct Entry
{
    uint32_t unk0;
    uint32_t unk4;
    int32_t a;
    uint32_t unkc;
    float x;
    float y;
};

struct Owner
{
    uint8_t pad0[0x10];
    uint32_t count;
    uint8_t pad14[0x6d4 - 0x14];
    Entry entries[4];

    Entry* BSGFxEventBuffer_GetGamePadAnalogEvent(int32_t a1, float a2, float a3);
};

Entry* Owner::BSGFxEventBuffer_GetGamePadAnalogEvent(int32_t self, float aeCode, float afXValue)
{
    Entry* result = 0;
    if (count < 4) {
        entries[count].a = self;
        entries[count].x = aeCode;
        entries[count].y = afXValue;
        result = &entries[count++];
    }
    return result;
}
}   // namespace ns_BSGFxEventBuffer_GetGamePadAnalogEvent

// @f4 0x14211cf80
namespace ns_BSGFxEventBuffer_ClearEventBuffers {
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
}   // namespace ns_BSGFxEventBuffer_ClearEventBuffers
