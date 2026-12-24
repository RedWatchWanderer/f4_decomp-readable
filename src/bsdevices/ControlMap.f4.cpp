// Functions of bsdevices/ControlMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include <string.h>
#include <io.h>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141b27a00
namespace ns_ControlMap_SwitchGamepadBindings {
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool IsGood() const;
  size_t m_uiAbsoluteCurrentPos;
};
class NiMemStream : public NiBinaryStream {
public:
  NiMemStream(void *, size_t);
  virtual ~NiMemStream();
  char *m_pBuffer;
  size_t m_uiPos, m_uiEnd, m_uiAllocSize;
  bool m_bUserMemory, m_bFreeze;
};
extern unsigned __int64 NiBinaryStream_GetLine(NiBinaryStream *, char *, size_t);
extern char GamepadStringTranslationTable[];
enum PC_GAMEPAD_TYPE : int;
class ControlMap {
public:
  struct UserEventMapping {
    const char *eventID;
    int inputKey;
    unsigned char byIndexInContext;
    bool remappable, linked;
    int userEventGroupFlag;
  };
  struct MappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    UserEventMapping *begin() const {
      return size == 0 ? 0 : static_cast<UserEventMapping *>(data);
    }
    UserEventMapping *end() const {
      return size == 0 ? 0 : static_cast<UserEventMapping *>(data) + size;
    }
  };
  struct InputContext {
    MappingArray deviceMappings[3];
  };
  char singleton;
  InputContext *pControlMapA[33];
  char contextState[52];
  PC_GAMEPAD_TYPE pcGamePadMapType;
  void SwitchGamepadBindings(PC_GAMEPAD_TYPE);

protected:
  static int MappingsValueCompFunc(const UserEventMapping &,
                                   const UserEventMapping &);
};
typedef int (*MappingComparator)(const ControlMap::UserEventMapping &,
                                 const ControlMap::UserEventMapping &);
extern unsigned ArrayPartitionRecursive_ControlMap(ControlMap::MappingArray &,
                              const MappingComparator &, unsigned, unsigned);
extern void ArrayQuickSortRecursive_ControlMap(ControlMap::MappingArray &, const MappingComparator &,
                          unsigned, unsigned);
extern void ControlMap_RefreshLinkedMappings(ControlMap *);
// src: PC_PDB_2019 0x141b27a00
void ControlMap::SwitchGamepadBindings(PC_GAMEPAD_TYPE aGamePadToUse) {
  NiMemStream stream(GamepadStringTranslationTable, 257);
  NiBinaryStream &arStream = stream;
  if (!arStream.IsGood() || pcGamePadMapType == aGamePadToUse)
    return;
  char pbufferA[1024] = {0}, tempString[1024];
  unsigned row = 1;
  unsigned uihardwareVal = 0;
  char *context = 0;
  unsigned translationTable[2][32] = {0};
  while (NiBinaryStream_GetLine(&arStream, pbufferA, sizeof(pbufferA))) {
    if (pbufferA[0] && !(pbufferA[0] == '/' && pbufferA[1] == '/') &&
        pbufferA[0] != ' ' && pbufferA[0] != '\t' && pbufferA[0] != '\n' &&
        pbufferA[0] != '\r') {
      strncpy_s(tempString, sizeof(tempString), pbufferA,
                sizeof(tempString) - 1);
      tempString[1023] = 0;
      char *token = strtok_s(tempString, "\t\r", &context);
      if (token != NULL) {
        sscanf_s(token, "%x", &uihardwareVal);
        translationTable[0][row] = uihardwareVal;
      }
      for (int col = 1; col < 2; ++col) {
        token = strtok_s(0, "\t\r", &context);
        if (token != NULL) {
          sscanf_s(token, "%x", &uihardwareVal);
          translationTable[col][row] = uihardwareVal;
        }
      }
    }
    ++row;
  }
  for (InputContext *pcontext : pControlMapA) {
    MappingArray &mappings = pcontext->deviceMappings[2];
    for (UserEventMapping &mapping : mappings) {
      for (int i = 0; i < 32; ++i) {
        if (translationTable[pcGamePadMapType][i] ==
            static_cast<unsigned>(mapping.inputKey)) {
          mapping.inputKey = translationTable[aGamePadToUse][i];
          break;
        }
      }
    }
    MappingComparator compare = MappingsValueCompFunc;
    if (mappings.size > 1) {
      unsigned last = mappings.size - 1;
      if (last) {
        unsigned pivot = ArrayPartitionRecursive_ControlMap(mappings, compare, 0, last);
        if (pivot)
          ArrayQuickSortRecursive_ControlMap(mappings, compare, 0, pivot - 1);
        if (pivot < mappings.size - 1)
          ArrayQuickSortRecursive_ControlMap(mappings, compare, pivot + 1, last);
      }
    }
  }
  ControlMap_RefreshLinkedMappings(this);
  pcGamePadMapType = aGamePadToUse;
}
}   // namespace ns_ControlMap_SwitchGamepadBindings

