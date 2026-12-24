// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x1402fc980
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSStaticCollection_Load {
#define NIPOINT3COPY_SPECIAL_MEMBERS

enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_MODD = 0x44444F4D,
    CHUNK_MOSD = 0x44534F4D,
    CHUNK_MODC = 0x43444F4D,
    CHUNK_MODS = 0x53444F4D,
    CHUNK_PRPS = 0x53505250,
    CHUNK_FTYP = 0x50595446,
    CHUNK_ONAM = 0x4D414E4F,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);    // reads a versioned struct

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS_2;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS_2) { etMemContextS_2 = type; }
    void Restore() { etMemContextS_2 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class BGSMaterialSwap;

class TESModel
{
public:
    virtual ~TESModel();
    void LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
    BGSMaterialSwap* m_materialSwap;    // 30 MODS
    float m_colorRemappingIndex;        // 38 MODC
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

// src: symbol map (BGSLocalizedString)
struct BGSLocalizedString
{
    void BGSLocalizedString_ctor_void();                       // constructor
    void LoadChunk(TESFile& file);          // LoadChunk
    void BSFixedStringCS_dtor();                       // destructor (BSFixedStringCS)

    const char* m_data;
};

// src: symbol map (TESFullName::SetSparseFullName)
void TESFullName_SetSparseFullName(TESForm* form, const BGSLocalizedString& name);

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// src: symbol map (BGSPropertySheet::Load)
void* AllocateDefaultAlignedBytes(size_t size);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

struct NoOpPreviousValueFunctor {};

extern const NiPoint3 NiPoint3_ZERO_2;    // NiPoint3::ZERO

// src: symbol map (BSSimpleList<T>)
template <class T>
class BSSimpleList
{
public:
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory);

    BSSimpleList() : m_next(0) {}
    void Init() { ::new (this) BSSimpleList; }

    void AddHead(const T& item, BSSimpleList* (*allocator)(T, void*), void* userData);

    T m_item;
    BSSimpleList* m_next;
};

class BGSStaticCollection : public TESBoundObject, public TESModel
{
public:
    // src: symbol map (BGSStaticCollection::REF_COL_DATA)
    struct REF_COL_DATA
    {
        REF_COL_DATA() : m_location(NiPoint3_ZERO_2), m_angle(NiPoint3_ZERO_2), m_scale(-1.0f) {}

        NiPoint3 m_location;    // 00
        NiPoint3 m_angle;       // 0c
        float m_scale;          // 18
    };

    typedef BSSimpleList<REF_COL_DATA> DataList;

    // src: symbol map (BSTScatterTable<TESBoundObject*, BSSimpleList<REF_COL_DATA>*>)
    struct DataTable
    {
        bool BSTScatterTableKernel_SetAt_BGSStaticCollection(void* entries, uint32_t hash, TESBoundObject* const& key, DataList* const& value,
                           NoOpPreviousValueFunctor& functor);    // SetAt
        void BSTScatterTableBase_Rehash_BGSStaticCollection();                                     // Rehash

        static uint32_t CalcHash(TESBoundObject* key)
        {
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, (uint64_t)key, 0);
            return hash;
        }

        __forceinline void Insert(TESBoundObject* const& key, DataList* const& value, NoOpPreviousValueFunctor& functor)
        {
            const uint32_t hash = CalcHash(key);
            while (!BSTScatterTableKernel_SetAt_BGSStaticCollection(m_entries, hash, key, value, functor))
                BSTScatterTableBase_Rehash_BGSStaticCollection();
        }

        uint32_t pad00;         // 00
        uint32_t m_capacity;    // 04
        uint32_t m_free;        // 08
        uint32_t m_good;        // 0c
        const void* m_sentinel; // 10
        uint8_t pad18[0x20 - 0x18];
        void* m_entries;        // 20
    };

    // src: symbol map (BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*>)
    struct DataMap
    {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* memory);

        DataMap()
        {
            m_table.m_capacity = 0;
            m_table.m_free = 0;
            m_table.m_good = 0;
            m_table.m_sentinel = &BSTScatterTableKernel_deadbeef_72;
            m_table.m_entries = 0;
        }

        uint8_t pad00[0x08];
        DataTable m_table;      // 08
    };

    static const uint32_t BSTScatterTableKernel_deadbeef_72;    // the empty-entry sentinel

    virtual bool Load(TESFile* file);

    DataMap* m_dataMap;     // a8
};

// src: symbol map (BGSStaticCollection::Load)
bool BGSStaticCollection::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    uint32_t baseObjectID = 0;
    union {
        uint32_t uiid;
        NoOpPreviousValueFunctor previous;
    } temp;
    LoadForm(file);
    ChunkID chunk = file->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(file);
            break;
        case CHUNK_FULL: {
            BGSLocalizedString name;
            name.BGSLocalizedString_ctor_void();
            name.LoadChunk(*file);
            TESFullName_SetSparseFullName(this, name);
            name.BSFixedStringCS_dtor();
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
        case CHUNK_MODD:
        case CHUNK_MOSD:
            static_cast<TESModel*>(this)->LoadModelChunk(file);
            break;
        case CHUNK_MODC: {
            float colorRemappingIndex = 0.0f;
            file->GetChunkData(&colorRemappingIndex, sizeof(colorRemappingIndex));
            static_cast<TESModel*>(this)->m_colorRemappingIndex = colorRemappingIndex;
            break;
        }
        case CHUNK_MODS: {
            temp.uiid = 0;
            if (file->m_chunkSize) file->GetChunkData(&temp.uiid, sizeof(temp.uiid));
            else file->GetChunkData(&temp.uiid, sizeof(temp.uiid));
            {
            TESModel* pModel = static_cast<TESModel*>(this);
            pModel->m_materialSwap = (file->m_chunkSize) ? (BGSMaterialSwap*)(uintptr_t)temp.uiid : (BGSMaterialSwap*)(uintptr_t)temp.uiid;
            }
            break;
        }
        case CHUNK_ONAM:
            baseObjectID = 0;
            file->GetChunkData(&baseObjectID, sizeof(baseObjectID));
            break;
        case CHUNK_DATA:
            if (baseObjectID) {
                const uint32_t count = file->m_chunkSize / sizeof(REF_COL_DATA);
                if (count) {
                    ScrapBuffer buffer;
                    buffer.MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(file->m_chunkSize, 8);
                    REF_COL_DATA* data = (REF_COL_DATA*)buffer.m_data;
                    file->GetChunkData(data, count * sizeof(REF_COL_DATA));
                    DataList* list = (DataList*)DataList::operator new(sizeof(DataList));
                    DataList* value;
                    if (list) { value = list; ::new (list) DataList; } else { list = 0; value = 0; }
                    for (uint32_t i = 0; i < count; ++i)
                        list->AddHead(data[i], 0, 0);
                    if (!m_dataMap)
                        m_dataMap = new DataMap;
                    TESBoundObject* baseObject = (TESBoundObject*)(uintptr_t)baseObjectID;
                    m_dataMap->m_table.Insert(baseObject, value, temp.previous);
                    buffer.MemoryManager_AutoScrapBuffer_dtor();
                }
                baseObjectID = 0;
            }
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->GetTESChunk();
    }
    outer.Restore();
    return true;
}
}   // namespace ns_BGSStaticCollection_Load
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
