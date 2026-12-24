// Functions of game/ai/animation/BSAlignBoneModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x140833290
namespace ns_BSAlignBoneModifierInterface_lambda_3917b636_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSAlignBoneModifierInterface_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_3917b636_operator_call

// @f4 0x1408332e0
namespace ns_BSAlignBoneModifierInterface_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAlignBoneModifierInterface_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_4b841932_operator_call

// @f4 0x140833330
namespace ns_BSAlignBoneModifierInterface_ctor {
// The limb IK modifier utility's virtual table.
extern const void* const BSAlignBoneModifierInterface_vftable[];

struct UtilityBase
{
    const void* const* vtable; // 0x00
};

struct UtilityPart
{
    uint64_t unk00;
};

// A limb IK modifier utility: the part singled out by the shared instance pointer follows the base.
struct LimbIKUtility
{
    UtilityBase base;          // 0x00
    UtilityPart part;          // 0x08
    uint64_t unk10;
};

extern LimbIKUtility* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;

void BSIAlignBoneModifierSingleton_ctor(UtilityBase* base);

LimbIKUtility* BSAlignBoneModifierInterface_ctor(LimbIKUtility* object)
{
    BSIAlignBoneModifierSingleton_ctor(&object->base);
    UtilityPart* part = &object->part;
    BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface = part ? (LimbIKUtility*)(part - 1) : 0;
    object->base.vtable = BSAlignBoneModifierInterface_vftable;
    return object;
}
}   // namespace ns_BSAlignBoneModifierInterface_ctor

// @f4 0x140833b20
namespace ns_BSAlignBoneModifierInterface_lambda_22a7799a_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BSAlignBoneModifierInterface_lambda_22a7799a_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_22a7799a_operator_call

// @f4 0x140833b50
namespace ns_BSAlignBoneModifierInterface_lambda_1c656b46_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BSAlignBoneModifierInterface_lambda_1c656b46_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_1c656b46_operator_call

// @f4 0x140833b70
namespace ns_MirrorTransform {
namespace
{
// src: PC_PDB_2019 0x140833b70
void MirrorTransform(const hkQsTransformf& arInC, hkQsTransformf& arOut)
{
    const hkQuaternionf invariantC(0.0f, 0.0f, 1.0f, 0.0f);
    hkQuaternionf rotation;
    rotation.setMulInverse(arInC.m_rotation, invariantC);
    arOut.m_rotation.setMul(invariantC, rotation);
    arOut.m_translation.setRotatedDir(invariantC, arInC.m_translation);
    arOut.m_translation.setNeg<4>(arOut.m_translation);
}
}
}   // namespace ns_MirrorTransform

// @f4 0x140833dc0
namespace ns_BSAlignBoneModifierInterface_lambda_ba3b76c9_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSAlignBoneModifierInterface_lambda_ba3b76c9_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_ba3b76c9_operator_call

// @f4 0x140833e40
namespace ns_BSAlignBoneModifierInterface_lambda_cc8de5ae_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSAlignBoneModifierInterface_lambda_cc8de5ae_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_cc8de5ae_operator_call

// @f4 0x140833ed0
namespace ns_BSAlignBoneModifierInterface_lambda_7746d87e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAlignBoneModifierInterface_lambda_7746d87e_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_7746d87e_operator_call

// @f4 0x140833f20
namespace ns_BSAlignBoneModifierInterface_lambda_7746d87e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAlignBoneModifierInterface_lambda_7746d87e_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_7746d87e_helper_func_cdecl

// @f4 0x140833fa0
namespace ns_BSAlignBoneModifierInterface_lambda_4de0ea8d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSAlignBoneModifierInterface_lambda_4de0ea8d_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_4de0ea8d_operator_call

// @f4 0x140833fc0
namespace ns_BSAlignBoneModifierInterface_lambda_4de0ea8d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSAlignBoneModifierInterface_lambda_4de0ea8d_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_4de0ea8d_helper_func_cdecl

// @f4 0x140834030
namespace ns_BSAlignBoneModifierInterface_lambda_f6f0d151_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSAlignBoneModifierInterface_lambda_f6f0d151_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_f6f0d151_operator_call

