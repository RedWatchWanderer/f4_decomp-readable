// Functions of Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f44260
namespace ns_hkbBehaviorClient_setVariableValueWord {
// hkbBehaviorClient::setVariableValueWord: sends a "set word variable" command for one character.
// src: symbol map (?setVariableValueWord@hkbBehaviorClient@@QEAAX_KPEBDAEBVhkbVariableValue@@W4VariableType@hkbVariableInfo@@@Z)

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    uint32_t m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr& operator=(const char* s);

    const char* m_stringAndFlag;
};

class hkbVariableValue
{
public:
    int m_value;
};

struct hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1
    };
};

template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    void operator=(ENUM e) { m_storage = (STORAGE)e; }

    STORAGE m_storage;
};

__declspec(align(16)) struct hkVector4f
{
    float v[4];
};

class hkbSetWordVariableCommand : public hkReferencedObject
{
public:
    hkbSetWordVariableCommand() {}

    uint64_t m_characterId;
    hkStringPtr m_variableName;
    hkbVariableValue m_value;
    hkVector4f m_quadValue;
    hkEnum<hkbVariableInfo::VariableType, int8_t> m_type;
    bool m_global;
};

class hkRemoteObjectClientSideListener
{
public:
    virtual ~hkRemoteObjectClientSideListener();
    void sendObject(hkReferencedObject* object);

    void* m_unk08;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    void setVariableValueWord(unsigned __int64 characterId, const char* variableName,
        const hkbVariableValue& value, hkbVariableInfo::VariableType type);
};

void hkbBehaviorClient::setVariableValueWord(unsigned __int64 characterId, const char* variableName,
    const hkbVariableValue& value, hkbVariableInfo::VariableType type)
{
    hkbSetWordVariableCommand command;
    command.m_characterId = characterId;
    command.m_global = false;
    command.m_variableName = variableName;
    command.m_value = value;
    command.m_type = type;
    sendObject(&command);
}
}   // namespace ns_hkbBehaviorClient_setVariableValueWord

// @f4 0x141f44440
namespace ns_hkbBehaviorClient_setVariableValueQuadForAll {
class hkReferencedObject {
public:
    virtual void Reserved() {}

    uint32_t m_memSizeAndRefCount;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkbVariableInfo {
public:
    enum VariableType {};
};

class hkStringPtr {
public:
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr& operator=(char const* string);

    uintptr_t m_stringAndFlags;
};

class hkbSetWordVariableCommand {
public:
    hkbSetWordVariableCommand() : m_memSizeAndRefCount(0xffff0001) { m_characterId = 0; }
    virtual void Reserved() {}

    uint32_t m_memSizeAndRefCount;
    uint64_t m_characterId;
    hkStringPtr m_variableName;
    uint64_t m_reserved20;
    hkVector4f m_value;
    uint8_t m_variableType;
    bool m_forAllCharacters;
};

class hkRemoteObjectClientSideListener {
public:
    virtual void Reserved() {}
    void sendObject(hkReferencedObject* object);
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    void setVariableValueQuadForAll(char const* variableName, hkVector4f const& value, hkbVariableInfo::VariableType type);
};

// src: PC_PDB_2019 0x141f44440
void hkbBehaviorClient::setVariableValueQuadForAll(char const* variableName, hkVector4f const& value, hkbVariableInfo::VariableType type)
{
    hkbSetWordVariableCommand cmd;
    cmd.m_forAllCharacters = true;
    cmd.m_variableName = variableName;
    cmd.m_value.m_quad = value.m_quad;
    cmd.m_variableType = type;
    sendObject(reinterpret_cast<hkReferencedObject*>(&cmd));
}
}   // namespace ns_hkbBehaviorClient_setVariableValueQuadForAll

// @f4 0x141f444e0
namespace ns_hkbBehaviorClient_updateCameraVariables {
// src: PC_PDB_2019 0x141f444e0

struct hkContainerHeapAllocator {};
class hkMemoryAllocator {};

extern "C" {
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
}

class hkStringPtr {
public:
    const char* m_string;
};

class hkVector4f {
public:
    float m_values[4];
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacity;

    hkArrayBase() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    void _append(hkMemoryAllocator& alloc, const T* values, int count);
};

template <class T, class ALLOCATOR>
class hkArray : public hkArrayBase<T> {};

class hkReferencedObject {
public:
    hkReferencedObject(unsigned int count) : m_referenceCount(count) {}
    virtual ~hkReferencedObject();
    unsigned int m_referenceCount;
};

class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener();
    void sendObject(hkReferencedObject* object);
};

class hkbCameraVariablesChangedCommand : public hkReferencedObject {
public:
    hkbCameraVariablesChangedCommand() : hkReferencedObject(0xffff0001) {}
    virtual ~hkbCameraVariablesChangedCommand();

    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraFloatNames;
    hkArray<float, hkContainerHeapAllocator> m_cameraFloatValues;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraVectorNames;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_cameraVectorValues;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    void updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraFloatNames,
                               const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraVectorNames,
                               const hkArray<float, hkContainerHeapAllocator>& cameraFloatValues,
                               const hkArray<hkVector4f, hkContainerHeapAllocator>& cameraVectorValues);
};

void hkbBehaviorClient::updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraFloatNames,
                                              const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraVectorNames,
                                              const hkArray<float, hkContainerHeapAllocator>& cameraFloatValues,
                                              const hkArray<hkVector4f, hkContainerHeapAllocator>& cameraVectorValues)
{
    hkbCameraVariablesChangedCommand cmd;
    cmd.m_cameraFloatValues._append(hkContainerHeapAllocator_s_alloc, cameraFloatValues.m_data, cameraFloatValues.m_size);
    cmd.m_cameraFloatNames._append(hkContainerHeapAllocator_s_alloc, cameraFloatNames.m_data, cameraFloatNames.m_size);
    cmd.m_cameraVectorValues._append(hkContainerHeapAllocator_s_alloc, cameraVectorValues.m_data, cameraVectorValues.m_size);
    cmd.m_cameraVectorNames._append(hkContainerHeapAllocator_s_alloc, cameraVectorNames.m_data, cameraVectorNames.m_size);
    sendObject(&cmd);
}
}   // namespace ns_hkbBehaviorClient_updateCameraVariables

// @f4 0x141f445f0
namespace ns_hkbBehaviorClient_setBehavior {
class hkbGenerator : public hkReferencedObject {};
class hkbBehaviorGraph : public hkbGenerator {
public:
  char m_nodeState[176];
  hkRefPtr<hkbGenerator> m_rootGenerator;
  void setRootGenerator(hkbGenerator *);
};
class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
  char m_referenceState[128];
  hkRefPtr<hkbBehaviorGraph> m_behavior;
};
class hkbSetBehaviorCommand : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkRefPtr<hkbBehaviorGraph> m_behavior;
  hkRefPtr<hkbGenerator> m_rootGenerator;
  hkArray<hkRefPtr<hkbBehaviorGraph>> m_referencedBehaviors;
  int m_startStateIndex;
  hkBool m_randomizeSimulation;
  int m_padding;
  hkbSetBehaviorCommand() : m_startStateIndex(-1) {}
  virtual ~hkbSetBehaviorCommand();
};
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
extern const hkClass hkbBehaviorReferenceGeneratorClass_2;
extern void hkbUtils_collectNodesByClass(const hkClass &, hkbBehaviorGraph *,
                          const hkbBehaviorGraph *, int, void *);
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject *);
};
class hkbBehaviorClient {
public:
  char m_clientState[16];
  hkRemoteObjectClientSideListener m_remote;
  void setBehavior(hkUint64, hkbBehaviorGraph *, hkbGenerator *, int, bool);
};
// src: PC_PDB_2019 0x141f445f0
void hkbBehaviorClient::setBehavior(hkUint64 characterId,
                                    hkbBehaviorGraph *behavior,
                                    hkbGenerator *rootGenerator,
                                    int startStateIndex,
                                    bool randomizeSimulation) {
  hkRefPtr<hkbGenerator> saved;
  if (behavior) {
    saved = behavior->m_rootGenerator.val();
    behavior->setRootGenerator(rootGenerator);
  }
  hkbSetBehaviorCommand cmd;
  cmd.m_characterId = characterId;
  cmd.m_behavior = behavior;
  cmd.m_rootGenerator = rootGenerator;
  cmd.m_startStateIndex = startStateIndex;
  cmd.m_randomizeSimulation = randomizeSimulation;
  if (behavior) {
    hkArray<hkbBehaviorReferenceGenerator *, BehaviorTempAllocator>
        behaviorReferenceGenerators;
    hkbUtils_collectNodesByClass(hkbBehaviorReferenceGeneratorClass_2, behavior, 0, 0, &behaviorReferenceGenerators);
    for (int i = 0; i < behaviorReferenceGenerators.getSize(); ++i) {
      hkbBehaviorGraph *child = behaviorReferenceGenerators[i]->m_behavior;
      if (child)
        cmd.m_referencedBehaviors.pushBack(child);
    }
  }
  m_remote.sendObject(&cmd);
  if (behavior)
    behavior->setRootGenerator(saved);
}
}   // namespace ns_hkbBehaviorClient_setBehavior

// @f4 0x141f45200
namespace ns_hkbBehaviorClient_aiControlPathTo {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkRemoteObjectClientSideListener
{
public:
    void sendObject(hkReferencedObject* obj);
};

class hkbAiControlPathToCommand : public hkReferencedObject
{
public:
    unsigned __int64 m_id;
    unsigned char m_padding18_20[8];
    hkVector4f m_goalPoint;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    void aiControlPathTo(unsigned __int64 id, const hkVector4f& goalPoint);
};

// src: PC_PDB_2019 0x141f45200
void hkbBehaviorClient::aiControlPathTo(unsigned __int64 id, const hkVector4f& goalPoint)
{
    hkbAiControlPathToCommand command;
    command.m_memSizeAndRefCount = 0xffff0001;
    command.m_id = id;
    _mm_store_ps(reinterpret_cast<float*>(&command.m_goalPoint), goalPoint.m_quad);
    hkRemoteObjectClientSideListener::sendObject(&command);
}
}   // namespace ns_hkbBehaviorClient_aiControlPathTo

// @f4 0x141f454a0
namespace ns_hkbBehaviorClient_handleCharacterAddedInfo {
class hkaSkeleton : public hkReferencedObject {};
class hkbBehaviorGraphData : public hkReferencedObject {};

class hkbCharacterAddedInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName;
  hkStringPtr m_fullPathToProject;
  hkStringPtr m_localScriptsPath;
  hkStringPtr m_remoteScriptsPath;
  hkRefPtr<hkaSkeleton> m_skeleton;
  char m_pad[8];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  hkbClientCharacterState(hkUint64 characterId);
  char m_pad0[0x60];
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName;
  hkStringPtr m_fullPathToProject;
  hkStringPtr m_localScriptsPath;
  hkStringPtr m_remoteScriptsPath;
  char m_pad1[0x20];
  hkRefPtr<hkaSkeleton> m_skeleton;
  char m_pad2[8];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
};

extern void hkString_memCpy(void *dst, const void *src, int numBytes);
extern int hkError_messageWarning(int, const char *, const char *, int);

class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;

private:
  void handleCharacterAddedInfo(const hkbCharacterAddedInfo &info);
};

// src: PC_PDB_2019 0x141f454a0
void hkbBehaviorClient::handleCharacterAddedInfo(const hkbCharacterAddedInfo &info) {
  if (!getCharacterStateById(info.m_characterId)) {
    hkbClientCharacterState *state = new hkbClientCharacterState(info.m_characterId);
    state->m_instanceName = info.m_instanceName;
    state->m_templateName = info.m_templateName;
    state->m_fullPathToProject = info.m_fullPathToProject;
    state->m_localScriptsPath = info.m_localScriptsPath;
    state->m_remoteScriptsPath = info.m_remoteScriptsPath;
    state->m_skeleton = info.m_skeleton;
    state->m_worldFromModel = info.m_worldFromModel;
    state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
    hkString_memCpy(state->m_poseModelSpace.begin(), info.m_poseModelSpace.begin(),
                     info.m_poseModelSpace.getSize() * sizeof(hkQsTransformf));
    m_characters.pushBack(state);
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->onCharacterAdded(this, info.m_characterId, info.m_instanceName);
    state->removeReference();
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character already exists in client.";
    hkError_messageWarning(0x4fda0112, assertBuf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 599);
  }
}
}   // namespace ns_hkbBehaviorClient_handleCharacterAddedInfo

// @f4 0x141f45830
namespace ns_hkbBehaviorClient_handleCharacterInfo {
class hkbCharacterInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkUint8 m_event;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
  char stateData[104];
  hkStringPtr m_instanceName;
  char behaviorState[56];
  hkBool m_visible;
};
class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64,
                                    const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64,
                                      const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64,
                                          const char *, const void *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
};

extern int hkError_messageWarning(int, const char *, const char *, int);
class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState>> m_characterStates;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;
  void handleCharacterInfo(const hkbCharacterInfo &);
};
// src: PC_PDB_2019 0x141f45830
void hkbBehaviorClient::handleCharacterInfo(const hkbCharacterInfo &info) {
  switch (info.m_event) {
  case 0: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      hkStringPtr instanceName(state->m_instanceName);
      m_characterStates.removeAt(m_characterStates.indexOf(state));
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterRemoved(this, info.m_characterId,
                                           instanceName);
    } else {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Character does not exist in client.";
      hkError_messageWarning(0x4fda0113, assertBuf,
                    "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 627);
    }
    break;
  }
  case 1: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      state->m_visible = true;
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterShown(this, info.m_characterId,
                                         state->m_instanceName);
    }
    break;
  }
  case 2: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      state->m_visible = false;
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterHidden(this, info.m_characterId,
                                          state->m_instanceName);
    }
    break;
  }
  case 3: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterActivated(this, info.m_characterId,
                                             state->m_instanceName);
    }
    break;
  }
  case 4: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterDeactivated(this, info.m_characterId,
                                               state->m_instanceName);
    }
    break;
  }
  }
}
}   // namespace ns_hkbBehaviorClient_handleCharacterInfo

// @f4 0x141f45d80
namespace ns_hkbBehaviorClient_handleBehaviorInfo {
class hkbBehaviorGraphData : public hkReferencedObject {};
class hkbBehaviorInfo : public hkReferencedObject {
public:
  struct IdToNamePair {
    hkStringPtr m_behaviorName, m_nodeName;
    hkUint16 m_toolType, m_id;
  };
  hkUint64 m_characterId;
  hkRefPtr<hkbBehaviorGraphData> m_data;
  hkArray<IdToNamePair> m_idToNamePairs;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
  hkArray<hkUint64> m_deformableSkinIds, m_rigidSkinIds;
  hkArray<hkInt16> m_externalEventIds;
  hkArray<hkRefPtr<hkReferencedObject>> m_auxiliaryInfo;
  hkArray<hkInt16> m_activeEventIds, m_activeVariableIds;
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName, m_fullPathToProject, m_localScriptsPath,
      m_remoteScriptsPath;
  hkRefPtr<hkbBehaviorGraphData> m_behaviorData;
  hkRefPtr<hkReferencedObject> m_behaviorInternalState;
  void *m_nodeIdToInternalStateMap;
  hkBool m_visible;
  float m_elapsedSimulationTime;
};
extern const char string_2346[];
extern void hkMapBase_clear_hkMap(void *);
class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64,
                                    const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64,
                                      const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64,
                                          const char *,
                                          const hkbBehaviorInfo *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
  virtual void onStateChanged();
  virtual void onVariablesChanged();
  virtual void onBehaviorEventsChanged(hkbBehaviorClient *, hkUint64,
                                       const char *);
  virtual void onRemoteUpdate();
  virtual void onRemoteChange();
  virtual void onCharacterStateChanged(hkbBehaviorClient *, hkUint64);
};
extern int hkError_messageWarning(int, const char *, const char *, int);
class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState>> m_characterStates;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;

private:
  void handleBehaviorInfo(const hkbBehaviorInfo &);
};

// src: PC_PDB_2019 0x141f45d80
void hkbBehaviorClient::handleBehaviorInfo(const hkbBehaviorInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_behaviorData = info.m_data;
    state->m_behaviorInternalState = 0;
    hkMapBase_clear_hkMap(state->m_nodeIdToInternalStateMap);
    state->m_elapsedSimulationTime = 0;
    state->m_activeEventIds.clear();
    state->m_auxiliaryInfo.clear();
    state->m_activeVariableIds.clear();
    state->m_externalEventIds.clear();
    for (int i = 0; i < m_listeners.getSize(); ++i) {
      for (int j = 0; j < info.m_idToNamePairs.getSize(); ++j) {
        if (info.m_idToNamePairs[j].m_id <= 0) {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << string_2346;
          hkError_messageWarning(0x4fda0115, assertBuf,
                        "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 740);
          return;
        }
      }
      m_listeners[i]->onCharacterBehaviorChanged(this, info.m_characterId,
                                                 state->m_instanceName, &info);
      m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId,
                                              state->m_instanceName);
      m_listeners[i]->onCharacterStateChanged(this, info.m_characterId);
    }
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character does not exist in client.";
    hkError_messageWarning(0x4fda0114, assertBuf,
                  "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 758);
  }
}
}   // namespace ns_hkbBehaviorClient_handleBehaviorInfo
