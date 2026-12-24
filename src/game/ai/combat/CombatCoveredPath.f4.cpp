// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1408acc50
namespace ns_CombatCoveredPath_StartCoveredPath {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern float real_ff7fffff;
extern float fCombatCoveredPathCheckCoverLocationTime_uValue_str;
extern float AITimer_fTimer;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer {
public:
    T* m_pObject;
    void Release()
    {
        T* p = m_pObject;
        if (p) {
            m_pObject = 0;
            if (AtomicDecrement(&p->refCount) == 0)
                p->DeleteThis();
        }
    }
};

class CombatCoverLocation : public NiRefObject {};
class CombatPathController : public NiRefObject { public: char pad[0x30]; };

// src: RTTI
class CombatEnterCoverPathController : public CombatPathController {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afEnterCoverDistance, float afEnterCoverTweenTime, float afCoverSprintDistanceMin, float afCoverSprintDistanceMax);
};

class CombatCoverSearchResult : public NiRefObject {
public:
    bool GetResult(NiPointer<CombatCoverLocation>& arLocation);
};

class CombatPath : public NiRefObject {
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void Start();   // slot 7
    void AddPathController(CombatPathController* apController);
    char pad10[4];
    int eState;             // 0x14
    char pad18[0x40 - 0x18];
};

class CombatPathManager {
public:
    void RemovePath(const CombatPath* apPath);
};
extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;

struct AITimer_FUN {
    float a;
    float b;
};

// src: RTTI
class CombatCoveredPath : public CombatPath {
public:
    bool StartCoveredPath();

    int eInternalState;                                 // 0x40
    char pad44[4];
    NiPointer<CombatPath> spCoveredPath;                // 0x48
    NiPointer<CombatCoverLocation> spCoverLocation;     // 0x50
    NiPointer<CombatCoverSearchResult> spCoverSearchResult; // 0x58
    char pad60[0x10];
    AITimer_FUN CoverTimer;                             // 0x70
};

// src: PC_PDB_2019 0x1408acc50
bool CombatCoveredPath::StartCoveredPath()
{
    CombatPathController* controller = 0;
    if (spCoverSearchResult.m_pObject->GetResult(spCoverLocation))
    {
        controller = new CombatEnterCoverPathController(spCoverLocation.m_pObject, real_ff7fffff, real_ff7fffff, 0.0f, 0.0f);
        spCoveredPath.m_pObject->AddPathController(controller);
        spCoveredPath.m_pObject->Start();
    }
    if (spCoveredPath.m_pObject->eState != 6)
    {
        float resetTime = fCombatCoveredPathCheckCoverLocationTime_uValue_str;
        float startTime = AITimer_fTimer;
        CoverTimer.a = startTime;
        CoverTimer.b = resetTime;
        BSTSingletonSDMBase_pinstanceS_112->RemovePath(this);
    }
    else
    {
        spCoveredPath.Release();
    }
    return spCoveredPath.m_pObject != 0;
}
}   // namespace ns_CombatCoveredPath_StartCoveredPath

// @f4 0x1408ad950
namespace ns_CombatPathingRequestCovered_CreateBuilder {
// CombatPathingRequestCovered::CreateBuilder: the path builder for a covered pathing request.

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager<T>::Acquire(pObject);
    }
    template <class Y>
    BSTSmartPointer(BSTSmartPointer<Y, RefManager>&& arOther) : pObject(arOther.pObject)
    {
        arOther.pObject = 0;
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager<T>::Release(p);
    }

    T* pObject;
};

class BSPathingSolution;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    volatile long iRefCount;    // 08

    uint32_t QRequestFlags() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x144); }
    bool QFlag(uint32_t auiBit) const { return ((QRequestFlags() >> auiBit) & 1) != 0; }
};

