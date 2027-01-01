// Functions of game/interface/UIMessageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x1412b96c0  game/interface/UIMessageData.cpp:82
struct Object2;
struct UIMessageQueue;

struct IFadeDoneCallback
{
    virtual void* Destroy(int);

    long uiRefCount;
};

extern char FaderData_vftable[];
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

extern "C" Object2* MemoryManager_Allocate(void*, int, int, int);
void UIMessage_ctor(void*);
const BSFixedString& InterfaceStrings_QFaderMenu();

struct FaderData
{
    virtual void* Destroy(int);

    BSFixedString Menu;
    uint32_t eType;
    IFadeDoneCallback* volatile spCallback;
    uint32_t DataFlags;
    float fMinSeconds;
    float fFadeDurationSecs;
    volatile uint8_t ucFaderDepth;
    volatile bool bFadeOut;
    bool bBlackFade;
    bool bRemainVisible;
    bool bFreezeFrame;
    char bBlockPlayerInput;

    __forceinline FaderData* Initialize()
    {
        UIMessage_ctor(this);
        auto t1 = (void**)this;
        (t1)[0] = (void*)&FaderData_vftable;
        spCallback = 0;
        reinterpret_cast<uint64_t*>(&DataFlags)[0] = 0;
        fFadeDurationSecs = 1.0f;
        reinterpret_cast<uint32_t*>(const_cast<uint8_t*>(&ucFaderDepth))[0] = 0x10106;
        bFreezeFrame = false;
        bBlockPlayerInput = true;
        return this;
    }
};

struct FaderOwner
{
    FaderData* _Myptr;

    explicit FaderOwner(FaderData* value) : _Myptr(value) {}

    ~FaderOwner()
    {
        if (_Myptr)
            _Myptr->Destroy(1);
    }
    FaderOwner(const FaderOwner& rhs_) { _Myptr = rhs_._Myptr; }
};

extern "C" void UIMessageQueue_AddMessage_FaderData(UIMessageQueue*, const BSFixedString&, int, FaderOwner&);

template<class T> inline T QLoad(const T& v) { return v; }

static inline void Help_1(FaderData*& data, bool fadeIn)
{
    data->bFadeOut = fadeIn;
    (&data->bBlackFade)[0] = true;
}

void SendUIMessage_StartLoadingScreenFade(bool abFadeOut, float afFadeDuration,
    IFadeDoneCallback* apCallback, float afMinSeconds)
{
    Object2* __restrict memory;
    FaderData* data;
    memory = MemoryManager_Allocate(&MemoryManager::Instance(), 0x38, 0, 0);

    if (memory)
        data = (FaderData*)(reinterpret_cast<FaderData*>(memory)->Initialize());
    else
        data = reinterpret_cast<FaderData*>(memory);


    FaderOwner pdata(data);
    bool fadeIn = !abFadeOut;
    Help_1(data, fadeIn);
    (&data->bRemainVisible)[0] = true;
    data->fFadeDurationSecs = afFadeDuration;
    (&data->ucFaderDepth)[0] = 0xc;

    if (apCallback)
    {


        _InterlockedIncrement(&apCallback->uiRefCount);


        IFadeDoneCallback* previous;
        previous = data->spCallback;
        if (apCallback != previous)
        {
            _InterlockedIncrement(&apCallback->uiRefCount);
            (&data->spCallback)[0] = apCallback;
            if (previous)
            {
                if ((_InterlockedDecrement(&previous->uiRefCount)) == 0)
                    previous->Destroy(1);
            }
        }

        if ((_InterlockedDecrement(&apCallback->uiRefCount)) == 0)
            apCallback->Destroy(1);
    }

    if (afMinSeconds != 0.0f)
    {
        (&data->fMinSeconds)[0] = afMinSeconds;
        (&data->bFreezeFrame)[0] = true;
    }

    UIMessageQueue* __restrict queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const BSFixedString& menu = InterfaceStrings_QFaderMenu();
    UIMessageQueue_AddMessage_FaderData(queue, menu, UIMT_SHOW, pdata);
}
