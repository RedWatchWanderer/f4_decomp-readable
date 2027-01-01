#include "f4_common.h"
#include "NiExtraData.h"
#include "shared/NiBinaryStream.h"
#include "types/NiStream.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x141baaa40

inline void* operator new[](size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}



class BSPositionData : public NiExtraData
{
protected:
    void LoadData(NiStream& arStream, unsigned int auiSize);

private:
    unsigned short* pData;                      // 0x18
    unsigned short* pSkinningData;              // 0x20
    unsigned int uiSize;                        // 0x28
    unsigned int uiSkinningDataSize;            // 0x2C
    unsigned int uiUsers;                       // 0x30
};

void BSPositionData::LoadData(NiStream& arStream, unsigned int auiSize)
{
    uiSize = auiSize;
    if (auiSize == 0)
        return;

    pData = new unsigned short[auiSize];

    arStream.m_pkIstr->Read(pData, sizeof(unsigned short) * auiSize);
}
