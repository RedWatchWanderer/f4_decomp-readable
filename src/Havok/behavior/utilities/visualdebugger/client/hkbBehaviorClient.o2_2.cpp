// Functions of Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f45030
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbBehaviorClient_computeWorldSpaceTransform {
#define g_vectorfConstants g_vectorfConstants_2

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0xac];
  float m_elapsedSimulationTime;
  char m_pad1[0x10];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient : public hkReferencedObject {
public:
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void computeWorldSpaceTransform(hkUint64 characterId, unsigned short boneIndex, hkQsTransformf &out);
};

// src: PC_PDB_2019 0x141f45030
void hkbBehaviorClient::computeWorldSpaceTransform(hkUint64 characterId, unsigned short boneIndex, hkQsTransformf &out) {
  hkbClientCharacterState *state = getCharacterStateById(characterId);
  out.setIdentity();
  if (state && boneIndex < state->m_poseModelSpace.getSize())
    out.setMul(state->m_worldFromModel, state->m_poseModelSpace[boneIndex]);
}
}   // namespace ns_hkbBehaviorClient_computeWorldSpaceTransform
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f451c0
namespace ns_hkbBehaviorClient_getNodeInternalState {
struct LookupResult
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    void* target;
};

LookupResult* hkbBehaviorClient_getCharacterStateById(void* context, void* parameter, uint16_t value, void* extra);

int hkMapBase_getWithDefault_u_int64_u_int64(void* target, uint32_t value, int flags);

int hkbBehaviorClient_getNodeInternalState(void* context, void* parameter, uint16_t value, void* extra)
{
    LookupResult* result = hkbBehaviorClient_getCharacterStateById(context, parameter, value, extra);
    if (result) {
        void* target = result->target;
        uint32_t arg = value;
        return hkMapBase_getWithDefault_u_int64_u_int64(target, arg, 0);
    }
    return 0;
}
}   // namespace ns_hkbBehaviorClient_getNodeInternalState

// @f4 0x141f45240
namespace ns_hkbBehaviorClient_aiControlCancelPath {
// src: PC_PDB_2019 0x141f45240 hkbBehaviorClient::aiControlCancelPath
class hkReferencedObject {
public:
  virtual void vf0();
  unsigned int m_memSizeAndRefCount;
  hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject* obj);
};
class hkbAiControlCancelPathCommand : public hkReferencedObject {
public:
  virtual void vf0();
  unsigned long long m_id;
  hkbAiControlCancelPathCommand(unsigned long long id) : m_id(id) {}
};
class hkbBehaviorClient {
public:
  char pad[0x10];
  hkRemoteObjectClientSideListener m_listener; // 0x10
  void aiControlCancelPath(unsigned long long id);
};
void hkbBehaviorClient::aiControlCancelPath(unsigned long long id)
{
  hkbAiControlCancelPathCommand cmd(id);
  m_listener.sendObject(&cmd);
}
}   // namespace ns_hkbBehaviorClient_aiControlCancelPath

