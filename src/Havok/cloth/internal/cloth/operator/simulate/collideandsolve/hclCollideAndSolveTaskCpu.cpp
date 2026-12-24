// Functions of Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x1420212e0
namespace ns_hclSimulateOperator_collideAndSolveTaskCpu {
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
class hclClothInstance;
class hclSimClothInstance;
class hclConstraintSet {
public:
  void **vtable;
  void solve(hclSimClothInstance *sim, const hclClothInstance *cloth, int index,
             float strength, bool adapt) const {
    typedef void (*Solve)(const hclConstraintSet *, hclSimClothInstance *,
                          const hclClothInstance *, int, float, bool);
    reinterpret_cast<Solve>(vtable[9])(this, sim, cloth, index, strength,
                                       adapt);
  }
};
struct hclSimClothData {
  struct OverridableSimulationInfo {
    char settings[28];
    bool m_pinchDetectionEnabled;
  };
  char particleAndConstraintData[200];
  const hclConstraintSet **m_antiPinchConstraintSets;
  int m_numAntiPinchSets;
};
struct hclRuntimeCollidable {
  char shapeAndTransforms[128];
  bool m_pinchDetectionEnabled;
  char pinchData[15];
};
class hclSimClothInstance {
public:
  char objectHeader[16];
  hclSimClothData *m_simClothData;
  char simulationState[416];
  int m_runtimeCollidablesSize, m_runtimeCollidablesCapacity;
  hclRuntimeCollidable *m_runtimeCollidables;
  __forceinline int countPinchCollidables() const {
    int pinchCount = 0;
    for (int i = 0; i < m_runtimeCollidablesSize; ++i)
      if (m_runtimeCollidables[i].m_pinchDetectionEnabled)
        ++pinchCount;
    return pinchCount;
  }
  __forceinline bool usePinch() const {
    return getSimulationInfo().m_pinchDetectionEnabled &&
           countPinchCollidables() > 1;
  }
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
};
extern "C" void hclCheckKeycode();
extern "C" void hclProcessFlyingColors(char *);
extern char HK_flyingcolors_cloth_hclCollideAndSolveTaskCpu;
extern void zeroCachedContacts(hclSimClothInstance *);
extern void iterateCollidables(hclSimClothInstance *, bool, bool, bool, float);
extern void solveEnabledCachedContactsCPU(hclSimClothInstance *, float);
class hclSimulateOperator {
public:
  void _collideAndSolveTaskCpu(const hclClothInstance *, hclSimClothInstance *,
                               float) const;
};

// src: PC_PDB_2019 0x1420212e0
void hclSimulateOperator::_collideAndSolveTaskCpu(
    const hclClothInstance *clothInstance,
    hclSimClothInstance *simClothInstance, float timestep) const {
  if (!HK_flyingcolors_cloth_hclCollideAndSolveTaskCpu) {
    hclCheckKeycode();
    hclProcessFlyingColors(&HK_flyingcolors_cloth_hclCollideAndSolveTaskCpu);
    if (!HK_flyingcolors_cloth_hclCollideAndSolveTaskCpu)
      return;
  }
  hkMonitorStream::getInstance().timer("TtCollide And Solve");
  if (simClothInstance->usePinch()) {
    hkMonitorStream::getInstance().timer("TtzeroCachedContacts");
    zeroCachedContacts(simClothInstance);
    hkMonitorStream::getInstance().timer(string_92);
    hkMonitorStream::getInstance().timer("TtiterateCollidables pinch-enabled");
    iterateCollidables(simClothInstance, true, false, true, timestep);
    hkMonitorStream::getInstance().timer(string_92);
    hkMonitorStream::getInstance().timer("Ttsolve contacts");
    solveEnabledCachedContactsCPU(simClothInstance, timestep);
    hkMonitorStream::getInstance().timer(string_92);
    iterateCollidables(simClothInstance, false, true, false, timestep);
    for (int i = 0; i < simClothInstance->m_simClothData->m_numAntiPinchSets;
         ++i)
      simClothInstance->m_simClothData->m_antiPinchConstraintSets[i]->solve(
          simClothInstance, clothInstance, i, 1.0f, false);
  } else {
    iterateCollidables(simClothInstance, true, true, false, timestep);
  }
  hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hclSimulateOperator_collideAndSolveTaskCpu

// @f4 0x142021600
namespace ns_zeroCachedContacts {
class hclSimClothData:public hkReferencedObject {
public:unsigned char simulationData[280];unsigned short m_minPinchedParticleIndex,m_maxPinchedParticleIndex;
};
struct hclContactPointSet {
    struct ContactPoint;
    ContactPoint* m_contactPoints;unsigned short* m_particleIndices;
    hkBool* m_contactEnabled;hkBool* m_particlePinched;char* m_contactPinchPriority;int m_numContactPoints;
};
class hclSimClothInstance:public hkReferencedObject {
public:const hclSimClothData* m_simClothData;unsigned char simulationState[368];hclContactPointSet m_contactPointSet;
};
// src: PC_PDB_2019 0x142021600
void _zeroCachedContacts(hclSimClothInstance* simClothInstance) {
    const hclSimClothData* data=simClothInstance->m_simClothData;
    hkVector4f* enabled=reinterpret_cast<hkVector4f*>(simClothInstance->m_contactPointSet.m_contactEnabled);
    unsigned short count=static_cast<unsigned short>(data->m_maxPinchedParticleIndex-data->m_minPinchedParticleIndex+1);
    unsigned int paddedCount=count+15;
    int quads=paddedCount>>4;
    hkVector4f zero=hkVector4f::getZero();
    for(int i=quads-1;i>=0;--i)*enabled++=zero;
    zero=hkVector4f::getZero();
    hkVector4f* pinched=reinterpret_cast<hkVector4f*>(simClothInstance->m_contactPointSet.m_particlePinched);
    for(int i=quads-1;i>=0;--i)*pinched++=zero;
    hkString::memSet4(simClothInstance->m_contactPointSet.m_contactPinchPriority,-1,(paddedCount&~15u)/4);
}
}   // namespace ns_zeroCachedContacts

// @f4 0x1420322a0
namespace ns_iterateParticles_hclCapsuleShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420322a0
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclCapsuleShape_hclPinchedContactHandlerCPU

// @f4 0x142032500
namespace ns_iterateParticles_hclCapsuleShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCapsuleShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032500
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCapsuleShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclCapsuleShape_hclRegularContactHandler

// @f4 0x142032760
namespace ns_iterateParticles_hclConvexGeometryShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_6(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032760
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_6(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexGeometryShape_hclPinchedContactHandlerCPU

// @f4 0x1420329c0
namespace ns_iterateParticles_hclConvexGeometryShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_7(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420329c0
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_7(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexGeometryShape_hclRegularContactHandler

// @f4 0x142032c20
namespace ns_iterateParticles_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_4(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032c20
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_4(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU

// @f4 0x142032e80
namespace ns_iterateParticles_hclConvexHeightFieldShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexHeightFieldShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_5(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142032e80
template <>
void iterateParticles<hclConvexHeightFieldShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_5(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexHeightFieldShape_hclRegularContactHandler

// @f4 0x1420330e0
namespace ns_iterateParticles_hclConvexPlanesShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexPlanesShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_12(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420330e0
template <>
void iterateParticles<hclConvexPlanesShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_12(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexPlanesShape_hclPinchedContactHandlerCPU

// @f4 0x142033340
namespace ns_iterateParticles_hclConvexPlanesShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexPlanesShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_13(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033340
template <>
void iterateParticles<hclConvexPlanesShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_13(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclConvexPlanesShape_hclRegularContactHandler

// @f4 0x1420335a0
namespace ns_iterateParticles_hclPlaneShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPlaneShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_8(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420335a0
template <>
void iterateParticles<hclPlaneShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_8(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclPlaneShape_hclPinchedContactHandlerCPU

// @f4 0x142033800
namespace ns_iterateParticles_hclPlaneShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPlaneShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclPlaneShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033800
template <>
void iterateParticles<hclPlaneShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclPlaneShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclPlaneShape_hclRegularContactHandler

// @f4 0x142033a60
namespace ns_iterateParticles_hclPointContactPlanesShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPointContactPlanesShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_10(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033a60
template <>
void iterateParticles<hclPointContactPlanesShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_10(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclPointContactPlanesShape_hclPinchedContactHandlerCPU

// @f4 0x142033cc0
namespace ns_iterateParticles_hclPointContactPlanesShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPointContactPlanesShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_11(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033cc0
template <>
void iterateParticles<hclPointContactPlanesShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_11(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclPointContactPlanesShape_hclRegularContactHandler

// @f4 0x142033f20
namespace ns_iterateParticles_hclSphereShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclSphereShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_9(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033f20
template <>
void iterateParticles<hclSphereShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_9(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclSphereShape_hclPinchedContactHandlerCPU

// @f4 0x142034180
namespace ns_iterateParticles_hclSphereShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclSphereShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclSphereShape_hclRegularContactHandler(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142034180
template <>
void iterateParticles<hclSphereShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclSphereShape_hclRegularContactHandler(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclSphereShape_hclRegularContactHandler

// @f4 0x1420343e0
namespace ns_iterateParticles_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclTaperedCapsuleShape;
class hclPinchedContactHandlerCPU;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_2(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420343e0
template <>
void iterateParticles<hclTaperedCapsuleShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_2(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU

// @f4 0x142034640
namespace ns_iterateParticles_hclTaperedCapsuleShape_hclRegularContactHandler {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclTaperedCapsuleShape;
class hclRegularContactHandler;
extern void collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_3(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142034640
template <>
void iterateParticles<hclTaperedCapsuleShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    collideAndSolveSingleCollidable_hclCollideAndSolveTaskCpu_3(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace ns_iterateParticles_hclTaperedCapsuleShape_hclRegularContactHandler

// @f4 0x142034a80
namespace ns_hclPinchedContactHandlerCPU_handle1Contact {
class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	float m_pinchDetectionRadius;
	const hclShape* m_shape;
};

class hclContactPointSet
{
public:
	class ContactPoint
	{
	public:
		hkVector4f m_contactPoint;
		hkVector4f m_contactNormal;
		hkVector4f m_contactVelocity;
	};
};

class hclPinchedContactHandlerCPU
{
public:
	void handle1Contact(unsigned short particleIndex, float signedDistance, hclCollidable const* pCollidable,
	                    hkVector4f const& contactPoint, hkVector4f const& contactNormal,
	                    hkSimdFloat32 const& particleRadius, hkSimdFloat32 const& particleFriction,
	                    hkVector4f* __restrict currentPositionPtr, hkVector4f* __restrict previousPositionPtr,
	                    hkSimdFloat32 const& timestep);

	inline void pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance,
	                                hkVector4f const& contactPoint, hkVector4f const& contactNormal,
	                                hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius,
	                                hkInt8 pinchDetectionPriority)
	{
		const unsigned short index = particleIndex - m_minPinchedParticleIndex;
		hkInt8* pinchPriority = m_contactPinchPriorityInOut;
		hkBool& contactEnabled = m_contactEnabledInOut[index];
		m_particlePinchedInOut[index] = (pinchPriority[index] >= 0);

		if (pinchDetectionPriority > pinchPriority[index])
		{
			pinchPriority[index] = pinchDetectionPriority;
			hkSimdFloat32 dist;
			dist.setAdd(signedDistance, pinchDetectionRadius);
			hkVector4fComparison inside = dist.signBitSet();
			hclContactPointSet::ContactPoint& cp = m_contactPointsOut[index];
			cp.m_contactPoint.setSelect(inside, contactPoint, cp.m_contactPoint);
			cp.m_contactNormal.setSelect(inside, contactNormal, cp.m_contactNormal);
			cp.m_contactVelocity.setSelect(inside, contactVelocity, cp.m_contactVelocity);
			contactEnabled = inside.anyIsSet() != 0;
		}
		else if (pinchDetectionPriority == pinchPriority[index])
		{
			contactEnabled = false;
		}
	}

	hkBool* m_contactEnabledInOut;
	hkBool* m_particlePinchedInOut;
	hkInt8* m_contactPinchPriorityInOut;
	hclContactPointSet::ContactPoint* m_contactPointsOut;
	unsigned short m_minPinchedParticleIndex;
};

// src: PC_PDB_2019 0x142034a80
void hclPinchedContactHandlerCPU::handle1Contact(unsigned short particleIndex, float signedDistance,
                                                 hclCollidable const* pCollidable, hkVector4f const& contactPoint,
                                                 hkVector4f const& contactNormal, hkSimdFloat32 const& particleRadius,
                                                 hkSimdFloat32 const& particleFriction,
                                                 hkVector4f* __restrict currentPositionPtr,
                                                 hkVector4f* __restrict previousPositionPtr,
                                                 hkSimdFloat32 const& timestep)
{
	hkVector4f relPos;
	relPos.setSub(contactPoint, pCollidable->m_transform.getTranslation());
	hkVector4f contactVelocity;
	contactVelocity.setCross(pCollidable->m_angularVelocity, relPos);
	contactVelocity.add(pCollidable->m_linearVelocity);

	hkSimdFloat32 sd(signedDistance);
	hkSimdFloat32 pinchRadius(pCollidable->m_pinchDetectionRadius);

	pinchedContactLogic(particleIndex, sd, contactPoint, contactNormal, contactVelocity, pinchRadius,
	                    pCollidable->m_pinchDetectionPriority);
}
}   // namespace ns_hclPinchedContactHandlerCPU_handle1Contact

// @f4 0x142034c90
namespace ns_hclPinchedContactHandlerCPU_pinchedContactLogic {
class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkBool
{
public:
    bool m_value;
};

class hclContactPointSet
{
public:
    class ContactPoint
    {
    public:
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_velocity;
    };
};

class hclPinchedContactHandlerCPU
{
public:
    hkBool* m_contactEnabledInOut;
    hkBool* m_particlePinchedInOut;
    char* m_contactPinchPriorityInOut;
    hclContactPointSet::ContactPoint* m_contactPointsOut;
    unsigned short m_minPinchedParticleIndex;

    void pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance, hkVector4f const& contactPoint, hkVector4f const& contactNormal, hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius, signed char currentCollidablePriority);
};

// src: PC_PDB_2019 0x142034c90
void hclPinchedContactHandlerCPU::pinchedContactLogic(unsigned short particleIndex, hkSimdFloat32 const& signedDistance, hkVector4f const& contactPoint, hkVector4f const& contactNormal, hkVector4f const& contactVelocity, hkSimdFloat32 const& pinchDetectionRadius, signed char currentCollidablePriority)
{
    unsigned short index = static_cast<unsigned short>(particleIndex - m_minPinchedParticleIndex);
    hkBool* enabled = &m_contactEnabledInOut[index];
    char* priority = &m_contactPinchPriorityInOut[index];
    m_particlePinchedInOut[index].m_value = (*priority >= 0);
    if (currentCollidablePriority > *priority)
    {
        *priority = currentCollidablePriority;
        __m128 sum = _mm_add_ps(signedDistance.m_real, pinchDetectionRadius.m_real);
        __m128 mask = _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(sum), 31));
        hclContactPointSet::ContactPoint* out = &m_contactPointsOut[index];
        out->m_position.m_quad = _mm_or_ps(_mm_and_ps(contactPoint.m_quad, mask), _mm_andnot_ps(mask, out->m_position.m_quad));
        out->m_normal.m_quad = _mm_or_ps(_mm_and_ps(contactNormal.m_quad, mask), _mm_andnot_ps(mask, out->m_normal.m_quad));
        out->m_velocity.m_quad = _mm_or_ps(_mm_and_ps(contactVelocity.m_quad, mask), _mm_andnot_ps(mask, out->m_velocity.m_quad));
        enabled->m_value = (_mm_movemask_ps(mask) != 0);
    }
    else if (currentCollidablePriority == *priority)
    {
        enabled->m_value = false;
    }
}
}   // namespace ns_hclPinchedContactHandlerCPU_pinchedContactLogic
