// Functions of bsshader/BSShaderTextureSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1427bcd50
namespace ns_BSTextureSet_LoadBinary {
void NiObject_LoadBinary();

void BSTextureSet_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}
}   // namespace ns_BSTextureSet_LoadBinary

// @f4 0x1427bcd60
namespace ns_BSTextureSet_LinkObject {
void NiObject_LinkObject();

void BSTextureSet_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_BSTextureSet_LinkObject

// @f4 0x1427bcd70
namespace ns_BSTextureSet_RegisterStreamables {
void NiObject_RegisterStreamables();

void BSTextureSet_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_BSTextureSet_RegisterStreamables

// @f4 0x1427bcd80
namespace ns_BSTextureSet_SaveBinary {
void NiObject_SaveBinary();

void BSTextureSet_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}
}   // namespace ns_BSTextureSet_SaveBinary

// @f4 0x1427bcd90
namespace ns_BSTextureSet_IsEqual {
void NiObject_IsEqual();

void BSTextureSet_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_BSTextureSet_IsEqual

// @f4 0x1427bcda0
namespace ns_BSTextureSet_GetTexture {
// src: PC_PDB_2019 0x1427bcda0
// Fallout 4's deferred texture lookup: when the prefetched resource handle is
// already resolved this stores its texture; otherwise it falls back to the
// texture set's own accessor for the requested texture type.

// Private stand-ins until include/ has these types (Q5).
// Gamebryo's reference-counted base.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
};

// src: PC_PDB_2019 (NiTexture)
class NiTexture : public NiRefObject
{
};

// Gamebryo's reference-counting pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = _ptr;
        T* object = other._ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: PC_PDB_2019 (NiObject)
class NiObject : public NiRefObject
{
};

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    template <class TDB>
    class EntryDB;

    template <class TDB, class TEntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // src: PC_PDB_2019 (BSResource::Entry); the resolved value sits at +0x20.
    template <class TValue, class TArgs>
    class Entry
    {
    public:
        uint8_t unknown000[0x20];
        TValue value;
    };

    // src: PC_PDB_2019 (BSResource::RHandleType): a strong reference to a database entry.
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;
    };
}

namespace BSTextureDB
{
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<BSTextureDB::DBTraits,
            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
    typedef BSResource::RHandleType<TextureEntry,
        BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    BSResource::ErrorCode WaitFor(const TextureHandle& arHandle, bool abWait);
}

namespace BSShaderProperty
{
    enum TextureTypeEnum
    {
        kTextureTypeNone = 0
    };
}

// src: RTTI (BSTextureSet, virtual function slot 42).
class BSTextureSet : public NiObject
{
public:
    // The interface's remaining virtual slots are the other texture accessors;
    // they are declared in order so that the two below land on slots 42 and 43.
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();

    virtual void GetTexture(const BSTextureDB::TextureHandle& arPrefetchedHandle,
        BSShaderProperty::TextureTypeEnum aiType,
        NiPointer<NiTexture>& aspTexture,
        bool abSRGB) const;

    // The texture set's own lookup, used when the prefetched handle has no
    // texture ready yet.
    virtual void ApplyTexture(BSShaderProperty::TextureTypeEnum aiType,
        NiPointer<NiTexture>& aspTexture,
        bool abSRGB) const;
};

void BSTextureSet::GetTexture(const BSTextureDB::TextureHandle& arPrefetchedHandle,
    BSShaderProperty::TextureTypeEnum aiType,
    NiPointer<NiTexture>& aspTexture,
    bool abSRGB) const
{
    if (arPrefetchedHandle.pEntry != 0
        && BSTextureDB::WaitFor(arPrefetchedHandle, true) == BSResource::kErrorNone)
        aspTexture = arPrefetchedHandle.pEntry->value;
    else
        ApplyTexture(aiType, aspTexture, abSRGB);
}
}   // namespace ns_BSTextureSet_GetTexture

// @f4 0x1427bce40
namespace ns_BSTextureSet_AttemptPrefetch {
class NiTexture;
template <class T>
class NiPointer;

class BSShaderProperty {
public:
    enum TextureTypeEnum : int;
};

extern __declspec(thread) bool bAllowDegrade;

namespace BSResource {
enum ErrorCode : int;

template <class T, class A>
class Entry;

template <class T>
class EntryDB;

template <class DB, class DBEntry>
struct EntryDBTraits {
    struct CArgs;
};

template <class E, class DB>
class RHandleType {
public:
    E* pEntry;
};
}  // namespace BSResource

namespace BSTextureDB {
struct DBTraits;

class NameContext {
public:
    NameContext(const char* name) throw();
    ~NameContext() throw();

