// Functions of game/interface/HelpMessageManager in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <cstdint>
#include <new>
#include "Setting.h"
#include "BSTEventSink.h"
#include "fields/HelpMessageManager.h"
#include "types/BGSMessage.h"
#include "types/BSInputEventReceiver.h"
#include "types/ControlsRemappedEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x141276af0  game/interface/HelpMessageManager.cpp:118
struct Actor_141276af0;
struct Object_141276af0 {
    int HelpMessageManager_FindDataAndPreventCompletionEvent_BSFixedString(int, float, Actor_141276af0*);
    void HelpMessageManager_DeactivateMessageIndex(int);
    void HelpMessageManager_ResetHelpMessage(int, float, Actor_141276af0*);
};
void Object_141276af0::HelpMessageManager_ResetHelpMessage(int arEvent, float value, Actor_141276af0* actor)
{
    HelpMessageManager_DeactivateMessageIndex(HelpMessageManager_FindDataAndPreventCompletionEvent_BSFixedString(arEvent, value, actor));
}

// @f4 0x141276b20  game/interface/HelpMessageManager.cpp:129
namespace ns_HelpMessageManager_DeactivateHelpMessage {
class HelpMessageManager;
// The key value passed by address.
struct T
{
    void* p;
};

extern "C" int HelpMessageManager_FindDataAndPreventCompletionEvent_BGSMessage(void* a, T* key);
extern "C" void __declspec(noalias) HelpMessageManager_DeactivateMessageIndex(void* a, int32_t result);

extern "C" void HelpMessageManager_DeactivateHelpMessage(HelpMessageManager* a, T apMessage)
{
    int32_t result = HelpMessageManager_FindDataAndPreventCompletionEvent_BGSMessage(a, &apMessage);
    HelpMessageManager_DeactivateMessageIndex(a, result);
}
}   // namespace ns_HelpMessageManager_DeactivateHelpMessage

