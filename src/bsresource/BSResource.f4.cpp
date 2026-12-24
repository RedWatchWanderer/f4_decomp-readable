// Functions of bsresource/BSResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x141b7ee80
namespace ns_BSResource_GlobalLocations_Traverse_BSResource {
// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Location
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int DoCreateStream(const char* path, void* a, void* b, bool flag, uint64_t c);

    int CreateStream(const char* path, void* a, void* b, bool flag, uint64_t c)
    {
        if (path)
            return DoCreateStream(path, a, b, flag, c);
        return 2;
    }
};

// TCreateStreamFunctor<...>
struct Functor
{
    int operator()(Location* location, const char* path)
    {
        return location->CreateStream(path, a, b, flag, c);
    }

    void* a;            // 0x00
    void* b;            // 0x08
    uint64_t c;         // 0x10
    bool flag;          // 0x18
};

struct Node
{
    Node* next;           // 0x00
    Location* location;   // 0x08
};

struct GlobalLocations_141b7ee80
{
    uint8_t pad00[0x14];
    BSSpinLock lock;            // 0x14
    Node* head;       // 0x20

    int BSResource_GlobalLocations_Traverse_BSResource(const char* apPath, Functor& arFunctor);
};

// src: PC_PDB_2019 0x141b7ee80 (GlobalLocations::Traverse<TCreateStreamFunctor<...>>)
int GlobalLocations_141b7ee80::BSResource_GlobalLocations_Traverse_BSResource(const char* apPath, Functor& arFunctor)
{
    BSAutoLock guard(&lock);
    int result = 1;
    for (Node* node = head; node && result; node = node->next)
        result = arFunctor(node->location, apPath);
    return result;
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_BSResource

// @f4 0x141b7f0f0
namespace ns_BSResource_GlobalLocations_Traverse_BSResource_2 {
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
enum ErrorCode {
    kErrorNone = 0,
    kErrorNotExist = 1,
    kErrorInvalidPath = 2
};

class Stream;
class LocationTraverser;

class Location {
public:
    virtual ~Location();
    virtual void Unknown08();  // slots +0x08 and +0x10 are not used here
    virtual void Unknown10();
    // Rejects a null path before asking the location.
    ErrorCode CreateStream(const char* apPath, BSTSmartPointer<Stream>& aspStream, Location*& aprLocation, bool abWritable, LocationTraverser* apTraverser)
    {
        return apPath ? DoCreateStream(apPath, aspStream, aprLocation, abWritable, apTraverser) : kErrorInvalidPath;
    }

    virtual ErrorCode DoCreateStream(const char* apPath, BSTSmartPointer<Stream>& aspStream, Location*& aprLocation, bool abWritable, LocationTraverser* apTraverser);  // +0x18
};

namespace {
// Opens a stream from the first location that has the path.
template <class T>
class TCreateStreamFunctor {
public:
    ErrorCode operator()(Location* apLocation, const char* apPath)
    {
        return apLocation->CreateStream(apPath, rspStream, rpLocation, bWritable, pTraverser);
    }

    T& rspStream;              // +0x00
    Location*& rpLocation;     // +0x08
    LocationTraverser* pTraverser;  // +0x10
    bool bWritable;            // +0x18
};

class GlobalLocations {
public:
    struct Node {
        Node* pNext;
        Location* pLocation;
    };

    template <class F>
    ErrorCode Traverse(const char* apPath, F& arFunctor);

    uint8_t auiData00[0x14];
    BSSpinLock kLock;  // +0x14
    uint32_t uiData1C;
    Node* pHead;       // +0x20
};
}

// src: PC_PDB_2019 0x141b7f0f0
template <>
ErrorCode GlobalLocations::Traverse<TCreateStreamFunctor<BSTSmartPointer<Stream> > >(const char* apPath, TCreateStreamFunctor<BSTSmartPointer<Stream> >& arFunctor)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    ErrorCode eResult = kErrorNotExist;
    for (Node* pNode = pHead; pNode && eResult != kErrorNone; pNode = pNode->pNext)
        eResult = arFunctor(pNode->pLocation, apPath);
    return eResult;
}
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_BSResource_2

// @f4 0x141b7f4f0
namespace ns_BSResource_GlobalLocations_Traverse_BSResource_GetInfoFunctor {
struct S_Arg3
{
    uint64_t m_o0;
    uint64_t m_o8;
};

struct S_Item
{
    virtual ~S_Item() {}
    virtual void VFunc1() {}
    virtual void VFunc2() {}
    virtual void VFunc3() {}
    virtual void VFunc4() {}
    virtual void VFunc5() {}
    virtual void VFunc6() {}
    virtual uint32_t VFunc7(void*, uint64_t, uint64_t) { return 0; }
};

struct S_Node
{
    S_Node* m_o0;
    S_Item* m_o8;
};

struct S_LockGuard
{
    BSSpinLock* target;

    S_LockGuard(BSSpinLock* lock) : target(lock)
    {
        target->Lock(nullptr);
    }

    ~S_LockGuard()
    {
        if (target)
            target->Unlock();
    }
};

struct S_141b7f4f0
{
    uint64_t m_o0;
    uint64_t m_o8;
    uint32_t m_o10;
    BSSpinLock m_o14;
    uint32_t m_o1c;
    S_Node* m_o20;
};

uint32_t BSResource_GlobalLocations_Traverse_BSResource_GetInfoFunctor(S_141b7f4f0* self, void* arg2, S_Arg3* arg3)
{
    S_LockGuard guard(&self->m_o14);
    uint32_t result = 1;
    for (S_Node* node = self->m_o20; node && result; node = node->m_o0)
    {
        result = node->m_o8->VFunc7(arg2, arg3->m_o0, arg3->m_o8);
    }
    return result;
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_BSResource_GetInfoFunctor

// @f4 0x141b7f870
namespace ns_BSResource_GlobalLocations_Traverse_BSResource_TraversePrefixFunctor {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual uint32_t vf28(void* a, void* b);
};

struct Node {
    Node* next;
    Elem* elem;
};

struct Obj {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node* head;
};

uint32_t BSResource_GlobalLocations_Traverse_BSResource_TraversePrefixFunctor(Obj* self, void* arg1, void** arg2) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf28(arg1, *arg2);
    }
    return ok;
}
}   // namespace ns_BSResource_GlobalLocations_Traverse_BSResource_TraversePrefixFunctor

