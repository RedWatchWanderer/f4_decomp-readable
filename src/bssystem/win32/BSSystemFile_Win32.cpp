// Functions of bssystem/win32/BSSystemFile_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <windows.h>
#include <intrin.h>

// @f4 0x141b473a0
namespace ns_BSSystemFile_ctor_void {
// src: reasoned
struct Entry
{
    Entry();

    uint32_t count; // 0x00
    uint32_t unk04;
    int64_t  index; // 0x08, -1 when unset
};

// Constructor.
Entry::Entry() : count(1), index(-1)
{
}
}   // namespace ns_BSSystemFile_ctor_void

// @f4 0x141b473c0
namespace ns_BSSystemFile_ctor_BSSystemFile_Win32 {
extern "C" {
    void BSSystemFile_Invalidate(void* param_rdx);
}

struct TargetData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

struct SourceData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

TargetData* BSSystemFile_ctor_BSSystemFile_Win32(TargetData* self, SourceData* source) {
    self->unk_field_0 = source->unk_field_0;
    self->unk_field_8 = source->unk_field_8;
    BSSystemFile_Invalidate(source);
    return self;
}
}   // namespace ns_BSSystemFile_ctor_BSSystemFile_Win32

// @f4 0x141b473f0
namespace ns_BSSystemFile_ctor_BSSystemFile_Win32_2 {
extern "C" {
    void BSSystemFile_Invalidate(void* param_rdx);
}

struct TargetData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

struct SourceData {
    uint32_t unk_field_0;
    uint64_t unk_field_8;
};

TargetData* BSSystemFile_ctor_BSSystemFile_Win32_2(TargetData* self, SourceData* source) {
    self->unk_field_0 = source->unk_field_0;
    self->unk_field_8 = source->unk_field_8;
    BSSystemFile_Invalidate(source);
    return self;
}
}   // namespace ns_BSSystemFile_ctor_BSSystemFile_Win32_2

// @f4 0x141b47420
namespace ns_BSSystemFile_operator_assign_BSSystemFile_Win32 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void BSSystemFile_Invalidate(void* self);

struct Handle {
    uint32_t unk00;
    uint32_t pad04;
    void* handle;
};

extern "C" Handle* BSSystemFile_operator_assign_BSSystemFile_Win32(Handle* self, Handle* other)
{
    void* handle = self->handle;
    if (handle != reinterpret_cast<void*>(-1)) {
        CloseHandle(handle);
    }
    self->unk00 = other->unk00;
    self->handle = other->handle;
    BSSystemFile_Invalidate(other);
    return self;
}
}   // namespace ns_BSSystemFile_operator_assign_BSSystemFile_Win32

// @f4 0x141b47470
namespace ns_BSSystemFile_operator_assign_BSSystemFile_Win32_2 {
// Reasoned: swaps the contents with another (id, pointer); returns this.
struct BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle
{
    BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle* BSSystemFile_operator_assign_BSSystemFile_Win32_2(BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle* other);

    uint32_t id;    // 0x00
    void*    value; // 0x08
};

BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle* BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle::BSSystemFile_operator_assign_BSSystemFile_Win32_2(BSSystemFile_operator_assign_BSSystemFile_Win32_2_Handle* other)
{
    std::swap(id, other->id);
    std::swap(value, other->value);
    return this;
}
}   // namespace ns_BSSystemFile_operator_assign_BSSystemFile_Win32_2

// @f4 0x141b474a0
namespace ns_operator_eq_BSSystemFile_BSSystemFile {
// src: reasoned layout: a handle at +8
struct Handle {
    void* unk00;   // 00
    void* value;   // 08
};

// src: reasoned; true when both handles hold the same value. Name unknown.
bool operator_eq_BSSystemFile_BSSystemFile(const Handle* a, const Handle* b)
{
    return a->value == b->value;
}
}   // namespace ns_operator_eq_BSSystemFile_BSSystemFile

// @f4 0x141b474c0
namespace ns_BSSystemFile_DeleteFileA {
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* fileName);

// src: Windows import (DeleteFileA); 0 when the file was deleted, else error 6. Name unknown.
int BSSystemFile_DeleteFileA(const char* fileName)
{
    return DeleteFileA(fileName) ? 0 : 6;
}
}   // namespace ns_BSSystemFile_DeleteFileA