// @f4 0x141276b50  game/interface/HelpMessageManager.cpp:136
namespace ns_HelpMessageManager_ClearHelpMessages {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141276b50
{
    explicit BSAutoLock_141276b50(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_141276b50() throw()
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

struct HelpMessageManager_Data
{
    char pad00[0x38];
    uint8_t bActive;         // 0x38
    uint8_t bGenerateCompletionEvent;        // 0x39
    char pad3a[6];
};

struct HelpMessageManager
{
    void HelpMessageManager_ClearHelpMessages() throw();
    void HelpMessageManager_DeactivateMessageIndex(uint32_t index) throw();

    char pad00[0x20];
    HelpMessageManager_Data* ActiveArray_pBuffer;   // 0x20
    char pad28[8];
    uint32_t ActiveArray_iSize;             // 0x30
    char pad34[0x40 - 0x34];
    BSSpinLock HelpMessageArrayLock;            // 0x40
};

void HelpMessageManager::HelpMessageManager_ClearHelpMessages() throw()
{
    BSAutoLock_141276b50 guard(&HelpMessageArrayLock);
    for (uint32_t iindex = 0; iindex < ActiveArray_iSize; ++iindex)
    {
        if (ActiveArray_pBuffer[iindex].bActive)
        {
            ActiveArray_pBuffer[iindex].bGenerateCompletionEvent = 0;
            HelpMessageManager_DeactivateMessageIndex(iindex);
        }
    }
}
}   // namespace ns_HelpMessageManager_ClearHelpMessages

// @f4 0x141276bf0  game/interface/HelpMessageManager.cpp:182
namespace ns_HelpMessageManager_UpdateHelpMessages {
extern BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*) throw();
extern BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString&) throw();
extern void BSFixedString_dtor(BSFixedString*) throw();
extern BSFixedString& BSFixedString_operator_assign(BSFixedString*, const BSFixedString&) throw();
class TutorialEvent {
public:
    BSFixedString EventName;
    const BGSMessage* pAssocMsg;
    TutorialEvent(const BSFixedString& event, const BGSMessage* message) {
        BSFixedString_ctor_2(&EventName, event);
        pAssocMsg = message;
    }
    ~TutorialEvent() { BSFixedString_dtor(&EventName); }
};
template<class T> class BSTEventSource {
public:
    void Notify(const T&) throw();
};
struct EventSources {
    char precedingSources[0x120];
    BSTEventSource<TutorialEvent> tutorial;
};
extern EventSources* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern float appTimer_fRealTimeDelta;
template<class T> class BSTOptional {
public:
    T AlignedBuffer;
    bool hasValue;
    void operator=(const T& text) {
        if (hasValue) BSFixedString_operator_assign(&AlignedBuffer, text);
        else {
            BSFixedString_ctor_2(&AlignedBuffer, text);
            hasValue = true;
        }
    }
};
struct IteratorCategory { ~IteratorCategory() {} };
template<class T> struct ArrayIterator : IteratorCategory {
    T* current;
    explicit ArrayIterator(T* p) throw() : current(p) {}
    T& operator*() const { return *current; }
    void operator++() { ++current; }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
    void Remove(unsigned, unsigned) throw();
};
class HelpMessageManager {
public:
    class Data {
    public:
        const BGSMessage* pMessageForm;
        BSFixedString strEvent, strMsg, strContext;
        float fDuration, fInterval, fTimeElapsed;
        unsigned uiShowingsLeft, uiMessageConversionFailures;
        int iGroup;
        bool bActive, bGenerateCompletionEvent;
        bool IsInContext() const throw();
    };
    char receiverState[32];
    BSTArray<Data, BSTArrayHeapAllocator> ActiveArray;
    unsigned uiCurrentMessageIndex;
    int iCurrentMessageGroup;
    BSSpinLock HelpMessageArrayLock;
    bool QueueRefreshDescriptions;
protected:
    void ShowHelpMessage(unsigned) throw();
    void EndCurrentShowing() throw();
public:
    void UpdateHelpMessages(BSTOptional<BSFixedString>&) throw();
};

// src: PC_PDB_2019 0x141276bf0
void HelpMessageManager::UpdateHelpMessages(BSTOptional<BSFixedString>& arOutMessage) throw() {
    BSAutoLock<BSSpinLock> guard(HelpMessageArrayLock);
    if (QueueRefreshDescriptions) {
        QueueRefreshDescriptions = false;
        Data* first = 0;
        if ((&ActiveArray.size)[0]) first = static_cast<Data*>(ActiveArray.data);
        ArrayIterator<Data> it(first);
        Data* end = !(&ActiveArray.size)[0] ? 0 : static_cast<Data*>(ActiveArray.data) + ActiveArray.size;
        for (; it.current != end; ++it) {
            Data& message = *it;
            if (message.pMessageForm)
                message.uiMessageConversionFailures = message.pMessageForm->GetConvertedDescription(message.strMsg);
        }
    }
    for (unsigned i = 0; i < ActiveArray.size; ++i) {
        Data& message = ActiveArray[i];
        if (!message.bActive) {
            if (message.bGenerateCompletionEvent) {
                const BGSMessage* form = message.pMessageForm;
                BSFixedString name;
                {
                    TutorialEvent event(*BSFixedString_ctor_char(&name, "MessageDoneDisplaying"), form);
                    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorial.Notify(event);
                }
                BSFixedString_dtor(&name);
            }
            ActiveArray.Remove(i, 1);
            if (i < uiCurrentMessageIndex && uiCurrentMessageIndex <= ActiveArray.size)
                --uiCurrentMessageIndex;
            --i;
        } else if (message.IsInContext()) {
            message.fTimeElapsed += appTimer_fRealTimeDelta;
            if (i == uiCurrentMessageIndex) {
                if (message.fTimeElapsed >= message.fDuration) EndCurrentShowing();
            } else if (message.fTimeElapsed >= message.fInterval) {
                ShowHelpMessage(i);
            }
        } else if (i == uiCurrentMessageIndex) {
            if (message.uiShowingsLeft != ~0u) ++message.uiShowingsLeft;
            EndCurrentShowing();
        }
    }
    if (uiCurrentMessageIndex < ActiveArray.size) {
        arOutMessage = ActiveArray[uiCurrentMessageIndex].strMsg;
        iCurrentMessageGroup = ActiveArray[uiCurrentMessageIndex].iGroup;
    } else {
        iCurrentMessageGroup = 0;
    }
}
}   // namespace ns_HelpMessageManager_UpdateHelpMessages

