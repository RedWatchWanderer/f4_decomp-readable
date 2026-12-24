// Functions of bsanimation/AnimationFileLookupSingleton in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include <utility>

// @f4 0x1416e8fd0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_4e87f40f_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSResource {
    struct FileID {
        unsigned int uiFile, uiExt;
        uint64_t Key() const { return (uint64_t(uiExt) << 32) | uiFile; }
        bool operator!=(const FileID& id) const { return Key() != id.Key(); }
    };

    class Stream {
    public:
        struct Methods {
            void* beforeClose[2];
            void (*DoClose)(Stream*);
            void* beforeGetName[12];
            bool (*DoGetName)(const Stream*, BSFixedString&);
        };
        const Methods* methods;
        unsigned int uiTotalSize;
        // Stream state is shared with other users of the same handle.
        volatile long uiFlags;

        void Close() {
            long flags;
            do {
                flags = uiFlags;
            } while (_InterlockedCompareExchange(&uiFlags, flags & ~14L, flags) != flags);
            methods->DoClose(this);
        }
    };
}

template<class T, template<class> class Policy> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
public:
    BSResource::Stream* pPtr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

class BSResourceNiBinaryStream {
public:
    BSResourceNiBinaryStream(const StreamPtr&, bool, bool);
    virtual ~BSResourceNiBinaryStream();
    uint64_t position;
    StreamPtr stream;
    void* buffer;
    uint64_t streamPos;
    unsigned int lastError;
};

template<int N> class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }
    char buffer[N];
    char* pString;
    unsigned short sLen, sMaxLen;
};

typedef BSTArray<BSFixedString, BSTArrayHeapAllocator> FileList;
struct SubgraphIdentifier {
    explicit SubgraphIdentifier(uint64_t);
    uint64_t id;
};
// Only the backing entries are accessed here. Rehash can replace them.
struct AnimationFileTable {
    unsigned int state, capacity, freeCount, freeIndex;
    void* sentinel;
    void* allocator;
    void* entries;
    uint64_t reserved;
};
struct AnimationFileLookupSingleton {
    char lookupState[0x20];
    AnimationFileTable projects;
    AnimationFileTable subgraphs;
};
struct AnimationFileVisitor {
    const BSResource::FileID& excluded;
    AnimationFileLookupSingleton* lookup;
    unsigned int operator()(const BSResource::FileID& arFileID, const StreamPtr& arspStream) const;
};
struct NoOpPreviousValueFunctor {};

extern bool ReadAnimiationFileData_AnimationFileLookupSingleton(BSResourceNiBinaryStream& arGeneratorDataFile, unsigned int& arVersion,
                          FileList& arFilesInProjectA, bool& arbForSubgraph, char* aReadFilename);
namespace BSStringUtilities { char* Rstrip(char* apString); }
namespace FilePathUtilities {
    bool SplitPath(const char* apFilePath, BSStaticStringT<260>& arsDirName, BSStaticStringT<260>& arsFileName);
    bool SplitExt(const char* apFilePath, BSStaticStringT<260>& arsRootName, BSStaticStringT<260>& arsExtension);
}
namespace BSCRC32 { void GenerateCRC(unsigned int& aiCRC, uint64_t auiData, unsigned int aInitialValue); }
// Both insertions pass the table, its current entries and the value by address.
extern bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton(AnimationFileTable*, void*, unsigned int, const SubgraphIdentifier&,
                          const FileList* const&, NoOpPreviousValueFunctor&);
// Rebuilding the subgraph table takes only its receiver.
extern void BSTScatterTableBase_Rehash_AnimationFileLookupSingleton(AnimationFileTable*);
// The project table uses a string key and the same previous-value policy.
extern bool BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2(AnimationFileTable*, void*, unsigned int, const BSFixedString&,
                          const FileList* const&, NoOpPreviousValueFunctor&);
// Rebuilding the project table takes only its receiver.
extern void BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2(AnimationFileTable*);

struct AnimationFileData {
    unsigned int version;
    FileList filenameA;

    bool Read(BSResourceNiBinaryStream& stream, bool& forSubgraph, char* name) {
        version = 0;
        return ReadAnimiationFileData_AnimationFileLookupSingleton(stream, version, filenameA, forSubgraph, name);
    }
};

// The callback reads the excluded ID and the lookup from its two captures.
// Both paths return the same 32-bit enumeration result.
// src: PC_PDB_2019 0x1416e8fd0
unsigned int AnimationFileVisitor::operator()(const BSResource::FileID& arFileID,
                                              const StreamPtr& arspStream) const
{
    if (arFileID != excluded) {
        BSResourceNiBinaryStream generatorDataFile(arspStream, true, true);
        bool bforSubgraph = false;
        AnimationFileData files;
        FileList& filenameA = files.filenameA;
        char readFilename[1024];
        readFilename[0] = 0;
        if (files.Read(generatorDataFile, bforSubgraph, readFilename)) {
            BSFixedString streamName(BSStringUtilities::Rstrip(readFilename));
            if (files.version < 3) {
                arspStream.pPtr->methods->DoGetName(arspStream.pPtr, streamName);
                BSStaticStringT<260> filenameNoExt, unused;
                FilePathUtilities::SplitPath(streamName.QString(), unused, filenameNoExt);
                FilePathUtilities::SplitExt(filenameNoExt.c_str(), filenameNoExt, unused);
                streamName = filenameNoExt.c_str();
            }
            FileList* created = new (MemoryManager::Instance().Allocate(sizeof(FileList), 0, false)) FileList;
            const unsigned int newSize = created->size;
            const unsigned int oldSize = filenameA.size;
            const FileList* parray = created;
            filenameA.size = newSize;
            created->size = oldSize;
            std::swap(filenameA.capacity, created->capacity);
            std::swap(filenameA.data, created->data);

            if (bforSubgraph) {
                SubgraphIdentifier subgraphID(_strtoui64(streamName.QString(), 0, 10));
                AnimationFileTable& table = lookup->subgraphs;
                unsigned int crc;
                BSCRC32::GenerateCRC(crc, subgraphID.id, 0);
                const unsigned int hash = crc;
                NoOpPreviousValueFunctor handler;
                while (!BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton(&table, table.entries, hash, subgraphID, parray, handler))
                    BSTScatterTableBase_Rehash_AnimationFileLookupSingleton(&table);
            } else {
                AnimationFileTable& table = lookup->projects;
                unsigned int crc;
                BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(streamName.pData), 0);
                const unsigned int hash = crc;
                NoOpPreviousValueFunctor handler;
                while (!BSTScatterTableKernel_SetAt_AnimationFileLookupSingleton_2(&table, table.entries, hash, streamName, parray, handler))
                    BSTScatterTableBase_Rehash_AnimationFileLookupSingleton_2(&table);
            }
        }
        arspStream.pPtr->Close();
        BSFixedString* names = static_cast<BSFixedString*>(filenameA.data);
        if (names) {
            if (filenameA.size) {
                size_t count = filenameA.size;
                do {
                    names->~BSFixedString();
                    ++names;
                } while (--count);
            }
            filenameA.Deallocate();
            filenameA.size = 0;
        }
    }
    return 1;
}
}   // namespace ns_lambda_4e87f40f_operator_call
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