    char m_buffer[260];
    const char* m_resolved;
};

BSResource::ErrorCode RequestStreamerPrefetch(
    const char* name,
    BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiTexture>,
                          BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
        BSResource::EntryDB<DBTraits> >& handle,
    bool useAlternate, unsigned int levelA, unsigned int priority, bool bSRGB, bool flag) throw();
}  // namespace BSTextureDB

class NiTexture {
public:
    static unsigned int QLoadLevel() throw();
};

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    TextureHandle;

class BSTextureSet {
public:
    struct PrefetchArgs {
        BSShaderProperty::TextureTypeEnum eTextureType;
        bool bSRGB;
    };

    void AttemptPrefetch(TextureHandle* apOutHandles, PrefetchArgs const* apArgsA, unsigned int auiArgCount,
                         unsigned int auiPriority) const;
};

typedef const char* (*TextureNameFn)(const BSTextureSet* self, int textureType);

// src: PC_PDB_2019 0x1427bce40
void BSTextureSet::AttemptPrefetch(TextureHandle* apOutHandles, PrefetchArgs const* apArgsA,
                                   unsigned int auiArgCount, unsigned int auiPriority) const {
    if (auiArgCount == 0) {
        return;
    }

    PrefetchArgs const* args = apArgsA;
    size_t remaining = auiArgCount;
    do {
        const int textureType = args->eTextureType;
        const bool bSRGB = args->bSRGB;
        TextureNameFn* vtbl = *(TextureNameFn* const*)this;
        const char* name = vtbl[41](this, textureType);
        if (name != nullptr) {
            BSTextureDB::NameContext ctx(name);
            const char* resolved = ctx.m_resolved;
            BSTextureDB::RequestStreamerPrefetch(resolved, apOutHandles[textureType], textureType == 4,
                                                 NiTexture::QLoadLevel(), auiPriority, bSRGB, bAllowDegrade);
        }
        ++args;
    } while (--remaining != 0);
}
}   // namespace ns_BSTextureSet_AttemptPrefetch

// @f4 0x1427bcf70
namespace ns_BSTextureSet_GetTextureFileID {
extern "C" void BSTextureDB_NameContext_ctor(void* self, void* obj);
extern "C" void* BSResource_ID_ctor_char_BSResourceID(void* self, void* a);
extern "C" void BSTextureDB_NameContext_dtor(void* self);

struct Cls {
    uint8_t unk00[0x148];
};

struct Out {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" bool BSTextureSet_GetTextureFileID(Cls* self, void* a2, Out* out)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void* (*Fn_148)(Cls*, void*);
    void* rax = reinterpret_cast<Fn_148>(vtbl[0x148 / 8])(self, a2);
    bool bl = rax != nullptr;
    if (bl) {
        uint8_t buf[0x120];
        BSTextureDB_NameContext_ctor(buf + 0x10, rax);
        void* rdx = *reinterpret_cast<void**>(buf + 0x118);
        void* rax2 = BSResource_ID_ctor_char_BSResourceID(buf, rdx);
        uint8_t* p = static_cast<uint8_t*>(rax2);
        out->unk08 = *reinterpret_cast<uint32_t*>(p + 8);
        uint32_t ecx = *reinterpret_cast<uint32_t*>(p);
        uint64_t rdx2 = *reinterpret_cast<uint32_t*>(p + 4);
        rdx2 <<= 0x20;
        rdx2 |= ecx;
        *reinterpret_cast<uint32_t*>(out) = static_cast<uint32_t>(rdx2);
        rdx2 >>= 0x20;
        out->unk04 = static_cast<uint32_t>(rdx2);
        BSTextureDB_NameContext_dtor(buf + 0x10);
    }
    return bl;
}
}   // namespace ns_BSTextureSet_GetTextureFileID

