// Functions of Havok/physics/physics/dynamics/world/commands/hknpCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141771020
namespace ns_hknpEnableBodyDeactivationCommand_printCommand {
extern void hkOstream_operator_shl_hkBool(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpEnableBodyDeactivationCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("enableBodyDeactivationCommand Id="));
  value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)("value="));
  hkOstream_operator_shl_hkBool((uint64_t)(value2), (uint64_t)(*(uint8_t *)(argument1 + 0xc)));
  return;
}
}   // namespace ns_hknpEnableBodyDeactivationCommand_printCommand

// @f4 0x141771070
namespace ns_hknpRebuildBodyCollisionCachesCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpRebuildBodyCollisionCachesCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("rebuildBodyCollisionCaches Id="));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpRebuildBodyCollisionCachesCommand_printCommand

// @f4 0x1417710a0
namespace ns_hknpReintegrateBodyCommand_printCommand {
extern char string_1457[];

void* hkOstream_operator_shl_hkOStream_2(void* self, const char* text);
void* hkOstream_operator_shl_u_int(void* self, uint32_t value);
void* hkOstream_operator_shl_float(void* self, float value);

struct BodyInfo
{
    void* unk00;
    uint32_t id;
    float bodyValue;
};

void* hknpReintegrateBodyCommand_printCommand(BodyInfo* info, void* unused, void* logger)
{
    uint32_t id = info->id;
    void* result = hkOstream_operator_shl_hkOStream_2(logger, "reintegrateBody Id=");
    result = hkOstream_operator_shl_u_int(result, id);
    result = hkOstream_operator_shl_hkOStream_2(result, string_1457);
    return hkOstream_operator_shl_float(result, info->bodyValue);
}
}   // namespace ns_hknpReintegrateBodyCommand_printCommand

// @f4 0x1417710f0
namespace ns_hknpRemoveBodyCommand_printCommand {
extern void hkOstream_operator_shl_hkBool(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpRemoveBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("removeBody Id="));
  value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)(" isLastInBatch="));
  hkOstream_operator_shl_hkBool((uint64_t)(value2), (uint64_t)(*(uint8_t *)(argument1 + 0xc)));
  return;
}
}   // namespace ns_hknpRemoveBodyCommand_printCommand

// @f4 0x141771140
namespace ns_hknpReserved1VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved1VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved1VelocityCommand_printCommand

// @f4 0x141771170
namespace ns_hknpReserved2VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved2VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved2VelocityCommand_printCommand

// @f4 0x1417711a0
namespace ns_hknpReserved3VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved3VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved3VelocityCommand_printCommand

// @f4 0x1417711d0
namespace ns_hknpReserved4VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved4VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved4VelocityCommand_printCommand

// @f4 0x141771200
namespace ns_hknpReserved5VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved5VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved5VelocityCommand_printCommand

// @f4 0x141771230
namespace ns_hknpReserved6VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved6VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved6VelocityCommand_printCommand

// @f4 0x141771260
namespace ns_hknpReserved7VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved7VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved7VelocityCommand_printCommand

// @f4 0x141771290
namespace ns_hknpReserved8VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved8VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved8VelocityCommand_printCommand

// @f4 0x1417712c0
namespace ns_hknpReserved9VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpReserved9VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved9VelocityCommand_printCommand

// @f4 0x1417712f0
namespace ns_hknpSetBodyAngularVelocityCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_hkOStream_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_u_int(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_angularVelocity;   // 10
};

// src: PC_PDB_2019 0x1417712f0 (hknpSetBodyAngularVelocityCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyAngularVelocityCommand_printCommand(const Command* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_angularVelocity;
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(out, "setBodyAngularVelocity Id="), id), " angularVelocity="), vector);
}
}   // namespace ns_hknpSetBodyAngularVelocityCommand_printCommand

// @f4 0x141771340
namespace ns_hknpSetBodyCenterOfMassCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_hkOStream_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_u_int(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_com;   // 10
};

