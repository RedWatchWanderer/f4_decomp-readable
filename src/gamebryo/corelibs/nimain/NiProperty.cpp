// Functions of gamebryo/corelibs/nimain/NiProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141baaee0
namespace ns_NiProperty_CopyMembers {
void NiObjectNET_CopyMembers();

void NiProperty_CopyMembers(void)
{
    NiObjectNET_CopyMembers();
    return;
}
}   // namespace ns_NiProperty_CopyMembers

// @f4 0x141baaef0
namespace ns_NiProperty_LoadBinary {
void NiObjectNET_LoadBinary();

void NiProperty_LoadBinary(void)
{
    NiObjectNET_LoadBinary();
    return;
}
}   // namespace ns_NiProperty_LoadBinary

// @f4 0x141baaf00
namespace ns_NiProperty_LinkObject {
void NiObjectNET_LinkObject();

void NiProperty_LinkObject(void)
{
    NiObjectNET_LinkObject();
    return;
}
}   // namespace ns_NiProperty_LinkObject

// @f4 0x141baaf10
namespace ns_NiProperty_RegisterStreamables {
void NiObjectNET_RegisterStreamables();

void NiProperty_RegisterStreamables(void)
{
    NiObjectNET_RegisterStreamables();
    return;
}
}   // namespace ns_NiProperty_RegisterStreamables

// @f4 0x141baaf20
namespace ns_NiProperty_SaveBinary {
void NiObjectNET_SaveBinary();

void NiProperty_SaveBinary(void)
{
    NiObjectNET_SaveBinary();
    return;
}
}   // namespace ns_NiProperty_SaveBinary

// @f4 0x141baaf30
namespace ns_NiProperty_IsEqual {
void NiObjectNET_IsEqual();

void NiProperty_IsEqual(void)
{
    NiObjectNET_IsEqual();
    return;
}
}   // namespace ns_NiProperty_IsEqual

// @f4 0x141baaf40
namespace ns_NiProperty_Update {
struct Node {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node* next;
};

struct List {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Node* head;
};

extern "C" void NiProperty_Update(List* self, void* arg)
{
    Node* node = self->head;
    if (node != nullptr) {
        do {
            void** vtable = *reinterpret_cast<void***>(node);
            typedef void (*Func)(Node*, void*);
            Func func = reinterpret_cast<Func>(vtable[0x150 / 8]);
            func(node, arg);
            node = node->next;
        } while (node != nullptr);
    }
}
}   // namespace ns_NiProperty_Update

// @f4 0x142aeefa0
namespace ns_init_NiProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiProperty_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiProperty type by name.  src: STRING "NiProperty"
void init_NiProperty_ms_RTTI()
{
    NiRTTI_ctor(&NiProperty_ms_RTTI, "NiProperty", &NiObjectNET_ms_RTTI);
}
}   // namespace ns_init_NiProperty_ms_RTTI