// @f4 0x141b27e60
namespace ns_ControlMap_SaveRemappings {
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char* lpFileName);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const { return !size ? 0 : (T*)data; }
    T* end() const { return !size ? 0 : (T*)data + size; }
};

class NiFile {
public:
    enum OpenMode {
        READ_ONLY,
        WRITE_ONLY,
        APPEND_ONLY
    };
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int aiOffset);
    virtual size_t GetPosition() const;
    virtual void GetBufferSize(size_t* apSize) const;
    virtual void SetEndianSwap(bool abDoSwap);
    virtual size_t DoWrite(const void* apBuffer, size_t auiTotalBytes);

    size_t Write(const void* apBuffer, size_t auiTotalBytes) {
        size_t uiWritten = DoWrite(apBuffer, auiTotalBytes);
        uiAbsoluteCurrentPos += uiWritten;
        return uiWritten;
    }

    size_t uiAbsoluteCurrentPos;
};

class BSFile : public NiBinaryStream {
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, size_t auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual bool Open(bool abTestOnly, bool abRelative);

    uint8_t aData[0x1a0];
};

template <class T, class Allocator>
class BSTSingletonSDM {
public:
    void* pSingletonPad;
};

struct BSTSingletonSDMOpStaticBuffer {
};

struct UserEventMapping {
    BSFixedString eventID;
    int32_t inputKey;
    uint8_t modifier;
    bool remappable;
    uint8_t pad0E[0xa];
};

namespace UserEvents {
    enum INPUT_CONTEXT_ID {
        ICID_MAIN_GAMEPLAY
    };
    enum INPUT_DEVICE {
        INPUT_DEVICE_KEYBOARD,
        INPUT_DEVICE_MOUSE,
        INPUT_DEVICE_GAMEPAD,
        INPUT_DEVICE_TOTAL
    };
}

enum PC_GAMEPAD_TYPE {
    PC_GAMEPAD_TYPE_DIRECT_X
};

extern char BSUtilities_pPersonalPath[];
extern const char* sControlsRemapFile_uValue_str;

class ControlMap : public BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer> {
public:
    struct InputContext {
        BSTArray<UserEventMapping> DeviceMappingsA[UserEvents::INPUT_DEVICE_TOTAL];
    };
    struct LinkedMapping {
        uint8_t aData[0x20];
    };

    void SaveRemappings();
    void RefreshLinkedMappings();

    InputContext* pControlMapA[33];
    BSTArray<LinkedMapping> LinkedMappingsA;
    BSTArray<UserEvents::INPUT_CONTEXT_ID> ContextPriorityStack;
    uint8_t byTextEntryCount;
    bool bIgnoreKeyboardMouse;
    bool bIgnoreActivateDisabledEvents;
    PC_GAMEPAD_TYPE pcGamePadMapType;
};

// src: PC_PDB_2019 0x141b27e60
void ControlMap::SaveRemappings()
{
    char dataArr[512] = { 0 };
    char customMappingFile[260];
    strcpy_s(customMappingFile, BSUtilities_pPersonalPath);
    strcat_s(customMappingFile, sControlsRemapFile_uValue_str);
    if (_access(customMappingFile, 0) != -1)
        DeleteFileA(customMappingFile);
    BSFile remapFile(customMappingFile, NiFile::WRITE_ONLY, 0x2800, false);
    if (remapFile.Open(false, false)) {
        for (uint32_t i = 0; i < UserEvents::INPUT_DEVICE_TOTAL; ++i) {
            dataArr[0] = 5;
            uint16_t uiIndex = 3;
            const BSTArray<UserEventMapping>& mappings = pControlMapA[UserEvents::ICID_MAIN_GAMEPLAY]->DeviceMappingsA[i];
            for (UserEventMapping* pMapping = mappings.begin(), *pEnd = mappings.end(); pMapping != pEnd && uiIndex < 512; ++pMapping) {
                if (pMapping->remappable) {
                    dataArr[uiIndex++] = pMapping->modifier;
                    dataArr[uiIndex++] = (char)(pMapping->inputKey >> 24);
                    dataArr[uiIndex++] = (char)(pMapping->inputKey >> 16);
                    dataArr[uiIndex++] = (char)(pMapping->inputKey >> 8);
                    dataArr[uiIndex++] = (char)pMapping->inputKey;
                }
            }
            dataArr[2] = (char)uiIndex;
            dataArr[1] = (char)(uiIndex >> 8) & 0xf0;
            remapFile.Write(dataArr, uiIndex);
        }
    }
    RefreshLinkedMappings();
}
}   // namespace ns_ControlMap_SaveRemappings

