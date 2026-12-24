// Functions of game/interface/BackgroundScreenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1409e5950
namespace ns_BackgroundScreenModel_ctor {
struct Screen
{
    char pad00[8];
    void* model;                    // 0x08
    void* second;                   // 0x10
    void* third;                    // 0x18
    uint8_t flag;                   // 0x20
};

struct Node
{
    char pad00[0x4e];
    uint8_t flag;                   // 0x4e
};

struct LoadOptions
{
    void* parent;
    uint8_t a : 1;
    uint8_t b : 1;
    uint8_t c : 1;
    uint8_t d : 1;
    uint8_t e : 1;
    uint8_t f : 1;
};

extern Screen* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern const char str_Interface_Objects_LoadScreen_LoadScreenT[];

void* InterfaceStrings_QBackgroundScreenModel();
Node* Interface3D_Renderer_Create(void* manager, int id, float scale, bool flag);
void NiTexture_SetAllowDegrade(bool flag);
void BSModelDB_Demand_BSResource(const char* path, void** out, LoadOptions* options);
void BackgroundScreenModel_InitModels(Screen* self);

Screen* BackgroundScreenModel_ctor(Screen* self)
{
    BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel = self;
    self->model = 0;
    self->second = 0;
    self->third = 0;
    self->flag = 0;
    Node* node = Interface3D_Renderer_Create(InterfaceStrings_QBackgroundScreenModel(), 13, 0.0f, true);
    node->flag = 0;
    LoadOptions options;
    options.parent = 0;
    options.a = 1;
    options.b = 0;
    options.c = 1;
    options.d = 1;
    options.e = 1;
    options.f = 1;
    NiTexture_SetAllowDegrade(false);
    BSModelDB_Demand_BSResource("Interface/Objects/LoadScreen/LoadScreen02.nif", &self->model, &options);
    BSModelDB_Demand_BSResource(str_Interface_Objects_LoadScreen_LoadScreenT, &self->second, &options);
    BackgroundScreenModel_InitModels(self);
    NiTexture_SetAllowDegrade(true);
    return self;
}
}   // namespace ns_BackgroundScreenModel_ctor

// @f4 0x1409e5a10
namespace ns_BackgroundScreenModel_dtor {
struct BSFixedString;

struct NiNode
{
    virtual ~NiNode();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ModelEntry
{
    void* data;
};

struct ReleaseBucket
{
    ModelEntry* entries[3];
};

struct ModelEntryDB
{
    unsigned char pad[0x88700];
    ReleaseBucket buckets[512];
    volatile uint32_t uiStep;
};

struct BackgroundScreenModel
{
    void* singleton;
    ModelEntry* hModel;
    ModelEntry* hModelTranslucent;
    NiNode* spNode;
    bool bShowing;
    ~BackgroundScreenModel();
};

extern "C" const BSFixedString& InterfaceStrings_QBackgroundScreenModel(void);
extern "C" void* Interface3D_Renderer_GetByName(const BSFixedString& name);
extern "C" void Interface3D_Renderer_Release(void* renderer);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry* entry);
extern "C" void BSResource_EntryQueue_Push_NiNode(ReleaseBucket* bucket, ModelEntry* entry);

extern "C" ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" BackgroundScreenModel* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;

// src: PC_PDB_2019 0x1409e5a10
BackgroundScreenModel::~BackgroundScreenModel()
{
    void* renderer = Interface3D_Renderer_GetByName(InterfaceStrings_QBackgroundScreenModel());
    if (renderer != nullptr)
        Interface3D_Renderer_Release(renderer);

    NiNode* node = spNode;
    if (node != nullptr)
    {
        uint32_t newRefCount = _InterlockedDecrement(&node->refCount);
        if (newRefCount == 0)
            node->DeleteThis();
    }

    ModelEntry* entry = hModelTranslucent;
    if (entry != nullptr)
    {
        ModelEntryDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            uint32_t index = db->uiStep + 511;
            index &= 511;
            BSResource_EntryQueue_Push_NiNode(&db->buckets[index], entry);
        }
    }

    entry = hModel;
    if (entry != nullptr)
    {
        ModelEntryDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            uint32_t index = db->uiStep + 511;
            index &= 511;
            BSResource_EntryQueue_Push_NiNode(&db->buckets[index], entry);
        }
    }

    BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel = nullptr;
}
}   // namespace ns_BackgroundScreenModel_dtor

// @f4 0x1409e5b00
namespace ns_BackgroundScreenModel_GetRenderer {
// BackgroundScreenModel_GetRenderer: passes its argument to InterfaceStrings_QBackgroundScreenModel and that result on to Interface3D_Renderer_GetByName.
// src: reasoned (name unknown)
void* InterfaceStrings_QBackgroundScreenModel(void* a_value);
void Interface3D_Renderer_GetByName(void* a_value);

void BackgroundScreenModel_GetRenderer(void* a_value)
{
    Interface3D_Renderer_GetByName(InterfaceStrings_QBackgroundScreenModel(a_value));
}
}   // namespace ns_BackgroundScreenModel_GetRenderer

