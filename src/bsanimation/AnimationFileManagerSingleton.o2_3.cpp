// Functions of bsanimation/AnimationFileManagerSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"

// @f4 0x1416a6a90
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AnimationFileManagerSingleton_IsLoading {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSAnimationGraphManager;

// src: PC_PDB_2019 (layout)
template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);                                              // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);                                              // BSReadWriteLock::UnlockRead

// One queued or loading animation file (40 bytes); only what this function needs.
struct AnimationFileRequest {
    void* pUnknown00;                     // 0x00
    BSFixedString kFilename;              // 0x08
    void* pUnknown10;                     // 0x10
    void* pUnknown18;                     // 0x18
    BSAnimationGraphManager* pManager;    // 0x20
};

extern BSReadWriteLock LoadedIdleLock_2;                                                    // the queues' lock
extern BSTArray<AnimationFileRequest, BSTArrayHeapAllocator> LoadingQueue;               // the requests being loaded
extern BSTArray<AnimationFileRequest, BSTArrayHeapAllocator> WaitingForEventSendAS;               // the current request of each manager

class IAnimationClipLoaderSingleton {
public:
    virtual ~IAnimationClipLoaderSingleton();
};

// src: PC_PDB_2019 (class key and bases); only what this function needs
class AnimationFileManagerSingleton : public IAnimationClipLoaderSingleton {
public:
    bool IsLoading(const BSFixedString& arAnimationFilename,
                   const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspManager) const;
};

// Whether the manager's current request is for the file.
inline bool IsCurrentRequest(const BSFixedString& arFilename, BSAnimationGraphManager* apManager)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < WaitingForEventSendAS.size && uiIndex == 0xFFFFFFFF; ++i) {
        if (static_cast<AnimationFileRequest*>(WaitingForEventSendAS.QBuffer())[i].pManager == apManager)
            uiIndex = i;
    }
    return uiIndex != 0xFFFFFFFF && static_cast<AnimationFileRequest*>(WaitingForEventSendAS.QBuffer())[uiIndex].kFilename.pData == arFilename.pData;
}

// Whether a request for the file and manager is being loaded.
inline bool IsRequestLoading(const BSFixedString& arFilename, BSAnimationGraphManager* apManager)
{
    bool bFound = false;
    for (unsigned int i = 0; !bFound && i < LoadingQueue.size; ++i) {
        const AnimationFileRequest& rRequest = static_cast<AnimationFileRequest*>(LoadingQueue.QBuffer())[i];
        bFound = rRequest.pManager == apManager && rRequest.kFilename.pData == arFilename.pData;
    }
    return bFound;
}

// src: PC_PDB_2019 0x1416a6a90
bool AnimationFileManagerSingleton::IsLoading(const BSFixedString& arAnimationFilename,
                                              const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspManager) const
{
    BSReadWriteLock_LockForRead(&LoadedIdleLock_2);
    bool bLoading = IsCurrentRequest(arAnimationFilename, aspManager.pPtr) || IsRequestLoading(arAnimationFilename, aspManager.pPtr);
    BSReadWriteLock_UnlockRead(&LoadedIdleLock_2);
    return bLoading;
}
}   // namespace ns_AnimationFileManagerSingleton_IsLoading
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
