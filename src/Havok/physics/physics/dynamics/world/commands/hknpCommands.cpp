// Functions of Havok/physics/physics/dynamics/world/commands/hknpCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x14176fd80
namespace ns_hknpApiCommandProcessor_print {
struct Command
{
    uint32_t header; // +0x0
    uint16_t type; // +0x4
    uint32_t id; // +0x8
};

struct MotionCommand : Command
{
    uint32_t motionId; // +0xc
};

struct AddCommand : Command
{
    int additionMode; // +0xc
    char additionFlags; // +0x10
    hkBool lastAdded; // +0x11
};

struct DetachCommand : Command
{
    int updateMode; // +0xc
};

struct TransformCommand : Command
{
    int activation; // +0xc
    hkTransformf transform; // +0x10
};

struct OrientationCommand : Command
{
    int pivot; // +0xc
    int orientationActivation; // +0x10
    hkQuaternionf orientation; // +0x20
};

struct VectorCommand : Command
{
    hkVector4f vector; // +0x10
    hkVector4f secondVector; // +0x20
};

struct ReintegrationCommand : Command
{
    float fraction; // +0xc
};

struct MassCommand : Command
{
    float massOrNegativeDensity; // +0xc
};

struct LookAheadCommand : Command
{
    float distance; // +0xc
};

struct AttachCommand : Command
{
    int compoundId; // +0xc
    int inertia; // +0x10
};

struct ShapeCommand : Command
{
    uint32_t reservedc; // +0xc
    int shape; // +0x10
};

struct PropertiesCommand : Command
{
    uint16_t propertiesId; // +0xc
};

struct MaterialCommand : Command
{
    uint16_t materialId; // +0xc
    char materialCacheBehavior; // +0xe
};

struct QualityCommand : Command
{
    char qualityId; // +0xc
    char qualityCacheBehavior; // +0xd
};

struct ToggleCommand : Command
{
    hkBool enabled; // +0xc
};

struct FilterCommand : Command
{
    uint32_t filterInfo; // +0xc
};

struct FlagsCommand : Command
{
    uint8_t enableFlags; // +0xc
    uint32_t flags; // +0x10
};

struct MaterialValueCommand : Command
{
    uint16_t targetMaterial; // +0xc
    hkHalf halfValue; // +0xe
};

hkOstream* hkOstream_operator_shl_uint(hkOstream*, uint32_t);
hkOstream* hkOstream_operator_shl_int(hkOstream*, int);
hkOstream* hkOstream_operator_shl_hkBool(hkOstream*, hkBool);
hkOstream* hkOstream_operator_shl_char(hkOstream*, char);
hkOstream* hkOstream_operator_shl_ushort(hkOstream*, uint16_t);
hkOstream* hkOstream_operator_shl_float(hkOstream*, float);
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream*, const hkVector4f&);
hkOstream* hkOstream_operator_shl_hkTransformf(hkOstream*, const hkTransformf&);
hkOstream* hkOstream_operator_shl_hkQuaternionf(hkOstream*, const hkQuaternionf&);
hkOstream* hkOstream_operator_shl_char_2(hkOstream*, const char*);

class hknpApiCommandProcessor
{
public:
    void print(const Command& command, hkOstream& stream) const;
};

