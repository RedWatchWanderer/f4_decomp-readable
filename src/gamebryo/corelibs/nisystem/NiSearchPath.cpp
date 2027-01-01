// Functions of gamebryo/corelibs/nisystem/NiSearchPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <windows.h>
#include <stddef.h>
#include "types/NiSearchPath.h"
#include "types/NiFilename.h"

// @f4 0x141b3fd70  gamebryo/corelibs/nisystem/NiSearchPath.cpp:26
namespace ns_NiSearchPath_ctor {
struct NiSearchPath
{
	void** pVtable;
	volatile unsigned int m_uiNextPath;
	char m_acFilePath[260]; // +0xC
	char m_acReferencePath[260]; // +0x110
};
extern void* NiSearchPath_vftable[];

NiSearchPath* NiSearchPath_ctor(NiSearchPath* apThis)
{
	apThis->m_uiNextPath = 0;
	apThis->pVtable = NiSearchPath_vftable;
	apThis->m_acFilePath[0] = 0;
	apThis->m_acReferencePath[0] = 0;
	return apThis;
}
}   // namespace ns_NiSearchPath_ctor

// @f4 0x141b3fda0  gamebryo/corelibs/nisystem/NiSearchPath.cpp:33
// The destructor of NiSearchPath: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)


NiSearchPath::~NiSearchPath()
{
}

// @f4 0x141b3fdc0  gamebryo/corelibs/nisystem/NiSearchPath.cpp:38
uint64_t NiPath_Standardize(uint64_t);

void NiSearchPath_SetFilePath(NiSearchPath* self, uint64_t pcFilePath)
{
    if (!(pcFilePath == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(pcFilePath);
        if (!(value1 == 0)) {
            static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(&self->m_acFilePath), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x103) + 0x1)), reinterpret_cast<const char*>(pcFilePath), static_cast<size_t>(0x103)));
            NiPath_Standardize(reinterpret_cast<uint64_t>(&self->m_acFilePath[0]));
            return;
        }
        self->m_acFilePath[0] = 0;
        return;
    }
    self->m_acFilePath[0] = 0;
    return;
}

// @f4 0x141b3fe10  gamebryo/corelibs/nisystem/NiSearchPath.cpp:51
namespace ns_NiSearchPath_SetReferencePath {
extern int (__cdecl *imp_strcpy_s)(char* dst, uint64_t size, const char* src);

void NiFilename_ctor(void*);
void NiFilename_GetFullPath(void*, void*, int);
void NiPath_Standardize(void*);

struct NiSearchPath {
    uint8_t pad0[0x110];
    char m_acReferencePath[0x104];
    void SetReferencePath(const char* name);
};

void NiSearchPath::SetReferencePath(const char* pcReferencePath)
{
    if (pcReferencePath != nullptr && *pcReferencePath != 0)
    {
        uint8_t kSearchPath[0x410];
        NiFilename_ctor(kSearchPath);
        imp_strcpy_s((char*)kSearchPath + 0x203, 0x100, "");
        imp_strcpy_s((char*)kSearchPath + 0x103, 0x100, "");
        NiFilename_GetFullPath(kSearchPath, m_acReferencePath, 0x104);
        NiPath_Standardize(m_acReferencePath);
    }
    else
    {
        m_acReferencePath[0] = 0;
    }
}
}   // namespace ns_NiSearchPath_SetReferencePath

// @f4 0x141b3feb0  gamebryo/corelibs/nisystem/NiSearchPath.cpp:68
namespace ns_NiSearchPath_Reset {
// NiSearchPath_Reset: sets the 32-bit value at +0x08 to zero.
// src: PDB 1.10.155 (name); layout src: reasoned
struct NiSearchPath {
    uint64_t unk00;  // 00
    uint32_t m_uiNextPath;  // 08

    void NiSearchPath_Reset();
};

void NiSearchPath::NiSearchPath_Reset()
{
    m_uiNextPath = 0;
}
}   // namespace ns_NiSearchPath_Reset

// @f4 0x141b3fec0  gamebryo/corelibs/nisystem/NiSearchPath.cpp:73

extern char NiSearchPath_ms_acDefPath[];


void NiFilename_ctor(NiFilename*, const char*);
void NiFilename_GetFullPath(NiFilename*, char*, unsigned int);
void NiPath_Standardize(char*);

// NiSearchPath::GetNextSearchPath  // src: PDB 1.10.155
bool NiSearchPath::GetNextSearchPath(char* pcPath, unsigned int uiStringLen)
{
    NiFilename kFullPath;
    NiFilename inputURL;

    NiFilename_ctor(&kFullPath, m_acFilePath);

    unsigned int n = m_uiNextPath;
    switch (n)
    {
    case 0:
        break;
    case 1:
        strcpy_s(kFullPath.m_acDrive, 3, "");
        strcpy_s(kFullPath.m_acDir, 0x100, "");
        break;
    case 2:
        strcpy_s(kFullPath.m_acDrive, 3, "");
        strcpy_s(kFullPath.m_acDir, 0x100, m_acReferencePath);
        NiFilename_ctor(&inputURL, m_acFilePath);
        strcpy_s(kFullPath.m_acSubDir, 0x100, inputURL.m_acDir);
        break;
    case 3:
        strcpy_s(kFullPath.m_acDrive, 3, "");
        strcpy_s(kFullPath.m_acDir, 0x100, m_acReferencePath);
        strcpy_s(kFullPath.m_acSubDir, 0x100, "");
        break;
    case 4:
        if (NiSearchPath_ms_acDefPath[0] != 0)
        {
            strcpy_s(kFullPath.m_acDrive, 3, "");
            strcpy_s(kFullPath.m_acDir, 0x100, NiSearchPath_ms_acDefPath);
            break;
        }
    default:
        return false;
    }

    NiFilename_GetFullPath(&kFullPath, pcPath, uiStringLen);
    NiPath_Standardize(pcPath);
    ++m_uiNextPath;
    return true;
}


// @f4 0x141b40050
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (slot 0 of NiSearchPath's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiSearchPath* object, unsigned int flags)
{
    object->NiSearchPath::~NiSearchPath();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
