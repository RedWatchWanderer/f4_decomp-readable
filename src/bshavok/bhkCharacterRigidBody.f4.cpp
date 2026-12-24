// Functions of bshavok/bhkCharacterRigidBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <type_traits>
#include "BSTArray.h"
#include <new>

// @f4 0x141e1d260
namespace ns_hknpBSCharacterRigidBody_dtor {
// Private types: not yet in the shared headers.
class hknpBSWorld;

void hknpBSWorld_markForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkWorldWriteLock {
public:
    enum LockType {
        LOCK_READ,
        LOCK_WRITE,
        LOCK_NONE
    };

    bhkWorldWriteLock(hknpBSWorld* world) : m_world(world), m_type(LOCK_WRITE)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            hknpBSWorld_markForWrite(m_world);
        } else {
            m_world = 0;
            m_type = LOCK_NONE;
        }
    }

    ~bhkWorldWriteLock()
    {
        if (m_world) {
            if (m_type == LOCK_READ) {
                hknpBSWorld_unmarkForRead(m_world);
            } else {
                hknpBSWorld_unmarkForWrite(m_world);
            }
        }
    }

    hknpBSWorld* m_world;
    LockType m_type;
};

class hknpBSWorld : public hkReferencedObject {
};

class hknpCharacterRigidBody : public hkReferencedObject {
public:
    struct ContactPointInfo {
        hkUint8 m_storage[0x40];
    };

    virtual ~hknpCharacterRigidBody();

    hkUint32 m_bodyId;
    hkUint8 m_pad14[0xc];
    hknpBSWorld* m_world;
    hkUint8 m_pad28[0x58];
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody {
public:
    virtual ~hknpBSCharacterRigidBody();
    void removeWorldSubscriptions();

    hkArray<ContactPointInfo> StairContactA;
    hkArray<ContactPointInfo> DynamicBodyContactA;
    void* m_userData;
    bool m_subscribedToWorld;
    void* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1d260
hknpBSCharacterRigidBody::~hknpBSCharacterRigidBody()
{
    if (m_world) {
        bhkWorldWriteLock lock(m_world);
        if (m_world) {
            if (m_subscribedToWorld) {
                removeWorldSubscriptions();
            }
            m_world->removeReference();
            m_world = 0;
        }
        m_bodyId = 0x7fffffff;
    }
}
}   // namespace ns_hknpBSCharacterRigidBody_dtor

// @f4 0x141e1d4a0
namespace ns_hknpBSCharacterRigidBody_findSupportingContacts {
// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray(int capacity)
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if (wasReallocated() != true)
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		T* m_localMemory;
		int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Physics/hkStepInfo.h
class hkStepInfo
{
	public:

		hkStepInfo() {}

		hkStepInfo(hkTime startTime, hkTime endTime)
		{
			set(startTime, endTime);
		}

		void set(hkTime startTime, hkTime endTime)
		{
			m_startTime = startTime;
			m_endTime = endTime;
			m_deltaTime = endTime - startTime;
			m_invDeltaTime = m_deltaTime == 0.0f ? 0.0f : 1.0f / m_deltaTime;
		}

	public:

		hkPadSpu<hkTime> m_startTime;
		hkPadSpu<hkTime> m_endTime;
		hkPadSpu<hkReal> m_deltaTime;
		hkPadSpu<hkReal> m_invDeltaTime;
};

struct hkContactPoint
{
	hkVector4f position;
	hkVector4f separatingNormal;
};

class hknpShape;
class hknpWorld;
class hknpCharacterRigidBodyListener;
class hknpEventHandlerInput;
class hknpEvent;

typedef hkUint32 hknpBodyId;

struct hknpCharacterSurfaceInfo
{
	enum SupportedState
	{
	};

	hkBool m_isSurfaceDynamic;
	hkEnum<SupportedState, unsigned char> m_supportedState;
	float m_surfaceDistanceExcess;
	hkVector4f m_surfaceNormal;
	hkVector4f m_surfaceVelocity;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
	public:

		enum ContactType
		{
		};

