#include "f4_common.h"
#include <stdio.h>
#include <string>
#include <vector>
#include "MemoryManager.h"

enum FutErrorCodeE { FUTERR_FILE_CORRUPT = 1, FUTERR_FILE_NOT_READABLE = 4 };
void futSetLastError(FutErrorCodeE, std::string);

class FutBinaryFileC {
    virtual ~FutBinaryFileC();
    std::string m_fname, fileId;
    FILE* fptr;
public:
    bool isCorrectFileId(const std::string& fname);
};

struct FutFileHandle {
    FILE* fPtr;
    void close() { fclose(fPtr); fPtr = 0; }
    ~FutFileHandle() { if (fPtr) fclose(fPtr); }
};

inline void operator delete(void* ptr) throw()
{
    if (ptr) {
        MemoryManager::Instance().Deallocate(ptr, false);
    }
}

// src: PC_PDB_2019 0x14292df80
bool FutBinaryFileC::isCorrectFileId(const std::string& fname) {
    FutFileHandle fp = { fopen(fname.c_str(), "rb") };
    if (!fp.fPtr) {
        futSetLastError(FUTERR_FILE_NOT_READABLE, fname);
        return false;
    }
    std::vector<char> buff(fileId.size() + 1);
    if (fread(&buff[0], fileId.size(), 1, fp.fPtr) != 1) {
        fp.close();
        futSetLastError(FUTERR_FILE_CORRUPT, fname);
        return false;
    }
    buff[fileId.size()] = 0;
    fp.close();
    buff[5] = fileId[5];
    if (fileId == &buff[0]) return true;
    return false;
}