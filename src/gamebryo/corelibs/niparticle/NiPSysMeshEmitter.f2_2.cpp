// Functions of gamebryo/corelibs/niparticle/NiPSysMeshEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141c59ce0
namespace ns_NiPSysMeshEmitter_EmitFromSkinnedVertex {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

union NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    struct { float x, y, z; };
    __m128 v;
};

class BSGeometry {};
class BSTriShape : public BSGeometry {
public:
    char reserved[0x160];
    unsigned int TriangleCount;
    unsigned short VertexCount;
    char tail[8];
};

namespace BSRandom {
float Float0To1();
}

void GetSkinnedVertex(BSTriShape*, int, NiPoint3&, NiPoint3&);

class NiPSysMeshEmitter {
public:
    char reserved[0xe0];
    int m_eInitVelocityType;

protected:
    bool EmitFromSkinnedVertex(BSTriShape* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity);
};

// src: PC_PDB_2019 0x141c59ce0
bool NiPSysMeshEmitter::EmitFromSkinnedVertex(BSTriShape* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    const float fRandom = BSRandom::Float0To1();
    const unsigned int uiCount = pkGeomEmitter->VertexCount - 1;
    const int iVertex = static_cast<int>(static_cast<float>(uiCount) * fRandom);

    NiPoint3 kVertex(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    NiPoint3 kNormal(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    GetSkinnedVertex(pkGeomEmitter, iVertex, kVertex, kNormal);

    kPosition = kVertex;

    if (m_eInitVelocityType == 0)
    {
        const float fLen = sqrtf(kVelocity.x * kVelocity.x + kVelocity.y * kVelocity.y + kVelocity.z * kVelocity.z);
        const __m128 scaled = _mm_mul_ps(_mm_set1_ps(fLen), kNormal.v);
        kVelocity.y = _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0x55));
        kVelocity.x = _mm_cvtss_f32(scaled);
        kVelocity.z = _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0xaa));
    }

    return true;
}
}   // namespace ns_NiPSysMeshEmitter_EmitFromSkinnedVertex

// @f4 0x141c5abf0
namespace ns_GetSkinnedVertex {
struct __declspec(align(16)) Point {
  float x, y, z;
  __m128 vector() const { return _mm_load_ps(&x); }
  Point &operator+=(__m128 p) {
    set(_mm_add_ps(p, vector()));
    return *this;
  }
  void set(__m128 p) { _mm_store_ps(&x, p); }
};
struct Vector {
  __m128 v;
  Vector(__m128 value) : v(value) {}
  operator __m128() const { return v; }
  Vector operator+(const Vector &other) const { return _mm_add_ps(v, other.v); }
  Vector operator*(const Vector &other) const { return _mm_mul_ps(v, other.v); }
  Vector w() const { return _mm_shuffle_ps(v, v, 0xff); }
  Vector rotate(const __m128 *rows) const {
    Vector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
    Vector y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
    Vector z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
    return x + y + z;
  }
};
struct __declspec(align(16)) TranslationScale {
  float x, y, z, scale;
  __m128 vector() const { return _mm_load_ps(&x); }
};
struct Transform {
  Transform NiTransform_operator_mul_NiTransform(const Transform &) const;
  __m128 basis[3];
  TranslationScale translateScale;
  Vector apply(Vector p) const {
    Vector translation = translateScale.vector();
    Vector rotated = p.rotate(basis);
    Vector scale = translation.w();
    return rotated * scale + translation;
  }
};

struct BindPose {
  char bound[0x10];
  Transform transform;
};
struct BindData {
  char header[16];
  BindPose *bones;
};
struct Skin {
  char state[0x28];
  Transform **boneTransforms;
  char options[0x10];
  BindData *bind;
};
struct GeometryData {
  char header[0x18];
  unsigned short *vectors;
  unsigned char *weights;
};
extern void *BSPositionData_TagS;
struct Point3 {
  float x, y, z;
};
extern const Point3 NiPoint3_ZERO_2;
extern float DirectX_PackedVector_XMConvertHalfToFloat(unsigned short);
static inline void readPoint(Point &point, const unsigned short *stream) {

  point.x = DirectX_PackedVector_XMConvertHalfToFloat(stream[0]);
  point.y = DirectX_PackedVector_XMConvertHalfToFloat(stream[1]);
  point.z = DirectX_PackedVector_XMConvertHalfToFloat(stream[2]);
}
struct Geometry {
  char header[0x140];
  Skin *skin;
  char meshData[0x1c];
  unsigned short vertexCount;
  GeometryData *NiObjectNET_GetExtraData(void **);
  void GetSkinnedVertex(unsigned, Point &, Point &);
};

void Geometry::GetSkinnedVertex(unsigned vertex, Point &position, Point &normal) {
  Skin *instance = skin;
  GeometryData *data = NiObjectNET_GetExtraData(&BSPositionData_TagS);
  if (data && instance) {
    unsigned short *positions = data->vectors;
    unsigned short *normals = positions + 3u * vertexCount;
    unsigned offset = vertex * 3;
    readPoint(position, positions + offset);
    readPoint(normal, normals + offset);
    float weights[4];
    unsigned char indices[4];
    unsigned char *stream = data->weights;
    unsigned base = vertex * 12;
    weights[0] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12)));
    weights[1] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12 + 2)));
    weights[2] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12 + 4)));

    indices[0] = stream[base + 8];
    indices[1] = stream[base + 9];
    indices[2] = stream[base + 10];
    indices[3] = stream[base + 11];
    weights[3] = 1.0f - (weights[0] + weights[1] + weights[2]);
    Point result = {NiPoint3_ZERO_2.x, NiPoint3_ZERO_2.y, NiPoint3_ZERO_2.z};

    for (unsigned i = 0; i < 4; ++i) {
      float weight = weights[i];
      if (weight == 0)
        break;
      unsigned index = indices[i];
      Transform *bone = instance->boneTransforms[index];
      if (bone) {
        Transform transform =
            bone->NiTransform_operator_mul_NiTransform(instance->bind->bones[index].transform);
        __m128 weighted =
            _mm_mul_ps(transform.apply(position.vector()), _mm_set1_ps(weight));
        result += weighted;
      }
    }
    position.set(result.vector());
  }
}
}   // namespace ns_GetSkinnedVertex
