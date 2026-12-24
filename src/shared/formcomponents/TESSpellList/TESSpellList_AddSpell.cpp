#include <new>
#include <stddef.h>
class SpellItem;
class TESLevSpell;
class TESShout;
struct SpellMemory {
    void* MemoryManager_Allocate(size_t size, unsigned alignment, bool aligned);
    void MemoryManager_Deallocate(void* block, bool aligned);
    void MemoryManager_UpdateInitState(unsigned* state);
};
extern SpellMemory MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
static SpellMemory& spellMemory() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}
struct SpellListData {
    SpellItem** spells;
    TESLevSpell** leveled;
    TESShout** shouts;
    unsigned count, leveledCount, shoutCount;
    SpellListData() : spells(0), leveled(0), shouts(0), count(0), leveledCount(0), shoutCount(0) {}
    static void* operator new(size_t size) {
        return spellMemory().MemoryManager_Allocate(size, 0, false);
    }
};
enum SpellAllocation { spellArray };
inline void* operator new[](size_t size, SpellAllocation) {
    return spellMemory().MemoryManager_Allocate(size, 0, false);
}
struct TESSpellList {
    void* vtable;
    SpellListData* data;
};
bool TESSpellList_AddSpell_SpellItem(TESSpellList* list, SpellItem* spell) {
    if (spell) {
        bool found = false;
        if (list->data) {
            for (unsigned i = 0; i < list->data->count; ++i) {
                if (list->data->spells[i] == spell) {
                    found = true;
                    i = list->data->count;
                }
            }
        }
        if (found)
            return false;
        bool append = true;
        if (!list->data)
            list->data = new SpellListData();
        else if (list->data->spells) {
            for (unsigned i = 0; i < list->data->count; ++i) {
                if (!list->data->spells[i]) {
                    list->data->spells[i] = spell;
                    i = list->data->count;
                    append = false;
                }
            }
        }
        if (append) {
            SpellItem** slots = new (spellArray) SpellItem*[list->data->count + 1];
            if (list->data->spells) {
                for (unsigned i = 0; i < list->data->count; ++i)
                    slots[i] = list->data->spells[i];
            }
            slots[list->data->count] = spell;
            SpellItem** old = list->data->spells;
            spellMemory().MemoryManager_Deallocate(old, false);
            list->data->spells = slots;
            ++list->data->count;
        }
        return true;
    }
    return false;
}
