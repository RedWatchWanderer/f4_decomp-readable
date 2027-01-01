// Functions of Scaleform/kernel/SF_FileFILE in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <errno.h>
#include <stdio.h>
#include "layout/FILEFile.h"

// @f4 0x14241bfc0  Scaleform/kernel/SF_FileFILE.cpp:207
namespace ns_Scaleform_FILEFile_ctor_iobuf {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14241bfc0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_FILEFile_vftable[];
uint8_t* Scaleform_String_ctor_SF_String_2(uint8_t*);
void Scaleform_String_operator_assign_char(uint8_t*, uint8_t*);

struct Vol_0_uint32_t
{
    uint32_t volatile f;
};

layout::FILEFile* Scaleform_FILEFile_ctor(layout::FILEFile* self, uint64_t pfile, uint64_t pfileName, int closeFd)
{
    uint32_t v0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(reinterpret_cast<uint64_t>(self) + (uint64_t)0x10) - 0x10) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_0_uint32_t*)((uint8_t*)(uint8_t*)(reinterpret_cast<uint64_t>(self) + (uint64_t)0x10) - 0x8))->f = 1;
    *(uint64_t*)((uint8_t*)(uint8_t*)(reinterpret_cast<uint64_t>(self) + (uint64_t)0x10) - 0x10) = (uint64_t)Scaleform_FILEFile_vftable;
    Scaleform_String_ctor_SF_String_2((uint8_t*)(reinterpret_cast<uint64_t>(self) + (uint64_t)0x10));
    Scaleform_String_operator_assign_char((uint8_t*)(reinterpret_cast<uint64_t>(self) + (uint64_t)0x10), (uint8_t*)pfileName);
    self->Opened = true;
    self->OpenFlags = 3;
    if ((closeFd != 0)) {
        self->OpenFlags = 0x1003;
        v0 = closeFd;
    } else {
        v0 = 0;
    }
    self->fs = reinterpret_cast<_iobuf*>(pfile);
    self->LastOp = 0; self->ErrorCode = 0;
    return self;
}
}   // namespace ns_Scaleform_FILEFile_ctor_iobuf

// @f4 0x14241c0b0  Scaleform/kernel/SF_FileFILE.cpp:70
struct DriveErrorMode
{
    uint32_t Disabled;
    uint32_t OldMode;
};

DriveErrorMode* Scaleform_SysErrorModeDisabler_ctor(DriveErrorMode* state, const char* path)
{
    if (path != 0 && path[0] != 0 && path[1] == ':')
    {
        state->Disabled = 1;
        state->OldMode = SetErrorMode(1);
    }
    else
    {
        state->Disabled = 0;
    }
    return state;
}