void hknpApiCommandProcessor::print(const Command& command, hkOstream& stream) const
{
    switch (command.type)
    {
    case 0:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "createBody Id="), bodyId), " motionId="), motion);
        break;
    }
    case 1:
    {
        char flags = reinterpret_cast<const AddCommand&>(command).additionFlags;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_char_2(hkOstream_operator_shl_char(hkOstream_operator_shl_char_2(hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "addBody Id="), bodyId), " additionMode="), reinterpret_cast<const AddCommand&>(command).additionMode), " additionFlags="), flags), " isLastInBatch="), reinterpret_cast<const AddCommand&>(command).lastAdded);
        break;
    }
    case 2:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "destroyBody Id="), bodyId);
        break;
    }
    case 3:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "removeBody Id="), bodyId), " isLastInBatch="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 4:
    {
        uint32_t compound = reinterpret_cast<const AttachCommand&>(command).compoundId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "atachBody Id="), bodyId), " to "), compound), " updateInertia="), reinterpret_cast<const AttachCommand&>(command).inertia);
        break;
    }
    case 5:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "detachBody Id="), bodyId), " updateInertia="), reinterpret_cast<const DetachCommand&>(command).updateMode);
        break;
    }
    case 6:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkTransformf(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyTransform Id="), bodyId), " transform="), reinterpret_cast<const TransformCommand&>(command).transform), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 7:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyPosition Id="), bodyId), " position="), reinterpret_cast<const VectorCommand&>(command).vector), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 8:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkQuaternionf(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyOrientation Id="), bodyId), " orientation="), reinterpret_cast<const OrientationCommand&>(command).orientation), " pivot="), reinterpret_cast<const OrientationCommand&>(command).pivot), " activationBehavior="), reinterpret_cast<const OrientationCommand&>(command).orientationActivation);
        break;
    }
    case 9:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 10:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyLinearVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 11:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyAngularVelocity Id="), bodyId), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 12:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "applyLinearImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 13:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "applyAngularImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 14:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "applyPointImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 15:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setPointVelocity Id="), bodyId), " velocity="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 16:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "reintegrateBody Id="), bodyId), " t="), reinterpret_cast<const ReintegrationCommand&>(command).fraction);
        break;
    }
    case 17:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyMotion Id="), bodyId), " motionId="), motion);
        break;
    }
    case 18:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyMass Id="), bodyId), " massOrNegativeDensity="), reinterpret_cast<const MassCommand&>(command).massOrNegativeDensity);
        break;
    }
    case 19:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyCenterOfMass Id="), bodyId), " com="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 20:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyShape Id="), bodyId), " shape="), reinterpret_cast<const ShapeCommand&>(command).shape);
        break;
    }
    case 21:
    {
        uint16_t properties = reinterpret_cast<const PropertiesCommand&>(command).propertiesId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_ushort(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyMotionProperties Id="), bodyId), " propertiesId="), properties);
        break;
    }
    case 22:
    {
        uint16_t material = reinterpret_cast<const MaterialCommand&>(command).materialId;
        uint32_t bodyId = command.id;
        char behavior = reinterpret_cast<const MaterialCommand&>(command).materialCacheBehavior;
        hkOstream_operator_shl_char(hkOstream_operator_shl_char_2(hkOstream_operator_shl_ushort(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyMaterial Id="), bodyId), " materialId="), material), " cacheBehavior="), behavior);
        break;
    }
    case 23:
    {
        char quality = reinterpret_cast<const QualityCommand&>(command).qualityId;
        uint32_t bodyId = command.id;
        hkOstream* out = hkOstream_operator_shl_char(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyQuality Id="), bodyId), " qualityId="), quality);
        char behavior = reinterpret_cast<const QualityCommand&>(command).qualityCacheBehavior;
        hkOstream_operator_shl_char(hkOstream_operator_shl_char_2(out, " cacheBehavior="), behavior);
        break;
    }
    case 24:
    {
        uint32_t bodyId = command.id;
        if (static_cast<bool>(reinterpret_cast<const ToggleCommand&>(command).enabled))
            hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "activateBody Id="), bodyId);
        else
            hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "deactivateBody Id="), bodyId);
        break;
    }
    case 25:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyCollisionFilterInfo Id="), bodyId), " filterInfo="), reinterpret_cast<const FilterCommand&>(command).filterInfo);
        break;
    }
    case 26:
    {
        bool enable = reinterpret_cast<const FlagsCommand&>(command).enableFlags != 0;
        uint32_t bodyId = command.id;
        const char* action = enable ? "enable" : "disable";
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "updateBodyFlagsCommand Id="), bodyId), action), " flags="), reinterpret_cast<const FlagsCommand&>(command).flags);
        break;
    }
    case 27:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "rebuildBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 28:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "updateBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 29:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "enableBodyDeactivationCommand Id="), bodyId), "value="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 30:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "setBodyCollisionLookAheadDistance Id="), bodyId), " distance="), reinterpret_cast<const LookAheadCommand&>(command).distance), " tempExpansionVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(&stream, "Reserved "), bodyId);
        break;
    }
    case 40:
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(&stream, "setGravity "), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    case 41:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_ushort(hkOstream_operator_shl_char_2(&stream, "setMaterialFriction Id="), material), " dynamicFriction="), value);
        break;
    }
    case 42:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        hkOstream_operator_shl_float(hkOstream_operator_shl_char_2(hkOstream_operator_shl_ushort(hkOstream_operator_shl_char_2(&stream, "setMaterialRestitution Id="), material), " restitution="), value);
        break;
    }
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
        break;
    default:
        return;
    }
}
}   // namespace ns_hknpApiCommandProcessor_print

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
extern const char str_activateBody_Id[];
extern const char str_deactivateBody_Id[];

