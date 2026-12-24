// Functions of Havok/physics/physics/dynamics/world/modifiermanager/hknpModifierManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1416a4b90
namespace ns_hknpModifierManager_ModifierEntries_ctor {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And18And28And38And48And58And68And78(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 40) = 0;
    *reinterpret_cast<uint32_t*>(fields + 56) = 0;
    *reinterpret_cast<uint32_t*>(fields + 72) = 0;
    *reinterpret_cast<uint32_t*>(fields + 88) = 0;
    *reinterpret_cast<uint32_t*>(fields + 104) = 0;
    *reinterpret_cast<uint32_t*>(fields + 120) = 0;
    return fields;
}
}   // namespace ns_hknpModifierManager_ModifierEntries_ctor

// @f4 0x1416a4bc0
namespace ns_hknpModifierManager_ctor {
struct Elem { char pad[0x88]; };
void hknpModifierManager_ModifierEntries_ctor(Elem* self) throw();
void* hkString_memSet(void* dst, int value, uint32_t size) throw();

struct Block
{
    Elem elems[10];
    uint64_t slots[19];
    uint64_t last;
    uint32_t count;
    char buf[0x20];
};

Block* hknpModifierManager_ctor(Block* self)
{
    Elem* e = self->elems;
    for (int i = 9; i >= 0; --i)
        hknpModifierManager_ModifierEntries_ctor(e++);
    self->last = 0;
    self->slots[0] = 0;
    self->slots[1] = 0;
    self->slots[2] = 0;
    self->slots[3] = 0;
    self->slots[4] = 0;
    self->slots[5] = 0;
    self->slots[6] = 0;
    self->slots[7] = 0;
    self->slots[8] = 0;
    self->slots[9] = 0;
    self->slots[10] = 0;
    self->slots[11] = 0;
    self->slots[12] = 0;
    self->slots[13] = 0;
    self->slots[14] = 0;
    self->slots[15] = 0;
    self->slots[16] = 0;
    self->slots[17] = 0;
    self->slots[18] = 0;
    self->count = 0;
    hkString_memSet(self->buf, 0, 0x20);
    return self;
}
}   // namespace ns_hknpModifierManager_ctor

// @f4 0x1416a4cc0
namespace ns_hknpModifierManager_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x5e8.  src: reasoned
struct HavokReferenceOwner {
    void ClearReference();

    uint8_t unk000[0x5e8];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace ns_hknpModifierManager_dtor

// @f4 0x1416a4df0
namespace ns_hknpModifierManager_removeModifier {
class hknpModifier
{
public:
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() const;
};

struct hknpCollisionFlags : public hkFlags<void, int>
{
};

class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };

    struct ModifierEntries
    {
        hknpCollisionFlags m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    void removeModifier(hknpModifier* modifier);

private:
    ModifierEntries m_modifiersPerFunction[10];
};

// src: PC_PDB_2019 0x1416a4df0
void hknpModifierManager::removeModifier(hknpModifier* modifier)
{
    int enabledFunctions = modifier->getEnabledFunctions();
    for (int f = 0; enabledFunctions; f++, enabledFunctions >>= 1)
    {
        if (0 != (enabledFunctions & 1))
        {
            ModifierEntries& entries = m_modifiersPerFunction[f];
            hknpCollisionFlags allFlags;
            allFlags.clear();
            int d = 0;
            for (int i = 0; i < entries.m_numModifiers; i++)
            {
                if (entries.m_entries[i].m_modifier != modifier)
                {
                    allFlags.orWith(entries.m_entries[i].m_enablingFlags.get());
                    entries.m_entries[d++] = entries.m_entries[i];
                }
            }
            entries.m_numModifiers = d;
            entries.m_allEnablingFlags = allFlags;
        }
    }
}
}   // namespace ns_hknpModifierManager_removeModifier

// @f4 0x1416a4ea0
namespace ns_hknpModifierManager_setSolver {
// src: reasoned layout: eight pointer slots at +0x568
struct Owner {
    char unk000[0x568];
    void* slots[8];  // 568
};

// src: reasoned; stores slot i, breaking into the debugger when i is out of range. Name unknown.
void hknpModifierManager_setSolver(Owner* owner, int i, void* value)
{
    if (i >= 8) {
        __debugbreak();
    }
    owner->slots[i] = value;
}
}   // namespace ns_hknpModifierManager_setSolver

// @f4 0x1416a4ec0
namespace ns_hknpModifierManager_setCollisionDetector {
// src: reasoned layout: eight pointer slots at +0x5a8
struct Owner {
    char unk000[0x5a8];
    void* slots[8];  // 5a8
};

// src: reasoned; stores slot i, breaking into the debugger when i is out of range. Name unknown.
void hknpModifierManager_setCollisionDetector(Owner* owner, int i, void* value)
{
    if (i >= 8) {
        __debugbreak();
    }
    owner->slots[i] = value;
}
}   // namespace ns_hknpModifierManager_setCollisionDetector

// @f4 0x1416a4ee0
namespace ns_hknpModifierManager_setCollisionFilter {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416a4ee0 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_1416a4ee0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x5e8.  src: reasoned
struct HavokReferenceOwner {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x5e8];
    hkRefPtr_1416a4ee0 object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner::SetReference(hkReferencedObject* pointer)
{
    object = pointer;
}
}   // namespace ns_hknpModifierManager_setCollisionFilter