		struct ContactPointInfo
		{
			ContactPointInfo()
				: m_characterShapeKey(static_cast<hkUint32>(-1)), m_otherBodyShapeKey(static_cast<hkUint32>(-1))
			{
			}

			hkContactPoint m_contactPoint;
			hknpBodyId m_otherBodyId;
			float m_stickyFactor;
			hkUint32 m_characterShapeKey;
			hkUint32 m_otherBodyShapeKey;
			hkEnum<ContactType, unsigned char> m_contactType;
			hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
		};

		virtual ~hknpCharacterRigidBody();
		virtual void onCollisionDetected(const hknpEventHandlerInput&, const hknpEvent&);
		virtual void checkSupport(const hkStepInfo&, hknpCharacterSurfaceInfo&) const;
		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

	protected:

		hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;
		void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;

	public:

		hknpBodyId m_bodyId;
		const hknpShape* m_shape;
		hknpWorld* m_world;
		hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
		hkVector4f m_up;
		float m_maxSlopeCosine;
		float m_maxSpeedForSimplexSolver;
		float m_supportDistance;
		float m_hardSupportDistance;
		hkVector4f m_acceleration;
		float m_maxForce;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

class bhkCharRigidBodyManager
{
	public:

		struct ThreadLocalCharRBDeferredCmds;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
	public:

		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

		hkArray<ContactPointInfo, hkContainerHeapAllocator> StairContactA;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;
		void* m_userData;
		bool m_subscribedToWorld;
		bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1d4a0
hknpCharacterSurfaceInfo::SupportedState hknpBSCharacterRigidBody::findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int, hkContainerHeapAllocator>& contactIndicesOut) const
{
	hkLocalArray<hknpCharacterRigidBody::ContactPointInfo> localManifold(m_manifold.getSize() + StairContactA.getSize());
	localManifold.setSize(m_manifold.getSize() + StairContactA.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin(), m_manifold.begin(), m_manifold.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin() + m_manifold.getSize(), StairContactA.begin(), StairContactA.getSize());
	return hknpCharacterRigidBody::findSupportingContacts(stepInfo, contactIndicesOut, localManifold);
}
}   // namespace ns_hknpBSCharacterRigidBody_findSupportingContacts

// @f4 0x141e1db20
namespace ns_hknpBSCharacterRigidBody_getGround {
// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray(int capacity)
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if (wasReallocated() != true)
			{
				hkArray<T>::clear();
			}
			hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
		}

		__forceinline hkBool wasReallocated() const
		{
			return m_localMemory != this->m_data;
		}

		T* m_localMemory;
		int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Physics/hkStepInfo.h
class hkStepInfo
{
	public:

		hkStepInfo() {}

		hkStepInfo(hkTime startTime, hkTime endTime)
		{
			set(startTime, endTime);
		}

		void set(hkTime startTime, hkTime endTime)
		{
			m_startTime = startTime;
			m_endTime = endTime;
			m_deltaTime = endTime - startTime;
			m_invDeltaTime = m_deltaTime == 0.0f ? 0.0f : 1.0f / m_deltaTime;
		}

	public:

		hkPadSpu<hkTime> m_startTime;
		hkPadSpu<hkTime> m_endTime;
		hkPadSpu<hkReal> m_deltaTime;
		hkPadSpu<hkReal> m_invDeltaTime;
};

struct hkContactPoint
{
	hkVector4f position;
	hkVector4f separatingNormal;
};

class hknpShape;
class hknpWorld;
class hknpCharacterRigidBodyListener;
class hknpEventHandlerInput;
class hknpEvent;

typedef hkUint32 hknpBodyId;

struct hknpCharacterSurfaceInfo
{
	enum SupportedState
	{
	};

	hkBool m_isSurfaceDynamic;
	hkEnum<SupportedState, unsigned char> m_supportedState;
	float m_surfaceDistanceExcess;
	hkVector4f m_surfaceNormal;
	hkVector4f m_surfaceVelocity;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
	public:

		enum ContactType
		{
		};

		struct ContactPointInfo
		{
			ContactPointInfo()
				: m_characterShapeKey(static_cast<hkUint32>(-1)), m_otherBodyShapeKey(static_cast<hkUint32>(-1))
			{
			}

