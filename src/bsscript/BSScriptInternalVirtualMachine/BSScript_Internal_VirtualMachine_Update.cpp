#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#include "enums/BSScript_Stack_FreezeState.h"

namespace BSScript {
struct StatsEvent {
    StatsEvent(unsigned running, unsigned suspended, unsigned waiting, unsigned detached)
        : uiRunningStacksCount(running), uiSuspendedStacksCount(suspended), uiFunctionMsgCount(waiting), uiDetachedObjectCount(detached) {}
    unsigned uiRunningStacksCount, uiSuspendedStacksCount, uiFunctionMsgCount, uiDetachedObjectCount;
};

class IClientVM {
public:
    virtual ~IClientVM();
    virtual bool IsVMFrozen() const = 0;
};

class Stack : public BSIntrusiveRefCounted {
public:
    char executionData[0x68 - sizeof(BSIntrusiveRefCounted)];
    unsigned eState;
    unsigned eFreezeState;
};

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
    BSFixedString sName;
};
}

namespace BSCRC32 {
void GenerateCRC(unsigned& aiCRC, uint64_t auiData, unsigned aInitialValue);
}

extern void BSScript_ErrorLogger_PostError_char_13(BSScript::ErrorLogger* logger, const char (&message)[13], BSScript::ErrorLogger::Severity severity);
extern void BSTEventSource_BSScript_StatsEvent_Notify(BSTEventSource<BSScript::StatsEvent>* self, const BSScript::StatsEvent& arEvent);
extern unsigned S4_BSScriptInternalVirtualMachine;
extern float fMessageProcessingWeightC, fResetProcessingWeightC, fArrayCleanupProcessingWeightC, fStructCleanupProcessingWeightC;
extern float fObjectCleanupProcessingWeightC, fUnneededObjectCleanupProcessingWeightC, fResumeProcessingWeightC;

namespace BSScript {
namespace Internal {

struct StackEntry {
    unsigned id;
    Stack* stack;
    StackEntry* next;
};

struct RunningStacks {
    uint64_t allocator;
    unsigned hash, capacity;
    uint64_t freeList;
    StackEntry* sentinel;
    uint64_t storage;
    StackEntry* entries;

    struct Iterator {
        StackEntry* current;
        StackEntry* limit;
        bool emptySlot() const { return current < limit && !current->next; }
        Iterator(const RunningStacks& table, bool first) : current(0), limit(0) {
            if (first) {
                if (table.entries) {
                    limit = table.entries + table.capacity;
                    current = table.entries;
                    while (emptySlot())
                        ++current;
                }
            } else {
                current = table.entries ? table.entries + table.capacity : 0;
                limit = current;
            }
        }
        Stack* operator*() const { return current->stack; }
        bool operator!=(const Iterator& end) const { return current != end.current; }
        void operator++() {
            do { ++current; } while (current < limit && !current->next);
        }
    };
    Iterator begin() const { return Iterator(*this, true); }
    Iterator end() const { return Iterator(*this, false); }
};

struct RemovalMatch {
    VirtualMachine* __this;
    unsigned uitype;
};

struct ObjectTypeEntry;
struct ObjectTypeTable {
    char control[0x20];
    ObjectTypeEntry* entries;
};
struct ObjectTypeMap {
    uint64_t allocator;
    ObjectTypeTable table;
};
// The map passes the address of the string key and the captured machine and array index.
extern bool BSTScatterTableKernel_ConditionalRemoveAt_ObjectTypeInfo(ObjectTypeTable* self, ObjectTypeEntry* entries, unsigned crc,
                          const BSFixedString& key, RemovalMatch& fn);

struct TypePtr {
    ObjectTypeInfo* ptr;
    ~TypePtr() {
        ObjectTypeInfo* type = ptr;
        if (type && !_InterlockedDecrement(reinterpret_cast<long*>(&type->uiRefCount)))
            delete type;
    }
};

struct TypeList : BSTArray<TypePtr, BSTArrayHeapAllocator> {
    TypePtr& operator[](unsigned i) { return static_cast<TypePtr*>(data)[i]; }
    __forceinline void RemoveAt(unsigned i) {
        unsigned after = size - i - 1;
        unsigned count = after < 1 ? after : 1;
        (*this)[i].~TypePtr();
        MoveItems(data, i, size - count, count, sizeof(TypePtr));
        --size;
    }
    __forceinline void Clear() {
        TypePtr* item = static_cast<TypePtr*>(data);
        if (item) {
            if (size) {
                size_t n = size;
                do {
                    item->~TypePtr();
                    ++item;
                } while (--n);
            }
            Deallocate();
            size = 0;
        }
    }
};

class VirtualMachine : public IVirtualMachine {
public:
    virtual void Update(float afUpdateBudget);
private:
    bool AllStacksFrozen() const;
    void ProcessMessageQueue(float, unsigned&, unsigned&);
    void ProcessResetQueue(float);
    void ProcessResumeQueue(float, unsigned&);
    bool ProcessArrayCleanup(float);
    bool ProcessStructCleanup(float);
    bool ProcessUnneededObjectCleanup(float);
    bool ProcessObjectCleanup(float, unsigned&);

