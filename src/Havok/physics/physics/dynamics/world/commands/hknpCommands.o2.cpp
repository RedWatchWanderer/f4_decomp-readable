// Functions of Havok/physics/physics/dynamics/world/commands/hknpCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1417706c0
namespace ns_hknpAddBodyCommand_executeCommand {
struct hknpBodyId
{
	unsigned int m_id;
};

class hkQuaternionf
{
public:
	float m_floats[4];
};

class hknpActivationBehavior
{
public:
	enum Enum
	{
		ACTIVATE = 0,
		DONT_ACTIVATE = 1
	};
};

template <class T, class U>
class hkFlags
{
public:
	U m_storage;
};

class hknpWorld
{
public:
	enum PivotLocation
	{
		PIVOT_CENTER = 0,
		PIVOT_CORNER = 1
	};

	enum AdditionMode
	{
		ADD_MODE_NORMAL = 0,
		ADD_MODE_LAST = 1
	};

	enum AdditionFlagsEnum
	{
		ADD_FLAG_NONE = 0
	};

	void setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot, hknpActivationBehavior::Enum activation);
	void addBodies(const hknpBodyId* bodies, int numBodies, AdditionMode mode, hkFlags<AdditionFlagsEnum, unsigned char> flags);
};

class hknpAddBodyCommand
{
public:
	void executeCommand(hknpWorld* world) const;

private:
	unsigned __int64 m_commandHeader;
	hknpBodyId m_bodyId;
	hknpWorld::AdditionMode m_additionMode;
	hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;
	bool m_isLastInBatch;
};

// src: PC_PDB_2019 0x1417706c0
void hknpAddBodyCommand::executeCommand(hknpWorld* world) const
{
	world->addBodies(&m_bodyId, 1, m_additionMode, m_additionFlags);
}
}   // namespace ns_hknpAddBodyCommand_executeCommand

// @f4 0x141770750
namespace ns_hknpAttachBodyCommand_executeCommand {
// hknpAttachBodyCommand: body id at +0x0c, update flag at +0x10, and an
// address-taken payload word at +0x08.
struct hknpAttachBodyCommand {
    unsigned long long pad00;   // +0x00
    unsigned int field08;       // +0x08
    int m_compoundBodyId;       // +0x0c
    int m_updateInertia;        // +0x10
};

struct World {
    unsigned long long opaque;
};

extern void hknpWorld_attachBodies(World* world, int bodyId, unsigned long long* payload,
                          int one, int updateInertia);

// src: PC_PDB_2019 0x141770750
void hknpAttachBodyCommand_executeCommand(const hknpAttachBodyCommand* self, World* world)
{
    hknpWorld_attachBodies(world, self->m_compoundBodyId,
                  (unsigned long long*)&self->field08, 1, self->m_updateInertia);
}
}   // namespace ns_hknpAttachBodyCommand_executeCommand

// @f4 0x141770a00
namespace ns_hknpSetBodyOrientationCommand_executeCommand {
struct hknpBodyId
{
	unsigned int m_id;
};

class hkQuaternionf
{
public:
	float m_floats[4];
};

class hknpActivationBehavior
{
public:
	enum Enum
	{
		ACTIVATE = 0,
		DONT_ACTIVATE = 1
	};
};

template <class T, class U>
class hkFlags
{
public:
	U m_storage;
};

class hknpWorld
{
public:
	enum PivotLocation
	{
		PIVOT_CENTER = 0,
		PIVOT_CORNER = 1
	};

	enum AdditionMode
	{
		ADD_MODE_NORMAL = 0,
		ADD_MODE_LAST = 1
	};

	enum AdditionFlagsEnum
	{
		ADD_FLAG_NONE = 0
	};

	void setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot, hknpActivationBehavior::Enum activation);
	void addBodies(const hknpBodyId* bodies, int numBodies, AdditionMode mode, hkFlags<AdditionFlagsEnum, unsigned char> flags);
};

class hknpSetBodyOrientationCommand
{
public:
	void executeCommand(hknpWorld* world) const;

private:
	unsigned __int64 m_commandHeader;
	hknpBodyId m_bodyId;
	hknpWorld::PivotLocation m_pivot;
	hknpActivationBehavior::Enum m_activationBehavior;
	unsigned int m_reserved[3];
	hkQuaternionf m_orientation;
};

