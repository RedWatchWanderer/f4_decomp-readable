// Functions of Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f71f80
namespace ns_BSRagdollContactListenerModifier_isValid {
class hkbCharacter;
struct hkbBoneIndexArray {
  char referencedObject[16];
  void *m_variableBindingSet;
  char bindingState[24];
  hkArray<short> m_boneIndices;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
  char *m_data;
  int m_numData;

public:
  __forceinline hkLocalPointerMap(int count)
      : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED) {
    m_numData = this->m_map.getSizeInBytesFor(count);
    m_data = hkAllocateStack<char>(m_numData);
    this->m_map.init(m_data, m_numData);
  }
  __forceinline ~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
    hkDeallocateStack(m_data, m_numData);
  }
};
class BSRagdollContactListenerModifier {
  char modifierState[80];
  struct {
    int m_id;
    void *m_payload;
  } m_contactEvent;
  hkbBoneIndexArray *m_bones;
  hkBool m_throwEvent;

public:
  virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
};
// src: PC_PDB_2019 0x141f71f80
bool BSRagdollContactListenerModifier::isValid(
    const hkbCharacter *, hkStringPtr &arErrorString) const {
  bool valid = true;
  if (m_contactEvent.m_id == -1) {
    arErrorString = "No Event specified for contact.";
    valid = false;
  } else if (m_bones && !m_bones->m_variableBindingSet) {
    int count = m_bones->m_boneIndices.getSize();
    if (count > 0) {
      hkLocalArray<short> boneIndices(count);
      if (m_bones && !m_bones->m_variableBindingSet)
        for (int i = 0; i < m_bones->m_boneIndices.getSize(); ++i)
          boneIndices.pushBack(m_bones->m_boneIndices[i]);
      hkLocalPointerMap<hkUlong, int> boneIndexMap(count);
      for (int i = 0; i < boneIndices.getSize() && valid; ++i) {
        if (boneIndices[i] == -1) {
          arErrorString = "Unspecified bone index.";
          valid = false;
        }
        if (boneIndexMap.getWithDefault(boneIndices[i], -1) != -1) {
          arErrorString = "Duplicate bone index.";
          valid = false;
        } else if (valid)
          boneIndexMap.insert(boneIndices[i], 1);
      }
    }
  }
  return valid;
}
}   // namespace ns_BSRagdollContactListenerModifier_isValid
