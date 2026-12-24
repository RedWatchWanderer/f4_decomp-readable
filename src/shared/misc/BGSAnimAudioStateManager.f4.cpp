// Functions of shared/misc/BGSAnimAudioStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <string.h>
#include <new>

// @f4 0x14016d160
namespace ns_lambda_0761635c_operator_call {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The captures of the lambda that drops the sounds the reference no longer plays: the reference, by reference.
struct Unknown14016def0Lambda {
    explicit Unknown14016def0Lambda(NiPointer<TESObjectREFR>& arspRef) : rspRef(arspRef) {}

    NiPointer<TESObjectREFR>& rspRef;
};

// The sounds of one reference by animation event name.  src: PC_PDB_2019 (BSTScatterTable<BSFixedString,BSTSmartPointer<AnimSoundEntry> >), modding community (layout)
class Unknown_SoundTable {
public:
    // src: PC_PDB_2019 0x14016def0 (BSTScatterTableBase<...>::ConditionalRemoveImpl<lambda>)
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d39bfce(const Unknown14016def0Lambda& aFunctor);

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    void* sentinel;
    void* unk20;
    void* entries;
};

// The animation sounds of one reference.  src: PC_PDB_2019 (RefAnimSounds, in an anonymous namespace)
class Unknown_RefAnimSounds {
public:
    // src: PC_PDB_2019 0x1401710c0 (RefAnimSounds::StopAllSounds)
    void RefAnimSounds_StopAllSounds();

    uint32_t uiRefCount;
    Unknown_SoundTable kSounds;
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<RefAnimSounds,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// The lambda that updates the sounds of each reference; it has no captures.
struct Unknown14016d160Lambda {
    // Drops the sounds a live reference no longer plays, or stops all of them and removes a reference that is gone.
    BSContainer::ForEachResult lambda_0761635c_operator_call(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSTSmartPointer<Unknown_RefAnimSounds>& arspSounds, bool& arRemoveRef) const;
};

// src: PC_PDB_2019 0x14016d160 (a lambda's operator())
BSContainer::ForEachResult Unknown14016d160Lambda::lambda_0761635c_operator_call(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSTSmartPointer<Unknown_RefAnimSounds>& arspSounds, bool& arRemoveRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        arspSounds->kSounds.BSTScatterTableBase_ConditionalRemoveImpl_lambda_0d39bfce(Unknown14016def0Lambda(spref));
    } else {
        arspSounds->RefAnimSounds_StopAllSounds();
        arRemoveRef = true;
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_lambda_0761635c_operator_call

// @f4 0x14016d490
namespace ns_GetDescriptorForTag {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSSoundDescriptorForm;
class TESActorBase;
class EquippedItem;

// src: PC_PDB_2019 (BSFixedString, 8 bytes)
class BSFixedString
{
public:
    const char* QString() const;

    void* pData;
};

// src: PC_PDB_2019 (TESBoundObject: GetSoundForTag in vtable slot 93)
class TESBoundObject : public TESForm
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString& arTag) const;   // slot 93 (+0x2e8)
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESActorBase* GetLevCreaTemplate(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase : public TESBoundObject
{
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(const char* apName);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, spExtraList at 0x100)
class TESObjectREFR : public TESForm
{
public:
    char cBases[0xe0 - sizeof(TESForm)];
    TESBoundObject* pObjectReference;
    char cData[0x18];
    ExtraDataList* spExtraList;
};

class AIProcess;

// src: PC_PDB_2019 (Actor: pCurrentProcess at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cActor[0x300 - sizeof(TESObjectREFR)];
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

    AIProcess* pCurrentProcess;
};

namespace
{
    // The sound lookup run on each equipped weapon.
    struct SoundForTagFunctor
    {
        BGSSoundDescriptorForm*& rpSound;
        const BSFixedString& rTag;
    };

}

// Passes the equipped items of one form type to the functor.
template <class F>
struct EquippedTypeFilter
{
    const unsigned char& rcType;
    const F* const& rpFunctor;
};

void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(BSTArray<EquippedItem>* apItems, const EquippedTypeFilter<SoundForTagFunctor>& arFilter);   // BSTArray<EquippedItem>::ForEach<lambda>

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    BSSpinLock* GetEquippedItemArrayLock();                  // AIProcess::GetEquippedItemArray (its lock)
    BSTArray<EquippedItem>* GetEquippedItemArray();      // AIProcess::GetEquippedItemArray

    // Runs the functor on the equipped items of a form type, under the equipped items' lock.
    template <class F>
    void ForEachEquippedItemOfType(unsigned char acType, const F& arFunctor)
    {
        const F* const pFunctor = &arFunctor;
        BSAutoLock<BSSpinLock> kLock(GetEquippedItemArrayLock());
        BSTArray<EquippedItem>* pItems = GetEquippedItemArray();
        if (pItems)
        {
            const EquippedTypeFilter<F> kFilter = { acType, pFunctor };
            BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(pItems, kFilter);
        }
    }
};

namespace
{
    // The sound for the tag: from the actor's equipped weapon, else from its base object, else the sound named by the tag.
    // src: PC_PDB_2019 0x14016d490
    BGSSoundDescriptorForm* GetDescriptorForTag(TESObjectREFR& arRef, const BSFixedString& arTag)
    {
        BGSSoundDescriptorForm* psound = 0;
        Actor* pActor = arRef.cFormType == 0x41 ? static_cast<Actor*>(&arRef) : 0;
        AIProcess* pProcess = pActor ? pActor->GetCurrentProcess() : 0;
        if (pProcess)
        {
            const SoundForTagFunctor kFunctor = { psound, arTag };
            pProcess->ForEachEquippedItemOfType(0x2b, kFunctor);
        }
        if (!psound)
        {
            TESBoundObject* pObject = arRef.spExtraList->GetLevCreaTemplate(0);
            if (!pObject)
                pObject = arRef.pObjectReference;
            psound = pObject ? pObject->GetSoundForTag(arTag) : 0;
            if (!psound)
                psound = BGSAudio::GetSoundDescriptor(arTag.QString());
        }
        return psound;
    }
}
}   // namespace ns_GetDescriptorForTag

// @f4 0x14016ec10
namespace ns_BSStringUtilities_Split_BSFixedString_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The empty string.
extern const char string_2[];

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer members)
class MemoryManager {
public:
    // A block of scrap memory freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* pString;
};

