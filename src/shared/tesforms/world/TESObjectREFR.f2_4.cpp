// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <math.h>
#include <string.h>

// @f4 0x14040e9e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_GetDistant3DDataFromFile {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class TESFile
{
  public:
    bool NextChunk();
};
class TESBoundObject : public TESForm
{
};
extern unsigned TESFile_GetTESForm(TESFile*);
// The chunk selector compares the full 32-bit chunk ID.
extern int TESFile_GetTESChunk(TESFile*);
extern bool TESFile_GetChunkData_void_u_int(TESFile*, void*, unsigned);
extern TESForm* TESForm_GetFormByNumericID(unsigned);
struct ReferenceTransform
{
    NiPoint3 position;
    NiPoint3 rotation;
};
struct DISTANT_3D_REF_DATA
{
    TESBoundObject* pBaseObj;
    NiPoint3 PosNorm;
    float fScaleColor;
    NiPoint3 Rotation;
};
static inline float PackNormal(float component)
{
    float value = (component + 1.0f) * 0.5f;
    return value < 0.97f ? value : 0.97f;
}
// TESObjectREFR::GetDistant3DDataFromFile is static. Its two arguments arrive without an object pointer.
// src: PC_PDB_2019 0x14040e9e0
bool GetDistant3DDataFromFile(TESFile* apFile, DISTANT_3D_REF_DATA* apData)
{
    if (!apData || !apFile || TESFile_GetTESForm(apFile) != 64)
        return false;

    float fscale = 1.0f;
    NiPoint3 landnormal(0.0f, 0.0f, 0.97f);
    memset(apData, 0, sizeof(*apData));
    ReferenceTransform refposrot;
    memset(static_cast<void*>(&refposrot), 0, sizeof(refposrot));

    while (int chunk = TESFile_GetTESChunk(apFile))
    {
        if (chunk == 'ATAD')
        {
            TESFile_GetChunkData_void_u_int(apFile, &refposrot, sizeof(refposrot));
            break;
        }
        switch (chunk)
        {
        case 'EMAN': {
            unsigned irefID = 0;
            TESFile_GetChunkData_void_u_int(apFile, &irefID, sizeof(irefID));
            apData->pBaseObj = static_cast<TESBoundObject*>(TESForm_GetFormByNumericID(irefID));
            break;
        }
        case 'DOLX':
            TESFile_GetChunkData_void_u_int(apFile, &landnormal, sizeof(landnormal));
            break;
        case 'LCSX':
            TESFile_GetChunkData_void_u_int(apFile, &fscale, sizeof(fscale));
            break;
        }
        if (!apFile->NextChunk())
            break;
    }

    if (apData->pBaseObj)
    {
        landnormal.x = PackNormal(landnormal.x);
        landnormal.y = PackNormal(landnormal.y);
        landnormal.z = PackNormal(landnormal.z);
        apData->PosNorm = NiPoint3(static_cast<float>(static_cast<int>(refposrot.position.x)),
                                   static_cast<float>(static_cast<int>(refposrot.position.y)),
                                   static_cast<float>(static_cast<int>(refposrot.position.z))) +
                          landnormal;
        apData->fScaleColor = floorf(fscale * 100.0f) + 0.97f;
        apData->Rotation = refposrot.rotation;
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectREFR_GetDistant3DDataFromFile
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
