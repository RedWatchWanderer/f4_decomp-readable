// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TESObjectREFR
#include "f4_common.h"
#include "NiMatrix3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "ENUM_FORM_ID.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_TESObjectREFR[16 * 4]; }

// @f4 0x1403f05d0  shared/tesforms/world/TESObjectREFR.cpp:3354
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_TESObjectREFR_SaveHavokData {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TESObjectREFR


class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};


class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

class NiQuaternion {
public:
  void FromRotation(const NiMatrix3 &rot);
  float m_fW, m_fX, m_fY, m_fZ;
};

class NiAVObject {
public:
  char pad00[0x30];
  NiTransform m_kLocal;
};

class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags;

  bool isDynamic() const { return (m_flags >> 3) & 1; }
};

class bhkNPCollisionObject {
public:
  const hknpBody *GetBody() const;
  bool GetLinearVelocity(hkVector4f &arLinVel) const;
  bool GetAngularVelocity(hkVector4f &arAngVel) const;

  void *vtbl;
  void *pad08;
  NiAVObject *m_pkSceneObject;
  unsigned short m_uFlags;
  bool IsKeyframed() const { return (m_uFlags >> 7) & 1; }
  bool IsSyncOnUpdate() const { return (m_uFlags >> 10) & 1; }
};

class bhkCharacterController {
public:
  char pad000[0x334];
  float fPitchAngle;
  float fRollAngle;
};

class Actor {
public:
  bhkCharacterController *GetCharController() const;
};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveVariableSizedValue(unsigned aiVariableValue);
  void SaveDataEndian(const void *apData, unsigned auiSize,
                      unsigned auiElementSize, unsigned auiFlags);
  template <class T> void Write(T aValue) {
    unsigned end = uiBufferPosition + sizeof(T);
    if (end > uiBufferSize)
      ExpandBuffer(end);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = end;
  }
  template <class T>
  void SaveData(const T *apData, unsigned auiSize, unsigned auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T cBuffer[N];
    Page *pNext;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->cBuffer + N) {
        page = page->pNext;
        if (page)
          cur = page->cBuffer;
      }
    }
  };
  Page *pHead, **ppTail, *pCurr, *pAvail;
  T *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  BSTObjectArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0),
        Size(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = pCurrAddPos;
    if (pCurr && e >= pCurr->cBuffer + N) {
      Page *n = pCurr->pNext;
      if (n)
        e = n->cBuffer;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return pCurrHeadPos == pCurrAddPos ? iterator(EndCursor(), 0)
                         : iterator(pHead ? pCurrHeadPos : 0, pHead);
  }
};

struct BGSHavokSaveData {
  BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32> TraversedCollisionObjectsA;
  void *pRef;
  void *pObj3D;
  bhkNPCollisionObject *pCollisionRoot;
  BGSSaveFormBuffer *pSaveLoadBuffer;
  unsigned ActiveBodyCount;
  unsigned InactiveBodyCount;
  unsigned KeyframedBodyCount;
  unsigned DismemberedBodyCount;
  unsigned char Flags;

  BGSHavokSaveData()
      : pRef(0), pObj3D(0), pCollisionRoot(0), ActiveBodyCount(0), InactiveBodyCount(0),
        KeyframedBodyCount(0), DismemberedBodyCount(0), Flags(0) {}
};

struct LOADED_REF_DATA {
  void *pad00;
  NiAVObject *m_spData3D;
  char pad10[0x10];
  unsigned char cFlags;
  bool IsHavokLoaded() const { return (cFlags & 1) != 0; }
};

class TESObjectREFR;
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern float fHk2BSScaleSC_TESObjectREFR;

extern void GatherHavokSaveData(const TESObjectREFR &arRefr,
                          BGSHavokSaveData &arHavokSaveData);

static __forceinline void HavokToWorld(NiPoint3 &arOut,
                                       const hkVector4f &arVector) {
  float fX = arVector.getComponent(0).getReal();
  arOut.x = fX * fHk2BSScaleSC_TESObjectREFR;
  float fY = arVector.getComponent(1).getReal();
  arOut.y = fY * fHk2BSScaleSC_TESObjectREFR;
  float fZ = arVector.getComponent(2).getReal();
  arOut.z = fZ * fHk2BSScaleSC_TESObjectREFR;
}

class TESObjectREFR {
public:
  void SaveHavokData(BGSSaveFormBuffer *apSaveGameBuffer);