// @f4 0x14241c100  Scaleform/kernel/SF_FileFILE.cpp:152
namespace ns_Scaleform_FILEFile_dtor {
// Class vftable, addressed directly (checker compares resolved addresses).
extern char Scaleform_FILEFile_vftable;

// Stand-ins (Q5 flagged until include/ has the classes).
struct RefCnt {
    void* unk00;
    long refc;          // +0x08
};

class MemoryHeap {
public:
    virtual void Slot0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Realloc();
    virtual void Free();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class FILEFile {
public:
    void* vtbl;         // +0x00
    void* unk08;        // +0x08
    uint64_t FileName;       // +0x10
    uint8_t Opened;        // +0x18

    void Scaleform_FILEFile_dtor();
};

extern void Scaleform_FILEFile_Close(FILEFile*);
extern void Scaleform_RefCountImplCore_dtor(FILEFile*);

void FILEFile::Scaleform_FILEFile_dtor()
{
    vtbl = &Scaleform_FILEFile_vftable;
    if (Opened) {
        Scaleform_FILEFile_Close(this);
    }
    uint64_t p = FileName & ~(uint64_t)3;
    if (_InterlockedDecrement(&((RefCnt*)p)->refc) == 0) {
        Scaleform_Memory_pGlobalHeap->Free();
    }
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace ns_Scaleform_FILEFile_dtor

// @f4 0x14241c170
namespace ns_Scaleform_FILEFile_scalar_deleting_dtor {
// The reference count block an intrusive pointer points at.  Original: Scaleform::FILEFile::scalar deleting destructor. src: reasoned name
struct RefCount {
    uint8_t m_pad00[8];
    long m_count;  // +0x08
};

// The engine allocator reached through its global instance.  src: reasoned name
class MemoryHeap {
public:
    virtual void Slot00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Realloc();
    virtual void Free(void* pointer);  // vtable slot 0x60

    uint8_t m_pad08[8];
};

// The destructed object.  src: reasoned name
struct Scaleform_FILEFile {
    void* m_vtbl;        // +0x00
    uint8_t m_pad08[8];
    uintptr_t FileName;     // +0x10
    uint8_t Opened;    // +0x18
};

// The derived vtable installed before the members are torn down.
// src: reasoned name
extern "C" uint8_t Scaleform_FILEFile_vftable[];
// The engine allocator singleton.  src: reasoned name
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Releases the object's optional resource.  src: reasoned name
extern "C" void Scaleform_FILEFile_Close(Scaleform_FILEFile* self);
// Runs the base class destructor.  src: reasoned name
extern "C" void Scaleform_RefCountImplCore_dtor(Scaleform_FILEFile* self);

// Tears the object down and optionally frees its storage.  src: reasoned name
void* DestroyObject(Scaleform_FILEFile* self, uint32_t flags)
{
    self->m_vtbl = Scaleform_FILEFile_vftable;

    if (self->Opened)
        Scaleform_FILEFile_Close(self);

    RefCount* ref = (RefCount*)(self->FileName & ~(uintptr_t)3);
    if (_InterlockedDecrement(&ref->m_count) == 0)
        Scaleform_Memory_pGlobalHeap->Free(ref);

    Scaleform_RefCountImplCore_dtor(self);

    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(self);

    return self;
}
}   // namespace ns_Scaleform_FILEFile_scalar_deleting_dtor

// @f4 0x14241c1e0  Scaleform/kernel/SF_FileFILE.cpp:427
namespace ns_Scaleform_FILEFile_BytesAvailable {
// _errno (direct CRT call, not through the import table)
int* errno_2();

class FILEFile
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int64_t GetPosition();      // +0x28
    virtual void v06();
    virtual int64_t GetEnd();           // +0x38

    int64_t Scaleform_FILEFile_BytesAvailable();

    char pad08[0x2c - 8];
    int32_t ErrorCode;                      // 0x2c
};

int64_t FILEFile::Scaleform_FILEFile_BytesAvailable()
{
    int64_t start = GetPosition();
    int64_t end = GetEnd();
    int code;
    if (start != -1 && end != -1)
    {
        code = 0;
        ErrorCode = code;
        return end - start;
    }
    if (*errno_2() == ENOENT)
        code = 0x1001;
    else if (*errno_2() == EACCES || *errno_2() == EPERM)
        code = 0x1002;
    else
        code = (*errno_2() == ENOSPC) + 0x1003;
    ErrorCode = code;
    return 0;
}
}   // namespace ns_Scaleform_FILEFile_BytesAvailable

// @f4 0x14241c290  Scaleform/kernel/SF_FileFILE.cpp:490
// src: PDB 1.10.155 name Scaleform::FILEFile::ChangeSize.
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20;
    unsigned int field28;
    unsigned int state;
};

// src: reasoned - assigns state 0x1003 and returns false.
bool Scaleform_FILEFile_ChangeSize(Record* record)
{
    record->state = 0x1003;
    return false;
}

// @f4 0x14241c2a0  Scaleform/kernel/SF_FileFILE.cpp:522
namespace ns_Scaleform_FILEFile_Close {
int fclose_2(FILE* file);
int* errno_2();

struct FILEFile {
    const void* dispatch;
    void* path;
    uint64_t FileName;
    bool Opened;
    FILE* fs;
    uint32_t OpenFlags;
    uint32_t ErrorCode;
};

static inline uint32_t CloseError()
{
    if (*errno_2() == ENOENT)
        return 0x1001;
    if (*errno_2() == EACCES || *errno_2() == EPERM)
        return 0x1002;
    return *errno_2() == ENOSPC ? 0x1004 : 0x1003;
}

bool Scaleform_FILEFile_Close(FILEFile* stream)
{
    if (fclose_2(stream->fs) != 0) {
        stream->ErrorCode = CloseError();
        return false;
    }

    stream->Opened = false;
    stream->fs = 0;
    stream->ErrorCode = 0;
    return true;
}
}   // namespace ns_Scaleform_FILEFile_Close

// @f4 0x14241c400  Scaleform/kernel/SF_FileFILE.cpp:610
namespace ns_Scaleform_FileFILEOpen_String {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14241c400 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_FILEFile_vftable[];
uint8_t* Scaleform_String_ctor_SF_String(uint8_t*, uint8_t*);
void Scaleform_FILEFile_init(uint8_t*);

struct Vol_0_uint64_t
{
    uint64_t volatile f;
};

uint8_t* Scaleform_FileFILEOpen(uint8_t* path, int32_t flags, int32_t mode)
{
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0x38, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        ((Vol_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)Scaleform_RefCountImplCore_vftable;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x8) = 1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)Scaleform_FILEFile_vftable;
        Scaleform_String_ctor_SF_String((uint8_t*)(r2 + (uint64_t)0x10), path);
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x28) = (uint32_t)flags;
        Scaleform_FILEFile_init((uint8_t*)r2);
        return (uint8_t*)r2;
    } else {
        return (uint8_t*)(uint64_t)0;
    }
}
}   // namespace ns_Scaleform_FileFILEOpen_String