// @f4 0x141276e30  game/interface/HelpMessageManager.cpp:309
namespace ns_HelpMessageManager_SaveGame {
struct BGSSaveGameBuffer;
// The save-game buffer written by the serializers below.
void BGSSaveGameBuffer_ExpandBuffer(struct BGSSaveGameBuffer* buffer, uint32_t size) throw();

struct BGSSaveGameBuffer {
    // Appends one 32-bit value, growing the buffer first when needed.
    void WriteUInt32(uint32_t value)
    {
        uint32_t end = iBufferPosition + 4;
        if (end > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *(uint32_t*)(Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }

    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

// One 64-byte entry of the list.
struct Entry141276e30 {
    uint64_t pMessageForm;
    uint64_t strEvent;
    uint64_t strMsg;
    uint64_t strContext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// BSTArray<Entry141276e30>: the heap block, then the count.
struct EntryArray141276e30 : BSTArrayHeapAllocator, BSTArrayBase {
};

struct HelpMessageManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    EntryArray141276e30 ActiveArray;
    uint32_t uiCurrentMessageIndex;
    uint32_t iCurrentMessageGroup;
    BSSpinLock HelpMessageArrayLock;
    void SaveGame(BGSSaveGameBuffer* buffer);
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* owner) throw();

// Holds a spin lock for the life of the scope.
struct SpinLockGuard141276e30 {
    explicit SpinLockGuard141276e30(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard141276e30()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* buffer, uint32_t count) throw();
void HelpMessageManager_Data_SaveGame(Entry141276e30* entry, BGSSaveGameBuffer* buffer) throw();

// Writes the entry count, each entry and the two trailing values to the buffer, under the list's lock.
void HelpMessageManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    SpinLockGuard141276e30 guard(&HelpMessageArrayLock);
    EntryArray141276e30* entries = &this->ActiveArray;
    uint32_t saveGameArrayCount = entries ? this->ActiveArray.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, saveGameArrayCount);
    for (uint32_t i = 0; i < saveGameArrayCount; ++i)
        HelpMessageManager_Data_SaveGame(&((Entry141276e30*)entries->data)[i], apSaveGameBuffer);

    apSaveGameBuffer->WriteUInt32(uiCurrentMessageIndex);
    apSaveGameBuffer->WriteUInt32(iCurrentMessageGroup);
}
}   // namespace ns_HelpMessageManager_SaveGame

// @f4 0x141277120  game/interface/HelpMessageManager.cpp:374
// HelpMessageManager::FinishLoadGame  src: PDB 1.10.155
struct HelpMessageManager {
    char pad[0x30];                      // base classes and the active array header
    uint32_t ActiveArray_iSize;         // ActiveArray.iSize  // src: PDB 1.10.155
    char pad2[0xc];
    BSSpinLock HelpMessageArrayLock;     // src: PDB 1.10.155

    void FinishLoadGame(void* aUnused);  // src: PDB 1.10.155
};

// BSSpinLock::Lock  src: PDB 1.10.155
void BSSpinLock_Lock(BSSpinLock* apLock, unsigned int aLockCount);
// BSInputEventQueue::RestartTimeCount  src: PDB 1.10.155
void BSInputEventQueue_RestartTimeCount(unsigned __int64 aQueue, HelpMessageManager* aManager);
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

// After a load: locks the help message array, restarts the display timer
// when an active message survives the load, then releases the lock.
void HelpMessageManager::FinishLoadGame(void* aUnused)
{
    BSSpinLock* pHelpMessageArrayLock = &HelpMessageArrayLock;
    BSSpinLock_Lock(pHelpMessageArrayLock, 0);

    if (ActiveArray_iSize != 0)
        BSInputEventQueue_RestartTimeCount(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, this);

    if (pHelpMessageArrayLock != nullptr)
    {
        unsigned int uiLockCount = pHelpMessageArrayLock->lockCount;
        unsigned int uiNewCount = uiLockCount - 1;
        if (uiNewCount == 0)
        {
            pHelpMessageArrayLock->owningThread = uiNewCount;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&pHelpMessageArrayLock->lockCount, uiNewCount, uiLockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&pHelpMessageArrayLock->lockCount);
        }
    }
}

// @f4 0x141277320  game/interface/HelpMessageManager.cpp:296
namespace ns_HelpMessageManager_EndCurrentShowing {
struct HelpMessageData
{
    char pad00[0x2c];
    uint32_t field2c;
    char pad30[8];
    bool field38;
    char pad39[7];
};

class HelpMessageManager
{
public:
    void EndCurrentShowing();