  NiAVObject *Get3D() const {
    NiAVObject *object = 0;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
      object = TESObjectREFR_pBackgroundLoading3D;
    else if (pLoadedData)
      object = pLoadedData->m_spData3D;
    return object;
  }

  char pad00[0x1a];
  unsigned char cFormType;
  char pad1b[0xf0 - 0x1b];
  LOADED_REF_DATA *pLoadedData;

  bool IsHavokLoaded() const {
    return pLoadedData ? pLoadedData->IsHavokLoaded() : false;
  }
};

// src: PC_PDB_2019 0x1403f05d0
void TESObjectREFR::SaveHavokData(BGSSaveFormBuffer *apSaveGameBuffer) {
  if (!Get3D() || !IsHavokLoaded())
    return;

  BGSHavokSaveData havokSaveData;
  havokSaveData.pSaveLoadBuffer = apSaveGameBuffer;
  GatherHavokSaveData(*this, havokSaveData);

  apSaveGameBuffer->SaveData(&havokSaveData.Flags, sizeof(havokSaveData.Flags));
  apSaveGameBuffer->SaveVariableSizedValue(havokSaveData.ActiveBodyCount +
                                           havokSaveData.InactiveBodyCount);
  if (havokSaveData.Flags & 0x20)
    apSaveGameBuffer->SaveVariableSizedValue(havokSaveData.DismemberedBodyCount);

  if (havokSaveData.Flags & 0x10) {
    const bhkCharacterController *controller =
        (cFormType == ACHR_ID ? reinterpret_cast<Actor *>(this) : 0)
            ->GetCharController();
    float fpitch = controller->fPitchAngle;
    float froll = controller->fRollAngle;
    apSaveGameBuffer->SaveData(&fpitch, sizeof(fpitch));
    apSaveGameBuffer->SaveData(&froll, sizeof(froll));
  }

  for (auto it = havokSaveData.TraversedCollisionObjectsA.begin(),
            end = havokSaveData.TraversedCollisionObjectsA.end();
       it != end; ++it) {
    bhkNPCollisionObject *object = *it;
    const hknpBody *body = object->GetBody();
    bool bhavokDriven = !object->IsSyncOnUpdate();

    if (object != havokSaveData.pCollisionRoot) {
      NiQuaternion rotation;
      NiPoint3 position;
      if (bhavokDriven) {
        hkTransformf bodyTransf = body->m_transform;
        HavokToWorld(position, bodyTransf.getTranslation());
        hkQuaternionf bodyRot;
        bodyRot.set(bodyTransf.getRotation());
        rotation.m_fX = bodyRot.m_vec(0);
        rotation.m_fY = bodyRot.m_vec(1);
        rotation.m_fZ = bodyRot.m_vec(2);
        rotation.m_fW = bodyRot.m_vec(3);
      } else {
        const NiTransform &transf = object->m_pkSceneObject->m_kLocal;
        position = transf.m_Translate;
        rotation.FromRotation(transf.m_Rotate);
      }
      apSaveGameBuffer->SaveData(&position, sizeof(position));
      apSaveGameBuffer->SaveData(&rotation, sizeof(rotation));
    }

    unsigned char boneFlags = 0;
    bool bdynamic = body->isDynamic();
    if (havokSaveData.Flags & 4) {
      if (bdynamic)
        boneFlags |= 1;
      if (body->m_flags & 4)
        boneFlags |= 2;
      if (!bhavokDriven)
        boneFlags |= 4;
      if (object->IsKeyframed())
        boneFlags |= 8;
      apSaveGameBuffer->SaveData(&boneFlags, sizeof(boneFlags));
    }

    if (bdynamic) {
      hkVector4f linVel;
      object->GetLinearVelocity(linVel);
      hkVector4f angVel;
      object->GetAngularVelocity(angVel);
      NiPoint3 linearVelocity;
      HavokToWorld(linearVelocity, linVel);
      NiPoint3 angularVelocity;
      HavokToWorld(angularVelocity, angVel);
      apSaveGameBuffer->SaveData(&linearVelocity, sizeof(linearVelocity));
      apSaveGameBuffer->SaveData(&angularVelocity, sizeof(angularVelocity));
    }
  }
}
}   // namespace ns_TESObjectREFR_SaveHavokData
#pragma pop_macro("HK_MASKTOCMP_F")
