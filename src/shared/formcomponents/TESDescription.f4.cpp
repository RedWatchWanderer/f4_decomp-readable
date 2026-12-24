// Functions of shared/formcomponents/TESDescription in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14014fa60
namespace ns_TESDescription_CopyComponent {
extern __declspec(thread) int32_t etMemContextS_2;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    int32_t saved;
};

class BaseFormComponent {
public:
    virtual void Slot0();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: reasoned (stand-in layout)
class TESDescription : public BaseFormComponent {
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t DescriptionText;
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: PC_PDB_2019 0x14014fa60
void TESDescription::CopyComponent(BaseFormComponent* apCopyFC) {
    MemoryContextScope scope(0x62);
    TESDescription* pCopy = dynamic_cast<TESDescription*>(apCopyFC);
    if (pCopy) {
        DescriptionText = pCopy->DescriptionText;
        uiFileOffset = pCopy->uiFileOffset;
        uiChunkOffset = pCopy->uiChunkOffset;
    }
}
}   // namespace ns_TESDescription_CopyComponent
