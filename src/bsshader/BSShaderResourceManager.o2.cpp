// Functions of bsshader/BSShaderResourceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1428e0740
namespace ns_BSShaderResourceManager_CreateTriShape_NiStream_u_int64_u_int_u_int_char {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateTriShape_NiStream_u_int64_u_int_u_int_char(void*);

void* BSShaderResourceManager_CreateTriShape_NiStream_u_int64_u_int_u_int_char(void) {
    return BSGraphics_Renderer_CreateTriShape_NiStream_u_int64_u_int_u_int_char(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_CreateTriShape_NiStream_u_int64_u_int_u_int_char

// @f4 0x1428e0760
namespace ns_BSShaderResourceManager_CreateTriShape_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short {
void BSGraphics_Utility_CreateTriShape(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void BSShaderResourceManager_CreateTriShape_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short(void*, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6)
{
	BSGraphics_Utility_CreateTriShape((unsigned int)auiArg1, auiArg6, auiArg2, auiArg3, auiArg4, 0, 0, 0, 0, auiArg5, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_BSShaderResourceManager_CreateTriShape_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short

// @f4 0x1428e07d0
namespace ns_BSShaderResourceManager_CreateTriShape_BSShaderResourceManager {
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateTriShape(uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15, bool p16);  // the renderer's creation call behind this slot

// src: RTTI (slot 1 of BSShaderResourceManager's vtable); the function's name is not known. It forwards all its
// arguments to BSGraphics_Utility_CreateTriShape unchanged.
void* BSShaderResourceManager_CreateTriShape_BSShaderResourceManager(BSShaderResourceManager* manager, uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15, bool p16)
{
    return BSGraphics_Utility_CreateTriShape(a, b, c, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}
}   // namespace ns_BSShaderResourceManager_CreateTriShape_BSShaderResourceManager

// @f4 0x1428e08a0
namespace ns_BSShaderResourceManager_CreateTriShapeRendererData {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateTriShape_BSGraphics_VertexBuffer_u_int64_u_short_u_int(void*);

void* BSShaderResourceManager_CreateTriShapeRendererData(void) {
    return BSGraphics_Renderer_CreateTriShape_BSGraphics_VertexBuffer_u_int64_u_short_u_int(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_CreateTriShapeRendererData

// @f4 0x1428e08c0
namespace ns_BSShaderResourceManager_CreateSubIndexTriShape {
void BSGraphics_Utility_CreateSubIndexTriShape(int a, int b, void* c, int d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                   void* l, void* m, void* n, void* o, void* p);

// src: reasoned name (forwards every argument but the first to the worker)
void BSShaderResourceManager_CreateSubIndexTriShape(void* owner, int a, int b, void* c, int d, void* e, void* f, void* g, void* h, void* i, void* j,
                   void* k, void* l, void* m, void* n, void* o, void* p)
{
    BSGraphics_Utility_CreateSubIndexTriShape(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p);
}
}   // namespace ns_BSShaderResourceManager_CreateSubIndexTriShape

// @f4 0x1428e0990
namespace ns_BSShaderResourceManager_IncRefTriShape {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_BSGraphics_TriShape(void*);

void* BSShaderResourceManager_IncRefTriShape(void) {
    return BSGraphics_Renderer_IncRef_BSGraphics_TriShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefTriShape

// @f4 0x1428e09b0
namespace ns_BSShaderResourceManager_DecRefTriShape {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_BSGraphics_TriShape(void*);

void* BSShaderResourceManager_DecRefTriShape(void) {
    return BSGraphics_Renderer_DecRef_BSGraphics_TriShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefTriShape

// @f4 0x1428e09d0
namespace ns_BSShaderResourceManager_CreateDynamicTriShape_u_int_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short {
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateDynamicTriShape(uint32_t a, uint32_t b, void* c, void* d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                    void* l, void* m, void* n, void* o, void* p);  // the renderer's creation call behind this slot

// src: RTTI (slot 9 of BSShaderResourceManager's vtable); the function's name is not known. It forwards its
// arguments to BSGraphics_Utility_CreateDynamicTriShape in that call's order, with the parameters this slot does not take left at 0.
void* BSShaderResourceManager_CreateDynamicTriShape_u_int_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short(BSShaderResourceManager* manager, uint32_t a, uint32_t b, void* d, void* e, void* f, void* k, void* c)
{
    return BSGraphics_Utility_CreateDynamicTriShape(a, b, c, d, e, f, 0, 0, 0, 0, k, 0, 0, 0, 0, 0);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicTriShape_u_int_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short

// @f4 0x1428e0a60
namespace ns_BSShaderResourceManager_CreateDynamicTriShape_BSShaderResourceManager {
// The worker that performs the operation with the forwarded arguments.
void BSGraphics_Utility_CreateDynamicTriShape(uint32_t a1, uint32_t a2, void* a3, uint32_t a4,
                   uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
                   uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12,
                   uint64_t a13, uint64_t a14, uint64_t a15, uint64_t a16);

// Forwards the operation's arguments to the worker.
void BSShaderResourceManager_CreateDynamicTriShape_BSShaderResourceManager(uint32_t a1, uint32_t a2, uint32_t a3, void* a4,
                   uint32_t a5,
                   uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9,
                   uint64_t a10, uint64_t a11, uint64_t a12, uint64_t a13,
                   uint64_t a14, uint64_t a15, uint64_t a16, uint64_t a17)
{
    BSGraphics_Utility_CreateDynamicTriShape(a2, a3, a4, a5,
                  a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicTriShape_BSShaderResourceManager

// @f4 0x1428e0b30
namespace ns_BSShaderResourceManager_IncRefDynamicTriShape {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_BSGraphics_DynamicTriShape(void*);

void* BSShaderResourceManager_IncRefDynamicTriShape(void) {
    return BSGraphics_Renderer_IncRef_BSGraphics_DynamicTriShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefDynamicTriShape

// @f4 0x1428e0b50
namespace ns_BSShaderResourceManager_DecRefDynamicTriShape {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_BSGraphics_DynamicTriShape(void*);

void* BSShaderResourceManager_DecRefDynamicTriShape(void) {
    return BSGraphics_Renderer_DecRef_BSGraphics_DynamicTriShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefDynamicTriShape

// @f4 0x1428e0b70
namespace ns_BSShaderResourceManager_ConvertBSTriShapeToBSDynamicTriShape {
struct Node;
struct Leaf;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual Leaf* unk50();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

struct Leaf {
    uint8_t unk00[0x140];
    void* unk140;
};

class Visitor {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Node* node, void* arg);
};

void* BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape(Leaf* leaf, void* arg);

void BSShaderResourceManager_ConvertBSTriShapeToBSDynamicTriShape(Visitor* visitor, Node* node, void* arg)
{
    for (uint32_t i = 0; i < node->count; ++i) {
        Object* child = node->children[i];
        if (!child)
            continue;

        Node* childNode = child->unk20();
        Leaf* childLeaf = child->unk50();

        if (childNode) {
            visitor->unk60(childNode, arg);
        } else if (childLeaf && childLeaf->unk140 != 0) {
            void** vtable = *(void***)node;
            void* result = BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape(childLeaf, arg);
            ((void (*)(Node*, uint32_t, void*))vtable[0x208 / 8])(node, i, result);
        }
    }
}
}   // namespace ns_BSShaderResourceManager_ConvertBSTriShapeToBSDynamicTriShape

// @f4 0x1428e0c40
namespace ns_BSShaderResourceManager_ApplyMaterials {
// src: Forwards the root to ApplyMaterialFilesToScene.
extern void ApplyMaterialFilesToScene(void* value);

void ApplyMaterialFilesToRoot(void*, void* value)
{
    ApplyMaterialFilesToScene(value);
}
}   // namespace ns_BSShaderResourceManager_ApplyMaterials

// @f4 0x1428e0c50
namespace ns_BSShaderResourceManager_SetTriShapeStreamDynamicFlags {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_SetTriShapeStreamDynamicFlags(void*);

void* BSShaderResourceManager_SetTriShapeStreamDynamicFlags(void) {
    return BSGraphics_Renderer_SetTriShapeStreamDynamicFlags(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_SetTriShapeStreamDynamicFlags

// @f4 0x1428e0c70
namespace ns_BSShaderResourceManager_CreateParticleShape {
class BSShaderResourceManager;

int BSShaderResourceManager_CreateParticleShape(const BSShaderResourceManager*)
{
    return 0;
}
}   // namespace ns_BSShaderResourceManager_CreateParticleShape

// @f4 0x1428e0c80
namespace ns_BSShaderResourceManager_IncRefParticleShape {
class BSShaderResourceManager;

void BSShaderResourceManager_IncRefParticleShape(BSShaderResourceManager*)
{
}
}   // namespace ns_BSShaderResourceManager_IncRefParticleShape

// @f4 0x1428e0c90
namespace ns_BSShaderResourceManager_DecRefParticleShape {
class BSShaderResourceManager;

void BSShaderResourceManager_DecRefParticleShape(BSShaderResourceManager*)
{
}
}   // namespace ns_BSShaderResourceManager_DecRefParticleShape

// @f4 0x1428e0ca0
namespace ns_BSShaderResourceManager_CreateLineShape {
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateLineShape(uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15);  // the renderer's creation call behind this slot

// src: RTTI (slot 18 of BSShaderResourceManager's vtable); the function's name is not known. It forwards all its
// arguments to BSGraphics_Utility_CreateLineShape unchanged.
void* BSShaderResourceManager_CreateLineShape(BSShaderResourceManager* manager, uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15)
{
    return BSGraphics_Utility_CreateLineShape(a, b, c, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15);
}
}   // namespace ns_BSShaderResourceManager_CreateLineShape

// @f4 0x1428e0d70
namespace ns_BSShaderResourceManager_CreateDynamicLineShape_BSShaderResourceManager {
// The worker that performs the operation with the forwarded arguments.
void BSGraphics_Utility_CreateDynamicLineShape(uint32_t a1, uint32_t a2, void* a3, uint32_t a4,
                   uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
                   uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12,
                   uint64_t a13, uint64_t a14, uint64_t a15, uint64_t a16);

// Forwards the operation's arguments to the worker.
void BSShaderResourceManager_CreateDynamicLineShape_BSShaderResourceManager(uint32_t a1, uint32_t a2, uint32_t a3, void* a4,
                   uint32_t a5,
                   uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9,
                   uint64_t a10, uint64_t a11, uint64_t a12, uint64_t a13,
                   uint64_t a14, uint64_t a15, uint64_t a16, uint64_t a17)
{
    BSGraphics_Utility_CreateDynamicLineShape(a2, a3, a4, a5,
                  a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicLineShape_BSShaderResourceManager

// @f4 0x1428e0e40
namespace ns_BSShaderResourceManager_CreateDynamicLineShape_NiStream_u_int64_u_int_u_int {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateDynamicLineShape(void*);

void* BSShaderResourceManager_CreateDynamicLineShape_NiStream_u_int64_u_int_u_int(void) {
    return BSGraphics_Renderer_CreateDynamicLineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicLineShape_NiStream_u_int64_u_int_u_int

// @f4 0x1428e0e60
namespace ns_BSShaderResourceManager_CreateDynamicLineShape_u_int_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short {
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateDynamicLineShape(uint32_t a, uint32_t b, void* c, void* d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                    void* l, void* m, void* n, void* o, void* p);  // the renderer's creation call behind this slot

// src: RTTI (slot 19 of BSShaderResourceManager's vtable); the function's name is not known. It forwards its
// arguments to BSGraphics_Utility_CreateDynamicLineShape in that call's order, with the parameters this slot does not take left at 0.
void* BSShaderResourceManager_CreateDynamicLineShape_u_int_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short(BSShaderResourceManager* manager, uint32_t a, uint32_t b, void* d, void* e, void* f, void* k, void* c)
{
    return BSGraphics_Utility_CreateDynamicLineShape(a, b, c, d, e, f, 0, 0, 0, 0, k, 0, 0, 0, 0, 0);
}
}   // namespace ns_BSShaderResourceManager_CreateDynamicLineShape_u_int_u_int_u_int_NiPoint3_NiPoint2_NiColorA_u_short

// @f4 0x1428e0ef0
namespace ns_BSShaderResourceManager_IncRefLines {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_BSGraphics_LineShape(void*);

void* BSShaderResourceManager_IncRefLines(void) {
    return BSGraphics_Renderer_IncRef_BSGraphics_LineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefLines

// @f4 0x1428e0f10
namespace ns_BSShaderResourceManager_DecRefLines {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_BSGraphics_LineShape(void*);

void* BSShaderResourceManager_DecRefLines(void) {
    return BSGraphics_Renderer_DecRef_BSGraphics_LineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefLines

// @f4 0x1428e0f30
namespace ns_BSShaderResourceManager_IncRefDynamicLines {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_BSGraphics_DynamicLineShape(void*);

void* BSShaderResourceManager_IncRefDynamicLines(void) {
    return BSGraphics_Renderer_IncRef_BSGraphics_DynamicLineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_IncRefDynamicLines

// @f4 0x1428e0f50
namespace ns_BSShaderResourceManager_DecRefDynamicLines {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_BSGraphics_DynamicLineShape(void*);

void* BSShaderResourceManager_DecRefDynamicLines(void) {
    return BSGraphics_Renderer_DecRef_BSGraphics_DynamicLineShape(&BSGraphics_gRenderer);
}
}   // namespace ns_BSShaderResourceManager_DecRefDynamicLines

// @f4 0x1428e0f70
namespace ns_BSShaderResourceManager_LoadTexture {
struct Resource
{
    char pad00[0x3d];
    uint8_t value;              // 0x3d
};

struct Request
{
    char pad00[0x18];
    uint32_t flags;             // 0x18
    char pad1c[0x30 - 0x1c];
    char name[8];               // 0x30
    Resource* resource; // 0x38
    uint8_t priority;           // 0x40
    uint8_t pad41;
    uint8_t options;            // 0x42

    bool IsPinned() const { return (flags >> 6) & 1; }
};

struct Temp_BSResourceNiBinaryStream_dtor;
Temp_BSResourceNiBinaryStream_dtor* BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(Temp_BSResourceNiBinaryStream_dtor* self, void* name, bool flag, void* extra) throw();

// A temporary object; its destructor is BSResourceNiBinaryStream_dtor.
struct Temp_BSResourceNiBinaryStream_dtor
{
    ~Temp_BSResourceNiBinaryStream_dtor() throw();

    char data[0x30];
};

extern char BSGraphics_gRenderer;
void BSGraphics_Renderer_SetTextureLoadLevel(void* manager, uint8_t value) throw();
Resource* BSGraphics_Renderer_CreateTextureFromStream(void* manager, Temp_BSResourceNiBinaryStream_dtor* temp, bool a, bool b, bool c) throw();
bool BSGraphics_Renderer_CanTextureDegrade(void* manager, Resource* resource) throw();

class BSShaderResourceManager
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void LoadTexture(Request* request);     // slot 26
};

void BSShaderResourceManager::LoadTexture(Request* request)
{
    Temp_BSResourceNiBinaryStream_dtor temp;
    BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(&temp, request->name, true, 0);
    BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, request->priority);
    bool pinned = request->IsPinned();
    Resource* resource = BSGraphics_Renderer_CreateTextureFromStream(&BSGraphics_gRenderer, &temp, request->options & 1, (request->options >> 1) & 1, pinned);
    request->resource = resource;
    if (resource)
    {
        if (request->IsPinned() && BSGraphics_Renderer_CanTextureDegrade(&BSGraphics_gRenderer, resource))
            request->flags |= 0x40;
        else
            request->flags &= ~0x40;
        request->priority = resource->value;
        BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, 0);
    }
}
}   // namespace ns_BSShaderResourceManager_LoadTexture