class CombatPathBuilder
{
public:
    CombatPathBuilder(const BSTSmartPointer<CombatPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution);
    virtual ~CombatPathBuilder();

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class CombatPathBuilderCovered : public CombatPathBuilder
{
public:
    CombatPathBuilderCovered(const BSTSmartPointer<CombatPathingRequest>& arspRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution)
        : CombatPathBuilder(arspRequest, arspSolution)
    {
    }
    virtual ~CombatPathBuilderCovered();

    // stand-ins for the builder state (0x80 in all)
    void* pRequest;             // 08
    void* pSolution;            // 10
    void* pGoalPolicy;          // 18
    void* pSearchPolicy;        // 20
    void* pPathingContext;      // 28
    void* pNodeArray;           // 30
    void* pAvoidNodes;          // 38
    void* pCoverData;           // 40
    void* pCoverEdges;          // 48
    void* pCoverTarget;         // 50
    void* pCoverLocation;       // 58
    void* pDebugInfo;           // 60
    uint64_t uiState;           // 68
    uint64_t uiFlags;           // 70
    uint64_t uiTimeStamp;       // 78
};

class CombatPathingRequestCovered : public CombatPathingRequest
{
public:
    virtual CombatPathBuilder* CreateBuilder(const BSTSmartPointer<BSPathingSolution>& arspSolution);
};

class CombatPathingGoalPolicyStandard;
class CombatPathingSearchPolicyStandard;

namespace CombatPathBuilderUtilities
{
    template <class Request, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(Request* apRequest, const BSTSmartPointer<BSPathingSolution>& arspSolution);
}

// src: PC_PDB_2019 0x1408ad950
CombatPathBuilder* CombatPathingRequestCovered::CreateBuilder(const BSTSmartPointer<BSPathingSolution>& arspSolution)
{
    return (QFlag(1) && QFlag(0))
        ? CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestCovered, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(this, arspSolution)
        : new CombatPathBuilderCovered(BSTSmartPointer<CombatPathingRequestCovered>(this), arspSolution);
}
}   // namespace ns_CombatPathingRequestCovered_CreateBuilder

// @f4 0x1408add10
namespace ns_CombatPathingRequestCovered_LoadGame {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown_HeapArray<const BSNavmeshInfo*>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown_SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown_SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown_HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};
class BGSSaveGameBuffer;
class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), RTTI (vtable order)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70(BSTSmartPointer<BSPathingSolution>& arspSolution);
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait {
        static bool Read(BSPathingStreamRead& arStream, T& arValue)
        {
            return arStream.Unknown70(arValue);
        }
    };
}

// Reads pathing data from a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

// How a covered path advances.  src: PC_PDB_2019 CombatCoveredPathParameters
class CombatCoveredPathParameters {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fAdvanceDistance;
    float fStopDistance;
    float fActorHeading;
    uint32_t uiCoverKey;
};

// A combat request for a path from cover to cover.  src: PC_PDB_2019 CombatPathingRequestCovered
class CombatPathingRequestCovered : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
    BSTSmartPointer<BSPathingSolution> spPath;
    CombatCoveredPathParameters Parameters;
    uint32_t uiPathNode;
};

// Reads the request, the cover search, the path node, the parameters and the path from a save game.
// The save game still holds one more combat object after the path; it is read and dropped.
// src: PC_PDB_2019 0x1408add10
void CombatPathingRequestCovered::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    spCoverSearch = static_cast<CombatCoverSearch*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadDataEndian(&uiPathNode, sizeof(uiPathNode), sizeof(uiPathNode));
    Parameters.LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution> >::Read(stream, spPath);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestCovered_LoadGame

// @f4 0x1408aef90
namespace ns_CombatCoveredPathDebugData_ctor {
// src: PC_PDB_2019 0x1408aef90
// Game/AI/Combat/CombatCoveredPath.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& kString);
    ~BSFixedString();

    void* pData;  // BSStringPool::Entry*
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTSmartPointerIntrusiveRefCount;
class BSPathingSolution;
class CombatCoverSearchDebugData;

class CombatObject : public NiRefObject
{
public:
    virtual ~CombatObject();
};

class CombatCoveredPathDebugData : public CombatObject
{
public:
    CombatCoveredPathDebugData(const BSFixedString& arName);
    virtual ~CombatCoveredPathDebugData();

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator> CoverSearchDataArray;
    BSFixedString Name;
};

CombatCoveredPathDebugData::CombatCoveredPathDebugData(const BSFixedString& arName) : Name(arName)
{
}
}   // namespace ns_CombatCoveredPathDebugData_ctor

// @f4 0x1408af000
namespace ns_CombatCoveredPathDebugData_SaveGame {
// src: PC_PDB_2019 0x1408af000

class BSPathingSolution;
class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
class CombatCoverSearchDebugData;
class BSTSmartPointerIntrusiveRefCount { };

// A counted string the game keeps in a fixed-string cache.
class BSFixedString
{
public:
    const char* QString() const;

