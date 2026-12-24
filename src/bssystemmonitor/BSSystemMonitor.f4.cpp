// Functions of bssystemmonitor/BSSystemMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142926930
namespace ns_BSSystemMonitor_SendScreenshot {
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) void __stdcall Sleep(unsigned long);
}
struct BSSystemMonitorMessage {
  unsigned version, size, type;
  BSSystemMonitorMessage(unsigned bytes, unsigned kind) {
    size = bytes;
    type = kind;
    version = 1;
  }
};
struct ScreenshotMessage : BSSystemMonitorMessage {
  unsigned width, height;
  ScreenshotMessage(unsigned w, unsigned h)
      : BSSystemMonitorMessage(sizeof(*this), 0x29) {
    width = w;
    height = h;
  }
};
struct ScreenshotDataMessage : BSSystemMonitorMessage {
  unsigned __int64 offset, bytes;
  char data[0x1000];
  ScreenshotDataMessage(unsigned __int64 off, unsigned __int64 n)
      : BSSystemMonitorMessage(sizeof(*this), 0x2a) {
    offset = off;
    bytes = n;
  }
};
struct BSSocketServer {
  virtual void Send(unsigned &written, const void *data, unsigned size);
  char state[0x10];
};
struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else
      Sleep(1);
  }
};
inline void lockSend(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    SpinWait wait;
    while (_InterlockedCompareExchange(count, 1, 0) != 0)
      wait.wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}
class BSSystemMonitor {
public:
  void *singletonPad;
  void *ClientMemOpMessageEvent;
  void *MessageAvailEvent;
  char ThreadSocket[0x58];
  BSSocketServer Socket;
  BSSpinLock SocketSendLock;
  void SendScreenshot(unsigned aWidth, unsigned aHeight, void *apData);
};
// src: PC_PDB_2019 0x142926930
void BSSystemMonitor::SendScreenshot(unsigned aWidth, unsigned aHeight,
                                     void *apData) {
  ScreenshotMessage header(aWidth, aHeight);
  {
    BSAutoLock<BSSpinLock> lock(SocketSendLock);
    unsigned written;
    Socket.Send(written, &header, header.size);
  }
  unsigned __int64 msgSize = aWidth * aHeight * 4;
  unsigned __int64 offset = 0;
  while (msgSize) {
    unsigned __int64 chunk = msgSize > 0x1000 ? 0x1000 : msgSize;
    ScreenshotDataMessage msg(offset, chunk);
    memcpy_s(msg.data, 0x1000, (char *)apData + offset, chunk);
    lockSend(SocketSendLock);
    unsigned written;
    Socket.Send(written, &msg, msg.size);
    SocketSendLock.Unlock();
    offset += chunk;
    msgSize -= chunk;
  }
}
}   // namespace ns_BSSystemMonitor_SendScreenshot

// @f4 0x142926b30
namespace ns_BSSystemMonitor_SendClientMessage {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Event
{
    uint32_t pad0;
    uint32_t value;     // 0x04
};

struct Result
{
    void* data;
};

class Handler
{
public:
    virtual void Handle(Result* result, const Event* event, uint32_t value) throw();
};

struct Owner
{
    void BSSystemMonitor_SendClientMessage(const Event* event);

    char pad00[0x70];
    Handler handler;      // 0x70
    char pad78[0x88 - 0x78];
    BSSpinLock lock;                // 0x88
};

void Owner::BSSystemMonitor_SendClientMessage(const Event* event)
{
    BSAutoLock guard(&lock);
    Result result;
    handler.Handle(&result, event, event->value);
}
}   // namespace ns_BSSystemMonitor_SendClientMessage

// @f4 0x142926cf0
namespace ns_BSSystemMonitor_SendMemoryCapture {
class BSSystemMonitorMessage {
public:
    uint32_t uiVersion;  // +0x0
    uint32_t uiSize;     // +0x4
    uint32_t eType;      // +0x8
};

class BSSocketResult {
public:
    BSSocketResult();
    int32_t iValue;
};

class BSSocketServer {
public:
    virtual BSSocketResult Send(const void* apData, uint32_t auiSize);
};

// src: PC_PDB_2019 0x142926cf0 (class BSSystemMonitor, 591,232 bytes)
class BSSystemMonitor {
public:
    void SendMemoryCapture();

    char pad0[0x70];
    BSSocketServer Socket;       // +0x70
    char pad78[0x10];
    BSSpinLock SocketSendLock;   // +0x88
};

// src: PC_PDB_2019 0x142926cf0
void BSSystemMonitor::SendMemoryCapture()
{
    BSSystemMonitorMessage endMsg;
    endMsg.uiSize = sizeof(endMsg);
    endMsg.eType = 0x13;
    endMsg.uiVersion = 1;
    BSAutoLock<BSSpinLock> kLock(SocketSendLock);
    Socket.Send(&endMsg, endMsg.uiSize);
}
}   // namespace ns_BSSystemMonitor_SendMemoryCapture