// @f4 0x1427bd000
namespace ns_BSTextureSet_CompareTextureNames {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

struct Vtbl {
    uint8_t unk00[0x148];
    const char* (__fastcall* get)(void* self, uint32_t id);
};

struct Cls {
    Vtbl* vtable;
};

extern "C" bool BSTextureSet_CompareTextureNames(Cls* self, Cls* other, uint32_t id)
{
    const char* a = self->vtable->get(self, id);
    const char* b = other->vtable->get(other, id);
    if (a != b) {
        if (a == nullptr || b == nullptr) {
            return false;
        }
        if (_stricmp(a, b) != 0) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_BSTextureSet_CompareTextureNames

// @f4 0x1427bd080
namespace ns_BSShaderTextureSet_LoadBinary {
struct BSFixedString
{
    const char* data;
};

// The binary input of a stream.
struct StreamInput
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

// src: RTTI
class NiStream
{
public:
    void LoadCStringAsFixedString(BSFixedString* string); // reads a string

    uint8_t                unk000[0x398];
    StreamInput* input; // 0x398
};

// src: RTTI
class BSShaderTextureSet
{
public:
    void LoadBinary(NiStream* stream);

    uint8_t                 unk00[0x10];
    BSFixedString textures[1]; // 0x10
};

void NiObject_LoadBinary(BSShaderTextureSet* object, NiStream* stream); // base class load

// Loads the texture paths: a count, then one string per texture.
void BSShaderTextureSet::LoadBinary(NiStream* stream)
{
    NiObject_LoadBinary(this, stream);
    StreamInput* in = stream->input;
    int32_t count = 0;
    in->position += in->Read(&count, 4);
    for (int32_t i = 0; i < count; ++i)
    {
        stream->LoadCStringAsFixedString(&textures[i]);
    }
}
}   // namespace ns_BSShaderTextureSet_LoadBinary

// @f4 0x1427bd110
namespace ns_BSShaderTextureSet_LinkObject {
void NiObject_LinkObject();

void BSShaderTextureSet_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_BSShaderTextureSet_LinkObject

// @f4 0x1427bd120
namespace ns_BSShaderTextureSet_RegisterStreamables {
void NiObject_RegisterStreamables();

void BSShaderTextureSet_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_BSShaderTextureSet_RegisterStreamables

// @f4 0x1427bd130
namespace ns_BSShaderTextureSet_SaveBinary {
// src: modding community (NiBinaryStream: Write is slot 6, the count so far at +8)
class TextureSetBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05();
    virtual size_t Write(const void* buffer, size_t bytes);   // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its output stream at +0x3A0)
struct TextureSetStream {
    uint8_t unk000[0x3a0];
    TextureSetBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void TextureSetSaveBinary(TextureSetStream& stream, const T& value)
{
    TextureSetBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSShaderTextureSet@@); the fields this function saves
struct BSShaderTextureSetView {
    uint8_t unk00[0x10];
    uint8_t textures[10][8];   // 10 (ten BSFixedString paths)
};

void NiObject_SaveBinary(BSShaderTextureSetView* set, TextureSetStream& stream);   // NiObject::SaveBinary
const char* BSFixedString_QString(const void* path);                                // BSFixedString::c_str
void NiStream_SaveCString(TextureSetStream& stream, const char* text);             // NiStream::SaveCString

// src: RTTI (slot 30 of BSShaderTextureSet's vtable) and Gamebryo (SaveBinary): the base object, the texture count
// (10), then each texture path.
void SaveBinary(BSShaderTextureSetView* set, TextureSetStream& stream)
{
    NiObject_SaveBinary(set, stream);
    uint32_t count = 10;
    TextureSetSaveBinary(stream, count);
    for (uint32_t i = 0; i < 10; ++i) {
        NiStream_SaveCString(stream, BSFixedString_QString(set->textures[i]));
    }
}
}   // namespace ns_BSShaderTextureSet_SaveBinary

// @f4 0x1427bd1c0
namespace ns_BSShaderTextureSet_IsEqual {
class BSShaderTextureSet;

bool BSShaderTextureSet_IsEqual(const BSShaderTextureSet*)
{
    return false;
}
}   // namespace ns_BSShaderTextureSet_IsEqual

// @f4 0x1427bd2b0
namespace ns_BSShaderTextureSet_GetTextureFilenameFS {
// Pooled string handle (one pointer).
struct TexturePath {
    const char* data;
};

// Texture set of a shader property: reference-counted object with one path per texture slot.  src: RTTI
class BSShaderTextureSet {
public:
    TexturePath* GetTextureFilenameFS(int texture);

    const void* const* vtable;
    uint32_t refCount;
    TexturePath textures[10];
};

// Returns the path stored for a texture slot.
TexturePath* BSShaderTextureSet::GetTextureFilenameFS(int texture)
{
    return &textures[texture];
}
}   // namespace ns_BSShaderTextureSet_GetTextureFilenameFS

// @f4 0x1427bd2d0
namespace ns_BSShaderTextureSet_GetTextureFilename {
struct Object {
    char pad00[0x10];
    char entries[1][8];  // 10
};
void BSFixedString_QString(void* entry);

// Calls BSFixedString_QString on 8-byte entry index of the array at +0x10.
void BSShaderTextureSet_GetTextureFilename(Object* object, int32_t index)
{
    BSFixedString_QString(object->entries[index]);
}
}   // namespace ns_BSShaderTextureSet_GetTextureFilename

// @f4 0x1427bd2f0
namespace ns_BSShaderTextureSet_GetTexture {
// src: PDB 1.10.155 (NiPointer: the member m_pObject and the member Acquire; the constructors, assignment and destructor are the library's usual bodies)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            T* pkPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pkPrevious)
                pkPrevious->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }

    T* m_pObject;
};

// src: RTTI (NiObject)
class NiObject : public NiRefObject {
};
class NiGeometry : public NiObject {
};
class BSTriShape : public NiObject {
};

// src: RTTI (NiTNewInterface)
template <class T>
class NiTNewInterface {
};

// src: RTTI (NiTexture)
class NiTexture : public NiObject {
};

// src: PDB 1.10.155 (BSShaderProperty::TextureTypeEnum)
class BSShaderProperty {
public:
    enum TextureTypeEnum { TEXTYPE_DIFFUSE = 0, TEXTYPE_NORMAL = 1, TEXTYPE_GLOW = 2, TEXTYPE_HEIGHT = 3, TEXTYPE_ENV = 4 };
};

// src: PDB 1.10.155 (BSShaderTextureSet: size 0x60, GetTextureFilename at vtable offset 0x148, GetTexture at 0x158; the texture-name array at +0x10 is left as a gap)
class BSShaderTextureSet : public NiObject {
public:
    virtual ~BSShaderTextureSet();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum aiType) const;
    virtual void unknown150();
    virtual void GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const;

    unsigned char unknownData010[0x50];
};

// src: PDB 1.10.155 (BSShaderManager::GetTexture, static: const char*, bool, NiPointer<NiTexture>&, bool, bool, bool)
class BSShaderManager {
public:
    static void GetTexture(const char*, bool, NiPointer<NiTexture>&, bool, bool, bool);
};

extern __declspec(thread) bool bAllowDegrade;
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;

// src: PC_PDB_2019 0x1427bd2f0
void BSShaderTextureSet::GetTexture(BSShaderProperty::TextureTypeEnum aiType, NiPointer<NiTexture>& aspTexture, bool abSRGB) const
{
    const char* pcName = GetTextureFilename(aiType);
    if (pcName && *pcName) {
        BSShaderManager::GetTexture(pcName, true, aspTexture, aiType == BSShaderProperty::TEXTYPE_ENV, abSRGB, bAllowDegrade);
        return;
    }
    aspTexture = abSRGB ? BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject : BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
}
}   // namespace ns_BSShaderTextureSet_GetTexture

// @f4 0x1427bd3c0
namespace ns_BSShaderTextureSet_SetTextureFilename {
struct FixedTexturePath
{
    const char* text;
};

struct ShaderTextureSet
{
    void* dispatch;
    uint64_t referenceState;
    FixedTexturePath paths[8];

    void BSShaderTextureSet_SetTextureFilename(int32_t slot, const char* path);
};

extern FixedTexturePath BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(FixedTexturePath* path, const char* text);
void BSFixedString_operator_shl(FixedTexturePath* path, const char* text);
void BSFixedString_operator_assign(FixedTexturePath* path, const FixedTexturePath* source);
void atexit_BSFixedString_QEmptyString_empty();
void atexit_atonexit(void (*cleanup)());

void ShaderTextureSet::BSShaderTextureSet_SetTextureFilename(int32_t slot, const char* path)
{
    if (path && *path)
        return BSFixedString_operator_shl(&paths[slot], path);

    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_operator_assign(&paths[slot], &BSFixedString_QEmptyString_empty);
}
}   // namespace ns_BSShaderTextureSet_SetTextureFilename

// @f4 0x1427bd450
namespace ns_BSShaderTextureSet_CopyTextureFileNames {
// Refcounted slot assignment: *dst = *src (src: callee at 0x141b41ed0).
void BSFixedString_operator_assign(void** dst, void** src);

struct TargetData {
    uint64_t m_header[2];
    void* m_slots[10];
};

void BSShaderTextureSet_CopyTextureFileNames(TargetData* self, TargetData* other)
{
    for (int i = 0; i < 10; ++i) {
        BSFixedString_operator_assign(&self->m_slots[i], &other->m_slots[i]);
    }
}
}   // namespace ns_BSShaderTextureSet_CopyTextureFileNames

// @f4 0x1427bd4a0
namespace ns_BSShaderTextureSet_SetAllowDegradeOverride {
// The thread-local byte written by the setter.  src: reasoned name
extern "C" __declspec(thread) uint8_t bAllowDegrade;

// Stores the flag in this thread's slot.  src: reasoned name
void ThreadFlag_Set(uint8_t value)
{
    bAllowDegrade = value;
}
}   // namespace ns_BSShaderTextureSet_SetAllowDegradeOverride

// @f4 0x1427bd4d0
namespace ns_CreateNS_BSShaderTextureSet_Create {
void BSShaderTextureSet_CreateObject();

void CreateNS_BSShaderTextureSet_Create(void)
{
    BSShaderTextureSet_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSShaderTextureSet_Create

// @f4 0x1427bd4e0
namespace ns_BSShaderTextureSet_lambda_5536399b_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSShaderTextureSet_lambda_5536399b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BSShaderTextureSet_lambda_5536399b_ctor

// @f4 0x1427bd4f0
namespace ns_BSShaderTextureSet_lambda_5536399b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderTextureSet_lambda_5536399b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BSShaderTextureSet_lambda_5536399b_operator_call

// @f4 0x1427bd580
namespace ns_BSShaderTextureSet_lambda_1db17da3_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderTextureSet_lambda_1db17da3_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_BSShaderTextureSet_lambda_1db17da3_operator_call

// @f4 0x1427bd5a0
namespace ns_BSShaderTextureSet_lambda_1db17da3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderTextureSet_lambda_1db17da3_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSShaderTextureSet_lambda_1db17da3_helper_func_cdecl

// @f4 0x1427bd5d0
namespace ns_NiBinaryStreamSave_BSShaderProperty_TextureTypeEnum {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI
class BSShaderProperty {
public:
    // src: modding community (Buffout 4 PDB)
    enum TextureTypeEnum {
    };
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<BSShaderProperty::TextureTypeEnum>(NiBinaryStream& stream, BSShaderProperty::TextureTypeEnum* values, uint32_t count)
{
    uint32_t elementSize = sizeof(BSShaderProperty::TextureTypeEnum);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_BSShaderProperty_TextureTypeEnum

// @f4 0x1427bd600
namespace ns_NiStreamSaveBinary_BSShaderProperty_TextureTypeEnum {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveBinary_BSShaderProperty_TextureTypeEnum(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_BSShaderProperty_TextureTypeEnum(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace ns_NiStreamSaveBinary_BSShaderProperty_TextureTypeEnum

// @f4 0x142b49ba0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet

// @f4 0x142b49bb0
namespace ns_init_BSShaderTextureSet_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderTextureSet_ms_RTTI;
extern TypeInfo BSTextureSet_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderTextureSet type by name.  src: STRING "BSShaderTextureSet"
void init_BSShaderTextureSet_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderTextureSet_ms_RTTI, "BSShaderTextureSet", &BSTextureSet_ms_RTTI);
}
}   // namespace ns_init_BSShaderTextureSet_ms_RTTI

// @f4 0x142b49bd0
namespace ns_init_BSTextureSet_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTextureSet_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTextureSet type by name.  src: STRING "BSTextureSet"
void init_BSTextureSet_ms_RTTI()
{
    NiRTTI_ctor(&BSTextureSet_ms_RTTI, "BSTextureSet", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSTextureSet_ms_RTTI

// @f4 0x142c07fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderTextureSet
