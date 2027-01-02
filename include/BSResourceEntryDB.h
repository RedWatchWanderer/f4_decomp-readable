// BSResourceEntryDB.h: the resource databases of the engine (bsresource/BSResourceEntryDB.h and bsresourcestreamer.h). A database holds
// one entry for each loaded file of its kind: models, animation files, the vertex data of static shapes. The rest of the game holds
// handles to the entries (BSResource_RHandleType.h).
// The classes are declared up to the streamer of a database; its members and what follows it in the original are not, so a database
// can be used through its one object only and not be created here.
// src: PDB 1.10.155 (names, types, places and signatures)
#pragma once
#include "f4_common.h"
#include "BSResource_IEntryDB.h"
#include "BSResource_RHandleType.h"
#include "BSTSingletonSDM.h"
#include "BSTSmartPointer.h"
#include "enums/BSResource_ErrorCode.h"
#include "enums/BSResource_ResourceState.h"

class NiNode;
class NiTexture;
class BSAnimationDBData;
class BSShaderData;
class LipSynchAnim;
class BGSTerrainVisibilityData;
template<class T> class NiPointer;

// The kinds of files, and what an entry of each database holds
namespace BSModelDB { struct DBTraits; }
namespace BShkbHkxDB { struct DBTraits; }
namespace BSStaticTriShapeDB { struct DBTraits; struct CpuBuffer; }
namespace BSMaterialDB { struct DBTraits; }
namespace BSTextureDB { struct DBTraits; }
namespace LipSynchAnimDB { struct DBTraits; }
namespace BGSTerrainVisibilityDataDB { struct DBTraits; }
namespace BSPrecomputedVisibility { class CellVisibilityData; namespace BSVisDB { struct DBTraits; } }

namespace BSResource {
class Location;
class Stream;

struct FileID
{
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID
{
    unsigned int uiDir;
};

struct EntryBase
{
    unsigned int QCtrl() const { return Ctrl; }

    ID NameID;                    // 0x00
    volatile unsigned int Ctrl;   // 0x0C: a ResourceState and the number of requests (BSTAtomicValue in the original)
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> pStream;   // 0x10
};

template <class Data, class Args> class Entry : public EntryBase
{
};

// What a database keeps: the type of the data, and the number of files that can be requested at the same time
template <class Traits> struct DataOf;
template <> struct DataOf<BSModelDB::DBTraits> { typedef NiPointer<NiNode> Type; enum { RequestCount = 4096 }; };
template <> struct DataOf<BShkbHkxDB::DBTraits> { typedef BSAnimationDBData* Type; enum { RequestCount = 1024 }; };
template <> struct DataOf<BSStaticTriShapeDB::DBTraits> { typedef BSStaticTriShapeDB::CpuBuffer* Type; enum { RequestCount = 16384 }; };
template <> struct DataOf<BSMaterialDB::DBTraits> { typedef BSShaderData* Type; enum { RequestCount = 8192 }; };
template <> struct DataOf<BSTextureDB::DBTraits> { typedef NiPointer<NiTexture> Type; enum { RequestCount = 1024 }; };
template <> struct DataOf<LipSynchAnimDB::DBTraits> { typedef LipSynchAnim* Type; enum { RequestCount = 64 }; };
template <> struct DataOf<BGSTerrainVisibilityDataDB::DBTraits> { typedef BGSTerrainVisibilityData* Type; enum { RequestCount = 64 }; };
template <> struct DataOf<BSPrecomputedVisibility::BSVisDB::DBTraits> { typedef BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> Type; enum { RequestCount = 64 }; };

// Loads the requested files in the order of their priority. The requests that wait form a tree, sorted by their keys.
template <class HandleT, unsigned int N> struct StreamerTraits;
template <class EntryT, class DB, unsigned int N> struct StreamerTraits<RHandleType<EntryT, DB>, N>
{
    struct StreamRequest
    {
        StreamRequest() : KeyHigh(~0ull), KeyLow(~0ull), pLeft(nullptr), pRight(nullptr), ppRoot(nullptr), ParentAndBlack(0), ppTableSlot(nullptr), pEntry(nullptr) {}
        ~StreamRequest() {}

        unsigned __int64 KeyHigh;          // 0x00
        unsigned __int64 KeyLow;           // 0x08
        StreamRequest* pLeft;              // 0x10
        StreamRequest* pRight;             // 0x18
        StreamRequest** ppRoot;            // 0x20
        unsigned __int64 ParentAndBlack;   // 0x28
        StreamRequest** ppTableSlot;       // 0x30
        EntryT* pEntry;                    // 0x38
    };

    static const StreamRequest MaxKeyValue;   // greater than every key
};

template <class EntryT, class DB, unsigned int N> const typename StreamerTraits<RHandleType<EntryT, DB>, N>::StreamRequest StreamerTraits<RHandleType<EntryT, DB>, N>::MaxKeyValue;

template <class HandleT, unsigned int N> class Streamer;
template <class EntryT, class DB, unsigned int N> class __declspec(align(128)) Streamer<RHandleType<EntryT, DB>, N>
{
public:
    void RescheduleEntry(EntryT* apEntry, unsigned int auiPriority);
};

struct EntryDBBaseUtil
{
    Location* pRootLocation;
    unsigned int ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class DBTraitsT> struct EntryDBBase;
template <class Traits, class DB> struct EntryDBBase<EntryDBTraits<Traits, DB> > : protected EntryDBBaseUtil
{
    typedef Entry<typename DataOf<Traits>::Type, typename EntryDBTraits<Traits, DB>::CArgs> EntryType;
    typedef RHandleType<EntryType, DB> HandleType;

protected:
    void ForceLoadEntry(EntryType* apEntry);   // loads the file now, in this thread

    __declspec(align(128)) char ECache[0x80];                       // 0x080: REntryCache, the table of the entries
    Streamer<HandleType, DataOf<Traits>::RequestCount> EStreamer;   // 0x100
};

template <class Traits> class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >, public BSTSingletonSDM<EntryDB<Traits>, BSTSingletonSDMOpStaticBuffer>
{
    typedef EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > Base;

public:
    typedef typename Base::HandleType HandleType;

    // Makes sure that the file of the handle is loaded when the function returns
    ErrorCode Force(const HandleType& arHandle)
    {
        typename Base::EntryType* pentry = arHandle.pEntry;
        ErrorCode eresult = EC_NONE;
        unsigned int ustate = pentry->QCtrl() & RS_MASK;
        if (ustate == RS_SEARCHING || ustate == RS_LOADING)
        {
            this->ForceLoadEntry(pentry);
            ustate = pentry->QCtrl() & RS_MASK;
            if (ustate != RS_AVAILABLE && ustate != RS_RELEASING)
                eresult = EC_NOT_EXIST;
        }
        return eresult;
    }

    // Gives a file that is not loaded yet another priority
    void Reschedule(const HandleType& arHandle, unsigned int auiNew)
    {
        if (arHandle.pEntry)
            this->EStreamer.RescheduleEntry(arHandle.pEntry, auiNew);
    }
};

// In these databases ForceLoadEntry is part of Force, which is therefore too large to be inlined
template <> ErrorCode EntryDB<BSStaticTriShapeDB::DBTraits>::Force(const HandleType& arHandle);   // 0x140004050
template <> ErrorCode EntryDB<BSMaterialDB::DBTraits>::Force(const HandleType& arHandle);         // 0x140109b50
template <> ErrorCode EntryDB<BSTextureDB::DBTraits>::Force(const HandleType& arHandle);          // 0x1400ee6d0
}
