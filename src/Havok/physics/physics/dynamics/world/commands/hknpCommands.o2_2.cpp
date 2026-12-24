// Functions of Havok/physics/physics/dynamics/world/commands/hknpCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>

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

hkOstream* hkOstream_operator_shl_u_int(hkOstream*, uint32_t);
hkOstream* hkOstream_operator_shl_int(hkOstream*, int);
hkOstream* hkOstream_operator_shl_hkBool(hkOstream*, hkBool);
hkOstream* hkOstream_operator_shl_hkOStream(hkOstream*, char);
hkOstream* hkOstream_operator_shl_u_short(hkOstream*, uint16_t);
hkOstream* hkOstream_operator_shl_float(hkOstream*, float);
hkOstream* hkOstream_operator_shl_hkVector4f(hkOstream*, const hkVector4f&);
hkOstream* hkOstream_operator_shl_hkTransformf(hkOstream*, const hkTransformf&);
hkOstream* hkOstream_operator_shl_hkQuaternionf(hkOstream*, const hkQuaternionf&);
hkOstream* hkOstream_operator_shl_hkOStream_2(hkOstream*, const char*);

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
        hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "createBody Id="), bodyId), " motionId="), motion);
        break;
    }
    case 1:
    {
        char flags = reinterpret_cast<const AddCommand&>(command).additionFlags;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkOStream(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "addBody Id="), bodyId), " additionMode="), reinterpret_cast<const AddCommand&>(command).additionMode), " additionFlags="), flags), " isLastInBatch="), reinterpret_cast<const AddCommand&>(command).lastAdded);
        break;
    }
    case 2:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "destroyBody Id="), bodyId);
        break;
    }
    case 3:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "removeBody Id="), bodyId), " isLastInBatch="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 4:
    {
        uint32_t compound = reinterpret_cast<const AttachCommand&>(command).compoundId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "atachBody Id="), bodyId), " to "), compound), " updateInertia="), reinterpret_cast<const AttachCommand&>(command).inertia);
        break;
    }
    case 5:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "detachBody Id="), bodyId), " updateInertia="), reinterpret_cast<const DetachCommand&>(command).updateMode);
        break;
    }
    case 6:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkTransformf(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyTransform Id="), bodyId), " transform="), reinterpret_cast<const TransformCommand&>(command).transform), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 7:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyPosition Id="), bodyId), " position="), reinterpret_cast<const VectorCommand&>(command).vector), " activationBehavior="), reinterpret_cast<const TransformCommand&>(command).activation);
        break;
    }
    case 8:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkQuaternionf(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyOrientation Id="), bodyId), " orientation="), reinterpret_cast<const OrientationCommand&>(command).orientation), " pivot="), reinterpret_cast<const OrientationCommand&>(command).pivot), " activationBehavior="), reinterpret_cast<const OrientationCommand&>(command).orientationActivation);
        break;
    }
    case 9:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 10:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyLinearVelocity Id="), bodyId), " linearVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 11:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyAngularVelocity Id="), bodyId), " angularVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 12:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "applyLinearImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 13:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "applyAngularImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 14:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "applyPointImpulse Id="), bodyId), " impulse="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 15:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setPointVelocity Id="), bodyId), " velocity="), reinterpret_cast<const VectorCommand&>(command).vector), " position="), reinterpret_cast<const VectorCommand&>(command).secondVector);
        break;
    }
    case 16:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_float(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "reintegrateBody Id="), bodyId), " t="), reinterpret_cast<const ReintegrationCommand&>(command).fraction);
        break;
    }
    case 17:
    {
        uint32_t motion = reinterpret_cast<const MotionCommand&>(command).motionId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyMotion Id="), bodyId), " motionId="), motion);
        break;
    }
    case 18:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_float(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyMass Id="), bodyId), " massOrNegativeDensity="), reinterpret_cast<const MassCommand&>(command).massOrNegativeDensity);
        break;
    }
    case 19:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyCenterOfMass Id="), bodyId), " com="), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    }
    case 20:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyShape Id="), bodyId), " shape="), reinterpret_cast<const ShapeCommand&>(command).shape);
        break;
    }
    case 21:
    {
        uint16_t properties = reinterpret_cast<const PropertiesCommand&>(command).propertiesId;
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_u_short(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyMotionProperties Id="), bodyId), " propertiesId="), properties);
        break;
    }
    case 22:
    {
        uint16_t material = reinterpret_cast<const MaterialCommand&>(command).materialId;
        uint32_t bodyId = command.id;
        char behavior = reinterpret_cast<const MaterialCommand&>(command).materialCacheBehavior;
        hkOstream_operator_shl_hkOStream(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_short(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyMaterial Id="), bodyId), " materialId="), material), " cacheBehavior="), behavior);
        break;
    }
    case 23:
    {
        char quality = reinterpret_cast<const QualityCommand&>(command).qualityId;
        uint32_t bodyId = command.id;
        hkOstream* out = hkOstream_operator_shl_hkOStream(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyQuality Id="), bodyId), " qualityId="), quality);
        char behavior = reinterpret_cast<const QualityCommand&>(command).qualityCacheBehavior;
        hkOstream_operator_shl_hkOStream(hkOstream_operator_shl_hkOStream_2(out, " cacheBehavior="), behavior);
        break;
    }
    case 24:
    {
        uint32_t bodyId = command.id;
        if (static_cast<bool>(reinterpret_cast<const ToggleCommand&>(command).enabled))
            hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "activateBody Id="), bodyId);
        else
            hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "deactivateBody Id="), bodyId);
        break;
    }
    case 25:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyCollisionFilterInfo Id="), bodyId), " filterInfo="), reinterpret_cast<const FilterCommand&>(command).filterInfo);
        break;
    }
    case 26:
    {
        bool enable = reinterpret_cast<const FlagsCommand&>(command).enableFlags != 0;
        uint32_t bodyId = command.id;
        const char* action = enable ? "enable" : "disable";
        hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "updateBodyFlagsCommand Id="), bodyId), action), " flags="), reinterpret_cast<const FlagsCommand&>(command).flags);
        break;
    }
    case 27:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "rebuildBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 28:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "updateBodyCollisionCaches Id="), bodyId);
        break;
    }
    case 29:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkBool(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "enableBodyDeactivationCommand Id="), bodyId), "value="), reinterpret_cast<const ToggleCommand&>(command).enabled);
        break;
    }
    case 30:
    {
        uint32_t bodyId = command.id;
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_float(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "setBodyCollisionLookAheadDistance Id="), bodyId), " distance="), reinterpret_cast<const LookAheadCommand&>(command).distance), " tempExpansionVelocity="), reinterpret_cast<const VectorCommand&>(command).vector);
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
        hkOstream_operator_shl_u_int(hkOstream_operator_shl_hkOStream_2(&stream, "Reserved "), bodyId);
        break;
    }
    case 40:
        hkOstream_operator_shl_hkVector4f(hkOstream_operator_shl_hkOStream_2(&stream, "setGravity "), reinterpret_cast<const VectorCommand&>(command).vector);
        break;
    case 41:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        hkOstream_operator_shl_float(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_short(hkOstream_operator_shl_hkOStream_2(&stream, "setMaterialFriction Id="), material), " dynamicFriction="), value);
        break;
    }
    case 42:
    {
        float value = reinterpret_cast<const MaterialValueCommand&>(command).halfValue.getFloat32();
        uint16_t material = reinterpret_cast<const MaterialValueCommand&>(command).targetMaterial;
        hkOstream_operator_shl_float(hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_u_short(hkOstream_operator_shl_hkOStream_2(&stream, "setMaterialRestitution Id="), material), " restitution="), value);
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