// @f4 0x1409e5b20
namespace ns_BackgroundScreenModel_Show {
struct View
{
    enum { kSetEnabledSlot = 45 };
    const void* const* dispatch;

    void SetEnabled(bool enabled)
    {
        typedef void (*SetEnabledFunction)(View*, bool);
        reinterpret_cast<SetEnabledFunction>(dispatch[kSetEnabledSlot])(this, enabled);
    }
};

struct ViewOwner
{
    const void* vtable;
    void* owner;
    uintptr_t viewFlags;
    void* viewData;
    View* view;
};

struct InterfaceManager;
struct InterfaceState;

InterfaceManager* InterfaceStrings_QBackgroundScreenModel();
InterfaceState* Interface3D_Renderer_GetByName(InterfaceManager* manager);
void Interface3D_Renderer_Enable(InterfaceState* state, bool updateCurrent);

struct ViewSwitcher
{
    const void* vtable;
    ViewOwner* primary;
    ViewOwner* secondary;
    void* switchContext;
    bool initialized;

    void BackgroundScreenModel_Show(bool enablePrimary, bool forceUpdate);
};

void ViewSwitcher::BackgroundScreenModel_Show(bool enablePrimary, bool forceUpdate)
{
    if (!initialized || forceUpdate)
    {
        secondary->view->SetEnabled(!enablePrimary);
        primary->view->SetEnabled(enablePrimary);
        Interface3D_Renderer_Enable(Interface3D_Renderer_GetByName(InterfaceStrings_QBackgroundScreenModel()), false);
        initialized = true;
    }
}
}   // namespace ns_BackgroundScreenModel_Show

// @f4 0x1409e5ba0
namespace ns_BackgroundScreenModel_Hide {
void* InterfaceStrings_QBackgroundScreenModel();            // the top-level object
void* Interface3D_Renderer_GetByName(void* top);    // its part
void Interface3D_Renderer_Disable(void* part);    // handles the part

// src: reasoned name. An object with a pending flag at +0x20.
struct PendingFlagOwner {
    char unk00[0x20];
    bool pending;  // 20
};

// src: reasoned name. Handles the pending work once and clears the flag.
void BackgroundScreenModel_Hide(PendingFlagOwner* owner)
{
    if (owner->pending) {
        Interface3D_Renderer_Disable(Interface3D_Renderer_GetByName(InterfaceStrings_QBackgroundScreenModel()));
        owner->pending = false;
    }
}
}   // namespace ns_BackgroundScreenModel_Hide

// @f4 0x1409e5be0
namespace ns_BackgroundScreenModel_SetAttachedArtObject {
struct Refd {
    void** vtable;
    uint32_t refCount;
};

struct Target {
    void** vtable;
    uint32_t unk008;
    uint32_t unk00c;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01c;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02c;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03c;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04c;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05c;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06c;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07c;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08c;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09c;
    uint32_t unk0a0;
    uint32_t unk0a4;
    uint32_t unk0a8;
    uint32_t unk0ac;
    uint32_t unk0b0;
    uint32_t unk0b4;
    uint32_t unk0b8;
    uint32_t unk0bc;
    uint32_t unk0c0;
    uint32_t unk0c4;
    uint32_t unk0c8;
    uint32_t unk0cc;
    uint32_t unk0d0;
    uint32_t unk0d4;
    uint32_t unk0d8;
    uint32_t unk0dc;
    uint32_t unk0e0;
    uint32_t unk0e4;
    uint32_t unk0e8;
    uint32_t unk0ec;
    uint32_t unk0f0;
    uint32_t unk0f4;
    uint32_t unk0f8;
    uint32_t unk0fc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint16_t level;
};

struct Request {
    Request() : unk08(0), unk10(0), unk18(0), value(0.0f) {}
    float value;
    void* unk08;
    void* unk10;
    int32_t unk18;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Target* target;
};

void ProcessForwardableRequest(void* target, void* request);

void BackgroundScreenModel_SetAttachedArtObject(Owner* owner, Refd* arg)
{
    Refd* held = arg;
    arg = 0;
    Target* t = owner->target;
    if (t->level > 2)
        ((void (*)(Target*, int, Refd**))t->vtable[62])(t, 2, &arg);
    if (held)
        ((void (*)(Target*, Refd*, bool))owner->target->vtable[58])(owner->target, held, true);
    Request req;
    ProcessForwardableRequest(owner->target, &req);
    if (arg) {
        Refd* p = arg;
        uint32_t n = _InterlockedDecrement((long*)&p->refCount);
        if (n == 0)
            ((void (*)(Refd*))p->vtable[1])(p);
    }
}
}   // namespace ns_BackgroundScreenModel_SetAttachedArtObject

// @f4 0x142a75500
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BackgroundScreenModel {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BackgroundScreenModel
