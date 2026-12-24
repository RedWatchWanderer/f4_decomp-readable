// Functions of bssystem/BSBTar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <memory>

// @f4 0x141b616d0
namespace ns_BTar_SourceFile_ctor_BSFixedString {
void BSFixedString_ctor_BSFixedString(void* object, void* source);

struct Pair {
    char first[8];   // 00
    char second[8];  // 08
};

// src: reasoned; copies the source into both halves (BSFixedString_ctor_BSFixedString) and returns the pair. Name unknown.
Pair* BTar_SourceFile_ctor_BSFixedString(Pair* pair, void* source)
{
    BSFixedString_ctor_BSFixedString(pair, source);
    BSFixedString_ctor_BSFixedString(pair->second, source);
    return pair;
}
}   // namespace ns_BTar_SourceFile_ctor_BSFixedString

// @f4 0x141b61710
namespace ns_BTar_SourceFile_ctor_BSFixedString_BSFixedString {
void BSFixedString_ctor_BSFixedString(NiObject* object1, NiObject* object2);

NiObject* BTar_SourceFile_ctor_BSFixedString_BSFixedString(NiObject* object1, NiObject* object2, NiObject* object3)
{
    BSFixedString_ctor_BSFixedString(object1, object2);
    BSFixedString_ctor_BSFixedString(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}
}   // namespace ns_BTar_SourceFile_ctor_BSFixedString_BSFixedString

// @f4 0x141b61750
namespace ns_BTar_CalculateSize {
// src: PC_PDB_2019 0x141b61750
namespace BTar {
struct SourceFile {
    uint64_t first;
    uint64_t second;
};
struct FileArray : BSTArrayHeapAllocator, BSTArrayBase {
};
}  // namespace BTar

uint64_t CalculateFileSize(const BTar::SourceFile* file);

namespace BTar {

unsigned __int64 CalculateSize(const FileArray& aFiles) {
    unsigned __int64 total = 8;
    const SourceFile* end = nullptr;
    const SourceFile* begin = nullptr;
    if (aFiles.size != 0) {
        begin = static_cast<const SourceFile*>(aFiles.data);
        end = begin + aFiles.size;
    }
    for (const SourceFile* p = begin; p != end; ++p) {
        total += CalculateFileSize(p);
    }
    return total;
}

}  // namespace BTar
}   // namespace ns_BTar_CalculateSize

// @f4 0x141b617b0
namespace ns_BTar_Create {
namespace BSStorageDefs {
    enum ErrorCode { NONE, FAILED, NOTSUPPORTED };
    enum SeekMode { BEGIN, CUR, END };

    class StreamBuffer {
    public:
        uint64_t Capacity;
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned char* pHead;
    };
}

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
            if (error != BSStorageDefs::NONE)
                return error;
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
            memcpy(buffer->pHead, &value, sizeof(T));
            buffer->pHead += sizeof(T);
            return BSStorageDefs::NONE;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return !size ? nullptr : static_cast<const T*>(this->data); }
    const T* end() const { return !size ? nullptr : static_cast<const T*>(this->data) + size; }
};

namespace BTar {
    enum Result { SUCCESS, BAD_HEADER, NO_FILES, CANT_READ, CANT_CREATE_DEST_DIR, CANT_CREATE_FILE, FILE_WRITE_FAIL };
    class SourceFile {
    public:
        BSFixedString FileOnDisk;
        BSFixedString TarName;
    };
}

BTar::Result WriteFile_BSStorage_BTar_SourceFile(BSStorage& destination, const BTar::SourceFile& file);

namespace BTar {
    // src: PC_PDB_2019 0x141b617b0
    Result Create(BSStorage& arDestination, const BSTArray<SourceFile, BSTArrayHeapAllocator>& aFiles)
    {
        Result result = aFiles.size > UINT16_MAX ? BAD_HEADER : SUCCESS;
        if (result == SUCCESS && arDestination.Write<uint32_t>(0x52415442))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS && arDestination.Write<uint16_t>(1))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS && arDestination.Write<uint16_t>(static_cast<uint16_t>(aFiles.size)))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS) {
            for (const SourceFile& file : aFiles) {
                result = WriteFile_BSStorage_BTar_SourceFile(arDestination, file);
                if (result != SUCCESS)
                    break;
            }
        }
        return result;
    }
}
}   // namespace ns_BTar_Create