// src: PC_PDB_2019 0x141770a00
void hknpSetBodyOrientationCommand::executeCommand(hknpWorld* world) const
{
	world->setBodyOrientation(m_bodyId, m_orientation, m_pivot, m_activationBehavior);
}
}   // namespace ns_hknpSetBodyOrientationCommand_executeCommand

// @f4 0x141770cc0
namespace ns_hknpActivateBodyCommand_printCommand {
extern const char string_1461[];
extern const char string_1462[];

void* hkOstream_operator_shl_hkOStream_2(void* logger, const char* message);
void hkOstream_operator_shl_u_int(void* stream, int id);

struct ActivationData {
    uint64_t unk00;
    int id;
    uint8_t activate;
};

void hknpActivateBodyCommand_printCommand(const ActivationData* data, void* unusedArg, void* logger)
{
    int id = data->id;
    void* stream;

    if (data->activate)
        stream = hkOstream_operator_shl_hkOStream_2(logger, string_1461);
    else
        stream = hkOstream_operator_shl_hkOStream_2(logger, string_1462);

    hkOstream_operator_shl_u_int(stream, id);
}
}   // namespace ns_hknpActivateBodyCommand_printCommand

// @f4 0x141770d00
namespace ns_hknpAddBodyCommand_printCommand {
// hknpAddBodyCommand::printCommand
// src: PC_PDB_2019 0x141770d00 (Havok/Physics/Physics/Dynamics/World/Commands/hknpCommands.cpp)

// src: Havok (hkBool, a one-byte bool)
class hkBool
{
public:
    char m_bool;
};

// src: Havok (hkOstream, reduced to the operators used here)
class hkOstream
{
public:
    hkOstream& operator<<(const char* str);
    hkOstream& operator<<(unsigned int u);
    hkOstream& operator<<(int i);
    hkOstream& operator<<(char c);
    hkOstream& operator<<(hkBool b);
};

// src: Havok (hkFlags<ENUM, STORAGE>)
template <typename ENUM, typename STORAGE>
class hkFlags
{
public:
    STORAGE get() const { return m_storage; }

    STORAGE m_storage;
};

class hknpWorld
{
public:
    enum AdditionMode { };          // values not needed here
    enum AdditionFlagsEnum { };
};

// src: Havok (hknpBodyId, a 32-bit handle)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;

    unsigned int value() const { return m_serialAndIndex; }
};

// src: Havok (hkCommand header: size, type, filter bits)
struct hkCommand
{
    unsigned short m_sizePaddedTo16;   // 00
    unsigned short m_type;             // 02
    unsigned char m_filterBits;        // 04
};

struct hknpApiCommand : public hkCommand
{
    hknpBodyId m_bodyId;   // 08
};

struct hknpAddBodyCommand : public hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    hknpWorld::AdditionMode m_additionMode;                                  // 0c
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> m_additionFlags;    // 10
    hkBool m_isLastInBatch;                                                  // 11
};

void hknpAddBodyCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    out << "addBody Id=" << m_bodyId.value() << " additionMode=" << m_additionMode << " additionFlags=" << (char)m_additionFlags.get()
        << " isLastInBatch=" << m_isLastInBatch;
}
}   // namespace ns_hknpAddBodyCommand_printCommand

// @f4 0x141770da0
namespace ns_hknpApplyAngularImpulseCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_hkOStream_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_u_int(hkOstream* out, int value);              // hkOstream::operator<< (a number)
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream* out, const __m128* vector);   // hkOstream::operator<< (an hkVector4f)

struct Command {
    char unk00[8];
    int m_bodyId;       // 08
    char unk0c[4];
    __m128 m_impulse;   // 10
};

// src: PC_PDB_2019 0x141770da0 (hknpApplyAngularImpulseCommand::printCommand); the text is the strings in the function.
// Prints the command: its name, the body id and the vector.
void hknpApplyAngularImpulseCommand_printCommand(const Command* command, void* world, hkOstream* out)
{
    int id = command->m_bodyId;
    const __m128* vector = &command->m_impulse;
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(out, "applyAngularImpulse Id="), id), " impulse="), vector);
}
}   // namespace ns_hknpApplyAngularImpulseCommand_printCommand

