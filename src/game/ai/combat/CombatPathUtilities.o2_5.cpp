// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <cstdint>
#include <stdint.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141230fa0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_50 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationLocations_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_50

// @f4 0x141231110
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_51 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationRefs_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_51

// @f4 0x141231280
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_52 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: symbol map (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x68];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationFollowActor)
class CombatPathDestinationFollowActor
{
public:
    virtual ~CombatPathDestinationFollowActor();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x40];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141231280
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>;
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_52

// @f4 0x141231400
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_53 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_112;

struct BGSLoadGameBuffer;

struct BSPathingRequest {
    void** vtable;
    volatile long refCount; // +0x08
};

struct BSPathingSolution {
    volatile long refCount; // +0x00
};

struct PathingStreamLoadGame {
    void** vtable;
    BGSLoadGameBuffer* apLoadGameBuffer;
};

struct CombatPathDestinationActor {
    char pad[0x40];
};

struct CombatPathRequestFlight {
    char pad[0x40];
};

struct CombatPath {
    void** vtable;
    char pad08[0x0C];
    int eState; // +0x14
    char pad18[0x28];
    CombatPathDestinationActor destinationActor; // +0x40
    CombatPathRequestFlight requestFlight;       // +0x80
};

extern "C" {
    void PathingStreamLoadGame_ctor(PathingStreamLoadGame* stream, BGSLoadGameBuffer* buffer);
    void PathingStreamLoadGame_dtor(PathingStreamLoadGame* stream);
    void CombatPath_LoadGame(CombatPath* path, BGSLoadGameBuffer* buffer);
    void CombatPathDestinationActor_LoadGame(CombatPathDestinationActor* dest, BGSLoadGameBuffer* buffer);
    void CombatPathManager_QueueRequest(void* manager, CombatPath* path, void* request);
    void CombatPathManager_SetPath(void* manager, CombatPath* path, void* request, void* solution);
    void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(CombatPathRequestFlight* req, BGSLoadGameBuffer* buffer);
    void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void BSPathingSolution_dtor(BSPathingSolution* solution);
}

