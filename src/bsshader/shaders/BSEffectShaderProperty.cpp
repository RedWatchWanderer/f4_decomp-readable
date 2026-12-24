// Functions of bsshader/shaders/BSEffectShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x1427ca350
namespace ns_BSEffectShaderProperty_CreateClone {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Property;

Property* BSEffectShaderProperty_ctor(void* memory) throw();
void BSShaderProperty_CopyMembers(Property* self, Property* copy, void* arg) throw();

Property* BSEffectShaderProperty_CreateClone(Property* self, void* arg)
{
    ScopedMemoryContext scope(0x1c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x88, 0, false);
    Property* copy = memory ? BSEffectShaderProperty_ctor(memory) : 0;
    {
        ScopedMemoryContext inner(0x1c);
        BSShaderProperty_CopyMembers(self, copy, arg);
    }
    return copy;
}
}   // namespace ns_BSEffectShaderProperty_CreateClone

// @f4 0x1427ca420
namespace ns_BSEffectShaderProperty_CopyMembers {
struct SceneObject;
struct CloneContext;
extern __declspec(thread) int32_t etMemContextS_2;

void BSShaderProperty_CopyMembers(const SceneObject* source, SceneObject* destination, CloneContext* context);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

void BSEffectShaderProperty_CopyMembers(const SceneObject* source, SceneObject* destination, CloneContext* context)
{
    AllocationContextScope scope;
    scope.Enter(0x1c);
    BSShaderProperty_CopyMembers(source, destination, context);
    scope.Leave();
}
}   // namespace ns_BSEffectShaderProperty_CopyMembers

// @f4 0x1427ca470
namespace ns_BSEffectShaderProperty_LoadBinary {
struct Object;

struct Object2 {
    void* unk00;
};

struct Object3 {
    float red;
    float green;
    float blue;
    float alpha;
};

struct StreamReader {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* dst, uint32_t size);
    uint64_t position;
};

struct Object4 {
    uint8_t unk00[8];
    uint32_t version;
    uint8_t unk0c[0x38c];
    StreamReader* reader;

    void Read(void* dst, uint32_t size) {
        StreamReader* streamReader = reader;
        uint64_t count = streamReader->unk28(dst, size);
        streamReader->position += count;
    }
};

struct Material {
    uint8_t unk00[0x38];
    uint8_t unk38[0x10];
    Object3 color;
    uint8_t unk58[0x28];
    uint32_t unk80;
    uint32_t unk84;
    Object2 unk88;
    Object2 unk90;
    Object2 unk98;
    Object2 unkA0;
    Object2 unkA8;
    float unkB0;
    uint8_t unkB4;
    uint8_t unkB5;
    uint8_t unkB6;
};

struct Property {
    uint8_t unk00[0x58];
    Material* material;
};

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern Object2 BSFixedString_QEmptyString_empty;
extern int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern uint64_t atexit_BSFixedString_QEmptyString_empty;

Object* MemoryManager_GetThreadScrapHeap(uint64_t* manager);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* ScrapHeap_Allocate_u_int64_u_int64(Object* heap, uint64_t size, uint64_t alignment);
Material* BSEffectShaderMaterial_ctor(void* memory);
void BSShaderProperty_SetMaterial(Property* property, void* material, bool flag);
void BSShaderProperty_LoadBinary_NiStream_BSShaderMaterial(Property* property, Object4* stream, Material* material);
void NiStream_LoadCStringAsFixedString(Object4* stream, Object2* str);
void NiColorA_LoadBinary_NiStream(Object3* color, Object4* stream);
Object2& BSFixedString_operator_assign_BSFixedString(Object2* dest, const Object2& src);
void BSFixedString_ctor_char(Object2* self, const char* text);
void atexit_atonexit(void* target);
}

static inline void EnsureEmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
}

void BSEffectShaderProperty_LoadBinary(Property* property, Object4& stream)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Object* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* memory = ScrapHeap_Allocate_u_int64_u_int64(heap, 0xb8, 8);
    Material* material = memory ? BSEffectShaderMaterial_ctor(memory) : 0;

    BSShaderProperty_SetMaterial(property, 0, false);
    property->material = material;
    BSShaderProperty_LoadBinary_NiStream_BSShaderMaterial(property, &stream, material);

    NiStream_LoadCStringAsFixedString(&stream, &material->unk88);

    uint32_t colorBits;
    stream.Read(&colorBits, 4);
    material->unkB4 = static_cast<uint8_t>(colorBits);
    uint8_t green = static_cast<uint8_t>(colorBits >> 8);
    if (green != 0)
        material->unkB5 = green;
    material->unkB6 = static_cast<uint8_t>(colorBits >> 16);

    stream.Read(&material->unk38, 0x10);
    NiColorA_LoadBinary_NiStream(&material->color, &stream);

    stream.Read(&material->unk84, 4);
    stream.Read(&material->unk80, 4);
    NiStream_LoadCStringAsFixedString(&stream, &material->unk90);

    if (stream.version >= 0x6c)
    {
        NiStream_LoadCStringAsFixedString(&stream, &material->unk98);
        NiStream_LoadCStringAsFixedString(&stream, &material->unkA8);
    }
    else
    {
        EnsureEmptyString();
        BSFixedString_operator_assign_BSFixedString(&material->unk98, BSFixedString_QEmptyString_empty);
        EnsureEmptyString();
        BSFixedString_operator_assign_BSFixedString(&material->unkA8, BSFixedString_QEmptyString_empty);
    }

    if (stream.version >= 0x6e)
    {
        NiStream_LoadCStringAsFixedString(&stream, &material->unkA0);
        stream.Read(&material->unkB0, 4);
    }
    else
    {
        EnsureEmptyString();
        BSFixedString_operator_assign_BSFixedString(&material->unkA0, BSFixedString_QEmptyString_empty);
        material->unkB0 = 1.0f;
    }
}
}   // namespace ns_BSEffectShaderProperty_LoadBinary

