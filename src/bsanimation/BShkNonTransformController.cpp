// Functions of bsanimation/BShkNonTransformController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "shared/FactoryCreator.h"
#include "shared/TableEntry.h"
#include "NiAVObject.h"
#include "types/BSUtilities.h"
#include "types/BShkNonTransformController.h"

// @f4 0x1416e6880  bsanimation/BShkNonTransformController.cpp:100
namespace ns_BShkNonTransformController_ConstructionInfo_ParseName {
class BShkNonTransformController {
public:
    class ConstructionInfo {
    public:
        const hkStringPtr& rName;
        NiAVObject* pRoot;
        unsigned int uiSource;
        char cTypeA[32];
        char cParamA[32];
        char cTargetA[64];
        void ParseName();
    protected:
        static bool SetString(char* dest, const char* src, unsigned int len, unsigned int size);
    };
};

// src: PC_PDB_2019 0x1416e6880
void BShkNonTransformController::ConstructionInfo::ParseName()
{
    const hkStringPtr& input = rName;
    char* targetText = cTargetA;
    char* parameterText = cParamA;
    char* typeText = cTypeA;
    cTargetA[0] = 0;
    cParamA[0] = 0;
    cTypeA[0] = 0;
    const char* pname = input;
    const char* first = 0;
    const char* ptargetDelim = 0;
    const char* ptemp = pname;
    for (;;) {
        char ch = *ptemp;
        if (!ch) return;
        if (ch == ':') { first = ptemp; break; }
        ++ptemp;
    }
    const char* ptypeDelim = first + 1;
    ptemp = first + 1;
    for (; *ptemp; ++ptemp) {
        if (*ptemp == ':') { ptargetDelim = ptemp; break; }
    }
    if (first && SetString(typeText, pname, (unsigned int)(first - pname), 32))
    {
        if (ptargetDelim)
        {
            SetString(targetText, ptypeDelim, (unsigned int)(ptargetDelim - ptypeDelim), 64);
            SetString(parameterText, ptargetDelim + 1, 31, 32);
        }
        else
        {
            SetString(targetText, ptypeDelim, 63, 64);
        }
    }
}
}   // namespace ns_BShkNonTransformController_ConstructionInfo_ParseName

// @f4 0x1416e6990  bsanimation/BShkNonTransformController.cpp:177
bool BSStringUtilities_FindStrippedEnds(const char* text, size_t* start, size_t* end);

// Copies a string into a local buffer, trims it and copies the trimmed text out when it fits.
bool BShkNonTransformController_ConstructionInfo_SetString(char* apDest, const char* apSource, uint32_t auiCount, uint32_t auiSize)
{
    apDest[0] = 0;

    bool bres = auiCount < 0x7f;
    if (bres)
    {
        char ctempA[0x80];
        size_t copyLength = auiCount;
        strncpy_s(ctempA, copyLength + 1, apSource, copyLength);
        ctempA[copyLength] = 0;

        size_t uistart;
        size_t uiend;
        bres = BSStringUtilities_FindStrippedEnds(ctempA, &uistart, &uiend);
        if (bres)
        {
            size_t uisrcSize = uiend - uistart + 1;
            bres = uisrcSize < auiSize - 1;
            if (bres)
            {
                strncpy_s(apDest, uisrcSize + 1, ctempA + uistart, uisrcSize);
                apDest[uisrcSize] = 0;
            }
        }
    }
    return bres;
}