// @f4 0x141b7fa20
namespace ns_BSResource_TraverseNameTextList_lambda_6be0af57 {
extern "C" {
extern uint8_t BSResource_LocationTree_vftable[];
extern uint8_t BSResource_RegisterPrefix_Traverser_vftable[];
extern uint8_t BSResource_LocationTraverser_vftable[];
extern uint8_t BSResource_Location_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_338;
extern void (__cdecl *lambda_b53adc36_operator_call_data)(void*);
void BSResource_RegisterPrefix(const char* prefix, void* a, void* b);
void BSResource_SDirectory2_GetWriter(void* outWriter);
void* BSTSingletonImplicit_BSResource_RemapTable_QInstance();
void BSResource_SDirectory2_HandlePolicy_ReleaseWriter(void* writer);
}

struct PrefixStream {
    void* vftable;
    uint8_t opened;
    uint8_t pad[7];
    void* context;
    void* allocator;

    PrefixStream(void* ctx)
        : vftable(BSResource_LocationTree_vftable), opened(0), context(ctx), allocator(BSTSingletonSDMBase_pinstanceS_338) {}

    ~PrefixStream() {
        vftable = BSResource_Location_vftable;
        if (opened) {
            lambda_b53adc36_operator_call_data(this);
        }
    }

    void Process(const char* prefix, void* visitor) {
        typedef void (*ProcessFn)(PrefixStream*, const char*, void*);
        ProcessFn* vt = reinterpret_cast<ProcessFn*>(vftable);
        vt[5](this, prefix, visitor);
    }
};

struct DirectoryVisitor {
    void* vftable;
    void* writer;
    void* target;
    void* remapTable;