void* hkOstream_operator_shl_char_2(void* logger, const char* message);
void hkOstream_operator_shl_uint(void* stream, int id);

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
        stream = hkOstream_operator_shl_char_2(logger, str_activateBody_Id);
    else
        stream = hkOstream_operator_shl_char_2(logger, str_deactivateBody_Id);

    hkOstream_operator_shl_uint(stream, id);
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

hkOstream* hkOstream_operator_shl_char_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_uint(hkOstream* out, int value);              // hkOstream::operator<< (a number)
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
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(out, "applyAngularImpulse Id="), id), " impulse="), vector);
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
extern uint8_t str_to[];
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_int(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpAttachBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("atachBody Id="));
  value3 = hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_operator_shl_char_2((uint64_t)(value3), (uint64_t)(str_to));
  value3 = hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(value1));
  value3 = hkOstream_operator_shl_char_2((uint64_t)(value3), (uint64_t)(" updateInertia="));
  hkOstream_operator_shl_int((uint64_t)(value3), (uint64_t)(*(uint32_t *)(argument1 + 0x10)));
  return;
}
}   // namespace ns_hknpAttachBodyCommand_printCommand

// @f4 0x141770f40
namespace ns_hknpCreateBodyCommand_printCommand {
void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);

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
    void* result = hkOstream_operator_shl_char_2(stream, "createBody Id=");
    result = hkOstream_operator_shl_uint(result, motionId);
    result = hkOstream_operator_shl_char_2(result, " motionId=");
    hkOstream_operator_shl_uint(result, bodyId);
}
}   // namespace ns_hknpCreateBodyCommand_printCommand

// @f4 0x141770f90
namespace ns_hknpDestroyBodyCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpDestroyBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("destroyBody Id="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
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

void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);
void hkOstream_operator_shl_int(void* stream, uint32_t value);

void hknpDetachBodyCommand_printCommand(DetachParams* params, void* unused, void* stream)
{
    uint32_t bodyId = params->bodyId;
    void* result = hkOstream_operator_shl_char_2(stream, "detachBody Id=");
    result = hkOstream_operator_shl_uint(result, bodyId);
    result = hkOstream_operator_shl_char_2(result, " updateInertia=");
    hkOstream_operator_shl_int(result, params->updateInertia);
}
}   // namespace ns_hknpDetachBodyCommand_printCommand

