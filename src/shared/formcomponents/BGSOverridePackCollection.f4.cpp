// Functions of shared/formcomponents/BGSOverridePackCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140145b20
namespace ns_BGSOverridePackCollection_LoadOverridePack {
// src: PC_PDB_2019 0x140145b20
extern __declspec(thread) unsigned int etMemContextS_2;

class TESFile {};

class BGSOverridePackCollection {
public:
    void LoadOverridePack(TESFile* apFile);
    unsigned __int64 base;
    unsigned __int64 f08;
    unsigned __int64 f10;
    unsigned __int64 f18;
    unsigned __int64 f20;
    unsigned __int64 f28;
    unsigned __int64 f30;
};

int TESFile_GetTESChunk(TESFile* apFile);
bool TESFile_GetChunkData_void_u_int(TESFile* apFile, void* apOut, unsigned int aSize);

// src: PC_PDB_2019 0x140145b20
struct ScopedTag {
    ScopedTag() : saved(etMemContextS_2) { etMemContextS_2 = 0x62; }
    ~ScopedTag() { etMemContextS_2 = saved; }
    unsigned int saved;
};

void BGSOverridePackCollection::LoadOverridePack(TESFile* apFile)
{
    ScopedTag scope;
    if (!apFile)
        return;
    unsigned int uitempint;
    switch (TESFile_GetTESChunk(apFile)) {
    case 0x524f434f: uitempint = 0; TESFile_GetChunkData_void_u_int(apFile, &uitempint, 4); f10 = uitempint; break;
    case 0x524f4345: uitempint = 0; TESFile_GetChunkData_void_u_int(apFile, &uitempint, 4); f20 = uitempint; break;
    case 0x4c504346: uitempint = 0; TESFile_GetChunkData_void_u_int(apFile, &uitempint, 4); f28 = uitempint; break;
    case 0x524c4352: uitempint = 0; TESFile_GetChunkData_void_u_int(apFile, &uitempint, 4); f30 = uitempint; break;
    case 0x524f5053: uitempint = 0; TESFile_GetChunkData_void_u_int(apFile, &uitempint, 4); f08 = uitempint; break;
    case 0x524f5747: uitempint = 0; TESFile_GetChunkData_void_u_int(apFile, &uitempint, 4); f18 = uitempint; break;
    }
}
}   // namespace ns_BGSOverridePackCollection_LoadOverridePack
