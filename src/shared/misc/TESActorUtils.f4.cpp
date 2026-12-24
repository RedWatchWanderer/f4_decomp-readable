// Functions of shared/misc/TESActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdlib>
#include <new>

// @f4 0x1401e6b20
namespace ns_ActorUtils_GetBodyPart3D_BGSBodyPartData_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool {
class BSFixedString  // src: RTTI
{
public:
	~BSFixedString();

	BSFixedString* BSFixedString_ctor_void();  // construct empty
	BSFixedString& BSFixedString_operator_assign_BSFixedString(const BSFixedString& a_rhs);  // assign
	uint32_t QLength() const;  // length

	const char* data;  // 00
};

struct NameEntry
{
	BSFixedString name;       // 00
	BSFixedString shortName;  // 08
};

struct NameTable
{
	NameEntry* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(int32_t a_index);
};

struct SceneRoot
{
	void* BSUtilities_GetObjectByName(const BSFixedString& a_name, bool a_recursive, bool a_exact);
};

void* ActorUtils_GetBodyPart3D_BGSBodyPartData_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool(NameTable* a_table, SceneRoot* a_root, const int32_t* a_index, bool a_short)
{
	void* result = 0;
	if (*a_index < 0x1A) {
		BSFixedString name;
		name.BSFixedString_ctor_void();
		if (a_table) {
			NameEntry* entry = a_table->BGSBodyPartData_GetBodyPart_BGSBodyPartDefs_LIMB_ENUM(*a_index);
			if (entry)
				name.BSFixedString_operator_assign_BSFixedString(a_short ? entry->shortName : entry->name);
		}
		if (name.QLength())
			result = a_root->BSUtilities_GetObjectByName(name, true, true);
	}
	return result;
}
}   // namespace ns_ActorUtils_GetBodyPart3D_BGSBodyPartData_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool

// @f4 0x1401e6f70
namespace ns_TESRace_GetEquipSlotNode {
class BSFixedString
{
public:
    explicit BSFixedString(const char* text);

private:
    const void* entry;
};

class BGSEquipSlot;

struct EquipSlotData
{
    BGSEquipSlot* slot;
    BSFixedString node;
};

class BGSEquipIndex
{
public:
    unsigned int GetIndex() const { return index; }

private:
    unsigned int index;
};

struct EquipSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

class TESRace
{
public:
    const BSFixedString& GetEquipSlotNode(BGSEquipIndex equipIndex) const;

private:
    unsigned char precedingRaceData[0x5d8];
    EquipSlotArray equipSlots;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];
extern "C" void atexit_BSFixedString_QEmptyString_empty();

// src: PC_PDB_2019 0x1401e6f70
const BSFixedString& TESRace::GetEquipSlotNode(BGSEquipIndex equipIndex) const
{
    const unsigned int index = equipIndex.GetIndex();
    if (index < equipSlots.size)
        return static_cast<const EquipSlotData*>(equipSlots.data)[index].node;

    const unsigned int initialized = BSFixedString_QEmptyString_local_static_guard;
    if (!(initialized & 1))
    {
        BSFixedString_QEmptyString_local_static_guard = initialized | 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        std::atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
}   // namespace ns_TESRace_GetEquipSlotNode