// @f4 0x141f45280
namespace ns_hkbBehaviorClient_receiveObjectCallback {
extern uint8_t hkbBehaviorEventsInfoClass[];
extern uint8_t hkbBehaviorGraphInternalStateInfoClass[];
extern uint8_t hkbBehaviorInfoClass[];
extern uint8_t hkbCharacterAddedInfoClass[];
extern uint8_t hkbCharacterInfoClass[];
extern uint8_t hkbCharacterSelectedInfoClass[];
extern uint8_t hkbCharacterSkinInfoClass[];
extern uint8_t hkbCharacterSteppedInfoClass[];
extern uint8_t hkbEventRaisedInfoClass[];
extern uint8_t hkbLinkedSymbolInfoClass[];
extern uint8_t hkbSimulationStateInfoClass[];
extern uint64_t hkClass_equals(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterAddedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSteppedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSkinInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleEventRaisedInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorGraphInternalStateInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleSimulationStateInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleLinkedSymbolInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleBehaviorEventsInfo(uint64_t, uint64_t);
extern void hkbBehaviorClient_handleCharacterSelectedInfo(uint64_t, uint64_t);

void hkbBehaviorClient_receiveObjectCallback(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  char value1;

  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterAddedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterAddedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSteppedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSteppedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSkinInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSkinInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbEventRaisedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleEventRaisedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbSimulationStateInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleSimulationStateInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbLinkedSymbolInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleLinkedSymbolInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorGraphInternalStateInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorGraphInternalStateInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbBehaviorEventsInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleBehaviorEventsInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
    return;
  }
  value1 = (char)hkClass_equals((uint64_t)(hkbCharacterSelectedInfoClass), (uint64_t)(argument3));
  if (value1 != '\0') {
    hkbBehaviorClient_handleCharacterSelectedInfo((uint64_t)(argument1 + -0x10), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_hkbBehaviorClient_receiveObjectCallback

// @f4 0x141f45c10
namespace ns_hkbBehaviorClient_handleCharacterSteppedInfo {
class hkbCharacterSteppedInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  float m_deltaTime;
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0xac];
  float m_elapsedSimulationTime;
  char m_pad1[0x10];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64, const char *, const void *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
};

extern void hkString_memCpy(void *dst, const void *src, int n) throw();

class hkbBehaviorClient : public hkReferencedObject {
public:
  char m_pad[0x20];
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info);
};

// src: PC_PDB_2019 0x141f45c10
void hkbBehaviorClient::handleCharacterSteppedInfo(const hkbCharacterSteppedInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_elapsedSimulationTime += info.m_deltaTime;
    state->m_worldFromModel = info.m_worldFromModel;
    state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
    hkString_memCpy(state->m_poseModelSpace.begin(), info.m_poseModelSpace.begin(), info.m_poseModelSpace.getSize() * 48);
    state->m_rigidAttachmentTransforms.setSize(info.m_rigidAttachmentTransforms.getSize());
    hkString_memCpy(state->m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.begin(), info.m_rigidAttachmentTransforms.getSize() * 48);
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->OnCharacterStepped(this, info.m_characterId, info.m_deltaTime);
  }
}
}   // namespace ns_hkbBehaviorClient_handleCharacterSteppedInfo

// @f4 0x141f46090
namespace ns_hkbBehaviorClient_handleCharacterSkinInfo {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() = 0;
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkContainerHeapAllocator_s_alloc;
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern void hkOstream_operator_shl_hkOStream_2(uint64_t, uint64_t);
extern uint64_t hkbBehaviorClient_getCharacterStateById(uint64_t, uint64_t);

void hkbBehaviorClient_handleCharacterSkinInfo(int64_t argument1,int64_t argument2)
{
  uint32_t value1;
  int value2;
  uint64_t *value3;
  int64_t *value4;
  int64_t value5;
  uint64_t value6;
  int64_t value7;
  int64_t value8;
  uint64_t *value9;
  int value10;
  int reqBytes;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  value5 = hkbBehaviorClient_getCharacterStateById((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
  if (value5 != 0) {
    value10 = 0;
    *(uint32_t *)(value5 + 0x18) = 0;
    *(uint32_t *)(value5 + 0x28) = 0;
    value1 = *(uint32_t *)(value5 + 0x1c);
    if ((int)(value1 & 0x3fffffff) < *(int *)(argument2 + 0x20)) {
      if ((value1 & 0x80000000) == 0) {
        ((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufFree(*(void **)(value5 + 0x10), (int)((value1 & 0x3fffffff) * 8));
      }
      reqBytes = *(int *)(argument2 + 0x20) << 3;
      value6 = (uint64_t)((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
      *(uint64_t *)(value5 + 0x10) = value6;
      *(int *)(value5 + 0x1c) = reqBytes / 8;
    }
    value2 = *(int *)(argument2 + 0x20);
    value7 = (int64_t)value2;
    value3 = *(uint64_t **)(value5 + 0x10);
    *(int *)(value5 + 0x18) = value2;
    value8 = *(int64_t *)(argument2 + 0x18);
    if (0 < value2) {
      value9 = value3;
      do {
        *value9 = *(uint64_t *)((value8 - (int64_t)value3) + (int64_t)value9);
        value7 = value7 + -1;
        value9 = value9 + 1;
      } while (value7 != 0);
    }
    value1 = *(uint32_t *)(value5 + 0x2c);
    if ((int)(value1 & 0x3fffffff) < *(int *)(argument2 + 0x30)) {
      if ((value1 & 0x80000000) == 0) {
        ((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufFree(*(void **)(value5 + 0x20), (int)((value1 & 0x3fffffff) * 8));
      }
      reqBytes = *(int *)(argument2 + 0x30) << 3;
      value6 = (uint64_t)((hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc)->bufAlloc(reqBytes);
      *(uint64_t *)(value5 + 0x20) = value6;
      *(int *)(value5 + 0x2c) = reqBytes / 8;
    }
    value2 = *(int *)(argument2 + 0x30);
    value8 = (int64_t)value2;
    value3 = *(uint64_t **)(value5 + 0x20);
    *(int *)(value5 + 0x28) = value2;
    value5 = *(int64_t *)(argument2 + 0x28);
    if (0 < value2) {
      value9 = value3;
      do {
        *value9 = *(uint64_t *)((value5 - (int64_t)value3) + (int64_t)value9);
        value8 = value8 + -1;
        value9 = value9 + 1;
      } while (value8 != 0);
    }
    if (0 < *(int *)(argument1 + 0x38)) {
      value5 = 0;
      do {
        value4 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x30));
        ((Callback3V)(*(uint64_t *)(*value4 + 0x38)))((uint64_t)(value4), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x10)));
        value10 = value10 + 1;
        value5 = value5 + 8;
      } while (value10 < *(int *)(argument1 + 0x38));
    }
  }
  else {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    hkOstream_operator_shl_hkOStream_2((uint64_t)(buffer228), (uint64_t)("Character does not exist in client."));
    hkError_messageWarning((uint64_t)(0x4fda0119), (uint64_t)(buffer208), (uint64_t)("VisualDebugger\\Client\\hkbBehaviorClient.cpp"), (uint64_t)(0x30d));
    hkErrStream_dtor((uint64_t)(buffer228));
  }
  return;
}
}   // namespace ns_hkbBehaviorClient_handleCharacterSkinInfo

// @f4 0x141f46f40
namespace ns_hkbBehaviorClient_handleSimulationStateInfo {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void hkbBehaviorClient_handleSimulationStateInfo(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  int value3;

  value3 = 0;
  *(uint8_t *)(argument1 + 0x78) = *(uint8_t *)(argument2 + 0x10);
  if (0 < *(int *)(argument1 + 0x38)) {
    value2 = 0;
    do {
      value1 = *(int64_t **)(value2 + *(int64_t *)(argument1 + 0x30));
      ((Callback3V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument1), (uint64_t)(*(uint8_t *)(argument2 + 0x10)));
      value3 = value3 + 1;
      value2 = value2 + 8;
    } while (value3 < *(int *)(argument1 + 0x38));
  }
  return;
}
}   // namespace ns_hkbBehaviorClient_handleSimulationStateInfo

// @f4 0x141f46fb0
namespace ns_hkbBehaviorClient_handleLinkedSymbolInfo {
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    void clear();
    void insert(unsigned __int64 key, unsigned __int64 val);
    char m_storage[24];
};


class hkbLinkedSymbolInfo : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_variableNames;
};

class hkbBehaviorClient {
public:
    void handleLinkedSymbolInfo(const hkbLinkedSymbolInfo& info) throw();
private:
    char m_pad[0x40];
    hkRefPtr<const hkbLinkedSymbolInfo> m_linkedSymbolInfo;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_eventNameToIdMap;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_variableNameToIdMap;
};

// src: PC_PDB_2019 0x141f46fb0
void hkbBehaviorClient::handleLinkedSymbolInfo(const hkbLinkedSymbolInfo& info)
{
    (m_eventNameToIdMap.clear)();
    (m_variableNameToIdMap.clear)();
    m_linkedSymbolInfo = &info;
    int eventIndex = 0;
    const int long numEvents = (&m_linkedSymbolInfo->m_eventNames)[0].getSize();
    for (long long i = 0; i < numEvents; ++i, ++eventIndex)
    {
        m_eventNameToIdMap.insert(reinterpret_cast<unsigned __int64>(m_linkedSymbolInfo->m_eventNames.begin()[i].cString()), eventIndex);
    }
    int variableIndex = 0;
    const long long numVariables = m_linkedSymbolInfo->m_variableNames.getSize();
    for (long long i = 0; i < numVariables; ++i, ++variableIndex)
    {
        m_variableNameToIdMap.insert(reinterpret_cast<unsigned __int64>(m_linkedSymbolInfo->m_variableNames.begin()[i].cString()), variableIndex);
    }
}
}   // namespace ns_hkbBehaviorClient_handleLinkedSymbolInfo