// @f4 0x141b282d0
namespace ns_ControlMap_MapToUserEvent {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;   // 0x0
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

extern BSReadWriteLock nsControlMap_ContextArrayLock;
extern BSFixedString IDEvent_UnmappedEventSC;

enum INPUT_DEVICE { };

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    INPUT_DEVICE eDevice;     // 0x8
    int _DeviceID;            // 0xc
    int eEventType;           // 0x10
    InputEvent* pNext;        // 0x18
    unsigned int uiTimeCode;  // 0x20
    int eHandled;             // 0x24
};

class DeviceConnectEvent : public InputEvent {
public:
    bool bConnected;          // 0x28
};

class IDEvent : public InputEvent {
public:
    BSFixedString strUserEvent;   // 0x28
    unsigned int uiIdCode;        // 0x30
    bool bDisabled;               // 0x34
};

template <class T>
class ArrayReverseIterator {
public:
    explicit ArrayReverseIterator(T* apCurrent) : pCurrent(apCurrent) {}
    ~ArrayReverseIterator() {}
    bool operator!=(const ArrayReverseIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    ArrayReverseIterator& operator++()
    {
        --pCurrent;
        return *this;
    }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
inline ArrayReverseIterator<T> ArrayRBegin(BSTArray<T, Allocator>& arArray)
{
    return ArrayReverseIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.data) + (arArray.size - 1));
}

template <class T, class Allocator>
inline ArrayReverseIterator<T> ArrayREnd(BSTArray<T, Allocator>& arArray)
{
    return ArrayReverseIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.data) - 1);
}

namespace UserEvents {
    enum INPUT_CONTEXT_ID { };
}

class ControlMap {
public:
    struct UserEventMapping {
        UserEventMapping() : byIndexInContext(0), bRemappable(0), bLinked(0), iLinkedMappingIndex(-1) {}

        BSFixedString strEventID;        // 0x0
        unsigned int uiInputKey;         // 0x8
        unsigned char byIndexInContext;  // 0xc
        bool bRemappable;                // 0xd
        bool bLinked;                    // 0xe
        int iLinkedMappingIndex;         // 0x10
    };

    struct InputContext {
        BSTArray<UserEventMapping, BSTArrayHeapAllocator> DeviceMappingsA[7];   // 0x0
    };

    void MapToUserEvent(InputEvent* apEvent);

protected:
    bool IsValidUserEvent(const UserEventMapping& arMapping, INPUT_DEVICE aeDevice) const;
    static int MappingsValueCompFunc(const UserEventMapping& arLeft, const UserEventMapping& arRight);

public:
    char cSingletonUnk00;                                                           // 0x0
    InputContext* pControlMapA[33];                                                 // 0x8
    BSTArray<void*, BSTArrayHeapAllocator> LinkedMappingsA;                         // 0x110
    BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator> ContextPriorityStack;   // 0x128
    unsigned char byTextEntryCount;                                                 // 0x140
    bool bIgnoreKeyboardMouse;                                                      // 0x141
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare, bool& abFound)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    abFound = false;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                abFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t SortedFind(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare)
{
    bool bFound;
    const uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, aKey, aCompare, bFound);
    return bFound ? uiIndex : 0xFFFFFFFF;
}

// src: PC_PDB_2019 0x141b282d0
void ControlMap::MapToUserEvent(InputEvent* apEvent)
{
    nsControlMap_ContextArrayLock.LockForRead();
    if (apEvent->eEventType == 5)
        bIgnoreKeyboardMouse = static_cast<DeviceConnectEvent*>(apEvent)->bConnected;
    if (apEvent->HasIDCode() && apEvent->QUserEvent() == BSShaderDataEmptyPath()) {
        IDEvent* pIDEvent = static_cast<IDEvent*>(apEvent);
        pIDEvent->strUserEvent = IDEvent_UnmappedEventSC;
        for (ArrayReverseIterator<UserEvents::INPUT_CONTEXT_ID> it = ArrayRBegin(ContextPriorityStack);
             apEvent->QUserEvent() == IDEvent_UnmappedEventSC && it != ArrayREnd(ContextPriorityStack); ++it) {
            InputContext* pContext = pControlMapA[*it];
            if (pContext) {
                const BSTArray<UserEventMapping, BSTArrayHeapAllocator>& rMappings = pContext->DeviceMappingsA[apEvent->eDevice];
                UserEventMapping mappingMatch;
                mappingMatch.uiInputKey = pIDEvent->uiIdCode;
                const uint32_t uiIndex = SortedFind(rMappings, mappingMatch, MappingsValueCompFunc);
                if (uiIndex != 0xFFFFFFFF) {
                    mappingMatch = ArrayAt(rMappings, uiIndex);
                    pIDEvent->strUserEvent = mappingMatch.strEventID;
                    pIDEvent->bDisabled = !IsValidUserEvent(mappingMatch, apEvent->eDevice);
                }
            }
        }
    }
    nsControlMap_ContextArrayLock.UnlockRead();
}
}   // namespace ns_ControlMap_MapToUserEvent

