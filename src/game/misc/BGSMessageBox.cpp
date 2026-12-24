// Functions of game/misc/BGSMessageBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140caad50
namespace ns_BSTEventSink_BSCoreMessage_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSCoreMessage {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BSCoreMessage@@@@)
template <>
class BSTEventSink<BSCoreMessage::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSCoreMessage::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSCoreMessage::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BSCoreMessage::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSCoreMessage_Event_scalar_deleting_dtor

// @f4 0x140caada0
namespace ns_BGSGameWarningsHandler_GameWarningsSink_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSCoreMessage {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BSCoreMessage@@@@)
template <>
class BSTEventSink<BSCoreMessage::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVGameWarningsSink@BGSGameWarningsHandler@@)
namespace BGSGameWarningsHandler {
    class GameWarningsSink : public BSTEventSink<BSCoreMessage::Event> {
    public:
        virtual ~GameWarningsSink() {}
    };
}

// src: RTTI (slot 0 of BGSGameWarningsHandler::GameWarningsSink's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BGSGameWarningsHandler::GameWarningsSink* object, unsigned int flags)
{
    object->BGSGameWarningsHandler::GameWarningsSink::~GameWarningsSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BGSGameWarningsHandler_GameWarningsSink_scalar_deleting_dtor

// @f4 0x140caae00
namespace ns_BGSGameWarningsHandler_GameWarningsSink_ProcessEvent {
void BGSMessageBox_ctor(uint32_t, char*, const char*);
extern uint8_t bBlockMessageBoxes_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameWarningsHandler_GameWarningsSink_ProcessEvent(char* arg0, char* arg1)
{
    uint8_t value1 = bBlockMessageBoxes_uValue_str;
    if (value1 == 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg1);
        if (value2 != 0) {
            if (value2 == 8) {
                char* value3 = *reinterpret_cast<char**>((arg1 + 0x8));
                BGSMessageBox_ctor(4, value3, "ERROR");
            }
            return 0;
        }
        char* value6 = *reinterpret_cast<char**>((arg1 + 0x8));
        BGSMessageBox_ctor(4, value6, "ASSERT");
    }
    return 0;
}
}   // namespace ns_BGSGameWarningsHandler_GameWarningsSink_ProcessEvent
