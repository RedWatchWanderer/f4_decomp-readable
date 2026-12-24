// Functions of shared/misc/ScreenSplatter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1401e4ab0
namespace ns_BSSplatterExtraData_InitSDM {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* pString);
    ~BSFixedString();
    void* m_pData;   // +0x00
};

// The global fixed string.  src: data in the executable
extern "C" BSFixedString BSSplatterExtraData_sTag;

// The new string contents.  src: data in the executable
extern "C" char string_91[];

// Swaps the two fixed strings.  src: traced callee
extern "C" void BSFixedString_operator_assign_BSFixedString_2(BSFixedString* pFirst, BSFixedString* pSecond);

// Replaces the global fixed string with a new one.  src: reasoned name
//
// Taking the address of the temporary uses the constructor's return value
// (`mov rdx,rax`), which is what the game does.
void BSSplatterExtraData_InitSDM()
{
    BSFixedString_operator_assign_BSFixedString_2(&BSSplatterExtraData_sTag, &BSFixedString(string_91));
}
}   // namespace ns_BSSplatterExtraData_InitSDM

// @f4 0x1401e4ee0
namespace ns_ScreenSplatter_Clear {
extern int ScreenSplatter_uiCount;
extern unsigned char ScreenSplatter_bEnabled;
extern void* ScreenSplatter_spRoot;
void NiNode_DetachAllChildren(void*);

void ScreenSplatter_Clear()
{
    if (ScreenSplatter_bEnabled != 0)
    {
        NiNode_DetachAllChildren(ScreenSplatter_spRoot);
        ScreenSplatter_uiCount = 0;
    }
}
}   // namespace ns_ScreenSplatter_Clear