			hkContactPoint m_contactPoint;
			hknpBodyId m_otherBodyId;
			float m_stickyFactor;
			hkUint32 m_characterShapeKey;
			hkUint32 m_otherBodyShapeKey;
			hkEnum<ContactType, unsigned char> m_contactType;
			hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
		};

		virtual ~hknpCharacterRigidBody();
		virtual void onCollisionDetected(const hknpEventHandlerInput&, const hknpEvent&);
		virtual void checkSupport(const hkStepInfo&, hknpCharacterSurfaceInfo&) const;
		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

	protected:

		hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;
		void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;

	public:

		hknpBodyId m_bodyId;
		const hknpShape* m_shape;
		hknpWorld* m_world;
		hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
		hkVector4f m_up;
		float m_maxSlopeCosine;
		float m_maxSpeedForSimplexSolver;
		float m_supportDistance;
		float m_hardSupportDistance;
		hkVector4f m_acceleration;
		float m_maxForce;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

class bhkCharRigidBodyManager
{
	public:

		struct ThreadLocalCharRBDeferredCmds;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
	public:

		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

		hkArray<ContactPointInfo, hkContainerHeapAllocator> StairContactA;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;
		void* m_userData;
		bool m_subscribedToWorld;
		bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1db20
void hknpBSCharacterRigidBody::getGround(const hkArray<int, hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground) const
{
	hkLocalArray<hknpCharacterRigidBody::ContactPointInfo> localManifold(m_manifold.getSize() + StairContactA.getSize());
	localManifold.setSize(m_manifold.getSize() + StairContactA.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin(), m_manifold.begin(), m_manifold.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin() + m_manifold.getSize(), StairContactA.begin(), StairContactA.getSize());
	hknpCharacterRigidBody::getGround(contactIndices, ground, localManifold);
}
}   // namespace ns_hknpBSCharacterRigidBody_getGround

// @f4 0x141e1e7e0
namespace ns_bhkCharacterRigidBody_dtor {
// src: PC_PDB_2019 0x141e1e7e0
extern long NiRefObject_ms_uiObjects;extern unsigned bhkCharacterRigidBody_uiCountS;
class NiRefObject{public:virtual ~NiRefObject(){_InterlockedDecrement(&NiRefObject_ms_uiObjects);}long refs;unsigned fC;};class NiObject:public NiRefObject{public:virtual ~NiObject(){}};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void Release();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void hknpCharacterRigidBody_setListener(void*);void AddReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)Release();}}};
template<class T>class hkRefPtr{public:T*value;void Reset(){if(value)value->RemoveReference();value=0;}~hkRefPtr(){Reset();}};class bhkCharacterRigidBody:public NiObject{public:hkRefPtr<hkReferencedObject>spCharRigidObject;virtual ~bhkCharacterRigidBody();};
bhkCharacterRigidBody::~bhkCharacterRigidBody(){if(spCharRigidObject.value)spCharRigidObject.value->hknpCharacterRigidBody_setListener(0);spCharRigidObject.Reset();--bhkCharacterRigidBody_uiCountS;}
}   // namespace ns_bhkCharacterRigidBody_dtor

// @f4 0x141e1e8c0
namespace ns_bhkCharacterRigidBody_Init {
class bhkCharacterRigidBody;

// src: PC_PDB_2019
struct hknpCharacterRigidBodyCinfo
{
private:
    std::aligned_storage<0xa0, 16>::type m_data; // src: reasoned opaque construction data
};

// src: PC_PDB_2019
struct bhkCharacterRigidBodyCinfo : hknpCharacterRigidBodyCinfo
{
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpBSCharacterRigidBody : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x141e1f410
    explicit hknpBSCharacterRigidBody(const hknpCharacterRigidBodyCinfo& info) throw(); // Q14: No constructor cleanup.

private:
    std::aligned_storage<0x90, 16>::type m_characterState; // src: reasoned opaque character state

public:
    bhkCharacterRigidBody* m_owner; // src: reasoned from the back pointer set during initialization

private:
    std::aligned_storage<0x10, 16>::type m_extensionState; // src: reasoned opaque derived state
};

// src: PC_PDB_2019
// src: PC_PDB_2019
class bhkCharacterRigidBody : public NiObject
{
public:
    void Init(const bhkCharacterRigidBodyCinfo& arInfo);

private:
    hkRefPtr<hkReferencedObject> spCharRigidObject; // src: PC_PDB_2019
};

// src: PC_PDB_2019
enum MEM_CONTEXT
{
    MEM_CONTEXT_CHARACTER_RIGID_BODY = 0x38 // src: reasoned allocation context for the character rigid body
};

// src: PC_PDB_2019 AutoMemContext
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : m_previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = m_previousContext;
    }