    DirectoryVisitor(void* targetPtr) : vftable(BSResource_RegisterPrefix_Traverser_vftable) {
        BSResource_SDirectory2_GetWriter(&writer);
        target = targetPtr;
        remapTable = BSTSingletonImplicit_BSResource_RemapTable_QInstance();
    }

    ~DirectoryVisitor() {
        vftable = BSResource_RegisterPrefix_Traverser_vftable;
        BSResource_SDirectory2_HandlePolicy_ReleaseWriter(writer);
        vftable = BSResource_LocationTraverser_vftable;
    }
};

struct RegisterPrefixCtx {
    void* target;
    void* streamArg;
};

static __forceinline void ProcessFinalPrefix(const char* prefix, RegisterPrefixCtx* ctx) {
    void* target = ctx->target;
    PrefixStream stream(ctx->streamArg);
    DirectoryVisitor visitor(target);
    stream.Process(prefix, &visitor);
}

// Parses a comma-separated resource prefix list, registering intermediate prefixes and processing the final prefix.
// src: PC_PDB_2019 0x141b7fa20
void RegisterResourcePrefixes(const char* str, RegisterPrefixCtx* ctx) {
    char buf[260];
    char* out = nullptr;
    int ch = 0;
    int state = 0;
    while (state != 2) {
        switch (state) {
        case 0:
            ch = *str++;
            if (ch == 0) {
                state = 2;
            } else if (ch != '\t' && ch != ' ') {
                state = 1;
                out = buf;
            }
            break;
        case 1:
            switch (ch) {
            case 0:
                *out = 0;
                ProcessFinalPrefix(buf, ctx);
                state = 2;
                break;
            case ',':
                *out = 0;
                BSResource_RegisterPrefix(buf, ctx->target, ctx->streamArg);
                state = 0;
                break;
            default:
                *out++ = static_cast<char>(ch);
                ch = *str++;
                break;
            }
            break;
        }
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_6be0af57

// @f4 0x141b7fb70
namespace ns_BSResource_TraverseNameTextList_lambda_b53adc36 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    enum ErrorCode;
    class Location;
    class LocationTraverser;
    struct Info;
    class Stream;
    class AsyncStream;
    class ArchiveFoundStreamCB;

    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b6f6c0
        void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB);
    }
}

// a .data pointer with no name in the shared map: a Location* the game's LocationTree construction reads (src: PDB 1.10.155)
extern BSResource::Location* BSTSingletonSDMBase_pinstanceS_338;

namespace BSResource
{
    // src: PDB 1.10.155 (the destructor, the constructors, virtual slots 1 to 11 (overload groups in descending slot order), methods operator= and Unmount, static members, the size, 0x10, the member bMounted at its offset)
    class Location
    {
    public:
        Location(const BSResource::Location&);
        Location() : bMounted(false) {}
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }
        BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
        virtual BSResource::ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
        uint8_t unknown009[0x7];
    };

    namespace
    {
        // src: PDB 1.10.155 (base, the constructor with its parameters apLhs and apRhs, the destructor, members at their offsets, the size, 0x20; virtual slots 0 to 11)
        struct LocationTree : public BSResource::Location
        {
            LocationTree(BSResource::Location* apLhs, BSResource::Location* apRhs) : pLhs(apLhs), pRhs(apRhs) {}
            virtual ~LocationTree() {}

            virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
            virtual BSResource::ErrorCode DoDelete(const char*);

            BSResource::Location* pLhs;
            BSResource::Location* pRhs;
        };
    }

    // src: PDB 1.10.155
    // @f4-second-body 0x140195650
    Location::~Location()
    {
        Unmount();
    }

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    // The function is BSResource::RegisterArchive2List.
    // src: PDB 1.10.155 (the lambda type and its captures)
    class lambda_b53adc3627b1b03517965ef1a2189f62
    {
    public:
        void operator()(const char* apPath) const
        {
            LocationTree locs(apOptionalStart, BSTSingletonSDMBase_pinstanceS_338);
            Archive2::Register(apPath, &locs, apCB);
        }

        BSResource::Location* apOptionalStart;
        BSResource::ArchiveFoundStreamCB* apCB;
    };
}

