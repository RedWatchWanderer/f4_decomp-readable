#include "f4_common.h"
#include "MemoryManager.h"

// The engine's global operator delete (header inline, routes every free through the MemoryManager).
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

#include <string>
#include <vector>

template <class T>
class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

class FutBinaryFileC {
public:
    FutBinaryFileC(const std::string& magic);
    virtual ~FutBinaryFileC();
    virtual bool openForOverwrite(const std::string& fname);

    char pad08[0x50 - 0x08];
};

bool writeCoordData(FutBinaryFileC& bfile, unsigned int egmKey, unsigned int egtKey, unsigned int a4, unsigned int a5,
                   const FR2MatrixVTC<float>& coordGs, const FR2MatrixVTC<float>& coordGa,
                   const FR2MatrixVTC<float>& coordTs, const FR2MatrixVTC<float>& coordTa);   // writeCoordData

// src: PC_PDB_2019 0x142930480
bool fanWriteFgFile(const std::string& fname, unsigned int egmKey, unsigned int egtKey,
                    const FR2MatrixVTC<float>& coordGs, const FR2MatrixVTC<float>& coordGa,
                    const FR2MatrixVTC<float>& coordTs, const FR2MatrixVTC<float>& coordTa)
{
    FutBinaryFileC bfile(std::string("FRFG0001"));
    if (!bfile.openForOverwrite(fname))
        return false;
    return writeCoordData(bfile, egmKey, egtKey, 0, 0, coordGs, coordGa, coordTs, coordTa);
}
