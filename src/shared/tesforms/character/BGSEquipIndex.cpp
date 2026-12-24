// Functions of shared/tesforms/character/BGSEquipIndex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402abb20
namespace ns_BGSEquipIndex_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSEquipIndex_SaveGame(uint32_t* value, Buffer* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace ns_BGSEquipIndex_SaveGame

// @f4 0x1402abb70
namespace ns_BGSEquipIndex_LoadGame {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* destination, uint32_t byteCount, uint32_t elementSize);

// src: save-game callers pass a four-byte field to the buffer's LoadDataEndian routine.
void LoadFourByteField(uint32_t& field, BGSLoadGameBuffer* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field, sizeof(field), sizeof(field));
}
}   // namespace ns_BGSEquipIndex_LoadGame
