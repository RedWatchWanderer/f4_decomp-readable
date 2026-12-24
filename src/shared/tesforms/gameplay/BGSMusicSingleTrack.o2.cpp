// Functions of shared/tesforms/gameplay/BGSMusicSingleTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x1404b8df0
namespace ns_BGSMusicSingleTrack_GetTrackTypeS {
extern int uiSingleClassKey;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int BGSMusicSingleTrack_GetTrackTypeS()
{
    if (uiSingleClassKey == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiSingleClassKey, "BGSMusicSingleTrack", 0, 0);
    }
    return uiSingleClassKey;
}
}   // namespace ns_BGSMusicSingleTrack_GetTrackTypeS

// @f4 0x1404b8ef0
namespace ns_BGSMusicSingleTrack_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class FloatArray_1404b8ef0 : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~FloatArray_1404b8ef0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();
    char pad08[0x18 - 8];
};

class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    struct LoopData
    {
        static void operator delete(void* p) throw()
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
        }
        char data[16];
    };

    virtual ~BGSMusicSingleTrack();

    char pad18[0x30 - 0x18];
    FloatArray_1404b8ef0 CuePointsA;    // 0x30
    char pad48[0x58 - 0x48];
    LoopData* pLoopData;                // 0x58
    char pad60[0x70 - 0x60];
};

// src: PC_PDB_2019 0x1404b8ef0
BGSMusicSingleTrack::~BGSMusicSingleTrack()
{
    delete pLoopData;
}
}   // namespace ns_BGSMusicSingleTrack_dtor

// @f4 0x1404b8f80
namespace ns_BGSMusicSingleTrack_Load {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_LNAM = 0x4D414E4C,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData_void_u_int(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

class ScrapHeap
{
public:
    void* ScrapHeap_Allocate_u_int64_u_int64(size_t size, uint32_t alignment);         // Allocate
    void ScrapHeap_Deallocate(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    ScrapHeap* GetThreadScrapHeap();
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSResource
{
    // src: symbol map (BSResource::ID)
    struct ID
    {
        ID(const char* path);
        ID& operator=(const ID& other)
        {
            m_dir = other.m_dir;
            const uint64_t fileAndExt = ((uint64_t)other.m_ext << 32) | other.m_file;
            m_file = (uint32_t)fileAndExt;
            m_ext = (uint32_t)(fileAndExt >> 32);
            return *this;
        }

        uint32_t m_file;    // 00
        uint32_t m_ext;     // 04
        uint32_t m_dir;     // 08
    };
}

const char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);  // builds folder\name

// A resource path built into a fixed buffer.
struct ResourcePath
{
    ResourcePath(const char* name, const char* folder) : m_path(BSResource_PrepareName(m_buffer, sizeof(m_buffer), name, folder)) {}

    char m_buffer[0x104];
    const char* m_path;
};

// src: symbol map (FloatArray::SetSize)
class FloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t count);

    float* data_() const { return static_cast<float*>(data); }
    float& operator[](uint32_t index) { return data_()[index]; }
};

struct CuePointLess
{
    bool operator()(float a, float b) const { return a < b; }
};

uint32_t ArrayPartitionRecursive_BGSMusicSingleTrack(FloatArray& array, const CuePointLess& less, uint32_t first, uint32_t last);  // partitions, returns the pivot
void ArrayQuickSortRecursive_BGSMusicSingleTrack(FloatArray& array, const CuePointLess& less, uint32_t first, uint32_t last);      // sorts a range

// src: reasoned name (sorts the cue points in place)
inline void SortCuePoints(FloatArray& array)
{
    const uint32_t cueCount = array.size;
    CuePointLess less = {};
    if (cueCount > 1) {
        const uint32_t last = cueCount - 1;
        if (0 < last) {
            const uint32_t pivot = ArrayPartitionRecursive_BGSMusicSingleTrack(array, less, 0, last);
            if (pivot > 0)
                ArrayQuickSortRecursive_BGSMusicSingleTrack(array, less, 0, pivot - 1);
            if (pivot < array.size - 1)
                ArrayQuickSortRecursive_BGSMusicSingleTrack(array, less, pivot + 1, last);
        }
    }
}

struct LoopData
{
    float m_begin;          // 00
    float m_end;            // 04
    uint32_t m_count;       // 08
};

class BGSMusicTrack
{
public:
    virtual ~BGSMusicTrack();

    bool BGSMusicTrack_IsConditionChunk(ChunkID chunk);                            // whether the chunk is a condition chunk
    void BGSMusicTrack_LoadConditions(TESFile* file);                            // loads the conditions

    // src: reasoned name (loads a condition chunk if this is one)
    bool LoadCondition(ChunkID chunk, TESFile* file)
    {
        if (BGSMusicTrack_IsConditionChunk(chunk)) {
            BGSMusicTrack_LoadConditions(file);
            return true;
        }
        return false;
    }

    uint8_t pad08[0x18 - 0x08];
};

// src: RTTI (BGSMusicSingleTrack)
class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    void Load(TESFile* file);

    BSResource::ID m_trackID;       // 18 ANAM
    BSResource::ID m_finaleID;      // 24 BNAM
    FloatArray m_cuePoints;         // 30 FNAM
    uint8_t pad48[0x58 - 0x48];
    LoopData* m_loopData;           // 58 LNAM
};

// src: reasoned name (vtable slot 12 of BGSMusicSingleTrack: reads the track's chunks)
void BGSMusicSingleTrack::Load(TESFile* file)
{
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        if (!LoadCondition(chunk, file)) {
            switch (chunk) {
            case CHUNK_ANAM: {
                char name[0x104];
                if (file->TESFile_GetChunkData_void_u_int(name, sizeof(name))) {
                    m_trackID = BSResource::ID(ResourcePath(name, "music\\").m_path);
                }
                break;
            }
            case CHUNK_BNAM: {
                char name[0x104];
                if (file->TESFile_GetChunkData_void_u_int(name, sizeof(name))) {
                    m_finaleID = BSResource::ID(ResourcePath(name, "music\\").m_path);
                }
                break;
            }
            case CHUNK_FNAM: {
                const uint32_t size = file->m_chunkSize;
                const uint32_t count = size >> 2;
                m_cuePoints.SetSize(count);
                float* cuePoints = (float*)GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Allocate_u_int64_u_int64(size, 8);
                file->TESFile_GetChunkData_void_u_int(cuePoints, size);
                for (uint32_t i = 0; i < count; ++i)
                    m_cuePoints.data_()[i] = cuePoints[i];
                GetMemoryManager().GetThreadScrapHeap()->ScrapHeap_Deallocate(cuePoints);
                SortCuePoints(m_cuePoints);
                break;
            }
            case CHUNK_LNAM: {
                LoopData* loopData;
                void* memory = GetMemoryManager().Allocate(sizeof(LoopData), 0, false);
                if (memory) {
                    loopData = static_cast<LoopData*>(memory);
                    loopData->m_begin = 0;
                    loopData->m_end = 0;
                    loopData->m_count = 0;
                } else {
                    loopData = 0;
                }
                m_loopData = loopData;
                file->TESFile_GetChunkData_void_u_int(loopData, sizeof(LoopData));
                break;
            }
            }
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
}
}   // namespace ns_BGSMusicSingleTrack_Load