// @f4 0x141b61e90
namespace ns_WriteFile {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

struct BSFixedString_141b61e90
{
    uint64_t data;
};

struct BTar_SourceFile
{
    BSFixedString_141b61e90 FileOnDisk;
    BSFixedString_141b61e90 TarName;
};

struct BSSystemFileStorage
{
    uint64_t pad00[8];
};

struct BSStorageDefs_StreamBuffer
{
    uint64_t pad00[2];
    uint64_t* writePos;
};

typedef uint32_t (*BSStorageWriteFn)(void*, uint64_t, const void*);

struct BSStorage
{
    BSStorageWriteFn* vtable;
    uint64_t pad08;
    BSStorageDefs_StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    uint8_t pad19[7];
};

const char* BSFixedString_QString(const BSFixedString_141b61e90* str);
uint32_t BSStorage_WriteString(BSStorage* storage, const char* text, bool flush);
uint32_t BSStorage_PrepareStreamBuffer(BSStorage* storage, uint64_t size);
void BSSystemFileStorage_ctor(BSSystemFileStorage* file, const char* path, uint32_t flags, uint32_t mode);
bool BSSystemFileStorage_IsGood(const BSSystemFileStorage* file);
uint64_t BSSystemFileStorage_GetSize(const BSSystemFileStorage* file);
uint32_t BSSystemFileStorage_Read(BSSystemFileStorage* file, uint64_t size, const void* buffer);
void BSSystemFileStorage_dtor(BSSystemFileStorage* file);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* buffer, bool aligned);

namespace
{
// src: PC_PDB_2019 0x141b61e90
uint32_t WriteFile(BSStorage& aBTarFile, const BTar_SourceFile& aFile)
{
    BSSystemFileStorage fileToTar;
    uint64_t fileSize;
    uint32_t error;
    struct { uint8_t* p; } buffer;
    uint64_t chunk;

    BSSystemFileStorage_ctor(&fileToTar, BSFixedString_QString(&aFile.FileOnDisk), 0, 0);
    fileSize = BSSystemFileStorage_IsGood(&fileToTar) ? BSSystemFileStorage_GetSize(&fileToTar) : 0;
    error = BSStorage_WriteString(&aBTarFile, BSFixedString_QString(&aFile.TarName), true) != 0 ? 6 : 0;

    if (error == 0)
    {
        uint64_t value = fileSize;
        uint32_t status;
        if (aBTarFile.UseStreamBuffer != false && aBTarFile.upStreamBuffer != 0)
        {
            status = BSStorage_PrepareStreamBuffer(&aBTarFile, 8);
            if (status == 0)
            {
                BSStorageDefs_StreamBuffer* streamBuffer = aBTarFile.upStreamBuffer;
                *streamBuffer->writePos = value;
                streamBuffer->writePos += 1;
            }
        }
        else
        {
            status = aBTarFile.vtable[5](&aBTarFile, 8, &value);
        }
        if (status != 0)
            error = 6;
    }

    if (fileSize != 0 && error == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        buffer.p = (uint8_t*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa00000, 0, false);
        while (fileSize != 0 && error == 0)
        {
            chunk = 0xa00000;
            if (fileSize < chunk)
                chunk = fileSize;
            error = BSSystemFileStorage_Read(&fileToTar, chunk, buffer.p) != 0 ? 3 : 0;
            if (error == 0)
            {
                if (aBTarFile.vtable[5](&aBTarFile, chunk, buffer.p) != 0)
                    error = 6;
            }
            fileSize -= chunk;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, buffer.p, false);
    }

    BSSystemFileStorage_dtor(&fileToTar);
    return error;
}
}
}   // namespace ns_WriteFile