    char pad00[0x20];
    BSTArrayHeapAllocator activeAllocator;      // 0x20
    BSTArrayBase activeArray;                   // 0x30 (size)
    uint32_t pad34;
    uint32_t uiCurrentMessageIndex;             // 0x38
    int iCurrentMessageGroup;                   // 0x3c
    BSSpinLock HelpMessageArrayLock;            // 0x40
    bool QueueRefreshDescriptions;              // 0x48

    HelpMessageData* At(uint32_t i) { return &static_cast<HelpMessageData*>(activeAllocator.data)[i]; }
};

// src: PC_PDB_2019 0x141277320
void HelpMessageManager::EndCurrentShowing()
{
    BSAutoLock<BSSpinLock> autoLock(HelpMessageArrayLock);
    if (uiCurrentMessageIndex < activeArray.size)
    {
        if (At(uiCurrentMessageIndex)->field2c == 0)
            At(uiCurrentMessageIndex)->field38 = false;
        uiCurrentMessageIndex = 0xffffffff;
    }
}
}   // namespace ns_HelpMessageManager_EndCurrentShowing

// @f4 0x141277470  game/interface/HelpMessageManager.cpp:172
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

// Marks the flag at 0x38 and reports success.
int HelpMessageManager_ProcessEvent(UnkObject* obj)
{
    obj->unk38 = 1;
    return Continue;
}

// @f4 0x141277480  game/interface/HelpMessageManager.cpp:59
namespace ns_HelpMessageManager_Data_ctor_BGSMessage {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);

    void* pData;
};

class BGSMessage {
public:
    unsigned int GetConvertedDescription(BSFixedString& arText) const;
};


class HelpMessageManager {
public:
    class Data {
    public:
        Data(const BGSMessage* apMsg, const BSFixedString& arEvent, float afDuration, float afInterval, int aiMaxTimes, const BSFixedString& arContext, int aiGroup);

        const BGSMessage* pMessageForm;              // 0x00
        BSFixedString strEvent;                      // 0x08
        BSFixedString strMsg;                        // 0x10
        BSFixedString strContext;                    // 0x18
        float fDuration;                             // 0x20
        float fInterval;                             // 0x24
        float fTimeElapsed;                          // 0x28
        unsigned int uiShowingsLeft;                 // 0x2C
        unsigned int uiMessageConversionFailures;    // 0x30
        int iGroup;                                  // 0x34
        bool bActive;                                // 0x38
        bool bGenerateCompletionEvent;               // 0x39
    };
};

// src: PC_PDB_2019 0x141277480
// A help message entry: a non-positive duration means "until dismissed", a non-positive count means "always".
HelpMessageManager::Data::Data(const BGSMessage* apMsg, const BSFixedString& arEvent, float afDuration, float afInterval, int aiMaxTimes, const BSFixedString& arContext, int aiGroup)
    : pMessageForm(apMsg),
      strEvent(arEvent),
      strMsg(),
      strContext(arContext),
      fDuration(afDuration > 0.0f ? afDuration : FLT_MAX),
      fInterval(afInterval),
      fTimeElapsed(0.0f),
      uiShowingsLeft(aiMaxTimes > 0 ? aiMaxTimes : -1),
      uiMessageConversionFailures(0),
      iGroup(aiGroup),
      bActive(true),
      bGenerateCompletionEvent(true)
{
    if (pMessageForm)
        uiMessageConversionFailures = pMessageForm->GetConvertedDescription(strMsg);
}
}   // namespace ns_HelpMessageManager_Data_ctor_BGSMessage

// @f4 0x141277530  game/interface/HelpMessageManager.cpp:65
uint32_t BGSMessage_GetConvertedDescription(char*, char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void HelpMessageManager_Data_GetConvertedDescriptionFromMessageForm(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        uint32_t result2 = BGSMessage_GetConvertedDescription(value1, (self + 0x10));
        *reinterpret_cast<uint32_t*>((self + 0x30)) = result2;
    }
}

// @f4 0x141277600  game/interface/HelpMessageManager.cpp:318
namespace ns_HelpMessageManager_Data_SaveGame {

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveString(const char* apString, uint32_t auiFlags);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = iBufferPosition + sizeof(T);
                if (uiSize > iBufferSize)
                    ExpandBuffer(uiSize);
                *(T*)(Buffer + iBufferPosition) = copy;
                iBufferPosition = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* Buffer;         // 08
    uint32_t iBufferSize;    // 10
    uint32_t iBufferPosition;        // 14
};


