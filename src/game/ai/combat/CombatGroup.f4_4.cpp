// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x1410261a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatGroup_CheckSplitGroupForTarget {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class HandleManager;
class CombatGroup;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

class Actor : public TESForm, public BSHandleRefObject {
public:
    bool CanAttackActor(Actor* apTarget) throw();
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (arOther.m_pObject)
            arOther.m_pObject->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject) throw();
};

template <class T>
struct CombatHandlePtr {
    NiPointer<T> sp;
    T* pPtr;
    CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle) : sp(0)
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > h(ahHandle);
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, sp);
        pPtr = sp;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
};

class CombatMember {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    uint32_t uiUnknown04;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
};

class CombatTarget;

class BSAutoReadAndWriteLock {
public:
    BSAutoReadAndWriteLock(BSReadWriteLock& arLock) throw();
    ~BSAutoReadAndWriteLock() throw();

    BSReadWriteLock* pLock;
};

extern "C" void BSReadWriteLock_StartWriteLock(BSReadWriteLock* apLock) throw();

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase() throw();
    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int auiSize) const throw();
};

template <class A, class B>
struct BSTTuple {
    BSTTuple(A aFirst, B aSecond) : First(aFirst), Second(aSecond) {}
    A First;
    B Second;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[N];
        Page* pNext;
    };

public:
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() throw();

    void AllocatePage()
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = static_cast<Page*>(this->Allocate(sizeof(Page)));

        if (page) {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
            pCurr = page;
        } else {
            pCurr = 0;
        }
    }

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->items + N)) {
            AllocatePage();
            pCurrAddPos = reinterpret_cast<char*>(pCurr);
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        char* slot = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        ++Size;
        return slot;
    }

    template <class A, class B>
    unsigned int Add(A a, B b)
    {
        struct H { B s; } h = { b };
        new (Reserve()) T(a, h.s);
        return Size - 1;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSTTuple<Actor*, CombatMember*>, BSTObjectArenaScrapAlloc, 32> SplitMemberArena;

struct lambda_22b9f7265fb9ea6b6276507ee0e33a30 {
    Actor& arTarget;
};

extern "C" int CombatGroup_ForEachMemberT_lambda_22b9f726(CombatGroup* apGroup, const lambda_22b9f7265fb9ea6b6276507ee0e33a30& arFunctor, Actor* apExclude) throw();

class CombatGroup {
public:
    bool CheckSplitGroupForTarget(Actor& arTarget);
    CombatGroup* SplitGroup(const SplitMemberArena& arMembers) throw();

    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    uint64_t pad[29];
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410261a0
bool CombatGroup::CheckSplitGroupForTarget(Actor& arTarget)
{
    BSAutoReadAndWriteLock readAndWriteLock(Lock);
    uint32_t uiCount = MemberArray.size;
    Actor* pSplitActor = 0;
    int iSplitIndex = -1;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (pSplitActor)
            break;
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (spmember && !spmember->CanAttackActor(&arTarget))
            pSplitActor = spmember;
        else
            pSplitActor = 0;
        iSplitIndex = pSplitActor ? i : -1;
    }

    if (pSplitActor && uiCount > 1) {
        lambda_22b9f7265fb9ea6b6276507ee0e33a30 kCanAttack = { arTarget };
        if (CombatGroup_ForEachMemberT_lambda_22b9f726(this, kCanAttack, 0) == 0) {
            SplitMemberArena splitCombatMemberArena;
            splitCombatMemberArena.Add(pSplitActor, &MemberArray[iSplitIndex]);
            for (uint32_t i = iSplitIndex + 1; i < uiCount; ++i) {
                CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
                if (spmember && !spmember->CanAttackActor(&arTarget))
                    splitCombatMemberArena.Add(spmember.sp, &MemberArray[i]);
            }
            if (splitCombatMemberArena.Size < uiCount) {
                BSReadWriteLock_StartWriteLock(readAndWriteLock.pLock);
                SplitGroup(splitCombatMemberArena);
                return true;
            }
            return false;
        }
    }
    return iSplitIndex == -1;
}
}   // namespace ns_CombatGroup_CheckSplitGroupForTarget
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
