#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <ctype.h>
#include "types/ScrapHeap.h"
class BSLog {
public:
    char storage[0x58];
    BSLog(const char*,const char*,bool,unsigned,unsigned);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
extern void BSFixedString_ctor(BSFixedString*);
extern void BSFixedString_dtor(BSFixedString*);
extern const char* BSFixedString_QString(const BSFixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);
namespace BSScript {
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual unsigned __int64 EmptyHandle() const;
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle();
    virtual void PersistHandle();
    virtual void ReleaseHandle();
    virtual void ConvertHandleToString(unsigned __int64,BSFixedString&);
};
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot22();
    virtual void slot23();
    virtual void CreateStruct();
    virtual void slot25();
    virtual void slot26();
    virtual void BindNativeMethod();
    virtual void slot28();
    virtual void slot29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot37();
    virtual void slot38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot45();
    virtual void slot46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
    volatile long refCount;
};
}
struct VMRef {
    BSScript::IVirtualMachine* pObject;
    VMRef(BSScript::IVirtualMachine* const& src) : pObject(0) {
        if (src) { pObject = src; _InterlockedIncrement(&pObject->refCount); }
    }
    ~VMRef() { if (pObject) { long refs = _InterlockedDecrement(&pObject->refCount); if (!refs) delete pObject; } }
    BSScript::IVirtualMachine* operator->() const { return pObject; }
};
struct GameVM {
    char eventSinks[0xb0];
    BSScript::IVirtualMachine* impl;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

struct ObjectLogKernelEntry {
  unsigned __int64 Key;
  BSLog *Value;
  ObjectLogKernelEntry *pNext;
};
struct ObjectLogKernelNoOp {};
struct ObjectLogKernel;
extern bool BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor(ObjectLogKernel *, struct ObjectLogKernelEntry *, unsigned,
                          const unsigned __int64 &, BSLog *const &, struct ObjectLogKernelNoOp &);
extern void BSTScatterTableBase_Rehash_uint64_BSLog(ObjectLogKernel *);

struct ObjectLogKernel {
  typedef ObjectLogKernelEntry Entry;
  typedef ObjectLogKernelNoOp NoOp;
  unsigned state, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const unsigned __int64 &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline bool Get(unsigned __int64 key, BSLog *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->pNext) {
        do {
          if (e->Key == key) {
            found = e;
            break;
          }
          e = e->pNext;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->Value;
    return exists;
  }
  __forceinline void Insert(const unsigned __int64& key, BSLog *const &value, unsigned hash) {
    NoOp noop;
    while (!BSTScatterTableKernel_SetAt_uint64_BSLog_NoOpPreviousValueFunctor(this, entries, hash, key, value, noop))
      BSTScatterTableBase_Rehash_uint64_BSLog(this);
  }

};
struct ObjectLogMap { void* policy; ObjectLogKernel kernel; };
namespace GameScript {
class Profiler {
    virtual ~Profiler();
    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    char kWatchedStacks[48], kWatchedScripts[48];
    ObjectLogMap kWatchedObjects;
public:
    void RegisterObjectForProfile(unsigned __int64 ahCObj);
};
// src: PC_PDB_2019 0x141343300
void Profiler::RegisterObjectForProfile(unsigned __int64 ahCObj) {
    VMRef vm(BSTSingletonSDMBase_pinstanceS_GameVM->impl);
    const unsigned __int64 handle = ahCObj;
    if (handle != vm->GetObjectHandlePolicy()->EmptyHandle()) {
        BSAutoLock<BSSpinLock> lock(kDataLock);
        BSLog* plog;
        if (!kWatchedObjects.kernel.Get(handle, plog) || !plog) {
            BSFixedString sobjName;
            BSFixedString_ctor(&sobjName);
            vm->GetObjectHandlePolicy()->ConvertHandleToString(handle, sobjName);
            unsigned uibufferSize = static_cast<unsigned>(strlen(BSFixedString_QString(&sobjName))) + 5;
            char* name = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uibufferSize,8));
            FormatTextBuffer(name,uibufferSize,"Obj_%s",BSFixedString_QString(&sobjName));
            unsigned length = uibufferSize - 1;
            if (length >= 36) { name[36] = 0; length = 36; }
            for (unsigned i = 0; i < length; ++i) {
                char c = name[i];
                if (c != '_' && !isalnum(c)) name[i] = '_';
            }
            plog = new BSLog(name,"Logs/Script/Profiling",false,4,2048);
            kWatchedObjects.kernel.Insert(ahCObj,plog,ObjectLogKernel::Hash(handle));
            MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(name);
            BSFixedString_dtor(&sobjName);
        }
    }
}
}
