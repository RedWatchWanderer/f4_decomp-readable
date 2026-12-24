// Functions of Havok/physics/physics/dynamics/world/hknpWorldBodyCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <algorithm>
#include <intrin.h>

// @f4 0x1414b40e0
namespace ns_hknpWorld_applyBodyImpulseAt {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b40e0
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpMotionId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b40e0
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpMotionId m_motionId;   // 0x68
	char m_unknown06c[0x24];
};

// src: reasoned: fields at the offsets the body commands read
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
		char m_unknown028[0x18];
		hkVector4f m_linearVelocity;              // 0x40
		hkVector4f m_angularVelocity;             // 0x50
		char m_unknown060[0x20];
};

// src: PC_PDB_2019 0x1414b40e0
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b40e0
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b40e0
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b40e0
		void applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b40e0
void hknpWorld::applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpMotionId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f inverseInertia;
		inverseInertia.load<4>(motion.m_inverseInertia);

		// The impulse applied away from the centre of mass changes the linear and
		// the angular velocity of the motion.
		// Q14: the unit keeps its own copy of the impulse and reads the parameter once.
		hkVector4f const appliedImpulse = impulse;

		hkVector4f relativePosition;
		relativePosition.setSub(position, motion.m_centerOfMassAndMassFactor);

		hkVector4f torque;
		torque.setCross(relativePosition, appliedImpulse);

		hkVector4f angularVelocityChange;
		angularVelocityChange._setRotatedInverseDir(motion.m_orientation, torque);
		angularVelocityChange.mul(inverseInertia);
		angularVelocityChange.add(motion.m_angularVelocity);

		hkVector4f linearVelocityChange;
		linearVelocityChange.setMul(impulse, inverseInertia.getComponent<3>());
		linearVelocityChange.add(motion.m_linearVelocity);

		linearVelocityChange.zeroComponent<3>();
		motion.m_linearVelocity = linearVelocityChange;

		angularVelocityChange.zeroComponent<3>();
		motion.m_angularVelocity = angularVelocityChange;

		hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace ns_hknpWorld_applyBodyImpulseAt

// @f4 0x1414b4fb0
namespace ns_hknpWorld_setBodyCenterOfMass {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b4fb0
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b4fb0
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		char m_unknown010[0x70];
};

// src: PDB 1.10.155
struct hknpBody
{
	hkTransformf m_transform;             // 0x00
	unsigned int m_flags;                 // 0x40
	char m_unknown044[0x20];
	hknpBodyId m_nextAttachedBodyId;      // 0x64
	hknpBodyId m_motionId;                // 0x68
	char m_unknown06c[0x24];

	void setBodyToMotionTranslation(const hkVector4f& translation);
	void updateComCenteredBoundingRadius(const hknpMotion& motion);
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b4fb0
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b4fb0
		void setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b4fb0
void hknpWorld::setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		motion.m_centerOfMassAndMassFactor.setXYZ(centerOfMass);

		hknpBodyId attachedId = bodyId;
		do
		{
			hknpBody& attachedBody = m_bodyManager.m_bodies[attachedId.m_value];

			hkVector4f translationDelta;
			translationDelta.setSub(motion.m_centerOfMassAndMassFactor, attachedBody.m_transform.getTranslation());

			// The body rotation's columns turn into the rows of the inverse rotation.
			hkVector4f rotationRow0, rotationRow1, rotationRow2;
			rotationRow0 = attachedBody.m_transform.getRotation().getColumn<0>();
			rotationRow1 = attachedBody.m_transform.getRotation().getColumn<1>();
			rotationRow2 = attachedBody.m_transform.getRotation().getColumn<2>();
			{
				const hkQuadFloat32 tempLow = _mm_unpacklo_ps(rotationRow0.m_quad, rotationRow1.m_quad);
				const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(rotationRow0.m_quad, rotationRow1.m_quad), rotationRow2.m_quad, 0xE4);
				rotationRow0.m_quad = _mm_movelh_ps(tempLow, rotationRow2.m_quad);
				rotationRow1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(rotationRow0.m_quad, tempLow), rotationRow2.m_quad, 0xD4);
				rotationRow2.m_quad = tempHigh;
			}

			hkVector4f xb, yb, zb;
			xb.setBroadcast<0>(translationDelta);
			yb.setBroadcast<1>(translationDelta);
			zb.setBroadcast<2>(translationDelta);

			hkVector4f centerOfMassLocal;
			// Centre of mass in body space: the offset from the body's origin, rotated back.
			centerOfMassLocal.setMul(xb, rotationRow0);
			centerOfMassLocal.addMul(yb, rotationRow1);
			centerOfMassLocal.addMul(zb, rotationRow2);
			attachedBody.setBodyToMotionTranslation(centerOfMassLocal);
			attachedBody.updateComCenteredBoundingRadius(motion);
			attachedId = attachedBody.m_nextAttachedBodyId;
		}
		while ( attachedId.m_value != bodyId.m_value );

		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace ns_hknpWorld_setBodyCenterOfMass

