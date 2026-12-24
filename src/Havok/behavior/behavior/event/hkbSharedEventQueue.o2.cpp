// Functions of Havok/behavior/behavior/event/hkbSharedEventQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <windows.h>
#include "havok_base.h"

// @f4 0x1419b6fc0
namespace ns_hkbSharedEventQueue_transferEvents {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

class hkbNode;
class hkbEventPayload;
class hkbCharacter;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
  hkbEvent() : m_id(-1), m_payload(0), m_sender(0) {}
  hkbEvent(const hkbEvent &o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T> class hkQueue {
public:
  void setCapacity(int n);
  __forceinline void increaseCapacity() {
    if (m_capacity == 0) {
      setCapacity(8);
    } else {
      setCapacity(m_capacity * 2);
    }
  }
  __forceinline void enqueue(const T &element) {
    if (m_elementsInUse >= m_capacity) {
      increaseCapacity();
    }
    if (m_tail == m_capacity) {
      m_tail = 0;
    }
    m_data[m_tail++] = element;
    m_elementsInUse++;
  }
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

struct hkbEventQueueMap { char pad[0x10]; };

extern unsigned __int64 hkMapBase_getWithDefault_u_int64_u_int64(const void *self, unsigned __int64 key, unsigned __int64 def);

class hkbSharedEventQueue {
public:
  struct QueueEntry {
    hkbEvent m_event;
    const hkbCharacter *m_character;
    int m_order;
    int m_pad;
  };
  void transferEvents(const hkbEventQueueMap &queues);

  hkArray<QueueEntry> m_entries;
  CriticalSection *m_cs[1];
};

// src: PC_PDB_2019 0x1419b6fc0
void hkbSharedEventQueue::transferEvents(const hkbEventQueueMap &queues) {
  EnterCriticalSection((CriticalSection *)&m_cs);
  const int n = m_entries.getSize();
  for (int i = 0; i < n; i++) {
    hkQueue<hkbEvent> *q = (hkQueue<hkbEvent> *)hkMapBase_getWithDefault_u_int64_u_int64(
        &queues, (unsigned __int64)m_entries[i].m_character, 0);
    if (q) {
      hkbEvent e = m_entries[i].m_event;
      q->enqueue(e);
    }
  }
  m_entries.setSize(0);
  LeaveCriticalSection((CriticalSection *)&m_cs);
}
}   // namespace ns_hkbSharedEventQueue_transferEvents
