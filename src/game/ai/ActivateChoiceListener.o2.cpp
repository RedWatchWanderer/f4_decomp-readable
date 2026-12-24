// Functions of game/ai/ActivateChoiceListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x140833030
namespace ns_lambda_dda30439_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dda30439_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_dda30439_helper_func_cdecl

// @f4 0x140833090
namespace ns_BSStrrchr_char_1_DynamicMemoryManagementPol {
// src: reasoned name (BSStringT<char, -1, DynamicMemoryManagementPol> layout). A string whose 16-bit length at
// +8 is 0xFFFF when it is too long to store and has to be counted.
struct CountedString16 {
    char* data;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0A
    uint32_t pad0C;      // 0C
};

// The string's length (counted when it does not fit the 16-bit field).
inline uint32_t LengthOf(const CountedString16* string)
{
    return string->length == 0xFFFF ? static_cast<uint32_t>(strlen(string->data)) : string->length;
}

// The text, or an empty string when nothing is allocated.
inline const char* TextOf(const CountedString16* string)
{
    return string->data ? string->data : "";
}

// src: reasoned name (BSStringT::rfind for one character). The index of the last occurrence of the character,
// or -1 when it does not occur.
size_t BSStrrchr_char_1_DynamicMemoryManagementPol(const CountedString16* string, char character)
{
    size_t found = static_cast<size_t>(-1);
    for (size_t i = static_cast<size_t>(LengthOf(string)) - 1; i < static_cast<size_t>(-1) && found == static_cast<size_t>(-1); --i) {
        if (TextOf(string)[i] == character) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_BSStrrchr_char_1_DynamicMemoryManagementPol

// @f4 0x140833100
namespace ns_BSTSmartPointer_operator_assign_IMultiActivateUser {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_IMultiActivateUser(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_IMultiActivateUser(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IMultiActivateUser

// @f4 0x140833170
namespace ns_BSTArray_Clear_ActivateChoiceListener {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x18];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);

void BSTArray_Clear_ActivateChoiceListener(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->value = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ActivateChoiceListener
