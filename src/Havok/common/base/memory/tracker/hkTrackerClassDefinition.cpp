// Functions of Havok/common/base/memory/tracker/hkTrackerClassDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac7950
namespace ns_hkTrackerTypeInit_registerTypes {
// A node of the singly linked list at hkTrackerTypeInit_s_initLinkedList.
struct ListNode {
    void* item;               // 00
    ListNode* next;  // 08
};
extern ListNode* hkTrackerTypeInit_s_initLinkedList;

// A visitor; slot 6 is called for every item.
struct Visitor {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Visit(void* item);
};

// Call `visitor` for every item of the global list.
void hkTrackerTypeInit_registerTypes(Visitor* visitor)
{
    for (ListNode* node = hkTrackerTypeInit_s_initLinkedList; node != NULL; node = node->next)
    {
        visitor->Visit(node->item);
    }
}
}   // namespace ns_hkTrackerTypeInit_registerTypes
