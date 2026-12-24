// Functions of bsshader/BSShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14283abc0
namespace ns_BSShaderMaterial_IsCopy {
// src: PC_PDB_2019 0x14283abc0
class NiPoint2
{
public:
    float x;
    float y;
};

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;
    virtual void CopyMembers(const BSShaderMaterial* apOther);
    virtual unsigned int ComputeCRC32(unsigned int auiSrcHash) const;
    virtual BSShaderMaterial* GetDefault() const;
    virtual unsigned int GetFeature() const;
    virtual unsigned int GetType() const;
    virtual void ReceiveValuesFromRootMaterial(void* apProperty);
    virtual bool DoIsCopy(const BSShaderMaterial* apOther) const;

    bool IsCopy(const BSShaderMaterial* apMaterial) const;

    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

bool BSShaderMaterial::IsCopy(const BSShaderMaterial* apMaterial) const
{
    return GetType() == apMaterial->GetType()
        && fabsf(kTexCoordOffset[0].x - apMaterial->kTexCoordOffset[0].x) < 0.001f
        && fabsf(kTexCoordOffset[0].y - apMaterial->kTexCoordOffset[0].y) < 0.001f
        && fabsf(kTexCoordScale[0].x - apMaterial->kTexCoordScale[0].x) < 0.001f
        && fabsf(kTexCoordScale[0].y - apMaterial->kTexCoordScale[0].y) < 0.001f
        && DoIsCopy(apMaterial);
}
}   // namespace ns_BSShaderMaterial_IsCopy
