// Functions of shared/tesforms/objects/TESObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x140324630
namespace ns_TESBoundObject_SetBoundMinMax {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  void setAll(float value) { x = y = z = value; }
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
    return *this;
  }
  bool fitsShort() const {
    return x <= 32767.0f && x >= -32768.0f && y <= 32767.0f && y >= -32768.0f &&
           z <= 32767.0f && z >= -32768.0f;
  }
};
struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
struct NiExtraData {
  virtual ~NiExtraData();
  virtual void *getObject();
  virtual const NiRTTI *getRTTI() const;
  bool isKindOf(const NiRTTI *expected) const {
    for (const NiRTTI *type = getRTTI(); type; type = type->parent)
      if (type == expected)
        return true;
    return false;
  }
  char dataState[0x10];
};
struct BSBound : NiExtraData {
  NiPoint3 center, extents;
};
struct ShortPoint {
  short x, y, z;
  bool operator==(const ShortPoint &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  void set(const NiPoint3 &p) {
    x = (short)p.x;
    y = (short)p.y;
    z = (short)p.z;
  }
};
struct TESBoundObject {
  char formState[0x20];
  ShortPoint low, high;
};
struct NiAVObject;
struct NiMatrix3;
struct BSFixedString;
extern BSFixedString BSBound_TagS;
extern NiRTTI BSBound_ms_RTTI;
extern NiPoint3 NiPoint3_ZERO_2;
extern NiMatrix3 NiMatrix3_IDENTITY;
extern unsigned NiNPShortPoint3_GetZERO_local_static_guard;
extern ShortPoint NiNPShortPoint3_GetZERO_ZERO;
extern NiExtraData *NiObjectNET_GetExtraData(NiAVObject *, const BSFixedString &);
extern bool TESBoundObject_CalcBoundingBox(TESBoundObject *, NiAVObject *, NiPoint3 &,
                          NiPoint3 &, const NiPoint3 &, const NiMatrix3 &,
                          const float &);
void TESBoundObject_SetBoundMinMax(TESBoundObject *object, NiAVObject *node) {
  if (!node)
    return;
  if (object->low.x != -32768) {
    if (!(object->low == object->high))
      return;
    if (!(NiNPShortPoint3_GetZERO_local_static_guard & 1)) {
      NiNPShortPoint3_GetZERO_local_static_guard |= 1;
      NiNPShortPoint3_GetZERO_ZERO.x = 0;
      NiNPShortPoint3_GetZERO_ZERO.y = 0;
      NiNPShortPoint3_GetZERO_ZERO.z = 0;
    }
    if (!(object->low == NiNPShortPoint3_GetZERO_ZERO))
      return;
  }
  NiPoint3 lo, hi;
  lo.setAll(FLT_MAX);
  hi.setAll(-FLT_MAX);
  NiExtraData *extra = NiObjectNET_GetExtraData(node, BSBound_TagS);
  BSBound *bound =
      extra ? (extra->isKindOf(&BSBound_ms_RTTI) ? static_cast<BSBound *>(extra)
                                               : 0)
            : 0;
  if (bound) {
    lo = bound->center;
    lo -= bound->extents;
    hi = bound->center;
    hi += bound->extents;
  } else if (!TESBoundObject_CalcBoundingBox(object, node, lo, hi, NiPoint3_ZERO_2, NiMatrix3_IDENTITY,
                            1.0f)) {
    lo = NiPoint3_ZERO_2;
    hi = NiPoint3_ZERO_2;
  }
  if (lo.fitsShort() && hi.fitsShort()) {
    object->low.set(lo);
    object->high.set(hi);
  }
}
}   // namespace ns_TESBoundObject_SetBoundMinMax

// @f4 0x140325170
namespace ns_TESBoundObject_GetBoundSize {
struct Object
{
    uint8_t unknown000[0x20];
    uint16_t unknown020;
    uint16_t unknown022;
    uint16_t unknown024;
    uint16_t unknown026;
    uint16_t unknown028;
    uint16_t unknown02a;
};

extern float real_3f000000;

float TESBoundObject_GetBoundSize(const Object* object)
{
    int16_t deltaX = object->unknown020 - object->unknown026;
    int16_t deltaY = object->unknown022 - object->unknown028;
    int16_t deltaZ = object->unknown024 - object->unknown02a;
    int squaredDistance = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
    return sqrtf((float)squaredDistance) * real_3f000000;
}
}   // namespace ns_TESBoundObject_GetBoundSize

// @f4 0x1403251c0
namespace ns_TESBoundObject_GetBoundXYSize {
extern "C" float real_3f000000;

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[0x20];
    uint16_t m_uField20;  // 0x20
    uint16_t m_uField22;  // 0x22
    uint16_t m_uField24;  // 0x24
    uint16_t m_uField26;  // 0x26
    uint16_t m_uField28;  // 0x28
};

// src: reasoned name — the length of the 2-D difference, scaled.
float TESBoundObject_GetBoundXYSize(Self* self)
{
    int16_t dx = (int16_t)(self->m_uField20 - self->m_uField26);
    int16_t dy = (int16_t)(self->m_uField22 - self->m_uField28);
    int d2 = dx * dx + dy * dy;
    return sqrtf((float)d2) * real_3f000000;
}
}   // namespace ns_TESBoundObject_GetBoundXYSize