// @f4 0x1427ca730
namespace ns_BSEffectShaderProperty_LinkObject {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// Brings the memory manager up and returns blocks to its scrap heap.
// src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);

// Refreshes the property, rebuilds its render material and configures the new
// material.  src: reasoned name
extern "C" void BSShaderProperty_LinkObject(void* self);
extern "C" void BSShaderProperty_SetMaterial(void* self, void* material, bool flag);
extern "C" int BSFixedString_QLength(void* value);
extern "C" void BSEffectShaderMaterial_LoadTextures(void* material, bool flag);

class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves the material blocks.
// src: symbol (?GetThreadScrapHeap@MemoryManager@@QEAAPEAVScrapHeap@@XZ)
typedef class
{
public:
    ScrapHeap* GetThreadScrapHeap();
} MemoryManager;

struct Material;

// The property that owns the render material.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0x10];
    void* m_pValue;        // 0x10
    uint8_t m_auGap18[0x40];
    Material* m_pMaterial; // 0x58
};

// The render state the caller passes in.  src: reasoned name
struct RenderState
{
    uint8_t m_auGap000[0x3d6];
    uint8_t m_uiFlags;     // 0x3d6
};

struct Material
{
    virtual ~Material();
};

// src: reasoned name — rebuilds the property's material and sets it up.
void BSEffectShaderProperty_LinkObject(Owner* self, RenderState* state)
{
    BSShaderProperty_LinkObject(self);

    Material* material = self->m_pMaterial;
    self->m_pMaterial = NULL;
    BSShaderProperty_SetMaterial(self, material, false);

    if (material != NULL)
    {
        material->~Material();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(((MemoryManager*)MemoryManager_Instance_cbuffer)->GetThreadScrapHeap(), material);
    }

    Material* created = self->m_pMaterial;
    if (created != NULL)
    {
        bool alternate = (state->m_uiFlags & 1) != 0;
        BSEffectShaderMaterial_LoadTextures(created, (BSFixedString_QLength(&self->m_pValue) == 0) & alternate);
    }
}
}   // namespace ns_BSEffectShaderProperty_LinkObject

// @f4 0x1427ca800
namespace ns_BSEffectShaderProperty_RegisterStreamables {
void BSShaderProperty_RegisterStreamables();

void BSEffectShaderProperty_RegisterStreamables(void)
{
    BSShaderProperty_RegisterStreamables();
    return;
}
}   // namespace ns_BSEffectShaderProperty_RegisterStreamables

// @f4 0x1427ca810
namespace ns_BSEffectShaderProperty_SaveBinary {
struct Object
{
    const char* text;
};

struct Color
{
    float red;
    float green;
    float blue;
};

struct Writer
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual uint64_t unk30(const void* data, uint32_t size) = 0;

    uint64_t position;
};

struct Stream
{
    uint8_t unk00[0x3a0];
    Writer* writer;
};

struct EffectData
{
    uint8_t unk00[0x38];
    uint8_t unk38[0x10];
    Color unk48;
    uint8_t unk54[0x2c];
    float unk80;
    float unk84;
    Object unk88;
    Object unk90;
    Object unk98;
    Object unkA0;
    Object unkA8;
    uint32_t unkB0;
    uint8_t unkB4;
    uint8_t unkB5;
    uint8_t unkB6;
};

struct EffectShader
{
    uint8_t unk00[0x58];
    EffectData* data;
};

void BSShaderProperty_SaveBinary(EffectShader* self, Stream* stream);
const char* BSFixedString_QString(const Object* text);
void NiStream_SaveCString(Stream* stream, const char* text);
void NiColorA_SaveBinary_NiStream(Color* color, Stream* stream);

static inline void SaveString(Object* text, Stream* stream)
{
    NiStream_SaveCString(stream, BSFixedString_QString(text));
}

static inline void WriteRaw(Writer* writer, void* data, uint32_t size)
{
    writer->position += writer->unk30(data, size);
}

static inline void WriteFloat(Writer* writer, float value)
{
    WriteRaw(writer, &value, 4);
}

void BSEffectShaderProperty_SaveBinary(EffectShader* self, Stream* stream)
{
    BSShaderProperty_SaveBinary(self, stream);

    EffectData* data = self->data;
    SaveString(&data->unk88, stream);

    EffectData* packedData = self->data;
    uint32_t color = ((packedData->unkB5 | uint32_t(packedData->unkB6) << 8) << 8) | packedData->unkB4;
    WriteRaw(stream->writer, &color, 4);

    WriteRaw(stream->writer, &self->data->unk38, 0x10);

    NiColorA_SaveBinary_NiStream(&self->data->unk48, stream);

    WriteFloat(stream->writer, self->data->unk84);
    WriteFloat(stream->writer, self->data->unk80);

    SaveString(&self->data->unk90, stream);
    SaveString(&self->data->unk98, stream);
    SaveString(&self->data->unkA8, stream);
    SaveString(&self->data->unkA0, stream);

    WriteRaw(stream->writer, &self->data->unkB0, 4);
}
}   // namespace ns_BSEffectShaderProperty_SaveBinary

