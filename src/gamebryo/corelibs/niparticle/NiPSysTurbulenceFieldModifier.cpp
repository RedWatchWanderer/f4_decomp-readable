// Functions of gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <float.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141c7b090
namespace ns_NiPSysTurbulenceFieldModifier_ctor_char_NiAVObject_float_float_bool_float_float {
uint64_t NiPSysFieldModifier_ctor_char_NiAVObject_float_float_bool_float(float, uint64_t, uint64_t, uint64_t, float, uint8_t, float);

extern unsigned char NiPSysTurbulenceFieldModifier_vftable[];

uint64_t NiPSysTurbulenceFieldModifier_ctor_char_NiAVObject_float_float_bool_float_float(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5, uint64_t arg6, float arg7, float arg8)
{
    NiPSysFieldModifier_ctor_char_NiAVObject_float_float_bool_float(arg5, arg2, arg3, arg4, arg5, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg6))), arg7);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = 0xff7fffffu;
    const float value731 = 9.99999975e-05f;
    *reinterpret_cast<float*>(arg1 + 0x50) = arg8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiPSysTurbulenceFieldModifier_vftable);
    if (!(arg8 >= value731)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0x461c4000;
    } else {
        const float value1061 = 1.0f;
        *reinterpret_cast<float*>(arg1 + 0x54) = (value1061 / arg8);
    }
    return arg1;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_ctor_char_NiAVObject_float_float_bool_float_float

// @f4 0x141c7b490
namespace ns_NiPSysTurbulenceFieldModifier_ProcessClone {
// NiPSysTurbulenceFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysTurbulenceFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysTurbulenceFieldModifier_ProcessClone(NiPSysTurbulenceFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysTurbulenceFieldModifier* dest = (NiPSysTurbulenceFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_ProcessClone

// @f4 0x141c7b5a0
namespace ns_NiPSysTurbulenceFieldModifier_ctor_void {
struct NiPSysTurbulenceFieldModifier;

void NiPSysFieldModifier_ctor_void(NiPSysTurbulenceFieldModifier* modifier); // base class constructor

// src: RTTI
struct NiPSysTurbulenceFieldModifier
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysTurbulenceFieldModifier() {}
    virtual void unk00();

    NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier_ctor_void();

    uint8_t unk08[0x48];
    float   frequency;      // 0x50
    float   updateInterval; // 0x54
    float   lastUpdate;     // 0x58
};

// Constructor, written out by hand: base class, vtable, then the members.
NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier_ctor_void()
{
    NiPSysFieldModifier_ctor_void(this);
    this->NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier();
    frequency = 0.0f;
    lastUpdate = -FLT_MAX;
    updateInterval = 10000.0f;
    return this;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_ctor_void

// @f4 0x141c7b6e0
namespace ns_NiPSysTurbulenceFieldModifier_UpateNoAttenuation {
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
  NiPoint3 displacementTo(NiPoint3 point) const {
    return NiPoint3(point.x - x, point.y - y, point.z - z);
  }
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }

  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float lengthSquared() const { return x * x + y * y + z * z; }
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
  PackedVector &operator+=(PackedVector rhs) {
    _mm_store_ps(cells, _mm_add_ps(*this, rhs));
    return *this;
  }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  NiMatrix3 transpose() const {
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    PackedVector ab = _mm_shuffle_ps(row[0], row[1], 0x44);
    PackedVector abHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    PackedVector cd = _mm_shuffle_ps(row[2], fourth, 0x44);
    PackedVector cdHigh = _mm_shuffle_ps(row[2], fourth, 0xee);
    NiMatrix3 result;
    result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
    result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
    result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
    return result;
  }

  PackedVector rotate(__m128 v) const {
    NiMatrix3 weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(static_cast<__m128>(weighted.row[0]),
                                 static_cast<__m128>(weighted.row[1])),
                      static_cast<__m128>(weighted.row[2]));
  }
};

struct AffineMatrix {
  NiMatrix3 rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
  AffineMatrix inverse() const {
    AffineMatrix result;
    result.rotation = rotation.transpose();
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
    __m128 reciprocal =
        _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
    __m128 offset = result.rotation.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
    return result;
  }

