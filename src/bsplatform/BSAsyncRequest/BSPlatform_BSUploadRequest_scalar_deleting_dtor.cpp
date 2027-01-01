#include "f4_common.h"
#include "MemoryManager.h"
#include <memory>
#include <functional>
#include "shared/BSStorage.h"

inline void __cdecl operator delete(void* apMemory) throw() { MemoryManager::Instance().Deallocate(apMemory, false); }
inline void __cdecl operator delete[](void* apMemory) throw() { MemoryManager::Instance().Deallocate(apMemory, false); }


namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK
    };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
        uint64_t uiUnk20;
        uint64_t uiUnk28;
        uint64_t uiUnk30;
        uint64_t uiUnk38;
    };

    template <class T_Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequest();

        T_Callback fCallback;  // 0x40
    };

    class BSUploadRequest : public BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >
    {
    public:
        void* BSPlatform_BSUploadRequest_scalar_deleting_dtor(unsigned int auiFlags);

        std::unique_ptr<BSStorage> upSource;               // 0x60
        unsigned __int64 uiUploadDataSize;                 // 0x68
        std::unique_ptr<unsigned char[]> upChunkBuffer;    // 0x70
        unsigned __int64 uiCurrentChunkSize;               // 0x78
        unsigned __int64 uiTotalChunks;                    // 0x80
        unsigned __int64 uiTotalBytesUploaded;             // 0x88
        unsigned __int64 uiTotalChunksUploaded;            // 0x90
    };
}

// src: PC_PDB_2019 0x1425e69d0
// Q14: BSPlatform::BSUploadRequest::`scalar deleting destructor' (compiler-generated), written by hand
void* BSPlatform::BSUploadRequest::BSPlatform_BSUploadRequest_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->BSUploadRequest::~BSUploadRequest();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
