// Functions of Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f9be40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpVehicleLinearCastWheelCollide_init {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpConvexShape;
class hknpVehicleInstance;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpVehicleData
{
    struct WheelComponentParams
    {
        float m_radius;         // 0x00
        float m_mass;           // 0x04
        float m_width;          // 0x08
        float m_friction;       // 0x0c
        float m_viscosityFriction;
        float m_maxFriction;
        float m_slipAngle;
        float m_forceFeedbackMultiplier;
        float m_maxContactBodyAcceleration;
        hkInt8 m_axle;
    };

    char m_pad00[0x20];
    hkUint8 m_numWheels;                                                    // 0x20
    char m_pad21[0x90 - 0x21];
    hkArray<WheelComponentParams, hkContainerHeapAllocator> m_wheelParams;   // 0x90
};

class hknpUnaryAction
{
public:
    char m_pad00[0x18];
    hknpBodyId m_body;          // 0x18
};

class hknpVehicleInstance : public hknpUnaryAction
{
public:
    char m_pad1c[0x28 - 0x1c];
    hknpVehicleData* m_data;    // 0x28
};

class hknpVehicleLinearCastWheelCollide
{
public:
    struct WheelState
    {
        hkVector4f m_aabb[2];           // 0x00
        const hknpConvexShape* m_shape; // 0x20
        hkVector4f m_transform[4];      // 0x30
        hkVector4f m_to;                // 0x70
    };

    virtual ~hknpVehicleLinearCastWheelCollide();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void init(const hknpVehicleInstance* vehicle);

    hknpConvexShape* createWheelShape(float width, float radius);
    void updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelIndex);

    char m_pad08[0x18 - 8];
    hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;    // 0x18
    float m_maxExtraPenetration;                                    // 0x28
    float m_startPointTolerance;                                    // 0x2c
    hknpBodyId m_chassisBody;                                       // 0x30
};

// src: PC_PDB_2019 0x141f9be40
void hknpVehicleLinearCastWheelCollide::init(const hknpVehicleInstance* vehicle)
{
    const int numWheels = vehicle->m_data->m_numWheels;

    if (m_wheelStates.getSize() == 0)
    {
        m_wheelStates.setSize(numWheels);
        for (hkUint8 i = 0; i < numWheels; ++i)
        {
            const hknpVehicleData::WheelComponentParams& params = vehicle->m_data->m_wheelParams[i];
            m_wheelStates[i].m_shape = createWheelShape(params.m_width, params.m_radius);
        }
    }

    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        updateWheelState(vehicle, i);
    }

    m_chassisBody = vehicle->m_body;
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_init
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9bf40
namespace ns_hknpVehicleLinearCastWheelCollide_createWheelShape {
class hkVector4f {
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class hknpConvexShape;

hknpConvexShape* createCylinderShape_float_float_int_hkVector4f(float halfWidth, float radius, int numVertices, const hkVector4f& axis);

class hknpVehicleLinearCastWheelCollide {
public:
    hknpConvexShape* createWheelShape(float width, float radius);
};

// src: PC_PDB_2019 0x141f9bf40 (the cylinder helper lives in an anonymous namespace and keeps its placeholder)
hknpConvexShape* hknpVehicleLinearCastWheelCollide::createWheelShape(float width, float radius) {
    hkVector4f up;
    up.set(0.0f, 0.0f, 1.0f, 0.0f);
    return createCylinderShape_float_float_int_hkVector4f(width * 0.5f, radius, 32, up);
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_createWheelShape

// @f4 0x141f9bf80
namespace ns_hknpVehicleLinearCastWheelCollide_setWheelShapes {
class hknpShape:public hkReferencedObject {};
class hknpVehicleData {public:unsigned __int64 field00,field08,field10,field18;hkUint8 m_numWheels;};
class hknpVehicleInstance {public:unsigned __int64 field00,field08,field10,field18,field20;hknpVehicleData* m_data;};
class hknpVehicleLinearCastWheelCollide {public:struct WheelState {unsigned __int64 field00,field08,field10,field18;hknpShape* m_shape;unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78;};unsigned __int64 field00,field08,field10;hkArray<WheelState,hkContainerHeapAllocator> m_wheelStates;void setWheelShapes(hknpVehicleInstance const*,hkArray<hknpShape*,hkContainerHeapAllocator> const&);};
// src: PC_PDB_2019 0x141f9bf80
void hknpVehicleLinearCastWheelCollide::setWheelShapes(hknpVehicleInstance const* vehicle,hkArray<hknpShape*,hkContainerHeapAllocator> const& shapes){int numWheels=vehicle->m_data->m_numWheels;m_wheelStates.setSize(numWheels);for(hkUint8 i=0;i<numWheels;++i){m_wheelStates[i].m_shape=shapes[i];shapes[i]->addReference();}}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_setWheelShapes