// BSResource::TraverseNameTextList<lambda_b53adc3627b1b03517965ef1a2189f62> (src: PDB 1.10.155): a function-template instance over a lambda type, written under its address placeholder.
void BSResource_TraverseNameTextList_lambda_b53adc36(const char* apNameTextList, const BSResource::lambda_b53adc3627b1b03517965ef1a2189f62& arFunctor)
{
    char name[260];
    char* pNamePtr = 0;
    int cCurrent = 0;
    const char* pPtr = apNameTextList;
    enum
    {
        EATWHITE = 0,
        PARSENAME = 1,
        DONE = 2
    } eState = EATWHITE;

    while (eState != DONE)
    {
        switch (eState)
        {
        case PARSENAME:
            if (cCurrent && cCurrent != ',')
            {
                *pNamePtr++ = (char)cCurrent;
                cCurrent = *pPtr++;
                break;
            }
            if (!cCurrent)
            {
                *pNamePtr = '\0';
                arFunctor(name);
                eState = DONE;
                break;
            }
            *pNamePtr = '\0';
            arFunctor(name);
            eState = EATWHITE;
            break;
        case EATWHITE:
            cCurrent = *pPtr++;
            if (!cCurrent)
            {
                eState = DONE;
                break;
            }
            if (cCurrent == '\t' || cCurrent == ' ')
                break;
            eState = PARSENAME;
            pNamePtr = name;
            break;
        case DONE:
            break;
        }
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_b53adc36

// @f4 0x141b7fcc0
namespace ns_BSResource_TraverseNameTextList_lambda_b84b2d7c {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    enum ErrorCode;
    class Location;
    class LocationTraverser;
    struct Info;
    class Stream;
    class AsyncStream;
    class ArchiveFoundStreamCB;

    namespace Archive2
    {
        // src: PC_PDB_2019 0x141b6f6c0
        void Register(const char* apNameText, Location* apStart, ArchiveFoundStreamCB* apCB);
    }
}

// a .data pointer with no name in the shared map: a Location* the game's LocationTree construction reads (src: PDB 1.10.155)
extern BSResource::Location* BSTSingletonSDMBase_pinstanceS_338;

namespace BSResource
{
    // src: PDB 1.10.155 (the destructor, the constructors, virtual slots 1 to 11 (overload groups in descending slot order), methods operator= and Unmount, static members, the size, 0x10, the member bMounted at its offset)
    class Location
    {
    public:
        Location(const BSResource::Location&);
        Location() : bMounted(false) {}
        void Unmount()
        {
            if (bMounted)
                DoUnmount();
        }
        BSResource::Location& operator=(const BSResource::Location&);

        virtual ~Location();
        virtual BSResource::ErrorCode DoMount();
        virtual void DoUnmount();
        virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*) = 0;
        virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&) = 0;
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
        virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
        virtual BSResource::ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
        uint8_t unknown009[0x7];
    };

    namespace
    {
        // src: PDB 1.10.155 (base, the constructor with its parameters apLhs and apRhs, the destructor, members at their offsets, the size, 0x20; virtual slots 0 to 11)
        struct LocationTree : public BSResource::Location
        {
            LocationTree(BSResource::Location* apLhs, BSResource::Location* apRhs) : pLhs(apLhs), pRhs(apRhs) {}
            virtual ~LocationTree() {}

            virtual BSResource::ErrorCode DoCreateStream(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>&, BSResource::Location*&, bool, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoTraversePrefix(const char*, BSResource::LocationTraverser&);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::LocationTraverser*);
            virtual BSResource::ErrorCode DoGetInfo(const char*, BSResource::Info&, BSResource::Location*&);
            virtual BSResource::ErrorCode DoDelete(const char*);

            BSResource::Location* pLhs;
            BSResource::Location* pRhs;
        };
    }

    // src: PDB 1.10.155
    // @f4-second-body 0x140195650
    Location::~Location()
    {
        Unmount();
    }

    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    // It registers each non-empty archive name over a tree of the optional start location and the default one.
    // src: PDB 1.10.155 (the lambda type and its captures)
    class lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62
    {
    public:
        void operator()(const char* apPath) const
        {
            // Q14: local aggregate copy keeps load schedule before terminator
            lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62 a = { apOptionalStart, apCB };
            if (*apPath)
            {
                LocationTree locs(a.apOptionalStart, BSTSingletonSDMBase_pinstanceS_338);
                Archive2::Register(apPath, &locs, a.apCB);
            }
        }

        BSResource::Location* apOptionalStart;
        BSResource::ArchiveFoundStreamCB* apCB;
    };
}