// @f4 0x1427ca9d0
namespace ns_BSEffectShaderProperty_IsEqual {
void BSShaderProperty_IsEqual();

void BSEffectShaderProperty_IsEqual(void)
{
    BSShaderProperty_IsEqual();
    return;
}
}   // namespace ns_BSEffectShaderProperty_IsEqual

// @f4 0x1427ca9e0
namespace ns_BSEffectShaderProperty_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSEffectShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }

    ~AutoTag()
    {
        etMemContextS_2 = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0x88-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0x88, 0, false);
    if (obj) {
        return BSEffectShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace ns_BSEffectShaderProperty_CreateObject

// @f4 0x1427caa70
namespace ns_BSEffectShaderProperty_PostLinkObject {
struct BSEffectShaderProperty;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS_2;
void BSShaderProperty_PostLinkObject(BSEffectShaderProperty* property, NiStream* stream) throw();

void BSEffectShaderProperty_PostLinkObject(BSEffectShaderProperty* property, NiStream* stream) {
    const unsigned int kShaderPropertyContext = 0x1C;
    const unsigned int previousContext = etMemContextS_2;
    etMemContextS_2 = kShaderPropertyContext;
    BSShaderProperty_PostLinkObject(property, stream);
    etMemContextS_2 = previousContext;
}
}   // namespace ns_BSEffectShaderProperty_PostLinkObject

// @f4 0x1427caac0
namespace ns_BSEffectShaderProperty_ctor {
extern "C" void BSShaderProperty_ctor(void* self);
extern "C" void BSShaderProperty_SetMaterial(void* self, void* arg, uint32_t flags);
extern "C" void BSShaderProperty_SetFlag(void* self, int index, bool flag);
extern "C" void* BSEffectShaderProperty_vftable;
extern "C" void* BSEffectShaderMaterial_pEffectDefault;

struct BSEffectShaderProperty {
    void* vtable;
    uint8_t unk08[0x68];
    void* unk70;
    void* unk78;
};

extern "C" BSEffectShaderProperty* BSEffectShaderProperty_ctor(BSEffectShaderProperty* self)
{
    BSShaderProperty_ctor(self);
    self->vtable = &BSEffectShaderProperty_vftable;
    self->unk70 = nullptr;
    self->unk78 = nullptr;
    BSShaderProperty_SetMaterial(self, BSEffectShaderMaterial_pEffectDefault, 0);
    BSShaderProperty_SetFlag(self, 0x1f, true);
    BSShaderProperty_SetFlag(self, 0x20, true);
    return self;
}
}   // namespace ns_BSEffectShaderProperty_ctor

// @f4 0x1427cab50
namespace ns_BSEffectShaderProperty_QShader {
class BSEffectShaderProperty;

int BSEffectShaderProperty_QShader(const BSEffectShaderProperty*)
{
    return 0;
}
}   // namespace ns_BSEffectShaderProperty_QShader

// @f4 0x1427cab60
namespace ns_BSEffectShaderProperty_SetupGeometry {
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned category) : previous(etMemContextS_2) { etMemContextS_2 = category; }
    void restore() const { etMemContextS_2 = previous; }
};

struct Texture;
struct TextureMethods {
    void* destructor;
    void (*deleteThis)(Texture*);
};
struct Texture {
    TextureMethods* methods;
    long references;
};

struct TextureRef {
    Texture* value;

    void operator=(const TextureRef& other) {
        Texture* previous = value;
        Texture* replacement = other.value;
        if (previous != replacement) {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            value = replacement;
            if (previous) {
                long remaining = _InterlockedDecrement(&previous->references);
                if (remaining == 0)
                    previous->methods->deleteThis(previous);
            }
        }
    }
};

extern TextureRef BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject, BSGraphics_gState_pDefaultTextureBlack_m_pObject, BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject, BSGraphics_gState_pDefaultTextureNormalMap_m_pObject, BSGraphics_gState_pDefaultTextureWhite_m_pObject;
struct TextureName { const char* text; };
extern unsigned BSFixedString_QLength(const TextureName*);

struct EffectMaterial {
    char surfaceParameters[0x58];
    TextureRef textures[6];
    TextureName names[5];
    char textureSettings[5];
    unsigned char lightingInfluence;
};

struct SceneObject;
struct SceneMethods {
    void* baseMethods[6];
    void* (*asFadeNode)(SceneObject*);
    void* objectMethods[10];
    void* (*asParticlesGeometry)(SceneObject*);
};
struct SceneObject {
    SceneMethods* methods;
    char objectData[0x20];
    SceneObject* parent;
    char transform[0xd8];
    uint64_t flags;
    bool isFadeBoundary() const { return ((flags >> 14) & 1) != 0; }
};

struct Geometry : SceneObject {
    char geometryData[0x40];
    uint64_t geometryFlags;
    unsigned attributeOffset(unsigned index) const {
        return static_cast<unsigned>((geometryFlags >> (4 * index + 2)) & 0x3c);
    }
};

struct BSEffectShaderProperty {
    char propertyData[0x30];
    uint64_t flags;
    char renderData[0x20];
    EffectMaterial* material;
};
extern void BSShaderProperty_SetFlag(BSEffectShaderProperty*, unsigned, bool);

