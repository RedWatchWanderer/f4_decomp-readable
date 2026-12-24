// Functions of game/misc/MemoryManagerFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140d551c0
namespace ns_MemoryManagerFile_ctor {
void BSSystemFile_ctor_BSSystemFile(char*, char*, uint32_t, uint32_t, uint8_t, uint64_t, uint8_t);
extern char MemoryManagerFile_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MemoryManagerFile_ctor(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg0) = MemoryManagerFile_vftable;
    uint32_t value1 = 2 - 1;
    BSSystemFile_ctor_BSSystemFile((arg0 + 0x8), arg1, value1, 2, 0x0, 0x0, 0x0);
    return arg0;
}
}   // namespace ns_MemoryManagerFile_ctor

// @f4 0x140d55210
namespace ns_MemoryManagerFile_dtor {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* MemoryManagerFile_vftable[];
void BSSystemFile_dtor(void* apThis);
void IMemoryManagerFile_dtor(Object* apThis);

void MemoryManagerFile_dtor(Object* apThis)
{
	apThis->pVtable = MemoryManagerFile_vftable;
	BSSystemFile_dtor(&apThis->k8);
	IMemoryManagerFile_dtor(apThis);
}
}   // namespace ns_MemoryManagerFile_dtor

// @f4 0x140d55240
namespace ns_MemoryManagerFile_Read {
uint32_t BSSystemFile_DoRead(char*, char*, char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Read(char* arg0, char* arg1, char* arg2)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoRead((arg0 + 0x8), arg1, arg2, &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace ns_MemoryManagerFile_Read

// @f4 0x140d55270
namespace ns_MemoryManagerFile_Write {
uint32_t BSSystemFile_DoWrite(char*, char*, char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Write(char* arg0, char* arg1, char* arg2)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoWrite((arg0 + 0x8), arg1, arg2, &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace ns_MemoryManagerFile_Write

// @f4 0x140d552a0
namespace ns_MemoryManagerFile_Size {
uint32_t BSSystemFile_DoGetSize(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Size(char* arg0)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoGetSize((arg0 + 0x8), &out1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}
}   // namespace ns_MemoryManagerFile_Size

// @f4 0x140d552d0
namespace ns_MemoryManagerFile_Seek {
extern "C" int BSSystemFile_DoSeek(void* field, int64_t offset, uint32_t zero, void* out);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[8];
    uint32_t m_uFlags;  // 0x08
};

// src: reasoned name — seeks and keeps the high flag bit.
void MemoryManagerFile_Seek(Self* self, int32_t offset)
{
    int64_t newPosition;
    int result = BSSystemFile_DoSeek(&self->m_uFlags, offset, 0, &newPosition);
    self->m_uFlags = (self->m_uFlags & 0x80000000) | result;
}
}   // namespace ns_MemoryManagerFile_Seek

// @f4 0x140d553e0
namespace ns_IMemoryManagerFile_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMemoryManagerFile_dtor(void*, int);

void* IMemoryManagerFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMemoryManagerFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IMemoryManagerFile_scalar_deleting_dtor

// @f4 0x140d55440
namespace ns_IMemoryManagerFileFactory_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMemoryManagerFileFactory_dtor(void*, int);

void* IMemoryManagerFileFactory_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMemoryManagerFileFactory_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IMemoryManagerFileFactory_scalar_deleting_dtor

// @f4 0x140d554a0
namespace ns_MemoryManagerFile_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* MemoryManagerFile_vftable[];
void BSSystemFile_dtor(void* apThis);
void IMemoryManagerFile_dtor(Object* apThis);

Object* MemoryManagerFile_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = MemoryManagerFile_vftable;
	BSSystemFile_dtor(&apThis->k8);
	IMemoryManagerFile_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MemoryManagerFile_scalar_deleting_dtor

// @f4 0x140d55510
namespace ns_MemoryManagerFileFactory_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* MemoryManagerFileFactory_vftable[];
void IMemoryManagerFileFactory_dtor(Object* apThis);

Object* MemoryManagerFileFactory_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = MemoryManagerFileFactory_vftable;
	IMemoryManagerFileFactory_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MemoryManagerFileFactory_scalar_deleting_dtor

// @f4 0x140d55570
namespace ns_MemoryManagerFileFactory_CloseSingletonFile {
// src: PC_PDB_2019 0x140d55570 = `anonymous namespace'::MemoryManagerFileFactory::CloseSingletonFile (facts: Mathisto). Kept as FUN_: the anonymous-namespace decorated name carries a per-file hash (?A0x89b154ec) that cannot be reproduced here.

struct Task {
    virtual void Execute(uint32_t flags);
};

struct TaskObject {
    uint8_t unk00[8];
    Task task;          // +0x08
    uint8_t unk10[0x10];
    long refCount;      // +0x20
};

bool MemoryManagerFileFactory_CloseSingletonFile(TaskObject* self, Task** out)
{
    bool closed = (*out == &self->task) && (_InterlockedCompareExchange(&self->refCount, 0, 1) == 1);
    if (closed) {
        _mm_mfence();
        (*out)->Execute(0);
        *out = 0;
    }
    return closed;
}
}   // namespace ns_MemoryManagerFileFactory_CloseSingletonFile

// @f4 0x140d556a0
namespace ns_MemoryManagerFileFactory_OpenSingletonFile {
struct FileHandle;
void BSSystemFile_ctor_BSSystemFile(FileHandle* handle, const char* path, uint32_t mode, uint32_t share, bool flag0, void* extra,
                   bool flag1) throw();

// The open file behind a memory manager file; set up by the engine's own code.
struct FileHandle {
    FileHandle(const char* path) throw() { BSSystemFile_ctor_BSSystemFile(this, path, 1, 2, false, 0, false); }

    uint64_t storage[2];
};

// A file the memory manager writes its reports to.  src: RTTI
class MemoryManagerFile {
public:
    MemoryManagerFile(const char* path) throw() : handle(path) {}

    virtual void Unk00() throw();

    FileHandle handle;
};

// A flag that one user at a time can claim.
struct ClaimFlag {
    bool TryClaim() throw()
    {
        bool claimed = _InterlockedCompareExchange(&state, 1, 0) == 0;
        if (claimed) {
            _mm_mfence();
        }
        return claimed;
    }

    long state;
};

// Hands out the one memory manager file it has room for.
struct MemoryManagerFileFactory {
    bool OpenSingletonFile(const char* path, MemoryManagerFile** file) throw();

    uint64_t unk00;
    uint64_t storage[3];
    ClaimFlag inUse;
};

// Opens the file in the factory's own storage when it is not in use yet; false when it is.
bool MemoryManagerFileFactory::OpenSingletonFile(const char* path, MemoryManagerFile** file) throw()
{
    bool claimed = inUse.TryClaim();
    if (claimed) {
        *file = new (storage) MemoryManagerFile(path);
    }
    return claimed;
}
}   // namespace ns_MemoryManagerFileFactory_OpenSingletonFile

// @f4 0x142aa3710
namespace ns_init_theFactory {
extern unsigned char theFactory[];
extern void* BSTSingletonExplicit_IMemoryManagerFileFactory_QinstancePtr_pInstanceS;
void atexit_atonexit(void (*)());
void atexit_theFactory();

void init_theFactory()
{
    BSTSingletonExplicit_IMemoryManagerFileFactory_QinstancePtr_pInstanceS = theFactory;
    atexit_atonexit(atexit_theFactory);
}
}   // namespace ns_init_theFactory

// @f4 0x142bdc3b0
namespace ns_atexit_theFactory {
class FileFactory;
// The destructor of the base class, still without a name in the symbol map.
void IMemoryManagerFileFactory_dtor(FileFactory* factory);

namespace {
class MemoryManagerFileFactory
{
public:
    virtual ~MemoryManagerFileFactory() { IMemoryManagerFileFactory_dtor(reinterpret_cast<FileFactory*>(this)); }
};
}
extern uint64_t theFactory;

// Exit-time destructor of the global file factory of the memory manager.
void atexit_theFactory()
{
    reinterpret_cast<MemoryManagerFileFactory&>(theFactory).MemoryManagerFileFactory::~MemoryManagerFileFactory();
}
}   // namespace ns_atexit_theFactory
