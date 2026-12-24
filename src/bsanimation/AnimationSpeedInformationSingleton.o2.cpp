// Functions of bsanimation/AnimationSpeedInformationSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x14164ae90
namespace ns_AnimationSpeedInformationSingleton_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_201[];
extern void* BSTSingletonSDMBase_pinstanceS_325;
void* AnimationSpeedInformationHelperSingleton_ctor(void*);

void AnimationSpeedInformationSingleton_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_325 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_325 = AnimationSpeedInformationHelperSingleton_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_201);
    }
}
}   // namespace ns_AnimationSpeedInformationSingleton_InitSDM

// @f4 0x14164aec0
namespace ns_AnimationSpeedInformationSingleton_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_325;

void BSTScatterTableBase_dtor_AnimationSpeedInformationSingleton(void* ptr);

void AnimationSpeedInformationSingleton_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_325)
    {
        BSTScatterTableBase_dtor_AnimationSpeedInformationSingleton((char*)BSTSingletonSDMBase_pinstanceS_325 + 0x10);
        BSTSingletonSDMBase_pinstanceS_325 = NULL;
    }
}
}   // namespace ns_AnimationSpeedInformationSingleton_KillSDM

// @f4 0x14164aef0
namespace ns_AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath {
// src: reasoned name

extern unsigned char AnimationSpeedInformationRelativePathSC[];

void* AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath()
{
    return AnimationSpeedInformationRelativePathSC;
}
}   // namespace ns_AnimationSpeedInformationSingleton_GetAnimationSpeedInformationDataRelativePath

// @f4 0x14164af00
namespace ns_AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType {
extern char AnimationSpeedInformationDBDataNameSC;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType() const;
};

const void* BGSProcedureRangeExecState::AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType() const
{
    return &AnimationSpeedInformationDBDataNameSC;
}
}   // namespace ns_AnimationSpeedInformationSingleton_AnimationSpeedInformationDBDataType

// @f4 0x14164af10
namespace ns_AnimationSpeedInformationSingleton_GetSpeedInformationForSubgraph {
extern void* BSTSingletonSDMBase_pinstanceS_325;
void* AnimationSpeedInformationHelperSingleton_GetSpeedInformationForSubgraph(void* manager, void* argument);

void* AnimationSpeedInformationSingleton_GetSpeedInformationForSubgraph(void* argument)
{
    void* manager = BSTSingletonSDMBase_pinstanceS_325;
    if (manager != NULL)
    {
        return AnimationSpeedInformationHelperSingleton_GetSpeedInformationForSubgraph(manager, argument);
    }
    return NULL;
}
}   // namespace ns_AnimationSpeedInformationSingleton_GetSpeedInformationForSubgraph

// @f4 0x14164af30
namespace ns_AnimationSpeedInformationSingleton_QueueSpeedInformationForSubgraph {
extern char string_2;
extern char AnimationSpeedInformationDBDataNameSC;

// Fixed-size text buffer used to build the animation speed info path.
class FixedStringBuffer260
{
public:
    FixedStringBuffer260() : m_text(0), m_length(0) {}

    const char* c_str() const { return m_text ? m_text : &string_2; }

    char m_buffer[260];    // 0x000 inline character storage
    char* m_text;          // 0x108 formatted text, null while empty
    uint32_t m_length;     // 0x110
    uint32_t m_capacity;   // 0x114
    void* m_allocator;     // 0x118
};

int FormatFixedString260(FixedStringBuffer260* buffer, const char* format, ...);

int FilePathUtilities_Join(const char* directory, const char* fileName, FixedStringBuffer260* path);

int BShkbHkxDB_QueuedHandles_AddRequest(void* object, const char* path, uint32_t flags, void* param);

// AnimationSpeedInformationSingleton_QueueSpeedInformationForSubgraph: builds Meshes\AnimTextData\AnimationSpeedInfo\<id>.txt and loads it.
void AnimationSpeedInformationSingleton_QueueSpeedInformationForSubgraph(const uint64_t* formID, void* object)
{
    FixedStringBuffer260 name;
    FixedStringBuffer260 path;

    FormatFixedString260(&name, "%llu.txt", *formID);
    FilePathUtilities_Join("Meshes\\AnimTextData\\AnimationSpeedInfo", name.c_str(), &path);
    BShkbHkxDB_QueuedHandles_AddRequest(object, path.c_str(), 0, &AnimationSpeedInformationDBDataNameSC);
}
}   // namespace ns_AnimationSpeedInformationSingleton_QueueSpeedInformationForSubgraph

// @f4 0x14164aff0
namespace ns_lambda_b83431ba_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_b83431ba_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_b83431ba_operator_call
