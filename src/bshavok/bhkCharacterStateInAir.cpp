// Functions of bshavok/bhkCharacterStateInAir in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141e14dd0
namespace ns_hkMath_quadReciprocalSquareRoot_bhkCharacterStateInAir {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_bhkCharacterStateInAir(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_bhkCharacterStateInAir

// @f4 0x141e14e00
namespace ns_bhkCharacterStateInAir_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};
extern void* bhkCharacterStateInAir_vftable[];

Object* bhkCharacterStateInAir_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 0x44fa0000;
	apThis->pVtable = bhkCharacterStateInAir_vftable;
	return apThis;
}
}   // namespace ns_bhkCharacterStateInAir_ctor

// @f4 0x141e14e30
namespace ns_bhkCharacterStateInAir_getType {
class bhkCharacterStateInAir;

unsigned int bhkCharacterStateInAir_getType(const bhkCharacterStateInAir*)
{
    return 0x2u;
}
}   // namespace ns_bhkCharacterStateInAir_getType

// @f4 0x141e15420
namespace ns_bhkCharacterStateInAir_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateInAir; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateInAir(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_bhkCharacterStateInAir_scalar_deleting_dtor

// @f4 0x142b146f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateInAir {
extern float fHk2BSScaleSC_bhkCharacterStateInAir;
extern float fBS2HkScaleSC_bhkCharacterStateInAir;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateInAir()
{
    fBS2HkScaleSC_bhkCharacterStateInAir = 1.0f / fHk2BSScaleSC_bhkCharacterStateInAir;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterStateInAir

// @f4 0x142b14780
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateInAir {
extern float fBS2HkScaleSC_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterStateInAir;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterStateInAir;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateInAir()
{
	vBS2HkScaleSC_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterStateInAir = fBS2HkScaleSC_bhkCharacterStateInAir;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterStateInAir

// @f4 0x142c00920
namespace ns_atexit_fInAirFallingCharGravityMult {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fInAirFallingCharGravityMult;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fInAirFallingCharGravityMult:Havok" (the key of the setting at fInAirFallingCharGravityMult)
void DestroyINISetting_fInAirFallingCharGravityMult_Havok()
{
	fInAirFallingCharGravityMult = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fInAirFallingCharGravityMult));
	Setting_dtor(&fInAirFallingCharGravityMult);
}
}   // namespace ns_atexit_fInAirFallingCharGravityMult
