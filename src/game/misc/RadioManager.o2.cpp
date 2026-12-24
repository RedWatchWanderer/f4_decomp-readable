// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x142bd7cb0
namespace ns_atexit_fRadioPathSearchFailTimeMult {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioPathSearchFailTimeMult:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioPathSearchFailTimeMult_2;

void SettingDestructor_fRadioPathSearchFailTimeMult_General()
{
    fRadioPathSearchFailTimeMult_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioPathSearchFailTimeMult_2);

    Setting_dtor(&fRadioPathSearchFailTimeMult_2);
}
}   // namespace ns_atexit_fRadioPathSearchFailTimeMult

// @f4 0x142bd7cf0
namespace ns_atexit_fRadioPathSearchInterval {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioPathSearchInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioPathSearchInterval_2;

void SettingDestructor_fRadioPathSearchInterval_General()
{
    fRadioPathSearchInterval_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioPathSearchInterval_2);

    Setting_dtor(&fRadioPathSearchInterval_2);
}
}   // namespace ns_atexit_fRadioPathSearchInterval

// @f4 0x142bd7d30
namespace ns_atexit_fRadioRadiusCheckInterval {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioRadiusCheckInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioRadiusCheckInterval_2;

void SettingDestructor_fRadioRadiusCheckInterval_General()
{
    fRadioRadiusCheckInterval_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioRadiusCheckInterval_2);

    Setting_dtor(&fRadioRadiusCheckInterval_2);
}
}   // namespace ns_atexit_fRadioRadiusCheckInterval

// @f4 0x142bd7d70
namespace ns_atexit_fRadioStaleLocInterval {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRadioStaleLocInterval:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRadioStaleLocInterval_2;

void SettingDestructor_fRadioStaleLocInterval_General()
{
    fRadioStaleLocInterval_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRadioStaleLocInterval_2);

    Setting_dtor(&fRadioStaleLocInterval_2);
}
}   // namespace ns_atexit_fRadioStaleLocInterval

// @f4 0x142bd7db0
namespace ns_atexit_uMaxRadioPathSearchesPerFrame {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "uMaxRadioPathSearchesPerFrame:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uMaxRadioPathSearchesPerFrame_2;

void SettingDestructor_uMaxRadioPathSearchesPerFrame_General()
{
    uMaxRadioPathSearchesPerFrame_2 = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&uMaxRadioPathSearchesPerFrame_2);

    Setting_dtor(&uMaxRadioPathSearchesPerFrame_2);
}
}   // namespace ns_atexit_uMaxRadioPathSearchesPerFrame