// @f4 0x141b474f0
namespace ns_BSSystemFile_CopyFileA {
extern "C" __declspec(dllimport) int __stdcall CopyFileA(const char* from, const char* to, int failIfExists);

// src: Windows import (CopyFileA); 0 when the file was copied, else error 6. Name unknown.
int BSSystemFile_CopyFileA(const char* from, const char* to, bool failIfExists)
{
    return CopyFileA(from, to, failIfExists) ? 0 : 6;
}
}   // namespace ns_BSSystemFile_CopyFileA

// @f4 0x141b47520
namespace ns_BSSystemFile_RenameFile {
extern unsigned char imp_DeleteFileA[];
extern unsigned char imp_MoveFileA[];
extern unsigned char imp_GetLastError[];
int BSTranslateFileError_u_long(int);

int BSSystemFile_RenameFile(__int64 a0, __int64 a1, unsigned char a2)
{
    int ret_p2;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1011;
    unsigned int v1020;
    unsigned int v1021;
    __int64 v1025;
    unsigned int v1030;
    unsigned int v1039;
    unsigned int v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1043;
    unsigned int v1048;
    unsigned int v1061;
    unsigned int v1070;
    unsigned int v1074;
    unsigned int v1080;
    int t10;
    v1004 = (unsigned int)((unsigned char)(a2));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    v1011 = (int)((int (*)(void))((__int64)(*(__int64*)imp_MoveFileA)))();
    if (v1011 != (unsigned int)0) {
        v1020 = (unsigned int)((unsigned int)0);
        v1021 = (unsigned int)(v1020);
        { ret_p2 = (int)((int)(v1021)); goto exit_p2; }
    }
    if ((unsigned char)(v1004) == (unsigned char)0) {
        v1025 = (__int64)(v1005);
        v1030 = (int)((int (*)(__int64))((__int64)(*(__int64*)imp_DeleteFileA)))((__int64)(v1025));
        v1039 = (unsigned int)((unsigned int)0);
        v1040 = (unsigned int)((int)6);
        v1041 = (unsigned int)((v1030 != (unsigned int)0) ? v1039 : v1040);
        if (v1041 == (unsigned int)0) {
            v1042 = (__int64)(v1005);
            v1043 = (__int64)(v1006);
            v1048 = (int)((int (*)(__int64, __int64))((__int64)(*(__int64*)imp_MoveFileA)))((__int64)(v1043), (__int64)(v1042));
            if (v1048 == (unsigned int)0) {
                v1061 = (int)((int (*)(void))((__int64)(*(__int64*)imp_GetLastError)))();
                v1070 = (unsigned int)(v1061);
                t10 = (int)BSTranslateFileError_u_long((int)((int)(v1070)));
                { ret_p2 = (int)(t10); goto exit_p2; }
            }
        }
        v1074 = (unsigned int)(v1041);
        { ret_p2 = (int)((int)(v1074)); goto exit_p2; }
    }
    v1080 = (unsigned int)((int)6);
    ret_p2 = (int)((int)(v1080));
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BSSystemFile_RenameFile

// @f4 0x141b475d0
namespace ns_BSSystemFile_SetTime {
struct FileTime {
    unsigned long lo;
    unsigned long hi;
};

struct OpenedFile {
    unsigned int status;
    void* handle;
};

extern "C" __declspec(dllimport) int __stdcall SetFileTime(void* file, const FileTime* created, const FileTime* accessed, const FileTime* written);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

void BSSystemFile_ctor_BSSystemFile(OpenedFile* out, const char* path, int create, int share, bool a, void* b, bool c);
void BSSystemFile_dtor(OpenedFile* file);
unsigned int BSTranslateFileError_u_long(unsigned long err);

unsigned int BSSystemFile_SetTime(const char* path, const FileTime* created, const FileTime* accessed, const FileTime* written)
{
    OpenedFile file;
    BSSystemFile_ctor_BSSystemFile(&file, path, 1, 0, false, 0, false);
    unsigned int result = file.status & 0x3fffffff;
    if (result == 0) {
        if (!SetFileTime(file.handle, created, accessed, written)) {
            result = BSTranslateFileError_u_long(GetLastError());
        }
    }
    BSSystemFile_dtor(&file);
    return result;
}
}   // namespace ns_BSSystemFile_SetTime

// @f4 0x141b47670
namespace ns_BSSystemFile_DoOpen {
class BSSystemFile
{
public:
    // enum value names are reasoned from the Win32 values DoOpen maps them to
    enum ErrorCode { kSuccess };
    enum AccessMode { kRead, kReadWrite, kWrite };
    enum OpenMode { kOpenExisting, kAppend, kCreateAlways, kTruncate, kCreateNew };
private:
    ErrorCode DoOpen(const char* apcPath, AccessMode aeAccessMode, OpenMode aeOpenMode,
                     unsigned __int64 auiInitialSizeHint);

    unsigned int uiFlags;
    void* hFile;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47670
BSSystemFile::ErrorCode BSSystemFile::DoOpen(const char* apcPath, AccessMode aeAccessMode,
                                             OpenMode aeOpenMode, unsigned __int64 auiInitialSizeHint)
{
    DWORD access = 0;
    DWORD disposition = 0;
    switch (aeAccessMode)
    {
    case kRead:      access = GENERIC_READ; break;
    case kReadWrite: access = GENERIC_READ | GENERIC_WRITE; break;
    case kWrite:     access = GENERIC_WRITE; break;
    }

    switch (aeOpenMode)
    {
    case kOpenExisting: disposition = OPEN_EXISTING; break;
    case kAppend:       disposition = OPEN_EXISTING; break;
    case kCreateAlways: disposition = CREATE_ALWAYS; break;
    case kTruncate:     disposition = TRUNCATE_EXISTING; break;
    case kCreateNew:    disposition = CREATE_NEW; break;
    }

    DWORD attributes = FILE_FLAG_SEQUENTIAL_SCAN;
    if (uiFlags & 0x80000000)
        attributes |= FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING;
    else if (uiFlags & 0x40000000)
        attributes |= FILE_FLAG_NO_BUFFERING;

    hFile = CreateFileA(apcPath, access, FILE_SHARE_READ, NULL, disposition, attributes, NULL);
    if (hFile == INVALID_HANDLE_VALUE && aeOpenMode == kAppend)
        hFile = CreateFileA(apcPath, access, FILE_SHARE_READ, NULL, CREATE_ALWAYS, attributes, NULL);

    ErrorCode result = hFile == INVALID_HANDLE_VALUE ? BSTranslateFileError(GetLastError()) : kSuccess;
    if (result == kSuccess && aeOpenMode == kAppend && !(uiFlags & 0x80000000))
    {
        LARGE_INTEGER position;
        position.QuadPart = 0;
        ErrorCode seekError = kSuccess;
        if (!SetFilePointerEx(hFile, position, &position, FILE_END))
            seekError = BSTranslateFileError(GetLastError());
        result = seekError;
    }
    return result;
}
}   // namespace ns_BSSystemFile_DoOpen

// @f4 0x141b477e0
namespace ns_BSSystemFile_DoRead {
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* file, void* buffer, uint32_t size, uint32_t* read, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError(void);

int BSTranslateFileError_u_long(uint32_t error);

struct File
{
	uint32_t flags;
	void* handle;
};

int BSSystemFile_DoRead(File* self, void* buffer, uint32_t size, uint64_t* bytesRead)
{
	int result = 6;
	*bytesRead = 0;
	if (!(self->flags & 0x80000000)) {
		uint32_t count = 0;
		if (!ReadFile(self->handle, buffer, size, &count, 0)) {
			result = BSTranslateFileError_u_long(GetLastError());
		} else {
			*bytesRead = count;
			result = 0;
		}
	}
	return result;
}
}   // namespace ns_BSSystemFile_DoRead

// @f4 0x141b47850
namespace ns_BSSystemFile_DoReadAt {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		BSSF_NONE = 0
	};

	unsigned int uiFlags;
	void* hFile;

private:
	ErrorCode DoReadAt(void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47850
BSSystemFile::ErrorCode BSSystemFile::DoReadAt(void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const
{
	DWORD dwBytesRead = 0;
	OVERLAPPED ol;
	ol.Offset = (DWORD)auiPos;
	ol.OffsetHigh = (DWORD)(auiPos >> 32);
	auiRead = 0;
	ol.hEvent = 0;
	ErrorCode eResult = BSSF_NONE;
	if (!ReadFile(hFile, apvBuffer, (DWORD)auiBytes, &dwBytesRead, &ol))
	{
		DWORD error = GetLastError();
		if (error == ERROR_IO_PENDING && GetOverlappedResult(hFile, &ol, &dwBytesRead, TRUE))
		{
			auiRead = dwBytesRead;
		}
		else
		{
			if (error == ERROR_IO_PENDING)
				error = GetLastError();
			if (error == ERROR_HANDLE_EOF)
				auiRead = dwBytesRead;
			else
				eResult = BSTranslateFileError(error);
		}
	}
	else
	{
		auiRead = dwBytesRead;
	}
	return eResult;
}
}   // namespace ns_BSSystemFile_DoReadAt

// @f4 0x141b47920
namespace ns_BSSystemFile_DoWrite {
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* file, const void* buffer, uint32_t size, uint32_t* written, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError(void);

class BSSystemFile
{
public:
	enum ErrorCode { kNone = 0, kUnknown = 6 };
	uint32_t flags;
	void* handle;
	ErrorCode DoWrite(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWrite) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long adwError);

// src: PC_PDB_2019 0x141b47920
BSSystemFile::ErrorCode BSSystemFile::DoWrite(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWrite) const
{
	ErrorCode result = kUnknown;
	auiWrite = 0;
	if (!(flags & 0x80000000)) {
		uint32_t count = 0;
		if (!WriteFile(handle, apvBuffer, (uint32_t)auiBytes, &count, 0)) {
			result = BSTranslateFileError(GetLastError());
		} else {
			auiWrite = count;
			result = kNone;
		}
	}
	return result;
}
}   // namespace ns_BSSystemFile_DoWrite

// @f4 0x141b47990
namespace ns_BSSystemFile_DoWriteAt {
class BSSystemFile
{
public:
	enum ErrorCode
	{
		BSSF_NONE = 0
	};

	unsigned int uiFlags;
	void* hFile;

private:
	ErrorCode DoWriteAt(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiWrite) const;
};

BSSystemFile::ErrorCode BSTranslateFileError(unsigned long error);

// src: PC_PDB_2019 0x141b47990
BSSystemFile::ErrorCode BSSystemFile::DoWriteAt(const void* apvBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiWrite) const
{
	OVERLAPPED ol;
	ol.Offset = (DWORD)auiPos;
	ol.OffsetHigh = (DWORD)(auiPos >> 32);
	DWORD dwBytesWrite = 0;
	auiWrite = 0;
	ol.hEvent = 0;
	ErrorCode eResult = BSSF_NONE;
	if (!WriteFile(hFile, apvBuffer, (DWORD)auiBytes, &dwBytesWrite, &ol))
	{
		DWORD error = GetLastError();
		if (error == ERROR_IO_PENDING && GetOverlappedResult(hFile, &ol, &dwBytesWrite, TRUE))
		{
			auiWrite = dwBytesWrite;
		}
		else
		{
			if (error == ERROR_IO_PENDING)
				error = GetLastError();
			eResult = BSTranslateFileError(error);
		}
	}
	else
	{
		auiWrite = dwBytesWrite;
	}
	return eResult;
}
}   // namespace ns_BSSystemFile_DoWriteAt

// @f4 0x141b47a60
namespace ns_BSSystemFile_DoSeek {
// A file stream: the high bit of the status word marks a closed stream, and the
// Windows file handle lives at offset 8.
struct FileStream {
    uint32_t status;
    uint32_t unk04;
    void* handle;
};

extern "C" __declspec(dllimport) int SetFilePointerEx(void* hFile, int64_t distance, int64_t* newPos, unsigned long method);
extern "C" __declspec(dllimport) unsigned long GetLastError();

int BSTranslateFileError_u_long(unsigned long error);

// Moves the stream's file position and reports the resulting offset.
// src: reasoned name from the routine's behaviour (SetFilePointerEx wrapper).
int BSSystemFile_DoSeek(FileStream* self, int64_t distance, unsigned long method, int64_t* outPos)
{
    if (!(self->status & 0x80000000u)) {
        int64_t newPos = 0;
        if (!SetFilePointerEx(self->handle, distance, &newPos, method))
            return BSTranslateFileError_u_long(GetLastError());

        *outPos = newPos;
        return 0;
    }
    return 6;
}
}   // namespace ns_BSSystemFile_DoSeek

// @f4 0x141b47ad0
namespace ns_BSSystemFile_DoSetEndOfFile {
extern "C" __declspec(dllimport) int __stdcall SetEndOfFile(void* file);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

int BSTranslateFileError_u_long(unsigned long error);

struct File {
    void* unk00;   // 00
    void* handle;  // 08
};

// src: Windows import (SetEndOfFile, GetLastError); 0 on success, else the translated error (BSTranslateFileError_u_long). Name unknown.
int BSSystemFile_DoSetEndOfFile(const File* file)
{
    if (SetEndOfFile(file->handle)) {
        return 0;
    }
    return BSTranslateFileError_u_long(GetLastError());
}
}   // namespace ns_BSSystemFile_DoSetEndOfFile

// @f4 0x141b47b00
namespace ns_BSSystemFile_DoGetSize {
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* handle, void* size);

struct File {
    uint64_t unk00;
    void* handle;
};

extern "C" int BSSystemFile_DoGetSize(File* self, uint64_t* outSize)
{
    int64_t size;
    if (GetFileSizeEx(self->handle, &size)) {
        *outSize = static_cast<uint64_t>(size);
        return 0;
    }
    *outSize = 0;
    return 6;
}
}   // namespace ns_BSSystemFile_DoGetSize

// @f4 0x141b47b50
namespace ns_BSSystemFile_DoFlush {
extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* file);

struct File {
    void* unk00;   // 00
    void* handle;  // 08
};

// src: Windows import (FlushFileBuffers); 0 when the buffers were flushed, else error 6. Name unknown.
int BSSystemFile_DoFlush(const File* file)
{
    return FlushFileBuffers(file->handle) ? 0 : 6;
}
}   // namespace ns_BSSystemFile_DoFlush

// @f4 0x141b47b80
namespace ns_BSSystemFile_DoReadAsync {
typedef unsigned long DWORD;
typedef void* HANDLE;

struct OverlappedOperation
{
    uintptr_t internal;
    uintptr_t internalHigh;
    DWORD Offset;
    DWORD OffsetHigh;
    HANDLE hEvent;
};

typedef void (__stdcall *ReadCompletion)(DWORD, DWORD, OverlappedOperation*);

extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall ReadFileEx(
    HANDLE file, void* buffer, DWORD bytes, OverlappedOperation* operation, ReadCompletion callback);

struct AsyncRead
{
    const void* dispatch;
    volatile int32_t status;
    DWORD issuingThread;
    OverlappedOperation operation;
};

struct AsyncFile
{
    uint32_t flags;
    HANDLE file;

    int32_t BSSystemFile_DoReadAsync(void* destination, size_t length, uint64_t offset, AsyncRead* request);
};

void __stdcall BSSystemFileIOCompletionRoutine(DWORD error, DWORD bytesRead, OverlappedOperation* operation);
int32_t BSTranslateFileError_u_long(DWORD error);

int32_t AsyncFile::BSSystemFile_DoReadAsync(void* destination, size_t length, uint64_t offset, AsyncRead* request)
{
    const uint32_t asyncFlag = 0x80000000;
    if (flags & asyncFlag)
    {
        request->operation.Offset = static_cast<DWORD>(offset);
        request->operation.hEvent = request;
        request->operation.OffsetHigh = static_cast<DWORD>(offset >> 32);
        request->issuingThread = GetCurrentThreadId();
        request->status = -1;

        if (!ReadFileEx(file, destination, static_cast<DWORD>(length), &request->operation, BSSystemFileIOCompletionRoutine))
        {
            const DWORD error = GetLastError();
            request->status = 0;
            const DWORD endOfFile = 38;
            if (error != endOfFile)
                return BSTranslateFileError_u_long(error);
        }
        return 0;
    }
    return 6;
}
}   // namespace ns_BSSystemFile_DoReadAsync

// @f4 0x141b47c40
namespace ns_BSSystemFile_DoWriteAsync {
// src: PDB 1.10.155
struct FileOverlapped {
    unsigned __int64 Internal;      // 0x00
    unsigned __int64 InternalHigh;  // 0x08
    unsigned long Offset;           // 0x10
    unsigned long OffsetHigh;       // 0x14
    void* hEvent;                   // 0x18
};

// src: PDB 1.10.155
struct BSSystemFile {
    unsigned int uiFlags;  // 0x00
    void* hFile;           // 0x08
};

// src: PDB 1.10.155
struct BSSystemFileAsyncFunctor {
    unsigned char pad0[8];            // 0x00
    unsigned int uiState;             // 0x08
    unsigned int RequestingThread;    // 0x0c
    FileOverlapped Data;              // 0x10
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);
extern "C" __declspec(dllimport) int __stdcall WriteFileEx(
    void* hFile,
    const void* lpBuffer,
    unsigned long nNumberOfBytesToWrite,
    void* lpOverlapped,
    void (__stdcall* lpCompletionRoutine)(unsigned long, unsigned long, void*));

extern "C" int BSTranslateFileError_u_long(unsigned long error);
extern "C" void __stdcall BSSystemFileIOCompletionRoutine(unsigned long, unsigned long, void*);

// BSSystemFile::DoWriteAsync  // src: PDB 1.10.155
int BSSystemFile_DoWriteAsync(BSSystemFile* pThis, const void* apvBuffer,
                  unsigned __int64 auiBytes, unsigned __int64 auiPos,
                  BSSystemFileAsyncFunctor* arFunctor)
{
    if ((pThis->uiFlags & 0x80000000u) != 0)
    {
        arFunctor->Data.Offset = (unsigned long)auiPos;
        arFunctor->Data.hEvent = arFunctor;
        arFunctor->Data.OffsetHigh = (unsigned long)(auiPos >> 32);
        arFunctor->RequestingThread = GetCurrentThreadId();

        if (!WriteFileEx(pThis->hFile, apvBuffer, (unsigned long)auiBytes,
                         &arFunctor->Data, BSSystemFileIOCompletionRoutine))
        {
            return BSTranslateFileError_u_long(GetLastError());
        }
        arFunctor->uiState = 0xFFFFFFFFu;
        return 0;
    }
    return 6;
}
}   // namespace ns_BSSystemFile_DoWriteAsync

// @f4 0x141b47cf0
namespace ns_BSSystemFile_DoGetInfo {
struct _FILETIME
{
	unsigned long dwLowDateTime;
	unsigned long dwHighDateTime;
};

union _LARGE_INTEGER
{
	struct
	{
		unsigned long LowPart;
		long HighPart;
	};
	__int64 QuadPart;
};

extern "C" __declspec(dllimport) int __stdcall GetFileTime(void* hFile, _FILETIME* lpCreationTime, _FILETIME* lpLastAccessTime, _FILETIME* lpLastWriteTime);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, _LARGE_INTEGER* lpFileSize);

class BSSystemFile
{
public:
	enum ErrorCode
	{
		kSuccess = 0,
		kGetInfoFailed = 6
	};

	struct Info
	{
		_FILETIME AccessTime;          // 00
		_FILETIME ModifyTime;          // 08
		_FILETIME CreateTime;          // 10
		unsigned __int64 uiFileSize;   // 18
	};

private:
	// Same steps as DoGetSize: the file size, or zero when the query fails.
	ErrorCode QueryFileSize(unsigned __int64& aruiSize) const
	{
		_LARGE_INTEGER size;
		if (GetFileSizeEx(hFile, &size))
		{
			aruiSize = size.QuadPart;
			return kSuccess;
		}
		aruiSize = 0;
		return kGetInfoFailed;
	}
	ErrorCode DoGetInfo(Info& arInfo) const;

	unsigned int uiFlags;   // 00
	void* hFile;            // 08
};

// src: PC_PDB_2019 0x141b47cf0
BSSystemFile::ErrorCode BSSystemFile::DoGetInfo(BSSystemFile::Info& arInfo) const
{
	if (GetFileTime(hFile, &arInfo.CreateTime, &arInfo.AccessTime, &arInfo.ModifyTime))
		return QueryFileSize(arInfo.uiFileSize);
	return kGetInfoFailed;
}
}   // namespace ns_BSSystemFile_DoGetInfo

// @f4 0x141b47d60
namespace ns_BSSystemFile_DoClose {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// src: reasoned layout: an OS handle at +8
struct File {
    void* unk00;   // 00
    void* handle;  // 08
};

// src: Windows import (CloseHandle); closes the file handle. Name unknown.
int BSSystemFile_DoClose(const File* file)
{
    return CloseHandle(file->handle);
}
}   // namespace ns_BSSystemFile_DoClose

// @f4 0x141b47d80
namespace ns_BSSystemFile_InvalidateFile {
// src: REASONED sets the field to the observed constant.
void SetQwordAt8ToFFFFFFFFFFFFFFFF(uint64_t* fields) {
    fields[1] = 0xffffffffffffffff;
}
}   // namespace ns_BSSystemFile_InvalidateFile

// @f4 0x141b47d90
namespace ns_BSSystemFileAsyncFunctor_ExecuteUserCB {
class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    unsigned int state;  // 08
};

// src: reasoned; vtable slot 1, then state 1. Name unknown.
void BSSystemFileAsyncFunctor_ExecuteUserCB(Object* object)
{
    object->Slot01();
    object->state = 1;
}
}   // namespace ns_BSSystemFileAsyncFunctor_ExecuteUserCB