// src: PC_PDB_2019 0x141771340 (hknpSetBodyCenterOfMassCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyCenterOfMassCommand_printCommand(const Command* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_com;
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(out, "setBodyCenterOfMass Id="), id), " com="), vector);
}
}   // namespace ns_hknpSetBodyCenterOfMassCommand_printCommand

// @f4 0x141771390
namespace ns_hknpSetBodyCollisionFilterInfoCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpSetBodyCollisionFilterInfoCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("setBodyCollisionFilterInfo Id="));
  value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)(" filterInfo="));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(*(uint32_t *)(argument1 + 0xc)));
  return;
}
}   // namespace ns_hknpSetBodyCollisionFilterInfoCommand_printCommand

// @f4 0x1417713e0
namespace ns_hknpSetBodyCollisionLookAheadDistanceCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(float val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyCollisionLookAheadDistanceCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    float m_distance;
    hkVector4f m_tempExpansionVelocity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417713e0
void hknpSetBodyCollisionLookAheadDistanceCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyCollisionLookAheadDistance Id=" << id << " distance=" << m_distance << " tempExpansionVelocity=" << m_tempExpansionVelocity;
}
}   // namespace ns_hknpSetBodyCollisionLookAheadDistanceCommand_printCommand

// @f4 0x141771460
namespace ns_hknpSetBodyLinearVelocityCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_hkOStream_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_u_int(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_linearVelocity;   // 10
};

// src: PC_PDB_2019 0x141771460 (hknpSetBodyLinearVelocityCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpSetBodyLinearVelocityCommand_printCommand(const Command* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_linearVelocity;
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(out, "setBodyLinearVelocity Id="), id), " linearVelocity="), vector);
}
}   // namespace ns_hknpSetBodyLinearVelocityCommand_printCommand

// @f4 0x1417714b0
namespace ns_hknpSetBodyMassCommand_printCommand {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(float val);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyMassCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    float m_massOrNegativeDensity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417714b0
void hknpSetBodyMassCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyMass Id=" << id << " massOrNegativeDensity=" << m_massOrNegativeDensity;
}
}   // namespace ns_hknpSetBodyMassCommand_printCommand

// @f4 0x141771500
namespace ns_hknpSetBodyMaterialCommand_printCommand {
class hknpWorld;

class hkOstream
{
public:
    uint8_t data[24];
};

hkOstream& hkOstream_operator_shl_hkOStream(hkOstream& out, uint8_t value);
hkOstream& hkOstream_operator_shl_hkOStream_2(hkOstream& out, const char* text);
hkOstream& hkOstream_operator_shl_u_short(hkOstream& out, uint16_t value);
hkOstream& hkOstream_operator_shl_u_int(hkOstream& out, uint32_t value);

class hknpSetBodyMaterialCommand
{
public:
    uint8_t data[8];
    uint32_t m_material;
    uint16_t field0c;
    uint8_t m_collisionCacheBehavior;

    // src: PC_PDB_2019 0x141771500
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpSetBodyMaterialCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    uint16_t materialId = field0c;
    uint32_t id = m_material;
    uint8_t cacheBehavior = m_collisionCacheBehavior;

    hkOstream& stream = hkOstream_operator_shl_hkOStream_2(out, "setBodyMaterial Id=");
    hkOstream& stream2 = hkOstream_operator_shl_u_int(stream, id);
    hkOstream& stream3 = hkOstream_operator_shl_hkOStream_2(stream2, " materialId=");
    hkOstream& stream4 = hkOstream_operator_shl_u_short(stream3, materialId);
    hkOstream& stream5 = hkOstream_operator_shl_hkOStream_2(stream4, " cacheBehavior=");
    hkOstream_operator_shl_hkOStream(stream5, cacheBehavior);
}
}   // namespace ns_hknpSetBodyMaterialCommand_printCommand

