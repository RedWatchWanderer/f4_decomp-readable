// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140cc6ba0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_lambda_e937ea77_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The range result a radio distance check fills in (RadioManager.cpp's RangeInfo; layout from its use, field names
// assumed).
struct RangeInfo
{
    NiPoint3 kReceiverPos;         // 0x00
    NiPoint3 kTransmitterPos;      // 0x0c
    char cData18[0x20 - 0x18];
    unsigned int uiReceiverData;   // 0x20
    unsigned int uiTransmitterData; // 0x24
    float fDistance;               // 0x28
    float fSignal;                 // 0x2c
    float fNextCheck;              // 0x30
    char cData34[0x3e - 0x34];
    bool bInRange;                 // 0x3e
};

extern float fRadioMinSignalLevel_uValue_str;   // the weakest signal inside the outer radius

// Limits a value to a range.
inline float Clamp(float afValue, float afMin, float afMax)
{
    if (afValue > afMin)
    {
        if (afValue >= afMax)
            return afMax;
    }
    else
    {
        afValue = afMin;
    }
    return afValue;
}

// The captures of the lambda in RadioManager.cpp (all by reference), in order.
struct RangeResultWriter
{
    void lambda_e937ea77_operator_call(float aDist, float aInnerRad, float aOuterRad, float aNextCheck) const;

    RangeInfo*& rpRangeInfo;                // 0x00
    const NiPoint3& rkReceiverPos;          // 0x08
    const NiPoint3& rkTransmitterPos;       // 0x10
    const unsigned int& ruiReceiverData;    // 0x18
    const unsigned int& ruiTransmitterData; // 0x20
    bool& rbFound;                          // 0x28
};

// Fills in the range result for a distance: the two positions, the distance, the signal (full inside the inner radius,
// fading to none at the outer one, and never below the minimum while inside the outer radius), when to check again, and
// whether the receiver is in range.
// src: PC_PDB_2019 0x140cc6ba0
void RangeResultWriter::lambda_e937ea77_operator_call(float aDist, float aInnerRad, float aOuterRad, float aNextCheck) const
{
    float fSignal = (aDist - aOuterRad) / (aInnerRad - aOuterRad);
    rpRangeInfo->kReceiverPos = rkReceiverPos;
    rpRangeInfo->kTransmitterPos = rkTransmitterPos;
    rpRangeInfo->uiReceiverData = ruiReceiverData;
    rpRangeInfo->uiTransmitterData = ruiTransmitterData;
    rpRangeInfo->fDistance = aDist;
    fSignal = Clamp(fSignal, 0.0f, 1.0f);
    if (!(aDist > aOuterRad) && !(fSignal >= fRadioMinSignalLevel_uValue_str))
        fSignal = fRadioMinSignalLevel_uValue_str;
    rpRangeInfo->fSignal = fSignal;
    rpRangeInfo->fNextCheck = aNextCheck;
    rpRangeInfo->bInRange = aOuterRad >= aDist;
    rbFound = true;
}
}   // namespace ns_lambda_e937ea77_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140ccdfb0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_StaticObjectCache_RangeInfo_256_ctor {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ccdfb0
// src: PDB 1.10.155 (class and members)

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name, read through its placeholder.
extern const NiPoint3 NiPoint3_ZERO_2;

// src: PDB 1.10.155 (class BSActorPathingMessageQueue)
class BSActorPathingMessageQueue;

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, the reference-count policy)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template BSTSmartPointer: member pPtr and the default constructor)
template <class T, template <class> class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;  // 00
};

namespace
{
    // src: PDB 1.10.155 (struct RangeInfo: members and the default constructor)
    struct RangeInfo
    {
        RangeInfo()
            : LastTransLoc(NiPoint3_ZERO_2), LastRcvrLoc(NiPoint3_ZERO_2), spPathMessageQueue(), LastTransParent(0),
              LastRcvrParent(0), LastRange(FLT_MAX), fSignalLevel(0.0f), fNextCheckCountdown(0.0f), BestRange(FLT_MAX),
              BestSignalLevel(0.0f), BestInOuterRadius(false), IsSynced(false), bInOuterRadius(false),
              CurrentInteriorCanReceive(false)
        {
        }

        NiPoint3 LastTransLoc;    // 00
        NiPoint3 LastRcvrLoc;     // 0c
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;  // 18
        unsigned int LastTransParent;    // 20
        unsigned int LastRcvrParent;     // 24
        float LastRange;                 // 28
        float fSignalLevel;              // 2c
        float fNextCheckCountdown;       // 30
        float BestRange;                 // 34
        float BestSignalLevel;           // 38
        bool BestInOuterRadius;          // 3c
        bool IsSynced;                   // 3d
        bool bInOuterRadius;             // 3e
        bool CurrentInteriorCanReceive;  // 3f
    };

    // src: PDB 1.10.155 (class template StaticObjectCache: members and the default constructor)
    template <class T, unsigned int Count>
    class StaticObjectCache
    {
    public:
        StaticObjectCache()
        {
            iOverflowCount = 0;
            memset(ObjectStatus, 0, sizeof(ObjectStatus));
        }

        static const unsigned int uiStatusBytesC;
        T ObjectCache[Count];                   // 00
        unsigned char ObjectStatus[Count / 8];  // 4000 for Count=256
        int iOverflowCount;                     // 4020 for Count=256
    };

    template <class T, unsigned int Count>
    const unsigned int StaticObjectCache<T, Count>::uiStatusBytesC = Count / 8;

    template class StaticObjectCache<RangeInfo, 256>;
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_ctor
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