// @f4 0x14241c490  Scaleform/kernel/SF_FileFILE.cpp:615
namespace ns_Scaleform_FileFILEOpen_iobuf {
// src: PC_PDB_2019 0x14241c490

class FileObject {
public:
    char m_pad[56];
};

class MemoryHeap {
public:
    virtual void Method0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Method9();
    virtual void* Alloc(unsigned long long size, unsigned int alignment);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_FILEFile_ctor(void* self, struct _iobuf* file, char const* path, int closeFd);

namespace Scaleform {
    class File;

    File* FileFILEOpen(struct _iobuf* file, char const* path, int closeFd) {
        void* memory = Scaleform_Memory_pGlobalHeap->Alloc(sizeof(FileObject), 0);
        if (memory)
            return static_cast<File*>(Scaleform_FILEFile_ctor(memory, file, path, closeFd));
        return 0;
    }
}
}   // namespace ns_Scaleform_FileFILEOpen_iobuf

// @f4 0x14241c500  Scaleform/kernel/SF_FileFILE.cpp:445
namespace ns_Scaleform_FILEFile_Flush {
uint64_t fflush_2(uint64_t);

bool Scaleform_FILEFile_Flush(layout::FILEFile* self)
{
    _iobuf* value1 = self->fs;
    const uint64_t callResult1 = fflush_2(reinterpret_cast<uint64_t>(value1));
    return static_cast<uint32_t>(callResult1) == 0;
}
}   // namespace ns_Scaleform_FILEFile_Flush

// @f4 0x14241c520  Scaleform/kernel/SF_FileFILE.cpp:359
namespace ns_Scaleform_FILEFile_GetErrorCode {
struct FILEFile
{
    int unk00;
    int unk04;
    int RefCount;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int OpenFlags;
    int ErrorCode;
};
int Scaleform_FILEFile_GetErrorCode(const FILEFile* record)
{
    return record->ErrorCode;
}
}   // namespace ns_Scaleform_FILEFile_GetErrorCode

// @f4 0x14241c530  Scaleform/kernel/SF_FileFILE.cpp:303
namespace ns_Scaleform_FILEFile_GetFilePath {
struct FILEFile;

struct FILEFile
{
	char pad00[0x10];
	unsigned __int64 FileName;
};

unsigned __int64 Scaleform_FILEFile_GetFilePath(FILEFile* apThis)
{

	return (apThis->FileName & 0xfffffffffffffffc) + 0xc;
}
}   // namespace ns_Scaleform_FILEFile_GetFilePath

// @f4 0x14241c610  Scaleform/kernel/SF_FileFILE.cpp:342
struct Interface {
    virtual int unk00() = 0;
    virtual int unk08() = 0;
    virtual int unk10() = 0;
    virtual int unk18() = 0;
    virtual int Tell() = 0;
    virtual int unk28() = 0;
    virtual int unk30() = 0;
    virtual int unk38() = 0;
    virtual int unk40() = 0;
    virtual int unk48() = 0;
    virtual int unk50() = 0;
    virtual int unk58() = 0;
    virtual int unk60() = 0;
    virtual int unk68() = 0;
    virtual int Seek(int a, int b) = 0;
};

int Scaleform_FILEFile_GetLength(Interface* self)
{
    int first = self->Tell();
    if (first >= 0)
    {
        self->Seek(0, 2);
        int second = self->Tell();
        self->Seek(first, 0);
        return second;
    }
    return -1;
}

// @f4 0x14241c680  Scaleform/kernel/SF_FileFILE.cpp:310
namespace Scaleform {
struct FILEFile {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t FileName;
    uint8_t Opened;
};
}

unsigned int Scaleform_FILEFile_IsValid(Scaleform::FILEFile* self) {
    return self->Opened;
}

// @f4 0x14241c690  Scaleform/kernel/SF_FileFILE.cpp:314
namespace ns_Scaleform_FILEFile_IsWritable {
class FILEFile;

class FILEFile
{

public:
	virtual void V0();
	virtual void V1();
	virtual bool IsValid();
	char pad08[0x20];
	unsigned char u28;
};

unsigned char Scaleform_FILEFile_IsWritable(FILEFile* apThis)
{
	unsigned char r0 = apThis->IsValid();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	if ((apThis->u28 & 2))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Scaleform_FILEFile_IsWritable

// @f4 0x14241c6c0  Scaleform/kernel/SF_FileFILE.cpp:354
namespace ns_Scaleform_FILEFile_LGetLength {
class FILEFile {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual int GetLength() = 0;
};

int64_t Scaleform_FILEFile_LGetLength(uint64_t self)
{
    const uint64_t callResult1 = reinterpret_cast<FILEFile*>(self)->GetLength();
    return static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)));
}
}   // namespace ns_Scaleform_FILEFile_LGetLength