    void* pData;                    // 0x00
};

// The raw save block a save game buffer writes into.
class BGSSaveLoadBuffer
{
public:
    void* pBuffer;                  // 0x00
};

// The buffer a save file is written through.
class BGSSaveGameBuffer;

// Grows the save block to hold at least auiSize bytes.
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int auiSize);

class BGSSaveGameBuffer
{
public:
    virtual void Unused00();

    void SaveString(const char* apString, unsigned int auiSize);
    void SaveVariableSizedValue(unsigned int auiValue);

    // Appends one 32-bit value to the block, growing it first when it is full.
    void SaveUInt32(unsigned int auiValue)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(auiValue);
        if (uiNewPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, uiNewPosition);
        *(unsigned int*)((char*)Buffer.pBuffer + iBufferPosition) = auiValue;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;       // 0x08
    unsigned int iBufferSize;       // 0x10
    unsigned int iBufferPosition;   // 0x14
};

// The reference-counted smart pointer the engine keeps its pathing solutions in.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pObject;                     // 0x00
};

// The write side of the pathing stream hierarchy.
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();                                                                    // 0
    virtual void Unused01();                                                                            // 1
    virtual void Unused02();                                                                            // 2
    virtual void Unused03();                                                                            // 3
    virtual void Unused04();                                                                            // 4
    virtual void Unused05();                                                                            // 5
    virtual void Unused06();                                                                            // 6
    virtual void Unused07();                                                                            // 7
    virtual void Unused08();                                                                            // 8
    virtual void Unused09();                                                                            // 9
    virtual void Unused10();                                                                            // 10
    virtual void Unused11();                                                                            // 11
    virtual void Unused12();                                                                            // 12
    virtual void WritePath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath); // 13
};

// A stream that writes pathing data into a save game buffer.
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* pBuffer;     // 0x08
};

// A counted pointer that does not touch the reference count.
template <class T>
class NiPointer
{
public:
    T* Get() const { return pObject; }

    T* pObject;                     // 0x00
};

// A pair as the engine stores it in its arrays.
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

// The save/load half of the combat object hierarchy.
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;

    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    uint8_t pad08[8];               // 0x08
};

class CombatCoverSearchDebugData : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// The covered-path debugging data a combat object keeps.
class CombatCoveredPathDebugData : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;                    // 0x10
    BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>
        CoverSearchDataArray;                                                                      // 0x18
    BSFixedString Name;                                                                            // 0x30
};

void CombatCoveredPathDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObject::SaveGame(apSaveGameBuffer);

    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite* pStream = &stream;
    pStream->WritePath(spPath);

    apSaveGameBuffer->SaveString(Name.QString(), 0);

    // The array is written only when the data holds one.
    const BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>*
        pSearchData = &CoverSearchDataArray;
    unsigned int uiCount = pSearchData ? CoverSearchDataArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (unsigned int i = 0; i < uiCount; i++)
    {
        const BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >& entry = (*pSearchData)[i];
        apSaveGameBuffer->SaveUInt32(entry.first);
        CombatObject::Save(apSaveGameBuffer, entry.second.Get());
    }
}
}   // namespace ns_CombatCoveredPathDebugData_SaveGame

// @f4 0x1408af0f0
namespace ns_CombatCoveredPathDebugData_LoadGame {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    void* pHandle;
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    uint32_t LoadVariableSizedValue();

    // Reads a pooled string.  src: PC_PDB_2019 0x140d06d40 (BGSLoadGameBuffer::LoadStringA)
    void LoadStringA(BSFixedString& arFixedString);
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (CombatObjectBase)
class CombatObjectBase : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatCoverSearchDebugData)
class CombatCoverSearchDebugData : public CombatObject {
};

// A BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>.
// src: PC_PDB_2019 CombatCoveredPathDebugData::CoverSearchDataArray
class Unknown_SearchDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_SetSize_CombatCoveredPath(uint32_t auiSize);

    BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >& operator[](uint32_t auiIndex)
    {
        return static_cast<BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >*>(data)[auiIndex];
    }
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class BSTSmartPointer {
public:
    T* pObject;
};

class BSPathingSolution;

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), RTTI (vtable order)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70(BSTSmartPointer<BSPathingSolution>& arspSolution);
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait {
        static bool Read(BSPathingStreamRead& arStream, T& arValue)
        {
            return arStream.Unknown70(arValue);
        }
    };
}

