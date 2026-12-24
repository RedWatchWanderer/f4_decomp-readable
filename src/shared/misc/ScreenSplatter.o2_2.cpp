// Functions of shared/misc/ScreenSplatter in the original source (src: PDB 1.10.155).
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x142b5b2b0
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_atexit_ScreenSplatter_spCamera {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

extern NiRefObject* ScreenSplatter_spCamera;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_ScreenSplatter_spCamera()
{
    if (ScreenSplatter_spCamera)
        ScreenSplatter_spCamera->DecRefCount();
}
}   // namespace ns_atexit_ScreenSplatter_spCamera
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
