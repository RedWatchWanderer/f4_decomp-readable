// Functions of bsmenu/BSUIMessageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14204ffd0  bsmenu/IUIMessageData.h:32
namespace ns_UIMessageDataFactory_CreateT_BSUIScaleformData {
struct BSUIScaleformData;
struct std_unique_ptr_BSUIScaleformData;

struct BSUIScaleformData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* pScaleformEvent; // +0x18
};

struct std_unique_ptr_BSUIScaleformData
{
    void* _Myptr; // +0x0
};

extern unsigned char BSUIScaleformData_vftable[];
void* UIMessage_ctor(BSUIScaleformData*);

void* UIMessageDataFactory_CreateT_BSUIScaleformData(std_unique_ptr_BSUIScaleformData* apArg1)
{
    BSUIScaleformData* result2 = (BSUIScaleformData*)(MemoryManager::Instance().Allocate(0 + 0x20, 0, false));
    if (result2 != 0)
    {
        UIMessage_ctor(result2);
        result2->pScaleformEvent = 0;
        result2->m0 = BSUIScaleformData_vftable;
        apArg1->_Myptr = result2;
        return apArg1;
    }
    apArg1->_Myptr = 0;
    return apArg1;
}
}   // namespace ns_UIMessageDataFactory_CreateT_BSUIScaleformData

// @f4 0x1420500c0  bsmenu/BSUIMessageData.h:64
namespace ns_BSUIScaleformData_ctor {
struct BSUIScaleformData;

struct BSUIScaleformData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* pScaleformEvent; // +0x18
};

extern unsigned char BSUIScaleformData_vftable[];
void UIMessage_ctor(void*);

void* BSUIScaleformData_ctor(BSUIScaleformData* apArg1)
{
    UIMessage_ctor(apArg1);
    apArg1->m0 = BSUIScaleformData_vftable;
    apArg1->pScaleformEvent = 0;
    return apArg1;
}
}   // namespace ns_BSUIScaleformData_ctor

// @f4 0x142050170
namespace ns_BSUIScaleformData_scalar_deleting_dtor {
struct BSUIScaleformData;

struct BSUIScaleformData
{
    void* m0; // +0x0
};

extern unsigned char IUIMessageData_vftable[];
void UIMessage_dtor(BSUIScaleformData*, int);

void* BSUIScaleformData_scalar_deleting_dtor(BSUIScaleformData* apArg1, int apArg2)
{
    apArg1->m0 = IUIMessageData_vftable;
    UIMessage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        MemoryManager::Instance().Deallocate(apArg1, false);
    }
    return apArg1;
}
}   // namespace ns_BSUIScaleformData_scalar_deleting_dtor

// @f4 0x142b15000  Scaleform/src/kernel/sf_array.h:61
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