// @f4 0x141771580
namespace ns_hknpSetBodyMotionCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpSetBodyMotionCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("setBodyMotion Id="));
  value3 = hkOstream_operator_shl_u_int((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value3), (uint64_t)(" motionId="));
  hkOstream_operator_shl_u_int((uint64_t)(value3), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpSetBodyMotionCommand_printCommand

// @f4 0x1417715d0
namespace ns_hknpSetBodyMotionPropertiesCommand_printCommand {
struct Record
{
    uint64_t unk00;
    uint32_t bodyId;
    uint16_t propertiesId;
};

void* hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);
void* hkOstream_operator_shl_u_int(void* stream, uint32_t value);
void hkOstream_operator_shl_u_short(void* stream, uint16_t value);

void hknpSetBodyMotionPropertiesCommand_printCommand(Record* record, void* unused, void* stream)
{
    uint16_t propertiesId = record->propertiesId;
    uint32_t bodyId = record->bodyId;

    void* result = hkOstream_operator_shl_hkOStream_2(stream, "setBodyMotionProperties Id=");
    result = hkOstream_operator_shl_u_int(result, bodyId);
    result = hkOstream_operator_shl_hkOStream_2(result, " propertiesId=");
    hkOstream_operator_shl_u_short(result, propertiesId);
}
}   // namespace ns_hknpSetBodyMotionPropertiesCommand_printCommand

// @f4 0x141771620
namespace ns_hknpSetBodyOrientationCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkQuaternionf
{
public:
    float m_vec[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(int val);
    hkOstream& operator<<(const hkQuaternionf& q);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyOrientationCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    int m_pivot;
    int m_activationBehavior;
    hkQuaternionf m_orientation;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771620
void hknpSetBodyOrientationCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyOrientation Id=" << id << " orientation=" << m_orientation << " pivot=" << m_pivot << " activationBehavior=" << m_activationBehavior;
}
}   // namespace ns_hknpSetBodyOrientationCommand_printCommand

// @f4 0x1417716b0
namespace ns_hknpSetBodyPositionCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    int m_activationBehavior;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417716b0
void hknpSetBodyPositionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    out << "setBodyPosition Id=" << id << " position=" << m_position << " activationBehavior=" << m_activationBehavior;
}
}   // namespace ns_hknpSetBodyPositionCommand_printCommand

// @f4 0x141771730
namespace ns_hknpSetBodyQualityCommand_printCommand {
struct hknpWorld;

struct hkOstream
{
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(unsigned int value);
    hkOstream& operator<<(char value);
};

struct hknpSetBodyQualityCommand
{
    uint8_t pad0[8];
    uint32_t m_qualityId;
    unsigned char m_qualityIdByte;
    unsigned char m_collisionCacheBehavior;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

extern char string_1459[];
extern char string_1460[];
extern char string_1458[];

hkOstream& hkOstream_operator_shl_hkOStream(hkOstream& stream, char value);
hkOstream& hkOstream_operator_shl_hkOStream_2(hkOstream& stream, const char* text);
hkOstream& hkOstream_operator_shl_u_int(hkOstream& stream, unsigned int value);

// src: PC_PDB_2019 0x141771730
void hknpSetBodyQualityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned char qualityId = m_qualityIdByte;
    unsigned int id = m_qualityId;
    const hknpSetBodyQualityCommand* self = this;
    hkOstream& stream = hkOstream_operator_shl_hkOStream_2(out, string_1459);
    hkOstream& stream2 = hkOstream_operator_shl_u_int(stream, id);
    hkOstream& stream3 = hkOstream_operator_shl_hkOStream_2(stream2, string_1460);
    hkOstream& stream4 = hkOstream_operator_shl_hkOStream(stream3, (char)qualityId);
    unsigned char cacheBehavior = self->m_collisionCacheBehavior;
    hkOstream& stream5 = hkOstream_operator_shl_hkOStream_2(stream4, string_1458);
    hkOstream_operator_shl_hkOStream(stream5, (char)cacheBehavior);
}
}   // namespace ns_hknpSetBodyQualityCommand_printCommand

