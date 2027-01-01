// Functions of game/ai/animation/BSAlignBoneModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140833c90  game/ai/animation/BSAlignBoneModifierInterface.cpp:56
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void* data;
};

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint8_t BSConnectPoint_Parents_TagS;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct UnkEntry
{
    void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }

    long uiRefCount;
    uint32_t unk04;
    BSFixedString ParentName;
    BSFixedString Name;
};

class UnkEntryPtr
{
public:
    ~UnkEntryPtr()
    {
        UnkEntry* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->uiRefCount) == 0)
            delete entry;
    }

    UnkEntryPtr& operator=(UnkEntryPtr&& other)
    {
        if (pPtr != other.pPtr)
        {
            UnkEntry* old = pPtr;
            pPtr = other.pPtr;
            other.pPtr = old;
        }
        return *this;
    }

    UnkEntry* pPtr;
};

class UnkTable
{
public:
    UnkEntryPtr BSConnectPoint_Parents_FindMatch_BSFixedString(const BSFixedString& name, uint64_t arg);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t count;
};

struct UnkHolder
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    void** m_kChildren_m_pBase;
    uint32_t unk130;
    uint16_t m_kChildren_m_usESize;
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual UnkHolder* IsNode();
};

NiObject* BSUtilities_GetObjectByName(void* root, void* key, bool flag, bool flag2);
UnkTable* NiObjectNET_GetExtraData(void* object, void* key);

void GetWeaponGripConnectParent(void* apWeaponBone, void* arWeapGripNameC, const char* apTargetBoneNameC, void** arpGripObject, UnkEntryPtr* arpConnectParentC)
{
    NiObject* object = BSUtilities_GetObjectByName(apWeaponBone, arWeapGripNameC, true, true);
    UnkHolder* pgripNode;
    *arpGripObject = object && (pgripNode = object->IsNode()) != 0 && pgripNode->m_kChildren_m_usESize != 0 ? pgripNode->m_kChildren_m_pBase[0] : 0;
    if (*arpGripObject)
    {
        UnkTable* pconnectParentsC = NiObjectNET_GetExtraData(*arpGripObject, &BSConnectPoint_Parents_TagS);
        if (pconnectParentsC && pconnectParentsC->count != 0)
            *arpConnectParentC = pconnectParentsC->BSConnectPoint_Parents_FindMatch_BSFixedString(BSFixedString(apTargetBoneNameC), 0);
    }
}
