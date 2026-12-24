// Functions of game/savegame/buffers/BGSUnloadedFormBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140d0abd0
namespace ns_BGSUnloadedFormBuffer_FillLoadFormBuffer {
extern __declspec(thread) unsigned int etMemContextS_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~MemoryContext() { etMemContextS_2 = previous; }

private:
    unsigned int previous;
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* initFence);
};

enum SIZE_TYPE : unsigned int {};
unsigned int LoadGameSizeFromBuffer(char* source, unsigned int& size, SIZE_TYPE sizeType);

namespace BGSSaveLoadUtilities {
bool DecompressBuffer(void* source, unsigned int sourceSize, void* destination, unsigned int destinationSize,
    bool resetDictionary);
}

class ScrapHeap;

class BGSSaveLoadScrapBuffer {
public:
    unsigned char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiAllocationSize;
};

class BGSLoadGameBuffer {
public:
    void CopyBuffer(const char* source, unsigned int size);
    void SetBufferSize(unsigned int size);

    void* GetBuffer() { return Buffer.pBuffer; }

protected:
    virtual ~BGSLoadGameBuffer();
    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
public:
    void SetFormVersion(unsigned char version) { formVersion = version; }

private:
    unsigned char formState[0x23];
    unsigned char formVersion;
};

class BGSUnloadedFormBuffer {
    char* buffer;

public:
    void FillLoadFormBuffer(BGSLoadFormBuffer& loadBuffer);
};

// src: PC_PDB_2019 0x140d0abd0
void BGSUnloadedFormBuffer::FillLoadFormBuffer(BGSLoadFormBuffer& loadBuffer)
{
    const unsigned int saveLoadContext = 0x58;
    MemoryContext context(saveLoadContext);
    char* source = buffer;
    loadBuffer.SetFormVersion(static_cast<unsigned char>(source[1]));
    const SIZE_TYPE sizeType = static_cast<SIZE_TYPE>(static_cast<unsigned char>(source[0]) >> 6);
    source += 2;

    unsigned int storedSize = 0;
    source += LoadGameSizeFromBuffer(source, storedSize, sizeType);
    unsigned int expandedSize = 0;
    source += LoadGameSizeFromBuffer(source, expandedSize, sizeType);
    if (storedSize) {
        if (!expandedSize) {
            loadBuffer.CopyBuffer(source, storedSize);
        } else {
            loadBuffer.SetBufferSize(expandedSize);
            BGSSaveLoadUtilities::DecompressBuffer(source, storedSize, loadBuffer.GetBuffer(), expandedSize, false);
        }
    }

    char* allocation = buffer;
    MemoryManager::GetSingleton()->Deallocate(allocation, false);
    buffer = 0;
}
}   // namespace ns_BGSUnloadedFormBuffer_FillLoadFormBuffer

// @f4 0x140d0aef0
namespace ns_BGSUnloadedFormBuffer_CheckBuffer {
enum SIZE_TYPE
{
	SIZE_TYPE_BYTE = 0,
	SIZE_TYPE_SHORT = 1,
	SIZE_TYPE_INT = 2
};

unsigned int LoadGameSizeFromBuffer(char* apBuffer, unsigned int& arSize, SIZE_TYPE aeSizeType);

namespace BGSSaveLoadUtilities
{
	bool DecompressBuffer(void* apSource, unsigned int auiSourceSize, void* apDest, unsigned int auiDestSize, bool abErrorOnFailure);
}

namespace MemoryManager
{
	class AutoScrapBuffer
	{
	public:
		AutoScrapBuffer(unsigned __int64 aSize, unsigned __int64 aAlignment);
		~AutoScrapBuffer();

		void* GetPtr() const { return pData; }

		void* pData;
	};
}

class BGSUnloadedFormBuffer
{
public:
	bool CheckBuffer() const;

	char* pBuffer;
};

// src: PC_PDB_2019 0x140d0aef0
bool BGSUnloadedFormBuffer::CheckBuffer() const
{
	bool result = true;
	char* buffer = pBuffer;
	if (buffer)
	{
		// The first header byte holds the width of the size fields in its top two bits.
		const SIZE_TYPE sizeType = static_cast<SIZE_TYPE>(static_cast<unsigned char>(*buffer) >> 6);
		buffer += 2;
		unsigned int compressedSize = 0;
		unsigned int uncompressedSize = 0;
		buffer += LoadGameSizeFromBuffer(buffer, compressedSize, sizeType);
		buffer += LoadGameSizeFromBuffer(buffer, uncompressedSize, sizeType);
		if (uncompressedSize)
		{
			MemoryManager::AutoScrapBuffer scrap(uncompressedSize, 8);
			result = BGSSaveLoadUtilities::DecompressBuffer(buffer, compressedSize, scrap.GetPtr(), uncompressedSize, false);
		}
	}
	return result;
}
}   // namespace ns_BGSUnloadedFormBuffer_CheckBuffer