// Reads pathing data from a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

// What a covered path searched, for debugging.  src: PC_PDB_2019 CombatCoveredPathDebugData
class CombatCoveredPathDebugData : public CombatObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTSmartPointer<BSPathingSolution> spPath;
    Unknown_SearchDataArray CoverSearchDataArray;
    BSFixedString Name;
};

// Reads the path, the name and the cover searches from a save game.  src: PC_PDB_2019 0x1408af0f0
void CombatCoveredPathDebugData::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatObject::LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution> >::Read(stream, spPath);
    apLoadGameBuffer->LoadStringA(Name);
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    CoverSearchDataArray.BSTArray_SetSize_CombatCoveredPath(count);
    for (uint32_t i = 0; i < count; ++i) {
        BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >& data = CoverSearchDataArray[i];
        apLoadGameBuffer->LoadDataEndian(&data.first, sizeof(data.first), sizeof(data.first));
        data.second = static_cast<CombatCoverSearchDebugData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }
}
}   // namespace ns_CombatCoveredPathDebugData_LoadGame

// @f4 0x1408b12a0
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatCoveredPath {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
class CombatPathingGoalPolicyCovered {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatCoveredPath(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatCoveredPath

// @f4 0x1408b1390
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatCoveredPath_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
class CombatPathingGoalPolicyStandard {};
// src: RTTI
class CombatPathingSearchPolicyStandard {};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatCoveredPath_2(Actor* actor, void* data)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(actor), data);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatCoveredPath_2

// @f4 0x1408b1830
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_5f967448 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class MovementMessage;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class BSNavmeshInfo;
class BSPathingCell;

// A point on the navmesh a path goes through.  src: PC_PDB_2019 (BSPathingLocation layout)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);
    void ClearTriangleData();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// One node of a path.  src: PC_PDB_2019 (layout)
class BSPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// A BSScrapArray<BSPathingLocation>.
class Unknown_Locations {
public:
    BSPathingLocation& operator[](uint32_t index) { return static_cast<BSPathingLocation*>(allocator.data)[index]; }

    uint32_t Add(const BSPathingLocation& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSPathingLocation));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSPathingLocation* slot = static_cast<BSPathingLocation*>(allocator.data) + index;
            if (slot) {
                new (slot) BSPathingLocation(item);
            }
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The captures of the lambda: the array the node locations go to.
struct Unknown_Lambda {
    Unknown_Locations* pLocations;
};

// A BSTArray<BSPathingNode> on the heap allocator.  src: PC_PDB_2019 0x1408b1830
class Unknown {
public:
    const BSPathingNode* begin() const
    {
        const BSPathingNode* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BSPathingNode*>(allocator.data);
        }
        return first;
    }
    const BSPathingNode* end() const
    {
        const BSPathingNode* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSPathingNode*>(allocator.data) + base.size;
        }
        return last;
    }

    // ForEach with the lambda that copies each node's location, without its triangle, into the target.
    BSContainer::ForEachResult BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_5f967448(const Unknown_Lambda& functor) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x1408b1830
BSContainer::ForEachResult Unknown::BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_5f967448(const Unknown_Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const BSPathingNode *it = begin(), *last = end(); it != last && result == BSContainer::kContinue; ++it) {
        uint32_t index = functor.pLocations->Add(it->Location);
        (*functor.pLocations)[index].ClearTriangleData();
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_ForEach_lambda_5f967448

// @f4 0x1408b2870
namespace ns_CombatNavmeshSearchT_ctor_CombatCoveredPath_3 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void RequestVirtual01();
    virtual void RequestVirtual02();
    virtual void RequestVirtual03();
    virtual void RequestVirtual04();
    virtual void RequestVirtual05();
    virtual void RequestVirtual06();
    virtual void RequestVirtual07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char searchState[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;
    char searchNodes[0x50];
    int eSearchState;
};

class CombatCoverSearch
{
public:
    void SetRequest(const CombatPathingRequest* apRequest);
};

class CombatPathingGoalPolicyCovered
{
public:
    CombatPathingGoalPolicyCovered() : pSearch(0), pCoverSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->InitializeSearch(this))
            eSearchState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

inline void CombatPathingGoalPolicyCovered::Setup(CombatNavmeshSearch* apSearch)
{
    pSearch = apSearch;
    pCoverSearch->SetRequest(apSearch->spRequest.pPtr);
}

typedef CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard> CombatNavmeshSearchCovered;

// src: PC_PDB_2019 0x1408b2870
template CombatNavmeshSearchCovered::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatCoveredPath_3

// @f4 0x1408b29c0
namespace ns_CombatNavmeshSearchT_ctor_CombatCoveredPath_5 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void RequestVirtual01();
    virtual void RequestVirtual02();
    virtual void RequestVirtual03();
    virtual void RequestVirtual04();
    virtual void RequestVirtual05();
    virtual void RequestVirtual06();
    virtual void RequestVirtual07();
    virtual bool InitializeSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char searchState[0x168];
    BSTSmartPointer<CombatPathingRequest> spRequest;
    char searchNodes[0x50];
    int eSearchState;
};

class CombatPathingGoalPolicyStandard
{
public:
    CombatPathingGoalPolicyStandard() : pGoal(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pGoal;
    float kGoalData[8];
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
        : CombatNavmeshSearch(apBuilder, arspRequest)
    {
        if (!spRequest->InitializeSearch(this))
            eSearchState = 2;
        GoalPolicy::Setup(this);
        SearchPolicy::Setup(this);
    }
    virtual ~CombatNavmeshSearchT();
};

typedef CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard> CombatNavmeshSearchStandard;

// src: PC_PDB_2019 0x1408b29c0
template CombatNavmeshSearchStandard::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatCoveredPath_5

// @f4 0x1408b3b40
namespace ns_CombatPathingSearchArea_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocal;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return (uiCapacityAndLocal & 0x80000000) ? aLocal : pHeap; }

    union
    {
        void* pHeap;
        char aLocal[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    ~BSTSmallArray()
    {
        if (allocator.GetData())
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocator<sizeof(T) * N> allocator;
    BSTArrayBaseOwner base;
};

class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();

    unsigned int uiRefCount;
};

class __declspec(novtable) CombatObject : public CombatObjectBase
{
public:
    virtual ~CombatObject() {}
};

namespace CombatMathUtilities {

struct GenericShape
{
    char shapeData[0x20];
};

class ShapeCollection
{
public:
    BSTSmallArray<GenericShape, 10> ShapesA;
};

}

class __declspec(novtable) CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection
{
public:
    virtual ~CombatPathingSearchArea();
};

// src: PC_PDB_2019 0x1408b3b40
CombatPathingSearchArea::~CombatPathingSearchArea()
{
}
}   // namespace ns_CombatPathingSearchArea_dtor

// @f4 0x1408b4d80
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSPathingNode {
public:
    // src: PC_PDB_2019
    BSPathingNode(const BSPathingNode& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: PC_PDB_2019 0x1408b4d80
template <>
uint32_t BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Add(const BSPathingNode& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSPathingNode));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSPathingNode*>(data) + index) BSPathingNode(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_Add

// @f4 0x1408b6af0
namespace ns_CombatPathRequest_CombatPathingRequestCovered_Build {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared.
struct SharedRef {
    SharedRef(Shared* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef()
    {
        if (object)
            object->DecRef();
    }

    Shared* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request {
    uint32_t unk00;                 // 0x00  reference count
};

Request* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef {
    RequestRef(Request* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef()
    {
        Request* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request* request;
};

// The object whose first field the request is made for.
struct Source {
    Shared* target;       // 0x00
};

struct Queue;
struct Handler;

extern Queue* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern Handler* BSTSingletonSDMBase_pinstanceS_112;

bool BSPathing_BuildPath(Queue* queue, const SharedRef& target, const RequestRef& request);
bool CombatPathManager_SetPath(Handler* handler, void* argument, const SharedRef& target,
                   const RequestRef& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_CombatPathingRequestCovered_Build(Source* source, void* argument)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    RequestRef request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, source->target, request);
    return queued ? CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, argument, source->target, request) : false;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestCovered_Build

// @f4 0x1408b6c60
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatCoveredPath {
// ---------------------------------------------------------------------------
// External symbols used by this function
// ---------------------------------------------------------------------------

extern const char string_534[];      // "CombatPathingRequestCovered"  // src: STRING
extern char MemoryManager_Instance_cbuffer[];            // memory manager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // memory manager init fence
extern unsigned int CombatPathingRequestCovered_GetClassType_uiclassType;      // CombatPathingRequestCovered class type
extern unsigned int CombatPathingRequestCovered_GetClassType_local_static_guard;      // class type init guard

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* pBuffer, unsigned int* puiInitFence);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* puiResult, const char* pszString, unsigned int uiForceCase, unsigned int uiSeed);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* pBuffer, void* pMemory, bool bAligned);

// ---------------------------------------------------------------------------
// Types
// ---------------------------------------------------------------------------

// src: PDB 1.10.155
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    unsigned int IncRef() const { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() const { return _InterlockedDecrement(&uiRefCount); }

    mutable volatile long uiRefCount;   // 0x08
};

// src: PDB 1.10.155
class CombatPathingRequest : public BSPathingRequest
{
};

// src: PDB 1.10.155
class BSPathingSolution
{
public:
    ~BSPathingSolution();

    static void operator delete(void* pMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pMemory, false);
    }

    unsigned int IncRef() const { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() const { return _InterlockedDecrement(&uiRefCount); }

    mutable volatile long uiRefCount;   // 0x00
};

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* pPtr) { pPtr->IncRef(); }

    static void Release(T* pPtr)
    {
        if (pPtr != 0 && pPtr->DecRef() == 0)
            delete pPtr;
    }
};

// src: PDB 1.10.155
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    explicit BSTSmartPointer(T* pTarget) : pPtr(pTarget) { Attach(); }

    BSTSmartPointer(const BSTSmartPointer& rOther) : pPtr(rOther.pPtr) { Attach(); }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y>& rOther) : pPtr(static_cast<T*>(rOther.pPtr)) { Attach(); }

    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* get() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;    // 0x00

private:
    void Attach()
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
};

