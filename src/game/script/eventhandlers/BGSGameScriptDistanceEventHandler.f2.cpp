// Functions of game/script/eventhandlers/BGSGameScriptDistanceEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <math.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14147b410  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:130
namespace ns_GameScript_Internal_DistanceEventData_Update {
namespace BSScript {
class Object;
struct IObjectHandlePolicy;
}

template <>
class BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> {
public:
    BSScript::Object* pPtr;
};

template <class Sig>
class BSTThreadScrapFunction;

namespace GameScript {
namespace Internal {

class DistanceEventData : public BSIntrusiveRefCounted {
public:
    enum EventType {
        kEventType_LessThan = 0,
        kEventType_GreaterThan = 1
    };

    BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> pObject;
    unsigned __int64 hObj1;
    unsigned __int64 hObj2;
    float fDistanceSq;
    EventType eEventType;

    bool Update(BSScript::IObjectHandlePolicy const& aHandlePolicy, BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, EventType)> const& aSendEventFunctor) const;

private:
    // Q14: GetObjectA only writes through its out-parameter; marking it noalias preserves the game's single load of pobj2Refr across GetDistanceSqFromReference.
    __declspec(noalias) static bool GetObjectA(unsigned __int64 aHandle, BSScript::IObjectHandlePolicy const& aHandlePolicy, TESObjectREFR*& aOutObject);
};

}
}

extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const* aSelf, TESObjectREFR const* aRef, bool aAllowDisabled, bool aIgnoreSpace, bool aUse3D);
extern void std_Func_class_operator_call_DistanceEventData(BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, GameScript::Internal::DistanceEventData::EventType)> const* aFunctor, BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const& aObject, TESObjectREFR* aObj1, TESObjectREFR* aObj2, float aDistance, GameScript::Internal::DistanceEventData::EventType aEventType);

// src: PC_PDB_2019 0x14147b410
bool GameScript::Internal::DistanceEventData::Update(BSScript::IObjectHandlePolicy const& aHandlePolicy, BSTThreadScrapFunction<void (BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> const&, TESObjectREFR*, TESObjectREFR*, float, EventType)> const& aSendEventFunctor) const
{
    TESObjectREFR* pobj1Refr = nullptr;
    TESObjectREFR* pobj2Refr = nullptr;

    if (!GetObjectA(hObj1, aHandlePolicy, pobj1Refr))
        return false;
    if (!GetObjectA(hObj2, aHandlePolicy, pobj2Refr))
        return false;

    float testDistanceSq = FLT_MAX;
    if (pobj1Refr && pobj2Refr) {
        testDistanceSq = TESObjectREFR_GetDistanceSqFromReference(pobj1Refr, pobj2Refr, true, false, true);
    } else if (!pobj1Refr && !pobj2Refr) {
        return false;
    }

    if ((eEventType == kEventType_LessThan && testDistanceSq != FLT_MAX && testDistanceSq <= fDistanceSq) ||
        (eEventType == kEventType_GreaterThan && (testDistanceSq == FLT_MAX || testDistanceSq >= fDistanceSq))) {
        std_Func_class_operator_call_DistanceEventData(&aSendEventFunctor, pObject, pobj1Refr, pobj2Refr, sqrtf(testDistanceSq), eEventType);
        return true;
    }
    return false;
}
}   // namespace ns_GameScript_Internal_DistanceEventData_Update

// @f4 0x14147b960  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:263
namespace ns_GameScript_Internal_DistanceEventData_ConvertToLogMessage {

class BSFixedString {  // src: PDB 1.10.155
public:
    void* pData;  // BSStringPool::Entry*
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const char* aString) throw();
    const char* QString() const throw();
};

namespace BSScript {

struct IObjectHandlePolicy {  // src: PDB 1.10.155
    virtual void vf00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual void GetHandleForObject() = 0;
    virtual void HasParent() = 0;
    virtual void GetParentHandle() = 0;
    virtual void GetHandleScriptsMovedFrom() = 0;
    virtual void GetSaveRemappedHandle() = 0;
    virtual void GetObjectForHandle() = 0;
    virtual void PersistHandle() = 0;
    virtual void ReleaseHandle() = 0;
    virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& aOut) const throw() = 0;
};

}  // namespace BSScript

struct BSStaticStringT_1024 {  // src: PDB 1.10.155
    char pMemberString[0x400];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern "C" {
void BSScript_Object_CastToString(void* aObject, char* aBuffer, unsigned int aBufferSize, bool aForce) throw();
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStaticStringT_1024* aDest, const char* aFormat, const char* a1, const char* a2,
                   const char* a3, const char* a4, double a5) throw();
}

namespace GameScript { namespace Internal {

class DistanceEventData {  // src: PDB 1.10.155
public:
    char base[8];
    void* pObject;
    unsigned __int64 hObj1;
    unsigned __int64 hObj2;
    float fDistanceSq;
    int eEventType;

    void ConvertToLogMessage(const BSScript::IObjectHandlePolicy& aHandlePolicy,
                             BSFixedString& arsMessage) const throw();
};

}}  // namespace GameScript::Internal

// src: PC_PDB_2019 0x14147b960
void GameScript::Internal::DistanceEventData::ConvertToLogMessage(
    const BSScript::IObjectHandlePolicy& aHandlePolicy,
    BSFixedString& arsMessage) const throw()
{
    BSStaticStringT_1024 smessageBuffer;
    char sobjectName[0x400];

    void* pPtr = this->pObject;
    if (pPtr != nullptr)
        BSScript_Object_CastToString(pPtr, sobjectName, 0x400, false);
    else
        strcpy_s(sobjectName, 0x400, "<nullptr>");

    BSFixedString sobjString1;
    BSFixedString sobjString2;

    aHandlePolicy.ConvertHandleToString(this->hObj1, sobjString1);
    aHandlePolicy.ConvertHandleToString(this->hObj2, sobjString2);

    smessageBuffer.pString = nullptr;
    smessageBuffer.sLen = 0;
    smessageBuffer.sMaxLen = 0;

    float fDistV = sqrtf(this->fDistanceSq);

    const char* v8 = sobjString2.QString();
    const char* v9 = sobjString1.QString();
    const char* v10 = (this->eEventType == 0) ? "less than" : "greater than";

    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&smessageBuffer, "\t%s Source: %s Target: %s Distance: %s %f units", sobjectName, v9, v8, v10,
                  (double)fDistV);

    arsMessage = (smessageBuffer.pString != nullptr) ? smessageBuffer.pString : "";
    smessageBuffer.pString = nullptr;
}
}   // namespace ns_GameScript_Internal_DistanceEventData_ConvertToLogMessage
