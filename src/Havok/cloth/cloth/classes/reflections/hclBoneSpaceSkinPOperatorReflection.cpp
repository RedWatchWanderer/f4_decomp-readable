// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df7e40
namespace ns_cleanupLoadedObjecthclBoneSpaceSkinPOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceSkinPOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceSkinPOperator

// @f4 0x141df7e80
namespace ns_hclBoneSpaceSkinPOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclBoneSpaceSkinPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (18).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPOperator : public hclOperator {
public:
    hclBoneSpaceSkinPOperator();
    virtual ~hclBoneSpaceSkinPOperator();
};

hclBoneSpaceSkinPOperator::hclBoneSpaceSkinPOperator()
{
    type = 18;
}
}   // namespace ns_hclBoneSpaceSkinPOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df7ed0
namespace ns_hclBoneSpaceSkinPOperator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct OperatorVtbl
{
    void (*unk00)(void*);
    void (*unk08)(void*);
    void (*Rebind)(void* heap, void* op, uint32_t index);
};

struct ThreadHeap
{
    OperatorVtbl* vtbl;
};

struct ThreadContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ThreadHeap* heap;
};

struct ClothOperator
{
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t binding;
};

// Points an operator at one of the per-thread heap's scratch binding slots.
// src: reasoned name (Havok Cloth hclOperator binding through the thread-local heap)
void hclBoneSpaceSkinPOperator_operator_delete(ClothOperator* op, uint64_t arg)
{
    uint16_t binding = op->binding;
    uint32_t index = (binding != 0xFFFF) ? binding : (uint32_t)arg;

    ThreadContext* ctx = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ctx->heap->vtbl->Rebind(ctx->heap, op, index);
}
}   // namespace ns_hclBoneSpaceSkinPOperator_operator_delete

// @f4 0x141df7f20
namespace ns_hclBoneSpaceSkinPOperator_scalar_deleting_dtor {
void hclBoneSpaceSkinPOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceSkinPOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceSkinPOperator(void* object, uint32_t flags) {
    hclBoneSpaceSkinPOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBoneSpaceSkinPOperator_scalar_deleting_dtor

// @f4 0x142b0b990
namespace ns_init_hclBoneSpaceSkinPOperatorClass {
extern unsigned char hclBoneSpaceSkinPOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass[];
extern unsigned char hclBoneSpaceSkinPOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinPOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinPOperatorClass, "hclBoneSpaceSkinPOperator", hclBoneSpaceSkinOperatorClass, 176, 0, 0, 0, 0, hclBoneSpaceSkinPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclBoneSpaceSkinPOperatorClass

// @f4 0x142b0ba00
namespace ns_init_hclBoneSpaceSkinPOperatorTypeInfo {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo hclBoneSpaceSkinPOperatorTypeInfo;
void finishLoadedObjecthclBoneSpaceSkinPOperator(void* object, int finishing);
void cleanupLoadedObjecthclBoneSpaceSkinPOperator(void* object);
const void* getVtablehclBoneSpaceSkinPOperator();

void init_hclBoneSpaceSkinPOperatorTypeInfo()
{
    hclBoneSpaceSkinPOperatorTypeInfo.Initialize("hclBoneSpaceSkinPOperator", "!hclBoneSpaceSkinPOperator",
                             finishLoadedObjecthclBoneSpaceSkinPOperator, cleanupLoadedObjecthclBoneSpaceSkinPOperator, getVtablehclBoneSpaceSkinPOperator(), 0xb0);
}
}   // namespace ns_init_hclBoneSpaceSkinPOperatorTypeInfo