// @f4 0x1414b7050
namespace ns_hknpWorld_updateBodyAabbOfAcceleratedMotion {
struct hknpBodyId {
    uint32_t value;
};

struct hknpMotion {
    uint8_t data[128];
};

struct hknpBody {
    uint8_t pad00[0x64];
    int32_t nextBodyId;
    uint8_t pad68[0x0a];
    uint8_t qualityIndex;
    uint8_t pad73[0x1d];
};

struct hknpWorld {
    uint8_t pad00[0x20];
    hknpBody* bodies;
    uint8_t pad28[0x158];
    uint8_t field180;
    uint8_t pad181[0x5f];
    uint8_t field1e0;
    uint8_t pad1e1[0x14f];
    uint8_t field330;
    uint8_t pad331[0x2a7];
    void* qualityTable;
    uint8_t pad5e0[0xb0];
    uint8_t field690;
    uint8_t pad691[0x14f];
};

void hknpThreadSafetyCheck_acquireReadAccess(void* state, int32_t index, void* arg);
void hknpThreadSafetyCheck_releaseReadAccess(void* state);
void hknpMotionUtil_calcSweptBodyAabb(hknpBody* body, hknpMotion const* motion, void* quality, void* tolerance, void* solverInfo, void* intSpaceUtil);

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, hknpMotion const& motion)
{
    hknpThreadSafetyCheck_acquireReadAccess(&world->field690, (int32_t)bodyId.value, (void*)&motion);
    void* qualityTable = world->qualityTable;
    hknpThreadSafetyCheck_releaseReadAccess(&world->field690);

    int32_t current = (int32_t)bodyId.value;
    do {
        hknpBody* body = &world->bodies[current];
        hknpMotionUtil_calcSweptBodyAabb(body, &motion, (uint8_t*)qualityTable + ((uint64_t)body->qualityIndex + 2) * 16,
                      &world->field1e0, &world->field330, &world->field180);
        current = body->nextBodyId;
    } while (current != (int32_t)bodyId.value);
}
}   // namespace ns_hknpWorld_updateBodyAabbOfAcceleratedMotion

// @f4 0x1414b7ad0
namespace ns_hkInplaceArray_hknpBodyId_32_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_hknpBodyId_32_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_hknpBodyId_32_hkContainerHeapAllocator_dtor

// @f4 0x1414b7c40
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotion_applyAngularImpulse_hknpWorldBodyCommands {
#define g_vectorfConstants g_vectorfConstants_2

class hknpMotion
{
public:
    void _applyAngularImpulse(const hkVector4f& angImpulseWorld);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174eeb0
void hknpMotion::_applyAngularImpulse(const hkVector4f& angImpulseWorld)
{
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f localImpulse;
    localImpulse._setRotatedInverseDir(m_orientation, angImpulseWorld);
    localImpulse.mul(invInertia);
    m_angularVelocity.add(localImpulse);
}
}   // namespace ns_hknpMotion_applyAngularImpulse_hknpWorldBodyCommands
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b7d00
namespace ns_hknpMotion_applyPointImpulse_hknpWorldBodyCommands {
extern "C" {
extern const __m128 g_vectorfConstants_18_m128_f32_0;
}

class hknpMotion {
public:
    void _applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    uint8_t m_pad28[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x1414b7d00
void hknpMotion::_applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position) {
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f relPos;
    relPos.setSub(position, m_centerOfMassAndMassFactor);

    hkVector4f angImp;
    angImp.setCross(relPos, impulse);

    hkVector4f q = m_orientation.m_vec;
    hkSimdFloat32 qReal = q.getComponent<3>();
    hkVector4f qImag2;
    qImag2.m_quad = _mm_sub_ps(_mm_mul_ps(qReal.m_real, qReal.m_real), g_vectorfConstants_18_m128_f32_0);

    hkSimdFloat32 dot = q.dot<3>(angImp);
    hkVector4f crossVQ;
    crossVQ.setCross(angImp, q);

    hkVector4f localAngImp;
    localAngImp.setMul(dot, q);
    localAngImp.addMul(qImag2, angImp);
    localAngImp.addMul(crossVQ, qReal);
    localAngImp.add(localAngImp);

    hkSimdFloat32 invMass = invInertia.getComponent<3>();
    hkVector4f newLinVel;
    newLinVel.setAddMul(m_linearVelocity, impulse, invMass);

    hkVector4f newAngVel;
    newAngVel.setAddMul(m_angularVelocity, localAngImp, invInertia);

    newLinVel.zeroComponent<3>();
    newAngVel.zeroComponent<3>();

    m_linearVelocity = newLinVel;
    m_angularVelocity = newAngVel;
}
}   // namespace ns_hknpMotion_applyPointImpulse_hknpWorldBodyCommands

// @f4 0x1414b7df0
namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_expandOne {
struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Object
{
    Element* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lockBase, Object* array, uint32_t allocatorTag);

Element* hkArrayBase_hknpBodyManager_ScheduledBodyChange_expandOne(Object* array, void* lockBase)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lockBase, array, 0xc);

    int64_t index = array->size;
    Element* element = array->data + index;
    ++array->size;
    return element;
}
}   // namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_expandOne