// @f4 0x1417717b0
namespace ns_hknpSetBodyShapeCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_int(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpSetBodyShapeCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("setBodyShape Id="));
  value2 = hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value2), (uint64_t)(" shape="));
  hkOstream_operator_shl_int((uint64_t)(value2), (uint64_t)(*(uint32_t *)(argument1 + 0x10)));
  return;
}
}   // namespace ns_hknpSetBodyShapeCommand_printCommand

// @f4 0x141771800
namespace ns_hknpSetBodyTransformCommand_printCommand {
// src: PC_PDB_2019 0x141771800 (hknpSetBodyTransformCommand::printCommand, hknpCommands.cpp)

class hknpWorld;

class hkTransformf
{
public:
	float m_rotation[3][4];
	float m_translation[4];
};

class hkOstream
{
public:
	hkOstream& operator<<(const char* str);
	hkOstream& operator<<(unsigned int value);
	hkOstream& operator<<(int value);
	hkOstream& operator<<(const hkTransformf& transform);
};

struct hknpActivationBehavior
{
	enum Enum { ACTIVATE, DO_NOT_ACTIVATE };
};

struct hknpBodyId
{
	unsigned int m_serialAndIndex;
	unsigned int value() const { return m_serialAndIndex; }
};

struct hkCommand
{
	unsigned short m_secondaryType;
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	unsigned char m_primaryType;
};

struct hknpApiCommand : public hkCommand
{
};

struct hknpSetBodyTransformCommand : public hknpApiCommand
{
	hknpBodyId m_bodyId;
	hknpActivationBehavior::Enum m_activationBehavior;
	hkTransformf m_transform;

	void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpSetBodyTransformCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
	out << "setBodyTransform Id=" << m_bodyId.value()
		<< " transform=" << m_transform
		<< " activationBehavior=" << m_activationBehavior;
}
}   // namespace ns_hknpSetBodyTransformCommand_printCommand

// @f4 0x141771880
namespace ns_hknpSetBodyVelocityCommand_printCommand {
class hknpWorld;

__declspec(align(16)) class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

struct hknpApiCommand
{
    uint32_t m_pad[2];
};

struct hknpSetBodyVelocityCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    hkVector4f m_linVelocity;
    hkVector4f m_angVelocity;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771880
void hknpSetBodyVelocityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    const hkVector4f& ang = m_angVelocity;
    const hkVector4f& lin = m_linVelocity;
    out << "setBodyVelocity Id=" << id << " linearVelocity=" << lin << " angularVelocity=" << ang;
}
}   // namespace ns_hknpSetBodyVelocityCommand_printCommand

// @f4 0x141771900
namespace ns_hknpSetMaterialFrictionCommand_printCommand {
struct hknpWorld;

struct hkOstream_771900
{
    uint8_t pad00[0x18];
};

struct hknpSetMaterialFrictionCommand
{
    uint8_t pad00[0xc];
    uint16_t m_materialId;
    int16_t m_dynamicFriction;

    void printCommand(hknpWorld* world, hkOstream_771900& out) const;
};

extern const char string_1463[];
extern const char string_1464[];

extern "C" {
    hkOstream_771900& hkOstream_operator_shl_hkOStream_2(hkOstream_771900& out, const char* text);
    hkOstream_771900& hkOstream_operator_shl_u_short(hkOstream_771900& out, uint16_t value);
    hkOstream_771900& hkOstream_operator_shl_float(hkOstream_771900& out, float value);
}

// src: PC_PDB_2019 0x141771900
void hknpSetMaterialFrictionCommand::printCommand(hknpWorld* world, hkOstream_771900& out) const
{
    union {
        uint32_t bits;
        float value;
    } friction;

    friction.bits = static_cast<uint32_t>(static_cast<int>(m_dynamicFriction) << 16);
    uint16_t materialId = m_materialId;

    hkOstream_771900* stream = &hkOstream_operator_shl_hkOStream_2(out, string_1463);
    stream = &hkOstream_operator_shl_u_short(*stream, materialId);
    stream = &hkOstream_operator_shl_hkOStream_2(*stream, string_1464);
    hkOstream_operator_shl_float(*stream, friction.value);
}
}   // namespace ns_hknpSetMaterialFrictionCommand_printCommand

