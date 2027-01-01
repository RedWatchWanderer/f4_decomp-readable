#include "f4_common.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x140140fd0
// Shared/FormComponents/BGSKeywordForm.cpp

class BGSKeyword;




class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    void ClearAllKeywords();

    BGSKeyword** pKeywordsA;    // 0x10
    unsigned int uiNumKeywords; // 0x18
};

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

void BGSKeywordForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSKeywordForm* pcopy = dynamic_cast<BGSKeywordForm*>(apCopyFC);
    if (!pcopy)
        return;

    ClearAllKeywords();

    uiNumKeywords = pcopy->uiNumKeywords;
    if (uiNumKeywords == 0)
        return;

    pKeywordsA = new BGSKeyword*[uiNumKeywords];

    for (unsigned int i = 0; i < uiNumKeywords; ++i)
        pKeywordsA[i] = pcopy->pKeywordsA[i];
}