  AffineMatrix operator*(const AffineMatrix &rhs) const {
    AffineMatrix result;
    result.rotation.row[0] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
    result.rotation.row[1] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
    result.rotation.row[2] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
    PackedVector x(_mm_mul_ps(static_cast<__m128>(rotation.row[0]),
                              _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0)));
    PackedVector z(
        _mm_mul_ps(static_cast<__m128>(rotation.row[2]),
                   _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa)));
    PackedVector y(
        _mm_mul_ps(static_cast<__m128>(rotation.row[1]),
                   _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55)));
    x += y;
    z += x;
    __m128 rotated = z;
    __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
    __m128 translation = _mm_and_ps(vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(rhs.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    return result;
  }
};

struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  NiTransform &operator=(const NiTransform &src) {
    rotation.row[0] = static_cast<__m128>(src.rotation.row[0]);
    rotation.row[1] = static_cast<__m128>(src.rotation.row[1]);
    rotation.row[2] = static_cast<__m128>(src.rotation.row[2]);
    setVector(src.vector());
    return *this;
  }
  NiTransform(const NiTransform &src) { *this = src; }
  AffineMatrix load() const {
    AffineMatrix value;
    value.rotation = rotation;
    value.setVector(vector());
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation = value.rotation;
    setVector(value.vector());
  }
  NiTransform inverse() const {
    NiTransform result;
    result.store(load().inverse());
    return result;
  }
  NiTransform operator*(const NiTransform &rhs) const {
    NiTransform result;
    result.store(load() * rhs.load());
    return result;
  }
};

struct SceneObject {
  unsigned char objectState[0x30];
  NiTransform local;
  NiTransform world;
};

struct NiPSysTurbulenceFieldModifier {
  unsigned char modifierState[0x20];
  SceneObject *target;
  unsigned char modifierFlags[8];
  SceneObject *field;
  float magnitude;
  float attenuation;
  unsigned int fieldFlags;
  float maximumDistance;
  float maximumDistanceSquared;
};

struct Particle {
  NiPoint3 velocity;
  float age;
  float lifespan;
  float lastUpdate;
  unsigned char particleState[8];
};

struct NiPSysData {
  unsigned char geometryState[0x14];
  unsigned short activeCount;
  unsigned char particleState[0x7a];
  Particle *particles;
};

extern float BSRandom_Float(float minimum, float maximum);
// src: RTTI identifies the turbulence field modifier that calls this routine.
void ApplyTurbulenceWithinRadius(const NiPSysTurbulenceFieldModifier &modifier,
                                 float time, NiPSysData &data,
                                 const NiPoint3 *positions) {
  NiTransform field = modifier.field->world;
  const NiTransform &target = modifier.target->world;
  NiTransform inverse;
  inverse = target.inverse();
  NiTransform relative;
  relative = inverse * field;
  for (unsigned short i = 0; i < data.activeCount; ++i) {
    Particle &particle = data.particles[i];
    if (relative.translation.displacementTo(positions[i]).lengthSquared() >
        modifier.maximumDistanceSquared)
      continue;
    NiPoint3 direction;
    direction.x = BSRandom_Float(-1.0f, 1.0f);
    direction.y = BSRandom_Float(-1.0f, 1.0f);
    direction.z = BSRandom_Float(-1.0f, 1.0f);
    particle.velocity = particle.velocity + direction * modifier.magnitude;
  }
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_UpateNoAttenuation

// @f4 0x141c7ba30
namespace ns_CreateNS_NiPSysTurbulenceFieldModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysTurbulenceFieldModifier_CreateObject();

void CreateNS_NiPSysTurbulenceFieldModifier_Create(void)
{
    NiPSysTurbulenceFieldModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysTurbulenceFieldModifier_Create

// @f4 0x141c7ba50
namespace ns_NiPSysTurbulenceFieldModifier_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysTurbulenceFieldModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_scalar_deleting_dtor

// @f4 0x141c7bab0
namespace ns_NiPSysTurbulenceFieldModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysTurbulenceFieldModifier_ms_RTTI;

class NiPSysTurbulenceFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysTurbulenceFieldModifier::GetRTTI() const
{
    return &NiPSysTurbulenceFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_GetRTTI

// @f4 0x141c7bac0
namespace ns_NiPSysTurbulenceFieldModifier_SetFrequency {
void NiPSysTurbulenceFieldModifier_SetFrequency(uint64_t arg1, float arg2)
{
    const float value1 = 9.99999975e-05f;
    *reinterpret_cast<float*>(arg1 + 0x50) = arg2;
    if (!(arg2 >= value1)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0x461c4000;
    } else {
        const float value221 = 1.0f;
        *reinterpret_cast<float*>(arg1 + 0x54) = (value221 / arg2);
    }
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_SetFrequency
