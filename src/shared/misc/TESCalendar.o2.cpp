// Functions of shared/misc/TESCalendar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1401e7030
namespace ns_lambda_b4f61d57_operator_call_TESCalendar {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_TESCalendar(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_TESCalendar

// @f4 0x1401e7090
namespace ns_lambda_8070c6ed_operator_call_TESCalendar {
// lambda_8070c6ed_operator_call_TESCalendar: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t lambda_8070c6ed_operator_call_TESCalendar(void* a_key, Item* a_item);
};

uint32_t Callback::lambda_8070c6ed_operator_call_TESCalendar(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_TESCalendar

// @f4 0x1429b55b0
namespace ns_init_sTimeSpanSunset {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sTimeSpanSunset_TESCalendar[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sTimeSpanSunset();
int atexit_atonexit(void (*callback)());

// src: string sTimeSpanSunset; registers the game setting and its exit handler.
int RegisterSTimeSpanSunset() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sTimeSpanSunset_TESCalendar);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_sTimeSpanSunset);
}
}   // namespace ns_init_sTimeSpanSunset

// @f4 0x142b5c520
namespace ns_atexit_sTimeSpanSunset {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting sTimeSpanSunset_TESCalendar;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_sTimeSpanSunset()
{
    sTimeSpanSunset_TESCalendar.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sTimeSpanSunset_TESCalendar);
    Setting_dtor(&sTimeSpanSunset_TESCalendar);
}
}   // namespace ns_atexit_sTimeSpanSunset