// @f4 0x141b28690
namespace ns_ControlMap_PopInputContext {
namespace UserEvents {
enum INPUT_CONTEXT_ID : int;
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

extern BSReadWriteLock nsControlMap_ContextArrayLock;

template <class T>
struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* entry) : entry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& other) : entry(other.entry) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return entry != other.entry; }
    const T& operator*() const { return *entry; }
    BSTArrayIterator& operator--()
    {
        --entry;
        return *this;
    }
    T* get() const { return entry; }

private:
    T* entry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    T* Data() const { return static_cast<T*>(this->data); }

public:
    typedef BSTArrayIterator<T> iterator;
    iterator rbegin() const
    {
        if (size == 0)
            return iterator(nullptr);
        return iterator(Data() + (size - 1));
    }

    iterator rend() const
    {
        if (size == 0)
            return iterator(nullptr);
        return iterator(Data() - 1);
    }

    void RemoveAt(iterator entry)
    {
        T* data = Data();
        const unsigned index = static_cast<unsigned>(entry.get() - data);
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class ControlMap {
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);

private:
    unsigned char controlState[0x128];
    BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator> contextPriorityStack;
};

// src: PC_PDB_2019 0x141b28690
bool ControlMap::PopInputContext(UserEvents::INPUT_CONTEXT_ID context)
{
    BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> guard(nsControlMap_ContextArrayLock);
    bool removed = false;
    for (BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> entry = contextPriorityStack.rbegin();
         !removed && entry != contextPriorityStack.rend(); --entry) {
        if (*entry == context) {
            contextPriorityStack.RemoveAt(entry);
            removed = true;
        }
    }
    return removed;
}
}   // namespace ns_ControlMap_PopInputContext

// @f4 0x141b29e90
namespace ns_ControlMap_DoRemapButton {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;   // 0x0
};

extern BSFixedString UserEvents_QLook_LookStr;
extern unsigned int UserEvents_QLook_local_static_guard;
extern const char string_396[];
void atexit_UserEvents_QLook_LookStr();

enum INPUT_DEVICE { };

namespace UserEvents {
    enum INPUT_CONTEXT_ID { };
}

class ControlMap {
public:
    struct UserEventMapping {
        UserEventMapping() : byIndexInContext(0), bRemappable(0), bLinked(0), iLinkedMappingIndex(-1) {}

        BSFixedString strEventID;        // 0x0
        unsigned int uiInputKey;         // 0x8
        unsigned char byIndexInContext;  // 0xc
        bool bRemappable;                // 0xd
        bool bLinked;                    // 0xe
        int iLinkedMappingIndex;         // 0x10
    };

    struct InputContext {
        BSTArray<UserEventMapping, BSTArrayHeapAllocator> DeviceMappingsA[7];   // 0x0
    };

protected:
    bool DoRemapButton(const BSFixedString& aEventID, INPUT_DEVICE aeDevice, int aiButtonID, BSFixedString& arNameMatch, int& arIDMatch);
    static bool MappingsNameEqualsFunc(const UserEventMapping& arMapping, const BSFixedString& arName);
    static int MappingsValueCompFunc(const UserEventMapping& arLeft, const UserEventMapping& arRight);

public:
    char cSingletonUnk00;                                                           // 0x0
    InputContext* pControlMapA[33];                                                 // 0x8
    BSTArray<void*, BSTArrayHeapAllocator> LinkedMappingsA;                         // 0x110
    BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator> ContextPriorityStack;   // 0x128
    unsigned char byTextEntryCount;                                                 // 0x140
    bool bIgnoreKeyboardMouse;                                                      // 0x141
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Allocator>
inline T& ArrayAt(BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    T* pData = static_cast<T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare, bool& abFound)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    abFound = false;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                abFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t SortedFind(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare)
{
    bool bFound;
    const uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, aKey, aCompare, bFound);
    return bFound ? uiIndex : 0xFFFFFFFF;
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t Find(const BSTArray<T, Allocator>& arArray, const Key& aKey, uint32_t auiStart, const Compare& aCompare)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = arArray.size;
    for (uint32_t i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (aCompare(ArrayAt(arArray, i), aKey))
            uiIndex = i;
    }
    return uiIndex;
}