bool BSEffectShaderProperty_SetupGeometry(BSEffectShaderProperty* property, Geometry* geometry) {
    MemoryContext context(28);
    // The vertex-color attribute is present when its offset is nonzero.
    BSShaderProperty_SetFlag(property, 37, geometry->attributeOffset(5) != 0);
    if ((property->flags & (uint64_t(1) << 62)) > 0 &&
        !(property->material->lightingInfluence * (1.0f / 255.0f) > 0.0f))
        BSShaderProperty_SetFlag(property, 62, false);

    for (SceneObject* node = geometry; node->parent; node = node->parent) {
        if (node->isFadeBoundary() && node->methods->asFadeNode(node))
            break;
    }
    if ((property->flags & 128) > 0 && geometry->methods->asParticlesGeometry(geometry))
        BSShaderProperty_SetFlag(property, 7, false);

    if (BSFixedString_QLength(&property->material->names[0]) && !property->material->textures[0].value)
        property->material->textures[0] = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
    if (BSFixedString_QLength(&property->material->names[1]) && !property->material->textures[1].value)
        property->material->textures[1] = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
    if (BSFixedString_QLength(&property->material->names[2]) && !property->material->textures[2].value)
        property->material->textures[2] = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
    if (BSFixedString_QLength(&property->material->names[4]) && !property->material->textures[4].value)
        property->material->textures[4] = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    if (BSFixedString_QLength(&property->material->names[3]) && !property->material->textures[3].value)
        property->material->textures[3] = BSGraphics_gState_pDefaultTextureWhite_m_pObject;
    context.restore();
    return true;
}
}   // namespace ns_BSEffectShaderProperty_SetupGeometry

// @f4 0x1427cb450
namespace ns_BSEffectShaderProperty_CreateVatsMaskRenderPass {
// src: PC_PDB_2019 0x1427cb450

struct BSFixedString
{
    const char* data;
};
struct BSEffectShaderData
{
    uint8_t unk00[0x58];
    void* link;
    uint8_t unk60[0x28];
    BSFixedString textureName;
};
struct BSShaderProperty
{
    uint8_t unk00[0x28];
    float alpha;
    uint64_t flags;
    uint8_t unk38[0x20];
    BSEffectShaderData* data;
};
class BSGeometry
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void* unk88();
};
struct BSGeometryTypeView
{
    virtual void unk00();
    virtual void unk08();
    virtual void* type();
};

class BSRenderPass;

extern uint8_t BSStripParticleSystem_ms_RTTI;
extern void* BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern void* BSUtilityShader_pInstance;

extern "C" uint32_t BSFixedString_QLength(BSFixedString* str);
extern "C" void* BSRenderPass_operator_new(uint64_t size);
extern "C" void* BSRenderPass_ctor_BSShader_BSShaderProperty_BSGeometry_u_int_u_char_BSLight(void* pass, void* shader, void* property, void* geometry, uint32_t flags, uint8_t param, void** lights);

class BSEffectShaderProperty
{
public:
    // src: PC_PDB_2019 0x1427cb450
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry* geometry);
};

BSRenderPass* BSEffectShaderProperty::CreateVatsMaskRenderPass(BSGeometry* geometry)
{
    BSShaderProperty* property = (BSShaderProperty*)this;
    bool highFlag = (property->flags & 0x2000000000ULL) > 0;
    bool linked = BSFixedString_QLength(&property->data->textureName) != 0
        || (property->data->link != 0 && property->data->link != BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
    bool lowFlag = (property->flags & 2) > 0;

    bool differentType;
    if (geometry != 0 && geometry->unk88() != 0 && geometry->unk10() != &BSStripParticleSystem_ms_RTTI)
        differentType = true;
    else
        differentType = false;

    bool isTagType;
    if (geometry == 0)
        isTagType = false;
    else
        isTagType = ((BSGeometryTypeView*)geometry)->type() == &BSStripParticleSystem_ms_RTTI;

    if (differentType || isTagType || property->alpha <= 0.0f)
        return 0;

    uint32_t flags = 0x1000000;
    if (highFlag)
        flags = 0x1000001;
    if (linked)
        flags |= 2;
    if (lowFlag)
        flags |= 4;

    void* allocated = BSRenderPass_operator_new(0x58);
    void* result;
    if (allocated != 0)
    {
        result = BSRenderPass_ctor_BSShader_BSShaderProperty_BSGeometry_u_int_u_char_BSLight(allocated, BSUtilityShader_pInstance, property, geometry, flags | 8, 0, 0);
    }
    else
    {
        result = 0;
    }
    return (BSRenderPass*)result;
}
}   // namespace ns_BSEffectShaderProperty_CreateVatsMaskRenderPass

// @f4 0x1427cb710
namespace ns_BSEffectShaderProperty_ForEachTexture {
// Sink object whose second virtual slot receives one effect value.  src: vtable
struct EffectValueSink {
    virtual void firstSlot() = 0;
    virtual int consume(uint64_t value) = 0;
};

// Block of effect values carried by the shader property.  src: RTTI
struct EffectShaderData {
    char padding[0x58];
    uint64_t values[5];
};

// BSEffectShaderProperty, virtual function slot 53.  src: RTTI
struct EffectShaderProperty {
    char padding[0x58];
    EffectShaderData* data;
};

int BSEffectShaderProperty_ForEachTexture(EffectShaderProperty* property, EffectValueSink* sink) {
    uint64_t firstValue = property->data->values[0];
    int changed = sink->consume(firstValue);
    if (changed == 1) {
        sink->consume(property->data->values[1]);
        sink->consume(property->data->values[2]);
        sink->consume(property->data->values[3]);
        sink->consume(property->data->values[4]);
    }
    return changed;
}
}   // namespace ns_BSEffectShaderProperty_ForEachTexture

