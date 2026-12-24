// Functions of game/ai/RefrInteraction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140f1d0d0
namespace ns_RefrInteraction_BeginInteractionFinalize {
// src: PC_PDB_2019 0x140f1d0d0

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile long iWriterThread;  // 0x00
    volatile long iLockCount;     // 0x04
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;

    void* pHead;     // 0x00
    void* pTail;     // 0x08
    void* pFlags;    // 0x10
};

class ExtraDataList
{
public:
    void* pVtable;             // 0x00
    BaseExtraList BaseList;    // 0x08
    BSReadWriteLock ExtraRWLock;  // 0x20
};

class RefrInteraction
{
public:
    // Slot 0 is the deleting destructor; the flag 1 frees the memory.
    virtual void DeleteThis(unsigned int auiFlags);
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void OnBeginInteractionFinalize();  // +0x70

    static void BeginInteractionFinalize(class TESObjectREFR& arRef);

    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    volatile long uiRefCount;  // 0x08
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRefCount();
    }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectREFR
{
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arInteraction) const;

    char Padding[0x100];
    ExtraDataList* pExtraList;  // 0x100
};

void RefrInteraction::BeginInteractionFinalize(TESObjectREFR& arRef)
{
    ExtraDataList* pExtra = arRef.pExtraList;
    bool bHasInteraction;
    {
        BSAutoReadLock lock(&pExtra->ExtraRWLock);
        bHasInteraction = pExtra->BaseList.HasExtra(0xa9);
    }
    if (bHasInteraction)
    {
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spInteraction;
        if (arRef.GetInteraction(spInteraction))
            spInteraction->OnBeginInteractionFinalize();
    }
}
}   // namespace ns_RefrInteraction_BeginInteractionFinalize
