#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define CACHEDERRORMESSAGE_CHARPTR_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_IVirtualMachine.h"

int BSsprintf(char* apDest, unsigned __int64 auiDestSize, const char* apFormat, ...);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(unsigned int auiInitialSize, unsigned int auiInitialAllocSize)
        : BSScrapArrayAllocator(), BSTArrayBase()
    {
        unsigned int uiAlloc = (auiInitialAllocSize > auiInitialSize) ? auiInitialAllocSize : auiInitialSize;
        this->size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        if (InitialReserve(functor, uiAlloc, sizeof(T))) {
            if (auiInitialSize != 0) {
                this->size = auiInitialSize;
            }
        }
    }
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(this->data)[i]; }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    T* pObject;
    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
};

namespace BSStorageDefs {
    enum ErrorCode {
        kNone = 0
    };
    struct StreamBuffer {
        unsigned char pad00[0x10];
        unsigned char* pHead;
        template <class T>
        void Write(T aVal) {
            *reinterpret_cast<T*>(pHead) = aVal;
            pHead += sizeof(T);
        }
    };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiBytes, const void* apData);

    unsigned char pad08[0x08];
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    template <class T>
    inline BSStorageDefs::ErrorCode Write(T aVal) {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode err = PrepareStreamBuffer(sizeof(T));
            if (err != BSStorageDefs::kNone) {
                return err;
            }
            upStreamBuffer->Write(aVal);
            return BSStorageDefs::kNone;
        }
        return WriteBytes(sizeof(T), &aVal);
    }
};

namespace BSScript {

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void GetSize() const = 0;
    virtual void GetPosition() const = 0;
    virtual void Seek() const = 0;
    virtual void Read() const = 0;
    virtual void v5() const = 0;
    virtual void v6() const = 0;
    virtual void v7() const = 0;
    virtual unsigned __int64 GetSaveHandleForObject(const Object* apObj) const = 0;
};

class IStackCallbackSaveInterface {
public:
    virtual ~IStackCallbackSaveInterface();
    virtual bool SaveStackCallback(BSStorage& arkStorage, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback) const = 0;
};

class Variable {
public:
    unsigned char raw[0x10];
    bool WriteVariable(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface) const;
};

class StackFrame {
public:
    unsigned char pad00[0x08];
    StackFrame* pPreviousFrame;

    bool SaveFrame(
        BSStorage& arkStorage,
        const IVMSaveLoadInterface& akSaveLoadInterface,
        const IVirtualMachine& akVM,
        unsigned int auiStackID,
        unsigned int auiFrameIndex) const;
};

namespace Internal {
class CodeTasklet {
public:
    bool SaveTasklet(BSStorage& arkStorage);
};
}

class IMemoryPagePolicy;
class IProfilePolicy;

class Stack : public BSIntrusiveRefCounted {
public:
    enum State { kStateNone = 0 };
    enum FreezeState { kFreezeNone = 0 };
    enum StackType { kTypeNone = 0 };

    unsigned char pad04[0x04];
    IMemoryPagePolicy& rkPolicy;                                                            // 0x08
    IProfilePolicy* pProfilePolicy;                                                         // 0x10
    unsigned char kPages[0x40];                                                             // 0x18
    unsigned int uiFrames;                                                                  // 0x58
    unsigned int pad5c;
    StackFrame* pTop;                                                                       // 0x60
    State eState;                                                                           // 0x68
    FreezeState eFreezeState;                                                               // 0x6c
    Variable kReturnValue;                                                                  // 0x70
    unsigned int uiStackID;                                                                 // 0x80
    StackType eStackType;                                                                   // 0x84
    BSTSmartPointer<Internal::CodeTasklet, BSTSmartPointerIntrusiveRefCount> pOwningTasklet;// 0x88
    BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> kCallback;     // 0x90
    BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> kObjToUnbind;                 // 0x98
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> kNextStack;                    // 0xa0

    bool SaveStack(
        BSStorage& arkStorage,
        const IVMSaveLoadInterface& akSaveLoadInterface,
        const IVirtualMachine& akVM,
        const IStackCallbackSaveInterface& akStackCallbackSaveInterface) const;
};

bool Stack::SaveStack(
    BSStorage& arkStorage,
    const IVMSaveLoadInterface& akSaveLoadInterface,
    const IVirtualMachine& akVM,
    const IStackCallbackSaveInterface& akStackCallbackSaveInterface) const
{
    bool bretVal = (arkStorage.Write<unsigned char>(static_cast<unsigned char>(eState)) == BSStorageDefs::kNone)
                 && (arkStorage.Write<unsigned char>(static_cast<unsigned char>(eFreezeState)) == BSStorageDefs::kNone)
                 && kReturnValue.WriteVariable(arkStorage, akSaveLoadInterface);

    unsigned char ucflags = 0;
    if (kNextStack) {
        ucflags = 1;
    }
    if (pOwningTasklet) {
        ucflags |= 2;
    }

    bretVal = bretVal && (arkStorage.Write<unsigned char>(ucflags) == BSStorageDefs::kNone);
    bretVal = bretVal && (arkStorage.Write<unsigned char>(static_cast<unsigned char>(eStackType)) == BSStorageDefs::kNone);

    if (kNextStack) {
        bretVal = bretVal && (arkStorage.Write<unsigned int>(kNextStack->uiStackID) == BSStorageDefs::kNone);
    }

    bretVal = bretVal && akStackCallbackSaveInterface.SaveStackCallback(arkStorage, kCallback);
    bretVal = bretVal && (arkStorage.Write<unsigned __int64>(akSaveLoadInterface.GetSaveHandleForObject(kObjToUnbind.get())) == BSStorageDefs::kNone);
    bretVal = bretVal && (arkStorage.Write<unsigned int>(uiFrames) == BSStorageDefs::kNone);

    if (bretVal && uiFrames > 0) {
        BSScrapArray<StackFrame*> kframeArray(uiFrames, uiFrames);
        StackFrame* pcurFrame = pTop;
        unsigned int uiIdx = uiFrames - 1;
        while (pcurFrame && bretVal) {
            kframeArray[uiIdx] = pcurFrame;
            pcurFrame = pcurFrame->pPreviousFrame;
            if (uiIdx > 0) {
                --uiIdx;
            } else if (uiIdx == 0 && pcurFrame) {
                char serrorText[1024];
                BSsprintf(serrorText, sizeof(serrorText), "Internal stack frame count doesn't match actual frame count (internal count too small) in stack %u", uiStackID);
                akVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
                bretVal = false;
            }
        }
        if (bretVal && uiIdx != 0) {
            char serrorText[1024];
            BSsprintf(serrorText, sizeof(serrorText), "Internal stack frame count doesn't match actual frame count (internal count too big) in stack %u", uiStackID);
            akVM.PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
            bretVal = false;
        }
        for (unsigned int i = 0; i < kframeArray.size && bretVal; ++i) {
            bretVal = static_cast<StackFrame**>(kframeArray.data)[i]->SaveFrame(arkStorage, akSaveLoadInterface, akVM, uiStackID, i);
        }
    }

    if (bretVal && pOwningTasklet) {
        bretVal = pOwningTasklet->SaveTasklet(arkStorage);
    }

    return bretVal;
}

} // namespace BSScript