class BGSMessage;

// src: PC_PDB_2019
class HelpMessageManager
{
public:
    // src: PC_PDB_2019
    class Data
    {
    public:
        void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

        const BGSMessage* pMessageForm;         // 00
        BSFixedString strEvent;                 // 08
        BSFixedString strMsg;                   // 10
        BSFixedString strContext;               // 18
        float fDuration;                        // 20
        float fInterval;                        // 24
        float fTimeElapsed;                     // 28
        uint32_t uiShowingsLeft;                // 2c
        uint32_t uiMessageConversionFailures;   // 30
        int32_t iGroup;                         // 34
        bool bActive;                           // 38
        bool bGenerateCompletionEvent;          // 39
    };
};

// src: PC_PDB_2019 0x141277600
void HelpMessageManager::Data::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveString(strEvent.QString(), 0);
    apSaveGameBuffer->SaveString(strMsg.QString(), 0);
    apSaveGameBuffer->Write(fDuration);
    apSaveGameBuffer->Write(fInterval);
    apSaveGameBuffer->Write(uiShowingsLeft);
    apSaveGameBuffer->Write(fTimeElapsed);
    apSaveGameBuffer->SaveString(strContext.QString(), 0);
    apSaveGameBuffer->Write(iGroup);
    apSaveGameBuffer->SaveFormID((const TESForm*)pMessageForm, 0);
    apSaveGameBuffer->Write(bActive);
    apSaveGameBuffer->Write(bGenerateCompletionEvent);
}
}   // namespace ns_HelpMessageManager_Data_SaveGame

// @f4 0x1412777a0  game/interface/HelpMessageManager.cpp:348
namespace ns_HelpMessageManager_Data_LoadGame {
TESForm* TESForm_GetFormByNumericID(unsigned);struct BGSLoadGameBuffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*);void BGSLoadGameBuffer_LoadFormID(unsigned*);};
BGSMessage* ReadMessage(BGSLoadGameBuffer*b){unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);return dynamic_cast<BGSMessage*>(TESForm_GetFormByNumericID(id));}
struct Data{BGSMessage* pMessageForm;void*strEvent;void*strMsg;void*strContext;unsigned fDuration,fInterval,fTimeElapsed,uiShowingsLeft,uiMessageConversionFailures,iGroup;unsigned char bActive,bGenerateCompletionEvent;void HelpMessageManager_Data_LoadGame(BGSLoadGameBuffer*);};
void Data::HelpMessageManager_Data_LoadGame(BGSLoadGameBuffer*apLoadGameBuffer){apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA_BSFixedString(&strEvent);apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA_BSFixedString(&strMsg);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fDuration,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fInterval,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&uiShowingsLeft,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&fTimeElapsed,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA_BSFixedString(&strContext);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&iGroup,4,4);pMessageForm=ReadMessage(apLoadGameBuffer);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bActive,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bGenerateCompletionEvent,1,1);}
}   // namespace ns_HelpMessageManager_Data_LoadGame

