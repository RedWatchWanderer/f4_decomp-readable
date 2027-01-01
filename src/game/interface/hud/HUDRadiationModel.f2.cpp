// Functions of game/interface/hud/HUDRadiationModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140ab0bb0  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValueIfDifferent {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && AlignedBuffer == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            AlignedBuffer = a_value;
        } else {
            AlignedBuffer = a_value;
            hasValue = true;
        }
        return *this;
    }

    T AlignedBuffer;
    bool hasValue;
};

struct CurrentRadsDisplayMagnitude;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent() throw();
    bool SetValueIfDifferent(const float& arValue);

    uint64_t unk00;
    BSTValueOptional<float> OptionalValue;   // +0x08
    BSSpinLock DataLock;                 // +0x10
};

// src: PC_PDB_2019 0x140ab0bb0
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<CurrentRadsDisplayMagnitude>::SetValueIfDifferent(const float& arValue)
{
    BSAutoLock<BSSpinLock> locker(DataLock);
    const bool changed = !(OptionalValue == arValue);
    if (changed & changed) {
        OptionalValue = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValueIfDifferent

// @f4 0x140ab0c60  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_SetValueIfDifferent {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && AlignedBuffer == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            AlignedBuffer = a_value;
        } else {
            AlignedBuffer = a_value;
            hasValue = true;
        }
        return *this;
    }

    T AlignedBuffer;
    bool hasValue;
};

struct CurrentRadsPercentOfLethal;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent() throw();
    bool SetValueIfDifferent(const float& arValue);

    uint64_t unk00;
    BSTValueOptional<float> OptionalValue;   // +0x08
    BSSpinLock DataLock;                 // +0x10
};

// src: PC_PDB_2019 0x140ab0c60
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<CurrentRadsPercentOfLethal>::SetValueIfDifferent(const float& arValue)
{
    BSAutoLock<BSSpinLock> locker(DataLock);
    const bool changed = !(OptionalValue == arValue);
    if (changed & changed) {
        OptionalValue = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_SetValueIfDifferent
