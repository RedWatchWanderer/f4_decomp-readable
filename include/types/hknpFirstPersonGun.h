// hknpFirstPersonGun: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkTransformf;
class hkVector4f;
struct hknpBodyId;
class hknpWorld;

class hknpFirstPersonGun : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum Type
    {
        WEAPON_TYPE_INVALID,
        WEAPON_TYPE_BALLGUN,
        WEAPON_TYPE_GRENADEGUN,
        WEAPON_TYPE_GRAVITYGUN,
        WEAPON_TYPE_MOUNTEDBALLGUN,
        WEAPON_TYPE_TWEAKERGUN,
        WEAPON_TYPE_MISSILEGUN,
        WEAPON_TYPE_RAYCASTGUN,
        WEAPON_TYPE_SPHEREGUN,
        WEAPON_TYPE_STICKYGUN,
        WEAPON_TYPE_NUM_TYPES,
    };

    virtual ~hknpFirstPersonGun();
    virtual void initGun(hknpWorld *);
    virtual void fireGun(hknpWorld *, const hkTransformf &);
    virtual void stepGun(float, hknpWorld *, hknpBodyId, const hkTransformf &, bool, bool);
    virtual void quitGun(hknpWorld *);
    virtual const char *getName() const;
    virtual void reset(hknpWorld *);
    static void calcVelocityToTarget(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, hkVector4f &);

    uint8_t m_type[0x1];   // hkEnum<enum hknpFirstPersonGun::Type,unsigned char>, 0x10
    hkStringPtr m_name;   // 0x18
    uint8_t m_keyboardKey[0x1];   // hkEnum<enum hknpFirstPersonGun::KeyboardKey,unsigned char>, 0x20
    __declspec(align(8)) uint8_t m_listeners[0x10];   // hkArray<hknpFirstPersonGunBulletListener *,hkContainerHeapAllocator>, 0x28
    unsigned int m_collisionFilterInfo;   // 0x38
};   // 0x40
