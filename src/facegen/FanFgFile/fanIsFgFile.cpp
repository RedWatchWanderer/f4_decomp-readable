#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include "MemoryManager.h"



#include <string>
#include "GameOperatorNew.h"

// FaceGen binary file reader (only what this function needs).
class FutBinaryFileC {
public:
    FutBinaryFileC(const std::string& aFileName);
    virtual ~FutBinaryFileC();

    bool isCorrectFileId(const std::string& aFileName);

    std::string m_fname;
    std::string fileId;
};

// src: PC_PDB_2019 0x14292f1c0
bool fanIsFgFile(const std::string& fname)
{
    FutBinaryFileC bfile(std::string("FRFG0001"));
    return bfile.isCorrectFileId(fname);
}
