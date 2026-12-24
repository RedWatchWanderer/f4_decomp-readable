// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x1403b8680
namespace ns_TESObjectCELL_PickRandomTeleportDoorInSpace {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
};

class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetPersistentCell() const;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

typedef BSTArray<TESObjectREFR*, BSScrapArrayAllocator> TeleportDoorArray;

struct RandomTeleportDoorVisitor {
    TESForm* destination;
    TeleportDoorArray* matches;
};

// src: reasoned name; visits cell references with the destination and result array.
extern "C" uint32_t TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor(TESObjectCELL* cell, const RandomTeleportDoorVisitor& visitor);
// src: PC_PDB_2019 0x1403c4720; Locker::Lock receives the enclosing cell.
extern "C" void TESObjectCELL_CellRefLockEnter(TESObjectCELL* cell);

namespace BSRandom {
    int Int(int first, int last);
}

class TESObjectCELL : public TESForm {
public:
    static TESObjectREFR* PickRandomTeleportDoorInSpace(TESForm* source, TESForm* destination,
                                                       TESObjectREFR** lastDoor);

private:
    uint8_t precedingReferenceLock[0xb8];
    BSSpinLock referenceLock;
};

// src: PC_PDB_2019 0x1403b8680
TESObjectREFR* TESObjectCELL::PickRandomTeleportDoorInSpace(TESForm* source, TESForm* destination,
                                                           TESObjectREFR** lastDoor) {
    TESObjectREFR* choice = nullptr;
    if (source && destination && lastDoor && source != destination) {
        TeleportDoorArray matches;
        TESObjectCELL* interior = dynamic_cast<TESObjectCELL*>(source);
        TESObjectCELL* cell = nullptr;
        if (interior) {
            cell = interior;
        } else if (TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(source)) {
            if (world->GetPersistentCell()) {
                cell = world->GetPersistentCell();
            }
        }
        TESObjectCELL_CellRefLockEnter(cell);
        RandomTeleportDoorVisitor visitor = {destination, &matches};
        TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor(cell, visitor);
        cell->referenceLock.Unlock();
        if (matches.GetSize()) {
            choice = matches[BSRandom::Int(0, matches.GetSize())];
        }
    }
    return choice;
}
}   // namespace ns_TESObjectCELL_PickRandomTeleportDoorInSpace

// @f4 0x1403bb660
namespace ns_TESObjectCELL_ChangeWorldSpace {
class ScrapHeap;
class TESObjectCELL;
class TESWorldSpace;
class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    TESObjectCELL* GetPersistentCell() const;
    TESForm* GetStartingWorldOrCell();
};

// The base of every form.  src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t ucPad1B;
    uint32_t uiPad1C;
};

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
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

// BSTSmartPointer<ExtraDataList>.  src: PC_PDB_2019
class Unknown_ExtraListPtr {
public:
    ExtraDataList* operator->() const { return pObject; }

    ExtraDataList* pObject;
};

class Actor;

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESObjectREFR : public TESForm {
public:
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual bool GetFullLODRef();

    Actor* AsActor();

    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* pLoadedData;
    void* pInventoryList;
    Unknown_ExtraListPtr spExtraList;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown_RefPtr {
public:
    Unknown_RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    Unknown_RefPtr(const Unknown_RefPtr& o) : m_pObject(o.m_pObject)
    {
        TESObjectREFR* p = o.m_pObject;
        if (p) {
            p->kRefObject.IncRefCount();
        }
        m_pObject = p;
    }
    ~Unknown_RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    operator TESObjectREFR*() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

// A BSScrapArray<NiPointer<TESObjectREFR> >.  src: PC_PDB_2019 BSScrapArray
class Unknown_RefArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_RefArray(uint32_t reserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, reserve, sizeof(Unknown_RefPtr));
    }
    ~Unknown_RefArray()
    {
        if (pBuffer) {
            Unknown_RefPtr* item = static_cast<Unknown_RefPtr*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Unknown_RefPtr();
                ++item;
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    Unknown_RefPtr& operator[](uint32_t index) { return static_cast<Unknown_RefPtr*>(pBuffer)[index]; }
};

// src: PC_PDB_2019 TESWorldSpace
class TESWorldSpace {
public:
    TESObjectCELL* GetPersistentCell() const;
    void RemovePersistentRef(TESObjectREFR* apRef);
    void RemoveFromSky(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (UpdateUnlockedReferenceOwner)
void UpdateUnlockedReferenceOwner(void* apOwner, void* apRef);

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0, pWorldSpace at 0xc8)
class TESObjectCELL : public TESForm {
public:
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void ChangeWorldSpace(TESWorldSpace* apWorld);

    void* unk20;
    void* unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;

private:
    void CellRefLockEnter();
};

// Moves an exterior cell to another worldspace: the persistent references of the old worldspace's persistent cell
// leave the old worldspace, except those still shown in its sky, which are removed from the sky instead.
// src: PC_PDB_2019 0x1403bb660
void TESObjectCELL::ChangeWorldSpace(TESWorldSpace* apWorld)
{
    if (!(sCellFlags & 1)) {
        TESWorldSpace* pOldWorld = pWorldSpace;
        if (pOldWorld != apWorld) {
            bool bRemoveFromSky = (iFormFlags >> 13) & 1;
            pWorldSpace = apWorld;
            if (pOldWorld && apWorld) {
                Unknown_RefArray removeFromSkyArray(16);
                CellRefLockEnter();
                for (int32_t i = ReferencesA.size - 1; i >= 0; --i) {
                    TESObjectREFR* pRef = static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i];
                    if (pRef) {
                        Unknown_RefPtr spRef(pRef);
                        if (pRef->spExtraList->GetPersistentCell() == pOldWorld->GetPersistentCell()) {
                            if (bRemoveFromSky && !pRef->AsActor() && !pRef->GetFullLODRef() && pRef->spExtraList->GetStartingWorldOrCell() != reinterpret_cast<TESForm*>(apWorld)) {
                                Unknown_Functor functor;
                                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                                functor.allocator = &removeFromSkyArray;
                                uint32_t index = removeFromSkyArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), removeFromSkyArray.uiAllocSize, sizeof(Unknown_RefPtr));
                                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                                if (index != 0xffffffff) {
                                    Unknown_RefPtr* slot = &removeFromSkyArray[index];
                                    if (slot) {
                                        new (slot) Unknown_RefPtr(spRef);
                                    }
                                }
                            } else {
                                pOldWorld->RemovePersistentRef(pRef);
                                UpdateUnlockedReferenceOwner(pWorldSpace, pRef);
                            }
                        }
                    }
                }
                for (uint32_t i = 0; i < removeFromSkyArray.size; ++i) {
                    pOldWorld->RemoveFromSky(removeFromSkyArray[i]);
                }
                CellRefLockExit();
            }
        }
    }
}
}   // namespace ns_TESObjectCELL_ChangeWorldSpace

// @f4 0x1403cd3c0
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class BSMultiBoundRoom : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Arg>
    unsigned int Add(Arg aP0);

};

// src: PC_PDB_2019 0x1403cd3c0
template <>
template <>
unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != 0xFFFFFFFF)
    {
        NiPointer<NiAVObject> item(aP0);
        new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add_NiPointer_BSFadeNode
