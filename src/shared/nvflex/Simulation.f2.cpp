// Functions of shared/nvflex/Simulation in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "types/TESObjectCELL.h"
#include "types/NiCamera.h"

// @f4 0x14026c370  shared/nvflex/simulation.cpp:514
namespace ns_NVFlex_Simulation_step {
extern const float real_3c23d70a;
extern "C" void flexSetFence();
extern "C" void flexWaitFence();
struct FlexExtSmoothTimeStepper {
  float mData[128];
  int mCount;
  float mMaxDt;
  float Pull() const;
  void Push(float dt) {
    int slot = mCount % 128;
    mData[slot] = dt < mMaxDt ? dt : mMaxDt;
    ++mCount;
  }
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 operator+(const NiPoint3 &a) const {
    return NiPoint3(x + a.x, y + a.y, z + a.z);
  }
  NiPoint3 operator-(const NiPoint3 &a) const {
    return NiPoint3(x - a.x, y - a.y, z - a.z);
  }
  NiPoint3 operator*(float a) const { return NiPoint3(x * a, y * a, z * a); }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void clear() {
    if (this->data)
      size = 0;
  }
};
extern bool BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_SetSize(void *, unsigned);
extern bool BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize(void *, unsigned);
namespace NVFlex {
struct Quaternion {
  float x, y, z, w;
  Quaternion() {}
  Quaternion(float ax, float ay, float az, float aw)
      : x(ax), y(ay), z(az), w(aw) {}
  Quaternion operator+(const Quaternion &a) const {
    return Quaternion(x + a.x, y + a.y, z + a.z, w + a.w);
  }
  Quaternion operator-(const Quaternion &a) const {
    return Quaternion(x - a.x, y - a.y, z - a.z, w - a.w);
  }
  Quaternion operator*(float a) const {
    return Quaternion(x * a, y * a, z * a, w * a);
  }
};
typedef BSTArray<Quaternion, BSTArrayHeapAllocator> Rotations;
typedef BSTArray<NiPoint3, BSTArrayHeapAllocator> Translations;
class Simulation {
public:
  char parametersAndRigidConstraints[0x258];
  struct PinnedArrayAllocator {
    void *data;
    unsigned capacity;
  };
  BSTArray<Quaternion, PinnedArrayAllocator> rigidRotations;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
  Rotations rigidRotationsPrev;
  Translations rigidTranslationsPrev;
  Rotations rigidRotationsNext;
  Translations rigidTranslationsNext;
  float tickCount;
  char forcesAndParticles[0x378 - 0x2ec];
  FlexExtSmoothTimeStepper timeStepper;

private:
  void updateHostSideSolverData();
  void updateForceFields(float);

public:
  void updateCollisionGeometryCache(float);

private:
  void tick(float);

public:
  void step(float dt, bool smoothReset);
};
// src: PC_PDB_2019 0x14026c370
void Simulation::step(float dt, bool smoothReset) {
  if (smoothReset)
    timeStepper.mCount = 0;
  timeStepper.Push(dt);
  float simDt = timeStepper.Pull();
  bool bInterpolated = true;
  if (simDt >= 0.01f) {
    tickCount = 0.0f;
    bInterpolated = false;
  }
  updateHostSideSolverData();
  float minStep = real_3c23d70a;
  if (bInterpolated && tickCount != 0.0f && tickCount + simDt < minStep) {
    flexSetFence();
    flexWaitFence();
  } else {
    float stepTime = simDt < minStep ? minStep : simDt;
    updateForceFields(stepTime);
    updateCollisionGeometryCache(stepTime);
    unsigned numRigidBodies = rigidRotations.size;
    if (bInterpolated && numRigidBodies) {
      BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_SetSize(&rigidRotationsPrev, numRigidBodies);
      BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize(&rigidTranslationsPrev, numRigidBodies);
      memcpy(rigidRotationsPrev.data, rigidRotations.data,
             numRigidBodies * sizeof(Quaternion));
      memcpy(rigidTranslationsPrev.data, rigidTranslations.data,
             numRigidBodies * sizeof(NiPoint3));
    } else {
      rigidRotationsPrev.clear();
      rigidTranslationsPrev.clear();
    }
    tick(stepTime);
    if (bInterpolated && numRigidBodies) {
      BSTArray_NVFlex_Quaternion_BSTArrayHeapAllocator_SetSize(&rigidRotationsNext, numRigidBodies);
      BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize(&rigidTranslationsNext, numRigidBodies);
      memcpy(rigidRotationsNext.data, rigidRotations.data,
             numRigidBodies * sizeof(Quaternion));
      memcpy(rigidTranslationsNext.data, rigidTranslations.data,
             numRigidBodies * sizeof(NiPoint3));
    } else {
      rigidRotationsNext.clear();
      rigidTranslationsNext.clear();
    }
  }
  if (bInterpolated) {
    const float interval = real_3c23d70a;
    tickCount += simDt;
    if (tickCount > interval)
      tickCount = tickCount - interval;
    float percent = tickCount * 100.0f;
    for (unsigned i = 0; i < rigidTranslationsPrev.size; ++i) {
      rigidTranslations[i] =
          rigidTranslationsPrev[i] +
          (rigidTranslationsNext[i] - rigidTranslationsPrev[i]) * percent;
      rigidRotations[i] =
          rigidRotationsPrev[i] +
          (rigidRotationsNext[i] - rigidRotationsPrev[i]) * percent;
    }
  }
}
} // namespace NVFlex
}   // namespace ns_NVFlex_Simulation_step