// @f4 0x1416e6a60  bsanimation/BShkNonTransformController.cpp:55
namespace ns_BShkNonTransformController_Create_hkStringPtr {
class NiAVObject;
struct ConstructionInfo
{
    void* rName;
    void* pRoot;
    int uiSource;
    char name[128];
};

struct Object;
struct BShkNonTransformController;

struct Object
{
    virtual void vf0();
    virtual BShkNonTransformController* Create();
};

struct BShkNonTransformController
{
    virtual void* vf0(uint32_t);
    virtual bool Init(ConstructionInfo*);
};

void* BSTSingletonImplicit_QInstance_BShkNonTransformController() throw();
void BShkNonTransformController_ConstructionInfo_ParseName(ConstructionInfo*) throw();
Object* BSTFactoryManager_GetFactory_BShkNonTransformController(void*, void*) throw();
void* BSFixedString_ctor_char(BSFixedString*, const char*) throw();
void BSFixedString_dtor(BSFixedString*) throw();

BShkNonTransformController* BShkNonTransformController_Create_hkStringPtr(void* arName, unsigned int auiSource, NiAVObject* apRoot)
{
    ConstructionInfo cinfo;
    cinfo.rName = arName;
    BShkNonTransformController_ConstructionInfo_ParseName(&cinfo);
    cinfo.uiSource = auiSource;
    cinfo.pRoot = apRoot;
    BSFixedString tmp3;
    void* result2 = BSFixedString_ctor_char(&tmp3, cinfo.name);
    BShkNonTransformController* result = 0;
    void* result3 = BSTSingletonImplicit_QInstance_BShkNonTransformController();
    Object* result4 = BSTFactoryManager_GetFactory_BShkNonTransformController(result3, result2);
    if (result4 != 0)
    {
        result = result4->Create();
    }
    BSFixedString_dtor(&tmp3);
    if (result != 0)
    {
        if (!result->Init(&cinfo))
        {
            result->vf0(1);
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_BShkNonTransformController_Create_hkStringPtr

// @f4 0x1416e6b30  bsanimation/BShkNonTransformController.cpp:68
namespace ns_BShkNonTransformController_Create_ConstructionInfo {
struct ConstructionInfo
{
    uint64_t rName;
    uint64_t pRoot;
    uint32_t uiSource;
    char name[4];
};

struct LocalBSFixedString
{
    const char* pData;
};

struct BShkNonTransformController
{
    virtual void release(int flags) = 0;
    virtual bool accepts(ConstructionInfo* context) = 0;
};

struct Resolver
{
    virtual void unk00() = 0;
    virtual BShkNonTransformController* Create() = 0;
};

LocalBSFixedString* BSFixedString_ctor_char(LocalBSFixedString* string, const char* text);
void BSFixedString_dtor(LocalBSFixedString* string);
void* BSTSingletonImplicit_QInstance_BShkNonTransformController();
Resolver* BSTFactoryManager_GetFactory_BShkNonTransformController(void* manager, LocalBSFixedString* name);

BShkNonTransformController* BShkNonTransformController_Create_ConstructionInfo(ConstructionInfo* arInfo)
{
    LocalBSFixedString name;
    LocalBSFixedString* namePtr = BSFixedString_ctor_char(&name, arInfo->name);
    BShkNonTransformController* handler = 0;
    Resolver* resolver = BSTFactoryManager_GetFactory_BShkNonTransformController(BSTSingletonImplicit_QInstance_BShkNonTransformController(), namePtr);
    if (resolver != 0)
        handler = resolver->Create();
    BSFixedString_dtor(&name);
    if (handler != 0)
    {
        if (!handler->accepts(arInfo))
        {
            void** vtable = *(void***)handler;
            ((void(*)(BShkNonTransformController*, int))vtable[0])(handler, 1);
            handler = 0;
        }
    }
    return handler;
}
}   // namespace ns_BShkNonTransformController_Create_ConstructionInfo

// @f4 0x1416e6bd0  bsanimation/BShkNonTransformController.cpp:35

uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

inline uint32_t decref_16(uint8_t * oldTarget, uint8_t * newTarget)
{
    uint32_t count = _InterlockedDecrement((long *)&*newTarget);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)oldTarget + 8))(oldTarget);
    }
    return count;
}