namespace BSResource
{
    template <class Fn>
    void TraverseNameTextList(const char* apNameTextList, const Fn& arFunctor);
}

// src: PC_PDB_2019 0x141b7fcc0
template <>
void BSResource::TraverseNameTextList<BSResource::lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62>(const char* apNameTextList, const BSResource::lambda_b84b2d7c5718d0dd3dbbd6fa14dd7d62& arFunctor)
{
    char name[260];
    char* pNamePtr = 0;
    int cCurrent = 0;
    const char* pPtr = apNameTextList;
    enum State { EATWHITE = 0, PARSENAME = 1, DONE = 2 };
    State eState = EATWHITE;

    while (eState != DONE)
    {
        switch (eState)
        {
        case PARSENAME:
            if (cCurrent && cCurrent != ',')
            {
                *pNamePtr++ = (char)cCurrent;
                cCurrent = *pPtr++;
                break;
            }
            if (!cCurrent)
            {
                *pNamePtr = '\0';
                arFunctor(name);
                eState = DONE;
                break;
            }
            *pNamePtr = '\0';
            arFunctor(name);
            eState = EATWHITE;
            break;
        case EATWHITE:
            cCurrent = *pPtr++;
            if (!cCurrent)
            {
                eState = DONE;
                break;
            }
            if (cCurrent == '\t' || cCurrent == ' ')
                break;
            eState = PARSENAME;
            pNamePtr = name;
            break;
        case DONE:
            break;
        }
    }
}
}   // namespace ns_BSResource_TraverseNameTextList_lambda_b84b2d7c

// @f4 0x141b80980
namespace ns_BSResource_DevNull_dtor {
// src: PC_PDB_2019 0x141b80980
// BSResource::`anonymous namespace'::DevNull::~DevNull() (BSResource/BSResource.cpp): releases the two null streams,
// clears the singleton instance and unmounts the base location.

extern void* BSTSingletonSDMBase_pinstanceS_339;   // DevNull's singleton instance pointer (src: PC_PDB_2019 data name)
extern const void* const BSResource_DevNull_vftable[];   // DevNull's vtable (anonymous-namespace name, not reproducible)

namespace BSResource
{
    struct Info;

    // src: PC_PDB_2019 (BSResource::StreamBase)
    class StreamBase
    {
    public:
        virtual ~StreamBase() throw();

        uint32_t DecRef()
        {
            uint32_t uiFlags = uiStreamFlags;
            uint32_t uiOld;
            uint32_t uiNew;
            do {
                uiOld = uiFlags;
                uiNew = uiOld - 0x1000;
                uiFlags = _InterlockedCompareExchange((long*)&uiStreamFlags, uiNew, uiOld);
            } while (uiFlags != uiOld);
            return uiNew & 0xFFFFF000;
        }

        uint32_t uiTotalSize;     // +08
        uint32_t uiStreamFlags;   // +0C
    };

    // src: PC_PDB_2019 (BSTSmartPointer<T>)
    template <class T>
    class BSTSmartPointer
    {
    public:
        ~BSTSmartPointer()
        {
            T* pObj = pObject;
            if (pObj && pObj->DecRef() == 0) {
                delete pObj;
            }
        }

        T* pObject;
    };

