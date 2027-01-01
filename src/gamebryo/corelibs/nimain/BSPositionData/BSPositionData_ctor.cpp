#include "f4_common.h"
#include "MemoryManager.h"

extern char BSPositionData_TagS;

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

class PositionDataBase_NiExtraData_ctor_BSFixedString
{
public:
    PositionDataBase_NiExtraData_ctor_BSFixedString(void* arg) throw();
    virtual void v0();
    char pad[0x10];
};

// src: RTTI (class name)
class BSPositionData : public PositionDataBase_NiExtraData_ctor_BSFixedString
{
public:
    BSPositionData(uint32_t countA, uint32_t countB);
    virtual void v0();

    uint16_t* pData;        // 0x18
    uint16_t* pSkinningData;        // 0x20
    uint32_t uiSize;        // 0x28
    uint32_t uiSkinningDataSize;        // 0x2c
    uint32_t uiUsers;         // 0x30
};

BSPositionData::BSPositionData(uint32_t auiSize, uint32_t auiSkinningDataSize)
    : PositionDataBase_NiExtraData_ctor_BSFixedString(&BSPositionData_TagS)
{
    uiSize = auiSize;
    uiSkinningDataSize = auiSkinningDataSize;
    uiUsers = 1;
    pData = auiSize ? new uint16_t[auiSize] : 0;
    pSkinningData = auiSkinningDataSize ? new uint16_t[auiSkinningDataSize] : 0;
}
