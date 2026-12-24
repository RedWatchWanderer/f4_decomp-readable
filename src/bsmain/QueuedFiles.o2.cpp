// Functions of bsmain/QueuedFiles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <Windows.h>

// @f4 0x141ca7d00
namespace ns_QueuedFile_GetChildCount {
struct Obj {
    char m_pad_0x0[0x50];
    char* m_value;
};

int QueuedFile_GetChildCount(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x38) : 0; }
}   // namespace ns_QueuedFile_GetChildCount

// @f4 0x141ca7d20
namespace ns_QueuedFile_GetAllChildrenFinished {
struct QueuedChildren
{
    volatile unsigned int completed;
    unsigned int reserved[13];
    volatile unsigned int total;
};
class QueuedFile
{
public:
    unsigned __int64 reserved[10];
    QueuedChildren* pChildren;
    bool GetAllChildrenFinished() const;
};

// src: PC_PDB_2019 0x141ca7d20
bool QueuedFile::GetAllChildrenFinished() const
{
    QueuedChildren* children = pChildren;
    if (children)
    {
        unsigned int total = children->total;
        unsigned int completed = children->completed;
        return static_cast<unsigned char>(total == completed);
    }
    return true;
}
}   // namespace ns_QueuedFile_GetAllChildrenFinished

// @f4 0x141ca7d40
namespace ns_QueuedFile_QQueueing {
// An object whose state is shared: other code claims and releases it while users are still reading
// it, so the state word is written by operations that must not lose an update. Only that one word
// is looked at here.
struct SharedState {
    uint8_t unknown00[0x58];   // +0x00  the rest of the object, untouched here
    volatile uint32_t state;   // +0x58  the state itself, changed while readers are looking
};

// Whether the object is currently in the one state this question is about. The state takes more
// than one value; anything else, including a change that lands between the read and the answer,
// counts as no.
bool QueuedFile_QQueueing(SharedState* self)
{
    return self->state == 1;
}
}   // namespace ns_QueuedFile_QQueueing

// @f4 0x141ca7d50
namespace ns_QueuedFile_QueueMe {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x141ca7d50 (QueuedFile, fields read only)
struct QueuedFile_141ca7d50 {
    virtual void Slot0();  virtual void Slot1();  virtual void Slot2();  virtual void Slot3();
    virtual void Slot4();  virtual void Slot5();  virtual void Slot6();  virtual void Slot7();
    virtual void Slot8();  virtual void Slot9();
    virtual void Slot10();  // src: reasoned
    uint8_t pad[0x58 - 8];             // src: reasoned
    volatile long uiState;             // src: PC_PDB_2019 0x141ca7d50
    void QueuedFile_QueueMe();
};

void QueuedFile_CheckFinished(QueuedFile_141ca7d50* file);  // src: PC_PDB_2019 QueuedFile::CheckFinished

// src: PC_PDB_2019 0x141ca7d50 (QueuedFile::QueueMe)
void QueuedFile_141ca7d50::QueuedFile_QueueMe() {
    long current = uiState;
    for (;;) {
        long expected;
        switch (current) {
        case 0:
            expected = 0;
            break;
        case 1:
            expected = 1;
            break;
        default:
            return;
        }
        long previous = _InterlockedCompareExchange(&uiState, 2, expected);
        if (previous == expected) {
            break;
        }
        current = previous;
    }
    Slot10();
    uiState = 3;
    QueuedFile_CheckFinished(this);
}
}   // namespace ns_QueuedFile_QueueMe

// @f4 0x141ca7db0
namespace ns_QueuedFile_CheckFinished {
enum MEM_CONTEXT {
    MEM_CONTEXT_DEFAULT = 0
};

class IOTask {
public:
    virtual ~IOTask() throw();
    virtual void V1() throw();
    virtual void V2() throw();
    virtual void V3() throw();
    virtual void V4() throw();
    virtual void V5() throw();
    virtual void V6() throw();
    virtual void V7() throw();
    virtual void V8() throw();
    virtual void V9() throw();
    virtual void V10() throw();
    virtual void V11() throw();
    virtual void V12() throw();

    void IncRefCount() throw() {
        _InterlockedIncrement(&m_uiRefCount);
    }
    void DecRefCount() throw() {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) {
            delete this;
        }
    }

    char pad08[0x28];
    volatile long m_uiRefCount;
    long m_iState;
    char pad38[0x08];
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) throw() : m_pObject(p) {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() throw() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* p) throw() {
        if (m_pObject != p) {
            if (p) p->IncRefCount();
            T* old = m_pObject;
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }

    T* m_pObject;
};

struct QueuedChildren {
    volatile long lFinishedCount;
    char pad04[0x34];
    uint32_t uiCount;
};

class QueuedFile : public IOTask {
public:
    uint32_t GetChildCount() const throw() {
        return pChildren ? pChildren->uiCount : 0;
    }
    bool GetAllChildrenFinished() const throw() {
        return !pChildren || GetChildCount() == (uint32_t)pChildren->lFinishedCount;
    }
    void CheckFinished() throw();

    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile long lState;
};