    // src: PC_PDB_2019 (BSResource::Location)
    class Location
    {
    public:
        virtual ~Location()
        {
            if (bMounted)
                Unmount();
        }
        void Unmount() { DoUnmount(); }
        virtual int DoMount();
        virtual void DoUnmount() throw();

        bool bMounted;  // 08
    };

    namespace
    {
        // src: PC_PDB_2019 (BSTSingletonSDM traits and static buffer policies, empty)
        struct DevNullTraits
        {
        };

        struct DevNullBuffer
        {
        };

        // src: PC_PDB_2019 (BSTSingletonSDM<DevNull>, reduced to the instance it clears)
        struct DevNullSingleton : public DevNullTraits, public DevNullBuffer
        {
            ~DevNullSingleton() { BSTSingletonSDMBase_pinstanceS_339 = 0; }
        };

        // src: PC_PDB_2019 (BSResource::`anonymous namespace'::DevNull)
        class __declspec(novtable) DevNull : public Location, public DevNullSingleton
        {
        public:
            virtual ~DevNull();

            BSTSmartPointer<StreamBase> spStream;        // 18
            BSTSmartPointer<StreamBase> spAsyncStream;   // 20
        };

        DevNull::~DevNull()
        {
            *reinterpret_cast<const void* const**>(this) = BSResource_DevNull_vftable;
        }
    }
}
}   // namespace ns_BSResource_DevNull_dtor

// @f4 0x141b81950
namespace ns_BSResource_GlobalLocations_DoDelete {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual uint32_t vf40(void* a);
};

struct Node {
    Node* next;
    Elem* elem;
};

struct Obj {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node* head;
};

uint32_t BSResource_GlobalLocations_DoDelete(Obj* self, void* arg1) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf40(arg1);
    }
    return ok;
}
}   // namespace ns_BSResource_GlobalLocations_DoDelete

// @f4 0x141b81ae0
namespace ns_BSResource_GlobalLocations_DoGetInfo_char_BSResource_Info_BSResource_Location {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

class EventSink {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint32_t ProcessEvent(void* event, void* source, void* extra);
};

struct SinkNode {
    SinkNode* next;
    EventSink* sink;
};

struct EventSource {
    uint32_t BSResource_GlobalLocations_DoGetInfo_char_BSResource_Info_BSResource_Location(void* event, void* source, void* extra);

    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint32_t unk1c;
    SinkNode* sinks;
};

// Dispatches the event to every sink until one stops it.
uint32_t EventSource::BSResource_GlobalLocations_DoGetInfo_char_BSResource_Info_BSResource_Location(void* event, void* source, void* extra) {
    LockGuard guard(&lock);
    uint32_t result = 1;
    for (SinkNode* node = sinks; node && result; node = node->next) {
        result = node->sink->ProcessEvent(event, source, extra);
    }
    return result;
}
}   // namespace ns_BSResource_GlobalLocations_DoGetInfo_char_BSResource_Info_BSResource_Location

// @f4 0x141b81b90
namespace ns_BSResource_GlobalLocations_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual uint32_t vf38(void* a, void* b, void* c);
};

struct Node {
    Node* next;
    Elem* elem;
};

struct Obj {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node* head;
};

uint32_t BSResource_GlobalLocations_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser(Obj* self, void* arg1, void* arg2, void* arg3) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf38(arg1, arg2, arg3);
    }
    return ok;
}
}   // namespace ns_BSResource_GlobalLocations_DoGetInfo_char_BSResource_Info_BSResource_LocationTraverser