// src: PDB 1.10.155
class CombatPathingRequestCovered
{
public:
    static unsigned int GetClassType()
    {
        if ((CombatPathingRequestCovered_GetClassType_local_static_guard & 1) == 0)
        {
            unsigned int auiClassType = 0;
            CombatPathingRequestCovered_GetClassType_local_static_guard |= 1u;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&auiClassType, string_534, 0, 0);
            CombatPathingRequestCovered_GetClassType_uiclassType = auiClassType;
        }

        return CombatPathingRequestCovered_GetClassType_uiclassType;
    }
};

// src: RTTI
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// src: PDB 1.10.155
class CombatPathingRequestBuilder
{
public:
    bool BuildPath(
        const BSTSmartPointer<CombatPathingRequest>& spRequest,
        const BSTSmartPointer<BSPathingSolution>& spRetSolution) const;
};

// src: PC_PDB_2019 0x1408b6c60
template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder
{
public:
    virtual bool BuildPath(
        const BSTSmartPointer<BSPathingRequest>& aspRequest,
        BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

// src: PC_PDB_2019 0x1408b6c60
template <class TRequest, class TBuilder>
bool AutoRegisterPathBuilderFactory<TRequest, TBuilder>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool bResult;
    if (aspRequest.get() != 0 && aspRequest->GetType() == TRequest::GetClassType())
    {
        BSTSmartPointer<BSPathingRequest> spRequest(aspRequest);
        bResult = TBuilder::BuildPath(spRequest, aspRetSolution);
    }
    else
    {
        bResult = false;
    }

    return bResult;
}

template class AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>;
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatCoveredPath

// @f4 0x1408b8a30
namespace ns_CombatPathRequest_CombatPathingRequestCovered_CreateRequest {
// src: PC_PDB_2019 0x1408b8a30

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T> static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) delete apPtr;
    }
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer& operator=(T* apPtr) {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr) RefManager::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld) RefManager::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pPtr; }
    T* pPtr;
};