// @f4 0x14241c6e0  Scaleform/kernel/SF_FileFILE.cpp:485
namespace ns_Scaleform_FILEFile_LSeek {
class FILEFile {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Seek() = 0;
};

int64_t Scaleform_FILEFile_LSeek(uint64_t self)
{
    const uint64_t callResult1 = reinterpret_cast<FILEFile*>(self)->Seek();
    return static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)));
}
}   // namespace ns_Scaleform_FILEFile_LSeek

// @f4 0x14241c700  Scaleform/kernel/SF_FileFILE.cpp:334
namespace ns_Scaleform_FILEFile_LTell {
extern "C" int ftell_2(void* stream);
extern "C" int* errno_2();

namespace Scaleform
{
class File
{
public:
    virtual ~File() {}
};

class String
{
public:
    uint8_t data[8];
};

class FILEFile : public File
{
public:
    String FileName;
    bool Opened;
    uint8_t pad19[7];
    uint8_t pad20[8];
    void* fs;
    int OpenFlags;
    int ErrorCode;
    int LastOp;

    virtual __int64 LTell();
};
}

// src: PC_PDB_2019 0x14241c700
__int64 Scaleform::FILEFile::LTell()
{
    __int64 result = ftell_2(fs);
    if (result < 0)
    {
        int errorCode;
        if (*errno_2() == 2)
        {
            errorCode = 0x1001;
        }
        else if (*errno_2() == 0xd || *errno_2() == 1)
        {
            errorCode = 0x1002;
        }
        else
        {
            errorCode = 0x1003 + (*errno_2() == 0x1c);
        }
        ErrorCode = errorCode;
    }
    return result;
}
}   // namespace ns_Scaleform_FILEFile_LTell

