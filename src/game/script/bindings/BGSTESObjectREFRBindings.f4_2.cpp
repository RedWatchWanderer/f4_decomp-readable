// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141405770
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_mem_ObjectReference_FindAllReferencesOfType {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T> class NiPointer
{
public:
    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual bool IsBoundObject() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (NiPoint3A)
class NiPoint3A : public NiPoint3
{
public:
    float w;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad030[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class BGSKeyword;
class BGSListForm;
class TESBoundObject;

// The allocator block of an array, cleared on construction.
template <class Allocator> class BSTArrayAllocatorBlock : public Allocator
{
public:
    BSTArrayAllocatorBlock()
    {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
    }
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public BSTArrayAllocatorBlock<Allocator>, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data)
        {
            T* pItem = static_cast<T*>(this->data);
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pItem[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        T* pItem = static_cast<T*>(this->data) + uiIndex;
        if (pItem)
            *pItem = arItem;
    }

    template <class U> uint32_t Add(U aItem);
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arObjects, const NiPoint3& arCenter,
                                                              float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arRefsOut) const;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    TypeInfo() : uiData(0) {}
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }


    void Swap(Variable& arOther)
    {
        TypeInfo kType(arOther.varType);
        arOther.varType = varType;
        varType = kType;
        void* pValue = arOther.value.p;
        arOther.value.p = value.p;
        value.p = pValue;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kNew;
        kNew.varType = arType;
        Swap(kNew);
        kNew.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

// Gathers every bound object of a form list into the object array.
struct BoundObjectListCollector
{
    BSScrapArray<TESBoundObject*>* pObjects;
};

// BGSListForm::ForEachInList with the bound-object-gathering visitor.
void BGSListForm_ForEachInList_lambda_f0f57a00(BGSListForm* apList, BoundObjectListCollector& arVisitor);

extern TES* tes_2;
extern const char string_1243[];

namespace GameScript
{
// src: PC_PDB_2019 0x141405770
BSScript::ArrayWrapper<TESObjectREFR*> mem_ObjectReference_FindAllReferencesOfType(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                                                                    TESObjectREFR* apSelf, TESForm* arg1, float arg2)
{
    BSScript::ArrayWrapper<TESObjectREFR*> kResult(*apVM);
    if (arg1 && (arg1->IsBoundObject() || arg1->cFormType == 0x5e))
    {
        BSScrapArray<TESBoundObject*> objectA(16);
        if (arg1->IsBoundObject())
        {
            objectA.push_back(reinterpret_cast<TESBoundObject*>(arg1));
        }
        else
        {
            BoundObjectListCollector kVisitor = {&objectA};
            BGSListForm_ForEachInList_lambda_f0f57a00(reinterpret_cast<BGSListForm*>(arg1), kVisitor);
        }
        if (objectA.size)
        {
            BSScrapArray<NiPointer<TESObjectREFR> > temparray(128);
            if (tes_2->CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(objectA, apSelf->data.Location, arg2, temparray))
            {
                BSScrapArray<TESObjectREFR*> outrefA(temparray.size);
                for (uint32_t i = 0; i < temparray.size; ++i)
                    outrefA.Add(temparray[i]);
                kResult.ReplaceArray(outrefA, *apVM);
            }
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(string_1243), auiStackID, BSScript::Severity_Error);
    }
    return kResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_ObjectReference_FindAllReferencesOfType
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141405b00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_mem_ObjectReference_FindAllReferencesWithKeyword {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T> class NiPointer
{
public:
    NiPointer(const NiPointer& aRhs)
    {
        T* pObject = aRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual bool IsBoundObject() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (NiPoint3A)
class NiPoint3A : public NiPoint3
{
public:
    float w;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad030[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class BGSKeyword;
class BGSListForm;

// The allocator block of an array, cleared on construction.
template <class Allocator> class BSTArrayAllocatorBlock : public Allocator
{
public:
    BSTArrayAllocatorBlock()
    {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
    }
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public BSTArrayAllocatorBlock<Allocator>, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data)
        {
            T* pItem = static_cast<T*>(this->data);
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pItem[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        T* pItem = static_cast<T*>(this->data) + uiIndex;
        if (pItem)
            *pItem = arItem;
    }

    template <class U> uint32_t Add(U aItem);
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arKeywords, const NiPoint3& arCenter, float afRadius,
                                                      BSScrapArray<NiPointer<TESObjectREFR> >& arRefsOut) const;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    TypeInfo() : uiData(0) {}
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }


    void Swap(Variable& arOther)
    {
        TypeInfo kType(arOther.varType);
        arOther.varType = varType;
        varType = kType;
        void* pValue = arOther.value.p;
        arOther.value.p = value.p;
        value.p = pValue;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kNew;
        kNew.varType = arType;
        Swap(kNew);
        kNew.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

// Gathers every keyword of a form list into the keyword array.
struct KeywordListCollector
{
    BSScrapArray<BGSKeyword*>* pKeywords;
};

// BGSListForm::ForEachInList with the keyword-gathering visitor.
void BGSListForm_ForEachInList_lambda_c7f7a956(BGSListForm* apList, KeywordListCollector& arVisitor);

extern TES* tes_2;
extern const char string_1244[];

namespace GameScript
{
// src: PC_PDB_2019 0x141405b00
BSScript::ArrayWrapper<TESObjectREFR*> mem_ObjectReference_FindAllReferencesWithKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                                                                         TESObjectREFR* apSelf, TESForm* arg1, float arg2)
{
    BSScript::ArrayWrapper<TESObjectREFR*> kResult(*apVM);
    if (arg1 && (arg1->cFormType == 4 || arg1->cFormType == 0x5e))
    {
        BSScrapArray<BGSKeyword*> keywordA(16);
        if (arg1->cFormType == 4)
        {
            keywordA.push_back(reinterpret_cast<BGSKeyword*>(arg1));
        }
        else
        {
            KeywordListCollector kVisitor = {&keywordA};
            BGSListForm_ForEachInList_lambda_c7f7a956(reinterpret_cast<BGSListForm*>(arg1), kVisitor);
        }
        if (keywordA.size)
        {
            BSScrapArray<NiPointer<TESObjectREFR> > temparray(128);
            if (tes_2->CollectAllReferencesWithKeywordsWithinRadius(keywordA, apSelf->data.Location, arg2, temparray))
            {
                BSScrapArray<TESObjectREFR*> outrefA(temparray.size);
                for (uint32_t i = 0; i < temparray.size; ++i)
                    outrefA.Add(temparray[i]);
                kResult.ReplaceArray(outrefA, *apVM);
            }
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(string_1244), auiStackID, BSScript::Severity_Error);
    }
    return kResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_ObjectReference_FindAllReferencesWithKeyword
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141406cf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_mem_ObjectReference_GetLinkedRefChain {
#define BSTARRAY_SPECIAL_MEMBERS

struct TESObjectREFR;
struct BGSKeyword;

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_vftable[];

extern "C" TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR*, BGSKeyword*);
void BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(void*, void*, void*);
void BSFixedString_ctor_void(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*);

struct CachedErrorMsg {
    void* vftable;
    unsigned int** argPtr;
    uint64_t str;
};

struct AllocInit : public BSScrapArrayAllocator {
    AllocInit() {
        heap = 0;
        data = 0;
        capacity = 0;
    }
};

struct BSScrapArray : public AllocInit, public BSTArrayBase {
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void push_back(TESObjectREFR* item) {
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, 8);
        if (idx != (uint32_t)-1) {
            TESObjectREFR** slot = &((TESObjectREFR**)data)[idx];
            if (slot) {
                *slot = item;
            }
        }
    }
    int32_t GetItemIndex(TESObjectREFR* item) const {
        int32_t idx = -1;
        uint32_t count = size;
        uint32_t i = 0;
        if (i < count) {
            TESObjectREFR** p = (TESObjectREFR**)data;
            do {
                if (idx != -1) {
                    return idx;
                }
                if (*p == item) {
                    idx = (int32_t)i;
                }
                ++i;
                ++p;
            } while (i < count);
        }
        return idx;
    }
};

void* GameScript_mem_ObjectReference_GetLinkedRefChain(void* result, void* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSKeyword* arg1, unsigned int arg2)
{
    uint32_t maxCount = arg2;
    if (maxCount > 0x80) {
        unsigned int* pArg2 = &arg2;
        arg2 = 0x80;
        CachedErrorMsg err;
        BSScript_ICachedErrorMessage_ctor(&err);
        err.vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_vftable;
        err.argPtr = &pArg2;
        BSFixedString_ctor_void(&err.str);
        ((void (*)(void*, void*, unsigned int, int))(*(void***)apVM)[60])(apVM, &err, auiStackID, 1);
        BSFixedString_dtor(&err.str);
        BSScript_ICachedErrorMessage_dtor(&err);
        maxCount = arg2;
    }

    BSScrapArray chainA;
    chainA.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&chainA), maxCount, 8);

    TESObjectREFR* cur = TESObjectREFR_GetLinkedRef(apSelf, arg1);
    if (cur) {
        uint32_t curSize = chainA.size;
    loop_top:
        if (curSize < arg2) {
            chainA.push_back(cur);
            cur = TESObjectREFR_GetLinkedRef(cur, arg1);
            if (cur) {
                curSize = chainA.size;
                if (chainA.GetItemIndex(cur) == -1) {
                    goto loop_top;
                }
            }
        }
    }

    *(uint64_t*)result = 0;
    ((int*)result)[0] = 0;
    *((uint64_t*)result + 1) = 0;
    BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(result, &chainA, apVM);
    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetLinkedRefChain
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14141e210
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExtraDataList_ForEachLinkedRefChildPair_lambda_815e26d7 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one GameScript's mem_ObjectReference_GetLinkedRefChildren passes to this ForEachLinkedRefChildPair instance.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the enumerator used here)
enum EXTRA_DATA_TYPE
{
    EXTRA_LINKED_REF_CHILDREN = 0x51
};

class BGSKeyword;
class HandleManager;

// src: PDB 1.10.155 (members, virtual slots 0 and 1)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (base, IncRefCount, DecRefCount, QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    // The low ten bits count the references; the bits from 11 up hold the object's handle entry index.
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, getPtr, the conversion, the arrow, the assignment from an
// object, Acquire, Release and their parameters); an assignment takes the new object through Acquire, stores it, then lets the
// old one go through Release, as the game does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases); a private stand-in until include/ has it
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): an entry index in the low bits, the entry's
// age above it
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor and its parameter, member-wise)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (the nested entry with its members, IsInUse, QAge and IsValid)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // In use: the bit above the index and age bits.
        unsigned int IsInUse() const { return iHandleEntryBits & (1 << 26); }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The header's body: the game keeps it out of line, and this unit's code shows it saw the body. A handle that no
    // longer resolves is cleared.
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiIndex = aHandle.QIndex();
            const unsigned int uiAge = aHandle.QAge();
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(entry.spPointer.m_pObject);
            if (!entry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR>& ahHandle) { Interface::GetSmartPointer(ahHandle, *this); }
};

class ScrapHeap;

// src: PDB 1.10.155 (members, QAllocSize and QBuffer); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (members; QBuffer with the body of the game's own copies 0x14000e7d0); a private stand-in until
// include/ has it
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty, as the game's own copies of this instance are (0x1400a8050,
// 0x1400ab040)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty, as the game's own copies of this instance are (0x1400a8120,
// 0x1400ab0d0)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, QEmpty, begin, end, operator[], Add,
// AddUninitialized and ConstructItems with their parameters); the inline members with their bodies as the template
// defines them; an empty array gives null iterators, as the game's own copies of begin and end do (0x1400149a0,
// 0x1400149c0)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare, with the body of its copy 0x140014810
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (the comparison and its parameters)
template <class Item, class Sought>
struct ArrayEqualFunctor
{
    bool operator()(const Item& arOne, const Sought& arTwo) const { return arOne == arTwo; }
};

// src: PDB 1.10.155 (Find with its parameters)
template <class Item, class EqualFunctor, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const EqualFunctor& arFunctor)
{
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = aiStartIndex; i < arArray.size && index == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            index = i;
    }
    return index;
}

// src: PDB 1.10.155 (Find with its parameters)
template <class Item, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<Item, Sought>());
}

// src: PDB 1.10.155 (AddUnique with its parameters)
template <class Item, class BlockAllocator>
unsigned int AddUnique(BSTArray<Item, BlockAllocator>& arArray, const Item& arValue)
{
    unsigned int index = Find(arArray, arValue);
    if (index == 0xFFFFFFFF)
        index = arArray.Add(arValue);
    return index;
}

// src: PDB 1.10.155 (LockForRead and UnlockRead); a private stand-in until include/ has it
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the read-lock policy of the shared header's BSAutoLock
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForRead(); }
    static void Unlock(T& aLock) { aLock.UnlockRead(); }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (members, GetExtraData and its parameter); a private stand-in until include/ has it
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, members, the nested child type with its members); a private stand-in until include/ has it
class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        BGSKeyword* pKeyword;
        BSPointerHandle<TESObjectREFR> hREFR;
    };

    BSTSmallArray<LinkedRefChild, 1> LinkedChildrenA;
};

