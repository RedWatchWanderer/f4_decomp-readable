// Functions of Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <math.h>
#include <stdint.h>

// @f4 0x141f739c0
namespace ns_hkMath_sqrt_BSReverseSpineTwistModifier {
// Returns the square root of the value (a scalar SSE square root).
float hkMath_sqrt_BSReverseSpineTwistModifier(float value)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&value)));
}
}   // namespace ns_hkMath_sqrt_BSReverseSpineTwistModifier

// @f4 0x141f739e0
namespace ns_hkMath_quadFabs_BSReverseSpineTwistModifier {
// Clears the sign bit of each of the four lanes (absolute value of four floats held as integers).
__m128i hkMath_quadFabs_BSReverseSpineTwistModifier(__m128i a_value)
{
	return _mm_srli_epi32(_mm_slli_epi32(a_value, 1), 1);
}
}   // namespace ns_hkMath_quadFabs_BSReverseSpineTwistModifier

// @f4 0x141f73a00
namespace ns_hkMath_fabs_BSReverseSpineTwistModifier {
// Returns the absolute value of the float (its sign bit cleared with SSE integer shifts).
float hkMath_fabs_BSReverseSpineTwistModifier(float value)
{
    __m128i bits = _mm_castps_si128(_mm_load_ss(&value));
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1)));
}
}   // namespace ns_hkMath_fabs_BSReverseSpineTwistModifier

// @f4 0x141f73a20
namespace ns_BSSpringState_ctor_void {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0x41200000;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace ns_BSSpringState_ctor_void

// @f4 0x141f73a40
namespace ns_BSSpringState_ctor_hkFinishLoadedObjectFlag {
// Returns its argument unchanged.
void* BSSpringState_ctor_hkFinishLoadedObjectFlag(void* object)
{
    return object;
}
}   // namespace ns_BSSpringState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f73a50
namespace ns_BSSpringState_Update {
// A critically damped spring that smooths a value toward a target.  src: PC_PDB_2019 (layout)
class BSSpringState {
public:
    float Update(float timestep, float maxSmoothedValue, float maxAbsInputValue);

    float m_SpringConstant;               // 0x00
    float m_IN_ValueToSmooth;             // 0x04
    float m_Current;                      // 0x08
    float m_Equilibrium;                  // 0x0c
    float m_Velocity;                     // 0x10
};

// Scalar SSE helpers (reasoned): they load their arguments from memory, as the game's do.
inline float SSEClamp(float afValue, float afMin, float afMax)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&afValue), _mm_load_ss(&afMin)), _mm_load_ss(&afMax)));
}

inline float SSEAbs(float afValue)
{
    __m128i kBits = _mm_castps_si128(_mm_load_ss(&afValue));
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(kBits, 1), 1)));
}

inline float SSESqrt(float afValue)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&afValue)));
}

// Advances the spring by timestep: the input (clamped to +-maxAbsInputValue and scaled to maxSmoothedValue) is the
// equilibrium, and the exact critically damped solution moves the current value toward it.  src: PC_PDB_2019 0x141f73a50
float BSSpringState::Update(float timestep, float maxSmoothedValue, float maxAbsInputValue)
{
    float fScale = maxSmoothedValue / maxAbsInputValue;
    m_Equilibrium = SSEClamp(-m_IN_ValueToSmooth, -maxAbsInputValue, maxAbsInputValue) * fScale;
    float fOffset = m_Current - m_Equilibrium;
    if (SSEAbs(fOffset) > 0.0001f) {
        float fOmega = SSESqrt(m_SpringConstant);
        float fDecay = expf(-(fOmega * timestep));
        float fB = fOmega * fOffset + m_Velocity;
        float fDisplacement = (fB * timestep + fOffset) * fDecay;
        m_Current = m_Equilibrium + fDisplacement;
        m_Velocity = fB * fDecay - fDisplacement * fOmega;
    }
    return m_Current;
}
}   // namespace ns_BSSpringState_Update

// @f4 0x141f73c50
namespace ns_BSReverseSpineTwistModifier_ctor_BSReverseSpineTwistModifier {
struct Object;
struct Arg1;

struct Member58_Object
{
	char data[0x78];
};

struct Memberd0_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	Member58_Object k58;
	Memberd0_Object kd0;
	unsigned __int64 ue8;
	unsigned int uf0;
	unsigned int uf4;
};

struct Member58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	Member58_Arg1 k58;
};

extern void* hkbModifier_vftable[];
extern void* BSReverseSpineTwistModifier_vftable[];
void hkbNode_ctor_hkbNode();
void BSSpringState_ctor_void(void*);
void hkString_memCpy(void*, void*, unsigned int);

Object* BSReverseSpineTwistModifier_ctor_BSReverseSpineTwistModifier(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_hkbNode();
	apThis->pVtable = hkbModifier_vftable;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = BSReverseSpineTwistModifier_vftable;
	BSSpringState_ctor_void(&apThis->kd0);
	apThis->ue8 = 0;
	apThis->uf0 = 0;
	apThis->uf4 = 0x80000000;
	hkString_memCpy(&apThis->k58, &apArg1->k58, 0x8c);
	return apThis;
}
}   // namespace ns_BSReverseSpineTwistModifier_ctor_BSReverseSpineTwistModifier

// @f4 0x141f73f10
namespace ns_BSReverseSpineTwistModifier_deactivate {
void BSReverseSpineTwistModifier_deactivate(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0xf0) = 0;
}
}   // namespace ns_BSReverseSpineTwistModifier_deactivate

// @f4 0x141f73f30
namespace ns_BSReverseSpineTwistModifier_isValid {
class hkbCharacter;

// src: PC_PDB_2019 (class name)
class hkbVariableBindingSet {
public:
    struct Binding;

    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

// src: PC_PDB_2019 (class name and the bone index fields)
class BSReverseSpineTwistModifier {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    uint8_t unk08[0x10 - 0x08];
    hkbVariableBindingSet* m_variableBindingSet;   // hkRefPtr
    uint8_t unk18[0x5a - 0x18];
    short m_COMIndex;
    short m_Bone0Index;
    uint8_t unk5E[0x80 - 0x5e];
    short m_Bone1Index;
    uint8_t unk82[0xb0 - 0x82];
    short m_Bone2Index;
};

// src: PC_PDB_2019 0x141f73f30
bool BSReverseSpineTwistModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindings = m_variableBindingSet;
    const hkBool comValid = m_COMIndex >= 0 || (bindings && bindings->findBindingByMemberPath("COMIndex"));
    const hkBool bone0Valid = m_Bone0Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone0Index"));
    const hkBool bone1Valid = m_Bone1Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone1Index"));
    const hkBool bone2Valid = m_Bone2Index >= 0 || (bindings && bindings->findBindingByMemberPath("Bone2Index"));
    const bool valid = comValid && bone0Valid && bone1Valid && bone2Valid;
    if (!valid) {
        if (!comValid) {
            errorString = "You must specify a COM bone.";
        } else if (!bone0Valid) {
            errorString = "You must specify a first bone.";
        } else if (!bone1Valid) {
            errorString = "You must specify a second bone.";
        } else if (!bone2Valid) {
            errorString = "You must specify a third bone.";
        }
    }
    return valid;
}
}   // namespace ns_BSReverseSpineTwistModifier_isValid
