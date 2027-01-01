// Functions of gamebryo/corelibs/nianimation/NiTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <float.h>
#include <cmath>
#include <math.h>
#include "NiPointer.h"
#include "types/NiKeyBasedInterpolator.h"
#include "NiPoint3.h"
#include "layout/NiQuatTransform.h"
#include "layout/NiQuaternion.h"

// @f4 0x141c1fde0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:545
namespace ns_NiTransformInterpolator_LoadBinary {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiObject {
public:
    virtual void UnusedSlot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TransformStream;

struct NiQuatTransform {
    float m_kTranslate_x;
    char reserved04[0xC];
    float m_kRotate_m_fX;
    char reserved14[8];
    float m_fScale;
};

struct NiTransformInterpolator {
    char reserved[0x18];
    NiQuatTransform m_kTransformValue;
    NiObject* m_spData;
    char reserved40[6];
    bool bPose;
};


void NiKeyBasedInterpolator_LoadBinary(NiTransformInterpolator* transform, TransformStream* stream);
void NiQuatTransform_LoadBinary(NiQuatTransform* pose, TransformStream* stream);
NiObject* NiStream_ResolveLinkID(TransformStream* stream);

void NiTransformInterpolator_LoadBinary(NiTransformInterpolator* transform, TransformStream* kStream) {
    NiKeyBasedInterpolator_LoadBinary(transform, kStream);
    NiQuatTransform_LoadBinary(&transform->m_kTransformValue, kStream);
    NiObject* next = NiStream_ResolveLinkID(kStream);
    NiObject* previous = transform->m_spData;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->m_uiRefCount);
        }
        transform->m_spData = next;
        if (previous && AtomicDecrement(&previous->m_uiRefCount) == 0) {
            previous->DeleteThis();
        }
    }


    if (!transform->m_spData && (transform->m_kTransformValue.m_fScale != -FLT_MAX ||
        transform->m_kTransformValue.m_kRotate_m_fX != -FLT_MAX || transform->m_kTransformValue.m_kTranslate_x != -FLT_MAX)) {
        transform->bPose = true;
    } else {
        transform->bPose = false;
    }
}
}   // namespace ns_NiTransformInterpolator_LoadBinary

// @f4 0x141c20210  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:269
namespace ns_NiTransformInterpolator_Update_NiQuatTransform {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
struct NiQuaternion {
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion& operator=(const NiQuaternion& rhs) {
        m_fW = rhs.m_fW;
        m_fX = rhs.m_fX;
        m_fY = rhs.m_fY;
        m_fZ = rhs.m_fZ;
        return *this;
    }
};

struct Transform {
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
    bool invalid() const {
        return m_fScale == -FLT_MAX && m_kRotate.m_fX == -FLT_MAX && m_kTranslate.x == -FLT_MAX;
    }
};

struct TransformData {
    void* vtable;
    unsigned references;

