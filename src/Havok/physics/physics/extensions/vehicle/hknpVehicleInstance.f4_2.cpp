// Functions of Havok/physics/physics/extensions/vehicle/hknpVehicleInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f98580
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpVehicleInstance_updateComponents {
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

struct hknpVehicleWheelCollide { struct CollisionDetectionWheelOutput; };
struct hknpVehicleAerodynamics { struct AerodynamicsDragOutput; };
struct hknpVehicleDriverInput {
    struct FilteredDriverInputOutput { float acceleration, brake, steering; bool handbrake, reverse; };
};
struct hknpVehicleTransmission {
    struct TransmissionOutput { float transmissionRPM, mainTransmittedTorque; float* m_wheelsTransmittedTorque;
        signed char wheelCount; bool reversing; signed char gear; bool delayed; float clutchDelay; };
};
struct hknpVehicleBrake {
    struct WheelBreakingOutput {
        hkInplaceArray<float, 32> m_brakingTorque;
        hkInplaceArray<hkBool, 32> m_isFixed;
        float wheelsTimeSinceMaxPedalInput;
    };
};
struct hknpVehicleData {
    struct WheelComponentParams { float m_radius, m_mass, m_width, m_friction, m_viscosityFriction, m_maxFriction, m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration; char m_axle; };
    char vehicleHeader[0x20];
    signed char m_numWheels;
    char axleData[0x6f];
    hkArray<WheelComponentParams> m_wheelParams;
};
class hknpVehicleInstance {
    char vehicleComponents[0x28];
    hknpVehicleData* m_data;
    typedef hknpVehicleWheelCollide::CollisionDetectionWheelOutput Collision;
    typedef hknpVehicleDriverInput::FilteredDriverInputOutput Driver;
    typedef hknpVehicleTransmission::TransmissionOutput Transmission;
    typedef hknpVehicleBrake::WheelBreakingOutput Brakes;
    typedef hknpVehicleAerodynamics::AerodynamicsDragOutput Aerodynamics;
protected:
    void updateWheels(float, const Collision*);
    void updateDriverInput(float, Driver&);
    void updateSteering(float, const Driver&);
    void updateTransmission(float, Transmission&);
    void updateEngine(float, const Driver&, const Transmission&);
    void updateBrake(float, const Driver&, Brakes&);
    void updateSuspension(float, const Collision*, hkArray<float>&);
    void updateAerodynamics(float, Aerodynamics&);
public:
    void updateComponents(float, const Collision*, Aerodynamics&, hkArray<float>&, hkArray<float>&);
};

// src: PC_PDB_2019 0x141f98580
void hknpVehicleInstance::updateComponents(float deltaTime, const Collision* cdInfo, Aerodynamics& aerodynamicsDragInfo,
                                            hkArray<float>& suspensionForceAtWheel, hkArray<float>& totalLinearForceAtWheel) {
    hkMonitorStream::getInstance().timer("TtUpdateComponents");
    Driver filteredDriverInputInfo;
    Transmission transmissionInfo;
    Brakes wheelBreakingInfo;
    transmissionInfo.m_wheelsTransmittedTorque = hkAllocateStack<float>(m_data->m_numWheels);
    updateWheels(deltaTime, cdInfo);
    updateDriverInput(deltaTime, filteredDriverInputInfo);
    updateSteering(deltaTime, filteredDriverInputInfo);
    updateTransmission(deltaTime, transmissionInfo);
    updateEngine(deltaTime, filteredDriverInputInfo, transmissionInfo);
    updateBrake(deltaTime, filteredDriverInputInfo, wheelBreakingInfo);
    updateSuspension(deltaTime, cdInfo, suspensionForceAtWheel);
    updateAerodynamics(deltaTime, aerodynamicsDragInfo);
    const hkArray<hknpVehicleData::WheelComponentParams>& wheels=m_data->m_wheelParams;
    for (int i=0; i<m_data->m_numWheels; ++i)
        totalLinearForceAtWheel[i] = (transmissionInfo.m_wheelsTransmittedTorque[i] + wheelBreakingInfo.m_brakingTorque[i]) / wheels[i].m_radius;
    hkDeallocateStack(transmissionInfo.m_wheelsTransmittedTorque, m_data->m_numWheels);
    hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hknpVehicleInstance_updateComponents
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f98d90
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpVehicleInstance_updateSteering {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpExternMeshShape
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hknpExternMeshShape[16*4]; }

class hknpVehicleInstance;
class hknpVehicleDriverInput {
public:
    struct FilteredDriverInputOutput {
        float m_acceleratorPedalInput;
        float m_brakePedalInput;
        float m_steeringWheelInput;
        hkBool m_handbrakeOn;
        hkBool m_tryingToReverse;
    };
};

class hknpVehicleSteering {
public:
    struct SteeringAnglesOutput {
        float m_mainSteeringAngle;
        float m_mainSteeringAngleAssumingNoReduction;
        hkInplaceArray<float, 32> m_wheelsSteeringAngle;
    };
    virtual ~hknpVehicleSteering();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void calcMainSteeringAngle(float deltaTime, const hknpVehicleInstance* vehicle,
        const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo,
        SteeringAnglesOutput& steeringOut);
};

class hknpVehicleInstance {
public:
    char m_base[0x38];
    hknpVehicleSteering* m_steering;
    char m_pad[0x100 - 0x40];
    float m_mainSteeringAngle;
    float m_mainSteeringAngleAssumingNoReduction;
    hkArray<float> m_wheelsSteeringAngle;
protected:
    void updateSteering(float deltaTime, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo);
};

// src: PC_PDB_2019 0x141f98d90
void hknpVehicleInstance::updateSteering(float deltaTime, const hknpVehicleDriverInput::FilteredDriverInputOutput& filteredDriverInputInfo)
{
    hknpVehicleSteering::SteeringAnglesOutput steeringInfo;
    steeringInfo.m_mainSteeringAngle = m_mainSteeringAngle;
    steeringInfo.m_mainSteeringAngleAssumingNoReduction = m_mainSteeringAngleAssumingNoReduction;
    int numWheels = m_wheelsSteeringAngle.getSize();
    steeringInfo.m_wheelsSteeringAngle.reserve(numWheels);
    steeringInfo.m_wheelsSteeringAngle.setSizeUnchecked(numWheels);
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); i++)
        steeringInfo.m_wheelsSteeringAngle[i] = m_wheelsSteeringAngle[i];

    m_steering->calcMainSteeringAngle(deltaTime, this, filteredDriverInputInfo, steeringInfo);

    m_mainSteeringAngle = steeringInfo.m_mainSteeringAngle;
    m_mainSteeringAngleAssumingNoReduction = steeringInfo.m_mainSteeringAngleAssumingNoReduction;
    for (int i = 0; i < m_wheelsSteeringAngle.getSize(); i++)
        m_wheelsSteeringAngle[i] = steeringInfo.m_wheelsSteeringAngle[i];
}
}   // namespace ns_hknpVehicleInstance_updateSteering
#pragma pop_macro("HK_MASKTOCMP_F")
