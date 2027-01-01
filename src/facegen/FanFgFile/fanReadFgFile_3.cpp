#include "f4_common.h"
#include "types/FanFgFileDataS.h"
#include "MemoryManager.h"

// FaceGen units route the global heap to the game's memory manager.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

#include <string>

// src: PC_PDB_2019 (class and member names)
class FutBinaryFileC {
public:
    explicit FutBinaryFileC(const std::string& fileType);
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::string& fname);

    uint8_t pad08[0x50 - 0x08];
};

// src: PC_PDB_2019 (struct name)

bool fanReadFgFile(FutBinaryFileC& ff, FanFgFileDataS& fgData);

// src: PC_PDB_2019 0x14292f990
bool fanReadFgFile(const std::string& fname, FanFgFileDataS& fgData)
{
    FutBinaryFileC file(std::string("FRFG0001"));
    const bool bresult = file.openForRead(fname);
    if (bresult)
        fanReadFgFile(file, fgData);
    return bresult;
}