    unsigned flags;
    unsigned short rotationCount, translationCount, scaleCount;
    unsigned rotationKind, translationKind, scaleKind;
    unsigned char rotationStride, translationStride, scaleStride;
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

struct Interpolator {
    void* vtable;
    unsigned references;
    unsigned flags;
    float lastTime;
    unsigned state;
    Transform value;
    TransformData* data;
    unsigned short translationIndex, rotationIndex, scaleIndex;
    bool posed;
};

NiPoint3 NiPosKey_GenInterp(float time, const void* keys, unsigned kind, unsigned count, unsigned& index, unsigned char stride);
NiQuaternion NiRotKey_GenInterp(float time, const void* keys, unsigned kind, unsigned count, unsigned& index, unsigned char stride);
float NiFloatKey_GenInterp(float time, const void* keys, unsigned kind, unsigned count, unsigned& index, unsigned char stride);

bool NiTransformInterpolator_Update_NiQuatTransform(Interpolator* self, float fTime, void*, Transform& kValue) {
    if (self->posed) {
        self->lastTime = fTime;
        kValue = self->value;
        return true;
    }
    if (fTime == self->lastTime) {
        kValue = self->value;
        if (!self->value.invalid())
            return true;
        return false;
    }
    if (self->data) {
        unsigned count = self->data->translationCount;
        unsigned eTransType = self->data->translationKind;
        unsigned char stride = self->data->translationStride;
        const void* pkTransKeys = self->data->translationKeys;
        if (count) {
            unsigned index = self->translationIndex;
            self->value.m_kTranslate = NiPosKey_GenInterp(fTime, pkTransKeys, eTransType, count, index, stride);
            self->translationIndex = static_cast<unsigned short>(index);
        }
    }
    if (self->data) {
        unsigned count = self->data->rotationCount;
        unsigned eRotType = self->data->rotationKind;
        unsigned char stride = self->data->rotationStride;
        const void* pkRotKeys = self->data->rotationKeys;
        if (count) {
            unsigned index = self->rotationIndex;
            self->value.m_kRotate = NiRotKey_GenInterp(fTime, pkRotKeys, eRotType, count, index, stride);
            self->rotationIndex = static_cast<unsigned short>(index);
        }
    }
    if (self->data) {
        unsigned count = self->data->scaleCount;
        unsigned eScaleType = self->data->scaleKind;
        unsigned char stride = self->data->scaleStride;
        const void* pkScaleKeys = self->data->scaleKeys;
        if (count) {
            unsigned short& last = self->scaleIndex;
            unsigned index = last;
            float scale = NiFloatKey_GenInterp(fTime, pkScaleKeys, eScaleType, count, index, stride);
            self->value.m_fScale = scale;
            last = static_cast<unsigned short>(index);
        }
    }
    kValue = self->value;
    if (self->value.invalid())
        return false;
    self->lastTime = fTime;
    return true;
}
}   // namespace ns_NiTransformInterpolator_Update_NiQuatTransform

// @f4 0x141c20600  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:344

struct InterpBase {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual int IsPosed(unsigned short usChannel) const = 0;
    virtual void w0() = 0;
    virtual void w1() = 0;
    virtual void w2() = 0;
    virtual void w3() = 0;
    virtual void w4() = 0;
};

class NiTransformData;
class NiTransformInterpolator : public InterpBase {
public:
    virtual bool GetChannelPosed(unsigned short usChannel) const;
private:
    char pad0[0x18 - 8];
    struct Transform {
        float m_kTranslate_x, m_kTranslate_y, m_kTranslate_z, pad;
        float m_kRotate_m_fX, m_kRotate_m_fY, m_kRotate_m_fZ;
        float m_fScale;
    } m_kTransformValue;
    NiTransformData* m_spData;
    char pad1[0x48 - 0x40];
};

// src: PC_PDB_2019 0x141c20600
bool NiTransformInterpolator::GetChannelPosed(unsigned short usChannel) const
{
    switch (usChannel)
    {
    case 0:
        if (m_spData && IsPosed(usChannel)) return false;
        return -FLT_MAX != m_kTransformValue.m_kTranslate_x;
    case 1:
        if (m_spData && IsPosed(usChannel)) return false;
        return -FLT_MAX != m_kTransformValue.m_kRotate_m_fX;
    case 2:
        if (m_spData && IsPosed(usChannel)) return false;
        return -FLT_MAX != m_kTransformValue.m_fScale;
    default:
        return false;
    }
}

// @f4 0x141c206b0  gamebryo/corelibs/nianimation/NiTransformInterpolator.cpp:368
namespace ns_NiTransformInterpolator_Collapse {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  bool operator!=(const NiPoint3 &p) const {
    return x != p.x || y != p.y || z != p.z;
  }
};
struct NiQuaternion {
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion(const NiQuaternion &p)
      : m_fW(p.m_fW), m_fX(p.m_fX), m_fY(p.m_fY), m_fZ(p.m_fZ) {}
  bool operator!=(const NiQuaternion &p) const {
    return m_fW != p.m_fW || m_fX != p.m_fX || m_fY != p.m_fY || m_fZ != p.m_fZ;
  }
};

extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiQuatTransform {
  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
  NiQuatTransform()
      : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE),
        m_fScale(NiQuatTransform_INVALID_SCALE) {}
};
struct NiAnimationKey {
  float m_fTime;
  enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY };
};
class NiPosKey : public NiAnimationKey {
public:
  NiPoint3 m_Pos;
  const NiPosKey *GetKeyAt(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const NiPosKey *>(
        reinterpret_cast<const char *>(this) + index * stride);
  }
};
class NiRotKey : public NiAnimationKey {
public:
  NiQuaternion m_quat;
  const NiRotKey *GetKeyAt(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const NiRotKey *>(
        reinterpret_cast<const char *>(this) + index * stride);
  }
};
class NiFloatKey : public NiAnimationKey {
public:
  float m_fValue;
  const NiFloatKey *GetKeyAt(unsigned index, unsigned char stride) const {
    return reinterpret_cast<const NiFloatKey *>(
        reinterpret_cast<const char *>(this) + index * stride);
  }
};

