// Functions of gamebryo/corelibs/nimain/win32/NiSkinInstance_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bda520
namespace ns_NiSkinInstance_dtor {
extern "C" char NiSkinInstance_vftable[];
extern "C" char NiRefObject_vftable[];
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long _InterlockedDecrement(volatile long* value);

void NiFree(void* ptr);
void NiAlignedFree(void* ptr);
void BSFixedString_dtor(void* ptr);
void BSTScatterTableBase_dtor_uint_BSFixedString(void* ptr);

struct ReleaseVTable {
    void* reserved;
    void (*release)(void* object);
};

struct RefObj {
    ReleaseVTable* vtable;
    volatile long refCount;
};

class Skin {
public:
    void* vftable;
    int unk08;
    RefObj* ref10;
    RefObj* ref18;
    int unk20;
    void* ptr28;
    void* ptr30;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    void* ptr48;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int sub68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int sub90;

};

void NiSkinInstance_dtor(Skin* self) {
    self->vftable = NiSkinInstance_vftable;
    NiFree(self->ptr28);
    NiFree(self->ptr30);
    NiAlignedFree(self->ptr48);
    BSFixedString_dtor(&self->sub90);
    BSTScatterTableBase_dtor_uint_BSFixedString(&self->sub68);

    RefObj* first = self->ref18;
    if (first) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (!remaining)
            first->vtable->release(first);
    }

    RefObj* second = self->ref10;
    if (second) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (!remaining)
            second->vtable->release(second);
    }

    self->vftable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiSkinInstance_dtor