// @f4 0x141b81d70
namespace ns_BSResource_GlobalLocations_DoMount {
// src: PC_PDB_2019 0x141b81d70

// A location that is mounted on demand: Mount() (virtual slot 1) returns non-zero while it cannot be mounted yet.
struct LocationItem
{
	virtual void vf00();
	virtual int Mount();
	bool mounted;  // 08
};

struct LocationNode
{
	LocationNode* next;    // 00
	LocationItem* item;    // 08
};

// The global locations set: pending nodes under a spin lock; nodes that fail to mount move to a second list.
struct GlobalLocations
{
	virtual void vf00();
	virtual int BSResource_GlobalLocations_DoMount();
	unsigned __int64 unk08;
	unsigned int unk10;
	BSSpinLock lock;                      // 14
	unsigned int unk1c;
	LocationNode* pending;      // 20
	unsigned __int64 unk28;
	LocationNode* retry;        // 30
};

int GlobalLocations::BSResource_GlobalLocations_DoMount()
{
	LocationNode** link = &pending;
	int result = 3;
	BSAutoLock<BSSpinLock> guard(lock);
	for (LocationNode* node = pending; node; node = *link) {
		LocationItem* item = node->item;
		if (!item->mounted) {
			if (item->Mount() == 0) {
				item->mounted = true;
			} else {
				*link = node->next;
				node->next = retry;
				retry = node;
				continue;
			}
		}
		link = &node->next;
	}
	if (pending)
		result = 0;
	return result;
}
}   // namespace ns_BSResource_GlobalLocations_DoMount

// @f4 0x141b81e90
namespace ns_BSResource_GlobalLocations_DoTraversePrefix {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Elem {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual uint32_t vf28(void* a, void* b);
};

struct Node {
    Node* next;
    Elem* elem;
};

struct Obj {
    uint8_t unk00[0x14];
    BSSpinLock lock;
    uint8_t unk1c[4];
    Node* head;
};

uint32_t BSResource_GlobalLocations_DoTraversePrefix(Obj* self, void* arg1, void* arg2) {
    LockGuard guard(&self->lock);
    uint32_t ok = 1;
    for (Node* n = self->head; n && ok; n = n->next) {
        ok = n->elem->vf28(arg1, arg2);
    }
    return ok;
}
}   // namespace ns_BSResource_GlobalLocations_DoTraversePrefix

// @f4 0x141b81fc0
namespace ns_BSResource_GlobalLocations_DoUnmount {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class Location
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    char state;
};

struct LocationEntry
{
    LocationEntry* next;
    Location* location;
};

class GlobalLocations
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void BSResource_GlobalLocations_DoUnmount();

    char pad[0x14 - 8];
    BSSpinLock lock;
    LocationEntry* head;
};

void GlobalLocations::BSResource_GlobalLocations_DoUnmount()
{
    BSAutoLock guard(&lock);
    for (LocationEntry* e = head; e; e = e->next)
    {
        Location* loc = e->location;
        if (loc->state)
            loc->Update();
    }
}
}   // namespace ns_BSResource_GlobalLocations_DoUnmount