class NiTransformData : public NiRefObject {
public:
  unsigned short m_usNumRotKeys, m_usNumPosKeys, m_usNumScaleKeys;
  NiAnimationKey::KeyType m_eRotType, m_ePosType, m_eScaleType;
  unsigned char m_ucRotSize, m_ucPosSize, m_ucScaleSize;
  NiRotKey *m_pkRotKeys;
  NiPosKey *m_pkPosKeys;
  NiFloatKey *m_pkScaleKeys;
};
class NiTransformInterpolator : public NiKeyBasedInterpolator {
public:
  NiQuatTransform m_kTransformValue;
  NiPointer<NiTransformData> m_spData;
  unsigned short m_usLastTransIdx, m_usLastRotIdx, m_usLastScaleIdx;
  bool bPose;
  void Collapse();
};
extern void NiTransformData_ReplacePosAnim(NiTransformData *self, class NiPosKey *pkKeys,
                          unsigned int uiNumKeys, int eType);
extern void NiTransformData_ReplaceRotAnim(NiTransformData *self, class NiRotKey *pkKeys,
                          unsigned int uiNumKeys, int eType);
extern void NiTransformData_ReplaceScaleAnim(NiTransformData *self, class NiFloatKey *pkKeys,
                          unsigned int uiNumKeys, int eType);
// src: PC_PDB_2019 0x141c206b0
void NiTransformInterpolator::Collapse() {
  if (!m_spData)
    return;
  NiQuatTransform kCollapsedTransform;

  {
    unsigned num = m_spData->m_usNumPosKeys;
    NiAnimationKey::KeyType type = m_spData->m_ePosType;
    unsigned char stride = m_spData->m_ucPosSize;
    NiPosKey *keys = m_spData->m_pkPosKeys;
    if (!num) {
      NiTransformData_ReplacePosAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
      if (m_kTransformValue.m_kTranslate.x != -FLT_MAX)
        kCollapsedTransform.m_kTranslate = m_kTransformValue.m_kTranslate;
    } else {
      NiPoint3 first = keys->m_Pos;
      bool constant = false;
      if (num == 1)
        constant = true;
      else if (type == NiAnimationKey::LINKEY ||
               type == NiAnimationKey::STEPKEY) {
        constant = true;
        for (unsigned i = 1; constant && i < num; ++i) {
          if (keys->GetKeyAt(i, stride)->m_Pos != first)
            constant = false;
        }
      }
      if (constant) {
        NiTransformData_ReplacePosAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
        kCollapsedTransform.m_kTranslate = first;
      } else if (m_kTransformValue.m_kTranslate.x != -FLT_MAX)
        kCollapsedTransform.m_kTranslate = m_kTransformValue.m_kTranslate;
    }
  }

  {
    unsigned num = m_spData->m_usNumRotKeys;
    NiAnimationKey::KeyType type = m_spData->m_eRotType;
    unsigned char stride = m_spData->m_ucRotSize;
    NiRotKey *keys = m_spData->m_pkRotKeys;
    if (!num) {
      NiTransformData_ReplaceRotAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
      if (m_kTransformValue.m_kRotate.m_fX != -FLT_MAX)
        kCollapsedTransform.m_kRotate = m_kTransformValue.m_kRotate;
    } else {
      NiQuaternion first = keys->m_quat;
      bool constant = false;
      if (num == 1 && type != NiAnimationKey::EULERKEY)
        constant = true;
      else if (type == NiAnimationKey::LINKEY ||
               type == NiAnimationKey::STEPKEY) {
        constant = true;
        for (unsigned i = 1; constant && i < num; ++i) {
          if (keys->GetKeyAt(i, stride)->m_quat != first)
            constant = false;
        }
      }
      if (constant) {
        NiTransformData_ReplaceRotAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
        kCollapsedTransform.m_kRotate = first;
      } else if (m_kTransformValue.m_kRotate.m_fX != -FLT_MAX)
        kCollapsedTransform.m_kRotate = m_kTransformValue.m_kRotate;
    }
  }

  {
    unsigned num = m_spData->m_usNumScaleKeys;
    NiAnimationKey::KeyType type = m_spData->m_eScaleType;
    unsigned char stride = m_spData->m_ucScaleSize;
    NiFloatKey *keys = m_spData->m_pkScaleKeys;
    if (!num) {
      NiTransformData_ReplaceScaleAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
      if (m_kTransformValue.m_fScale != -FLT_MAX)
        kCollapsedTransform.m_fScale = m_kTransformValue.m_fScale;
    } else {
      float first = keys->m_fValue;
      bool constant = false;
      if (num == 1)
        constant = true;
      else if (type == NiAnimationKey::LINKEY ||
               type == NiAnimationKey::STEPKEY) {
        constant = true;
        for (unsigned i = 1; constant && i < num; ++i) {
          if (keys->GetKeyAt(i, stride)->m_fValue != first)
            constant = false;
        }
      }
      if (constant) {
        NiTransformData_ReplaceScaleAnim(m_spData, 0, 0, NiAnimationKey::NOINTERP);
        kCollapsedTransform.m_fScale = first;
      } else if (m_kTransformValue.m_fScale != -FLT_MAX)
        kCollapsedTransform.m_fScale = m_kTransformValue.m_fScale;
    }
  }
  if (!m_spData->m_usNumPosKeys && !m_spData->m_usNumRotKeys &&
      !m_spData->m_usNumScaleKeys)
    m_spData = 0;
  m_kTransformValue = kCollapsedTransform;
}
}   // namespace ns_NiTransformInterpolator_Collapse

