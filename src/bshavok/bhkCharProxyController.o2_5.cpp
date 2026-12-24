// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8c10
namespace ns_init_ProxyControllerA {
struct GlobalObject;
extern GlobalObject ProxyControllerA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_ProxyControllerA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ProxyControllerA()
{
    BSTArrayBase_ctor(&ProxyControllerA_iSize);
    return atexit_atonexit(atexit_ProxyControllerA);
}
}   // namespace ns_init_ProxyControllerA

// @f4 0x142af8c30
namespace ns_init_ProxyControllerALock {
extern int ProxyControllerALock_uiLockCount;

void init_ProxyControllerALock()
{
    ProxyControllerALock_uiLockCount = 0;
}
}   // namespace ns_init_ProxyControllerALock

// @f4 0x142af8c40
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharProxyController {
extern float fHk2BSScaleSC_bhkCharProxyController;
extern float fBS2HkScaleSC_bhkCharProxyController;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharProxyController()
{
    fBS2HkScaleSC_bhkCharProxyController = 1.0f / fHk2BSScaleSC_bhkCharProxyController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharProxyController

// @f4 0x142af8c60
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharProxyController {
extern float fBS2HkScaleSC_bhkCharProxyController;
extern float vBS2HkScaleSC_bhkCharProxyController;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharProxyController;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharProxyController;

void init_bhkConvert_vBS2HkScaleSC_bhkCharProxyController()
{
	vBS2HkScaleSC_bhkCharProxyController = fBS2HkScaleSC_bhkCharProxyController;
	vBS2HkScaleSC_m128_f32_1_bhkCharProxyController = fBS2HkScaleSC_bhkCharProxyController;
	vBS2HkScaleSC_m128_f32_2_bhkCharProxyController = fBS2HkScaleSC_bhkCharProxyController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharProxyController
