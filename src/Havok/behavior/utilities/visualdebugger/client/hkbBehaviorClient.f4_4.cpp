// Functions of Havok/behavior/utilities/visualdebugger/client/hkbBehaviorClient in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f47100
namespace ns_hkbBehaviorClient_handleBehaviorEventsInfo {
class hkbBehaviorEventsInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkArray<hkInt16> m_externalEventIds;
  int m_padding;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0x30 - sizeof(hkReferencedObject)];
  hkArray<hkInt16> m_externalEventIds;
  char m_pad1[0x78 - 0x40];
  hkStringPtr m_instanceName;
};

extern int hkError_messageWarning(int id, const char *description, const char *file, int line);

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
  virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
  virtual void v58();
  virtual void onBehaviorEventsChanged(hkbBehaviorClient *client, hkUint64 characterId, const char *name);
};

class hkbBehaviorClient : public hkReferencedObject {
public:
  char m_pad[0x20];
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info);
};

// src: PC_PDB_2019 0x141f47100
void hkbBehaviorClient::handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_externalEventIds = info.m_externalEventIds;
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId, state->m_instanceName.cString());
  } else {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "Character does not exist in client.";
    hkError_messageWarning(0x4fda0114, text, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 1095);
  }
}
}   // namespace ns_hkbBehaviorClient_handleBehaviorEventsInfo