// @f4 0x14026ca90  shared/nvflex/simulation.cpp:371
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVFlex_Simulation_updateInstances {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14026ca90 (function name, parameter name)
// Layouts and names from the PDB are tagged below; the other stand-ins say which parts are ours.

// src: PDB 1.10.155 (member, the default constructor and the destructor); a private stand-in until include/ has it
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject)
    {
        if (ptr.m_pObject)
            ptr.m_pObject->IncRefCount();
        m_pObject = ptr.m_pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& ptr)
    {
        if (ptr.m_pObject)
            ptr.m_pObject->IncRefCount();
        if (m_pObject)
            m_pObject->DecRefCount();
        m_pObject = ptr.m_pObject;
        return *this;
    }

    T* m_pObject;
};

struct NiUpdateData;

// src: PDB 1.10.155 (the local transform at 0x30 and the virtual slots); a private stand-in until include/ has it
class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();
    virtual void unknownVirtual010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds(const NiUpdateData& data);

    // Q14: the node's local translation and rotation are set through these two helpers (a reference to the translation,
    // then the rotation copied entry by entry), the shape the bytes follow.
    void SetLocalTranslate(const NiPoint3& translate)
    {
        NiPoint3& localTranslate = m_kLocal.m_Translate;
        localTranslate.x = translate.x;
        localTranslate.y = translate.y;
        localTranslate.z = translate.z;
    }
    void SetLocalRotate(const NiMatrix3& rotate)
    {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 4; ++j)
                m_kLocal.m_Rotate.m_pEntry[i].m_pt[j] = rotate.m_pEntry[i].m_pt[j];
    }

    uint8_t unknown010[0x20];
    NiTransform m_kLocal;
};