// @f4 0x1412778c0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int HelpMessageManager_lambda_987a7f71_operator_call(void* self, Closable21e* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1412778f0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int HelpMessageManager_lambda_987a7f71_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x141277930  game/interface/HelpMessageManager.cpp:190
uint32_t BGSMessage_GetConvertedDescription(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HelpMessageManager_lambda_94bd1de9_operator_call(char* self, char* arData)
{
    char* value1 = *reinterpret_cast<char**>(arData);
    if (value1 != 0) {
        uint32_t result2 = BGSMessage_GetConvertedDescription(value1, (arData + 0x10));
        *reinterpret_cast<uint32_t*>((arData + 0x30)) = result2;
    }
    return 1;
}

// @f4 0x141277a10  bscore/bstarrayalg.h:197
namespace ns_Find_BGSMessage {
struct Entry
{
    uint64_t pMessageForm;
    uint8_t unknown008[0x38];
};

struct BSTArray_HelpMessageManager_Data
{
    Entry* pBuffer;
    uint8_t unknown008[8];
    uint32_t iSize;
};

struct SearchValue
{
    uint64_t value;
};

int Find_BGSMessage(BSTArray_HelpMessageManager_Data* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t isize = arArray->iSize;
    int result = -1;
    for (; aiStartIndex < isize && result == -1; ++aiStartIndex)
    {
        if (arArray->pBuffer[aiStartIndex].pMessageForm == arValue->value)
            result = aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BGSMessage

// @f4 0x141277a60  bscore/bstarrayalg.h:197
uint32_t Find_HelpMessageManager_Data(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t isize = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < isize && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arr + 0) + i * 64ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x141277ab0  bscore/bstarrayalg.h:220
namespace ns_Find_HelpMessageManager_Data_BSTArrayHeapAllocator_BGSMessage {
struct Element
{
    uint64_t pMessageForm;
    uint64_t strEvent;
    uint64_t strMsg;
    uint64_t strContext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct BSTArray_HelpMessageManager_Data
{
    Element* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;
};

uint32_t Find_HelpMessageManager_Data_BSTArrayHeapAllocator_BGSMessage(BSTArray_HelpMessageManager_Data* arArray, uint64_t* arValue)
{
    uint32_t found = UINT32_MAX;
    uint32_t count = arArray->iSize;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (arArray->pBuffer[index].pMessageForm == *arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_HelpMessageManager_Data_BSTArrayHeapAllocator_BGSMessage

// @f4 0x141277b00  bscore/bstarrayalg.h:220
namespace ns_Find_HelpMessageManager_Data_BSTArrayHeapAllocator_BSFixedString {

// HelpMessageManager::Data is 64 bytes with a BSFixedString member at offset 8
// src: PDB 1.10.155
struct HelpMessageData {
    char pad0[8];
    BSFixedString message;  // +0x08
    char padMessage[52];    // total = 0x40
};

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>  src: PDB 1.10.155
class HelpMessageDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Find<HelpMessageManager::Data, BSTArrayHeapAllocator, BSFixedString>  src: PDB 1.10.155
int Find_HelpMessageManager_Data_BSTArrayHeapAllocator_BSFixedString(const HelpMessageDataArray* arArray, const BSFixedString* arValue)
{
    unsigned int iSize = arArray->size;
    int result = -1;
    unsigned int i = 0;
    if (iSize != 0)
    {
        unsigned __int64 byteOffset = 0;
        do
        {
            if (result != -1)
                break;
            if (((HelpMessageData*)((char*)arArray->data + byteOffset))->message.pData == arValue->pData)
                result = i;
            ++i;
            byteOffset += 64;
        }
        while (i < iSize);
    }
    return result;
}
}   // namespace ns_Find_HelpMessageManager_Data_BSTArrayHeapAllocator_BSFixedString

// @f4 0x141277b50  game/interface/HelpMessageManager.h:119
namespace ns_HelpMessageManager_FindDataAndPreventCompletionEvent_BGSMessage {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};


uint32_t HelpMessageManager_FindDataAndPreventCompletionEvent_BGSMessage(int64_t self,int64_t *aTargetValue)
{
  uint32_t *value1;
  uint32_t activeArray_iSize;
  int64_t index2;
  uint32_t value4;
  uint32_t index;

  value1 = (uint32_t *)(self + 0x40);
  SpinLockGuard guard((BSSpinLock *)(value1));
  activeArray_iSize = ((fields::HelpMessageManager *)self)->ActiveArray_iSize;
  value4 = 0xffffffff;
  index = 0;
  if (activeArray_iSize != 0) {
    index2 = 0;
    do {
      if (value4 != 0xffffffff) break;
      if (*(int64_t *)(index2 + *(int64_t *)&((fields::HelpMessageManager *)self)->ActiveArray_pBuffer) == *aTargetValue) {
        value4 = index;
      }
      index = index + 1;
      index2 = index2 + 0x40;
    } while (index < activeArray_iSize);
  }
  if (value4 < activeArray_iSize) {
    *(uint8_t *)((uint64_t)value4 * 0x40 + 0x39 + *(int64_t *)&((fields::HelpMessageManager *)self)->ActiveArray_pBuffer) = 0;
  }

  return value4;
}
}   // namespace ns_HelpMessageManager_FindDataAndPreventCompletionEvent_BGSMessage

// @f4 0x141277c10  game/interface/HelpMessageManager.h:119
namespace ns_HelpMessageManager_FindDataAndPreventCompletionEvent_BSFixedString {
namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return this->size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};




class HelpMessageManager : public BSInputEventReceiver, public BSTEventSink<ControlsRemappedEvent> {
public:
    class Data {
    public:

        uint64_t uiData00;
        BSFixedString kMessage;  // +0x08
        uint8_t auiData10[0x29];
        bool bSendCompletionEvent;  // +0x39
        uint8_t auiData3A[6];
    };

    template <class T>
    uint32_t FindDataAndPreventCompletionEvent(const T& aTargetValue);

    uint64_t uiSingleton18;  // +0x18: BSTSingletonSDM base
    BSTArray<Data, BSTArrayHeapAllocator> ActiveArray;  // +0x20
    uint32_t uiCurrentMessageIndex;  // +0x38
    int32_t iCurrentMessageGroup;  // +0x3C
    BSSpinLock HelpMessageArrayLock;  // +0x40
    bool QueueRefreshDescriptions;  // +0x48
};

// src: PC_PDB_2019 0x141277c10
template <>
uint32_t HelpMessageManager::FindDataAndPreventCompletionEvent<BSFixedString>(const BSFixedString& aTargetValue)
{
    BSAutoLock<BSSpinLock> autoLock(HelpMessageArrayLock);
    uint32_t uiFound = (uint32_t)-1;
    BSTArray<Data, BSTArrayHeapAllocator>& rActiveArray = ActiveArray;
    for (uint32_t uiIndex = 0; uiIndex < rActiveArray.GetSize() && uiFound == (uint32_t)-1; ++uiIndex) {
        if (ActiveArray[uiIndex].kMessage == aTargetValue)
            uiFound = uiIndex;
    }
    if (uiFound < rActiveArray.GetSize())
        ActiveArray[uiFound].bSendCompletionEvent = false;
    return uiFound;
}
}   // namespace ns_HelpMessageManager_FindDataAndPreventCompletionEvent_BSFixedString

// @f4 0x141277cd0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_HelpMessageManager {
struct Element
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint8_t unknown010[0x20];
    uint32_t unknown030;
    uint8_t unknown034[0xC];
};

struct Container
{
    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

extern "C" uint32_t BGSMessage_GetConvertedDescription(void* object, uint8_t* buffer);

uint32_t BSTArray_ForEach_HelpMessageManager(Container* container)
{
    Element* begin = container->count == 0 ? 0 : container->data;
    Element* end = container->count == 0 ? 0 : container->data + container->count;
    for (Element* element = begin; element != end; ++element)
    {
        if (element->unknown000)
            element->unknown030 = BGSMessage_GetConvertedDescription(element->unknown000, element->unknown010);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_HelpMessageManager

// @f4 0x141277d30  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMessage_HelpMessageManager {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMessage; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSMessage_HelpMessageManager(Reader* reader, BGSMessage** arpForm)
{
    uint32_t iformID = 0;
    bool bresult = BGSLoadGameBuffer_LoadFormID(reader, &iformID);
    *arpForm = dynamic_cast<BGSMessage*>(TESForm_GetFormByNumericID(iformID));
    return bresult;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMessage_HelpMessageManager

// @f4 0x141277db0
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* HelpMessageManager_Data_ctor(char* self, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(self) = value1;
    BSFixedString_ctor_2((self + 0x8), (arg1 + 0x8));
    BSFixedString_ctor_2((self + 0x10), (arg1 + 0x10));
    BSFixedString_ctor_2((self + 0x18), (arg1 + 0x18));
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((self + 0x20)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((self + 0x24)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((self + 0x28)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((self + 0x2C)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x30));
    *reinterpret_cast<uint32_t*>((self + 0x30)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x34));
    *reinterpret_cast<uint32_t*>((self + 0x34)) = value10;
    uint8_t value11 = *((arg1 + 0x38));
    *((self + 0x38)) = value11;
    uint8_t value12 = *((arg1 + 0x39));
    *((self + 0x39)) = value12;
    return self;
}

// @f4 0x141277e30  game/interface/HelpMessageManager.h:73
namespace ns_HelpMessageManager_Data_ctor_2 {
struct Data {
    uint64_t pMessageForm;
    uint64_t strEvent;
    uint64_t strMsg;
    uint64_t strContext;
    float fDuration;
    float fInterval;
    float fTimeElapsed;
    int32_t uiShowingsLeft;
    int32_t uiMessageConversionFailures;
    int32_t iGroup;
    uint8_t bActive;
    uint8_t bGenerateCompletionEvent;
};

void BSFixedString_ctor(void* object);

Data* HelpMessageManager_Data_ctor_2(Data* record)
{
    record->pMessageForm = 0;
    BSFixedString_ctor(&record->strEvent);
    BSFixedString_ctor(&record->strMsg);
    BSFixedString_ctor(&record->strContext);
    record->fDuration = 3.402823466e+38f;
    record->fInterval = 3.402823466e+38f;
    record->fTimeElapsed = 0.0f;
    record->uiShowingsLeft = -1;
    record->iGroup = 0;
    record->bActive = 1;
    record->bGenerateCompletionEvent = 1;
    return record;
}
}   // namespace ns_HelpMessageManager_Data_ctor_2

// @f4 0x141277f40  bscore/BSTArray.inl:584
// src: PDB 1.10.155 name BSTArray::Add.
extern void BSTArray_ConstructItems_HelpMessageManager(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t BSTArray_Data_BSTArrayHeapAllocator_Add(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t iindex = entries->AddUninitialized(callback, heap->capacity, 0x40);
    if (iindex != UINT32_MAX) {
        BSTArray_ConstructItems_HelpMessageManager(fields, iindex, 1, value);
    }
    return iindex;
}

// @f4 0x141277fb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_AddUninitialized {
struct HelpMessageManager_Data;  // HelpMessageManager::Data

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
struct HelpMessageManager_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HelpMessageManager_DataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(HelpMessageManager::Data) */);
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141277ff0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_HelpMessageManager {
struct BSFixedString_ctor_
{
	const char* pData;
};

void BSFixedString_ctor(BSFixedString_ctor_* self) throw();

struct HelpMessageManager_Data
{
	HelpMessageManager_Data() throw()
		: pMessageForm(0)
	{
		BSFixedString_ctor(&strEvent);
		BSFixedString_ctor(&strMsg);
		BSFixedString_ctor(&strContext);
		fDuration = 3.402823466e+38f;
		fInterval = 3.402823466e+38f;
		fTimeElapsed = 0.0f;
		uiShowingsLeft = -1;
		iGroup = 0;
		bActive = true;
		bGenerateCompletionEvent = true;
	}

	void* pMessageForm;                            // 0x00
	BSFixedString_ctor_ strEvent;      // 0x08
	BSFixedString_ctor_ strMsg;      // 0x10
	BSFixedString_ctor_ strContext;      // 0x18
	float fDuration;                            // 0x20
	float fInterval;                            // 0x24
	float fTimeElapsed;                            // 0x28
	int32_t uiShowingsLeft;                          // 0x2c
	uint32_t uiMessageConversionFailures;                         // 0x30
	uint32_t iGroup;                         // 0x34
	bool bActive;                             // 0x38
	bool bGenerateCompletionEvent;                             // 0x39
	char pad3a[6];
};

struct BSTArray_HelpMessageManager_Data
{
	void BSTArray_ConstructDefaultItems_HelpMessageManager(uint32_t first, uint32_t count) throw();

	HelpMessageManager_Data* pBuffer;
};

void BSTArray_HelpMessageManager_Data::BSTArray_ConstructDefaultItems_HelpMessageManager(uint32_t aiStartIndex, uint32_t aiCount) throw()
{
	HelpMessageManager_Data* ploc = pBuffer + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++ploc)
		new (ploc) HelpMessageManager_Data();
}
}   // namespace ns_BSTArray_ConstructDefaultItems_HelpMessageManager

// @f4 0x141278080  bscore/BSTArray.inl:1478
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_MoveItems {
struct HelpMessageManager_Data;  // HelpMessageManager::Data

// BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
struct HelpMessageManager_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HelpMessageManager_DataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 64  /* sizeof(HelpMessageManager::Data) */);
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_MoveItems

// @f4 0x1412780c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_Remove {
class BGSMessage;
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*);
class BSFixedString {
    const char* pData;
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
};
class HelpMessageManager {
public:
    class Data {
        const BGSMessage* pMessageForm;
        BSFixedString strEvent, strMsg, strContext;
        float fDuration, fInterval, fTimeElapsed;
        unsigned uiShowingsLeft, uiMessageConversionFailures;
        int iGroup;
        bool bActive, bGenerateCompletionEvent;
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x1412780c0
void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef HelpMessageManager::Data Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_Remove

// @f4 0x142ac8c30  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
