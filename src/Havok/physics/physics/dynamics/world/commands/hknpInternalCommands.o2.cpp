// Functions of Havok/physics/physics/dynamics/world/commands/hknpInternalCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141772910
namespace ns_hknpMotionWeldTOICommand_printCommand {
class hkOstream;
class hknpWorld;

struct hkVector4f
{
    float m[4];
};

struct hkcdManifold4
{
    char reserved0[0x10];
    hkVector4f m_normal;
    char reserved1[0x20];
    hkVector4f m_pos0;
    hkVector4f m_pos1;
    hkVector4f m_pos2;
    hkVector4f m_pos3;
};

class hknpContactSolverEvent
{
    void* m_vtable;
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifold) const;
};

class hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
public:
    unsigned int m_bodyIds[2];
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern "C" void hknpContactSolverEvent_calculateContactPointPositions(const hknpMotionWeldTOICommand* self, hknpWorld* world, hkcdManifold4* manifold);
extern "C" hkOstream* hkOstream_operator_shl_hkOStream_2(hkOstream* stream, const char* text);
extern "C" hkOstream* hkOstream_operator_shl_u_int(hkOstream* stream, unsigned int value);
extern "C" hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* stream, const hkVector4f& value);
extern "C" char string_60;

void hknpMotionWeldTOICommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    hkcdManifold4 manifold;
    hknpContactSolverEvent_calculateContactPointPositions(this, world, &manifold);

    unsigned int id1 = m_bodyIds[1];
    unsigned int id0 = m_bodyIds[0];

    hkOstream* stream = &out;
    stream = hkOstream_operator_shl_hkOStream_2(stream, "hknpMotionWeldTOICommand bodyIds=");
    stream = hkOstream_operator_shl_u_int(stream, id0);
    stream = hkOstream_operator_shl_hkOStream_2(stream, &string_60);
    stream = hkOstream_operator_shl_u_int(stream, id1);
    stream = hkOstream_operator_shl_hkOStream_2(stream, " normal=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_normal);
    stream = hkOstream_operator_shl_hkOStream_2(stream, " pos0=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos0);
    stream = hkOstream_operator_shl_hkOStream_2(stream, " pos1=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos1);
    stream = hkOstream_operator_shl_hkOStream_2(stream, " pos2=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos2);
    stream = hkOstream_operator_shl_hkOStream_2(stream, " pos3=");
    stream = hkOstream_operator_shl_hkVector4f(stream, manifold.m_pos3);
}
}   // namespace ns_hknpMotionWeldTOICommand_printCommand

// @f4 0x141772a20
namespace ns_hknpAddContactConstraintRangeCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpAddContactConstraintRangeCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("hknpAddContactConstraintRangeCommand idA="));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpAddContactConstraintRangeCommand_printCommand
