#include "f4_common.h"
#include "Setting.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x14013ff70
// Shared/FormComponents/BGSIdleCollection.cpp

class TESIdleForm;


class BGSIdleCollection : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    unsigned char cIdleFlags;        // 0x08
    unsigned char cIdleCount;        // 0x09
    TESIdleForm** pIdleArray;        // 0x10
    float fTimerCheckForIdle;        // 0x18
};

inline void* operator new[](size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline void operator delete[](void* apData)
{
    MemoryManager::Instance().Deallocate(apData, false);
}

class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

void BGSIdleCollection::CopyComponent(BaseFormComponent* apCopyFC)
{
    MemoryContext context(98);

    BGSIdleCollection* pcopy = dynamic_cast<BGSIdleCollection*>(apCopyFC);
    if (!pcopy)
        return;

    cIdleFlags = pcopy->cIdleFlags;

    delete[] pIdleArray;
    pIdleArray = 0;
    cIdleCount = 0;

    if (pcopy->cIdleCount)
    {
        pIdleArray = new TESIdleForm*[pcopy->cIdleCount];
        memcpy(pIdleArray, pcopy->pIdleArray, pcopy->cIdleCount * sizeof(TESIdleForm*));
        cIdleCount = pcopy->cIdleCount;
    }

    fTimerCheckForIdle = pcopy->fTimerCheckForIdle;
}