// @f4 0x141b47dc0
namespace ns_BSSystemFileAsyncFunctor_Wait {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall SleepEx(unsigned long dwMilliseconds, int bAlertable);

// src: PC_PDB_2019 0x141b47dc0
struct SpinCount { unsigned int count; };

class BSSystemFileAsyncFunctor
{
public:
    virtual ~BSSystemFileAsyncFunctor();

    bool Wait(bool abBlock);

    volatile unsigned int uiState;
    unsigned int RequestingThread;
};

bool BSSystemFileAsyncFunctor::Wait(bool abBlock)
{
    bool result = uiState == 0;
    if (!result)
    {
        if (abBlock)
        {
            if (GetCurrentThreadId() == RequestingThread)
            {
                while (uiState != 1)
                    SleepEx(0xffffffff, 1);
                uiState = 0;
                return true;
            }
            SpinCount spins = { 0 };
            bool done;
            do
            {
                if (spins.count < 10000)
                {
                    ++spins.count;
                    Sleep(0);
                }
                else
                    Sleep(1);
                done = uiState == 1;
            } while (!done);
            uiState = 0;
            return done;
        }
        if (GetCurrentThreadId() == RequestingThread)
        {
            SleepEx(1, 1);
            if (uiState == 1)
            {
                uiState = 0;
                return true;
            }
        }
    }
    return result;
}
}   // namespace ns_BSSystemFileAsyncFunctor_Wait