// @f4 0x14241c790  Scaleform/kernel/SF_FileFILE.cpp:382
void fflush_2(uint64_t);
uint64_t fread_2(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t errno_2();

uint64_t Scaleform_FILEFile_Read(layout::FILEFile* self,uint64_t pbuffer,int numBytes)

{
  uint64_t fread;
  int *destination2;
  int value3;

  if (1 < static_cast<uint32_t>(self->LastOp)) {
    fflush_2((uint64_t)(self->fs));
  }
  self->LastOp = 1;
  fread = fread_2((uint64_t)(pbuffer),(uint64_t)(1),(uint64_t)((int64_t)numBytes),(uint64_t)(self->fs));
  if ((int)fread < numBytes) {
    destination2 = (int *)errno_2();
    if (*destination2 == 2) {
      value3 = 0x1001;
    }
    else {
      destination2 = (int *)errno_2();
      if ((*destination2 == 0xd) || (destination2 = (int *)errno_2(), *destination2 == 1)) {
        value3 = 0x1002;
      }
      else {
        destination2 = (int *)errno_2();
        value3 = (*destination2 == 0x1c) + 0x1003;
      }
    }
    self->ErrorCode = value3;
    return fread & 0xffffffff;
  }
  return fread;
}

// @f4 0x14241c830  Scaleform/kernel/SF_FileFILE.cpp:48
namespace ns_Scaleform_SFerror {
uint64_t errno_2();

uint32_t Scaleform_SFerror()
{
    const uint64_t callResult41 = errno_2();
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(callResult41);
    if (!(value91 != 2)) {
        return 0x1001;
    } else {
        const uint64_t callResult241 = errno_2();
        const uint32_t value291 = *reinterpret_cast<const uint32_t*>(callResult241);
        if (!(value291 == 13)) {
            const uint64_t callResult341 = errno_2();
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(callResult341);
            if (!(value391 == 1)) {
                const uint64_t callResult441 = errno_2();
                const uint32_t value511 = *reinterpret_cast<const uint32_t*>(callResult441);
                return static_cast<uint32_t>(static_cast<uint8_t>(value511 == 0x1c) + 0x1003);
            } else {
                return 0x1002;
            }
        } else {
            return 0x1002;
        }
    }
}
}   // namespace ns_Scaleform_SFerror

// @f4 0x14241c880  Scaleform/kernel/SF_FileFILE.cpp:450
namespace ns_Scaleform_FILEFile_Seek {
int fseek_2(void* stream, int offset, int whence);

namespace Scaleform
{
class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();

    int RefCount;  // 0x08
};

class FILEFile : public File
{
public:
    // Moves the file position; returns the new position or -1 on failure.
    // src: PC_PDB_2019 0x14241c880
    virtual int Seek(int offset, int origin);

    char* FileName;  // 0x10, a Scaleform::String in the original layout
    bool Opened;     // 0x18
    char pad19[7];   // 0x19
    void* fs;        // 0x20, the C file handle
    int OpenFlags;   // 0x28
    int ErrorCode;   // 0x2c
    int LastOp;      // 0x30
};
}  // namespace Scaleform

int Scaleform::FILEFile::Seek(int offset, int origin)
{
    int whence = 0;
    switch (origin)
    {
    case 1:
        whence = 1;
        goto Seek;
    case 2:
        whence = 2;
        goto Seek;
    case 0:
        goto Tell;
    }
Tell:
    // An absolute seek to the current position needs no system call.
    if (offset == Tell())
        return Tell();
Seek:
    if (fseek_2(fs, offset, whence) != 0)
        return -1;
    return Tell();
}
}   // namespace ns_Scaleform_FILEFile_Seek