// src: PDB 1.10.155 (members m_fW, m_fX, m_fY, m_fZ, the four-float constructor and ToRotation); a private stand-in
// until include/ has it
class NiQuaternion
{
public:
    NiQuaternion(float fW, float fX, float fY, float fZ);
    void ToRotation(NiMatrix3& rotation) const;

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// Q14: the header body of ToRotation is defined in this unit (the game emits it as an out-of-line copy next to its users).
inline void NiQuaternion::ToRotation(NiMatrix3& rotation) const
{
    float fTx = 2.0f * m_fX;
    float fTy = 2.0f * m_fY;
    float fTz = 2.0f * m_fZ;
    float fTwx = fTx * m_fW;
    float fTwy = fTy * m_fW;
    float fTwz = fTz * m_fW;
    float fTxx = fTx * m_fX;
    float fTxy = fTy * m_fX;
    float fTxz = fTz * m_fX;
    float fTyy = fTy * m_fY;
    float fTyz = fTz * m_fY;
    float fTzz = fTz * m_fZ;

    float* pfEntry = rotation.m_pEntry[0].m_pt;
    pfEntry[0] = 1.0f - (fTyy + fTzz);
    pfEntry[1] = fTxy - fTwz;
    pfEntry[2] = fTxz + fTwy;
    pfEntry[3] = 0.0f;
    pfEntry[4] = fTxy + fTwz;
    pfEntry[5] = 1.0f - (fTxx + fTzz);
    pfEntry[6] = fTyz - fTwx;
    pfEntry[7] = 0.0f;
    pfEntry[8] = fTxz - fTwy;
    pfEntry[9] = fTyz + fTwx;
    pfEntry[10] = 1.0f - (fTxx + fTyy);
    pfEntry[11] = 0.0f;
}

// Q14: the tolerance test the matrix comparison folds into, defined in this unit as the game's copy sits next to it.
bool NiMatrix3_CloseEnough(const float* pfA, const float* pfB, float fEps)
{
    if (fabsf(pfA[0] - pfB[0]) >= fEps)
        return false;
    if (fabsf(pfA[1] - pfB[1]) >= fEps)
        return false;
    if (fabsf(pfA[2] - pfB[2]) >= fEps)
        return false;
    if (fabsf(pfA[3] - pfB[3]) >= fEps)
        return false;
    if (fabsf(pfA[4] - pfB[4]) >= fEps)
        return false;
    if (fabsf(pfA[5] - pfB[5]) >= fEps)
        return false;
    if (fabsf(pfA[6] - pfB[6]) >= fEps)
        return false;
    if (fabsf(pfA[7] - pfB[7]) >= fEps)
        return false;
    if (fabsf(pfA[8] - pfB[8]) >= fEps)
        return false;
    if (fabsf(pfA[9] - pfB[9]) >= fEps)
        return false;
    if (fabsf(pfA[10] - pfB[10]) >= fEps)
        return false;
    if (fabsf(pfA[11] - pfB[11]) >= fEps)
        return false;
    return true;
}

// The update data this function passes zeroed; the field names are ours.
struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;
};

// Only the point at 0x700 is used here; the holder's name is ours.
struct PlayerPositionHolder
{
    uint8_t unknown000[0x700];
    NiPoint3 unknown700;
};

extern PlayerPositionHolder* pPlayer;   // pPlayer

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: SetSize, Clear, ConstructDefaultItems,
// DestructItems and their parameters); a private stand-in until include/ has the element template
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    T& operator[](unsigned int index) { return static_cast<T*>(this->QBuffer())[index]; }
    const T& operator[](unsigned int index) const { return this->QBuffer()[index]; }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }
};

namespace NVFlex
{

// src: PDB 1.10.155 (members); a private stand-in until include/ has it
struct Quaternion
{
    Quaternion() {}
    Quaternion(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}

    float x;
    float y;
    float z;
    float w;
};

// The asset a debris template points at; the layout is ours.
struct FlexExtAsset
{
    float* mParticles;
    int mNumParticles;
};

// The debris template; only the asset at 0x8 is used here, the rest is ours.
struct DebrisTemplate
{
    uint8_t unknown000[0x8];
    FlexExtAsset* asset;
};

// The pinned allocator's block; its layout mirrors the heap allocator's, ours until listed.
struct PinnedArrayAllocator
{
    void* data;
    uint32_t capacity;
    uint32_t unknown00c;

    void* QBuffer() { return data; }
    uint32_t QAllocSize() const { return capacity; }
};

class DebrisRenderer : public NiRefObject
{
public:
    void BeginUpdateDebris(TESObjectCELL* cell);
    void RemoveDebris(NiAVObject* object);
    void EndUpdateDebris(TESObjectCELL* cell);
};

class Simulation
{
public:
    struct Instance
    {
        Quaternion rotation;
        NiPoint3 translation;
        int group;
        int particleOffset;
        int sleepCounter;
        float lifetime;
        NiPointer<NiAVObject> node;
        DebrisTemplate* debris;