    char interfaces[0x18];
    BSTEventSource<StatsEvent> stats;
    ErrorLogger& rkErrorLogger;
    char policies[0x18];
    IClientVM& rkClientVM;
    char callbacks[0x18];
    BSSpinLock kTypeInfoLock;
    char kLinker[0xa0];
    ObjectTypeMap kObjectTypeMap;
    char typeIndices[0x90];
    TypeList kTypesToUnload;
    char messageQueues[0xbd58 - 0x240];
    BSSpinLock kRunningStacksLock;
    RunningStacks kAllRunningStacks;
    RunningStacks kWaitingLatentReturns;
    unsigned uiNextStackID;
    BSSpinLock kFrozenStacksLock;
    char PendingLatentReturns[0xbdf0 - 0xbdcc];
    unsigned uiFrozenStackCount;
    enum FreezeState { FREEZE_UNFROZEN, FREEZE_WAITING_ON_STACKS, FREEZE_FROZEN } eFreezeState;
};

// src: PC_PDB_2019 0x1427317c0
void VirtualMachine::Update(float afUpdateBudget) {
    // Each bit guards the initial share of the frame budget for one queue.
    if (!(S4_BSScriptInternalVirtualMachine & 1)) { S4_BSScriptInternalVirtualMachine |= 1; fMessageProcessingWeightC = 0.45f; }
    if (!(S4_BSScriptInternalVirtualMachine & 2)) { S4_BSScriptInternalVirtualMachine |= 2; fResetProcessingWeightC = 0.05f; }
    if (!(S4_BSScriptInternalVirtualMachine & 4)) { S4_BSScriptInternalVirtualMachine |= 4; fArrayCleanupProcessingWeightC = 0.01f; }
    if (!(S4_BSScriptInternalVirtualMachine & 8)) { S4_BSScriptInternalVirtualMachine |= 8; fStructCleanupProcessingWeightC = 0.01f; }
    if (!(S4_BSScriptInternalVirtualMachine & 16)) { S4_BSScriptInternalVirtualMachine |= 16; fObjectCleanupProcessingWeightC = 0.02f; }
    if (!(S4_BSScriptInternalVirtualMachine & 32)) { S4_BSScriptInternalVirtualMachine |= 32; fUnneededObjectCleanupProcessingWeightC = 0.06f; }
    if (!(S4_BSScriptInternalVirtualMachine & 64)) { S4_BSScriptInternalVirtualMachine |= 64; fResumeProcessingWeightC = 0.4f; }

    float fMessageProcessingMaxC = fMessageProcessingWeightC * afUpdateBudget;
    float fResetProcessingMaxC = fResetProcessingWeightC * afUpdateBudget;
    float fArrayCleanupProcessingMaxC = fArrayCleanupProcessingWeightC * afUpdateBudget;
    float fStructCleanupProcessingMaxC = fStructCleanupProcessingWeightC * afUpdateBudget;
    float objectBudget = fObjectCleanupProcessingWeightC * afUpdateBudget;
    float unneededBudget = fUnneededObjectCleanupProcessingWeightC * afUpdateBudget;
    float fResumeProcessingMaxC = fResumeProcessingWeightC * afUpdateBudget;

    unsigned uirunningStacksCount = 0;
    unsigned uiwaitingFunctionMessagesCount = 0;
    unsigned uisuspendedStacksCount = 0;
    unsigned uidetachedObjectsCount = 0;
    bool notify = false;
    {
        BSAutoLock<BSSpinLock> frozen(kFrozenStacksLock);
        bool wasFrozen = eFreezeState != FREEZE_UNFROZEN;
        if (rkClientVM.IsVMFrozen()) {
            if (wasFrozen) {
                if (AllStacksFrozen() && eFreezeState != FREEZE_FROZEN) {
                    BSScript_ErrorLogger_PostError_char_13(&rkErrorLogger, "VM is frozen", ErrorLogger::ERR_INFO);
                    eFreezeState = FREEZE_FROZEN;
                }
            } else {
                ErrorLogger& logger = rkErrorLogger;
                logger.PostCachedError(CachedErrorMessageImpl<const char*>("VM is freezing..."), ErrorLogger::ERR_INFO);
                BSAutoLock<BSSpinLock> running(kRunningStacksLock);
                for (Stack* stack : kAllRunningStacks)
                    stack->eFreezeState = BSScript::Stack_FreezeState::FREEZE_FREEZING;
                eFreezeState = FREEZE_WAITING_ON_STACKS;
            }
        } else {
            if (wasFrozen) {
                ErrorLogger& logger = rkErrorLogger;
                logger.PostCachedError(CachedErrorMessageImpl<const char*>("VM is thawing..."), ErrorLogger::ERR_INFO);
                BSAutoLock<BSSpinLock> running(kRunningStacksLock);
                for (Stack* stack : kAllRunningStacks)
                    if (stack->eState)
                        stack->eFreezeState = BSScript::Stack_FreezeState::FREEZE_UNFROZEN;
                eFreezeState = FREEZE_UNFROZEN;
            }
            ProcessResetQueue(fResetProcessingMaxC);
            ProcessMessageQueue(fMessageProcessingMaxC, uirunningStacksCount, uiwaitingFunctionMessagesCount);
            ProcessResumeQueue(fResumeProcessingMaxC, uisuspendedStacksCount);
            ProcessArrayCleanup(fArrayCleanupProcessingMaxC);
            ProcessStructCleanup(fStructCleanupProcessingMaxC);
            ProcessUnneededObjectCleanup(unneededBudget);
            ProcessObjectCleanup(objectBudget, uidetachedObjectsCount);
            {
                BSAutoLock<BSSpinLock> types(kTypeInfoLock);
                for (unsigned i = 0; i < kTypesToUnload.size;) {
                    ObjectTypeInfo* type = kTypesToUnload[i].ptr;
                    if (type->uiRefCount <= 2) {
                        RemovalMatch fn = { this, i };
                        ObjectTypeTable& table = kObjectTypeMap.table;
                        unsigned crc;
                        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(type->sName.pData), 0);
                        BSTScatterTableKernel_ConditionalRemoveAt_ObjectTypeInfo(&table, table.entries, crc, type->sName, fn);
                        kTypesToUnload.RemoveAt(i);
                    } else {
                        ++i;
                    }
                }
                if (kTypesToUnload.size == 0)
                    kTypesToUnload.Clear();
            }
            notify = true;
        }
    }
    if (notify) {
        BSTEventSource_BSScript_StatsEvent_Notify(&stats, StatsEvent(uirunningStacksCount, uisuspendedStacksCount,
                                         uiwaitingFunctionMessagesCount, uidetachedObjectsCount));
    }
}
}
}
