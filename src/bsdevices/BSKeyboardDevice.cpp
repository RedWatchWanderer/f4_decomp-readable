// Functions of bsdevices/BSKeyboardDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

// @f4 0x141b31600  bsdevices/BSKeyboardDevice.cpp:23
extern "C" __declspec(dllimport) long strtol(const char* str, char** endptr, int base);

extern "C" uint32_t BSTScatterTableKernel_deadbeef_BSInputDevice;
extern "C" uint32_t BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;
extern "C" const char KeyboardMapString[];
extern "C" const char KeyboardMapLocaleDiffs_DE[];
extern "C" const char KeyboardMapLocaleDiffs_FR[];
extern "C" const char KeyboardMapLocaleDiffs_IT[];
extern "C" const char KeyboardMapLocaleDiffs_ES[];
extern "C" void* BSKeyboardDevice_vftable;

struct Device {
    void* vtbl;
    uint32_t eDeviceType;
    uint32_t _DeviceID;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t DeviceButtons_uiSize;
    uint32_t DeviceButtons_uiFree;
    uint32_t DeviceButtons_uiLastFree;
    void* DeviceButtons_pTerminator;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t ButtonNameIDMap_uiSize;
    uint32_t ButtonNameIDMap_uiFree;
    uint32_t ButtonNameIDMap_uiLastFree;
    void* ButtonNameIDMap_pTerminator;
    uint64_t unk60;
    uint32_t unk68;
    uint32_t unk6c;
};

struct LayoutData {
    uint64_t unk00;
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t m_pBuffer;
    uint64_t m_uiPos;
    uint64_t m_uiEnd;
    uint64_t m_uiAllocSize;
    uint64_t unk30;
};

void NiMemStream_ctor_uint64(LayoutData* dest, const char* source, size_t length);
void BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(Device* device, LayoutData* data);
void BSKeyboardDevice_LoadLocaleDiffsFromStream(Device* device, LayoutData* data);
void NiMemStream_dtor(LayoutData* data);

Device* BSKeyboardDevice_ctor(Device* device)
{
    device->eDeviceType = 0;
    device->_DeviceID = 0;
    (&device->DeviceButtons_pTerminator)[0] = &BSTScatterTableKernel_deadbeef_BSInputDevice;
    device->DeviceButtons_uiSize = 0;
    device->DeviceButtons_uiFree = 0;
    device->DeviceButtons_uiLastFree = 0;
    device->unk38 = 0;
    device->unk3c = 0;
    (&device->ButtonNameIDMap_uiSize)[0] = 0;
    device->ButtonNameIDMap_uiFree = 0;
    device->ButtonNameIDMap_uiLastFree = 0;
    (&device->unk68)[0] = 0;
    device->unk6c = 0;
    device->ButtonNameIDMap_pTerminator = &BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;
    device->vtbl = &BSKeyboardDevice_vftable;

    char klid[16];
    LayoutData diffStream;
    LayoutData stream;

    NiMemStream_ctor_uint64(&stream, KeyboardMapString, 0x56c);
    BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(device, &stream);

    char* lastchar = klid + 8;
    if (GetKeyboardLayoutNameA(klid)) {
        uint16_t layout = (uint16_t)strtol(klid, &lastchar, 16);
        const char* plocaleDiffString;
        switch (layout) {
        case 0x407: plocaleDiffString = KeyboardMapLocaleDiffs_DE; break;
        case 0x40c: plocaleDiffString = KeyboardMapLocaleDiffs_FR; break;
        case 0x410: plocaleDiffString = KeyboardMapLocaleDiffs_IT; break;
        case 0x80a: plocaleDiffString = KeyboardMapLocaleDiffs_ES; break;
        default: goto cleanup;
        }
        NiMemStream_ctor_uint64(&diffStream, plocaleDiffString, strlen(plocaleDiffString));
        BSKeyboardDevice_LoadLocaleDiffsFromStream(device, &diffStream);
        NiMemStream_dtor(&diffStream);
    }
cleanup:
    NiMemStream_dtor(&stream);
    return device;
}

// @f4 0x141b31740  bsdevices/BSKeyboardDevice.cpp:57
class BSFixedStringCS {
public:
  BSFixedStringCS() throw();
  BSFixedStringCS(const char *) throw();
  ~BSFixedStringCS() throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator=(BSFixedStringCS &&) throw();
  const char *pData;
};

class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool IsGood() const;
  unsigned __int64 GetLine(char *pBuffer, unsigned __int64 uiMaxBytes) throw();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue) throw();
}

template <class K, class V> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  void *hashPolicy;
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *find(const K &key) const throw() {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *result = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return result;
  }
  bool GetAt(const K &key, V &value) const throw() {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
};

class BSInputDevice {
public:
  struct InputButton {
    BSFixedStringCS strName;
    float fHeldDownSecs;
    unsigned uiKeyCode;
  };
  virtual void Initialize() = 0;
  int eDeviceType;
  int iDeviceID;
  BSTHashMap<unsigned, InputButton *> deviceButtons;
  BSTHashMap<BSFixedStringCS, unsigned> buttonNameIDMap;
};

class BSKeyboardDevice : public BSInputDevice {
protected:
  void LoadLocaleDiffsFromStream(NiBinaryStream &arStream);
};

// src: PC_PDB_2019 0x141b31740
void BSKeyboardDevice::LoadLocaleDiffsFromStream(NiBinaryStream &arStream) {
  if (!arStream.IsGood())
    return;
  char pbufferA[1024] = {0};
  char tempString[1024];
  while (arStream.GetLine(pbufferA, sizeof(pbufferA))) {
    char *pcontext = 0;
    BSFixedStringCS localeButtonName;
    unsigned uihardwareVal = 0;
    strncpy_s(tempString, sizeof(tempString), pbufferA, sizeof(tempString) - 1);
    tempString[1023] = 0;
    localeButtonName = BSFixedStringCS(strtok_s(tempString, "\t\r", &pcontext));
    sscanf_s(strtok_s(0, "\t\r", &pcontext), "%x", &uihardwareVal);
    InputButton *pbutton;
    if (deviceButtons.GetAt(uihardwareVal, pbutton))
      pbutton->strName = localeButtonName;
  }
}

// @f4 0x141b31910
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* p);
    void BSTScatterTableBase_dtor_BSInputDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSKeyboardDevice_scalar_deleting_dtor(Obj* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->m48);
    BSTScatterTableBase_dtor_BSInputDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