// src: PC_PDB_2019 0x1416e6bd0
bool BShkNonTransformController::FindTarget(char const * apName, NiAVObject * apRoot)
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)apName;
    uint8_t * a2 = (uint8_t *)apRoot;
    uint8_t *oldTarget;
    uint8_t *v2;
    uint8_t *newTarget;
    uint64_t home_10;

    if ((a1 != nullptr) && (*a1 != '\0')) {
        v2 = (uint8_t *)BSFixedString_ctor_char((uint8_t *)(&home_10),a1);
        newTarget = ((uint8_t *)(BSUtilities::GetObjectByName((NiAVObject *)(a2), *(BSFixedString const *)(v2), true, true)));
        oldTarget = *(uint8_t **)(self + 0x10);
        if (oldTarget != newTarget) {
            if (newTarget != nullptr) {
                _InterlockedIncrement((long *)&*(int *)(newTarget + 8));
            }
            *(uint8_t **)(self + 0x10) = newTarget;
            if (oldTarget != nullptr) {
                newTarget = oldTarget + 8;
                decref_16(oldTarget, newTarget);
            }
        }
        BSFixedString_dtor((uint8_t *)(&home_10));
    }
    return *(int64_t *)(self + 0x10) != 0;
}

// @f4 0x1416e6c50  bscore/BSTScatterTable.h:342
struct Resource;
struct ResourceKey;

struct ResourceEntry
{
    const ResourceKey* Key;
    Resource* Value;
    ResourceEntry* pNext;
};

struct ResourceTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ResourceEntry* chainEnd;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkNonTransformController(ResourceEntry* apTable, uint32_t auiHashValue, const ResourceKey* const& aKey, Resource*& aValue);
};

bool ResourceTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkNonTransformController(ResourceEntry* apTable, uint32_t auiHashValue, const ResourceKey* const& aKey, Resource*& aValue)
{
    ResourceEntry* found = 0;
    if (apTable)
    {
        size_t bucket = size_t(capacity - 1) & size_t(auiHashValue);
        ResourceEntry* entry = apTable + bucket;
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != chainEnd);
        }
    }

    bool present = found != 0;
    if (present)
        aValue = found->Value;
    return present;
}

// @f4 0x1416e6ce0  bssystem/bstcreatefactory.h:79
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_BShkNonTransformController();
FactoryCreator* BSTFactoryManager_GetFactory_BShkNonTransformController(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BShkNonTransformController(BSTSingletonImplicit_QInstance_BShkNonTransformController(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}

// @f4 0x1416e6d30  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkNonTransformController_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkNonTransformController_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}

// @f4 0x1416e6d90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BShkNonTransformController {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry { uint64_t Key; void* Value; BSTScatterTableEntry* pNext; };

struct BSTScatterTableBase {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;
    uint8_t pad18[0x300];
    BSTScatterTableEntry* pTable;

    __forceinline BSTScatterTableEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry* result = 0;
        if (pTable) {
            BSTScatterTableEntry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet(BSTScatterTableBase* table, const uint64_t& aKey, void*& aValue)
{
    BSTScatterTableEntry* entry = table->find(aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->Value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BShkNonTransformController

// @f4 0x1416e6e30  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BShkNonTransformController {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry { uint64_t Key; void* Value; BSTScatterTableEntry* pNext; };

struct BSTStaticHashMapBase_ScatterTableType {
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;
    uint8_t pad18[0x300];
    BSTScatterTableEntry* pTable;

    __forceinline BSTScatterTableEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        BSTScatterTableEntry* result = 0;
        if (pTable) {
            BSTScatterTableEntry* e = &pTable[hash & (uiSize - 1)];
            if (e && e->pNext) {
                do {
                    if (e->Key == key) { result = e; break; }
                    e = e->pNext;
                } while (e && e != pTerminator);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    BSTStaticHashMapBase_ScatterTableType table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    BSTScatterTableEntry* e = table->table.find(arName);
    if (e)
        value = e->Value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BShkNonTransformController
