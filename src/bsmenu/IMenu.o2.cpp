// Functions of bsmenu/IMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x14210ed80
namespace ns_IMenu_dtor {
// src: PC_PDB_2019 0x14210ed80 (declaration types; members are read and written at byte offsets)

extern uint8_t BSInputEventUser_vftable[];
extern uint8_t IMenu_vftable[];
extern uint8_t IMenu_vftable_2[];
uint8_t* Scaleform_GetCurrentThreadId();
void BSFixedString_dtor(uint8_t*);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint8_t*, uint8_t*, uint8_t*);
void Scaleform_GFx_Movie_Release(uint8_t*);
void Scaleform_MemoryHeap_AssignToCurrentThread(uint8_t*);
void SWFToCodeFunctionHandler_dtor(uint8_t*);

void IMenu_dtor(uint8_t* a0)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    t0 = *(uint64_t*)(a0 + 0x40);
    *(uint64_t*)(a0) = (uint64_t)IMenu_vftable;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)IMenu_vftable_2;
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        r2 = Scaleform_GetCurrentThreadId();
        ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0xd8))(t0, r2);
        t3 = *(uint64_t*)(a0 + 0x40);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r5 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x180))(t3);
        Scaleform_MemoryHeap_AssignToCurrentThread((uint8_t*)r5);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    BSFixedString_dtor((a0 + 0x50));
    BSFixedString_dtor((a0 + 0x48));
    if ((*(uint64_t*)(a0 + 0x40) != (uint64_t)0)) {
        Scaleform_GFx_Movie_Release((uint8_t*)*(uint64_t*)(a0 + 0x40));
    }
    if (((uint8_t)((uint8_t)(*(uint32_t*)(a0 + 0x28) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)(a0 + 0x20), (a0 + 0x20), (uint8_t*)*(uint64_t*)(a0 + 0x30));
        *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    }
    ((uint32_t*)(a0 + 0x28))[0] = 0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)BSInputEventUser_vftable;
    SWFToCodeFunctionHandler_dtor(a0);
}
}   // namespace ns_IMenu_dtor

// @f4 0x14210ee50
namespace ns_IMenu_ProcessMessage {
struct ContainerMovie;
struct ContainerMessageData;

struct ContainerMessage {
    virtual void Slot0();
    virtual void Slot1();
    virtual ContainerMessageData* GetData();

    char unknown[8];
    uint32_t type;
};

struct ContainerMenuBase {
    char unknown[0x40];
    ContainerMovie* movie;

    int IMenu_ProcessMessage(ContainerMessage* message);
};

void IMenu_RefreshPlatform(ContainerMenuBase* menu, ContainerMessage* message);
int IMenu_ProcessScaleformEvent(ContainerMenuBase* menu, ContainerMovie* movie,
                   ContainerMessageData* data);

int ContainerMenuBase::IMenu_ProcessMessage(ContainerMessage* message)
{
    switch (message->type) {
    case 1:
    case 3:
        return 0;
    case 5: {
        ContainerMovie* view = movie;
        ContainerMessageData* data = message->GetData();
        return IMenu_ProcessScaleformEvent(this, view, data);
    }
    case 7:
        return 2;
    case 11:
        IMenu_RefreshPlatform(this, message);
        return 2;
    default:
        return 2;
    }
}
}   // namespace ns_IMenu_ProcessMessage

// @f4 0x14210eed0
namespace ns_IMenu_AdvanceMovie {
// A Scaleform movie view: slot 24 advances it.  src: modding community (CommonLibF4 Scaleform::GFx::Movie)
class Movie {
public:
    virtual ~Movie();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Advance(float deltaT, uint32_t frameCatchUpCount, bool capture);
};

// The base of the game's menus: its movie at 0x40, the advance count at 0x5c, the first-advance mark at 0x63.  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    void AdvanceMovie(float timeDelta, uint32_t currentTime);

    char unk00[0x40];
    Movie* uiMovie;
    char unk48[0x14];
    volatile long advanceWithoutRenderCount;
    bool passesTopMenuTest;
    bool menuCanBeVisible;
    bool hasQuadsForCustomRenderer;
    bool hasDoneFirstAdvanceMovie;
};

// Advances the menu's movie by the frame time and counts the advance until the next render.  src: modding community (F4SE 0.6.23)
void GameMenuBase::AdvanceMovie(float timeDelta, uint32_t currentTime)
{
    if (uiMovie) {
        _InterlockedIncrement(&advanceWithoutRenderCount);
        uiMovie->Advance(timeDelta, 2, true);
        hasDoneFirstAdvanceMovie = true;
    }
}
}   // namespace ns_IMenu_AdvanceMovie

// @f4 0x14210ef10
namespace ns_IMenu_DoAdvanceMovie {
class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0(uint32_t context, uint32_t value, bool flag);
};

struct Object
{
    uint8_t unknown000[0x40];
    Interface* owner;
    uint8_t unknown048[0x14];
    uint32_t count;
};

void IMenu_DoAdvanceMovie(Object* object, uint32_t context)
{
    _InterlockedIncrement((long*)&object->count);
    object->owner->unknown0c0(context, 2, true);
}
}   // namespace ns_IMenu_DoAdvanceMovie
