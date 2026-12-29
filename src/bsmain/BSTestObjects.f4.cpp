// Functions of bsmain/BSTestObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/XMMATRIX.h"
#include "MemoryManager.h"
#include "shared/NiColorA.h"

// @f4 0x141cdf900
namespace ns_BSTestObjects_CreateCappedCylinder {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern const __m128 DirectX_g_XMIdentityR0; // g_XMIdentityR0
extern const __m128 DirectX_g_XMNegateY; // g_XMNegateY

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
class NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &o) {
    float d = o.v.w;
    float c = o.v.z;
    float b = o.v.y;
    float a = o.v.x;
    v.x = a;
    v.y = b;
    v.z = c;
    v.w = d;
    return *this;
  }
  struct NiPoint4Struct {
    float x, y, z, w;
  };
  union {
    NiPoint4Struct v;
    float pt[4];
  };
};
class __declspec(align(16)) NiMatrix3 {
public:
  NiPoint4 entry[3];
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};

static inline XMMATRIX XMMatrixRotationX(float Angle) {
  float fSinAngle, fCosAngle;
  DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
  __m128 vSin = _mm_set_ss(fSinAngle);
  __m128 vCos = _mm_set_ss(fCosAngle);
  vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
  XMMATRIX M;
  M.r[0] = DirectX_g_XMIdentityR0;
  M.r[1] = vCos;
  vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
  vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
  M.r[2] = vCos;
  M.r[3] = DirectX_g_XMIdentityR0;
  return M;
}

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void vf01();
  virtual void vf02();
  virtual void vf03();
  virtual void vf04();
  virtual void vf05();
  virtual void vf06();
  virtual void vf07();
  virtual void vf08();
  virtual void vf09();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void vf25();
  virtual void vf26();
  virtual void vf27();
  virtual void vf28();
  virtual void vf29();
  virtual void vf30();
  virtual void vf31();
  virtual void vf32();
  virtual void vf33();
  virtual void vf34();
  virtual void vf35();
  virtual void vf36();
  virtual void vf37();
  virtual void vf38();
  virtual void vf39();
  virtual void vf40();
  virtual void vf41();
  virtual void vf42();
  virtual void vf43();
  virtual void vf44();
  virtual void vf45();
  virtual void vf46();
  virtual void vf47();
  virtual void vf48();
  virtual void vf49();
  virtual void vf50();
  virtual void vf51();
  virtual void vf52();
  virtual void vf53();
  virtual void vf54();
  virtual void vf55();
  virtual void vf56();
  virtual void vf57();
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
  long refCount;
  unsigned char objectState[0x30 - 0xc];
  NiTransform m_kLocal;
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size, 16, true);
  }
};
class NiNode : public NiAVObject {
public:
  unsigned char nodeState[0x140 - 0x70];
  NiNode(unsigned);
};

class BSTestObjects {
public:
  static NiAVObject *CreateCappedCylinder(float afBaseRadius, float afTopRadius, float afHeight,
                                          unsigned short aiSlices, unsigned short aiStacks,
                                          const NiColorA *apColor);
};

// src: PC_PDB_2019 0x141cdf900
NiAVObject *BSTestObjects::CreateCappedCylinder(float afBaseRadius, float afTopRadius, float afHeight,
                                                unsigned short aiSlices, unsigned short aiStacks,
                                                const NiColorA *apColor) {
  NiNode *pNode = new NiNode(0);
  NiAVObject *pCylinder = 0;
  NiAVObject *pBaseCap = 0;
  NiAVObject *pTopCap = 0;
  XMMATRIX M = XMMatrixRotationX(-3.1415927f);
  pBaseCap->m_kLocal.m_Rotate = reinterpret_cast<const NiMatrix3 &>(M);
  pTopCap->m_kLocal.m_Translate = NiPoint3(0.0f, 0.0f, afHeight);
  pNode->AttachChild(pCylinder, true);
  pNode->AttachChild(pBaseCap, true);
  pNode->AttachChild(pTopCap, true);
  return pNode;
}
}   // namespace ns_BSTestObjects_CreateCappedCylinder