// @f4 0x141b47ea0
namespace ns_BSSystemFileAsyncFunctor_Test {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x141b47ea0 (BSSystemFileAsyncFunctor, fields read only)
struct Functor {
    uint32_t pad00[2];                 // src: reasoned
    volatile uint32_t uiState;         // src: PC_PDB_2019 0x141b47ea0
    uint32_t RequestingThread;         // src: PC_PDB_2019 0x141b47ea0
    bool BSSystemFileAsyncFunctor_Test();
};

// src: PC_PDB_2019 0x141b47ea0 (BSSystemFileAsyncFunctor::Test)
bool Functor::BSSystemFileAsyncFunctor_Test() {
    bool bResult = (uiState == 0);
    if (!bResult) {
        if (GetCurrentThreadId() == RequestingThread && uiState == 1) {
            uiState = 0;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSSystemFileAsyncFunctor_Test

// @f4 0x141b47f00
namespace ns_BSSystemFileIOCompletionRoutine {
extern "C" uint32_t BSTranslateFileError_u_long(void* self);

struct Cls {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void BSSystemFileIOCompletionRoutine(Cls* self, uint32_t a2, Cls* a3)
{
    if (a3->ptr18 != nullptr) {
        uint32_t r = BSTranslateFileError_u_long(self);
        void* obj = a3->ptr18;
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[1]);
        fn(obj, r, a2);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 1;
    }
}
}   // namespace ns_BSSystemFileIOCompletionRoutine