// @f4 0x141b82040
namespace ns_BSResource_GlobalLocations_FlushPendingMounts {
struct S_Node {
    S_Node* m_o00;
    void* m_o08;
    uint32_t m_o10;
};

struct S_141b82040 {
    uint64_t m_o00;
    uint64_t m_o08;
    uint32_t m_o10;
    BSSpinLock m_o14;
    uint32_t m_o1c;
    uint64_t m_o20;
    S_Node* m_o28;
    S_Node* m_o30;
};

struct LockGuard {
    BSSpinLock* m_target;
    LockGuard(BSSpinLock* target) : m_target(target) {
        m_target->Lock(nullptr);
    }
    ~LockGuard() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

extern void BSResource_GlobalLocations_Insert(S_141b82040* a1, void* a2, uint32_t a3);

void BSResource_GlobalLocations_FlushPendingMounts(S_141b82040* a1) {
    if (!a1->m_o28) {
        return;
    }
    LockGuard guard(&a1->m_o14);
    S_Node* node = a1->m_o28;
    a1->m_o28 = nullptr;
    while (node) {
        S_Node* next = node->m_o00;
        node->m_o00 = a1->m_o30;
        a1->m_o30 = node;
        BSResource_GlobalLocations_Insert(a1, node->m_o08, node->m_o10);
        node = next;
    }
}
}   // namespace ns_BSResource_GlobalLocations_FlushPendingMounts

// @f4 0x141b826c0
namespace ns_BSResource_GlobalLocations_Insert {
struct Val {
    virtual void V0();
    virtual int32_t V8();
    uint8_t m08;
};

struct Node {
    Node() : next(0), val(0), prio((uint32_t)-1) {}
    Node* next;
    Val* val;
    uint32_t prio;
};

struct Obj {
    uint64_t m00[2];
    uint32_t m10;
    BSSpinLock lock;
    uint32_t m1C;
    Node* head;
    Node* tail;
    Node* freeList;
};

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" Node* MemoryManager_Allocate(void* a, uint32_t sz, uint32_t align, uint32_t f);

void BSResource_GlobalLocations_Insert(Obj* self, Val* val, uint32_t prio) {
    BSAutoLock<BSSpinLock> g(self->lock);
    Node** prev = &self->head;
    Node* found = 0;
    Node* cur = self->head;
    while (cur && cur->prio < prio) {
        if (cur->val == val) {
            found = cur;
            *prev = cur->next;
        } else {
            prev = &cur->next;
        }
        cur = *prev;
    }
    Node** insertPos = prev;
    if (!found) {
        while (!found) {
            cur = *prev;
            if (!cur) {
                break;
            }
            if (cur->val == val) {
                found = cur;
                *prev = cur->next;
            } else {
                prev = &cur->next;
            }
        }
        if (!found) {
            found = self->freeList;
            if (found) {
                self->freeList = found->next;
            } else {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                Node* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
                found = mem ? new (mem) Node() : 0;
            }
            if (!found) {
                return;
            }
        }
    }
    if (!val->m08) {
        if (!val->V8()) {
            val->m08 = 1;
        } else {
            insertPos = &self->tail;
        }
    }
    found->val = val;
    found->prio = prio;
    found->next = *insertPos;
    *insertPos = found;
}
}   // namespace ns_BSResource_GlobalLocations_Insert

// @f4 0x141b83860
namespace ns_BSResource_GlobalLocations_Unregister {
namespace BSResource
{
// src: PC_PDB_2019 (BSResource::Location, 0x10 bytes: vtable, bMounted); slots 1 and 2 named from the GlobalLocations
// vtable 0x142e13858 (DoMount 0x141b81d70, DoUnmount 0x141b81fc0)
class Location
{
public:
    virtual ~Location();
    virtual int DoMount();      // slot 1 (+0x08)
    virtual void DoUnmount();   // slot 2 (+0x10)

    bool bMounted;              // 0x08
};

namespace
{
// src: PC_PDB_2019 (GlobalLocations; the list node type is GlobalLocations::Entry, from ClearList 0x141b81540);
// only the members used here are named
class GlobalLocations : public Location
{
public:
    // src: reasoned layout (a registered location and the next entry)
    struct Entry
    {
        Entry* pNext;           // 0x00
        Location* pLocation;    // 0x08
    };

    void Unregister(Location* apLocation);

    unsigned char pad_0010[0x4];
    BSSpinLock kLock;           // 0x14
    unsigned char pad_001c[0x4];
    Entry* pEntries;            // 0x20 (reasoned name: the registered list)
    Entry* pPending;            // 0x28 (reasoned name)
    Entry* pFreeEntries;        // 0x30 (reasoned name: removed entries are kept for reuse)
};

// Removes a location from the registered list, keeps its entry on the free list and unmounts it when it is mounted.
// src: PC_PDB_2019 0x141b83860
void GlobalLocations::Unregister(Location* apLocation)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    // Q14: the done flag is tested first in the loop condition (keeps the game's top-tested walk)
    bool bDone = false;
    Entry** ppLink = &pEntries;
    while (!bDone && *ppLink)
    {
        Entry* pEntry = *ppLink;
        if (pEntry->pLocation == apLocation)
        {
            *ppLink = pEntry->pNext;
            pEntry->pNext = pFreeEntries;
            pFreeEntries = pEntry;
            if (pEntry->pLocation->bMounted)
                pEntry->pLocation->DoUnmount();
            bDone = true;
        }
        else
        {
            ppLink = &pEntry->pNext;
        }
    }
}
}
}
}   // namespace ns_BSResource_GlobalLocations_Unregister