// @f4 0x141c20d60  gamebryo/corelibs/nianimation/NiQuatTransform.inl:172
// NiQuatTransform_operator_ne - NiQuatTransform::operator!=  // src: PDB 1.10.155
// Tests two transforms for inequality across translation, rotation and scale.
bool NiQuatTransform_operator_ne(const layout::NiQuatTransform* thisTransform, const layout::NiQuatTransform* kTransform)
{
    const layout::NiQuatTransform* a = thisTransform;
    const layout::NiQuatTransform* b = kTransform;
    int different = 0;

    if (a->m_kTranslate.x != b->m_kTranslate.x || a->m_kTranslate.y != b->m_kTranslate.y || a->m_kTranslate.z != b->m_kTranslate.z
        || a->m_kRotate.m_fW != b->m_kRotate.m_fW || a->m_kRotate.m_fX != b->m_kRotate.m_fX || a->m_kRotate.m_fY != b->m_kRotate.m_fY
        || a->m_kRotate.m_fZ != b->m_kRotate.m_fZ)
    {
        different = 0;
    }
    else if (a->m_fScale != b->m_fScale)
    {
        different = 0;
    }
    else
    {
        different = 1;
    }

    return (unsigned char)different == 0;
}

// @f4 0x141c20dd0  gamebryo/corelibs/nimain/NiQuaternion.inl:147
struct Vector4
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

bool NiQuaternion_operator_ne(const Vector4* first, const Vector4* second)
{
    if (first->m_fW == second->m_fW && first->m_fX == second->m_fX && first->m_fY == second->m_fY && first->m_fZ == second->m_fZ)
        return false;
    return true;
}

// @f4 0x141c20fa0  gamebryo/corelibs/nianimation/NiQuatTransform.inl:140
// src: PDB 1.10.155 name NiQuatTransform::IsTransformInvalid.
// name: compares to -FLT_MAX


// description (ours): (compares three floats of an object against a constant)
bool NiQuatTransform_IsTransformInvalid(const layout::NiQuatTransform* values)
{
    float zero = -FLT_MAX;
    if (zero == values->m_fScale && zero == values->m_kRotate.m_fX && zero == values->m_kTranslate.x)
        return true;
    return false;
}

// @f4 0x142af0ae0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_NiTransformInterpolator;
// Stores the ratio of the value to the square root of the base.
void init_ISQRT_ADDITIVE_CONSTANT_NiTransformInterpolator()
{
    ISQRT_ADDITIVE_CONSTANT_NiTransformInterpolator = 1.000311f / sqrtf(0.959066f);
}

// @f4 0x142af0b00  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiTransformInterpolator;

void init_ISQRT_FACTOR_NiTransformInterpolator()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiTransformInterpolator = result;
}