class CombatCoverSearch;
class BSPathingSolution;

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    T* m_pObject;
};

class CombatPathingRequest {
public:
    CombatPathingRequest();
    virtual ~CombatPathingRequest();
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }
    long iRefCount;
    char pUnknown0C[0x168 - 0x0C];
};

struct CombatCoveredPathParameters {
    CombatCoveredPathParameters() : pUnknown00(nullptr), pUnknown08(nullptr) {}
    void* pUnknown00;
    void* pUnknown08;
};

class CombatPathingRequestCovered : public CombatPathingRequest {
public:
    CombatPathingRequestCovered() : uiPathNode(0xFFFFFFFF) {}
    virtual ~CombatPathingRequestCovered();
    NiPointer<CombatCoverSearch> spCoverSearch;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    CombatCoveredPathParameters Parameters;
    unsigned int uiPathNode;
};

template <class T>
class CombatPathRequest {
public:
    T* CreateRequest();
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

template <>
CombatPathingRequestCovered* CombatPathRequest<CombatPathingRequestCovered>::CreateRequest()
{
    spRequest = new CombatPathingRequestCovered;
    return static_cast<CombatPathingRequestCovered*>(spRequest.get());
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestCovered_CreateRequest

// @f4 0x1408bc4e0
namespace ns_CombatPathRequest_CombatPathingRequestCovered_LoadGame {

struct RefCounted;

struct RefCountedVtable
{
    void* (*destroy)(RefCounted* object, uint32_t flags);
};

struct RefCounted
{
    const RefCountedVtable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
};

struct RefPtr
{
    RefCounted* object;

    RefPtr() : object(0) {}
    RefPtr(const RefPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefPtr& operator=(const RefPtr& other)
    {
        RefPtr copy(other);
        RefCounted* previous = object;
        if (previous != copy.object) {
            object = copy.object;
            copy.object = previous;
        }
        return *this;
    }
    ~RefPtr() { Release(object); }

    static void Release(RefCounted* target)
    {
        if (target && _InterlockedDecrement(reinterpret_cast<long*>(&target->refCount)) == 0) {
            target->vtable->destroy(target, 1);
        }
    }
};

struct Source;

struct SourceVtable
{
    void* reserved[13];
    void (*fetch)(Source* source, RefPtr* result);
};

struct Source
{
    const SourceVtable* vtable;
    uint8_t field_08[8];
};

extern void PathingStreamLoadGame_ctor(Source* source);
extern void PathingStreamLoadGame_dtor(Source* source);

struct SourceScope
{
    Source source;
    SourceScope() { PathingStreamLoadGame_ctor(&source); }
    ~SourceScope() { PathingStreamLoadGame_dtor(&source); }
};

// Fetches a reference-counted object from a temporary source and stores it in a smart pointer.
void CombatPathRequest_CombatPathingRequestCovered_LoadGame(RefPtr* destination)
{
    SourceScope scope;
    RefPtr fetched;
    scope.source.vtable->fetch(&scope.source, &fetched);
    *destination = fetched;
}

}   // namespace ns_CombatPathRequest_CombatPathingRequestCovered_LoadGame

// @f4 0x1408bd300
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_2 {

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_112;
void CombatSharedPathT_CombatPath_SaveGame(void* object, void* argument);
void CombatPathRequestCovered_SaveGame(void* member, void* argument);
void PathingStreamSaveGame_ctor(void* local, void* argument);
void PathingStreamSaveGame_dtor(void* local);
void CombatPathManager_GetPath_CombatPath(void* context, void* object, void** result);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* counted);

struct Counted {
    long refCount;
};

struct Handler;

struct HandlerVTable {
    void* slot_00;
    void* slot_01;
    void* slot_02;
    void* slot_03;
    void* slot_04;
    void* slot_05;
    void* slot_06;
    void* slot_07;
    void* slot_08;
    void* slot_09;
    void* slot_0a;
    void* slot_0b;
    void* slot_0c;
    void (*Run)(Handler* self, Counted** result);
};

struct Handler {
    Handler(void* argument) { PathingStreamSaveGame_ctor(this, argument); }
    ~Handler() { PathingStreamSaveGame_dtor(this); }

    const HandlerVTable* vtable;
    void* field_08;
};

struct Owner {
    char field_00[0x80];
    int mode;
    char field_84[0x14];
    char field_98[8];
};

// Updates the object from an argument and, in one mode, runs a handler and releases its result.
void CombatPathT_SaveGame_CombatCoveredPath_2(Owner* owner, void* argument) {
    CombatSharedPathT_CombatPath_SaveGame(owner, argument);
    CombatPathRequestCovered_SaveGame(owner->field_98, argument);
    if (owner->mode == 8) {
        Handler handler(argument);
        Counted* result = 0;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, owner, reinterpret_cast<void**>(&result));
        handler.vtable->Run(&handler, &result);
        Counted* counted = result;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            BSPathingSolution_dtor(counted);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, counted, false);
        }
    }
}

}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_2

// @f4 0x1408bef40
namespace ns_CombatPathRequest_CombatPathingRequestCovered_Start {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingRequestCovered;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x1408bef40
template <>
bool CombatPathRequest<CombatPathingRequestCovered>::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestCovered_Start
