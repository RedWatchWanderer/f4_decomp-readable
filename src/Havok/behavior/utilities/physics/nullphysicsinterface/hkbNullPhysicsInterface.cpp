// Functions of Havok/behavior/utilities/physics/nullphysicsinterface/hkbNullPhysicsInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141f518d0
namespace ns_hkbNullPhysicsInterface_createRagdollInterface {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createRagdollInterface();
};

int BGSActionData::hkbNullPhysicsInterface_createRagdollInterface() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_createRagdollInterface

// @f4 0x141f518e0
namespace ns_hkbNullPhysicsInterface_createCharacterController {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createCharacterController();
};

int BGSActionData::hkbNullPhysicsInterface_createCharacterController() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_createCharacterController

// @f4 0x141f518f0
namespace ns_hkbNullPhysicsInterface_createRagdollController {
// returns 0 (shared stub, caller unknown)
int hkbNullPhysicsInterface_createRagdollController() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_createRagdollController

// @f4 0x141f51900
namespace ns_hkbNullPhysicsInterface_castRay_hkVector4f_hkVector4f_float_hkVector4f {
unsigned char* hkbNullPhysicsInterface_castRay_hkVector4f_hkVector4f_float_hkVector4f(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace ns_hkbNullPhysicsInterface_castRay_hkVector4f_hkVector4f_float_hkVector4f

// @f4 0x141f51910
namespace ns_hkbNullPhysicsInterface_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f {
unsigned char* hkbNullPhysicsInterface_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace ns_hkbNullPhysicsInterface_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f

// @f4 0x141f51920
namespace ns_hkbNullPhysicsInterface_getNearbyRigidBodies {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_getNearbyRigidBodies() {
}
}   // namespace ns_hkbNullPhysicsInterface_getNearbyRigidBodies

// @f4 0x141f51930
namespace ns_hkbNullPhysicsInterface_isRigidBodyInWorld {
unsigned char* hkbNullPhysicsInterface_isRigidBodyInWorld(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace ns_hkbNullPhysicsInterface_isRigidBodyInWorld

// @f4 0x141f51940
namespace ns_hkbNullPhysicsInterface_isCollisionEnabled {
unsigned char* hkbNullPhysicsInterface_isCollisionEnabled(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace ns_hkbNullPhysicsInterface_isCollisionEnabled

// @f4 0x141f51950
namespace ns_hkbNullPhysicsInterface_getGravity {
class hkVector4f { public: __m128 quad; };
class hkbNullPhysicsInterface { public: virtual void getGravity(hkVector4f& gravityOut) const; };
// src: PC_PDB_2019 0x141f51950
void hkbNullPhysicsInterface::getGravity(hkVector4f& gravityOut) const { gravityOut.quad = _mm_setzero_ps(); }
}   // namespace ns_hkbNullPhysicsInterface_getGravity

// @f4 0x141f51960
namespace ns_hkbNullPhysicsInterface_step {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_step() {
}
}   // namespace ns_hkbNullPhysicsInterface_step

// @f4 0x141f51970
namespace ns_hkbNullPhysicsInterface_getRigidBodyCenterOfMassImpl {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rigidBody, hkVector4f& comOut) const = 0;
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rigidBody, hkVector4f& comOut) const;
};

// The null physics interface has no bodies: every center of mass is the origin.
// src: PC_PDB_2019 0x141f51970
void hkbNullPhysicsInterface::getRigidBodyCenterOfMassImpl(hkReferencedObject*, hkVector4f& comOut) const
{
    comOut.m_quad = _mm_setzero_ps();
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyCenterOfMassImpl

// @f4 0x141f51980
namespace ns_hkbNullPhysicsInterface_setRigidBodyTransformImpl {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyTransformImpl() {
}
}   // namespace ns_hkbNullPhysicsInterface_setRigidBodyTransformImpl

// @f4 0x141f51990
namespace ns_hkbNullPhysicsInterface_getRigidBodyTransformImpl {
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

void hkbNullPhysicsInterface_getRigidBodyTransformImpl(void* unused, void* unused2, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = g_vectorfConstants_32_m128_f32_0;
    out[2] = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyTransformImpl

// @f4 0x141f519c0
namespace ns_hkbNullPhysicsInterface_getRigidBodyFutureTransformImpl {
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

void hkbNullPhysicsInterface_getRigidBodyFutureTransformImpl(void* unused1, void* unused2, void* unused3, __m128* out)
{
    out[0] = _mm_setzero_ps();
    out[1] = g_vectorfConstants_32_m128_f32_0;
    out[2] = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyFutureTransformImpl

// @f4 0x141f519f0
namespace ns_hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl();
};

int BGSActionData::hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyLocalFrameImpl

// @f4 0x141f51a00
namespace ns_hkbNullPhysicsInterface_setRigidBodyAngularVelocityImpl {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyAngularVelocityImpl() {
}
}   // namespace ns_hkbNullPhysicsInterface_setRigidBodyAngularVelocityImpl

// @f4 0x141f51a10
namespace ns_hkbNullPhysicsInterface_getRigidBodyAngularVelocityImpl {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& linearVelocityOut) const = 0;
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& linearVelocityOut) const;
};

// The null physics interface has no bodies: every linear velocity is zero.
// src: PC_PDB_2019 0x141f51a10
void hkbNullPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject*, hkVector4f& linearVelocityOut) const
{
    linearVelocityOut.m_quad = _mm_setzero_ps();
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyAngularVelocityImpl

// @f4 0x141f51a20
namespace ns_hkbNullPhysicsInterface_setRigidBodyLinearVelocityImpl {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyLinearVelocityImpl() {
}
}   // namespace ns_hkbNullPhysicsInterface_setRigidBodyLinearVelocityImpl

// @f4 0x141f51a30
namespace ns_hkbNullPhysicsInterface_getRigidBodyLinearVelocityImpl {
struct hkVector4f
{
    __m128 m_quad;
};

class hkReferencedObject;

class hkbPhysicsInterface
{
public:
    virtual ~hkbPhysicsInterface();
};

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* rigidBody, hkVector4f& vectorOut) const;
};

// Another zero-vector getter of the null physics interface. The 2019 symbols give this address the same name and
// declaration as 0x141f51a10 (getRigidBodyLinearVelocityImpl), so it keeps its address name here.
void hkbNullPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject*, hkVector4f& vectorOut) const
{
    vectorOut.m_quad = _mm_setzero_ps();
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyLinearVelocityImpl

// @f4 0x141f51a40
namespace ns_hkbNullPhysicsInterface_getRigidBodyTypeImpl {
int hkbNullPhysicsInterface_getRigidBodyTypeImpl()
{
    return -1;
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyTypeImpl

// @f4 0x141f51a50
namespace ns_hkbNullPhysicsInterface_setRigidBodyTypeImpl {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyTypeImpl() {
}
}   // namespace ns_hkbNullPhysicsInterface_setRigidBodyTypeImpl

// @f4 0x141f51a60
namespace ns_hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl();
};

int BGSActionData::hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyCollisionFilterInfoImpl

// @f4 0x141f51a70
namespace ns_hkbNullPhysicsInterface_setRigidBodyCollisionFilterInfoImpl {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyCollisionFilterInfoImpl() {
}
}   // namespace ns_hkbNullPhysicsInterface_setRigidBodyCollisionFilterInfoImpl

// @f4 0x141f51a80
namespace ns_hkbNullPhysicsInterface_disableRigidBodyCollisionImpl {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_disableRigidBodyCollisionImpl() {
}
}   // namespace ns_hkbNullPhysicsInterface_disableRigidBodyCollisionImpl

// @f4 0x141f51a90
namespace ns_hkbNullPhysicsInterface_getRigidBodyPropertyImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkbNullPhysicsInterface_getRigidBodyPropertyImpl(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkbNullPhysicsInterface_getRigidBodyPropertyImpl

// @f4 0x141f51ab0
namespace ns_hkbNullPhysicsInterface_setRigidBodyPropertyImpl {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_setRigidBodyPropertyImpl() {
}
}   // namespace ns_hkbNullPhysicsInterface_setRigidBodyPropertyImpl

// @f4 0x141f51ac0
namespace ns_hkbNullPhysicsInterface_createConstraintImpl {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkbNullPhysicsInterface_createConstraintImpl();
};

int BGSActionData::hkbNullPhysicsInterface_createConstraintImpl() {
    return 0;
}
}   // namespace ns_hkbNullPhysicsInterface_createConstraintImpl

// @f4 0x141f51ad0
namespace ns_hkbNullPhysicsInterface_removeConstraintImpl {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_removeConstraintImpl() {
}
}   // namespace ns_hkbNullPhysicsInterface_removeConstraintImpl

// @f4 0x141f51ae0
namespace ns_hkbNullPhysicsInterface_lock {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_lock() {
}
}   // namespace ns_hkbNullPhysicsInterface_lock

// @f4 0x141f51af0
namespace ns_hkbNullPhysicsInterface_unlock {
// Empty stub: returns immediately without touching any state.
void hkbNullPhysicsInterface_unlock() {
}
}   // namespace ns_hkbNullPhysicsInterface_unlock