// src: PDB 1.10.155 (base, members, GetExtraData and its parameter, the member template ForEachLinkedRefChildPair and its
// parameter); GetExtraData with the body of its own copy 0x1400436a0 (the lock is mutable: the const member locks it);
// a private stand-in until include/ has it
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }

    template <class PairFunctor>
    void ForEachLinkedRefChildPair(const PairFunctor& arFunc);

    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its
// parameters and local; the closure's name is ours): mem_ObjectReference_GetLinkedRefChildren's lambda, which gathers,
// once each, the linked children whose keyword is the one asked for
struct LinkedRefChildCollector
{
    LinkedRefChildCollector(BGSKeyword*& arg1, BSScrapArray<TESObjectREFR*>& childrenA) : arg1(arg1), childrenA(childrenA)
    {
    }

    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword, BSPointerHandle<TESObjectREFR> ahLinkedRef) const
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahLinkedRef);
        if (spref && apKeyword == arg1)
            AddUnique(childrenA, spref.getPtr());
        return BSContainer::Continue;
    }

    BGSKeyword*& arg1;
    BSScrapArray<TESObjectREFR*>& childrenA;
};

// The instance is written as its explicit specialization; the body is the template's. Each linked child of the list is
// passed to the functor, keyword and handle, while it answers Continue.
template <>
void ExtraDataList::ForEachLinkedRefChildPair<LinkedRefChildCollector>(const LinkedRefChildCollector& arFunc)
{
    ExtraLinkedRefChildren* pextra = static_cast<ExtraLinkedRefChildren*>(GetExtraData(EXTRA_LINKED_REF_CHILDREN));
    if (pextra)
    {
        for (ExtraLinkedRefChildren::LinkedRefChild& child : pextra->LinkedChildrenA)
        {
            if (arFunc(child.pKeyword, child.hREFR) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChildPair_lambda_815e26d7
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
