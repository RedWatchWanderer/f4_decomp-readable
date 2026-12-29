// Functions of gamebryo/corelibs/nisystem/NiSearchPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <windows.h>
#include <stddef.h>

// @f4 0x141b3fd70
namespace ns_NiSearchPath_ctor {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	volatile unsigned char uc;
	char pad0d[0x103];
	volatile unsigned char u110;
};
extern void* NiSearchPath_vftable[];

Object* NiSearchPath_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = NiSearchPath_vftable;
	apThis->uc = 0;
	apThis->u110 = 0;
	return apThis;
}
}   // namespace ns_NiSearchPath_ctor

// @f4 0x141b3fda0
namespace ns_NiSearchPath_dtor {
// The destructor of NiSearchPath: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiSearchPath {
public:
    virtual ~NiSearchPath();
};

NiSearchPath::~NiSearchPath()
{
}
}   // namespace ns_NiSearchPath_dtor

// @f4 0x141b3fdc0
namespace ns_NiSearchPath_SetFilePath {
uint64_t NiPath_Standardize(uint64_t);

void NiSearchPath_SetFilePath(uint64_t self, uint64_t pcFilePath)
{
    if (!(pcFilePath == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(pcFilePath);
        if (!(value1 == 0)) {
            static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>(self + 0xc), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x103) + 0x1)), reinterpret_cast<const char*>(pcFilePath), static_cast<size_t>(0x103)));
            NiPath_Standardize(self + 0xc);
            return;
        }
        *reinterpret_cast<uint8_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint8_t*>(self + 0xc) = 0;
    return;
}
}   // namespace ns_NiSearchPath_SetFilePath

// @f4 0x141b3fe10
namespace ns_NiSearchPath_SetReferencePath {
extern int (__cdecl *imp_strcpy_s)(char* dst, uint64_t size, const char* src);

extern char str_empty;
void NiFilename_ctor(void*);
void NiFilename_GetFullPath(void*, void*, int);
void NiPath_Standardize(void*);

struct Object {
    uint8_t pad0[0x110];
    char path[0x104];
};

void NiSearchPath_SetReferencePath(Object* obj, const char* name)
{
    if (name != nullptr && *name != 0)
    {
        uint8_t buf[0x410];
        NiFilename_ctor(buf);
        imp_strcpy_s((char*)buf + 0x203, 0x100, &str_empty);
        imp_strcpy_s((char*)buf + 0x103, 0x100, &str_empty);
        NiFilename_GetFullPath(buf, obj->path, 0x104);
        NiPath_Standardize(obj->path);
    }
    else
    {
        obj->path[0] = 0;
    }
}
}   // namespace ns_NiSearchPath_SetReferencePath

// @f4 0x141b3feb0
namespace ns_NiSearchPath_Reset {
// NiSearchPath_Reset: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void NiSearchPath_Reset();
};

void Object::NiSearchPath_Reset()
{
    value = 0;
}
}   // namespace ns_NiSearchPath_Reset

// @f4 0x141b3fec0
namespace ns_NiSearchPath_GetNextSearchPath {
extern const char str_empty[];
extern char NiSearchPath_ms_acDefPath[];

// src: PDB 1.10.155
struct NiFilename
{
    char m_acDir[256];
    char m_acDrive[3];
    char m_acExt[256];
    char m_acFname[256];
    char m_acSubDir[256];
};

// src: PDB 1.10.155
struct NiSearchPath
{
    void* vftable;
    unsigned int m_uiNextPath;
    char m_acFilePath[260];
    char m_acReferencePath[260];
};

void NiFilename_ctor(NiFilename*, const char*);
void NiFilename_GetFullPath(NiFilename*, char*, unsigned int);
void NiPath_Standardize(char*);

// NiSearchPath::GetNextSearchPath  // src: PDB 1.10.155
bool NiSearchPath_GetNextSearchPath(NiSearchPath* pThis, char* pcPath, unsigned int uiStringLen)
{
    NiFilename kFullPath;
    NiFilename inputURL;

    NiFilename_ctor(&kFullPath, pThis->m_acFilePath);

    unsigned int n = pThis->m_uiNextPath;
    switch (n)
    {
    case 0:
        break;
    case 1:
        strcpy_s(kFullPath.m_acDrive, 3, str_empty);
        strcpy_s(kFullPath.m_acDir, 0x100, str_empty);
        break;
    case 2:
        strcpy_s(kFullPath.m_acDrive, 3, str_empty);
        strcpy_s(kFullPath.m_acDir, 0x100, pThis->m_acReferencePath);
        NiFilename_ctor(&inputURL, pThis->m_acFilePath);
        strcpy_s(kFullPath.m_acSubDir, 0x100, inputURL.m_acDir);
        break;
    case 3:
        strcpy_s(kFullPath.m_acDrive, 3, str_empty);
        strcpy_s(kFullPath.m_acDir, 0x100, pThis->m_acReferencePath);
        strcpy_s(kFullPath.m_acSubDir, 0x100, str_empty);
        break;
    case 4:
        if (NiSearchPath_ms_acDefPath[0] != 0)
        {
            strcpy_s(kFullPath.m_acDrive, 3, str_empty);
            strcpy_s(kFullPath.m_acDir, 0x100, NiSearchPath_ms_acDefPath);
            break;
        }
    default:
        return false;
    }

    NiFilename_GetFullPath(&kFullPath, pcPath, uiStringLen);
    NiPath_Standardize(pcPath);
    ++pThis->m_uiNextPath;
    return true;
}
}   // namespace ns_NiSearchPath_GetNextSearchPath

// @f4 0x141b40050
namespace ns_NiSearchPath_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiSearchPath@@)
class NiSearchPath {
public:
    virtual ~NiSearchPath() {}
};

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
}   // namespace ns_NiSearchPath_scalar_deleting_dtor
