// Functions of gamebryo/corelibs/nisystem/NiFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x141b405a0
namespace ns_NiFile_GetFile {
extern void (*NiFile_ms_pfnFileCreateFunc)(void);

void NiFile_GetFile(void)
{
    NiFile_ms_pfnFileCreateFunc();
    return;
}
}   // namespace ns_NiFile_GetFile

// @f4 0x141b405b0
namespace ns_NiFile_SetFileCreateFunc {
void NiFile_DefaultFileCreateFunc();

extern void (*NiFile_ms_pfnFileCreateFunc)();

// src: reasoned; installs the callback, or NiFile_DefaultFileCreateFunc when none is given. Name unknown.
void NiFile_SetFileCreateFunc(void (*callback)())
{
    if (!callback) {
        callback = NiFile_DefaultFileCreateFunc;
    }
    NiFile_ms_pfnFileCreateFunc = callback;
}
}   // namespace ns_NiFile_SetFileCreateFunc

// @f4 0x141b405d0
namespace ns_NiFile_Access {
extern void (*NiFile_ms_pfnFileAccessFunc)(void);

void NiFile_Access(void)
{
    NiFile_ms_pfnFileAccessFunc();
    return;
}
}   // namespace ns_NiFile_Access

// @f4 0x141b405e0
void NiFile_DefaultFileAccessFunc(); // the default handler
extern void (*NiFile_ms_pfnFileAccessFunc)(); // the installed handler

// Reasoned: installs a handler (the default one for NULL).
void NiFile_SetFileAccessFunc(void (*handler)())
{
    if (!handler)
        handler = NiFile_DefaultFileAccessFunc;
    NiFile_ms_pfnFileAccessFunc = handler;
}

// @f4 0x141b40600
namespace ns_NiFile_CreateDirectoryA {
extern void (*NiFile_ms_pfnCreateDirFunc)(void);

void NiFile_CreateDirectoryA(void)
{
    NiFile_ms_pfnCreateDirFunc();
    return;
}
}   // namespace ns_NiFile_CreateDirectoryA

// @f4 0x141b40610
namespace ns_NiFile_DirectoryExists {
extern void (*NiFile_ms_pfnDirExistsFunc)(void);

void NiFile_DirectoryExists(void)
{
    NiFile_ms_pfnDirExistsFunc();
    return;
}
}   // namespace ns_NiFile_DirectoryExists

// @f4 0x141b40620
namespace ns_NiFile_SetCreateDirectoryFunc {
extern "C" {
    extern void* NiFile_ms_pfnCreateDirFunc;
    extern void NiFile_DefaultCreateDirectoryFunc();
}

void NiFile_SetCreateDirectoryFunc(void* obj)
{
    void* result = obj;

    if (obj == nullptr)
    {
        result = NiFile_DefaultCreateDirectoryFunc;
    }

    NiFile_ms_pfnCreateDirFunc = result;
}
}   // namespace ns_NiFile_SetCreateDirectoryFunc

// @f4 0x141b40640
extern "C" {
    extern void* NiFile_ms_pfnDirExistsFunc;
    extern void NiFile_DefaultDirectoryExistsFunc();
}

void NiFile_SetDirectoryExistsFunc(void* obj)
{
    void* result = obj;

    if (obj == nullptr)
    {
        result = NiFile_DefaultDirectoryExistsFunc;
    }

    NiFile_ms_pfnDirExistsFunc = result;
}

// @f4 0x141b40660
namespace ns_NiFile_CreateDirectoryRecursive {
extern bool (*NiFile_ms_pfnDirExistsFunc)(const char*);
extern bool (*NiFile_ms_pfnCreateDirFunc)(const char*);
void NiPath_Standardize(char* path);
bool NiFile_CreateDirectoryRecursive(const char* path)
{
    if(NiFile_ms_pfnDirExistsFunc(path))return true;
    if(strlen(path)>0x104)return false;
    char buffer[0x104];
    strcpy_s(buffer,0x104,path);
    NiPath_Standardize(buffer);
    unsigned int start=0;
    if(buffer[1]==':')start=2;
    while(start<0x104 && (buffer[start]=='\\' || buffer[start]=='/'))++start;
    for(unsigned int i=start;i<0x104;++i)
    {
        char separator=buffer[i];
        if(separator=='/' || separator=='\\')
        {
            buffer[i]=0;
            if(!NiFile_ms_pfnDirExistsFunc(buffer))
                if(!NiFile_ms_pfnCreateDirFunc(buffer))return false;
            buffer[i]=separator;
        }
    }
    if(NiFile_ms_pfnDirExistsFunc(buffer) || NiFile_ms_pfnCreateDirFunc(buffer))return true;
    return false;
}
}   // namespace ns_NiFile_CreateDirectoryRecursive

