// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140052f20
namespace ns_BGSModelMaterialSwap_CopyComponent {
extern __declspec(thread) int32_t etMemContextS_2;

struct AutoMemContext
{
    int32_t previous;

    AutoMemContext(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previous;
    }
};

// src: RTTI
class BGSMaterialSwap;

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: PC_PDB_2019 TESModel
class TESModel : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 BGSModelMaterialSwap
class BGSModelMaterialSwap : public TESModel
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

// src: PC_PDB_2019 0x140052f20
void BGSModelMaterialSwap::CopyComponent(BaseFormComponent* apCopyFC)
{
    AutoMemContext context(0x62);
    TESModel::CopyComponent(apCopyFC);
    BGSModelMaterialSwap* pOther = dynamic_cast<BGSModelMaterialSwap*>(apCopyFC);
    if (pOther) {
        fColorRemappingIndex = pOther->fColorRemappingIndex;
    }
}
}   // namespace ns_BGSModelMaterialSwap_CopyComponent

// @f4 0x1429a2920
namespace ns_init_bRenamePropertiesOnMaterialSwap {
// src: PC_PDB_2019 0x1429a2920: bRenamePropertiesOnMaterialSwap. One definition, two functions: its dynamic initializer 0x1429a2920 and its atexit
// destructor 0x142b52890.
SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);
}   // namespace ns_init_bRenamePropertiesOnMaterialSwap

// @f4 0x142b52890
namespace ns_atexit_bRenamePropertiesOnMaterialSwap {
// src: PC_PDB_2019 0x1429a2920: bRenamePropertiesOnMaterialSwap. One definition, two functions: its dynamic initializer 0x1429a2920 and its atexit
// destructor 0x142b52890.
SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);
}   // namespace ns_atexit_bRenamePropertiesOnMaterialSwap