// @f4 0x14241c900  Scaleform/kernel/SF_FileFILE.cpp:411
// The object's vtable, addressed by the two slots the game calls.  src: reasoned name
struct ObjectVtable {
    void* pad00[5];
    int64_t (*LTell)(void* self);                              // +0x28
    void* pad30[9];
    int64_t (*LSeek)(void* self, int64_t arg, int64_t flag);  // +0x78
};

// The object whose two positions are compared.  src: reasoned name
struct PositionObject {
    ObjectVtable* vtable;   // +0x00
};

// Returns the distance between the two positions, or -1 when either is unknown.
int Scaleform_FILEFile_SkipBytes(PositionObject* self, int32_t arg)
{
    int64_t first = self->vtable->LTell(self);
    int64_t second = self->vtable->LSeek(self, arg, 1);

    if (first == -1 || second == -1)
        return -1;

    return (int)(second - first);
}

// @f4 0x14241c970  Scaleform/kernel/SF_FileFILE.cpp:326
namespace ns_Scaleform_FILEFile_Tell {
long ftell_2(FILE* file);
int* errno_2();

enum StreamError
{
    MissingFile = 0x1001,
    AccessDenied = 0x1002,
    IoError = 0x1003,
    OutOfSpace = 0x1004
};

struct FILEFile
{
    uint8_t streamState[0x20];
    FILE* fs;
    uint32_t OpenFlags;
    StreamError ErrorCode;

    long Scaleform_FILEFile_Tell();
};

inline StreamError CurrentStreamError()
{
    if (*errno_2() == ENOENT)
        return MissingFile;
    if (*errno_2() == EACCES || *errno_2() == EPERM)
        return AccessDenied;
    return *errno_2() == ENOSPC ? OutOfSpace : IoError;
}

long FILEFile::Scaleform_FILEFile_Tell()
{
    const long position = ftell_2(fs);
    if (position < 0)
        ErrorCode = CurrentStreamError();
    return position;
}
}   // namespace ns_Scaleform_FILEFile_Tell

// @f4 0x14241ca00  Scaleform/kernel/SF_FileFILE.cpp:365
void fflush_2(uint64_t);
uint64_t fwrite_2(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t errno_2();

uint64_t Scaleform_FILEFile_Write(layout::FILEFile* self,uint64_t pbuffer,int numBytes)

{
  uint64_t fwrite;
  int *destination2;
  int value3;

  if ((static_cast<uint32_t>(self->LastOp) & 0xfffffffd) != 0) {
    fflush_2((uint64_t)(self->fs));
  }
  self->LastOp = 2;
  fwrite = fwrite_2((uint64_t)(pbuffer),(uint64_t)(1),(uint64_t)((int64_t)numBytes),(uint64_t)(self->fs));
  if ((int)fwrite < numBytes) {
    destination2 = (int *)errno_2();
    if (*destination2 == 2) {
      value3 = 0x1001;
    }
    else {
      destination2 = (int *)errno_2();
      if ((*destination2 == 0xd) || (destination2 = (int *)errno_2(), *destination2 == 1)) {
        value3 = 0x1002;
      }
      else {
        destination2 = (int *)errno_2();
        value3 = (*destination2 == 0x1c) + 0x1003;
      }
    }
    self->ErrorCode = value3;
    return fwrite & 0xffffffff;
  }
  return fwrite;
}
