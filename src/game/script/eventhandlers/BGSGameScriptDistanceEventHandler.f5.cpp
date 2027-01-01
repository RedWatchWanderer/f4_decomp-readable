// Functions of game/script/eventhandlers/BGSGameScriptDistanceEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "shared/FixedLengthMemoryManagementPol.h"

// @f4 0x14147bd80  game/script/eventhandlers/BGSGameScriptDistanceEventHandler.cpp:294
// src: modding community (the engine's pooled string handle)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;

    void* pData;
};

// A string in a fixed buffer of N characters.  src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>)
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }

    int SPrintF(const char* format, ...);
    const T* QString() const { return pString ? pString : ""; }

private:
    T fixedBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T> class BSTSmartPointer;

namespace BSScript {

class Object {
public:
    void CastToString(char* buffer, uint32_t bufferSize, bool quoteStrings) const;
};

// src: modding community (vtable order: ConvertHandleToString is slot 15)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle();
    virtual void PersistHandle();
    virtual void ReleaseHandle();
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& name) const = 0;
};

// src: modding community (vtable order: GetObjectHandlePolicy is slot 52); the earlier slots are not modelled yet
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void CreateStruct();
    virtual void Unknown19();
    virtual void Unknown1A();
    virtual void BindNativeMethod();
    virtual void Unknown1C();
    virtual void Unknown1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unknown2D();
    virtual void Unknown2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Unknown33();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
};

}  // namespace BSScript

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};


namespace GameScript {
namespace Internal {

// A script's registration for a distance event between two objects.
struct DistanceEventData
{
    unsigned int uiRefCount;                       // 0x00
    BSTSmartPointer<BSScript::Object> spObject;    // 0x08 the registered script object
    uint64_t uiObjectA;                            // 0x10 handle of the first object
    uint64_t uiObjectB;                            // 0x18 handle of the second object
    float fDistanceSquared;                        // 0x20
    int iType;                                     // 0x24 0: fires when closer than the distance
};

}  // namespace Internal
}  // namespace GameScript

// The lambda in Game/Script/EventHandlers/BGSGameScriptDistanceEventHandler.cpp that describes one distance event
// registration: what it captures, in order.
class lambda_47fb9cba502debe7eadb015ef20a4823 {
public:
    void operator()(BSFixedString& arMessage) const;

private:
    const char* apLinePrefix;
    uint64_t aScriptName;
    BSScript::IVirtualMachine& aVM;
    const GameScript::Internal::DistanceEventData& __this;
};

// src: PC_PDB_2019 0x14147bd80
void lambda_47fb9cba502debe7eadb015ef20a4823::operator()(BSFixedString& arMessage) const
{
    char buffer[1024];
    __this.spObject.pPtr->CastToString(buffer, 1024, false);

    BSScript::IObjectHandlePolicy& handlePolicy = aVM.GetObjectHandlePolicy();
    BSFixedString objString1;
    BSFixedString objString2;
    handlePolicy.ConvertHandleToString(__this.uiObjectA, objString1);
    handlePolicy.ConvertHandleToString(__this.uiObjectB, objString2);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> objectName;
    const float fDistance = sqrtf(__this.fDistanceSquared);
    const char* pObjectB = objString2.QString();
    const char* pObjectA = objString1.QString();
    objectName.SPrintF("%s%s registered for distance event between %s and %s at distance: %s %f units", apLinePrefix, buffer, pObjectA, pObjectB,
                        __this.iType == 0 ? "less than" : "greater than", fDistance);
    arMessage = objectName.QString();
}