// @f4 0x141771020
namespace ns_hknpEnableBodyDeactivationCommand_printCommand {
extern void hkOstream_operator_shl_hkBool(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpEnableBodyDeactivationCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("enableBodyDeactivationCommand Id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)("value="));
  hkOstream_operator_shl_hkBool((uint64_t)(value2), (uint64_t)(*(uint8_t *)(argument1 + 0xc)));
  return;
}
}   // namespace ns_hknpEnableBodyDeactivationCommand_printCommand

// @f4 0x141771070
namespace ns_hknpRebuildBodyCollisionCachesCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpRebuildBodyCollisionCachesCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("rebuildBodyCollisionCaches Id="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpRebuildBodyCollisionCachesCommand_printCommand

// @f4 0x1417710a0
namespace ns_hknpReintegrateBodyCommand_printCommand {
extern char str_t[];

void* hkOstream_operator_shl_char_2(void* self, const char* text);
void* hkOstream_operator_shl_uint(void* self, uint32_t value);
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
    void* result = hkOstream_operator_shl_char_2(logger, "reintegrateBody Id=");
    result = hkOstream_operator_shl_uint(result, id);
    result = hkOstream_operator_shl_char_2(result, str_t);
    return hkOstream_operator_shl_float(result, info->bodyValue);
}
}   // namespace ns_hknpReintegrateBodyCommand_printCommand

// @f4 0x1417710f0
namespace ns_hknpRemoveBodyCommand_printCommand {
extern void hkOstream_operator_shl_hkBool(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpRemoveBodyCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("removeBody Id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(" isLastInBatch="));
  hkOstream_operator_shl_hkBool((uint64_t)(value2), (uint64_t)(*(uint8_t *)(argument1 + 0xc)));
  return;
}
}   // namespace ns_hknpRemoveBodyCommand_printCommand

// @f4 0x141771140
namespace ns_hknpReserved1VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved1VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved1VelocityCommand_printCommand

// @f4 0x141771170
namespace ns_hknpReserved2VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved2VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved2VelocityCommand_printCommand

// @f4 0x1417711a0
namespace ns_hknpReserved3VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved3VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved3VelocityCommand_printCommand

// @f4 0x1417711d0
namespace ns_hknpReserved4VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved4VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved4VelocityCommand_printCommand

// @f4 0x141771200
namespace ns_hknpReserved5VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved5VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved5VelocityCommand_printCommand

// @f4 0x141771230
namespace ns_hknpReserved6VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved6VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved6VelocityCommand_printCommand

// @f4 0x141771260
namespace ns_hknpReserved7VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved7VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved7VelocityCommand_printCommand

// @f4 0x141771290
namespace ns_hknpReserved8VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved8VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved8VelocityCommand_printCommand

// @f4 0x1417712c0
namespace ns_hknpReserved9VelocityCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpReserved9VelocityCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("Reserved "));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hknpReserved9VelocityCommand_printCommand

// @f4 0x1417712f0
namespace ns_hknpSetBodyAngularVelocityCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_char_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_uint(hkOstream* out, int value);              // hkOstream::operator<< (a number)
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
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(out, "setBodyAngularVelocity Id="), id), " angularVelocity="), vector);
}
}   // namespace ns_hknpSetBodyAngularVelocityCommand_printCommand

// @f4 0x141771340
namespace ns_hknpSetBodyCenterOfMassCommand_printCommand {
struct hkOstream;

hkOstream* hkOstream_operator_shl_char_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_uint(hkOstream* out, int value);              // hkOstream::operator<< (a number)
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
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(out, "setBodyCenterOfMass Id="), id), " com="), vector);
}
}   // namespace ns_hknpSetBodyCenterOfMassCommand_printCommand

// @f4 0x141771390
namespace ns_hknpSetBodyCollisionFilterInfoCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpSetBodyCollisionFilterInfoCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("setBodyCollisionFilterInfo Id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(" filterInfo="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(*(uint32_t *)(argument1 + 0xc)));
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

hkOstream* hkOstream_operator_shl_char_2(hkOstream* out, const char* text);       // hkOstream::operator<< (a string)
hkOstream* hkOstream_operator_shl_uint(hkOstream* out, int value);              // hkOstream::operator<< (a number)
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
    hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_char_2(hkOstream_operator_shl_uint(hkOstream_operator_shl_char_2(out, "setBodyLinearVelocity Id="), id), " linearVelocity="), vector);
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

hkOstream& hkOstream_operator_shl_char(hkOstream& out, uint8_t value);
hkOstream& hkOstream_operator_shl_char_2(hkOstream& out, const char* text);
hkOstream& hkOstream_operator_shl_ushort(hkOstream& out, uint16_t value);
hkOstream& hkOstream_operator_shl_uint(hkOstream& out, uint32_t value);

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

    hkOstream& stream = hkOstream_operator_shl_char_2(out, "setBodyMaterial Id=");
    hkOstream& stream2 = hkOstream_operator_shl_uint(stream, id);
    hkOstream& stream3 = hkOstream_operator_shl_char_2(stream2, " materialId=");
    hkOstream& stream4 = hkOstream_operator_shl_ushort(stream3, materialId);
    hkOstream& stream5 = hkOstream_operator_shl_char_2(stream4, " cacheBehavior=");
    hkOstream_operator_shl_char(stream5, cacheBehavior);
}
}   // namespace ns_hknpSetBodyMaterialCommand_printCommand

