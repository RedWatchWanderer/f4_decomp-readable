#include "f4_common.h"
inline void* operator new(size_t, void* p) throw() { return p; }

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);

namespace SaveLoad
{
    class RequestQueue
    {
    public:
        RequestQueue() throw();
        char data[0x100];
    };
}

class Base_BSThread_ctor
{
public:
    Base_BSThread_ctor() throw();
    virtual ~Base_BSThread_ctor() throw();
    char pad[0x50 - 8];
};

class BGSSaveLoadThread;

template <class T, int N>
class BSTCommonStaticMessageQueue
{
public:
    BSTCommonStaticMessageQueue() throw() {}
    virtual ~BSTCommonStaticMessageQueue() throw() {}
    char data[0x80 - 8];
};

class BGSSaveLoadThread : public Base_BSThread_ctor
{
public:
    struct AsyncRequest { char data[8]; };

    BGSSaveLoadThread() throw();
    virtual ~BGSSaveLoadThread() throw() {}

    bool IsRunnning;                    // 0x50
    bool IsBusy;                      // 0x51
    char pad52[6];
    void* HaveTask;                    // 0x58
    char pad60[0x80 - 0x60];
    BSTCommonStaticMessageQueue<AsyncRequest, 8> queue;   // 0x80
    char AsyncSaveLoadOperationQueue_QueueBuffer[0x600];    // 0x100

    SaveLoad::RequestQueue* AsyncSaveLoadOperationQueue_pLLQueue; // 0x700
};

BGSSaveLoadThread::BGSSaveLoadThread() throw()
    : IsRunnning(true), IsBusy(false), HaveTask(CreateEventA(0, 0, 0, 0)), queue()
{
    SaveLoad::RequestQueue* p = (SaveLoad::RequestQueue*)AsyncSaveLoadOperationQueue_QueueBuffer;
    if (p)
    {
        new (p) SaveLoad::RequestQueue();
        AsyncSaveLoadOperationQueue_pLLQueue = p;
    }
    else
        AsyncSaveLoadOperationQueue_pLLQueue = 0;
}