// @f4 0x1427cb7a0
namespace ns_BSEffectShaderProperty_LoadTextures {
struct Part;
void BSEffectShaderMaterial_LoadTextures(Part* part);

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void BSEffectShaderProperty_LoadTextures();
};

// Hands the part on when there is one.
void Owner::BSEffectShaderProperty_LoadTextures()
{
    if (part)
        BSEffectShaderMaterial_LoadTextures(part);
}
}   // namespace ns_BSEffectShaderProperty_LoadTextures

// @f4 0x1427cb7c0
namespace ns_BSEffectShaderProperty_SetBaseColorRecurse {
// Second argument points at an 8-byte value the callee reads.
void BSVisit_TraverseScenegraphAVObjects_DoSetColor(void* owner, void* value);

void BSEffectShaderProperty_SetBaseColorRecurse(void* owner, void* value)
{
    void* saved = value;
    BSVisit_TraverseScenegraphAVObjects_DoSetColor(owner, &saved);
}
}   // namespace ns_BSEffectShaderProperty_SetBaseColorRecurse

// @f4 0x1427cb7e0
namespace ns_BSEffectShaderProperty_SetBaseColorAlphaRecurse {
extern "C" void BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha(void* self, float* vec);

extern "C" void BSEffectShaderProperty_SetBaseColorAlphaRecurse(void* self, float val)
{
    float vec[1];
    vec[0] = val;
    BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha(self, vec);
}
}   // namespace ns_BSEffectShaderProperty_SetBaseColorAlphaRecurse

