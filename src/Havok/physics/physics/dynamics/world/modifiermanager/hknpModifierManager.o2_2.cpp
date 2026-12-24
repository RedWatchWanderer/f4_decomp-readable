// Functions of Havok/physics/physics/dynamics/world/modifiermanager/hknpModifierManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a5010
namespace ns_hknpModifierManager_addModifier_hknpModifierManager {
class hknpModifier
{
public:
    virtual ~hknpModifier();
};

struct hknpCollisionFlags : public hkFlags<int, int>
{
};

class hknpModifierManager
{
public:
    enum Priority
    {
        PRIORITY_HIGHER = 0,
        PRIORITY_NORMAL = 1
    };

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

protected:
    void addModifier(hknpCollisionFlags enablingFlags, hknpModifier* modifier, unsigned int enabledFunctions, Priority priority);

private:
    ModifierEntries m_modifiersPerFunction[10];
};

// src: PC_PDB_2019 0x1416a5010
void hknpModifierManager::addModifier(hknpCollisionFlags enablingFlags, hknpModifier* modifier, unsigned int enabledFunctions, Priority priority)
{
    for (int f = 0; enabledFunctions; enabledFunctions >>= 1, f++)
    {
        if (0 != (enabledFunctions & 1))
        {
            ModifierEntries& entries = m_modifiersPerFunction[f];
            int i = entries.m_numModifiers;
            if (i == 8)
                __debugbreak();
            entries.m_numModifiers = i + 1;
            if (priority == PRIORITY_HIGHER)
            {
                for (; i > 0; i--)
                    entries.m_entries[i] = entries.m_entries[i - 1];
            }
            entries.m_allEnablingFlags.orWith(enablingFlags.get());
            entries.m_entries[i].m_enablingFlags = enablingFlags;
            entries.m_entries[i].m_modifier = modifier;
        }
    }
}
}   // namespace ns_hknpModifierManager_addModifier_hknpModifierManager
