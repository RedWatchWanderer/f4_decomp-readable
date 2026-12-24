// Functions of bsanimation/BShkVisibilityController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1290
namespace ns_init_registerVisController {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern unsigned char AutoRegisterFactory_vftable_557[];
extern unsigned char AutoRegisterCreator_vftable_247[];
extern void* registerVisController;
Object* BSTSingletonImplicit_QInstance_BGShkPhonemeController();
void* BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_BShkNonTransformController(void*, void*, void*);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
void atexit_atonexit(uint32_t* key);
void atexit_registerVisController();

void init_registerVisController()
{
    {
        __int64 tmp;
        void* tmp2;
        void* result = BSFixedString_ctor_char(&tmp, "hkVis");
        registerVisController = AutoRegisterFactory_vftable_557;
        tmp2 = &registerVisController;
        Object* result2 = (Object*)BSTSingletonImplicit_QInstance_BGShkPhonemeController();
        BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_BShkNonTransformController(&result2->m8, result, &tmp2);
        registerVisController = AutoRegisterCreator_vftable_247;
        BSFixedString_dtor(&tmp);
    }
    atexit_atonexit(reinterpret_cast<uint32_t*>(&atexit_registerVisController));
}
}   // namespace ns_init_registerVisController