// @f4 0x1427cb800
namespace ns_BSEffectShaderProperty_DetermineTechniqueID {
struct EffectTexture;
struct TextureNameEntry;
struct TextureName {
  const TextureNameEntry *entry;
};
extern unsigned BSFixedString_QLength(const TextureName *);
extern EffectTexture *BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
struct EffectMaterial {
  char baseMaterial[0x58];
  EffectTexture *baseTexture;
  char textureState[0x28];
  TextureName baseTextureName, paletteTextureName, normalTextureName,
      environmentTextureName, maskTextureName;
};
struct EffectController {
  char state[0x18];
  unsigned short type;
};
struct BSEffectShaderProperty {
  char property[0x30];
  unsigned __int64 flags;
  char shaderData[0x20];
  EffectMaterial *material;
  char effectData[0x10];
  EffectController *controller;
  bool has(unsigned bit) const { return (flags & (1ull << bit)) > 0; }
};
struct EffectType;
extern const EffectType BSStripParticleSystem_ms_RTTI; // RTTI for BSStripParticleSystem.
struct EffectParticleData {
  char layout[0x78];
  unsigned count;
};
struct EffectParticles;
struct EffectGeometry {
  virtual ~EffectGeometry();
  virtual void DeleteThis();
  virtual const EffectType *GetRTTI() const;
  virtual void *AsNode() const;
  virtual void *AsNode();
  virtual void *AsSwitchNode();
  virtual void *AsFadeNode();
  virtual void *AsMultiBoundNode();
  virtual void *AsGeometry();
  virtual void *AsTriStrips();
  virtual void *AsTriShape();
  virtual void *AsDynamicTriShape();
  virtual void *AsSegmentedTriShape();
  virtual void *AsSubIndexTriShape();
  virtual void *AsNiGeometry();
  virtual void *AsNiTriBasedGeom();
  virtual void *AsNiTriShape();
  virtual EffectParticles *AsParticles();
  char sceneData[0x158];
};
struct EffectParticles : EffectGeometry {
  EffectParticleData *particleData;
};
struct EffectAlpha {
  enum BlendFunction {
    One = 0,
    SourceColor = 2,
    DestinationColor = 4,
    InverseSourceAlpha = 7
  };
  char property[0x28];
  unsigned short mode;
};

unsigned BSEffectShaderProperty_DetermineTechniqueID(BSEffectShaderProperty *property,
                       EffectGeometry *geometry, EffectAlpha *alpha) {
  bool vertexColors = property->has(37);
  bool environment = property->has(7);
  bool textured = BSFixedString_QLength(&property->material->baseTextureName) ||
                  (property->material->baseTexture &&
                   property->material->baseTexture != BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
  bool skinned = property->has(1);
  bool falloff = property->has(6);
  bool rgbFalloff = property->has(8);
  bool ordinaryParticles = geometry && geometry->AsParticles() &&
                           geometry->GetRTTI() != &BSStripParticleSystem_ms_RTTI;
  bool stripParticles;
  if (!geometry)
    stripParticles = false;
  else
    stripParticles = geometry->GetRTTI() == &BSStripParticleSystem_ms_RTTI;
  bool particleTexture = false;
  bool multiply = false;
  bool multiplyInverseAlpha = false;
  bool additive = false;
  bool effectLighting = property->has(62);
  bool projectedUV = property->has(23);
  bool softEffect = property->has(30);
  bool grayscaleColor = property->has(4) &&
                        BSFixedString_QLength(&property->material->paletteTextureName);
  bool grayscaleAlpha = property->has(5) &&
                        BSFixedString_QLength(&property->material->paletteTextureName);
  bool billboard = property->has(45);
  bool screenEffect =
      (property->has(60) && !property->has(61)) || property->has(55);
  bool reflection = ordinaryParticles &&
                    BSFixedString_QLength(&property->material->maskTextureName) &&
                    BSFixedString_QLength(&property->material->environmentTextureName);
  bool eyeReflect = property->has(17);
  bool controlled = false, animated = false;
  if (property->controller) {
    if (property->controller->type == 3)
      animated = true;
    else
      controlled = true;
  }
  if (ordinaryParticles) {
    falloff = false;
    rgbFalloff = false;
  }
  if (geometry && geometry->AsParticles())
    particleTexture =
        static_cast<EffectParticles *>(geometry)->particleData->count > 0;
  if (alpha) {
    unsigned dest = (alpha->mode >> 5) & 15;
    unsigned source = (alpha->mode >> 1) & 15;
    if (dest == EffectAlpha::One)
      additive = true;
    if (source == EffectAlpha::DestinationColor &&
        dest == EffectAlpha::InverseSourceAlpha)
      multiplyInverseAlpha = true;
    else if (dest == EffectAlpha::SourceColor ||
             source == EffectAlpha::DestinationColor)
      multiply = true;
  }
  if (!textured)
    particleTexture = false;
  unsigned mask = 0;
  if (vertexColors)
    mask |= 1;
  if (textured)
    mask |= 4;
  if (particleTexture)
    mask |= 8;
  if (skinned)
    mask |= 2;
  if (falloff)
    mask |= 16;
  if (rgbFalloff)
    mask |= 1u << 21;
  if (ordinaryParticles)
    mask |= 1u << 7;
  if (stripParticles)
    mask |= 1u << 8;
  if (additive)
    mask |= 32;
  if (multiply)
    mask |= 64;
  if (multiplyInverseAlpha)
    mask |= 1u << 16;
  if (effectLighting)
    mask |= 1u << 10;
  if (projectedUV)
    mask |= 1u << 11;
  if (softEffect)
    mask |= 1u << 12;
  if (grayscaleColor)
    mask |= 1u << 13;
  if (grayscaleAlpha)
    mask |= 1u << 14;
  if (billboard)
    mask |= 1u << 18;
  if (environment)
    mask |= 1u << 19;
  if (screenEffect)
    mask |= 1u << 20;
  if (reflection)
    mask |= 1u << 22;
  if ((falloff || rgbFalloff || projectedUV || environment) && !controlled &&
      !animated)
    mask |= 1u << 23;
  if (controlled)
    mask |= 1u << 24;
  if (animated)
    mask |= 1u << 25;
  if (eyeReflect)
    mask |= 1u << 26;
  return mask;
}
}   // namespace ns_BSEffectShaderProperty_DetermineTechniqueID

// @f4 0x1427cbbf0
namespace ns_NiBinaryStreamLoad_NiColorA {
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

// class key unknown (no RTTI)
class NiColorA {
public:
    uint8_t bytes[0x10];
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

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamLoad<NiColorA>(NiBinaryStream& stream, NiColorA* values, uint32_t count)
{
    stream.Read(values, count * sizeof(NiColorA));
}
}   // namespace ns_NiBinaryStreamLoad_NiColorA

// @f4 0x1427cbc10
namespace ns_NiBinaryStreamSave_NiColorA {
class Stream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual size_t Write(const void* data, uint32_t size);  // slot 6
    size_t written;  // 08
};

// Writes count 16-byte records and adds the bytes written to the total at +8.
void NiBinaryStreamSave_NiColorA(Stream* stream, const void* data, uint32_t count)
{
    stream->written += stream->Write(data, count << 4);
}
}   // namespace ns_NiBinaryStreamSave_NiColorA

// @f4 0x1427cbc30
namespace ns_NiStreamLoadBinary_NiColorA {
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

// class key unknown (no RTTI)
class NiColorA {
public:
    uint8_t bytes[0x10];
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

// Reads one value from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<NiColorA>(NiStream& stream, NiColorA& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}
}   // namespace ns_NiStreamLoadBinary_NiColorA

// @f4 0x1427cbc60
namespace ns_NiStreamSaveBinary_NiColorA {
// Binary output with a running byte position.
struct NiBinaryWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t position;  // 0x08
};

// Stream that objects save themselves into.
struct NiStream
{
    uint8_t pad000[0x3a0];
    NiBinaryWriter* writer;  // 0x3a0
};

// Four-float colour.
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// Writes the colour's 16 bytes to the stream.
void NiStreamSaveBinary_NiColorA(NiStream& stream, const NiColorA& color)
{
    NiBinaryWriter* writer = stream.writer;
    writer->position += writer->Write(&color, sizeof(NiColorA));
}
}   // namespace ns_NiStreamSaveBinary_NiColorA

// @f4 0x1427cbc90
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoSetColor {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int DoSetColor_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoSetColor(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoSetColor_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoSetColor(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoSetColor

// @f4 0x1427cbd60
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int DoSetColorAlpha_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = DoSetColorAlpha_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoSetColorAlpha

// @f4 0x1427cbe60
namespace ns_DoSetColor_operator_call {
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSShaderProperty_SetMaterial(uint64_t, uint64_t, uint8_t);

extern unsigned char BSEffectShaderProperty_ms_RTTI[];

uint32_t DoSetColor_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult221 = reinterpret_cast<DispatchInterface_16*>(arg2)->Invoke();
    if (!(callResult221 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301);
            const uint64_t callResult451 = reinterpret_cast<DispatchInterface_2d*>(value301)->Invoke();
            if (!(callResult451 != reinterpret_cast<uintptr_t>(BSEffectShaderProperty_ms_RTTI))) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
                if (!(value601 == 0)) {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(value721 + 0x30);
                    if (!(value761 != 0)) {
                        BSShaderProperty_SetMaterial(value601, value721, 1);
                    }
                    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1);
                    const uint64_t value961 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value1001 = *reinterpret_cast<const uint32_t*>(value931);
                    *reinterpret_cast<uint32_t*>(value961 + 0x48) = value1001;
                    const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value931 + 0x4);
                    *reinterpret_cast<uint32_t*>(value961 + 0x4c) = value1051;
                    const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value931 + 0x8);
                    *reinterpret_cast<uint32_t*>(value961 + 0x50) = value1111;
                    const uint32_t value1171 = *reinterpret_cast<const uint32_t*>(value931 + 0xc);
                    *reinterpret_cast<uint32_t*>(value961 + 0x54) = value1171;
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_DoSetColor_operator_call

// @f4 0x1427cbef0
namespace ns_DoSetColorAlpha_operator_call {
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSShaderProperty_SetMaterial(uint64_t, uint64_t, uint8_t);

extern unsigned char BSEffectShaderProperty_ms_RTTI[];

uint32_t DoSetColorAlpha_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult221 = reinterpret_cast<DispatchInterface_16*>(arg2)->Invoke();
    if (!(callResult221 == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
        if (!(value301 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value301);
            const uint64_t callResult451 = reinterpret_cast<DispatchInterface_2d*>(value301)->Invoke();
            if (!(callResult451 != reinterpret_cast<uintptr_t>(BSEffectShaderProperty_ms_RTTI))) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg2 + 0x138);
                if (!(value601 == 0)) {
                    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(value721 + 0x30);
                    if (!(value761 != 0)) {
                        BSShaderProperty_SetMaterial(value601, value721, 1);
                    }
                    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(value601 + 0x58);
                    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg1);
                    *reinterpret_cast<uint32_t*>(value931 + 0x54) = value971;
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_DoSetColorAlpha_operator_call

// @f4 0x1427cbf70
namespace ns_BSEffectShaderProperty_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSShaderProperty_dtor(void* object);

// src: RTTI (BSEffectShaderProperty, vtable slot 0 is its scalar deleting destructor)
class BSEffectShaderProperty
{
public:
	virtual ~BSEffectShaderProperty() { BSShaderProperty_dtor(this); }

	void* BSEffectShaderProperty_scalar_deleting_dtor(unsigned int flags);
};

void* BSEffectShaderProperty::BSEffectShaderProperty_scalar_deleting_dtor(unsigned int flags)
{
	this->BSEffectShaderProperty::~BSEffectShaderProperty();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSEffectShaderProperty_scalar_deleting_dtor

// @f4 0x1427cbfe0
namespace ns_BSEffectShaderProperty_GetBaseTexture {
struct Inner
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct Object
{
    void* BSEffectShaderProperty_GetBaseTexture() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* Object::BSEffectShaderProperty_GetBaseTexture() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_GetBaseTexture

// @f4 0x1427cbff0
namespace ns_BSShaderProperty_GetFadeAlpha {
struct Obj {
    char m_pad_0x0[0x48];
    char* m_value;
};

float BSShaderProperty_GetFadeAlpha(Obj* self) { return *(float*)(self->m_value + 0x1a0); }
}   // namespace ns_BSShaderProperty_GetFadeAlpha

// @f4 0x1427cc000
namespace ns_BSEffectShaderMaterial_GetLightingInfluence {
extern float real_3b808081;
struct Object {
    char pad00[0xb5];
    uint8_t level;  // B5
};

// The byte at +0xb5 as a float, scaled by the constant at 0x142c5b73c.
float BSEffectShaderMaterial_GetLightingInfluence(Object* object)
{
    return static_cast<float>(object->level) * real_3b808081;
}
}   // namespace ns_BSEffectShaderMaterial_GetLightingInfluence

// @f4 0x1427cc020
namespace ns_BSEffectShaderProperty_GetMaterialType {
class BSEffectShaderProperty;

unsigned int BSEffectShaderProperty_GetMaterialType(const BSEffectShaderProperty*)
{
    return 1u;
}
}   // namespace ns_BSEffectShaderProperty_GetMaterialType

// @f4 0x1427cc030
namespace ns_BSEffectShaderProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSEffectShaderProperty_ms_RTTI;

class BSEffectShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderProperty::GetRTTI() const
{
    return &BSEffectShaderProperty_ms_RTTI;
}
}   // namespace ns_BSEffectShaderProperty_GetRTTI

// @f4 0x1427cc040
namespace ns_BSShaderAccumulator_GetShadowSceneNode {
struct Obj {
    char m_pad_0x0[0x558];
    void* m_value;
};

void* BSShaderAccumulator_GetShadowSceneNode(Obj* self) { return self->m_value; }
}   // namespace ns_BSShaderAccumulator_GetShadowSceneNode

// @f4 0x1427cc050
namespace ns_NiParticles_GetSubTextureOffsetCount {
struct Inner {
    char pad00[0x78];
    uint32_t value;  // 78
};
struct Object {
    char pad00[0x160];
    Inner* inner;  // 160
};

// Returns the value at +0x78 of the object at +0x160.
uint32_t NiParticles_GetSubTextureOffsetCount(Object* object)
{
    return object->inner->value;
}
}   // namespace ns_NiParticles_GetSubTextureOffsetCount

// @f4 0x1427cc060
namespace ns_BSShaderManager_IsDepthRenderMode {
// True for the values 13 to 17.
bool BSShaderManager_IsDepthRenderMode(uint32_t value)
{
    return value - 13 <= 4;
}
}   // namespace ns_BSShaderManager_IsDepthRenderMode

// @f4 0x1427cc070
namespace ns_NiStream_IsFlagSet {
struct Object {
    char pad00[0x3d6];
    uint16_t flags;  // 3D6
};

// True when any of the given bits are set in the flags at +0x3d6.
bool NiStream_IsFlagSet(Object* object, uint32_t mask)
{
    return (mask & object->flags) != 0;
}
}   // namespace ns_NiStream_IsFlagSet

// @f4 0x1427cc080
namespace ns_BSFadeNode_IsMeshLODLevelChanged {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t BSFadeNode_IsMeshLODLevelChanged() const;
};

// The 1-bit field at bit 31.
uint32_t Flags::BSFadeNode_IsMeshLODLevelChanged() const
{
    return (bits >> 31) & 1;
}
}   // namespace ns_BSFadeNode_IsMeshLODLevelChanged

// @f4 0x1427cc090
namespace ns_BSShaderAccumulator_Q1stPerson {
uint32_t BSShaderAccumulator_Q1stPerson(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xb0);
}
}   // namespace ns_BSShaderAccumulator_Q1stPerson

// @f4 0x1427cc0a0
namespace ns_BSEffectShaderProperty_QBaseColorScale {
struct Obj {
    char m_pad_0x0[0x58];
    char* m_value;
};

float BSEffectShaderProperty_QBaseColorScale(Obj* self) { return *(float*)(self->m_value + 0x84); }
}   // namespace ns_BSEffectShaderProperty_QBaseColorScale

// @f4 0x1427cc0b0
namespace ns_BSEffectShaderProperty_QBaseTexture {
struct Inner
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct Object
{
    void* BSEffectShaderProperty_QBaseTexture() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* Object::BSEffectShaderProperty_QBaseTexture() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QBaseTexture

// @f4 0x1427cc0c0
namespace ns_BSEffectShaderProperty_QEnvMap {
struct Inner
{
    uint8_t unk00[0x68];
    void* value; // 0x68
};

struct Object
{
    void* BSEffectShaderProperty_QEnvMap() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* Object::BSEffectShaderProperty_QEnvMap() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QEnvMap

// @f4 0x1427cc0d0
namespace ns_BSEffectShaderProperty_QEnvMapMask {
struct Inner
{
    uint8_t unk00[0x70];
    void* value; // 0x70
};

struct Object
{
    void* BSEffectShaderProperty_QEnvMapMask() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* Object::BSEffectShaderProperty_QEnvMapMask() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QEnvMapMask

// @f4 0x1427cc0e0
namespace ns_BSEffectShaderProperty_QGrayscaleTexture {
struct Inner
{
    uint8_t unk00[0x60];
    void* value; // 0x60
};

struct Object
{
    void* BSEffectShaderProperty_QGrayscaleTexture() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* Object::BSEffectShaderProperty_QGrayscaleTexture() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QGrayscaleTexture

// @f4 0x1427cc0f0
namespace ns_BSRenderPass_QLights {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BSRenderPass_QLights(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BSRenderPass_QLights

// @f4 0x1427cc100
namespace ns_BSEffectShaderProperty_QMaterialAlpha {
struct Inner
{
    uint8_t unk00[0x54];
    float value; // 0x54
};

struct Object
{
    float BSEffectShaderProperty_QMaterialAlpha() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
float Object::BSEffectShaderProperty_QMaterialAlpha() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QMaterialAlpha

// @f4 0x1427cc110
namespace ns_BSEffectShaderProperty_QNormalMap {
struct Inner
{
    uint8_t unk00[0x78];
    void* value; // 0x78
};

struct Object
{
    void* BSEffectShaderProperty_QNormalMap() const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Returns the inner object's value.
void* Object::BSEffectShaderProperty_QNormalMap() const
{
    return inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QNormalMap

// @f4 0x1427cc120
namespace ns_BSRenderPass_QNumLights {
struct Object;

uint8_t BSRenderPass_QNumLights(const Object *object)
{
    return *reinterpret_cast<const uint8_t *>(reinterpret_cast<const char *>(object) + 0x50);
}
}   // namespace ns_BSRenderPass_QNumLights

// @f4 0x1427cc130
namespace ns_BSEffectShaderProperty_QSoftFalloffDepth {
struct Inner {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58, unk60, unk68, unk70, unk78;
    float value; // 0x80
};

struct Self {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50;
    Inner* inner; // 0x58
};

// src: reasoned â€” reads a float at +0x80 of the object stored at +0x58.
float BSEffectShaderProperty_QSoftFalloffDepth(Self* self)
{
    return self->inner->value;
}
}   // namespace ns_BSEffectShaderProperty_QSoftFalloffDepth

// @f4 0x1427cc140
namespace ns_BSParticleShaderEmitter_QType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
};

unsigned int BSParticleShaderEmitter_QType(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_BSParticleShaderEmitter_QType

// @f4 0x1427cc170
namespace ns_NiStream_ShouldLoadTextures {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt3D6By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[491]) & 0x1;
}
}   // namespace ns_NiStream_ShouldLoadTextures

// @f4 0x142b49c50
namespace ns_init_BSEffectShaderProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderProperty type by name.  src: STRING "BSEffectShaderProperty"
void init_BSEffectShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderProperty_ms_RTTI, "BSEffectShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace ns_init_BSEffectShaderProperty_ms_RTTI