// @f4 0x1414b7e40
namespace ns_hkSignal2_hknpWorld_hknpBodyId_fire_hknpWorldBodyCommands {
class hknpWorld;

struct hknpBodyId {
    uint32_t m_serial;
};

class hkSlotBase
{
public:
    virtual void Destroy(int mode);
    virtual void Slot1();
    virtual void Fire(hknpWorld* world, hknpBodyId bodyId);

    uintptr_t m_next;
};

template <class A, class B>
class hkSignal2
{
public:
    void _fire(A p0, B p1);

    uintptr_t m_slots;
};

// src: PC_PDB_2019 0x1414b7e40
template <>
void hkSignal2<hknpWorld*, hknpBodyId>::_fire(hknpWorld* p0, hknpBodyId p1)
{
    m_slots &= ~(uintptr_t)2;
    m_slots |= 1;
    uintptr_t current = m_slots & ~(uintptr_t)3;
    uintptr_t* link = &m_slots;
    while (current)
    {
        hkSlotBase* slot = (hkSlotBase*)current;
        uintptr_t next = slot->m_next & ~(uintptr_t)3;
        if ((*(uint8_t*)&slot->m_next & 3) != 0)
        {
            slot->Destroy(1);
            *link = (*link & 3) | next;
        }
        else
        {
            slot->Fire(p0, p1);
            if ((*(uint8_t*)&slot->m_next & 3) != 0)
            {
                slot->Destroy(1);
                *link = (*link & 3) | next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        current = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hknpBodyId_fire_hknpWorldBodyCommands

// @f4 0x1414b7f20
namespace ns_hkSignal3_hknpWorld_hknpBodyId_hkRefPtr_hknpShape_fire_hknpWorldBodyCommands {
class hknpWorld;
class hknpShape;
template <class T> class hkRefPtr { public: T* m_pntr; };
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hkRefPtr<hknpShape const>& p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void _fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414b7f20
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hkRefPtr<hknpShape const>&>::_fire(hknpWorld* p0, hknpBodyId p1, hkRefPtr<hknpShape const>& p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace ns_hkSignal3_hknpWorld_hknpBodyId_hkRefPtr_hknpShape_fire_hknpWorldBodyCommands

// @f4 0x1414b9130
namespace ns_hknpWorld_isDeactivationEnabled {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpWorld
{
public:
    unsigned int isDeactivationEnabled() const;

    unsigned char m_pad_0000[0x498];                        // +0x000
    unsigned char m_deactivationEnabled;                    // +0x498
    unsigned char m_pad_0499[0x690 - 0x499];                // +0x499
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

// src: PC_PDB_2019 0x1414b9130
unsigned int hknpWorld::isDeactivationEnabled() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_deactivationEnabled != 0;
}
}   // namespace ns_hknpWorld_isDeactivationEnabled

// @f4 0x1414b9200
namespace ns_hknpShape_isMutable {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7();
};


bool hknpShape_isMutable(Object* apArg1)
{
    return (apArg1->vf7() != 0);
}
}   // namespace ns_hknpShape_isMutable

// @f4 0x1414b9250
namespace ns_hknpDeactivationManager_markIslandForActivation {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
};

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpIslandIdDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
struct hknpBodyIdPair;

struct hknpDeactivationState
{
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void markIslandForActivation(hknpIslandId islandId);
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};

// src: PC_PDB_2019 0x1414b9250
void hknpDeactivationManager::markIslandForActivation(hknpIslandId islandId)
{
    hknpIslandId current = m_deactivatedIslands[islandId.value()]->m_headConnectedIslandId;
    do {
        hknpDeactivatedIsland* island = m_deactivatedIslands[current.value()];
        if (!island->m_isMarkedForActivation) {
            hkArray<hknpIslandId>& markedIslands = m_islandsMarkedForActivation;
            const int capacity = markedIslands.getCapacity();
            island->m_isMarkedForActivation = true;
            if (markedIslands.getSize() == capacity)
                hkArrayUtil::_reserveMore(hkContainerHeapAllocator().get(&markedIslands), &markedIslands, sizeof(current));
            markedIslands.pushBackUnchecked(current);
        }
        current = island->m_nextConnectedIslandId;
    } while (current.isValid());
}
}   // namespace ns_hknpDeactivationManager_markIslandForActivation

// @f4 0x1414b9320
namespace ns_hkArray_pushBack_hkHandle_u_short_65535_hknpIslandIdDiscriminant {
// src: PC_PDB_2019 0x1414b9320
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct hknpIslandIdDiscriminant;

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkHandle_u_short_65535_hknpIslandIdDiscriminant

// @f4 0x1414b93a0
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_reserve {
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_1414b93a0
{
    uint32_t value;
};

struct HashTable_1414b93a0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1414b1e40*,void*,HashTable_1414b1e40*,int,int);

HashSlot_1414b93a0* hkArray_hknpBodyIdPair_hkContainerHeapAllocator_reserve(HashTable_1414b93a0* table, HashSlot_1414b93a0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414b1e40*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_1414b1e40*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_reserve

// @f4 0x1414b9620
namespace ns_hknpDeactivationManager_setBodyDeactivation {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
};

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpIslandIdDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
struct hknpBodyIdPair;

struct hknpDeactivationState
{
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void setBodyDeactivation(hknpBodyId bodyId, bool enableDeactivation);
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};

// src: PC_PDB_2019 0x1414b9620
void hknpDeactivationManager::setBodyDeactivation(hknpBodyId bodyId, bool enableDeactivation)
{
    const hknpBody& body = m_world->getBody(bodyId);
    if (body.m_flags.anyIsSet(2)) {
        if (enableDeactivation) {
            if (m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks == 0xff)
                m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks = 0;
        } else {
            m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks = 0xff;
            if (!body.m_flags.anyIsSet(8)) {
                hknpIslandId islandId = m_deactivatedIslands[static_cast<unsigned short>(body.m_indexIntoActiveListOrDeactivatedIslandId)]->m_headConnectedIslandId;
                do {
                    hknpDeactivatedIsland* island = m_deactivatedIslands[islandId.value()];
                    if (!island->m_isMarkedForActivation) {
                        island->m_isMarkedForActivation = true;
                        m_islandsMarkedForActivation.pushBack(islandId);
                    }
                    islandId = island->m_nextConnectedIslandId;
                } while (islandId.isValid());
            }
        }
    }
}
}   // namespace ns_hknpDeactivationManager_setBodyDeactivation

// @f4 0x1414b98c0
namespace ns_hknpBodyManager_setScheduledBodyFlags {
struct hknpBodyId
{
    uint32_t value;
};

struct hkFlags_ScheduledBodyFlagsEnum
{
    uint16_t value;
};

struct hknpBodyManager_ScheduledBodyChange
{
    uint32_t bodyId;
    uint16_t flags;
    uint8_t pad06[2];
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserveMore(void*, void*, int);
extern "C" void hknpBodyManager_ScheduledBodyChange_clear(hknpBodyManager_ScheduledBodyChange*);

struct hknpBodyManager
{
    uint8_t pad00[0x88];
    hknpBodyManager_ScheduledBodyChange* m_scheduledBodyChanges;
    uint32_t m_scheduledBodyChangesCount;
    uint32_t m_scheduledBodyChangesCapacityAndFlags;
    uint32_t m_peakBodyIndex;
    uint8_t pad98[8];
    hknpBodyId* m_bodyIdToCellIndexMap;

    void setScheduledBodyFlags(hknpBodyId bodyId, hkFlags_ScheduledBodyFlagsEnum flags);
};

// src: PC_PDB_2019 0x1414b98c0
void hknpBodyManager::setScheduledBodyFlags(hknpBodyId bodyId, hkFlags_ScheduledBodyFlagsEnum flags)
{
    hknpBodyId* map = *(hknpBodyId**)((uint8_t*)this + 0x98);
    int64_t bodyIndex = (int64_t)(int32_t)bodyId.value;
    hknpBodyId* entry = &map[bodyIndex];
    int32_t changeIndex = (int32_t)entry->value;

    if (changeIndex != 0x7fffffff)
    {
        int64_t scaled = (int64_t)changeIndex + (int64_t)changeIndex * 2;
        hknpBodyManager_ScheduledBodyChange* changes = *(hknpBodyManager_ScheduledBodyChange**)((uint8_t*)this + 0x88);
        ((hknpBodyManager_ScheduledBodyChange*)((uint8_t*)changes + scaled * 4))->flags |= flags.value;
        return;
    }

    entry->value = *(uint32_t*)((uint8_t*)this + 0x90);

    hknpBodyManager_ScheduledBodyChange* changes = (hknpBodyManager_ScheduledBodyChange*)((uint8_t*)this + 0x88);
    int32_t count = *(int32_t*)((uint8_t*)changes + 8);

    if (count == (*(uint32_t*)((uint8_t*)changes + 12) & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, changes, 12);

    int64_t count64 = (int64_t)(int32_t)*(int32_t*)((uint8_t*)changes + 8);
    int64_t scaled = count64 + count64 * 2;
    hknpBodyManager_ScheduledBodyChange* change = (hknpBodyManager_ScheduledBodyChange*)((uint8_t*)*(hknpBodyManager_ScheduledBodyChange**)changes + scaled * 4);
    *(int32_t*)((uint8_t*)changes + 8) = (int32_t)(count64 + 1);
    hknpBodyManager_ScheduledBodyChange_clear(change);
    change->bodyId = bodyId.value;
    change->flags |= flags.value;
}
}   // namespace ns_hknpBodyManager_setScheduledBodyFlags

// @f4 0x1414b9980
namespace ns_hknpBody_setShape {
// hkReferencedObject reference counting is on (a bool set when the memory system is multithreaded-safe)
extern bool hknpBody_s_isShapeReferenceCountingEnabled;

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void addReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: PC_PDB_2019 (hknpShape)
class hknpShape : public hkReferencedObject
{
public:
    virtual void Unk04();
    virtual int calcSize() const;   // slot 5

    unsigned short m_flags;         // 10
};

// src: PC_PDB_2019 (hknpBody, the fields used here)
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
        FORCE_NARROW_PHASE_PPU = 1
    };

    void setShape(const hknpShape* shape);

    float m_transform[16];                  // 00 hkTransformf
    unsigned int m_flags;                   // 40
    unsigned int m_collisionFilterInfo;     // 44
    const hknpShape* m_shape;               // 48
    unsigned short m_aabb[8];               // 50 hkAabb16
    unsigned int m_id;                      // 60
    unsigned int m_nextAttachedBodyId;      // 64
    unsigned int m_motionId;                // 68
    unsigned int m_broadPhaseId;            // 6c
    unsigned short m_materialId;            // 70
    unsigned char m_qualityId;              // 72
    unsigned char m_timAngle;               // 73
    unsigned short m_maxTimDistance;        // 74
    unsigned short m_maxContactDistance;    // 76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 78
    unsigned short m_radiusOfComCenteredBoundingSphere;        // 7c hkHalf
    unsigned char m_spuFlags;               // 7e
    unsigned char m_shapeSizeDiv16;         // 7f
};

// src: PC_PDB_2019 0x1414b9980 (Havok/Physics/Physics/Dynamics/World/hknpWorldBodyCommands.cpp)
// Replaces the body's shape, keeping the reference counts, and records the shape's size for the SPU.
void hknpBody::setShape(const hknpShape* shape)
{
    const hknpShape* oldShape = m_shape;
    m_shape = shape;
    if (shape)
    {
        shape->addReference();
        int shapeSize = shape->calcSize();
        m_shapeSizeDiv16 = (unsigned char)(shapeSize >> 4);
        // large shapes, and shapes with flag 0x400 (its name is not known), are not handled on the SPU
        if (shapeSize > 0x800 || (shape->m_flags & 0x400))
            m_spuFlags |= FORCE_NARROW_PHASE_PPU;
    }
    else
    {
        m_shapeSizeDiv16 = 0;
    }
    if (oldShape)
        oldShape->removeReference();
}
}   // namespace ns_hknpBody_setShape

// @f4 0x1414b9a60
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1414b9a60 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1414b9a60
template <>
void hkArray<Elem, Alloc_1414b9a60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1414b9a60::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_setSize
