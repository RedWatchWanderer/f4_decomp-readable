// Functions of game/interface/hud/HUDMessagesModel in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140a48970
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDMessagesModel_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

struct HUDInventoryChangeMessageEvent;
struct ShowHUDMessageEvent;
struct ClearHUDMessagesEvent;
struct HUDModeEvent;
struct ThrottleMessageData;

template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual int ProcessEvent(const E &, BSTEventSource<E> *) = 0;
};
template <class E> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<E> *pSink);
};

namespace BSTGlobalEvent {
template <class E> class EventSource {
public:
  char singletonState[16];
  BSTEventSource<E> source;
};
} // namespace BSTGlobalEvent

extern void BSFixedString_dtor(BSFixedString *);
class CanDisplayNextHUDMessage {
public:
  typedef bool value_type;
};
class HasHUDMessagesEvent {
public:
  typedef bool value_type;
};
class ShowingFeaturedItemVaultBoyEvent {
public:
  typedef bool value_type;
};
class HUDQuestVaultBoySwfName {
public:
  typedef BSFixedString value_type;
};
class HUDMessageDisplayDataEvent;

template <class E> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource();
  char sourceData[0x28];
};
template <class T> class BSTOptional {
public:
  T value;
  bool hasValue;
  ~BSTOptional() {
    if (hasValue)
      hasValue = false;
  }
};
template <> inline BSTOptional<BSFixedString>::~BSTOptional() {
  if (hasValue) {
    BSFixedString_dtor(&value);
    hasValue = false;
  }
}
template <class E> BSTGlobalEvent::EventSource<E> *GetEventSource();
template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  BSTOptional<typename E::value_type> value;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const E &, BSTEventSource<E> *);
  ~BSTValueEventSink() {
    if (BSTGlobalEvent::EventSource<E> *source = GetEventSource<E>())
      source->source.UnregisterSink(this);
  }
};
extern BSTGlobalEvent::EventSource<HUDModeEvent> *BSTSingletonSDMBase_pinstanceS_148;
template <> inline BSTGlobalEvent::EventSource<HUDModeEvent> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_148;
}
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *BSTSingletonSDMBase_pinstanceS_159;
template <>
inline BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_159;
}
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *BSTSingletonSDMBase_pinstanceS_171;
template <>
inline BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_171;
}
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>
    *BSTSingletonSDMBase_pinstanceS_170;
template <>
inline BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *
GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_170;
}
extern BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>
    *BSTSingletonSDMBase_pinstanceS_166;
template <>
inline BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent> *
GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_166;
}
extern BSTGlobalEvent::EventSource<HasHUDMessagesEvent> *BSTSingletonSDMBase_pinstanceS_169;
template <>
inline BSTGlobalEvent::EventSource<HasHUDMessagesEvent> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_169;
}
extern BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName> *BSTSingletonSDMBase_pinstanceS_162;
template <>
inline BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_162;
}
extern BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage> *BSTSingletonSDMBase_pinstanceS_168;
template <>
inline BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage> *GetEventSource() {
  return BSTSingletonSDMBase_pinstanceS_168;
}

struct BSTObjectArenaHeapAlloc {};
template <class T, class A, unsigned N> class BSTObjectArena : public A {
  struct Block;

public:
  Block *head;
  Block **tailLink;
  Block *tail;
  Block *freeBlocks;
  T *write;
  T *read;
  unsigned count;
  ~BSTObjectArena();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() {
    if (T *first = static_cast<T *>(data)) {
      unsigned length = size;
      if (length) {
        size_t count = length;
        do {
          BSFixedString_dtor(first++);
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
class HUDModes {
public:
  BSTArray<BSFixedString> modes;
  BSSpinLock lock;
};
class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
                         public BSTEventSink<ShowHUDMessageEvent>,
                         public BSTEventSink<ClearHUDMessagesEvent>,
                         public BSTEventSink<HUDModeEvent> {
public:
  virtual ~HUDMessagesModel();
  virtual int ProcessEvent(const HUDInventoryChangeMessageEvent &,
                           BSTEventSource<HUDInventoryChangeMessageEvent> *);
  virtual int ProcessEvent(const ShowHUDMessageEvent &,
                           BSTEventSource<ShowHUDMessageEvent> *);
  virtual int ProcessEvent(const ClearHUDMessagesEvent &,
                           BSTEventSource<ClearHUDMessagesEvent> *);
  virtual int ProcessEvent(const HUDModeEvent &,
                           BSTEventSource<HUDModeEvent> *);

  BSTValueEventSource<HUDMessageDisplayDataEvent> NextMessageData;
  BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
  BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
  BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
  BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>
      ShowingFeaturedItemVaultBoy;
  BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
  BSSpinLock ThrottleArenaLock;
  BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8>
      QueuedMessagesA;
  BSSpinLock QueuedMessagesLock;
  HUDModes MessagesHUDModes;
};

// src: PC_PDB_2019 0x140a48970
HUDMessagesModel::~HUDMessagesModel() {
  if (BSTGlobalEvent::EventSource<HUDModeEvent> *source =
          GetEventSource<HUDModeEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<ClearHUDMessagesEvent> *source =
          GetEventSource<ClearHUDMessagesEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<ShowHUDMessageEvent> *source =
          GetEventSource<ShowHUDMessageEvent>())
    source->source.UnregisterSink(this);
  if (BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> *source =
          GetEventSource<HUDInventoryChangeMessageEvent>())
    source->source.UnregisterSink(this);
}
}   // namespace ns_HUDMessagesModel_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
