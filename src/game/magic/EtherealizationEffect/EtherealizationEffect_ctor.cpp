#include "f4_common.h"

// The constructor of EtherealizationEffect: builds its base part, then sets its own vtable.  src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x140c4e360, which also sets the base's vtable) has no bound name
// yet, so this stand-in only forwards to it.
class __declspec(novtable) Base_140c5d4d0 {
public:
    Base_140c5d4d0() { ActiveEffect_ctor(); }
    virtual ~Base_140c5d4d0();

    void ActiveEffect_ctor();  // the base part's constructor body
};

// src: RTTI
class EtherealizationEffect : public ::Base_140c5d4d0 {
public:
    EtherealizationEffect();
    virtual ~EtherealizationEffect();
};

EtherealizationEffect::EtherealizationEffect()
{
}
