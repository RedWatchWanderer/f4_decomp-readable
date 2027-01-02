#include "f4_common.h"
#include "NewOverloads.h"
#include "shared/IPackageData.h"



// src: PC_PDB_2019
class BGSPackageDataList {
public:
    uint8_t Add(IPackageData* apData, uint8_t aiUID);

protected:
    uint8_t GetNextUID();

public:
    IPackageData** pDataA;
    uint8_t* pUIDsA;
    uint16_t uiDataSize;
    uint8_t ucNextUID;
};

// src: PC_PDB_2019 0x1406a7320
uint8_t BGSPackageDataList::Add(IPackageData* apData, uint8_t aiUID)
{
    uint8_t ucresult = aiUID;
    if (ucresult == 0xff) ucresult = GetNextUID();
    if (ucresult < 0xff) {
        IPackageData** pnewDataA = new IPackageData*[uiDataSize + 1];
        uint8_t* pnewUIDsA = new uint8_t[uiDataSize + 1];
        for (uint32_t i = 0; i < uiDataSize; ++i) {
            pnewDataA[i] = pDataA[i];
            pnewUIDsA[i] = pUIDsA[i];
        }
        pnewDataA[uiDataSize] = apData;
        pnewUIDsA[uiDataSize] = ucresult;
        ++uiDataSize;
        delete[] pDataA;
        delete[] pUIDsA;
        pDataA = pnewDataA;
        pUIDsA = pnewUIDsA;
    }
    return ucresult;
}