private:
    uint32_t m_previousContext; // src: reasoned from restoring the previous allocation context
};

// src: PC_PDB_2019 0x141e1e8c0
void bhkCharacterRigidBody::Init(const bhkCharacterRigidBodyCinfo& arInfo)
{
    AutoMemContext context(MEM_CONTEXT_CHARACTER_RIGID_BODY);

    hknpBSCharacterRigidBody* body = new hknpBSCharacterRigidBody(arInfo);
    body->m_owner = this;
    spCharRigidObject.setAndDontIncrementRefCount(body);
}
}   // namespace ns_bhkCharacterRigidBody_Init

// @f4 0x141e1e9b0
namespace ns_bhkCharacterRigidBody_SetLinearVelocity {
class hknpBSWorld;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

class bhkWorldLock
{
public:
    explicit bhkWorldLock(hknpBSWorld* world) : m_world(world), m_mode(kWrite)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (m_world) {
                hknpBSWorld_markForWrite(m_world);
            }
        } else {
            m_world = nullptr;
            m_mode = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (m_world) {
            if (m_mode == kRead) {
                hknpBSWorld_unmarkForRead(m_world);
            } else {
                hknpBSWorld_unmarkForWrite(m_world);
            }
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* m_world;
    Mode m_mode;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    typedef BSTArrayHeapAllocator Storage;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        explicit AllocatorFunctor(Storage* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                        uint32_t itemSize);
        void Deallocate();

    private:
        Storage* allocator;
    };
};

template <class T, class Heap>
class BSTArray : public Heap, public BSTArrayBase
{
public:
    uint32_t Add(const T& value)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != uint32_t(-1)) {
            T* element = static_cast<T*>(this->data) + index;
            if (element) {
                ::new (element) T(value);
            }
        }
        return index;
    }
};

class hknpCharacterRigidBody;
class bhkCharRigidBodyManager
{
public:
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody* body;
        hkVector4f velocity;
        float deltaTime;
    };

    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Storage> setLinearVelocity;
    };
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setLinearVelocity(const hkVector4f& velocity, const hkSimdFloat32& deltaTime, hkBool useAcceleration);

protected:
    hkUint8 m_bodyState[0x20 - sizeof(hkReferencedObject)];
    hknpBSWorld* m_world;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
public:
    hknpBSWorld* getWorld() const { return m_world; }
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* GetDeferredCommands() const { return m_deferredCommands; }

private:
    hkUint8 m_characterState[0xb0 - sizeof(hknpCharacterRigidBody)];
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* m_deferredCommands;
};

class bhkCharacterRigidBody
{
public:
    void SetLinearVelocity(const hkVector4f& velocity, float deltaTime);

private:
    hkUint8 objectState[0x10];
    hkRefPtr<hknpBSCharacterRigidBody> spCharacter;
};

// src: PC_PDB_2019 0x141e1e9b0
void bhkCharacterRigidBody::SetLinearVelocity(const hkVector4f& velocity, float deltaTime)
{
    hknpBSCharacterRigidBody* character = spCharacter;
    if (character) {
        const bhkWorldLock lock(character->getWorld());
        bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* deferred = character->GetDeferredCommands();
        if (deferred) {
            const bhkCharRigidBodyManager::SetCharRBLinVelCmd command = { character, velocity, deltaTime };
            deferred->setLinearVelocity.Add(command);
        } else {
            character->setLinearVelocity(velocity, hkSimdFloat32(deltaTime), false);
        }
    }
}
}   // namespace ns_bhkCharacterRigidBody_SetLinearVelocity