// A BSTArray<BSFixedString, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_Array {
    // BSTArray<BSFixedString,BSScrapArrayAllocator>::Add, out of line.  src: PC_PDB_2019 0x140039980
    uint32_t BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton(BSFixedString&& amValue);

    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(BSFixedString&& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Splits the string at every character of apSplitOn into arSplitStrings; with abAllowEmptyFields, separators that
// follow each other, and separators at either end, give empty strings.
// src: PC_PDB_2019 0x14016ec10 (BSStringUtilities::Split<BSFixedString,BSScrapArrayAllocator>)
void BSStringUtilities_Split_BSFixedString_BSScrapArrayAllocator(const char* apString, const char* apSplitOn, Unknown_Array& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t length = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(length, 8);
    char* text = static_cast<char*>(buff.pPtr);
    strcpy_s(text, length, apString);
    arSplitStrings.Clear();
    if (abAllowEmptyFields && length > 1 && apSplitOn && *apString == *apSplitOn) {
        arSplitStrings.BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton(BSFixedString(string_2));
    }
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, apSplitOn, &ptokContext); token; token = strtok_s(nullptr, apSplitOn, &ptokContext)) {
        arSplitStrings.Push(BSFixedString(token));
        if (abAllowEmptyFields) {
            while (*ptokContext && strchr(apSplitOn, *ptokContext)) {
                *ptokContext = '\0';
                arSplitStrings.Push(BSFixedString(ptokContext));
                ++ptokContext;
            }
        }
    }
    if (abAllowEmptyFields && length > 1 && strchr(apSplitOn, apString[length - 2])) {
        arSplitStrings.BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton(BSFixedString(string_2));
    }
}
}   // namespace ns_BSStringUtilities_Split_BSFixedString_BSScrapArrayAllocator

// @f4 0x14016ff00
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSAnimAudioStateManager {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    BSFixedString(const BSFixedString& aOther);
};

// A reference counted object whose count is its first field.  src: reasoned name
struct RefCountedObject {
    volatile long refCount;  // +0x00
};

// A pointer that adds a reference when copied.  src: reasoned name
struct RefPointer {
    RefCountedObject* object;  // +0x00

    RefPointer(const RefPointer& aOther)
    {
        object = aOther.object;
        if (aOther.object)
            _InterlockedIncrement(&aOther.object->refCount);
    }
};

// What the initializer fills in.  src: reasoned name
struct InitTarget {
    BSFixedString name;   // +0x00
    RefPointer pointer;   // +0x08
    void* value;          // +0x10

    InitTarget(void* aValue, const BSFixedString& aName, const RefPointer& aPointer)
        : name(aName), pointer(aPointer), value(aValue)
    {
    }
};

// Constructs the target in place from a value, a name and a shared pointer.
// src: reasoned name
void InitTarget_Construct(InitTarget* self, void* value, const BSFixedString& name, const RefPointer& pointer)
{
    new (self) InitTarget(value, name, pointer);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSAnimAudioStateManager
