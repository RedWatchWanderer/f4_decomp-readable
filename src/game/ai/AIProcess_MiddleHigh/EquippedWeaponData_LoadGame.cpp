#include "f4_common.h"
#include "types/BGSLoadFormData.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/EquippedItem.h"
#include "MemoryManager.h"

class Actor;
class BGSLoadFormBuffer;
class EquippedWeaponData;
class TESForm;
class EquippedWeaponData {
public:
    virtual void LoadGame(::BGSLoadFormBuffer * apLoadGameBuffer, ::EquippedItem const & arEquippedItem);
};
class TESForm {
public:
    static ::TESForm * GetFormByNumericID(unsigned int);
};

extern uint8_t TESForm_RTTI_Type_Descriptor;
extern uint8_t TESAmmo_RTTI_Type_Descriptor;

uint64_t AimModel_ctor(uint8_t *, uint8_t *, uint8_t *);

uint64_t RTDynamicCast(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

// src: PC_PDB_2019 0x140e6f770
void EquippedWeaponData::LoadGame(::BGSLoadFormBuffer * apLoadGameBuffer, ::EquippedItem const & arEquippedItem)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLoadGameBuffer;
    uint8_t * a2 = (uint8_t *)&arEquippedItem;
    uint8_t *v1;
    uint64_t v2;
    uint8_t *this_00;
    uint8_t *v3;
    int64_t v4;
    uint32_t home_8 [2];

    home_8[0] = 0;
    ((::BGSLoadGameBuffer *)(a1))->LoadFormID(*(unsigned int *)(home_8));
    v1 = ((uint8_t *)(::TESForm::GetFormByNumericID(home_8[0])));
    v2 = RTDynamicCast(v1,0,(uint8_t **)(&TESForm_RTTI_Type_Descriptor), (uint8_t **)(&TESAmmo_RTTI_Type_Descriptor),0);
    *(uint64_t *)(self + 0x10) = v2;
    ((::BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x18), 4, 4);
    ((::BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x38), 4, 4);
    if (*(int64_t *)a2 != 0) {
        if (*(int64_t *)(a2 + 8) != 0) {
            v4 = *(int64_t *)(*(int64_t *)(a2 + 8) + 0x88);
        }
        else {
            v4 = *(int64_t *)(*(int64_t *)a2 + 0x220);
        }
        if (v4 != 0) {
            this_00 = ((uint8_t *)(MemoryManager::Instance().Allocate(0xa0, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v3 = ((uint8_t *)(((::BGSLoadFormData *)((uint8_t *)(a1 + 0x28)))->GetActor()));
                v2 = AimModel_ctor(this_00,v3,(uint8_t *)(v4 + 0x20));
                *(uint64_t *)(self + 0x20) = v2;
            }
            else {
                *(uint64_t *)(self + 0x20) = 0;
            }
            return;
        }
    }
    *(uint64_t *)(self + 0x20) = 0;
    return;
}
