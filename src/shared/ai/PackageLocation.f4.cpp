// Functions of shared/ai/PackageLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140727d70
namespace ns_PackageLocation_GetDescription {
class BGSBaseAlias;
class BGSPackageDataList;
class BSFixedString;
class IPackageData;
class TESCustomPackageData;
class BSString;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual const char* GetEditorID();
    char pad08[0x12];
    unsigned char formType;
    char pad1b[5];
};

class TESObjectCELL : public TESForm {};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
};

class TESQuest : public TESForm {};

class TESPackage : public TESForm {
public:
    char pad20[0x70 - 0x20];
    TESQuest* pQuest;
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};

class BSPointerHandle {
public:
    BSPointerHandle(unsigned h = 0) : handle(h) {}
    unsigned handle;
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr;
bool ResolveHandle(const unsigned*, SmartPtr&);
struct SmartPtr {
    TESObjectREFR* p;
    __forceinline SmartPtr(const unsigned* ahHandle) : p(0) { ResolveHandle(ahHandle, *this); }
    ~SmartPtr() { if (p) p->DecRefCount(); }
    void Set(TESObjectREFR* value) {
        TESObjectREFR* old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

bool ResolveHandle(const unsigned* ahHandle, SmartPtr& out)
{
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out.Set(static_cast<TESObjectREFR*>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (out.p->refCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString* self, const char* apString, unsigned __int64 auiMaxLen);
extern BGSBaseAlias* TESQuest_GetAlias_u_int(const TESQuest* self, unsigned aiAliasID);
extern const char* BSFixedString_QString(const BSFixedString* self);
extern TESCustomPackageData* TESPackage_GetCustomPackageData(const TESPackage* self);
extern IPackageData* BGSPackageDataList_GetByUID(const BGSPackageDataList* self, unsigned char aiUid);
extern const char* TESCustomPackageData_GetName(const TESCustomPackageData* self, const IPackageData* apPackData);
extern int FormatBSString(BSString*, const char*, ...);
extern const char* PackageInterruptLocation_Names[];

class BGSBaseAlias {
public:
    char pad00[8];
    BSFixedString* NamePtr() { return reinterpret_cast<BSFixedString*>(pad00 + 8); }
    char name[8];
};
class TESCustomPackageData {
public:
    char pad00[8];
    char dataList[8];
};

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class PackageLocation : public IAIWorldLocationHandle {
public:
    void GetDescription(BSString& aString, TESForm* pparentForm) const;
    unsigned GetRadius() const {
        switch (eLocType) {
        case -1:
        case 1:
        case 13:
            return 0;
        default:
            return iRad;
        }
    }
    char eLocType;
    unsigned iRad;
    unsigned uiRefCollectionIndex;
    union {
        TESForm* pObject;
        unsigned iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        unsigned uiAliasID;
        unsigned char uiPackDataUID;
    };
};

// src: PC_PDB_2019 0x140727d70
void PackageLocation::GetDescription(BSString& aString, TESForm* pparentForm) const {
    switch (eLocType) {
    case 0: {
        unsigned hRef = BSUntypedPointerHandle_21_5_hNull;
        if (eLocType == 0)
            hRef = iRefHandle;
        SmartPtr spref(&hRef);
        TESObjectCELL* cell = spref.p ? spref.p->parentCell : 0;
        const char* refName = "(none)";
        const char* cellName = cell ? cell->GetEditorID() : refName;
        if (spref.p)
            refName = spref.p->GetEditorID();
        FormatBSString(&aString, "'%s' in '%s' radius %u", refName, cellName, GetRadius());
        break;
    }
    case 1: {
        const char* cellName = (eLocType == 1 && pCell) ? pCell->GetEditorID() : "(none)";
        FormatBSString(&aString, "In cell '%s'", cellName);
        break;
    }
    case 2:
        FormatBSString(&aString, "Near package start location, radius %u", GetRadius());
        break;
    case 3:
        FormatBSString(&aString, "Near editor location, radius %u", GetRadius());
        break;
    case 13:
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&aString, "Entire editor-location cell.", 0);
        break;
    case 4:
    case 5:
        break;
    case 6: {
        const char* none = "";
        const char* keywordName = (eLocType == 6 && pLocForm) ? pLocForm->GetEditorID() : none;
        TESForm* keyword = eLocType == 6 ? pLocForm : 0;
        unsigned radius = GetRadius();
        const char* sep = keyword ? ", keyword " : none;
        FormatBSString(&aString, "Near linked reference, radius %u%s%s", radius, sep, keywordName);
        break;
    }
    case 7:
        FormatBSString(&aString, "At package location, radius %u", GetRadius());
        break;
    case 8:
    case 9:
    case 14: {
        const char* aliasName = "<error! non-quest pkg>";
        if (pparentForm && pparentForm->formType == 0x52) {
            TESQuest* quest = static_cast<TESPackage*>(pparentForm)->pQuest;
            if (quest) {
                BGSBaseAlias* alias = TESQuest_GetAlias_u_int(quest, uiAliasID);
                aliasName = alias ? BSFixedString_QString(alias->NamePtr()) : "<NONE>";
            }
        }
        if (eLocType == 14)
            FormatBSString(&aString, "Alias: %s [item #%u], radius %u", aliasName, uiRefCollectionIndex, iRad);
        else
            FormatBSString(&aString, "Alias: %s, radius %u", aliasName, GetRadius());
        break;
    }
    case 10:
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&aString, PackageInterruptLocation_Names[(int)iRefHandle], 0);
    case 11: {
        const char* targetName = "<Target>";
        if (pparentForm && pparentForm->formType == 0x52) {
            TESCustomPackageData* custom = TESPackage_GetCustomPackageData(static_cast<TESPackage*>(pparentForm));
            if (custom) {
                const char* name = TESCustomPackageData_GetName(custom, BGSPackageDataList_GetByUID(reinterpret_cast<BGSPackageDataList*>(custom->dataList), uiPackDataUID));
                targetName = name ? name : "<NONE>";
            }
        }
        FormatBSString(&aString, "Target: %s, radius %u", targetName, GetRadius());
        break;
    }
    case 12:
        FormatBSString(&aString, "Near Self, radius %u", GetRadius());
        break;
    }
}
}   // namespace ns_PackageLocation_GetDescription
