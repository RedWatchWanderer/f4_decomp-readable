// Functions of Havok/physics/physics/dynamics/world/events/hknpEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418eed50
namespace ns_hknpBodyActivationEvent_printCommand {
struct BodyActivationEvent_1418eed50 {
    uint64_t unk00;
    uint32_t id;
    uint8_t activated;
};

void* hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);
void* hkOstream_operator_shl_u_int(void* stream, uint32_t value);

void* hknpBodyActivationEvent_printCommand(BodyActivationEvent_1418eed50* event, void* unused, void* stream)
{
    hkOstream_operator_shl_hkOStream_2(stream, "BodyActivationEvent ");
    if (event->activated != 0)
        hkOstream_operator_shl_hkOStream_2(stream, " Activated");
    else
        hkOstream_operator_shl_hkOStream_2(stream, " Deactivated");
    uint32_t id = event->id;
    void* result = hkOstream_operator_shl_hkOStream_2(stream, " Id=");
    return hkOstream_operator_shl_u_int(result, id);
}
}   // namespace ns_hknpBodyActivationEvent_printCommand

// @f4 0x1418eedc0
namespace ns_hknpBodyExitedBroadPhaseEvent_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpBodyExitedBroadPhaseEvent_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("BodyExitedBroadPhaseEvent id="));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpBodyExitedBroadPhaseEvent_printCommand

// @f4 0x1418eedf0
namespace ns_hknpBodyBreachedExpandedAabbEvent_printCommand {
class hkOstream {
public:
    hkOstream& operator<<(const char* s);
    hkOstream& operator<<(unsigned int u);
};
class hknpWorld;

struct hknpEvent {
    uint16_t m_type;
    uint16_t m_sizeInBytes;
    uint32_t m_flags;
};
struct hknpUnaryBodyEvent : public hknpEvent {
    uint32_t m_bodyId;   // 08
};
struct hknpBodyBreachedExpandedAabbEvent : public hknpUnaryBodyEvent {
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1418eedf0
void hknpBodyBreachedExpandedAabbEvent::printCommand(hknpWorld* world, hkOstream& out) const {
    const unsigned int id = m_bodyId;
    out << "BodyBreachedExpandedAabbEvent id=" << id;
}
}   // namespace ns_hknpBodyBreachedExpandedAabbEvent_printCommand

// @f4 0x1418eee20
namespace ns_hknpUnaryBodyDebugEvent_printCommand {
extern uint8_t string_476[];
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpUnaryBodyDebugEvent_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("UnaryBodyDebugEvent id="));
  value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)(string_476));
  hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)(argument1 + 0xc));
  return;
}
}   // namespace ns_hknpUnaryBodyDebugEvent_printCommand

// @f4 0x1418eee90
namespace ns_hknpBinaryBodyDebugEvent_printCommand {
extern uint8_t string_476[];
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpBinaryBodyDebugEvent_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("BinaryBodyDebugEvent id[0]="));
  value3 = hkOstream_operator_shl_u_int((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value3), (uint64_t)(", id[1]="));
  value3 = hkOstream_operator_shl_u_int((uint64_t)(value3), (uint64_t)(value1));
  hkOstream_operator_shl_hkOStream_2((uint64_t)(value3), (uint64_t)(string_476));
  hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)(argument1 + 0x10));
  return;
}
}   // namespace ns_hknpBinaryBodyDebugEvent_printCommand
