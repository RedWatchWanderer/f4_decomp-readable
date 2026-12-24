// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"

// @f4 0x141dad380
#pragma push_macro("g_vectorfConstants")
namespace ns_BSClothUtils_BSTransformSet_Teleport {
#define g_vectorfConstants g_vectorfConstants_2

class hkBitField {
public:
  hkArray<hkUint32> m_words;
  int m_numBits;
  bool get(int i) const { return (m_words[hkLong(i) >> 5] >> (i & 31)) & 1; }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  struct iterator {
    T *p;
    iterator(T *v) : p(v) {}
    T &operator*() const { return *p; }
    iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const iterator &other) const { return p != other.p; }
  };
  iterator begin() { return empty() ? 0 : static_cast<T *>(data); }
  iterator end() { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class hclTransformSet : public hkReferencedObject {
public:
  hkArray<hkMatrix4f> m_transforms, m_inverseTransposes;
};
class hclSimClothData {
public:
  struct OverridableSimulationInfo {
    char settings[0x1e];
    hkBool m_transferMotionEnabled;
  };
  char data[0x150];
  struct TransferMotionData {
    unsigned m_transformSetIndex, m_transformIndex;
  } m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
  const hclSimClothData *m_simClothData;
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
};
class hclClothInstance {
public:
  char data[0x20];
  hkArray<hclSimClothInstance *> m_simClothInstances;
};
namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
  struct DeformationBone {
    hkQsTransformf PreviousStepTransform;
    unsigned uiBoneIndex;
  };
  char boneMaps[0xe8 - 0x30];
  BSTArray<DeformationBone> DeformationBoneA;
  hkArray<hkQsTransformf> ReferencePoseFromRoot, FrameTransforms,
      LastClothUpdateResultTransforms, ScaleFixupTransformsCache;
  hkQsTransformf PreviousRootTransform;
  hkVector4f SimulationOffset;
  hclClothInstance *pCloth;
  void Teleport(const hkQsTransformf &, const hkBitField *);
};
// src: PC_PDB_2019 0x141dad380
void BSTransformSet::Teleport(const hkQsTransformf &arWorldDelta,
                              const hkBitField *apTransformsToUpdate) {
  for (int i = 0; i < LastClothUpdateResultTransforms.getSize(); ++i) {
    if (!apTransformsToUpdate || apTransformsToUpdate->get(i)) {
      LastClothUpdateResultTransforms[i].setMul(
          arWorldDelta, LastClothUpdateResultTransforms[i]);
    }
  }
  for (DeformationBone &bone : DeformationBoneA)
    bone.PreviousStepTransform.setMul(arWorldDelta, bone.PreviousStepTransform);
  if (pCloth) {
    hkMatrix4f worldDelta;
    worldDelta.set(arWorldDelta);
    for (int i = 0; i < pCloth->m_simClothInstances.getSize(); ++i) {
      hclSimClothInstance *sim = pCloth->m_simClothInstances[i];
      if (sim && sim->m_simClothData &&
          sim->getSimulationInfo().m_transferMotionEnabled) {
        int idx = sim->m_simClothData->m_transferMotionData.m_transformIndex;
        hkMatrix4f before = m_transforms[idx];
        m_transforms[idx].setMul(worldDelta, before);
      }
    }
  }
}
} // namespace BSClothUtils
}   // namespace ns_BSClothUtils_BSTransformSet_Teleport
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141dad830
namespace ns_BSClothUtils_BSTransformSet_BeginFrame {
// Sets a four-value range and its mode, and resets the progress counter.
// src: reasoned name unknown; kept as the placeholder.

struct Object {
    uint8_t unk00[0x18c];
    int32_t mode;
    int32_t progress;
    uint8_t unk194[0x10];
    float valueC;
    float valueD;
    float valueA;
    float valueB;

    void BSClothUtils_BSTransformSet_BeginFrame(float a, float b, float c, float d, int32_t newMode);
};

void Object::BSClothUtils_BSTransformSet_BeginFrame(float a, float b, float c, float d, int32_t newMode)
{
    valueC = c;
    progress = 0;
    mode = newMode;
    valueA = a;
    valueB = b;
    valueD = d;
}
}   // namespace ns_BSClothUtils_BSTransformSet_BeginFrame

// @f4 0x141dada00
namespace ns_BSClothUtils_BSTransformSet_TransformUnparentedBones {
struct TransformSource;
struct Visitor;

// 4x4 transform built from a rotation and translation; the last element starts at one.
struct Transform4
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
    float m30;
    float m31;
    float m32;
    float m33;
};

Transform4* HK2NINS_NiTransform_hkQsTransformf(Transform4* out, const TransformSource* source);
int BSVisit_TraverseScenegraphNodes_lambda_2fc68331(Visitor* target, Transform4** transform);

struct TransformOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    Visitor* unk38;

    void BSClothUtils_BSTransformSet_TransformUnparentedBones(const TransformSource* source);
};

// Builds a transform from the source and passes it to the attached object, if there is one.
void TransformOwner::BSClothUtils_BSTransformSet_TransformUnparentedBones(const TransformSource* source)
{
    if (unk38) {
        Transform4 transform;
        transform.m33 = 1.0f;
        HK2NINS_NiTransform_hkQsTransformf(&transform, source);
        Transform4* transformPtr = &transform;
        BSVisit_TraverseScenegraphNodes_lambda_2fc68331(unk38, &transformPtr);
    }
}
}   // namespace ns_BSClothUtils_BSTransformSet_TransformUnparentedBones

// @f4 0x141dada50
namespace ns_BSClothUtils_BSTransformSet_ResetPrediction {
// Sets the two flag bytes at +0x1B4 and +0x1B5 of the object.
void BSClothUtils_BSTransformSet_ResetPrediction(char* object)
{
    object[0x1B4] = 1;
    object[0x1B5] = 1;
}
}   // namespace ns_BSClothUtils_BSTransformSet_ResetPrediction
