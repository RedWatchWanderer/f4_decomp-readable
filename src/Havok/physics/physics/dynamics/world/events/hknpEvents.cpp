// Functions of Havok/physics/physics/dynamics/world/events/hknpEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "fields/hknpBodyExitedBroadPhaseEvent.h"
#include "fields/hknpUnaryBodyDebugEvent.h"

// @f4 0x1418eed50
namespace ns_hknpBodyActivationEvent_printCommand {
struct LocalBodyActivationEvent {
    uint64_t unk00;
    uint32_t id;
    uint8_t activated;
};

void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);

void* hknpBodyActivationEvent_printCommand(LocalBodyActivationEvent* event, void* unused, void* stream)
{
    hkOstream_operator_shl_char_2(stream, "BodyActivationEvent ");
    if (event->activated != 0)
        hkOstream_operator_shl_char_2(stream, " Activated");
    else
        hkOstream_operator_shl_char_2(stream, " Deactivated");
    uint32_t id = event->id;
    void* result = hkOstream_operator_shl_char_2(stream, " Id=");
    return hkOstream_operator_shl_uint(result, id);
}
}   // namespace ns_hknpBodyActivationEvent_printCommand

// @f4 0x1418eedc0
namespace ns_hknpBodyExitedBroadPhaseEvent_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpBodyExitedBroadPhaseEvent_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpBodyExitedBroadPhaseEvent *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("BodyExitedBroadPhaseEvent id="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  return;
}
}   // namespace ns_hknpBodyExitedBroadPhaseEvent_printCommand

// @f4 0x1418eedf0
namespace ns_hknpBodyBreachedExpandedAabbEvent_printCommand {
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
extern uint8_t str_empty_29[];
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpUnaryBodyDebugEvent_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t bodyId_m_value;
  uint64_t value2;

  bodyId_m_value = ((fields::hknpUnaryBodyDebugEvent *)self)->m_bodyId_m_value;
  value2 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("UnaryBodyDebugEvent id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(bodyId_m_value));
  hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(str_empty_29));
  hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)(self + 0xc));
  return;
}
}   // namespace ns_hknpUnaryBodyDebugEvent_printCommand

// @f4 0x1418eee90
namespace ns_hknpBinaryBodyDebugEvent_printCommand {
extern uint8_t str_empty_29[];
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpBinaryBodyDebugEvent_printCommand(int64_t self,uint64_t world,uint64_t out)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(self + 0xc);
  value2 = *(uint32_t *)(self + 8);
  value3 = hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)("BinaryBodyDebugEvent id[0]="));
  value3 = hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_operator_shl_char_2((uint64_t)(value3), (uint64_t)(", id[1]="));
  value3 = hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(value1));
  hkOstream_operator_shl_char_2((uint64_t)(value3), (uint64_t)(str_empty_29));
  hkOstream_operator_shl_char_2((uint64_t)(out), (uint64_t)(self + 0x10));
  return;
}
}   // namespace ns_hknpBinaryBodyDebugEvent_printCommand