// @f4 0x141771960
namespace ns_hknpSetMaterialRestitutionCommand_printCommand {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned short val);
    hkOstream& operator<<(float val);
};

struct hkHalf
{
    float getFloat() const
    {
        union
        {
            int32_t i;
            float f;
        } u;
        u.i = static_cast<int32_t>(m_value) << 16;
        return u.f;
    }

    int16_t m_value;
};

struct hknpMaterialId
{
    uint16_t m_value;
};

struct hknpApiCommand
{
    uint32_t m_pad[3];
};

struct hknpSetMaterialRestitutionCommand : public hknpApiCommand
{
    hknpMaterialId m_materialId;
    hkHalf m_restitution;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141771960
void hknpSetMaterialRestitutionCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint16_t id = m_materialId.m_value;
    out << "setMaterialRestitution Id=" << id << " restitution=" << m_restitution.getFloat();
}
}   // namespace ns_hknpSetMaterialRestitutionCommand_printCommand

// @f4 0x1417719c0
namespace ns_hknpSetPointVelocityCommand_printCommand {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkOstream {
public:
    uint8_t pad[24];
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int val);
    hkOstream& operator<<(const hkVector4f& vec);
};

class hknpWorld;

struct hknpApiCommand {
    uint64_t unk0;
    unsigned int m_bodyId;
};

struct hknpSetPointVelocityCommand : public hknpApiCommand {
    hkVector4f m_velocity;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1417719c0
void hknpSetPointVelocityCommand::printCommand(hknpWorld* world, hkOstream& out) const {
    unsigned int id = m_bodyId;
    const hkVector4f& velocity = m_velocity;
    const hkVector4f& position = m_position;
    out << "setPointVelocity Id=" << id << " velocity=" << velocity << " position=" << position;
}
}   // namespace ns_hknpSetPointVelocityCommand_printCommand

// @f4 0x141771a40
namespace ns_hknpSetWorldGravityCommand_printCommand {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(const hkVector4f& v);
};

struct hkCommand
{
    uint16_t m_sizePaddedTo16;
    uint8_t  m_filterBits;
    uint8_t  m_primaryType;
    uint16_t m_secondaryType;
};

struct hknpApiCommand : public hkCommand
{
};

struct hknpSetWorldGravityCommand : public hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hkVector4f m_gravity;
};

// src: PC_PDB_2019 0x141771a40
void hknpSetWorldGravityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "setGravity " << m_gravity;
}
}   // namespace ns_hknpSetWorldGravityCommand_printCommand

// @f4 0x141771a70
namespace ns_hknpUpdateBodyCollisionCachesCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpUpdateBodyCollisionCachesCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("updateBodyCollisionCaches Id="));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpUpdateBodyCollisionCachesCommand_printCommand

// @f4 0x141771aa0
namespace ns_hknpUpdateBodyFlagsCommand_printCommand {
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* s);
    hkOstream& operator<<(unsigned int i);
};

struct hknpApiCommand
{
    uint8_t m_header[8];
    uint32_t m_bodyId;
};

struct hknpUpdateBodyFlagsCommand : hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;
    bool m_enable;
    uint32_t m_flags;
};

// src: PC_PDB_2019 0x141771aa0
void hknpUpdateBodyFlagsCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int id = m_bodyId;
    const char* state = m_enable ? "enable" : "disable";
    out << "updateBodyFlagsCommand Id=" << id << state << " flags=" << m_flags;
}
}   // namespace ns_hknpUpdateBodyFlagsCommand_printCommand
