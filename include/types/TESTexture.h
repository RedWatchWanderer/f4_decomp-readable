// TESTexture: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BaseFormComponent;
class TESFile;

class TESTexture : public BaseFormComponent
{
public:
    virtual ~TESTexture();
    virtual unsigned int GetMaxAllowedSize();
    virtual const char *GetAsNormalFile(BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
    virtual const char *GetDefaultPath() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    void SetTextureName(const char *);
    static void GetAsNormalFile(const char *, char *);
    static const char *GetAsNormalFile(BSStringT<char,-1,DynamicMemoryManagementPol> &, const char *);
    static void LoadTextureChunk(TESTexture *, TESFile *);

    BSFixedString TextureName;   // 0x8
};   // 0x10