// CombatPathT<CombatPath,CombatPathRequestFlight,CombatPathDestinationActor>::LoadGame // src: PDB 1.10.155
void CombatPathT_LoadGame_CombatPathUtilities_49(CombatPath* thisPtr, BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPath_LoadGame(thisPtr, apLoadGameBuffer);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&thisPtr->requestFlight, apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(&thisPtr->destinationActor, apLoadGameBuffer);

    int state = thisPtr->eState;
    if (state == 8)
    {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);

        BSPathingSolution* sppath = nullptr;
        typedef bool (__fastcall *DoReadSolutionFn)(PathingStreamLoadGame*, BSPathingSolution**);
        ((DoReadSolutionFn)stream.vtable[14])(&stream, &sppath);

        typedef BSPathingRequest* (__fastcall *GetRequestFn)(CombatPath*);
        BSPathingRequest* arspRequest = ((GetRequestFn)thisPtr->vtable[18])(thisPtr);
        if (arspRequest != nullptr)
        {
            _InterlockedIncrement(&arspRequest->refCount);
        }

        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, thisPtr, &arspRequest, &sppath);

        BSPathingRequest* reqToRelease = arspRequest;
        if (reqToRelease != nullptr && _InterlockedDecrement(&reqToRelease->refCount) == 0)
        {
            typedef void (__fastcall *DtrFn)(BSPathingRequest*, int);
            ((DtrFn)reqToRelease->vtable[0])(reqToRelease, 1);
        }

        BSPathingSolution* solToRelease = sppath;
        if (solToRelease != nullptr && _InterlockedDecrement(&solToRelease->refCount) == 0)
        {
            BSPathingSolution_dtor(solToRelease);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, solToRelease, false);
        }

        PathingStreamLoadGame_dtor(&stream);
    }
    else if (state == 7)
    {
        typedef BSPathingRequest* (__fastcall *GetRequestFn)(CombatPath*);
        BSPathingRequest* request = ((GetRequestFn)thisPtr->vtable[18])(thisPtr);
        if (request != nullptr)
        {
            _InterlockedIncrement(&request->refCount);
        }

        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, thisPtr, &request);

        BSPathingRequest* reqToRelease = request;
        if (reqToRelease != nullptr && _InterlockedDecrement(&reqToRelease->refCount) == 0)
        {
            typedef void (__fastcall *DtrFn)(BSPathingRequest*, int);
            ((DtrFn)reqToRelease->vtable[0])(reqToRelease, 1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_53

// @f4 0x141231570
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_54 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_54

// @f4 0x1412316d0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_55 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestAdapter_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestAdapter_LoadGame(&sub1, arg);
    CombatPathDestinationRef_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_55

// @f4 0x141231830
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_56 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestFlyingAttack_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestFlyingAttack_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_56

// @f4 0x141231990
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_57 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestHover_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestHover_LoadGame(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_57

// @f4 0x141231af0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_58 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestLanding_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestLanding_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_58

// @f4 0x141231c50
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_59 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationLocations_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_59

// @f4 0x141231db0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_60 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationRefs_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_60

// @f4 0x141231f20
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_61 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t unk48;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestOrbit_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestOrbit_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_61

// @f4 0x141232080
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_62 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_62

// @f4 0x1412321e0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_63 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_63

// @f4 0x141232350
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_64 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_64

// @f4 0x1412324b0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_65 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationRef_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationRef_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_65

// @f4 0x141232610
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_66 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequest_CombatPathingRequestStandard_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequest_CombatPathingRequestStandard_LoadGame(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_66

// @f4 0x141232770
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_67 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationLocations_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationLocations_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_67

// @f4 0x1412328d0
namespace ns_CombatPathT_LoadGame_CombatPathUtilities_68 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestWeightedMultiGoal_LoadGame(void* sub, void* arg);
void CombatPathDestinationRefs_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestWeightedMultiGoal_LoadGame(&sub1, arg);
    CombatPathDestinationRefs_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPathUtilities_68

// @f4 0x141232a40
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathUtilities {
void CombatPathingSearchPolicyStandard_LoadGame(char*, void*);
void CombatPathingRequest_LoadGame(char*);
void CombatPathingGoalPolicyFollow_LoadGame(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CombatPathingRequestGeneric_LoadGame_CombatPathUtilities(char* p0, void* p1)
{
    CombatPathingRequest_LoadGame(p0);
    CombatPathingGoalPolicyFollow_LoadGame((p0 + 0x168), p1);
    CombatPathingSearchPolicyStandard_LoadGame((p0 + 0x1D0), p1);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathUtilities

// @f4 0x141232b70
namespace ns_CombatPathRequest_Queue_CombatPathUtilities {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_Queue_CombatPathUtilities(Ref** self, void* arg2) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg2, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathUtilities

// @f4 0x141232bc0
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Queue {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_CombatPathingRequestMultiGoal_Queue(Ref** self, void* arg2) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg2, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_Queue

// @f4 0x141232c10
namespace ns_CombatPathRequest_CombatPathingRequestStandard_Queue {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;
extern "C" bool CombatPathManager_QueuePath(void*, void*, const SmartPtr& p);
bool CombatPathRequest_CombatPathingRequestStandard_Queue(Ref** self, void* arg2) {
    return CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg2, SmartPtr(*self));
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_Queue

// @f4 0x141232c60
namespace ns_CombatPathRequestAdapter_PathingRequestFly_Queue {
extern "C" void BSPathingRequest_CopyTo(void* self, void* ptr);
extern "C" bool CombatPathManager_QueuePath(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;

struct Cls {
    void* vtable;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" bool CombatPathRequestAdapter_PathingRequestFly_Queue(Cls* self, void* arg)
{
    Ref* rbx = *reinterpret_cast<Ref**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    BSPathingRequest_CopyTo(*reinterpret_cast<void**>(self), rbx);
    Ref* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg, &local);
    Ref* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFly_Queue

// @f4 0x141232d00
namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Queue {
extern "C" void BSPathingRequest_CopyTo(void* self, void* ptr);
extern "C" bool CombatPathManager_QueuePath(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;

struct Cls {
    void* vtable;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" bool CombatPathRequestAdapter_PathingRequestFlyAction_Queue(Cls* self, void* arg)
{
    Ref* rbx = *reinterpret_cast<Ref**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    BSPathingRequest_CopyTo(*reinterpret_cast<void**>(self), rbx);
    Ref* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg, &local);
    Ref* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyAction_Queue

// @f4 0x141232da0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Queue {
extern "C" void BSPathingRequest_CopyTo(void* self, void* ptr);
extern "C" bool CombatPathManager_QueuePath(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;

struct Cls {
    void* vtable;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" bool CombatPathRequestAdapter_PathingRequestFlyHover_Queue(Cls* self, void* arg)
{
    Ref* rbx = *reinterpret_cast<Ref**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    BSPathingRequest_CopyTo(*reinterpret_cast<void**>(self), rbx);
    Ref* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg, &local);
    Ref* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyHover_Queue

// @f4 0x141232e40
namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Queue {
extern "C" void BSPathingRequest_CopyTo(void* self, void* ptr);
extern "C" bool CombatPathManager_QueuePath(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;

struct Cls {
    void* vtable;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" bool CombatPathRequestAdapter_PathingRequestFlyLand_Queue(Cls* self, void* arg)
{
    Ref* rbx = *reinterpret_cast<Ref**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    BSPathingRequest_CopyTo(*reinterpret_cast<void**>(self), rbx);
    Ref* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg, &local);
    Ref* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyLand_Queue

// @f4 0x141232ee0
namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue {
extern "C" void BSPathingRequest_CopyTo(void* self, void* ptr);
extern "C" bool CombatPathManager_QueuePath(void* self, void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_112;

struct Cls {
    void* vtable;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" bool CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(Cls* self, void* arg)
{
    Ref* rbx = *reinterpret_cast<Ref**>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + 0x168);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    BSPathingRequest_CopyTo(*reinterpret_cast<void**>(self), rbx);
    Ref* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg, &local);
    Ref* rcx = local;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rcx, 1);
        }
    }
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(rbx, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue

// @f4 0x141232f90
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 280);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities

// @f4 0x141232ff0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_2 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_2(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_2

// @f4 0x141233000
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_3 {
struct CombatPathT_QueueRequest_CombatPathUtilities_3_Path {
    uint8_t base[0xd0];
    uint8_t request[1];
};

void CombatPathRequestAdapter_PathingRequestFly_Queue(void* request, CombatPathT_QueueRequest_CombatPathUtilities_3_Path* path);

// Forwards the embedded request member together with the owning path.
void CombatPathT_QueueRequest_CombatPathUtilities_3(CombatPathT_QueueRequest_CombatPathUtilities_3_Path* path)
{
    CombatPathRequestAdapter_PathingRequestFly_Queue(path->request, path);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_3

// @f4 0x141233010
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_4 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_4(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_4

// @f4 0x141233020
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_5 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_5(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Queue(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_5

// @f4 0x141233030
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_6 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_6(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Queue(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_6

// @f4 0x141233040
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_7 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_7(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Queue(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_7

// @f4 0x141233050
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_8 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_8(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_8

// @f4 0x1412330b0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_9 {
// A polymorphic object with an atomic reference count; when the last reference is dropped its
// destruction is dispatched through the first virtual slot.
struct RefCountedObject {
    virtual void Release(uint32_t flags) = 0;
    uint32_t refCount;
};

struct CombatPathState {
    char pad[0x120];
    RefCountedObject* target;
};

extern void* BSTSingletonSDMBase_pinstanceS_112;
bool CombatPathManager_QueuePath(void* queue, void* owner, RefCountedObject** target);

// Submits a path request while keeping the destination object alive across the call.
bool CombatPathT_QueueRequest_CombatPathUtilities_9(CombatPathState* self) {
    RefCountedObject* target = self->target;
    if (target)
        _InterlockedIncrement((long*)&target->refCount);
    bool ok = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &target);
    RefCountedObject* p = target;
    if (p) {
        if (_InterlockedDecrement((long*)&p->refCount) == 0)
            p->Release(1);
    }
    return ok;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_9

// @f4 0x141233110
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_10 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_10(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_10

// @f4 0x141233120
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_11 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_11(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_11

// @f4 0x141233130
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_12 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_12(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 272);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_12

// @f4 0x141233190
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_13 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_13(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_13

// @f4 0x1412331f0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_14 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_14(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 264);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_14

// @f4 0x141233250
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_15 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_15(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_15

// @f4 0x141233260
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_16 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_16(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_16

// @f4 0x1412332c0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_17 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_17(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 288);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_17

// @f4 0x141233320
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_18 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_18(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 224);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_18

// @f4 0x141233380
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_19 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_19(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_19

// @f4 0x141233390
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_20 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_20(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_20

// @f4 0x1412333a0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_21 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_21(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_21

// @f4 0x1412333b0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_22 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_22(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Queue(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_22

// @f4 0x1412333c0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_23 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_23(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Queue(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_23

// @f4 0x1412333d0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_24 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_24(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Queue(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_24

// @f4 0x1412333e0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_25 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_25(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_25

// @f4 0x141233440
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_26 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_26(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 232);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_26

// @f4 0x1412334a0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_27 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_27(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_27

// @f4 0x1412334b0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_28 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_28(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_28

// @f4 0x1412334c0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_29 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_29(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 216);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_29

// @f4 0x141233520
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_30 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_30(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_30

// @f4 0x141233580
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_31 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_31(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_31

// @f4 0x1412335e0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_32 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_32(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_32

// @f4 0x1412335f0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_33 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_33(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_33

// @f4 0x141233650
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_34 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_34(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 232);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_34

// @f4 0x1412336b0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_35 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_35(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 192);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_35

// @f4 0x141233710
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_36 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_36(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_36

// @f4 0x141233720
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_37 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_37(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_37

// @f4 0x141233730
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_38 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_38(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_38

// @f4 0x141233740
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_39 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_39(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Queue(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_39

// @f4 0x141233750
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_40 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_40(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Queue(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_40

// @f4 0x141233760
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_41 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_41(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Queue(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_41

// @f4 0x141233770
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_42 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_42(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_42

// @f4 0x1412337d0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_43 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_43(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 200);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_43

// @f4 0x141233830
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_44 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_44(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_44

// @f4 0x141233840
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_45 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_45(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_45

// @f4 0x141233850
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_46 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_46(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 184);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_46

// @f4 0x1412338b0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_47 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_47(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_47

// @f4 0x141233910
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_48 {
struct PathRegistry;

struct PathDestination {
    virtual void Destroy(uint32_t destructionFlags);
    long referenceCount;
};

struct DestinationReference {
    PathDestination* destination;

    DestinationReference(const DestinationReference& source)
        : destination(source.destination)
    {
        if (destination)
            _InterlockedIncrement(&destination->referenceCount);
    }

    void Release()
    {
        PathDestination* value = destination;
        if (value && _InterlockedDecrement(&value->referenceCount) == 0)
            value->Destroy(1);
    }
};

struct CombatCoveredPath {
    unsigned char pathState[0xb0];
    DestinationReference target;

    bool CombatPathT_QueueRequest_CombatPathUtilities_48();
};

extern PathRegistry* BSTSingletonSDMBase_pinstanceS_112;

bool CombatPathManager_QueuePath(PathRegistry* registry, CombatCoveredPath* path, DestinationReference* destination);

bool CombatCoveredPath::CombatPathT_QueueRequest_CombatPathUtilities_48()
{
    DestinationReference destination(target);
    const bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, this, &destination);
    destination.Release();
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_48

// @f4 0x141233970
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_49 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_49(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_49

// @f4 0x141233980
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_50 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_50(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_50

// @f4 0x1412339e0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_51 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_51(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 200);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_51

// @f4 0x141233a40
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_52 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_52(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 136);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_52

// @f4 0x141233aa0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_53 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_QueueRequest_CombatPathUtilities_53();
};

void CombatPathRequestAdapter_PathingRequestFly_Queue(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_QueueRequest_CombatPathUtilities_53()
{
    CombatPathRequestAdapter_PathingRequestFly_Queue(&member, this);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_53

// @f4 0x141233ab0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_54 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_54(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_54

// @f4 0x141233ac0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_55 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_55(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Queue(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_55

// @f4 0x141233ad0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_56 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_56(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Queue(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_56

// @f4 0x141233ae0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_57 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_57(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Queue(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_57

// @f4 0x141233af0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_58 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_58(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Queue(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_58

// @f4 0x141233b00
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_59 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_59(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_59

// @f4 0x141233b60
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_60 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_60(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 144);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_60

// @f4 0x141233bc0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_61 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_61(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Queue(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_61

// @f4 0x141233bd0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_62 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_62(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_62

// @f4 0x141233be0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_63 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_63(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 128);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_63

// @f4 0x141233c40
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_64 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_64(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_64

// @f4 0x141233ca0
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_65 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_65(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_65

// @f4 0x141233d00
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_66 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_QueueRequest_CombatPathUtilities_66(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_66

// @f4 0x141233d10
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_67 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatPathUtilities_67(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_67

// @f4 0x141233d70
namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_68 {
// Base of the reference-counted combat objects (src: PDB 1.10.155). Its first vtable slot is the
// deleting destructor, reached with the delete flag when the last reference goes away.
struct NiRefObject
{
    virtual void DeleteThis(int aFlag);  // src: reasoned
    unsigned int m_uiRefCount;           // +0x08
};

// Intrusive smart pointer used for the pathing requests (src: PDB 1.10.155).
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSPathingRequest : NiRefObject
{
};

// Pathing request object handed to the combat path manager (src: PDB 1.10.155).
struct CombatPathT
{
    void* pVtbl;                 // +0x00
    unsigned int m_uiRefCount;   // +0x08
    unsigned int m_unk0C;        // +0x0C
    void* pUnk10;                // +0x10
    void* pUnk18;                // +0x18
    void* pUnk20;                // +0x20
    void* pUnk28;                // +0x28
    void* pUnk30;                // +0x30
    void* pUnk38;                // +0x38
    void* pUnk40;                // +0x40
    void* pUnk48;                // +0x48
    void* pUnk50;                // +0x50
    void* pUnk58;                // +0x58
    void* pUnk60;                // +0x60
    void* pUnk68;                // +0x68
    void* pUnk70;                // +0x70
    void* pUnk78;                // +0x78
    void* pUnk80;                // +0x80
    void* pUnk88;                // +0x88
    BSTSmartPointer<BSPathingRequest> spRequest;  // +0x90
};

struct CombatPathManager
{
};

// CombatPathManager::QueuePath (src: PDB 1.10.155)
bool CombatPathManager_QueuePath(CombatPathManager* apManager, CombatPathT* apPath,
                   const BSTSmartPointer<BSPathingRequest>* aspRequest);

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;  // the path manager singleton instance

// src: PDB 1.10.155
// CombatPathT<CombatPath,CombatPathRequestWeightedMultiGoal,CombatPathDestinationRefs>::QueueRequest:
// hands a copy of the pathing request to the manager and reports whether it was queued.
bool CombatPathT_QueueRequest_CombatPathUtilities_68(CombatPathT* apPath)
{
    BSPathingRequest* pRequest = apPath->spRequest.pPtr;
    if (pRequest != nullptr) {
        _InterlockedIncrement((long*)&pRequest->m_uiRefCount);
    }
    bool bQueued = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, apPath,
                                 (const BSTSmartPointer<BSPathingRequest>*)&pRequest);
    if (pRequest != nullptr) {
        BSPathingRequest* pQueued = pRequest;
        if (_InterlockedDecrement((long*)&pQueued->m_uiRefCount) == 0) {
            pQueued->DeleteThis(1);
        }
    }
    return bQueued;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPathUtilities_68

// @f4 0x141233df0
namespace ns_CombatPathRequest_SaveGame_CombatPathUtilities {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatPathUtilities(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathUtilities

// @f4 0x141233e50
namespace ns_CombatPathRequest_CombatPathingRequestStandard_SaveGame {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_CombatPathingRequestStandard_SaveGame(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_SaveGame

// @f4 0x141233eb0
namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathUtilities {
struct Stream;

class Shared
{
public:
    virtual void* Delete(uint32_t flags);
    long count;
};

struct SharedRef
{
    Shared* ptr;
};

class WriterBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Write(SharedRef* ref);

    char pad08[8];
};

class Writer_PathingStreamSaveGame_ctor : public WriterBase
{
public:
    Writer_PathingStreamSaveGame_ctor(Stream* stream) throw();
};

struct Part08 { char data[8]; void CombatPathingGoalPolicyFollow_SaveGame(Stream* stream) throw(); };
struct Part70 { char data[8]; void CombatPathingSearchPolicyStandard_SaveGame(Stream* stream) throw(); };

void PathingStreamSaveGame_dtor(WriterBase* writer) throw();

struct Object
{
    void CombatPathRequestGeneric_SaveGame_CombatPathUtilities(Stream* stream);

    Shared* shared;   // 0x00
    Part08 part08;    // 0x08
    char pad10[0x70 - 0x10];
    Part70 part70;    // 0x70
};

void Object::CombatPathRequestGeneric_SaveGame_CombatPathUtilities(Stream* stream)
{
    {
        Writer_PathingStreamSaveGame_ctor writer(stream);
        SharedRef ref;
        ref.ptr = shared;
        if (ref.ptr) {
            _InterlockedIncrement(&ref.ptr->count);
        }
        WriterBase& base = writer;
        base.Write(&ref);
        Shared* p = ref.ptr;
        if (p) {
            if (_InterlockedDecrement(&p->count) == 0) {
                p->Delete(1);
            }
        }
        PathingStreamSaveGame_dtor(&writer);
    }
    part08.CombatPathingGoalPolicyFollow_SaveGame(stream);
    part70.CombatPathingSearchPolicyStandard_SaveGame(stream);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatPathUtilities

// @f4 0x141233f40
namespace ns_CombatPathT_SaveGame_CombatPathUtilities {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathUtilities(void* p, void* arg);
void CombatPathDestinationFollowActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathUtilities(self + 280, arg);
    CombatPathDestinationFollowActor_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities

// @f4 0x1412343b0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_5 {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestFlyingAttack_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_2(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestFlyingAttack_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_5

// @f4 0x141234480
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_6 {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestHover_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_3(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestHover_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_6

// @f4 0x141234550
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_7 {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestLanding_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_4(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestLanding_SaveGame(self + 208, arg);
    CombatPathDestinationLocation_SaveGame(self + 232, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_7

// @f4 0x141234890
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_10 {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestOrbit_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_5(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestOrbit_SaveGame(self + 208, arg);
    CombatPathDestinationLocation_SaveGame(self + 224, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_10

// @f4 0x141234f60
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_16 {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestWeightedMultiGoal_SaveGame(void* p, void* arg);
void CombatPathDestinationLocations_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_6(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestWeightedMultiGoal_SaveGame(self + 208, arg);
    CombatPathDestinationLocations_SaveGame(self + 240, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_16

// @f4 0x141235040
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_17 {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestWeightedMultiGoal_SaveGame(void* p, void* arg);
void CombatPathDestinationRefs_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_7(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestWeightedMultiGoal_SaveGame(self + 288, arg);
    CombatPathDestinationRefs_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_17

// @f4 0x141235120
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_18 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathUtilities(void* p, void* arg);
void CombatPathDestinationFollowActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_8(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathUtilities(self + 224, arg);
    CombatPathDestinationFollowActor_SaveGame(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_18

// @f4 0x141235590
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_22 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestFlyingAttack_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_9(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestFlyingAttack_SaveGame(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_22

// @f4 0x141235660
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_23 {
struct SaveBuffer;
struct PathRegistry;
struct MemoryManager;
struct ActorPath;
struct PathRoot;
struct PathEntry;

struct PathSnapshot {
    PathRoot* root;
    PathEntry* entries;
    uint64_t capacity;
    uint32_t count;
};

struct SavedPath {
    volatile long referenceCount;
};

struct SavedPathPtr {
    SavedPath* path;
};

struct PathSaveStream {
    typedef void (*WritePath)(PathSaveStream*, SavedPathPtr*);
    const WritePath* dispatch;
    SaveBuffer* buffer;

    void Write(SavedPathPtr& path)
    {
        const size_t savedPathSlot = 13;
        dispatch[savedPathSlot](this, &path);
    }
};

struct ActorPath {
    unsigned char basePathState[0x80];
    uint32_t status;
    unsigned char requestState[0x14];
    PathSnapshot snapshot;
};

extern "C" {
    extern PathRegistry* BSTSingletonSDMBase_pinstanceS_112;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    extern int32_t MemoryManager_Instance_uiinitFence;
    void CombatSharedPathT_CombatPath_SaveGame(ActorPath*, SaveBuffer*);
    void CombatPathRequestHover_SaveGame(const PathSnapshot* snapshot, SaveBuffer* buffer);

    void PathingStreamSaveGame_ctor(PathSaveStream*, SaveBuffer*);
    void PathingStreamSaveGame_dtor(PathSaveStream*);
    void CombatPathManager_GetPath_CombatPath(PathRegistry*, ActorPath*, SavedPathPtr*);
    void BSPathingSolution_dtor(SavedPath*);
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

void CombatPathT_SaveGame_CombatPathUtilities_10(ActorPath* path, SaveBuffer* buffer)
{
    CombatSharedPathT_CombatPath_SaveGame(path, buffer);
    CombatPathRequestHover_SaveGame(&path->snapshot, buffer);

    if (path->status == 8) {
        PathSaveStream stream;
        PathingStreamSaveGame_ctor(&stream, buffer);
        SavedPathPtr saved = { 0 };
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, path, &saved);
        stream.Write(saved);

        SavedPath* retained = saved.path;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0) {
            BSPathingSolution_dtor(retained);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, retained, false);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_23

// @f4 0x141235730
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_24 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestLanding_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_11(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestLanding_SaveGame(self + 152, arg);
    CombatPathDestinationLocation_SaveGame(self + 176, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_24

// @f4 0x141235a70
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_27 {
class BGSSaveFormBuffer;
class CombatPath;
class CombatPathDestinationLocation;
class CombatPathRequestOrbit;
class CombatPathManager;
class MemoryManager;

template <class Path>
class CombatSharedPathT;

template <class Base, class Request, class Destination>
class CombatPathT {
public:
    void Save(BGSSaveFormBuffer* buffer);
};

typedef CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation> SharedOrbitPath;

struct SerializedPath {
    volatile long referenceCount;
};

struct PathingStreamSaveGame {
    typedef void (*WritePath)(PathingStreamSaveGame*, SerializedPath**);

    const WritePath* dispatch;
    BGSSaveFormBuffer* buffer;
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatSharedPathT_CombatPath_SaveGame(SharedOrbitPath* path, BGSSaveFormBuffer* buffer);
void CombatPathRequestOrbit_SaveGame(CombatPathRequestOrbit* request, BGSSaveFormBuffer* buffer);
void CombatPathDestinationLocation_SaveGame(CombatPathDestinationLocation* destination, BGSSaveFormBuffer* buffer);
void PathingStreamSaveGame_ctor(PathingStreamSaveGame* stream, BGSSaveFormBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* stream);
void CombatPathManager_GetPath_CombatPath(CombatPathManager* manager, SharedOrbitPath* path, SerializedPath** result);
void BSPathingSolution_dtor(SerializedPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: RTTI (owning path specialization) and the PathingStreamSaveGame writer.
template <>
void SharedOrbitPath::Save(BGSSaveFormBuffer* buffer)
{
    unsigned char* path = reinterpret_cast<unsigned char*>(this);
    CombatSharedPathT_CombatPath_SaveGame(this, buffer);
    CombatPathRequestOrbit_SaveGame(reinterpret_cast<CombatPathRequestOrbit*>(path + 0x98), buffer);
    CombatPathDestinationLocation_SaveGame(reinterpret_cast<CombatPathDestinationLocation*>(path + 0xa8), buffer);

    const uint32_t condition = *reinterpret_cast<const uint32_t*>(path + 0x80);
    if (condition == 8) {
        PathingStreamSaveGame stream;
        PathingStreamSaveGame_ctor(&stream, buffer);

        SerializedPath* serialized = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &serialized);
        stream.dispatch[13](&stream, &serialized);

        SerializedPath* retained = serialized;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0) {
            BSPathingSolution_dtor(retained);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, retained, false);
        }

        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_27

// @f4 0x141236140
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_33 {
struct SaveBuffer;
struct PathRegistry;
struct MemoryManager;
struct ActorPath;
struct PathNode;
struct PathEntry;

struct PathGoal {
    PathNode* node;
    unsigned char destinationState[0x18];
};

struct PathSettings {
    PathEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct SavedPath {
    volatile long referenceCount;
};

struct SavedPathPtr {
    SavedPath* path;
};

struct PathSaveStream {
    typedef void (*WritePath)(PathSaveStream*, SavedPathPtr*);
    const WritePath* dispatch;
    SaveBuffer* buffer;

    void Write(SavedPathPtr& path)
    {
        const size_t savedPathSlot = 13;
        dispatch[savedPathSlot](this, &path);
    }
};

struct ActorPath {
    unsigned char basePathState[0x80];
    uint32_t status;
    unsigned char requestState[0x14];
    PathGoal goal;
    PathSettings settings;
};

extern "C" {
    extern PathRegistry* BSTSingletonSDMBase_pinstanceS_112;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    extern int32_t MemoryManager_Instance_uiinitFence;
    void CombatSharedPathT_CombatPath_SaveGame(ActorPath*, SaveBuffer*);
    void CombatPathRequestWeightedMultiGoal_SaveGame(PathGoal*, SaveBuffer*);
    void CombatPathDestinationLocations_SaveGame(PathSettings*, SaveBuffer*);
    void PathingStreamSaveGame_ctor(PathSaveStream*, SaveBuffer*);
    void PathingStreamSaveGame_dtor(PathSaveStream*);
    void CombatPathManager_GetPath_CombatPath(PathRegistry*, ActorPath*, SavedPathPtr*);
    void BSPathingSolution_dtor(SavedPath*);
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

void CombatPathT_SaveGame_CombatPathUtilities_12(ActorPath* path, SaveBuffer* buffer)
{
    CombatSharedPathT_CombatPath_SaveGame(path, buffer);
    CombatPathRequestWeightedMultiGoal_SaveGame(&path->goal, buffer);
    CombatPathDestinationLocations_SaveGame(&path->settings, buffer);
    if (path->status == 8) {
        PathSaveStream stream;
        PathingStreamSaveGame_ctor(&stream, buffer);
        SavedPathPtr saved = { 0 };
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, path, &saved);
        stream.Write(saved);

        SavedPath* retained = saved.path;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0) {
            BSPathingSolution_dtor(retained);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, retained, false);
        }
        PathingStreamSaveGame_dtor(&stream);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_33

// @f4 0x141236220
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_34 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestWeightedMultiGoal_SaveGame(void* p, void* arg);
void CombatPathDestinationRefs_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_13(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestWeightedMultiGoal_SaveGame(self + 232, arg);
    CombatPathDestinationRefs_SaveGame(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_34

// @f4 0x141236300
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_35 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathUtilities(void* p, void* arg);
void CombatPathDestinationFollowActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_14(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathUtilities(self + 192, arg);
    CombatPathDestinationFollowActor_SaveGame(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_35

// @f4 0x141236760
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_39 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestFlyingAttack_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_15(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestFlyingAttack_SaveGame(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_39

// @f4 0x141236830
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_40 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestHover_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_16(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestHover_SaveGame(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_40

// @f4 0x141236900
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_41 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestLanding_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_17(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestLanding_SaveGame(self + 120, arg);
    CombatPathDestinationLocation_SaveGame(self + 144, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_41

// @f4 0x141236c30
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_44 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestOrbit_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_18(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestOrbit_SaveGame(self + 120, arg);
    CombatPathDestinationLocation_SaveGame(self + 136, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_44

// @f4 0x1412372f0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_50 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestWeightedMultiGoal_SaveGame(void* p, void* arg);
void CombatPathDestinationLocations_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_19(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestWeightedMultiGoal_SaveGame(self + 120, arg);
    CombatPathDestinationLocations_SaveGame(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_50

// @f4 0x1412373c0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_51 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestWeightedMultiGoal_SaveGame(void* p, void* arg);
void CombatPathDestinationRefs_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_20(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestWeightedMultiGoal_SaveGame(self + 200, arg);
    CombatPathDestinationRefs_SaveGame(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_51

// @f4 0x141237490
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_52 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathUtilities(void* p, void* arg);
void CombatPathDestinationFollowActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_21(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathUtilities(self + 136, arg);
    CombatPathDestinationFollowActor_SaveGame(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_52

// @f4 0x141237560
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_53 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);

class BSPathingStreamWrite;

class CombatPathRequest {
public:
    virtual ~CombatPathRequest();
    long refCount;
};

struct RequestPointer {
    CombatPathRequest* object;

    void Release()
    {
        CombatPathRequest* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class PathingSolution {
public:
    long refCount;
    void BSPathingSolution_dtor();
};

struct SolutionPointer {
    PathingSolution* object;

    void Release()
    {
        PathingSolution* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->BSPathingSolution_dtor();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(current, false);
        }
    }
};

// Stack image of a PathingStreamSaveGame: built and destroyed by its out-of-line constructor and destructor.
struct PathingStreamSaveGameData {
    const void* const* vtable;
    BSPathingStreamWrite* stream;
};

class PathingStreamSaveGame {
public:
    virtual void Unk00();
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
    virtual void WriteRequest(RequestPointer& request);
    virtual void WriteSolution(SolutionPointer& solution);
};

PathingStreamSaveGame* PathingStreamSaveGame_ctor(PathingStreamSaveGameData* saver, BSPathingStreamWrite* stream);
void PathingStreamSaveGame_dtor(PathingStreamSaveGameData* saver);

class CombatPath;

class PathingManager {
public:
    void CombatPathManager_GetPath_CombatPath(CombatPath* path, SolutionPointer& solution);
};

extern PathingManager* BSTSingletonSDMBase_pinstanceS_112;

struct CombatPathDestination {
    void CombatPathDestinationActor_SaveGame(BSPathingStreamWrite* stream);
};

class CombatPath {
public:
    void CombatPath_SaveGame(BSPathingStreamWrite* stream);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class CombatPathRequestFlight;
class CombatPathDestinationActor;

// src: RTTI (CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor> vtable, slot 3)
template <class PathBase, class Request, class Destination>
class CombatPathT : public PathBase {
public:
    void SaveGame(BSPathingStreamWrite* stream);

    CombatPathDestination destination;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    RequestPointer request;
};

template <>
void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::SaveGame(BSPathingStreamWrite* stream)
{
    CombatPath_SaveGame(stream);
    {
        PathingStreamSaveGameData saverData;
        PathingStreamSaveGame_ctor(&saverData, stream);
        PathingStreamSaveGame* saver = reinterpret_cast<PathingStreamSaveGame*>(&saverData);
        RequestPointer copy;
        copy.object = request.object;
        if (copy.object)
            _InterlockedIncrement(&copy.object->refCount);
        saver->WriteRequest(copy);
        copy.Release();
        PathingStreamSaveGame_dtor(&saverData);
    }
    destination.CombatPathDestinationActor_SaveGame(stream);
    if (state == 8) {
        PathingStreamSaveGameData saverData;
        PathingStreamSaveGame_ctor(&saverData, stream);
        PathingStreamSaveGame* saver = reinterpret_cast<PathingStreamSaveGame*>(&saverData);
        SolutionPointer solution;
        solution.object = 0;
        BSTSingletonSDMBase_pinstanceS_112->CombatPathManager_GetPath_CombatPath(this, solution);
        saver->WriteSolution(solution);
        solution.Release();
        PathingStreamSaveGame_dtor(&saverData);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_53

// @f4 0x1412378d0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_56 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestFlyingAttack_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_23(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestFlyingAttack_SaveGame(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_56

// @f4 0x1412379a0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_57 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestHover_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_24(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestHover_SaveGame(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_57

// @f4 0x141237a70
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_58 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestLanding_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_25(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestLanding_SaveGame(self + 64, arg);
    CombatPathDestinationLocation_SaveGame(self + 88, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_58

// @f4 0x141237d90
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_61 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestOrbit_SaveGame(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_26(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestOrbit_SaveGame(self + 64, arg);
    CombatPathDestinationLocation_SaveGame(self + 80, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_61

// @f4 0x141238410
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_67 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestWeightedMultiGoal_SaveGame(void* p, void* arg);
void CombatPathDestinationLocations_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_27(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestWeightedMultiGoal_SaveGame(self + 64, arg);
    CombatPathDestinationLocations_SaveGame(self + 96, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_67

// @f4 0x1412384e0
namespace ns_CombatPathT_SaveGame_CombatPathUtilities_68 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestWeightedMultiGoal_SaveGame(void* p, void* arg);
void CombatPathDestinationRefs_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathUtilities_28(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestWeightedMultiGoal_SaveGame(self + 144, arg);
    CombatPathDestinationRefs_SaveGame(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatPathUtilities_68

// @f4 0x1412385b0
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathUtilities {
void CombatPathingSearchPolicyStandard_SaveGame(char*, void*);
void CombatPathingRequest_SaveGame(char*);
void CombatPathingGoalPolicyFollow_SaveGame(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CombatPathingRequestGeneric_SaveGame_CombatPathUtilities(char* p0, void* p1)
{
    CombatPathingRequest_SaveGame(p0);
    CombatPathingGoalPolicyFollow_SaveGame((p0 + 0x168), p1);
    CombatPathingSearchPolicyStandard_SaveGame((p0 + 0x1D0), p1);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathUtilities

// @f4 0x1412385f0
namespace ns_CombatNavmeshSearchT_Search_CombatPathUtilities {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct FollowGoalEntry {
    uint32_t unk00;
    uint32_t unk04;
    NiPoint3 Location; // +0x08, sizeof == 20
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_32c8a2a2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_32c8a2a2(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_32c8a2a2(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFollow {
public:
    uint8_t unk00[0x38];
    FollowGoalEntry* pGoals;
    uint8_t unk40[0x14];
    uint32_t uiBestGoal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1412385f0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pGoals[this->uiBestGoal].Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathUtilities

// @f4 0x1412388b0
namespace ns_CombatNavmeshSearchT_Search_CombatPathUtilities_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct FollowGoalEntry {
    uint32_t unk00;
    uint32_t unk04;
    NiPoint3 Location; // +0x08, sizeof == 20
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_32c8a2a2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_32c8a2a2(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_32c8a2a2(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFollow {
public:
    uint8_t unk00[0x38];
    FollowGoalEntry* pGoals;
    uint8_t unk40[0x14];
    uint32_t uiBestGoal;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1412388b0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pGoals[this->uiBestGoal].Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathUtilities_2

// @f4 0x141238ef0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities

// @f4 0x141238f00
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_2 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_2(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_2

// @f4 0x141238f10
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_3 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_3(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_3

// @f4 0x141238f20
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_4 {
// src: reasoned name

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_4(char* rcx)
{
    return CombatPathDestinationRef_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_4

// @f4 0x141238f30
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_5 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_5(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 224, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_5

// @f4 0x141238f40
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_6 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_6(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 240, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_6

// @f4 0x141238f50
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_7 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_7(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_7

// @f4 0x141238f60
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_8 {
// Forwards to the member object at +0xd8, passing the owner along.
// src: reasoned name unknown; kept as the placeholder.

struct Owner;

struct Member {
    void* unk00;
};

void CombatPathDestinationLocations_SetupRequest(Member* member, Owner* owner);

struct Owner {
    uint8_t unk00[0xd8];
    Member memberD8;

    void CombatPathT_SetupDestination_CombatPathUtilities_8();
};

void Owner::CombatPathT_SetupDestination_CombatPathUtilities_8()
{
    CombatPathDestinationLocations_SetupRequest(&memberD8, this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_8

// @f4 0x141238f70
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_9 {
// src: reasoned name

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_9(char* rcx)
{
    return CombatPathDestinationRefs_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_9

// @f4 0x141238f80
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_10 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_10(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 224, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_10

// @f4 0x141238f90
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_11 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_11(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_11

// @f4 0x141238fa0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_12 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_12(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_12

// @f4 0x141238fb0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_13 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_13(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_13

// @f4 0x141238fc0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_14 {
// src: reasoned name

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_14(char* rcx)
{
    return CombatPathDestinationRef_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_14

// @f4 0x141238fd0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_15 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_15(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_15

// @f4 0x141238fe0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_16 {
// src: reasoned name

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_16(char* rcx)
{
    return CombatPathDestinationLocations_SetupRequest(rcx + 240, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_16

// @f4 0x141238ff0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_17 {
// src: reasoned name

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_17(char* rcx)
{
    return CombatPathDestinationRefs_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_17

// @f4 0x141239000
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_18 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_18(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_18

// @f4 0x141239010
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_19 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_19(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_19

// @f4 0x141239020
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_20 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_20(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_20

// @f4 0x141239030
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_21 {
// src: reasoned name

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_21(char* rcx)
{
    return CombatPathDestinationRef_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_21

// @f4 0x141239040
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_22 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_22(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 168, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_22

// @f4 0x141239050
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_23 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_23(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_23

// @f4 0x141239060
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_24 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_24(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_24

// @f4 0x141239070
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_25 {
// src: reasoned name

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_25(char* rcx)
{
    return CombatPathDestinationLocations_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_25

// @f4 0x141239080
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_26 {
// src: reasoned name

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_26(char* rcx)
{
    return CombatPathDestinationRefs_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_26

// @f4 0x141239090
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_27 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_27(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 168, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_27

// @f4 0x1412390a0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_28 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_28(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_28

// @f4 0x1412390b0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_29 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_29(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_29

// @f4 0x1412390c0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_30 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_30(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_30

// @f4 0x1412390d0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_31 {
// src: reasoned name

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_31(char* rcx)
{
    return CombatPathDestinationRef_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_31

// @f4 0x1412390e0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_32 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_32(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 160, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_32

// @f4 0x1412390f0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_33 {
// src: reasoned name

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_33(char* rcx)
{
    return CombatPathDestinationLocations_SetupRequest(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_33

// @f4 0x141239100
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_34 {
// src: reasoned name

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_34(char* rcx)
{
    return CombatPathDestinationRefs_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_34

// @f4 0x141239110
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_35 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_35(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_35

// @f4 0x141239120
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_36 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_36(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_36

// @f4 0x141239130
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_37 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_SetupDestination_CombatPathUtilities_37();
};

void CombatPathDestinationLocation_SetupRequest(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_SetupDestination_CombatPathUtilities_37()
{
    CombatPathDestinationLocation_SetupRequest(&member, this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_37

// @f4 0x141239140
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_38 {
// src: reasoned name

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_38(char* rcx)
{
    return CombatPathDestinationRef_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_38

// @f4 0x141239150
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_39 {
void CombatPathDestinationNone_SetupRequest(void *adjusted, void *original);

void CombatPathT_SetupDestination_CombatPathUtilities_39(void *object) {
  CombatPathDestinationNone_SetupRequest(static_cast<char *>(object) + 0x88, object);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_39

// @f4 0x141239160
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_40 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_40(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_40

// @f4 0x141239170
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_41 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_41(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_41

// @f4 0x141239180
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_42 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_SetupDestination_CombatPathUtilities_42();
};

void CombatPathDestinationLocations_SetupRequest(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_SetupDestination_CombatPathUtilities_42()
{
    CombatPathDestinationLocations_SetupRequest(&member, this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_42

// @f4 0x141239190
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_43 {
// src: reasoned name

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_43(char* rcx)
{
    return CombatPathDestinationRefs_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_43

// @f4 0x1412391a0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_44 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_44(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 136, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_44

// @f4 0x1412391b0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_45 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_SetupDestination_CombatPathUtilities_45();
};

void CombatPathDestinationLocation_SetupRequest(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_SetupDestination_CombatPathUtilities_45()
{
    CombatPathDestinationLocation_SetupRequest(&member, this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_45

// @f4 0x1412391c0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_46 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_46(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_46

// @f4 0x1412391d0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_47 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_SetupDestination_CombatPathUtilities_47();
};

void CombatPathDestinationLocation_SetupRequest(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_SetupDestination_CombatPathUtilities_47()
{
    CombatPathDestinationLocation_SetupRequest(&member, this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_47

// @f4 0x1412391e0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_48 {
// src: reasoned name

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_48(char* rcx)
{
    return CombatPathDestinationRef_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_48

// @f4 0x1412391f0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_49 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_SetupDestination_CombatPathUtilities_49();
};

void CombatPathDestinationLocation_SetupRequest(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_SetupDestination_CombatPathUtilities_49()
{
    CombatPathDestinationLocation_SetupRequest(&member, this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_49

// @f4 0x141239200
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_50 {
// src: reasoned name

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_50(char* rcx)
{
    return CombatPathDestinationLocations_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_50

// @f4 0x141239210
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_51 {
// src: reasoned name

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_51(char* rcx)
{
    return CombatPathDestinationRefs_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_51

// @f4 0x141239220
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_52 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_52(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_52

// @f4 0x141239230
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_53 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_53(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_53

// @f4 0x141239240
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_54 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_54(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 72, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_54

// @f4 0x141239250
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_55 {
// src: reasoned name

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_55(char* rcx)
{
    return CombatPathDestinationRef_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_55

// @f4 0x141239260
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_56 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_56(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 80, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_56

// @f4 0x141239270
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_57 {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_57(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 96, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_57

// @f4 0x141239280
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_58 {
// CombatPathT_SetupDestination_CombatPathUtilities_58: passes itself to CombatPathDestinationLocation_SetupRequest of its part at +0x58.
// src: reasoned (name unknown)
struct Object;

struct Part {
    uint64_t unk00;  // 00

    void CombatPathDestinationLocation_SetupRequest(Object* a_owner);
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Part part;  // 58

    void CombatPathT_SetupDestination_CombatPathUtilities_58();
};

void Object::CombatPathT_SetupDestination_CombatPathUtilities_58()
{
    part.CombatPathDestinationLocation_SetupRequest(this);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_58

// @f4 0x141239290
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_59 {
// src: reasoned name

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_59(char* rcx)
{
    return CombatPathDestinationLocations_SetupRequest(rcx + 72, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_59

// @f4 0x1412392a0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_60 {
// src: reasoned name

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_60(char* rcx)
{
    return CombatPathDestinationRefs_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_60

// @f4 0x1412392b0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_61 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_61(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 80, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_61

// @f4 0x1412392c0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_62 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_62(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 72, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_62

// @f4 0x1412392d0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_63 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_63(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_63

// @f4 0x1412392e0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_64 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_64(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 72, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_64

// @f4 0x1412392f0
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_65 {
// src: reasoned name

void* CombatPathDestinationRef_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_65(char* rcx)
{
    return CombatPathDestinationRef_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_65

// @f4 0x141239300
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_66 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_66(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 72, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_66

// @f4 0x141239310
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_67 {
// src: reasoned name

void* CombatPathDestinationLocations_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_67(char* rcx)
{
    return CombatPathDestinationLocations_SetupRequest(rcx + 96, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_67

// @f4 0x141239320
namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_68 {
// src: reasoned name

void* CombatPathDestinationRefs_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPathUtilities_68(char* rcx)
{
    return CombatPathDestinationRefs_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPathUtilities_68

// @f4 0x141239330
namespace ns_CombatPathRequest_SetupRequest_CombatPathUtilities {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathUtilities()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatPathUtilities

// @f4 0x141239340
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_SetupRequest {
// Does nothing (an empty override or callback).
void CombatPathRequest_CombatPathingRequestMultiGoal_SetupRequest()
{
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_SetupRequest

// @f4 0x141239350
namespace ns_CombatPathRequest_CombatPathingRequestStandard_SetupRequest {
// Does nothing (an empty override or callback).
void CombatPathRequest_CombatPathingRequestStandard_SetupRequest()
{
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_SetupRequest

// @f4 0x141239360
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities {
class CombatCoveredPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities

// @f4 0x141239370
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_2 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_2(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_2

// @f4 0x141239380
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_3 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_3(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_3

// @f4 0x141239390
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_4 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_4(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_4

// @f4 0x1412393a0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_5 {
// src: reasoned name

void* CombatPathRequestFlyingAttack_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_5(char* rcx)
{
    return CombatPathRequestFlyingAttack_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_5

// @f4 0x1412393b0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_6 {
// src: reasoned name

void* CombatPathRequestHover_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_6(char* rcx)
{
    return CombatPathRequestHover_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_6

// @f4 0x1412393c0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_7 {
// src: reasoned name

void* CombatPathRequestLanding_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_7(char* rcx)
{
    return CombatPathRequestLanding_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_7

// @f4 0x1412393d0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_8 {
class CombatCoveredPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_8(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_8

// @f4 0x1412393e0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_9 {
class CombatCoveredPath;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_9(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_9

// @f4 0x1412393f0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_10 {
// src: reasoned name

void* CombatPathRequestOrbit_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_10(char* rcx)
{
    return CombatPathRequestOrbit_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_10

// @f4 0x141239400
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_11 {
class CombatCoveredPath;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_11(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_11

// @f4 0x141239410
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_12 {
class CombatCoveredPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_12(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_12

// @f4 0x141239420
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_13 {
class CombatCoveredPath;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_13(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_13

// @f4 0x141239430
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_14 {
class CombatCoveredPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_14(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_14

// @f4 0x141239440
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_15 {
class CombatCoveredPath;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_15(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_15

// @f4 0x141239450
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_16 {
// src: reasoned name

void* CombatPathRequestWeightedMultiGoal_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_16(char* rcx)
{
    return CombatPathRequestWeightedMultiGoal_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_16

// @f4 0x141239460
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_17 {
// src: reasoned name

void* CombatPathRequestWeightedMultiGoal_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_17(char* rcx)
{
    return CombatPathRequestWeightedMultiGoal_SetupRequest(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_17

// @f4 0x141239470
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_18 {
class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_18(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_18

// @f4 0x141239480
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_19 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_19(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_19

// @f4 0x141239490
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_20 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_20(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_20

// @f4 0x1412394a0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_21 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_21(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_21

// @f4 0x1412394b0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_22 {
// src: reasoned name

void* CombatPathRequestFlyingAttack_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_22(char* rcx)
{
    return CombatPathRequestFlyingAttack_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_22

// @f4 0x1412394c0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_23 {
// src: reasoned name

void* CombatPathRequestHover_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_23(char* rcx)
{
    return CombatPathRequestHover_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_23

// @f4 0x1412394d0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_24 {
// src: reasoned name

void* CombatPathRequestLanding_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_24(char* rcx)
{
    return CombatPathRequestLanding_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_24

// @f4 0x1412394e0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_25 {
class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_25(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_25

// @f4 0x1412394f0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_26 {
class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_26(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_26

// @f4 0x141239500
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_27 {
// src: reasoned name

void* CombatPathRequestOrbit_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_27(char* rcx)
{
    return CombatPathRequestOrbit_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_27

// @f4 0x141239510
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_28 {
class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_28(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_28

// @f4 0x141239520
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_29 {
class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_29(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_29

// @f4 0x141239530
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_30 {
class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_30(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_30

// @f4 0x141239540
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_31 {
class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_31(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_31

// @f4 0x141239550
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_32 {
class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

// src: RTTI (slot 24 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_32(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_32

// @f4 0x141239560
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_33 {
// src: reasoned name

void* CombatPathRequestWeightedMultiGoal_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_33(char* rcx)
{
    return CombatPathRequestWeightedMultiGoal_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_33

// @f4 0x141239570
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_34 {
// src: reasoned name

void* CombatPathRequestWeightedMultiGoal_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_34(char* rcx)
{
    return CombatPathRequestWeightedMultiGoal_SetupRequest(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_34

// @f4 0x141239580
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_35 {
class CombatCoveredPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

// src: RTTI (slot 24 of CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_35(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_35

// @f4 0x141239590
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_36 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_36(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_36

// @f4 0x1412395a0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_37 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_37(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_37

// @f4 0x1412395b0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_38 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_38(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_38

// @f4 0x1412395c0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_39 {
// src: reasoned name

void* CombatPathRequestFlyingAttack_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_39(char* rcx)
{
    return CombatPathRequestFlyingAttack_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_39

// @f4 0x1412395d0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_40 {
// src: reasoned name

void* CombatPathRequestHover_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_40(char* rcx)
{
    return CombatPathRequestHover_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_40

// @f4 0x1412395e0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_41 {
// src: reasoned name

void* CombatPathRequestLanding_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_41(char* rcx)
{
    return CombatPathRequestLanding_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_41

// @f4 0x1412395f0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_42 {
class CombatCoveredPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class T0, class T1, class T2> class CombatPathT;

// src: RTTI (slot 24 of CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_42(CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_42

// @f4 0x141239600
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_43 {
class CombatCoveredPath;

class CombatPathDestinationRefs;

class CombatPathRequestMultiGoal;

template <class T0, class T1, class T2> class CombatPathT;

// src: RTTI (slot 24 of CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_43(CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_43

// @f4 0x141239610
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_44 {
// src: reasoned name

void* CombatPathRequestOrbit_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_44(char* rcx)
{
    return CombatPathRequestOrbit_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_44

// @f4 0x141239620
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_45 {
class CombatCoveredPath;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class T0, class T1, class T2> class CombatPathT;

// src: RTTI (slot 24 of CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatPathT_SetupRequest_CombatPathUtilities_45(CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>* object)
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_45

// @f4 0x141239630
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_46 {
// CombatPathT_SetupRequest_CombatPathUtilities_46: empty virtual function, slot 24 of
// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>.
void CombatPathT_SetupRequest_CombatPathUtilities_46()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_46

// @f4 0x141239640
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_47 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_47()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_47

// @f4 0x141239650
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_48 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_48()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_48

// @f4 0x141239660
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_49 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_49()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_49

// @f4 0x141239670
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_50 {
// src: reasoned name

void* CombatPathRequestWeightedMultiGoal_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_50(char* rcx)
{
    return CombatPathRequestWeightedMultiGoal_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_50

// @f4 0x141239680
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_51 {
// src: reasoned name

void* CombatPathRequestWeightedMultiGoal_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_51(char* rcx)
{
    return CombatPathRequestWeightedMultiGoal_SetupRequest(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_51

// @f4 0x141239690
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_52 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_52()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_52

// @f4 0x1412396a0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_53 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_SetupRequest_CombatPathUtilities_53();
};

void CombatPathRequestFlight_SetupRequest(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_SetupRequest_CombatPathUtilities_53()
{
    CombatPathRequestFlight_SetupRequest(&member, this);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_53

// @f4 0x1412396b0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_54 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_54(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_54

// @f4 0x1412396c0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_55 {
// src: reasoned name

void* CombatPathRequestFlight_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_55(char* rcx)
{
    return CombatPathRequestFlight_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_55

// @f4 0x1412396d0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_56 {
// src: reasoned name

void* CombatPathRequestFlyingAttack_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_56(char* rcx)
{
    return CombatPathRequestFlyingAttack_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_56

// @f4 0x1412396e0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_57 {
// src: reasoned name

void* CombatPathRequestHover_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_57(char* rcx)
{
    return CombatPathRequestHover_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_57

// @f4 0x1412396f0
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_58 {
// src: reasoned name

void* CombatPathRequestLanding_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_58(char* rcx)
{
    return CombatPathRequestLanding_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_58

// @f4 0x141239700
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_59 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_59()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_59

// @f4 0x141239710
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_60 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_60()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_60

// @f4 0x141239720
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_61 {
// src: reasoned name

void* CombatPathRequestOrbit_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_61(char* rcx)
{
    return CombatPathRequestOrbit_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_61

// @f4 0x141239730
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_62 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_62()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_62

// @f4 0x141239740
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_63 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_63()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_63

// @f4 0x141239750
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_64 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_64()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_64

// @f4 0x141239760
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_65 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_65()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_65

// @f4 0x141239770
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_66 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPathUtilities_66()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_66

// @f4 0x141239780
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_67 {
void CombatPathRequestWeightedMultiGoal_SetupRequest(void *adjusted, void *original);

void CombatPathT_SetupRequest_CombatPathUtilities_67(void *object) {
  CombatPathRequestWeightedMultiGoal_SetupRequest(static_cast<char *>(object) + 0x40, object);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_67

// @f4 0x141239790
namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_68 {
// src: reasoned name

void* CombatPathRequestWeightedMultiGoal_SetupRequest(void*, void*);

void* CombatPathT_SetupRequest_CombatPathUtilities_68(char* rcx)
{
    return CombatPathRequestWeightedMultiGoal_SetupRequest(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_SetupRequest_CombatPathUtilities_68

// @f4 0x1412397a0
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathUtilities {
bool CombatPathingRequest_SetupSearch();
char* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFollow(char*);
void CombatPathingGoalPolicyFollow_operator_assign(char*, char*);
char* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool CombatPathingRequestGeneric_SetupSearch_CombatPathUtilities(char* arg0, char* arg1)
{
    bool result1 = CombatPathingRequest_SetupSearch();
    if (result1 != 0) {
        char* result2 = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFollow(arg1);
        if (result2 != 0) {
            CombatPathingGoalPolicyFollow_operator_assign(result2, (arg0 + 0x168));
        }
        char* result5 = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(arg1);
        if (result5 != 0) {
            char* value6 = *reinterpret_cast<char**>((arg0 + 0x1D0));
            *reinterpret_cast<char**>(result5) = value6;
            char* value7 = *reinterpret_cast<char**>((arg0 + 0x1D8));
            *reinterpret_cast<char**>((result5 + 0x8)) = value7;
            char* value8 = *reinterpret_cast<char**>((arg0 + 0x1E0));
            *reinterpret_cast<char**>((result5 + 0x10)) = value8;
        }
    }
    return result1;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathUtilities

// @f4 0x141239f80
namespace ns_CombatPathT_StartRequest_CombatPathUtilities {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathUtilities(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities(char* rcx)
{
    return CombatPathRequest_Start_CombatPathUtilities(rcx + 280, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities

// @f4 0x141239f90
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_2 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_2(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_2

// @f4 0x141239fa0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_3 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_3(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_3

// @f4 0x141239fb0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_4 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_4(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_4

// @f4 0x141239fc0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_5 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_5(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_5

// @f4 0x141239fd0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_6 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_6(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_6

// @f4 0x141239fe0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_7 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_7(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_7

// @f4 0x141239ff0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_8 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_8(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_8

// @f4 0x14123a000
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_9 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_9(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_9

// @f4 0x14123a010
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_10 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_10(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_10

// @f4 0x14123a020
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_11 {
// src: reasoned name

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_11(char* rcx)
{
    return CombatPathRequestStraightPath_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_11

// @f4 0x14123a030
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_12 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_12(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_12

// @f4 0x14123a040
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_13 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_13(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_13

// @f4 0x14123a050
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_14 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_14(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_14

// @f4 0x14123a060
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_15 {
// src: reasoned name

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_15(char* rcx)
{
    return CombatPathRequestStraightPath_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_15

// @f4 0x14123a070
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_16 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_16(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_16

// @f4 0x14123a080
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_17 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_17(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_17

// @f4 0x14123a090
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_18 {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathUtilities(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_18(char* rcx)
{
    return CombatPathRequest_Start_CombatPathUtilities(rcx + 224, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_18

// @f4 0x14123a0a0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_19 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_19(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_19

// @f4 0x14123a0b0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_20 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_20(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_20

// @f4 0x14123a0c0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_21 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_21(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_21

// @f4 0x14123a0d0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_22 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_22(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_22

// @f4 0x14123a0e0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_23 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_23(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_23

// @f4 0x14123a0f0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_24 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_24(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_24

// @f4 0x14123a100
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_25 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_25(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_25

// @f4 0x14123a110
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_26 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_26(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_26

// @f4 0x14123a120
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_27 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_27(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_27

// @f4 0x14123a130
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_28 {
// src: reasoned name

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_28(char* rcx)
{
    return CombatPathRequestStraightPath_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_28

// @f4 0x14123a140
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_29 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_29(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_29

// @f4 0x14123a150
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_30 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_30(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_30

// @f4 0x14123a160
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_31 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_31(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_31

// @f4 0x14123a170
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_32 {
// src: reasoned name

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_32(char* rcx)
{
    return CombatPathRequestStraightPath_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_32

// @f4 0x14123a180
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_33 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_33(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_33

// @f4 0x14123a190
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_34 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_34(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_34

// @f4 0x14123a1a0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_35 {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathUtilities(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_35(char* rcx)
{
    return CombatPathRequest_Start_CombatPathUtilities(rcx + 192, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_35

// @f4 0x14123a1b0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_36 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_36(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_36

// @f4 0x14123a1c0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_37 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_37(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_37

// @f4 0x14123a1d0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_38 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_38(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_38

// @f4 0x14123a1e0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_39 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_39(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_39

// @f4 0x14123a1f0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_40 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_40(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_40

// @f4 0x14123a200
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_41 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_41(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_41

// @f4 0x14123a210
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_42 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_42(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_42

// @f4 0x14123a220
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_43 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_43(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_43

// @f4 0x14123a230
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_44 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_44(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_44

// @f4 0x14123a240
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_45 {
// src: reasoned name

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_45(char* rcx)
{
    return CombatPathRequestStraightPath_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_45

// @f4 0x14123a250
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_46 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_46(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_46

// @f4 0x14123a260
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_47 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_47(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_47

// @f4 0x14123a270
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_48 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_48(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_48

// @f4 0x14123a280
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_49 {
// src: reasoned name

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_49(char* rcx)
{
    return CombatPathRequestStraightPath_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_49

// @f4 0x14123a290
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_50 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_50(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_50

// @f4 0x14123a2a0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_51 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_51(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_51

// @f4 0x14123a2b0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_52 {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathUtilities(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_52(char* rcx)
{
    return CombatPathRequest_Start_CombatPathUtilities(rcx + 136, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_52

// @f4 0x14123a2c0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_53 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_StartRequest_CombatPathUtilities_53();
};

void CombatPathRequestAdapter_PathingRequestFly_Start(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_StartRequest_CombatPathUtilities_53()
{
    CombatPathRequestAdapter_PathingRequestFly_Start(&member, this);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_53

// @f4 0x14123a2d0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_54 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_54(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_54

// @f4 0x14123a2e0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_55 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_55(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_55

// @f4 0x14123a2f0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_56 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_56(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_56

// @f4 0x14123a300
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_57 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_57(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_57

// @f4 0x14123a310
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_58 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_58(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_58

// @f4 0x14123a320
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_59 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_59(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_59

// @f4 0x14123a330
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_60 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_60(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_60

// @f4 0x14123a340
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_61 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_61(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_61

// @f4 0x14123a350
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_62 {
// src: reasoned name

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_62(char* rcx)
{
    return CombatPathRequestStraightPath_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_62

// @f4 0x14123a360
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_63 {
void CombatPathRequest_CombatPathingRequestStandard_Start(void* apA, void* apB);

void CombatPathT_StartRequest_CombatPathUtilities_63(char* apThis)
{
	CombatPathRequest_CombatPathingRequestStandard_Start(apThis + 0x80, apThis);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_63

// @f4 0x14123a370
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_64 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_64(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_64

// @f4 0x14123a380
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_65 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_65(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Start(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_65

// @f4 0x14123a390
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_66 {
// src: reasoned name

void* CombatPathRequestStraightPath_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_66(char* rcx)
{
    return CombatPathRequestStraightPath_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_66

// @f4 0x14123a3a0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_67 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_67(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_67

// @f4 0x14123a3b0
namespace ns_CombatPathT_StartRequest_CombatPathUtilities_68 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Start(void*, void*);

void* CombatPathT_StartRequest_CombatPathUtilities_68(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Start(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPathUtilities_68

// @f4 0x14123a3c0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathUtilities {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathUtilities(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathUtilities

// @f4 0x14123a410
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathUtilities_2 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathUtilities_2(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathUtilities_2

// @f4 0x14123a460
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatPathUtilities(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities

// @f4 0x14123a4b0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_2 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_2(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_2

// @f4 0x14123a500
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_3 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_3(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_3

// @f4 0x14123a530
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_4 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_4(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_4

// @f4 0x14123a580
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_5 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_5(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_5

// @f4 0x14123a5b0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_6 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_6(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_6

// @f4 0x14123a5e0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_7 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_7(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_7

// @f4 0x14123a610
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_8 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_8(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_8

// @f4 0x14123a640
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_9 {
int CombatPathDestinationRefs_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_9(Object* object)
{
    int status = CombatPathDestinationRefs_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_9

// @f4 0x14123a690
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_10 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_10(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_10

// @f4 0x14123a6c0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_11 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_11(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_11

// @f4 0x14123a6f0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_12 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_12(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_12

// @f4 0x14123a740
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_13 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_13(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_13

// @f4 0x14123a770
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_14 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_14(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_14

// @f4 0x14123a7c0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_15 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_15(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_15

// @f4 0x14123a7f0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_16 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_16(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_16

// @f4 0x14123a820
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_17 {
int CombatPathDestinationRefs_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_17(Object* object)
{
    int status = CombatPathDestinationRefs_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_17

// @f4 0x14123a870
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_18 {
// CombatPathT_UpdateDestination_CombatPathUtilities_18: asks the part at +0x98 about the object (CombatPathDestinationRef_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRef_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatPathUtilities_18();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatPathUtilities_18()
{
    switch (part.CombatPathDestinationRef_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_18

// @f4 0x14123a8c0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_19 {
// CombatPathT_UpdateDestination_CombatPathUtilities_19: asks the part at +0x98 about the object (CombatPathDestinationRef_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRef_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatPathUtilities_19();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatPathUtilities_19()
{
    switch (part.CombatPathDestinationRef_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_19

// @f4 0x14123a910
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_20 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_20(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_20

// @f4 0x14123a940
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_21 {
// CombatPathT_UpdateDestination_CombatPathUtilities_21: asks the part at +0x98 about the object (CombatPathDestinationRef_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRef_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatPathUtilities_21();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatPathUtilities_21()
{
    switch (part.CombatPathDestinationRef_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_21

// @f4 0x14123a990
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_22 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_22(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_22

// @f4 0x14123a9c0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_23 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_23(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_23

// @f4 0x14123a9f0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_24 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_24(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_24

// @f4 0x14123aa20
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_25 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_25(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_25

// @f4 0x14123aa50
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_26 {
// CombatPathT_UpdateDestination_CombatPathUtilities_26: asks the part at +0x98 about the object (CombatPathDestinationRefs_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRefs_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatPathUtilities_26();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatPathUtilities_26()
{
    switch (part.CombatPathDestinationRefs_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_26

// @f4 0x14123aaa0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_27 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_27(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_27

// @f4 0x14123aad0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_28 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_28(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_28

// @f4 0x14123ab00
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_29 {
class StateMachineOwner;

int CombatPathDestinationRef_Update(void* stateMachine, StateMachineOwner* owner);
void CombatPath_Restart(StateMachineOwner* owner);
void CombatPath_SetState(StateMachineOwner* owner, int state);

// src: reasoned name; advances the owner's state machine and acts on the result.
void StateMachineOwner_UpdateState(StateMachineOwner* owner)
{
    switch (CombatPathDestinationRef_Update(reinterpret_cast<char*>(owner) + 0x98, owner)) {
    case 1:
        CombatPath_SetState(owner, 6);
        break;
    case 2:
        CombatPath_Restart(owner);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_29

// @f4 0x14123ab50
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_30 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_29(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_30

// @f4 0x14123ab80
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_31 {
// reasoned name: virtual slot 22 of a CombatPathT instantiation (RTTI)
int CombatPathDestinationRef_Update(void* sub, void* self);
void CombatPath_Restart(void* self);
void CombatPath_SetState(void* self, int state);

void CombatPathT_UpdateDestination_CombatPathUtilities_30(char* self)
{
    switch (CombatPathDestinationRef_Update(self + 0x98, self)) {
    case 1:
        CombatPath_SetState(self, 6);
        break;
    case 2:
        CombatPath_Restart(self);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_31

// @f4 0x14123abd0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_32 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_31(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_32

// @f4 0x14123ac00
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_33 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_32(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_33

// @f4 0x14123ac30
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_34 {
// CombatPathT_UpdateDestination_CombatPathUtilities_33: asks the part at +0x98 about the object (CombatPathDestinationRefs_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRefs_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatPathUtilities_33();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatPathUtilities_33()
{
    switch (part.CombatPathDestinationRefs_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_34

// @f4 0x14123ac80
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_35 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_34(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_35

// @f4 0x14123acd0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_36 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_35(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_36

// @f4 0x14123ad20
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_37 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_36(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_37

// @f4 0x14123ad50
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_38 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_37(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_38

// @f4 0x14123ada0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_39 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_38(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_39

// @f4 0x14123add0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_40 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_39(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_40

// @f4 0x14123ae00
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_41 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_40(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_41

// @f4 0x14123ae30
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_42 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_41(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_42

// @f4 0x14123ae60
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_43 {
int CombatPathDestinationRefs_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_42(Object* object)
{
    int status = CombatPathDestinationRefs_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_43

// @f4 0x14123aeb0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_44 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_43(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_44

// @f4 0x14123aee0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_45 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_44(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_45

// @f4 0x14123af10
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_46 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_45(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_46

// @f4 0x14123af60
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_47 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_46(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_47

// @f4 0x14123af90
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_48 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_47(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_48

// @f4 0x14123afe0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_49 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_48(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_49

// @f4 0x14123b010
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_50 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_49(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_50

// @f4 0x14123b040
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_51 {
struct CombatPath;

struct PathRequest
{
    int state;
};

struct CombatPath
{
    uint8_t pathState[0x78];
    PathRequest request;
};

int CombatPathDestinationRefs_Update(PathRequest* request, CombatPath* path);
void CombatPath_Restart(CombatPath* path);
void CombatPath_SetState(CombatPath* path, uint32_t state);

void CombatPathT_UpdateDestination_CombatPathUtilities_50(CombatPath* path)
{
    switch (CombatPathDestinationRefs_Update(&path->request, path))
    {
    case 1:
        return CombatPath_SetState(path, 6);
    case 2:
        return CombatPath_Restart(path);
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_51

// @f4 0x14123b090
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_52 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_51(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_52

// @f4 0x14123b0e0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_53 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_52(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_53

// @f4 0x14123b130
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_54 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_53(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_54

// @f4 0x14123b160
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_55 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatPathUtilities_54(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_55

// @f4 0x14123b1b0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_56 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_55(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_56

// @f4 0x14123b1e0
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_57 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_56(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_57

// @f4 0x14123b210
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_58 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_57(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_58

// @f4 0x14123b240
namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_59 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPathUtilities_58(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPathUtilities_59
