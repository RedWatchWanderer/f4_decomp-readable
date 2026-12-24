// Functions of Havok/behavior/behavior/driver/handik/hkbHandIkDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>

// @f4 0x14187c630
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbHandIkDriver_computeTargetFromHandle {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

class hkLocalFrame;
class hkbCharacter;
class hkbGeneratorOutput;
class hkbPhysicsInterface;
class hkbHandIkDriverInfo;

extern const hkReal real_3a83126f;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle, hkReal timeStep) const throw();
  void getWorldFromHandleTransform(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle, const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> *characterOutputs) const throw();
  static bool areHandlesSame(const hkbHandle &a, const hkbHandle &b) throw();
  __forceinline bool isValid() const throw() { return (m_rigidBody != 0) || (m_character != 0); }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

struct hkbHandIkControlData {
  hkVector4f m_targetPosition;
  hkQuaternionf m_targetRotation;
  hkVector4f m_targetNormal;
  hkbHandle *m_targetHandle;
  hkReal m_transformOnFraction;
  hkReal m_normalOnFraction;
  hkReal m_fadeInDuration;
  hkReal m_fadeOutDuration;
  hkReal m_extrapolationTimeStep;
  hkReal m_handleChangeSpeed;
  signed char m_handleChangeMode;
  hkBool m_fixUp;
};

class hkbContext {
public:
  hkbPhysicsInterface *getPhysicsInterface() const throw();
};

class hkbHandIkDriver {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    hkTransformf m_handleTransformWS;
    hkVector4f m_targetPositionMS;
    hkQuaternionf m_targetRotationMS;
    hkVector4f m_targetHandNormalMS;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_previousTrackOnFraction;
    hkBool m_smoothlyChangingHandles;
  };

private:
  void computeTargetFromHandle(const hkbContext &context, const hkbGeneratorOutput &inOut,
                               const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &characterOutputs,
                               const hkbHandIkDriverInfo &info, const hkbHandIkControlData &controlData,
                               InternalHandData &handData, hkReal timestep);
};

// src: PC_PDB_2019 0x14187c630
void hkbHandIkDriver::computeTargetFromHandle(const hkbContext &context, const hkbGeneratorOutput &inOut,
                                              const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &characterOutputs,
                                              const hkbHandIkDriverInfo &info, const hkbHandIkControlData &controlData,
                                              InternalHandData &handData, hkReal timestep) {
  const hkbHandle &handle = *controlData.m_targetHandle;
  hkTransformf worldFromHandle;
  if (handle.m_rigidBody && controlData.m_extrapolationTimeStep > 0.0f) {
    handle.getExtrapolatedWorldFromHandle(context.getPhysicsInterface(), worldFromHandle, controlData.m_extrapolationTimeStep);
  } else {
    handle.getWorldFromHandleTransform(context.getPhysicsInterface(), worldFromHandle, &characterOutputs);
  }

  hkQuaternionf rotation;
  rotation.setIdentity();
  hkVector4f position;
  if (controlData.m_handleChangeMode == 0) {
    handData.m_smoothlyChangingHandles = false;
    handData.m_targetHandle = *controlData.m_targetHandle;
    position = worldFromHandle.getTranslation();
    rotation.set(worldFromHandle.getRotation());
  } else {
    if (!handData.m_targetHandle.isValid())
      handData.m_targetHandle = *controlData.m_targetHandle;
    if (hkbHandle::areHandlesSame(handData.m_targetHandle, *controlData.m_targetHandle) && !handData.m_smoothlyChangingHandles) {
      position = worldFromHandle.getTranslation();
      rotation.set(worldFromHandle.getRotation());
    } else {
      hkVector4f delta;
      position = worldFromHandle.getTranslation();
      delta.setSub(position, handData.m_handleTransformWS.getTranslation());
      const hkReal distance = delta.length<3>().getReal();
      const hkReal step = hkMath::min2(timestep * controlData.m_handleChangeSpeed, distance);
      if (hkMath::equal(distance, step, real_3a83126f)) {
        rotation.set(worldFromHandle.getRotation());
        handData.m_smoothlyChangingHandles = false;
      } else {
        hkVector4f direction = delta;
        direction.normalize<3>();
        direction.mul(hkSimdFloat32(step));
        position.setAdd(handData.m_handleTransformWS.getTranslation(), direction);
        hkQuaternionf target;
        target.set(worldFromHandle.getRotation());
        hkQuaternionf current;
        current.set(handData.m_handleTransformWS.getRotation());
        rotation.setSlerp(current, target, hkSimdFloat32(step / distance));
        handData.m_smoothlyChangingHandles = true;
      }
      handData.m_targetHandle = *controlData.m_targetHandle;
    }
  }
  handData.m_handleTransformWS.getTranslation() = position;
  handData.m_handleTransformWS.getRotation().set(rotation);
}
}   // namespace ns_hkbHandIkDriver_computeTargetFromHandle
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187cb40
namespace ns_hkArrayUtil_destruct_hkbHandIkDriver_InternalHandData {
// src: PC_PDB_2019 0x0x
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}
namespace hkbHandIkDriver
{
	class InternalHandData
	{
	public:
		~InternalHandData();

