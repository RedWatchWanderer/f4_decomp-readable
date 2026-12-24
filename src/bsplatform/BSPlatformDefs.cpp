// Functions of bsplatform/BSPlatformDefs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bd10
namespace ns_BSPlatform_Steam_QCcPackAppId {
// Returns the fixed value 0x9205e; what the value means is not known yet.
int BSPlatform_Steam_QCcPackAppId()
{
    return 0x9205e;
}
}   // namespace ns_BSPlatform_Steam_QCcPackAppId

// @f4 0x14256bd20
namespace ns_BSPlatform_Xbox_QProductIdW {
extern void* szXboxProductIdW;

void* BSPlatform_Xbox_QProductIdW()
{
    return szXboxProductIdW;
}
}   // namespace ns_BSPlatform_Xbox_QProductIdW

// @f4 0x14256bd30
namespace ns_BSPlatform_PS4_QCreationClubStoreCategory {
// src: reasoned name

extern unsigned char str_CREATIONCLUB[];

void* BSPlatform_PS4_QCreationClubStoreCategory()
{
    return str_CREATIONCLUB;
}
}   // namespace ns_BSPlatform_PS4_QCreationClubStoreCategory