// @f4 0x140834070
namespace ns_BSAlignBoneModifierInterface_lambda_55d5d404_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t BSAlignBoneModifierInterface_lambda_55d5d404_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_55d5d404_operator_call

// @f4 0x1408340b0
namespace ns_BSAlignBoneModifierInterface_lambda_fddc439a_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSAlignBoneModifierInterface_lambda_fddc439a_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BSAlignBoneModifierInterface_lambda_fddc439a_operator_call

// @f4 0x140834210
namespace ns_BSAlignBoneModifierInterface_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
extern const void* const BSAlignBoneModifierInterface_vftable[];
void BSIAlignBoneModifierSingleton_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSAlignBoneModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSAlignBoneModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSAlignBoneModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface = nullptr;
    BSIAlignBoneModifierSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSAlignBoneModifierInterface_scalar_deleting_dtor

// @f4 0x140834350
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_NI2HKNS {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void FromRotation(const NiMatrix3& arRotation);  // FromRotation
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 0x00
    float m_Translate[3];   // 0x30
    float m_fScale;         // 0x3c
};

// Translation, rotation and scale as laid out by hkQsTransformf.
struct QsTransformLayout
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

extern const __m128 DirectX_g_XMMask3;  // xyz lane mask

// NI2HKNS: converts a Gamebryo transform to a Havok translation/rotation/scale transform.
QsTransformLayout& NI2HKNS(QsTransformLayout& arhkTran, NiTransform const& arNiTran)
{
    NiQuaternion rotation;
    rotation.FromRotation(arNiTran.m_Rotate);

    arhkTran.m_rotation.m_vec(0) = rotation.m_fX;
    arhkTran.m_rotation.m_vec(1) = rotation.m_fY;
    arhkTran.m_rotation.m_vec(2) = rotation.m_fZ;
    arhkTran.m_rotation.m_vec(3) = rotation.m_fW;
    arhkTran.m_rotation.normalize();

    __m128 translateAndScale = *reinterpret_cast<const __m128*>(arNiTran.m_Translate);
    arhkTran.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translateAndScale);
    arhkTran.m_scale.m_quad = _mm_shuffle_ps(translateAndScale, translateAndScale, 0xff);
    return arhkTran;
}
}   // namespace ns_NI2HKNS
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140834670
namespace ns_hkQuaternionf_setMul {
// addr: 0x140834670
// src: PC_PDB_2019 0x140834670
// src: reasoned, Havok quaternion product of the first and second operand


struct hkQuaternionf
{
    __m128 m_vec;    // 0x00
};

void hkQuaternionf_setMul(hkQuaternionf* self, const hkQuaternionf* q0, const hkQuaternionf* q1)
{
    const __m128 a = q0->m_vec;
    const __m128 b = q1->m_vec;
    const __m128 aw = _mm_shuffle_ps(a, a, 0xff);
    const __m128 bw = _mm_shuffle_ps(b, b, 0xff);
    const __m128 c0 = _mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xc9));
    const __m128 c1 = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xc9), b);
    __m128 v = _mm_shuffle_ps(_mm_sub_ps(c0, c1), _mm_sub_ps(c0, c1), 0xc9);
    v = _mm_add_ps(v, _mm_mul_ps(aw, b));
    v = _mm_add_ps(v, _mm_mul_ps(bw, a));
    const __m128 x2 = _mm_mul_ps(b, a);
    const __m128 d = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0)), _mm_shuffle_ps(x2, x2, 0xaa));
    const __m128 w = _mm_sub_ps(_mm_mul_ps(bw, aw), d);
    self->m_vec = _mm_shuffle_ps(v, _mm_unpackhi_ps(v, w), 0xc4);
}
}   // namespace ns_hkQuaternionf_setMul

// @f4 0x142a6e0d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface

// @f4 0x142a6e100
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSAlignBoneModifierInterface {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSAlignBoneModifierInterface(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSAlignBoneModifierInterface

// @f4 0x142a6e110
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAlignBoneModifierInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAlignBoneModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAlignBoneModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAlignBoneModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAlignBoneModifierInterface

// @f4 0x142a6e120
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAlignBoneModifierInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAlignBoneModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAlignBoneModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAlignBoneModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAlignBoneModifierInterface

// @f4 0x142a6e130
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSAlignBoneModifierInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSAlignBoneModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSAlignBoneModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSAlignBoneModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSAlignBoneModifierInterface

// @f4 0x142a6e140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSAlignBoneModifierInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSAlignBoneModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSAlignBoneModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSAlignBoneModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSAlignBoneModifierInterface

// @f4 0x142a6e150
namespace ns_init_DEG_15_BSAlignBoneModifierInterface {
extern float DEG_1_BSAlignBoneModifierInterface;
extern float DEG_15_BSAlignBoneModifierInterface;

// Derives one global setting from another at startup.
void init_DEG_15_BSAlignBoneModifierInterface()
{
    DEG_15_BSAlignBoneModifierInterface = DEG_1_BSAlignBoneModifierInterface * 15.0f;
}
}   // namespace ns_init_DEG_15_BSAlignBoneModifierInterface

// @f4 0x142a6e170
namespace ns_init_DEG_1_BSAlignBoneModifierInterface {
extern float DEG_TO_RAD_BSAlignBoneModifierInterface;
extern float DEG_1_BSAlignBoneModifierInterface;

void init_DEG_1_BSAlignBoneModifierInterface()
{
    DEG_1_BSAlignBoneModifierInterface = DEG_TO_RAD_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_DEG_1_BSAlignBoneModifierInterface

// @f4 0x142a6e190
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAlignBoneModifierInterface {
extern unsigned char EmptyIdentifierSC_BSAlignBoneModifierInterface[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAlignBoneModifierInterface()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSAlignBoneModifierInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAlignBoneModifierInterface

// @f4 0x142a6e1a0
namespace ns_init_WeaponForeGripTargetRootC {
struct BSFixedString;
extern BSFixedString WeaponForeGripTargetRootC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_WeaponForeGripTargetRootC();
int atexit_atonexit(void (*function)());

// Builds the global "P-Foregrip" string and schedules its release.  src: STRING "P-Foregrip"
int init_WeaponForeGripTargetRootC()
{
    BSFixedString_ctor_char(&WeaponForeGripTargetRootC, "P-Foregrip");
    return atexit_atonexit(atexit_WeaponForeGripTargetRootC);
}
}   // namespace ns_init_WeaponForeGripTargetRootC

// @f4 0x142a6e1d0
namespace ns_init_WeaponGripTargetRootC {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString WeaponGripTargetRootC;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_WeaponGripTargetRootC();

// Static initializer: builds the "P-Grip" name and registers its release at exit.
void init_WeaponGripTargetRootC()
{
    BSFixedString_ctor_char(&WeaponGripTargetRootC, "P-Grip");
    atexit_atonexit(atexit_WeaponGripTargetRootC);
}
}   // namespace ns_init_WeaponGripTargetRootC

// @f4 0x142a6e200
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSAlignBoneModifierInterface {
extern float fHk2BSScaleSC_BSAlignBoneModifierInterface;
extern float fBS2HkScaleSC_BSAlignBoneModifierInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSAlignBoneModifierInterface()
{
    fBS2HkScaleSC_BSAlignBoneModifierInterface = 1.0f / fHk2BSScaleSC_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSAlignBoneModifierInterface

// @f4 0x142a6e220
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface {
extern float DEG_15_BSAlignBoneModifierInterface;
extern float fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface()
{
    fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface = DEG_15_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSAlignBoneModifierInterface

// @f4 0x142a6e240
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface {
extern float DEG_15_BSAlignBoneModifierInterface;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface = DEG_15_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSAlignBoneModifierInterface

// @f4 0x142a6e260
namespace ns_init_Movement_Constants_fSmallAngleS_BSAlignBoneModifierInterface {
extern float DEG_1_BSAlignBoneModifierInterface;
extern float fSmallAngleS_BSAlignBoneModifierInterface;

void init_Movement_Constants_fSmallAngleS_BSAlignBoneModifierInterface()
{
    fSmallAngleS_BSAlignBoneModifierInterface = DEG_1_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSAlignBoneModifierInterface

// @f4 0x142a6e280
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSAlignBoneModifierInterface {
extern float DEG_1_BSAlignBoneModifierInterface;
extern float fSmallAngleSpeedS_BSAlignBoneModifierInterface;

void init_Movement_Constants_fSmallAngleSpeedS_BSAlignBoneModifierInterface()
{
    fSmallAngleSpeedS_BSAlignBoneModifierInterface = DEG_1_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSAlignBoneModifierInterface

// @f4 0x142a6e2a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSAlignBoneModifierInterface {
extern float fBS2HkScaleSC_BSAlignBoneModifierInterface;
extern float vBS2HkScaleSC_BSAlignBoneModifierInterface;
extern float vBS2HkScaleSC_m128_f32_1_BSAlignBoneModifierInterface;
extern float vBS2HkScaleSC_m128_f32_2_BSAlignBoneModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSAlignBoneModifierInterface()
{
    vBS2HkScaleSC_BSAlignBoneModifierInterface = fBS2HkScaleSC_BSAlignBoneModifierInterface;
    vBS2HkScaleSC_m128_f32_1_BSAlignBoneModifierInterface = fBS2HkScaleSC_BSAlignBoneModifierInterface;
    vBS2HkScaleSC_m128_f32_2_BSAlignBoneModifierInterface = fBS2HkScaleSC_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSAlignBoneModifierInterface

// @f4 0x142a6e2d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSAlignBoneModifierInterface {
extern float fHk2BSScaleSC_BSAlignBoneModifierInterface;
extern float vHk2BSScaleSC_BSAlignBoneModifierInterface;
extern float vHk2BSScaleSC_m128_f32_1_BSAlignBoneModifierInterface;
extern float vHk2BSScaleSC_m128_f32_2_BSAlignBoneModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSAlignBoneModifierInterface()
{
    vHk2BSScaleSC_BSAlignBoneModifierInterface = fHk2BSScaleSC_BSAlignBoneModifierInterface;
    vHk2BSScaleSC_m128_f32_1_BSAlignBoneModifierInterface = fHk2BSScaleSC_BSAlignBoneModifierInterface;
    vHk2BSScaleSC_m128_f32_2_BSAlignBoneModifierInterface = fHk2BSScaleSC_BSAlignBoneModifierInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSAlignBoneModifierInterface

// @f4 0x142bc3550
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface {
struct HandleObject
{
    virtual void Destroy(uint32_t flags);
    virtual void ReleaseHandle();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t handleState;
};

static const int32_t handleCount = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[handleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface()
{
    int32_t remaining = handleCount - 1;
    HandleEntry* cursor = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + handleCount;
    do
    {
        HandleObject* object = (--cursor)->object;
        if (object && (_InterlockedDecrement(&object->referenceState) & 0x3ff) == 0)
            object->ReleaseHandle();
    }
    while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSAlignBoneModifierInterface

// @f4 0x142bc35b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAlignBoneModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAlignBoneModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSAlignBoneModifierInterface

// @f4 0x142bc35c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAlignBoneModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAlignBoneModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSAlignBoneModifierInterface

// @f4 0x142bc35d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSAlignBoneModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSAlignBoneModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSAlignBoneModifierInterface

// @f4 0x142bc35e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSAlignBoneModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSAlignBoneModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSAlignBoneModifierInterface

// @f4 0x142bc35f0
namespace ns_atexit_WeaponForeGripTargetRootC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponForeGripTargetRootC;
void BSFixedString_dtor(void *object);

void atexit_WeaponForeGripTargetRootC() { BSFixedString_dtor(&WeaponForeGripTargetRootC); }
}   // namespace ns_atexit_WeaponForeGripTargetRootC

// @f4 0x142bc3600
namespace ns_atexit_WeaponGripTargetRootC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WeaponGripTargetRootC;
void BSFixedString_dtor(void *object);

void atexit_WeaponGripTargetRootC() { BSFixedString_dtor(&WeaponGripTargetRootC); }
}   // namespace ns_atexit_WeaponGripTargetRootC
