#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "Actor.h"

class BSFixedStringCS
{
public:
    BSFixedStringCS() throw();
    BSFixedStringCS(const BSFixedStringCS&) throw();
    BSFixedStringCS(const char*) throw();
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS&) throw();
    const char* QString() const throw();

    void* pData;
};

inline void* operator new(size_t, void* p) throw() { return p; }

class BSGFxObject
{
public:
    void SetMemberString(const char*, const char*);

private:
    void* value;
};

class HUDCrosshair;

class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int) const;
    friend class HUDCrosshair;
};


namespace nsFlashCrosshair
{
    const BSFixedStringCS& QCSNone();
    const BSFixedStringCS& QCSStandard();
    const BSFixedStringCS& QCSActivate();
    const BSFixedStringCS& QCSCommand();
    const BSFixedStringCS& QCSDot();
}

enum CrosshairMode
{
    kCrosshairModeNone = 0,
    kCrosshairModeDot1 = 1,
    kCrosshairModeDot2 = 2,
    kCrosshairModeDot3 = 3,
    kCrosshairMode4 = 4,
    kCrosshairMode5 = 5,
    kCrosshairMode6 = 6,
    kCrosshairModeCommand = 7,
    kCrosshairModeActivate = 8
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() {}
    bool has_value() const { return hasValue; }
    T& value() { return _value; }
    const T& value() const { return _value; }
    BSTOptional& operator=(const BSTOptional& a_rhs)
    {
        hasValue = false;
        if (a_rhs.hasValue)
        {
            _value = a_rhs._value;
            hasValue = true;
        }
        return *this;
    }

private:
    union
    {
        T _value;
        unsigned char _buffer[sizeof(T)];
    };
    bool hasValue;
};

class PlayerCrosshairModeEvent
{
public:
    typedef CrosshairMode value_type;

    BSTOptional<CrosshairMode> optionalValue;
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<typename T::value_type> OptionalValue;
        bool EventReceived;
    };

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

class HUDCrosshair
{
    class FXCrosshairBase
    {
    public:
        void* vptr;
        BSGFxObject movie;
        unsigned char pad[0x4c0];
    };

private:
    void UpdateReticleState() throw();

    unsigned char pad000[0xf8];
    FXCrosshairBase CrosshairBase_mc;
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;
    unsigned char pad5e8[0x18];
public:
    BSFixedStringCS CurrentReticleState;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Actor* pPlayer_2;
extern BSFixedStringCS requestedStateStr;
extern unsigned int S20_HUDCrosshair;
extern "C" void atexit_nsFlashCrosshair_QCSrequestedState_requestedStateStr();
extern "C" int atexit(void (*)(void));

// src: PC_PDB_2019 0x140a23e40
void HUDCrosshair::UpdateReticleState() throw()
{
    BSFixedStringCS requestedState(CurrentReticleState);
    bool currentCrosshairMode = BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0);

    BSTValueEventSink<PlayerCrosshairModeEvent>::BSTEventValueData crosshairModeData;
    {
        BSAutoLock<BSSpinLock> autoLock(CrosshairModeEvent.DataLock);
        crosshairModeData = CrosshairModeEvent.EventDataStruct;
    }

    if (crosshairModeData.OptionalValue.has_value())
    {
        bool hasState = true;
        switch (crosshairModeData.OptionalValue.value())
        {
        case kCrosshairModeNone:
            hasState = false;
            break;
        case kCrosshairModeDot1:
        case kCrosshairModeDot2:
        case kCrosshairModeDot3:
            requestedState = nsFlashCrosshair::QCSDot();
            break;
        case kCrosshairMode4:
            if (!currentCrosshairMode && pPlayer_2->IsOnMount())
                requestedState = nsFlashCrosshair::QCSNone();
            else
                requestedState = nsFlashCrosshair::QCSStandard();
            break;
        case kCrosshairMode5:
            if (currentCrosshairMode)
                requestedState = nsFlashCrosshair::QCSNone();
            else
                requestedState = nsFlashCrosshair::QCSDot();
            break;
        case kCrosshairMode6:
            requestedState = nsFlashCrosshair::QCSNone();
            break;
        case kCrosshairModeCommand:
            requestedState = nsFlashCrosshair::QCSCommand();
            break;
        case kCrosshairModeActivate:
            requestedState = nsFlashCrosshair::QCSActivate();
            break;
        }
    }

    if (CurrentReticleState.pData != requestedState.pData)
    {
        CurrentReticleState = requestedState;
        const char* currentState = CurrentReticleState.QString();
        if ((S20_HUDCrosshair & 1) == 0)
        {
            S20_HUDCrosshair |= 1;
            new (&requestedStateStr) BSFixedStringCS("requestedState");
            atexit(&atexit_nsFlashCrosshair_QCSrequestedState_requestedStateStr);
        }
        CrosshairBase_mc.movie.SetMemberString(requestedStateStr.QString(), currentState);
    }
}
