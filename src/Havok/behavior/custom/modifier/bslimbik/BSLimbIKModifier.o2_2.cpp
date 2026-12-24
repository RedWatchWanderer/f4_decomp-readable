// Functions of Havok/behavior/custom/modifier/bslimbik/BSLimbIKModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141f6c020
namespace ns_BSLimbIKModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLimbIKModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLimbIKModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSLimbIKModifier_scalar_deleting_dtor

// @f4 0x141f6c080
namespace ns_BSILimbIKModifierSingleton_CastRay {
// src: PDB 1.10.155
struct hkBool
{
    char m_bool;
};

// src: PDB 1.10.155
struct hkVector4f
{
    float x, y, z, w;
};

// src: PDB 1.10.155
struct BSLimbIKModifierCastInfo;

// src: PDB 1.10.155
struct BSILimbIKModifierSingleton
{
    virtual void dtr();
    virtual float GetConversionScaleImpl();
    virtual hkBool* ConstructPickCacheImpl(hkBool*, BSLimbIKModifierCastInfo**, const void*, const hkVector4f*, const hkVector4f*);
    virtual hkBool* CastRayImpl(hkBool*, BSLimbIKModifierCastInfo*, const hkVector4f*, const hkVector4f*, float*, hkVector4f*);
};

extern BSILimbIKModifierSingleton* BSILimbIKModifierSingleton_pInstanceS;

// BSILimbIKModifierSingleton::CastRay  // src: PDB 1.10.155
hkBool* BSILimbIKModifierSingleton_CastRay(hkBool* result, BSLimbIKModifierCastInfo* apCastInfo,
                      const hkVector4f* arFromWS, const hkVector4f* arToWS,
                      float* arHitFractionOut, hkVector4f* arNormalWSOut)
{
    result->m_bool = 0;
    if (BSILimbIKModifierSingleton_pInstanceS != nullptr)
    {
        hkBool v8;
        result->m_bool = BSILimbIKModifierSingleton_pInstanceS->CastRayImpl(&v8, apCastInfo, arFromWS,
                            arToWS, arHitFractionOut, arNormalWSOut)->m_bool;
    }
    return result;
}
}   // namespace ns_BSILimbIKModifierSingleton_CastRay

// @f4 0x141f6c0e0
namespace ns_BSILimbIKModifierSingleton_ConstructPickCache {
// BSILimbIKModifierSingleton_ConstructPickCache: reads the byte produced by the global lookup service into the caller's flag.

struct LookupVTable {
    void* reserved[2];
    bool* (__fastcall* lookup)(void* self, void* scratch, uint64_t value2, uint64_t value3, uint64_t value4, uint64_t key);
};

struct LookupService {
    LookupVTable* vtable;
};

extern LookupService* BSILimbIKModifierSingleton_pInstanceS;

bool* BSILimbIKModifierSingleton_ConstructPickCache(bool* result, uint64_t value2, uint64_t value3, uint64_t value4, uint64_t key)
{
    *result = false;
    LookupService* service = BSILimbIKModifierSingleton_pInstanceS;
    if (service != nullptr) {
        uint64_t scratch;
        *result = *service->vtable->lookup(service, &scratch, value2, value3, value4, key);
    }
    return result;
}
}   // namespace ns_BSILimbIKModifierSingleton_ConstructPickCache