// @f4 0x141770df0
namespace ns_hknpApplyLinearImpulseCommand_printCommand {
class hkVector4f { public: float v[4]; };
class hknpWorld;

class hkOstream
{
public:
    hkOstream& operator<<(const char* s);
    hkOstream& operator<<(unsigned int i);
    hkOstream& operator<<(const hkVector4f& v);
};

struct hknpApiCommand
{
    uint8_t m_header[8];
    uint32_t m_bodyId;
    uint32_t m_pad;
};

struct hknpApplyLinearImpulseCommand : hknpApiCommand
{
    void printCommand(hknpWorld* world, hkOstream& out) const;
    hkVector4f m_impulse;
};

// src: PC_PDB_2019 0x141770df0
void hknpApplyLinearImpulseCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int id = m_bodyId;
    const hkVector4f& impulse = m_impulse;
    out << "applyLinearImpulse Id=" << id << " impulse=" << impulse;
}
}   // namespace ns_hknpApplyLinearImpulseCommand_printCommand

// @f4 0x141770e40
namespace ns_hknpApplyPointImpulseCommand_printCommand {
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

struct hknpApplyPointImpulseCommand : public hknpApiCommand
{
    uint32_t m_bodyId;
    hkVector4f m_impulse;
    hkVector4f m_position;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x141770e40
void hknpApplyPointImpulseCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    const uint32_t id = m_bodyId;
    const hkVector4f& pos = m_position;
    const hkVector4f& imp = m_impulse;
    out << "applyPointImpulse Id=" << id << " impulse=" << imp << " position=" << pos;
}
}   // namespace ns_hknpApplyPointImpulseCommand_printCommand

// @f4 0x141770ec0
namespace ns_hknpAttachBodyCommand_printCommand {
extern uint8_t string_1456[];
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_int(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpAttachBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("atachBody Id="));
  value3 = hkOstream_operator_shl_u_int((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value3), (uint64_t)(string_1456));
  value3 = hkOstream_operator_shl_u_int((uint64_t)(value3), (uint64_t)(value1));
  value3 = hkOstream_operator_shl_hkOStream_2((uint64_t)(value3), (uint64_t)(" updateInertia="));
  hkOstream_operator_shl_int((uint64_t)(value3), (uint64_t)(*(uint32_t *)(argument1 + 0x10)));
  return;
}
}   // namespace ns_hknpAttachBodyCommand_printCommand

// @f4 0x141770f40
namespace ns_hknpCreateBodyCommand_printCommand {
void* hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);
void* hkOstream_operator_shl_u_int(void* stream, uint32_t value);

struct BodyInfo
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t motionId;
    uint32_t bodyId;
};

void hknpCreateBodyCommand_printCommand(BodyInfo* info, void* unused, void* stream)
{
    uint32_t bodyId = info->bodyId;
    uint32_t motionId = info->motionId;
    void* result = hkOstream_operator_shl_hkOStream_2(stream, "createBody Id=");
    result = hkOstream_operator_shl_u_int(result, motionId);
    result = hkOstream_operator_shl_hkOStream_2(result, " motionId=");
    hkOstream_operator_shl_u_int(result, bodyId);
}
}   // namespace ns_hknpCreateBodyCommand_printCommand

// @f4 0x141770f90
namespace ns_hknpDestroyBodyCommand_printCommand {
extern uint64_t hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_u_int(uint64_t, uint64_t);

void hknpDestroyBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_hkOStream_2((uint64_t)(argument3), (uint64_t)("destroyBody Id="));
  hkOstream_operator_shl_u_int((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpDestroyBodyCommand_printCommand

// @f4 0x141770fc0
namespace ns_hknpDetachBodyCommand_printCommand {
struct DetachParams
{
    uint64_t unk00;
    uint32_t bodyId;
    uint32_t updateInertia;
};

void* hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);
void* hkOstream_operator_shl_u_int(void* stream, uint32_t value);
void hkOstream_operator_shl_int(void* stream, uint32_t value);

void hknpDetachBodyCommand_printCommand(DetachParams* params, void* unused, void* stream)
{
    uint32_t bodyId = params->bodyId;
    void* result = hkOstream_operator_shl_hkOStream_2(stream, "detachBody Id=");
    result = hkOstream_operator_shl_u_int(result, bodyId);
    result = hkOstream_operator_shl_hkOStream_2(result, " updateInertia=");
    hkOstream_operator_shl_int(result, params->updateInertia);
}
}   // namespace ns_hknpDetachBodyCommand_printCommand