template <class T, class Compare, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Compare& aCompare, uint32_t auiLow, uint32_t auiHigh);

template <class T, class Compare, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Compare& aCompare, uint32_t auiLow, uint32_t auiHigh)
{
    if (auiLow < auiHigh)
    {
        const uint32_t uiPivot = ArrayPartitionRecursive(arArray, aCompare, auiLow, auiHigh);
        if (uiPivot)
            ArrayQuickSortRecursive(arArray, aCompare, auiLow, uiPivot - 1);
        if (uiPivot < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, aCompare, uiPivot + 1, auiHigh);
    }
}

template <class T, class Compare, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, Compare aCompare)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, aCompare, 0, arArray.size - 1);
}

// src: PC_PDB_2019 0x141b29e90
bool ControlMap::DoRemapButton(const BSFixedString& aEventID, INPUT_DEVICE aeDevice, int aiButtonID, BSFixedString& arNameMatch, int& arIDMatch)
{
    bool bResult = false;
    uint32_t iMapping = 0xFFFFFFFF;
    uint32_t iMatch = 0xFFFFFFFF;
    BSTArray<UserEventMapping, BSTArrayHeapAllocator>* pMappings = 0;
    for (int i = 0; iMapping == 0xFFFFFFFF && i < 33; ++i) {
        pMappings = &pControlMapA[i]->DeviceMappingsA[aeDevice];
        iMapping = Find(*pMappings, aEventID, 0, MappingsNameEqualsFunc);
        if (iMapping != 0xFFFFFFFF && aiButtonID != 0xFF) {
            UserEventMapping matchItem;
            matchItem.uiInputKey = aiButtonID;
            iMatch = SortedFind(*pMappings, matchItem, MappingsValueCompFunc);
        }
    }

    if (pMappings && iMapping != 0xFFFFFFFF) {
        if (ArrayAt(*pMappings, iMapping).bRemappable && (iMatch == 0xFFFFFFFF || ArrayAt(*pMappings, iMatch).bRemappable))
            bResult = true;
        if (iMatch != 0xFFFFFFFF) {
            // Q14: the game's function-local static BSFixedString("Look") (0x145a591e0, guard 0x145a591e8, exit destructor
            // 0x142bc3aa0, literal 0x142ca2d0c) is not in the shared map yet, so its lazy initialisation is written out here.
            if (!(UserEvents_QLook_local_static_guard & 1)) {
                UserEvents_QLook_local_static_guard |= 1;
                new (&UserEvents_QLook_LookStr) BSFixedString(string_396);
                atexit(atexit_UserEvents_QLook_LookStr);
            }
            if (ArrayAt(*pMappings, iMatch).strEventID == UserEvents_QLook_LookStr)
                bResult = true;
        }
        if (bResult) {
            if (iMatch != 0xFFFFFFFF) {
                ArrayAt(*pMappings, iMatch).uiInputKey = ArrayAt(*pMappings, iMapping).uiInputKey;
                arNameMatch = ArrayAt(*pMappings, iMatch).strEventID;
            }
            arIDMatch = ArrayAt(*pMappings, iMapping).uiInputKey;
            ArrayAt(*pMappings, iMapping).uiInputKey = aiButtonID;
            ArrayQuickSort(*pMappings, MappingsValueCompFunc);
        }
    }
    return bResult;
}
}   // namespace ns_ControlMap_DoRemapButton

// @f4 0x141b2a920
namespace ns_BSTArray_ConstructItems_u_int_u_int_ControlMap_UserEventMapping {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct NamedSetting {
    BSFixedString name;
    uint32_t value;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t flagC;
    uint32_t extra;
};

struct NamedSettingArray {
    NamedSetting* data;
};

// Copy-constructs count settings from the template, starting at index.
void BSTArray_ConstructItems_u_int_u_int_ControlMap_UserEventMapping(NamedSettingArray* array, uint32_t index, uint32_t count, const NamedSetting& value) {
    NamedSetting* slot = array->data + index;
    for (uint32_t i = 0; i < count; ++i, ++slot) {
        new (slot) NamedSetting(value);
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_ControlMap_UserEventMapping