		char m_pad[0xf0];
	};
}

struct Elem
{
	hkbHandIkDriver::InternalHandData m_data;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbHandIkDriver_InternalHandData

// @f4 0x14187cc30
namespace ns_hkArray_hkbHandIkDriver_InternalHandData_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray();
    static void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear() {
        destruct(m_data, m_size);
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbHandIkDriver {
public:
    struct InternalHandData {
        ~InternalHandData();
        uint64_t m_data[30];
    };
};

// src: PC_PDB_2019 0x14187cc30
template <>
hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_hkbHandIkDriver_InternalHandData_hkContainerHeapAllocator_dtor

// @f4 0x14187ccd0
namespace ns_hkbHandIkDriver_InternalHandData_dtor {
struct Object
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    uint8_t pad20[0x10];
    void* m30;
    uint8_t pad38[0x10];
    void* m48;
};

extern unsigned char hkBaseObject_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkReleaseSlot(void** slot)
{
    void* p = *slot;
    if (p != 0)
    {
        HkReferencedObject* o = (HkReferencedObject*)p;
        if (((o->m8 >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&o->m8;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                o->vf3();
            }
        }
    }
    *slot = 0;
}

void hkbHandIkDriver_InternalHandData_dtor(Object* apArg1)
{
    HkReleaseSlot(&apArg1->m48);
    ((void**)apArg1)[6] = hkBaseObject_vftable;
    HkReleaseSlot(&apArg1->m18);
    ((void**)apArg1)[0] = hkBaseObject_vftable;
}
}   // namespace ns_hkbHandIkDriver_InternalHandData_dtor

// @f4 0x14187ce20
namespace ns_hkbHandle_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};


extern unsigned char hkBaseObject_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbHandle_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbHandle_dtor

// @f4 0x14187ce80
namespace ns_hkbHandIkDriver_InternalHandData_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint8_t unk00[0x58];
    void* context;
};

struct Dispatcher
{
    virtual void unk00();
    virtual void unk08();
    virtual void dispatch(void* object, uint32_t size);
};

void hkbHandIkDriver_InternalHandData_operator_delete(void* object)
{
    if (object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* threadContext = (ThreadContext*)tls;
        Dispatcher* dispatcher = (Dispatcher*)threadContext->context;
        dispatcher->dispatch(object, 0xf0);
    }
}
}   // namespace ns_hkbHandIkDriver_InternalHandData_operator_delete

// @f4 0x14187cec0
namespace ns_hkbHandIkDriver_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbHandIkDriver_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbHandIkDriver_operator_delete

// @f4 0x14187cf10
namespace ns_hkbHandle_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbHandle_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbHandle_operator_delete

// @f4 0x14187cf60
namespace ns_hkRefPtr_hkReferencedObject_operator_assign_hkbHandIkDriver {
// src: PC_PDB_2019 0x14165cd30 (twin 0x14187cf60)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkReferencedObject_operator_assign_hkbHandIkDriver(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkReferencedObject_operator_assign_hkbHandIkDriver(b);
}
}   // namespace ns_hkRefPtr_hkReferencedObject_operator_assign_hkbHandIkDriver