// @f4 0x141b407b0
namespace ns_NiFile_operator_cast_bool {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint8_t unk4C;
};

unsigned int NiFile_operator_cast_bool(UnkObject* self) {
    return self->unk4C;
}
}   // namespace ns_NiFile_operator_cast_bool

// @f4 0x141b407c0
namespace ns_NiFile_Seek {
extern unsigned int NiFile_ms_iSeekCur;

class NiFile {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void* Slot07(void* value, unsigned int flags);
};

// src: reasoned; vtable slot 7 with the value and the global default flags. Name unknown.
void* NiFile_Seek(NiFile* target, void* value)
{
    return target->Slot07(value, NiFile_ms_iSeekCur);
}
}   // namespace ns_NiFile_Seek

// @f4 0x141b407e0
namespace ns_NiFile_GetBuffer {
struct NiFile {
    uint64_t unk00;
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t m_uiBufferAllocSize;
    uint64_t m_uiBufferReadSize;
    uint64_t m_uiPos;
    uint64_t m_uiCurrentFilePos;
    void* m_pBuffer;
    void* GetBuffer();
};

void* NiFile::GetBuffer() {
    return m_pBuffer;
}
}   // namespace ns_NiFile_GetBuffer

// @f4 0x141b407f0
namespace ns_NiFile_GetBufferInfo {
struct NiFile {
    void** vtable;
    uint8_t unk08[0x8];
    void* m_uiBufferAllocSize;
    void* m_uiBufferReadSize;
    void* m_uiPos;
    uint8_t unk28[0x8];
    void* m_pBuffer;
};

struct BufferInfo {
    void* pvBuffer;
    void* uiTotalSize;
    void* f10;
    void* f18;
    void* f20;
    void* uiStreamPos;
};

extern "C" void NiFile_GetBufferInfo(NiFile* self, BufferInfo* out)
{
    out->pvBuffer = self->m_pBuffer;
    void* result = reinterpret_cast<void*(*)(NiFile*)>(self->vtable[8])(self);
    out->uiTotalSize = result;
    out->f10 = self->m_uiBufferAllocSize;
    out->f18 = self->m_uiBufferReadSize;
    out->f20 = self->m_uiPos;
    out->uiStreamPos = reinterpret_cast<void*(*)(NiFile*)>(self->vtable[3])(self);
}
}   // namespace ns_NiFile_GetBufferInfo

// @f4 0x141b40850
namespace ns_NiFile_DefaultFileCreateFunc {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* NiFile_ctor_char(void* mem, void* src, uint32_t a, uint64_t b);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void* NiFile_DefaultFileCreateFunc(void* src, uint32_t a, uint32_t b)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (mem != nullptr) {
        return NiFile_ctor_char(mem, src, a, b);
    }
    return nullptr;
}
}   // namespace ns_NiFile_DefaultFileCreateFunc

// @f4 0x141b408e0
namespace ns_NiFile_DefaultFileAccessFunc {
void NiFile_ctor_char(void* file, const char* path, unsigned int mode, void* extra);
void NiFile_dtor(void* file);

// src: reasoned (NiFile: the open flag at +0x4c)
struct File {
    char data[0x4c];
    bool open;          // 4c
    char rest[3];
};

// src: reasoned; true when the path opens with the mode (constructs and destroys a NiFile). Name unknown.
bool NiFile_DefaultFileAccessFunc(const char* path, unsigned int mode)
{
    File file;
    NiFile_ctor_char(&file, path, mode, 0);
    bool open = file.open;
    NiFile_dtor(&file);
    return open;
}
}   // namespace ns_NiFile_DefaultFileAccessFunc