// src: PC_PDB_2019 0x141ca7db0
void QueuedFile::CheckFinished() throw()
{
    uint32_t uistateWitness = (uint32_t)lState;
    while (GetAllChildrenFinished()) {
        switch (uistateWitness) {
        case 0:
            if (_InterlockedCompareExchange(&lState, 5, 0) != 0)
                return;
            uistateWitness = (uint32_t)lState;
            break;
        case 1:
        case 2:
        case 4:
        case 6:
            return;
        case 3:
            if (_InterlockedCompareExchange(&lState, 4, 3) != 3)
                return;
            V11();
            uistateWitness = 5;
            lState = 5;
            break;
        case 5:
            if (m_iState < 4)
                return;
            if (_InterlockedCompareExchange(&lState, 6, 5) != 5)
                return;
            V12();
            if (spParent) {
                NiPointer<QueuedFile> spThis(this);
                QueuedFile* pParent = spParent;
                _InterlockedIncrement(&pParent->pChildren->lFinishedCount);
                pParent->CheckFinished();
                spParent = 0;
            }
            return;
        }
    }
}
}   // namespace ns_QueuedFile_CheckFinished

// @f4 0x141ca7ee0
namespace ns_QueuedFile_Run {
// Does nothing (an empty override or callback).
void QueuedFile_Run()
{
}
}   // namespace ns_QueuedFile_Run

// @f4 0x141ca7ef0
namespace ns_QueuedFile_Finish {
void QueuedFile_CheckFinished();

void QueuedFile_Finish(void)
{
    QueuedFile_CheckFinished();
    return;
}
}   // namespace ns_QueuedFile_Finish

// @f4 0x141ca7f00
namespace ns_QueuedFile_Requeue {
typedef uint64_t code_t(...);


extern uint64_t pIOManager_2;
void IOManager_RequeueTask(uint64_t, uint64_t, int) throw();
void QueuedFile_Requeue(int64_t a1,uint32_t a2)
{
  int64_t * __restrict pl3;
  uint64_t u6;
  int64_t l4;
  uint32_t u1;
  int64_t l2;
  int32_t l5;

  if ((*(int64_t *)(a1 + 0x50) != 0) && (u1 = *(uint32_t *)(*(int64_t *)(a1 + 0x50) + 0x38), 0 != u1)) {
    u6 = (uint64_t)u1;
    l5 = 0;
    do {
      l2 = *(int64_t *)(0x50 + a1);
      l4 = 0x10 + l2;
      if ((*(uint32_t *)(l2 + 8) & 0x80000000) == 0) {
        l4 = *(int64_t *)(0x10 + (*(int64_t *)(a1 + 0x50)));
      }
      pl3 = *(int64_t **)(l4 + l5);
      if (pl3 != (int64_t *)0x0) {
        (**(code_t **)(*pl3 + 0x38))(pl3,a2);
      }
      l5 = l5 + 8;
      u6 = u6 - 1;
    } while (u6);
  }
  IOManager_RequeueTask(pIOManager_2,a1,a2);
  return;
}
}   // namespace ns_QueuedFile_Requeue

// @f4 0x141ca7f90
namespace ns_QueuedFile_Cancel {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

enum BS_TASK_STATE { BS_TASK_STATE_DUMMY };

class IOTask
{
public:
    virtual ~IOTask();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner);

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (AtomicDecrement(&refCount) == 0)
            delete this;
    }

    char pad[0x28];
    volatile long refCount;     // 0x30
    volatile long eState;       // 0x34
    char pad2[8];
};

class QueuedFile;

struct QueuedChildren
{
    uint64_t pad0;
    uint32_t capacity;              // 0x08 (top bit: local storage)
    uint32_t pad1;
    union
    {
        QueuedFile** heap;          // 0x10
        QueuedFile* local[5];
    };
    uint32_t size;                  // 0x38

    QueuedFile* const* Data() const
    {
        if (capacity & 0x80000000)
            return local;
        return heap;
    }
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
    void CancelTask(IOTask* apTask, void* apTaskOwner);
};

extern IOManager* pIOManager_2;

class QueuedFile : public IOTask
{
public:
    uint32_t eContext;              // 0x40
    QueuedFile* spParent;           // 0x48
    QueuedChildren* pChildren;      // 0x50
    volatile uint32_t uiState;      // 0x58

    virtual void Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner);
};

// src: PC_PDB_2019 0x141ca7f90
void QueuedFile::Cancel(BS_TASK_STATE aePreviousState, void* apTaskOwner)
{
    IncRef();
    QueuedFile* parent = spParent;
    if (!apTaskOwner || parent == apTaskOwner)
    {
        if (parent)
        {
            spParent = 0;
            parent->DecRef();
        }
    }
    if (spParent)
    {
        if (aePreviousState == 1)
            pIOManager_2->AddTask(this);
        else
            _InterlockedCompareExchange(&eState, aePreviousState, eState);
    }
    else if (pChildren)
    {
        uint32_t count = pChildren->size;
        for (uint32_t i = 0; i < count; ++i)
        {
            QueuedFile* child = (QueuedFile*)pChildren->Data()[i];
            if (child)
                pIOManager_2->CancelTask(child, this);
        }
    }
    DecRef();
}
}   // namespace ns_QueuedFile_Cancel