// @f4 0x141771580
namespace ns_hknpSetBodyMotionCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpSetBodyMotionCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint32_t value2;
  uint64_t value3;

  value1 = *(uint32_t *)(argument1 + 0xc);
  value2 = *(uint32_t *)(argument1 + 8);
  value3 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("setBodyMotion Id="));
  value3 = hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(value2));
  value3 = hkOstream_operator_shl_char_2((uint64_t)(value3), (uint64_t)(" motionId="));
  hkOstream_operator_shl_uint((uint64_t)(value3), (uint64_t)(value1));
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

void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_uint(void* stream, uint32_t value);
void hkOstream_operator_shl_ushort(void* stream, uint16_t value);

void hknpSetBodyMotionPropertiesCommand_printCommand(Record* record, void* unused, void* stream)
{
    uint16_t propertiesId = record->propertiesId;
    uint32_t bodyId = record->bodyId;

    void* result = hkOstream_operator_shl_char_2(stream, "setBodyMotionProperties Id=");
    result = hkOstream_operator_shl_uint(result, bodyId);
    result = hkOstream_operator_shl_char_2(result, " propertiesId=");
    hkOstream_operator_shl_ushort(result, propertiesId);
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

extern char str_setBodyQuality_Id[];
extern char str_qualityId[];
extern char str_cacheBehavior[];

hkOstream& hkOstream_operator_shl_char(hkOstream& stream, char value);
hkOstream& hkOstream_operator_shl_char_2(hkOstream& stream, const char* text);
hkOstream& hkOstream_operator_shl_uint(hkOstream& stream, unsigned int value);

// src: PC_PDB_2019 0x141771730
void hknpSetBodyQualityCommand::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned char qualityId = m_qualityIdByte;
    unsigned int id = m_qualityId;
    const hknpSetBodyQualityCommand* self = this;
    hkOstream& stream = hkOstream_operator_shl_char_2(out, str_setBodyQuality_Id);
    hkOstream& stream2 = hkOstream_operator_shl_uint(stream, id);
    hkOstream& stream3 = hkOstream_operator_shl_char_2(stream2, str_qualityId);
    hkOstream& stream4 = hkOstream_operator_shl_char(stream3, (char)qualityId);
    unsigned char cacheBehavior = self->m_collisionCacheBehavior;
    hkOstream& stream5 = hkOstream_operator_shl_char_2(stream4, str_cacheBehavior);
    hkOstream_operator_shl_char(stream5, (char)cacheBehavior);
}
}   // namespace ns_hknpSetBodyQualityCommand_printCommand

// @f4 0x1417717b0
namespace ns_hknpSetBodyShapeCommand_printCommand {
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_int(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpSetBodyShapeCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("setBodyShape Id="));
  value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
  value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(" shape="));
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

extern const char str_setMaterialFriction_Id[];
extern const char str_dynamicFriction[];

extern "C" {
    hkOstream_771900& hkOstream_operator_shl_char_2(hkOstream_771900& out, const char* text);
    hkOstream_771900& hkOstream_operator_shl_ushort(hkOstream_771900& out, uint16_t value);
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

    hkOstream_771900* stream = &hkOstream_operator_shl_char_2(out, str_setMaterialFriction_Id);
    stream = &hkOstream_operator_shl_ushort(*stream, materialId);
    stream = &hkOstream_operator_shl_char_2(*stream, str_dynamicFriction);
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
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern void hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hknpUpdateBodyCollisionCachesCommand_printCommand(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t value2;

  value1 = *(uint32_t *)(argument1 + 8);
  value2 = hkOstream_operator_shl_char_2((uint64_t)(argument3), (uint64_t)("updateBodyCollisionCaches Id="));
  hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1));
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
