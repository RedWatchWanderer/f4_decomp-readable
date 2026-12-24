// Functions of game/misc/BGSMoviePlayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142a9e870
namespace ns_init_BGSMoviePlayer_sIntroMovie {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSMoviePlayer_sIntroMovie;   // INISetting "sIntroMovie:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSMoviePlayer_sIntroMovie();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sIntroMovie:General": registers it with the INISettingCollection.
// src: STRING "sIntroMovie:General" (the key of the setting at BGSMoviePlayer_sIntroMovie)
void InitINISetting_sIntroMovie_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSMoviePlayer_sIntroMovie);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSMoviePlayer_sIntroMovie);
}
}   // namespace ns_init_BGSMoviePlayer_sIntroMovie

// @f4 0x142a9e8d0
namespace ns_init_BGSMoviePlayer_sIntroSequence {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSMoviePlayer_sIntroSequence;   // INISetting "sIntroSequence:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSMoviePlayer_sIntroSequence();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sIntroSequence:General": registers it with the INISettingCollection.
// src: STRING "sIntroSequence:General" (the key of the setting at BGSMoviePlayer_sIntroSequence)
void InitINISetting_sIntroSequence_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSMoviePlayer_sIntroSequence);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_BGSMoviePlayer_sIntroSequence);
}
}   // namespace ns_init_BGSMoviePlayer_sIntroSequence

// @f4 0x142bd9080
namespace ns_atexit_BGSMoviePlayer_fChancesToPlayAlternateIntro {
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

// src: STRING "fChancesToPlayAlternateIntro:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_fChancesToPlayAlternateIntro;

void SettingDestructor_fChancesToPlayAlternateIntro_General()
{
    BGSMoviePlayer_fChancesToPlayAlternateIntro = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&BGSMoviePlayer_fChancesToPlayAlternateIntro);

    Setting_dtor(&BGSMoviePlayer_fChancesToPlayAlternateIntro);
}
}   // namespace ns_atexit_BGSMoviePlayer_fChancesToPlayAlternateIntro

// @f4 0x142bd90c0
namespace ns_atexit_BGSMoviePlayer_sIntroMovie {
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

// src: STRING "sIntroMovie:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_sIntroMovie;

void SettingDestructor_sIntroMovie_General()
{
    BGSMoviePlayer_sIntroMovie = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&BGSMoviePlayer_sIntroMovie);

    Setting_dtor(&BGSMoviePlayer_sIntroMovie);
}
}   // namespace ns_atexit_BGSMoviePlayer_sIntroMovie

// @f4 0x142bd9100
namespace ns_atexit_BGSMoviePlayer_sIntroSequence {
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

// src: STRING "sIntroSequence:General" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSMoviePlayer_sIntroSequence;

void SettingDestructor_sIntroSequence_General()
{
    BGSMoviePlayer_sIntroSequence = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&BGSMoviePlayer_sIntroSequence);

    Setting_dtor(&BGSMoviePlayer_sIntroSequence);
}
}   // namespace ns_atexit_BGSMoviePlayer_sIntroSequence
