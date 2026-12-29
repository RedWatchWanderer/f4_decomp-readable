// Functions of Havok/common/base/memory/tracker/hkMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141ac3410
namespace ns_hkMemoryTracker_isBasicType {
void* hkMemoryTracker_findTypeDefinition(void* a1, void* a2);

struct ResultFlag
{
    uint8_t value;
};

struct Object
{
    char unk00[0x13];
    uint8_t check;
};

ResultFlag* hkMemoryTracker_isBasicType(void* a1, ResultFlag* flag, void* a2)
{
    Object* entry = (Object*)hkMemoryTracker_findTypeDefinition(a1, a2);
    if (entry == 0) {
        flag->value = 0;
    } else {
        flag->value = (entry->check == 0);
    }
    return flag;
}
}   // namespace ns_hkMemoryTracker_isBasicType

// @f4 0x141ac3450
namespace ns_hkMemoryTracker_findClassDefinition_hkSubString {
extern uint64_t hkMemoryTracker_findTypeDefinition(void);

int64_t hkMemoryTracker_findClassDefinition_hkSubString(void)
{
  int64_t findTypeDefinition;

  findTypeDefinition = hkMemoryTracker_findTypeDefinition();
  if ((findTypeDefinition == 0) || (*(char *)(findTypeDefinition + 0x13) != '\x01')) {
    findTypeDefinition = 0;
  }
  return findTypeDefinition;
}
}   // namespace ns_hkMemoryTracker_findClassDefinition_hkSubString

// @f4 0x141ac3480
namespace ns_hkMemoryTracker_findClassDefinition_char {
typedef uint64_t (*Callback0R)(void);

int64_t hkMemoryTracker_findClassDefinition_char(int64_t *self)
{
  int64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*self + 0x40)))();
  if ((value1 == 0) || (*(char *)(value1 + 0x13) != '\x01')) {
    value1 = 0;
  }
  return value1;
}
}   // namespace ns_hkMemoryTracker_findClassDefinition_char

// @f4 0x141ac34b0
namespace ns_hkMemoryTracker_getInstance {
extern void* hkMemoryTracker_s_singleton;
extern void* dummy;
extern uint32_t S1_hkMemoryTracker;
extern uint8_t atexit_hkMemoryTracker_getInstance_dummy;
extern void* hkDummyMemoryTrackerImpl_vftable;

void atexit_atonexit(void* object);

void* hkMemoryTracker_getInstance()
{
    void* result = hkMemoryTracker_s_singleton;
    if (result == 0)
    {
        if ((S1_hkMemoryTracker & 1) == 0)
        {
            S1_hkMemoryTracker |= 1;
            dummy = &hkDummyMemoryTrackerImpl_vftable;
            atexit_atonexit(&atexit_hkMemoryTracker_getInstance_dummy);
        }
        result = &dummy;
    }
    return result;
}
}   // namespace ns_hkMemoryTracker_getInstance

// @f4 0x141ac3560
namespace ns_hkDummyMemoryTrackerImpl_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkMemoryTracker_vftable[];

Object* hkDummyMemoryTrackerImpl_scalar_deleting_dtor(Object* apArg1)
{
    apArg1->m0 = hkMemoryTracker_vftable;
    return apArg1;
}
}   // namespace ns_hkDummyMemoryTrackerImpl_scalar_deleting_dtor

// @f4 0x141ac3570
namespace ns_hkMemoryTracker_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkMemoryTracker_vftable[];

Object* hkMemoryTracker_scalar_deleting_dtor(Object* apArg1)
{
    apArg1->m0 = hkMemoryTracker_vftable;
    return apArg1;
}
}   // namespace ns_hkMemoryTracker_scalar_deleting_dtor

// @f4 0x141ac3580
namespace ns_hkDummyMemoryTrackerImpl_addTypeDefinition {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_addTypeDefinition() {
}
}   // namespace ns_hkDummyMemoryTrackerImpl_addTypeDefinition

// @f4 0x141ac3590
namespace ns_hkDummyMemoryTrackerImpl_clearTypeDefinitions {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_clearTypeDefinitions() {
}
}   // namespace ns_hkDummyMemoryTrackerImpl_clearTypeDefinitions

// @f4 0x141ac35a0
namespace ns_hkDummyMemoryTrackerImpl_findTypeDefinition {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkDummyMemoryTrackerImpl_findTypeDefinition();
};

int BGSActionData::hkDummyMemoryTrackerImpl_findTypeDefinition() {
    return 0;
}
}   // namespace ns_hkDummyMemoryTrackerImpl_findTypeDefinition

// @f4 0x141ac35b0
namespace ns_hkMemoryTracker_getClassType {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMemoryTracker_getClassType();
};

int BGSActionData::hkMemoryTracker_getClassType() {
    return 0;
}
}   // namespace ns_hkMemoryTracker_getClassType

// @f4 0x141ac35c0
namespace ns_hkDummyMemoryTrackerImpl_getTypeDefinitions {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkDummyMemoryTrackerImpl_getTypeDefinitions();
};

int BGSActionData::hkDummyMemoryTrackerImpl_getTypeDefinitions() {
    return 0;
}
}   // namespace ns_hkDummyMemoryTrackerImpl_getTypeDefinitions

// @f4 0x141ac35d0
namespace ns_hkDummyMemoryTrackerImpl_onDeleteObject {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onDeleteObject() {
}
}   // namespace ns_hkDummyMemoryTrackerImpl_onDeleteObject

// @f4 0x141ac35e0
namespace ns_hkDummyMemoryTrackerImpl_onDeleteRaw {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onDeleteRaw() {
}
}   // namespace ns_hkDummyMemoryTrackerImpl_onDeleteRaw

// @f4 0x141ac35f0
namespace ns_hkDummyMemoryTrackerImpl_onDeleteReferencedObject {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onDeleteReferencedObject() {
}
}   // namespace ns_hkDummyMemoryTrackerImpl_onDeleteReferencedObject

// @f4 0x141ac3600
namespace ns_hkDummyMemoryTrackerImpl_onNewObject {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onNewObject() {
}
}   // namespace ns_hkDummyMemoryTrackerImpl_onNewObject

// @f4 0x141ac3610
namespace ns_hkDummyMemoryTrackerImpl_onNewRaw {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onNewRaw() {
}
}   // namespace ns_hkDummyMemoryTrackerImpl_onNewRaw

// @f4 0x141ac3620
namespace ns_hkDummyMemoryTrackerImpl_onNewReferencedObject {
// Empty stub: returns immediately without touching any state.
void hkDummyMemoryTrackerImpl_onNewReferencedObject() {
}
}   // namespace ns_hkDummyMemoryTrackerImpl_onNewReferencedObject

// @f4 0x142bfcb40
namespace ns_atexit_hkMemoryTracker_getInstance_dummy {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkMemoryTracker_vftable;
extern void* dummy;

void atexit_hkMemoryTracker_getInstance_dummy()
{
    dummy = &hkMemoryTracker_vftable;
}
}   // namespace ns_atexit_hkMemoryTracker_getInstance_dummy
