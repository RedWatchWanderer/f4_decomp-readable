// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x14128f200
namespace ns_lambda_cf545824_operator_call {
class ScrapHeap {
public:
  void *Allocate(uint64_t aSize, uint64_t aAlignment);
  void Deallocate(void *apMem);
};
class MemoryManager {
public:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}


class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
  static void TransformVertices(const NiMatrix3 &rot, const NiPoint3 &trn,
                            unsigned int uiVertexCount,
                            const NiPoint3 *pInVertex, NiPoint3 *pOutVertex);
};
class NiTransform {
public:
  NiMatrix3 rotate;
  union {
    float packed[4];
    struct {
      NiPoint3 translate;
      float scale;
    };
  };
  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }
};

namespace BSGraphics {
class DynamicTriShape;
class TriShapeDataAccess {
public:
  char pad00[0x28];
  unsigned char *pVertexData;
};
class Renderer {
public:
  TriShapeDataAccess *GetTriShapeDataAccess(DynamicTriShape *apTriShape,
                                    bool abWaitUntilReady);
  void ReleaseTriShapeDataAccess(TriShapeDataAccess *apTSDA);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDynamicTriShape;

class BSGeometry {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  char pad08[0x68];
  NiTransform kWorld;
};

class BSDynamicTriShape {
public:
  char pad00[0x148];
  BSGraphics::DynamicTriShape *pDynamicData;
  char pad150[0x14];
  unsigned short usVertexCount;
  uint64_t BSGeometry_GetVertexDesc() const;
};


static inline unsigned int HalfToFloatBits(unsigned short aValue) {
  unsigned int mantissa = aValue & 0x3ff;
  unsigned int exponent;
  if ((aValue & 0x7c00) != 0) {
    exponent = (aValue >> 10) & 0x1f;
  } else if (mantissa != 0) {
    exponent = 1;
    do {
      exponent--;
      mantissa <<= 1;
    } while ((mantissa & 0x400) == 0);
    mantissa &= 0x3ff;
  } else {
    exponent = static_cast<unsigned int>(-112);
  }
  return ((aValue & 0x8000) << 16) |
         ((exponent + 112) << 23) | (mantissa << 13);
}

__declspec(align(16)) union VectorU32 {
  unsigned int u[4];
  __m128 v;
};

__forceinline __m128 LoadHalf4(const unsigned short *p) {
  VectorU32 r = {{HalfToFloatBits(p[0]), HalfToFloatBits(p[1]),
                  HalfToFloatBits(p[2]), HalfToFloatBits(p[3])}};
  return r.v;
}

__forceinline void StoreFloat3(NiPoint3 *d, __m128 v) {
  __m128 t1 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 t2 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&d->x, v);
  _mm_store_ss(&d->y, t1);
  _mm_store_ss(&d->z, t2);
}

inline void SetMin(float &r, float v) { r = r < v ? r : v; }
inline void SetMax(float &r, float v) { r = r > v ? r : v; }
struct Closure {
  float &maxRadSq;
  float &minZ;
  float &maxZ;
  int lambda_cf545824_operator_call(BSGeometry *apGeom);
};

// src: PC_PDB_2019 0x14128f200
int Closure::lambda_cf545824_operator_call(BSGeometry *apGeom) {
  BSDynamicTriShape *tri = apGeom->IsDynamicTriShape();
  BSGraphics::DynamicTriShape *dyn = tri ? tri->pDynamicData : 0;
  unsigned int j = 0;
  if (dyn) {
    NiTransform ktrans;
    ktrans.rotate = apGeom->kWorld.rotate;
    ktrans.scale = 1.0f;
    ktrans.setVector(apGeom->kWorld.vector());
    unsigned int count = tri->usVertexCount;

    NiPoint3 *verts = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->Allocate(count * sizeof(NiPoint3), 8));
    NiPoint3 *world = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->Allocate(count * sizeof(NiPoint3), 8));

    BSGraphics::TriShapeDataAccess *access =
        BSGraphics_gRenderer.GetTriShapeDataAccess(dyn, true);
    unsigned char *data = access->pVertexData;
    uint64_t desc = tri->BSGeometry_GetVertexDesc();
    unsigned int stride = (desc << 2) & 0x3c;
    for (unsigned int i = 0; i < count; ++i) {
      StoreFloat3(&verts[i], LoadHalf4(reinterpret_cast<const unsigned short *>(data + i * stride)));
    }
    NiMatrix3::TransformVertices(ktrans.rotate, ktrans.translate, count, verts, world);
    for (; j < count; ++j) {
      float x = verts[j].x, y = verts[j].y;
      float radSq = x * x + y * y;
      if (radSq > maxRadSq)
        maxRadSq = radSq;
      SetMin(minZ, verts[j].z);
      SetMax(maxZ, verts[j].z);
    }
    BSGraphics_gRenderer.ReleaseTriShapeDataAccess(access);
    GetMemoryManager().GetThreadScrapHeap()->Deallocate(verts);
    GetMemoryManager().GetThreadScrapHeap()->Deallocate(world);
  }
  return 0;
}
}   // namespace ns_lambda_cf545824_operator_call
