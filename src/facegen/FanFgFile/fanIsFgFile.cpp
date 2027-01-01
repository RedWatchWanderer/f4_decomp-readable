#include "f4_common.h"
#include "MemoryManager.h"

void operator delete(void* apMemory);

// The game replaces the global operator delete with the memory manager's.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

#include <string>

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
