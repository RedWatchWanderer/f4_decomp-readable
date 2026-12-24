// Functions of gamebryo/corelibs/nianimation/NiBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c34200
namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_bool {
extern unsigned char NiInterpolator_INVALID_BOOL;
int __cdecl NiBoolKey_GenInterp(float fValue, void* uiArg1, unsigned int uiArg2, unsigned int uiArg3,
                                  void* pArg4, unsigned char ucArg5);
struct BoolKeyData
{
    unsigned char prefix[0x10];
    unsigned int unk08;
    void* unk0c;
    unsigned int unk10;
    unsigned char unk14;
};
struct BoolInterpolator
{
    unsigned char prefix[0x10];
    float unk08;
    unsigned int reserved;
    unsigned char unk0c;
    BoolKeyData* unk10;
    unsigned char unk14;
    bool __thiscall NiBoolInterpolator_Update_float_NiObjectNET_bool(float fValue, int iValue, unsigned char* pOut);
};
bool __thiscall BoolInterpolator::NiBoolInterpolator_Update_float_NiObjectNET_bool(float fValue, int iValue, unsigned char* pucOut)

{

    if (unk08 == fValue)

    {

        if (unk0c == NiInterpolator_INVALID_BOOL)

        {

            *pucOut = 0;

            return false;

        }

        *pucOut = (unk0c != 0);

        return true;

    }

    BoolKeyData* pData = unk10;

    if (pData != 0)

    {

        unsigned int uiOther = pData->unk10;

        unsigned int ItemUpdateArray = pData->unk08;

        unsigned char ucFlag = pData->unk14;

        void* uiKey = pData->unk0c;

        if (ItemUpdateArray > 0)

        {

            unk0c = ((unsigned char)NiBoolKey_GenInterp(fValue, uiKey, uiOther, ItemUpdateArray, &unk14, ucFlag) != 0);

        }

    }

    if (unk0c == NiInterpolator_INVALID_BOOL)

    {

        *pucOut = 0;

        return false;

    }

    *pucOut = (unk0c != 0);

    unk08 = fValue;

    return true;

}
}   // namespace ns_NiBoolInterpolator_Update_float_NiObjectNET_bool
