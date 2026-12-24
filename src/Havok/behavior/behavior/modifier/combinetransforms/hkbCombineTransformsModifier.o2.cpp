// Functions of Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ecde70
namespace ns_hkbCombineTransformsModifier_ctor_void {
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}

	char m_bool;
};

enum hkbNodeType
{
	HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER = 0x43
};

class __declspec(novtable) hkbNode
{
public:
	hkbNode(hkbNodeType nodeType);
	virtual ~hkbNode();

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class hkVector4f
{
public:
	hkVector4f() {}
	hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
	void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

	__m128 m_quad;
};

class hkQuaternionf
{
public:
	hkQuaternionf() {}
	hkQuaternionf(const hkVector4f& v) : m_vec(v) {}

	hkVector4f m_vec;
};

// Havok's vector constants (g_vectorfConstants entries, no symbols yet): zero, and (0, 0, 0, 1).
extern const hkVector4f g_vectorfConstants_2_m128_f32_0_global;
extern const hkVector4f g_vectorfConstants_32_m128_f32_0_global;

class hkbCombineTransformsModifier : public hkbModifier
{
public:
	hkbCombineTransformsModifier();

	hkVector4f m_translationOut;
	hkQuaternionf m_rotationOut;
	hkVector4f m_leftTranslation;
	hkQuaternionf m_leftRotation;
	hkVector4f m_rightTranslation;
	hkQuaternionf m_rightRotation;
	hkBool m_invertLeftTransform;
	hkBool m_invertRightTransform;
	hkBool m_invertResult;
};

// src: PC_PDB_2019 0x141ecde70
hkbCombineTransformsModifier::hkbCombineTransformsModifier() :
	hkbModifier(HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER),
	m_translationOut(g_vectorfConstants_2_m128_f32_0_global),
	m_rotationOut(g_vectorfConstants_32_m128_f32_0_global),
	m_leftTranslation(g_vectorfConstants_2_m128_f32_0_global),
	m_leftRotation(g_vectorfConstants_32_m128_f32_0_global),
	m_rightTranslation(g_vectorfConstants_2_m128_f32_0_global),
	m_rightRotation(g_vectorfConstants_32_m128_f32_0_global),
	m_invertLeftTransform(false),
	m_invertRightTransform(false),
	m_invertResult(false)
{
}
}   // namespace ns_hkbCombineTransformsModifier_ctor_void

// @f4 0x141ecdf00
namespace ns_hkbCombineTransformsModifier_ctor_hkbCombineTransformsModifier {
struct hkbCombineTransformsModifier;
struct Object2;

struct hkbCombineTransformsModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
    unsigned char mc1; // +0xc1
    unsigned char mc2; // +0xc2
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    unsigned char mc0; // +0xc0
    unsigned char mc1; // +0xc1
    unsigned char mc2; // +0xc2
};


extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbCombineTransformsModifier_vftable[];
void hkbNode_ctor_hkbNode(void*, void*);

void* hkbCombineTransformsModifier_ctor_hkbCombineTransformsModifier(hkbCombineTransformsModifier* apThis, Object2* mod)
{
    hkbNode_ctor_hkbNode(apThis, mod);
    apThis->m0 = hkbModifier_vftable;
    apThis->m50 = mod->m50;
    apThis->m0 = hkbCombineTransformsModifier_vftable;
    apThis->m60 = mod->m60;
    apThis->m70 = mod->m70;
    apThis->m80 = mod->m80;
    apThis->m90 = mod->m90;
    apThis->ma0 = mod->ma0;
    apThis->mb0 = mod->mb0;
    apThis->mc0 = mod->mc0;
    apThis->mc1 = mod->mc1;
    apThis->mc2 = mod->mc2;
    return apThis;
}
}   // namespace ns_hkbCombineTransformsModifier_ctor_hkbCombineTransformsModifier

// @f4 0x141ecdfc0
namespace ns_hkbCombineTransformsModifier_activate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;

extern __m128 g_vectorfConstants_32_m128_f32_0;

struct hkbCombineTransformsModifier
{
    uint8_t unknown000[0x60];
    __m128 unknown060;
    __m128 unknown070;
};

void hkbCombineTransformsModifier_activate(hkbCombineTransformsModifier* object, const hkbContext& context)
{
    object->unknown060 = _mm_setzero_ps();
    object->unknown070 = g_vectorfConstants_32_m128_f32_0;
}
}   // namespace ns_hkbCombineTransformsModifier_activate

// @f4 0x141ecdfe0
namespace ns_hkbCombineTransformsModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbCombineTransformsModifier_ctor_hkbCombineTransformsModifier(uint64_t, uint64_t);

void hkbCombineTransformsModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  hkbCombineTransformsModifier_ctor_hkbCombineTransformsModifier((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbCombineTransformsModifier_cloneNode