        Instance& operator=(const Instance& other);
    };

    void updateInstances(float dt);

    uint8_t unknown000[0x258];
    BSTArray<Quaternion, PinnedArrayAllocator> rigidRotations;
    BSTArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
    BSTArray<Quaternion, BSTArrayHeapAllocator> rigidRotationsPrev;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsPrev;
    BSTArray<Quaternion, BSTArrayHeapAllocator> rigidRotationsNext;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsNext;
    uint8_t unknown2e8[0x320 - 0x2e8];
    BSTArray<Instance, BSTArrayHeapAllocator> instances;
    uint8_t unknown338[0x360 - 0x338];
    int numActive;
    float killRadius;
    int maxNeighbors;
    int maxParticles;
    NiPointer<DebrisRenderer> renderer;
};

}   // namespace NVFlex

// The point array is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator.
template <>
inline bool BSTArray<NiPoint3, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(NiPoint3));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(NiPoint3));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}

namespace NVFlex
{

// src: PC_PDB_2019 0x14026ca90
void Simulation::updateInstances(float dt)
{
    renderer.m_pObject->BeginUpdateDebris(0);

    float maxDistSq = killRadius * killRadius;   // Q14: the squared kill radius, kept for the bytes (the PDB lists no such local)
    int maxActiveParticles = static_cast<int>(static_cast<float>(maxParticles) * 0.9f);   // Q14: the active-particle ceiling for keeping instances, kept for the bytes (the PDB lists no such local)
    NiPoint3 playerPos = pPlayer->unknown700;   // Q14: the player position copied out before the loop, kept for the bytes (the PDB lists no such local)
    unsigned int compactIdx = 0;
    unsigned int keptNext = 0;

    for (unsigned int i = 0; i < instances.size; ++i)
    {
        if (numActive <= maxActiveParticles)
        {
            if ((instances[i].lifetime -= dt) > 0.0f)
            {
                float dx = instances[i].translation.x - playerPos.x;   // Q14: the offset components from the player, kept for the bytes (the PDB lists no such local)
                float dy = instances[i].translation.y - playerPos.y;
                float dz = instances[i].translation.z - playerPos.z;
                if (dx * dx + dy * dy + dz * dz <= maxDistSq)
                {
                    NiPoint3 newTranslation = rigidTranslations[i];   // Q14: the rigid translation for this instance, kept for the bytes (the PDB lists no such local)
                    NiQuaternion newRotation(rigidRotations[i].w, rigidRotations[i].x, rigidRotations[i].y, rigidRotations[i].z);
                    NiAVObject* node = instances[i].node.m_pObject;   // Q14: the instance's render node, kept for the bytes (the PDB lists no such local)
                    NiPoint3 oldPos = node->m_kLocal.m_Translate;   // Q14: the node's previous position, kept for the bytes (the PDB lists no such local)
                    NiMatrix3 newRotationMat;
                    newRotation.ToRotation(newRotationMat);
                    Instance& inst = instances[i];   // Q14: the current instance, kept for the bytes (the PDB lists no such local)

                    float ox = oldPos.x - newTranslation.x;   // Q14: the movement components from the previous position, kept for the bytes (the PDB lists no such local)
                    float oy = oldPos.y - newTranslation.y;
                    float oz = oldPos.z - newTranslation.z;
                    // Q14: the movement tolerance 0.005 is written as a literal and the matrix test as WithinTolerance on the rows.
                    if (sqrtf(ox * ox + oy * oy + oz * oz) <= 0.005f && NiMatrix3_CloseEnough(node->m_kLocal.m_Rotate.m_pEntry[0].m_pt, newRotationMat.m_pEntry[0].m_pt, 0.005f))
                        ++inst.sleepCounter;
                    else
                        inst.sleepCounter = 0;

                    if (inst.sleepCounter < 5)
                    {
                        inst.translation = newTranslation;
                        // Q14: the rotation is stored through a temporary quaternion, so its four loads come first.
                        inst.rotation = Quaternion(newRotation.m_fX, newRotation.m_fY, newRotation.m_fZ, newRotation.m_fW);
                        inst.node.m_pObject->SetLocalTranslate(newTranslation);
                        inst.node.m_pObject->SetLocalRotate(newRotationMat);
                        NiUpdateData updateData;
                        inst.node.m_pObject->UpdateTransformAndBounds(updateData);
                    }

                    // Q14: the history arrays are compacted only when the instance itself moved.
                    if (i != compactIdx)
                    {
                        instances[compactIdx] = instances[i];
                        if (i < rigidRotationsPrev.size)
                        {
                            rigidRotationsPrev[keptNext] = rigidRotationsPrev[i];
                            rigidTranslationsPrev[keptNext] = rigidTranslationsPrev[i];
                            rigidRotationsNext[keptNext] = rigidRotationsNext[i];
                            rigidTranslationsNext[keptNext] = rigidTranslationsNext[i];
                        }
                    }
                    if (i < rigidRotationsPrev.size)
                        ++keptNext;
                    ++compactIdx;
                    continue;
                }
            }
        }
        renderer.m_pObject->RemoveDebris(instances[i].node.m_pObject);
        numActive -= instances[i].debris->asset->mNumParticles;
    }

    rigidRotationsPrev.SetSize(keptNext);
    rigidTranslationsPrev.SetSize(keptNext);
    rigidRotationsNext.SetSize(keptNext);
    rigidTranslationsNext.SetSize(keptNext);
    instances.SetSize(compactIdx);
    renderer.m_pObject->EndUpdateDebris(0);
}

}   // namespace NVFlex
}   // namespace ns_NVFlex_Simulation_updateInstances
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14026fea0  gamebryo/corelibs/nimain/NiMatrix3.h:127
// Single-precision absolute value.  Going through fabsf would take the double
// path on this compiler, while the engine clears the sign bit in place.
// src: PDB 1.10.155 name NiMatrix3::CloseEnough.
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// Tells whether two 12-float records agree component by component within the
// given tolerance.
bool NiMatrix3_CloseEnough(const float* first, const float* arSrc, float afEpsilon)
{
    return Abs(first[0] - arSrc[0]) < afEpsilon
        && Abs(first[1] - arSrc[1]) < afEpsilon
        && Abs(first[2] - arSrc[2]) < afEpsilon
        && Abs(first[3] - arSrc[3]) < afEpsilon
        && Abs(first[4] - arSrc[4]) < afEpsilon
        && Abs(first[5] - arSrc[5]) < afEpsilon
        && Abs(first[6] - arSrc[6]) < afEpsilon
        && Abs(first[7] - arSrc[7]) < afEpsilon
        && Abs(first[8] - arSrc[8]) < afEpsilon
        && Abs(first[9] - arSrc[9]) < afEpsilon
        && Abs(first[10] - arSrc[10]) < afEpsilon
        && Abs(first[11] - arSrc[11]) < afEpsilon;
}

// @f4 0x14026ffa0  gamebryo/corelibs/nimain/NiPoint4.h:62
namespace ns_NiPoint4_CloseEnough {
// The four-component point.  src: PC_PDB_2019
class NiPoint4
{
public:
    float v[4];

    bool CloseEnough(NiPoint4 const& aptOther, float afDelta) const;
};

// src: PC_PDB_2019 0x14026ffa0
bool NiPoint4::CloseEnough(NiPoint4 const& aptOther, float afDelta) const
{
    return fabsf(v[0] - aptOther.v[0]) < afDelta
        && fabsf(v[1] - aptOther.v[1]) < afDelta
        && fabsf(v[2] - aptOther.v[2]) < afDelta
        && fabsf(v[3] - aptOther.v[3]) < afDelta;
}
}   // namespace ns_NiPoint4_CloseEnough
