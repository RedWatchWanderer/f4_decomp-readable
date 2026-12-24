// Functions of bsmenu/UI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14e90
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_UI {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_UI

// @f4 0x142b14ee0
namespace ns_init_GFxStateChangeLock {
extern int GFxStateChangeLock_uiLockCount;

void init_GFxStateChangeLock()
{
    GFxStateChangeLock_uiLockCount = 0;
}
}   // namespace ns_init_GFxStateChangeLock

// @f4 0x142b14f40
namespace ns_init_MenuMapRWLock {
extern unsigned char MenuMapRWLock_2[];
void BSReadWriteLock_ctor(void*);

void init_MenuMapRWLock()
{
    BSReadWriteLock_ctor(MenuMapRWLock_2);
}
}   // namespace ns_init_MenuMapRWLock

// @f4 0x142b14f50
namespace ns_init_MenuStackRWLock {
extern unsigned char MenuStackRWLock_2[];
void BSReadWriteLock_ctor(void*);

void init_MenuStackRWLock()
{
    BSReadWriteLock_ctor(MenuStackRWLock_2);
}
}   // namespace ns_init_MenuStackRWLock
