// Functions of game/interface/menus/RobotModMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x140baa5b0
namespace ns_RobotModMenu_dtor {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long uiRefCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void SetDelete(bool abDeleted);
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    void Set(T* value) throw() {
        T* old = m_pObject;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->uiRefCount);
            m_pObject = value;
            if (old)
                old->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw() {
        if (handle.value) {
            unsigned index = handle.value & 0x1fffff;
            unsigned age = handle.value & 0x3e00000;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            out.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (static_cast<unsigned>(out.m_pObject->uiRefCount) >> 11) != index) {
                out.Set(0);
            }
        } else
            out.Set(0);
        return out.m_pObject != 0;
    }
    static NiPointer<T> GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle) throw() {
        NiPointer<T> sp;
        GetSmartPointer(handle, sp);
        return sp;
    }
};
struct ActorCPMEvent;
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
};
template <class E> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<E>* pSink) throw();
};
class Actor : public TESObjectREFR {
public:
    char pad[0x130 - 0x30];
    unsigned flags0 : 31;
    unsigned bHeadTrack : 1;
    char pad2[0x278 - 0x134];
    BSTEventSource<ActorCPMEvent> cpmEvents;
};
inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->formType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

class ControlMap;
class TaskQueueInterface;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern bool ControlMap_PopInputContext(ControlMap* self, int aeContext) throw();
extern ObjectRefHandle BuildABot_QBuildRobot() throw();
extern void Actor_SetProcessMe(Actor* self, bool abFlags, bool abStopVoice) throw();
extern void BuildABot_SetEnable(bool abEnabled) throw();
extern bool TESForm_IsCreated(const TESForm* self) throw();
extern void TaskQueueInterface_QueueSet3DNull(TaskQueueInterface* self, TESObjectREFR* apRef) throw();
extern void TESObjectREFR_SetWantsDelete(TESObjectREFR* self, bool abVal) throw();
extern void DeferredDeleter_Add_BSPointerHandle(const ObjectRefHandle& ahRef) throw();
extern void Actor_SetGhost(Actor* self, bool abflag) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self) throw();
extern void BSTScatterTableBase_dtor_BuildABot(void* self) throw();

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    void* movie;
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
};
class ExamineMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    char state[0x810 - 0x18];
    virtual ~ExamineMenu();
};
struct SlotTable {
    char policy[8];
    char table[40];
    ~SlotTable() { BSTScatterTableBase_dtor_BuildABot(table); }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};
struct ResistInfo { unsigned id; float value; };

class RobotModMenu : public ExamineMenu, public BSTEventSink<ActorCPMEvent> {
public:
    SlotTable SlotIndexMap;
    HeapArray<ResistInfo> CachedResistInfo;
    NiPointer<TESObjectREFR> spWorkbenchRef;
    bool bHeadTracking, bBotInitialized, bBaseBotBuilt;
    virtual ~RobotModMenu();
};

// src: PC_PDB_2019 0x140baa5b0
RobotModMenu::~RobotModMenu()
{
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 31);
    NiPointer<TESObjectREFR> sprobot = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BuildABot_QBuildRobot());
    if (sprobot) {
        Actor* pbot = AsActor(sprobot);
        Actor_SetProcessMe(pbot, true, false);
        pbot->bHeadTrack = bHeadTracking;
        pbot->cpmEvents.UnregisterSink(this);
        BuildABot_SetEnable(false);
        if (!bBaseBotBuilt && TESForm_IsCreated(sprobot)) {
            TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, sprobot);
            TESObjectREFR_SetWantsDelete(sprobot, true);
            if (AsActor(sprobot))
                sprobot->SetDelete(true);
            else
                DeferredDeleter_Add_BSPointerHandle(sprobot->GetHandle());
        }
        Actor_SetGhost(pbot, false);
    } else {
        BuildABot_SetEnable(false);
    }
}
}   // namespace ns_RobotModMenu_dtor

// @f4 0x140baa7a0
namespace ns_RobotModMenu_BaseBotBuildConfirmed {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arRHS) : m_pObject(arRHS.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    long uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;

    unsigned char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aeType)
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return BaseList.GetExtraData(aeType);
    }

    void* pVTable;
    BaseExtraList BaseList;
    BSReadWriteLock ExtraRWLock;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x12];
    unsigned char formType;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const char* GetDisplayFullName();

    unsigned char pad30[0xd0];
    ExtraDataList* pExtraList;
};

class Actor;

class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

class ObjectRefHandle
{
public:
    ObjectRefHandle(const ObjectRefHandle& arRHS) : raw(arRHS.raw) {}
    const unsigned int* GetBits() const { return &raw.iHandle; }

    BSUntypedPointerHandle raw;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int* apHandle, NiPointer<TESObjectREFR>& arSmartPointer);

namespace BuildABot {
ObjectRefHandle BuildABot_QBuildRobot();
}

class PlayerCharacter
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool abSuppressMessages, bool abSuppressSounds);
        ~ScopedInventoryChangeMessageContext();

        unsigned char data[1];
    };
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

namespace TESObjectREFR_Events {
void SendOnPlayerCreateRobot(const NiPointer<TESObjectREFR>& arRobot);
}

namespace Scaleform {
namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDisplayObj);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs,
                    bool abIsDisplayObj);
        void ObjectRelease(Value* apValue, void* apData);
    };

    Value(bool abValue) : pObjectInterface(0), Type(2) { mValue.BValue = abValue; }
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }
    bool IsManagedValue() const { return (Type >> 6) & 1; }

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool SetMember(const char* apName, const Value& arValue)
    {
        return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
    }
    bool Invoke(const char* apName)
    {
        return pObjectInterface->Invoke(mValue.pData, 0, apName, 0, 0, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union {
        bool BValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}
}

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class ArrayIterator : public BSTArrayIteratorBase
{
public:
    ArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayIterator& arRHS) const { return pItem != arRHS.pItem; }
    void operator++() { ++pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

template <class T>
struct PlainIterator
{
    PlainIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const PlainIterator& arRHS) const { return pItem != arRHS.pItem; }
    void operator++() { ++pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

struct FormValuePair : public BSTArrayIteratorBase
{
    FormValuePair(const FormValuePair& arRHS) : pForm(arRHS.pForm), uiValue(arRHS.uiValue) {}

    TESForm* const& GetForm() const { return pForm; }
    const unsigned int& GetValue() const { return uiValue; }

    TESForm* pForm;
    unsigned int uiValue;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* data;
    unsigned int capacity;
};

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ScrapArray()
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~ScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    ArrayIterator<T> begin() { T* first = (T*)data; if (!size) first = 0; return ArrayIterator<T>(first); }
    ArrayIterator<T> end() { return ArrayIterator<T>(!size ? 0 : (T*)data + size); }
};

template <class T>
class HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~HeapArray()
    {
        T* p = (T*)data;
        if (p) {
            unsigned int n = size;
            if (n) {
                unsigned __int64 count = n;
                do {
                    p->~T();
                    ++p;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    PlainIterator<T> begin() { T* first = 0; if (size) first = (T*)data; return PlainIterator<T>(first); }
    PlainIterator<T> end() { return PlainIterator<T>(!size ? 0 : (T*)data + size); }
};

class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        ~ModChoiceData();
        unsigned char data[0x38];
    };

    bool GenerateBestRecipe(HeapArray<FormValuePair>* apRecipe, const void* arFilter, ScrapArray<FormValuePair>* apConsumed);
    void QueueCraftingComponent(TESForm* apForm);
    virtual ~WorkbenchMenuBase();

protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apObject, unsigned int auiCount);
};

namespace nsWorkbenchUtils {
void GiveSpareChangeToPlayer(HeapArray<FormValuePair>* apRecipe, ScrapArray<FormValuePair>& arConsumed,
                             TESObjectREFR* apContainer, bool abSilent);
}

struct WorkbenchRecipeData
{
    unsigned char pad00[0x50];
    HeapArray<FormValuePair>* pRecipe;
};
extern WorkbenchRecipeData* RobotWorkBench_DefaultBotRecipe_pForm;
extern TESObjectREFR* pPlayer_2;

struct ModsCollector
{
    HeapArray<WorkbenchMenuBase::ModChoiceData>* pMods;
};

struct ModsVisitor
{
    bool* pTmp;
    ModsCollector* pCollector;
};

struct ModsVisitorRef
{
    ModsVisitor* pVisitor;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(BSExtraData* apInstanceData, ModsVisitorRef* apVisitor);

class RobotModMenu : public WorkbenchMenuBase
{
public:
    void BaseBotBuildConfirmed();
    void SetName(const char* apName)
    {
        typedef void (*Fn)(RobotModMenu*, const char*);
        (*(Fn*)(*(char**)this + 0x168))(this, apName);
    }

    unsigned char pad08[0x18];
    Scaleform::GFx::Value menuObj;
    unsigned char pad40[0xa8];
    TESObjectREFR* pContainer;
    unsigned char padf0[0x160];
    unsigned char Filter[0x10];
    unsigned char pad260[0x60a];
    bool bBaseBotBuilt;
};

// src: PC_PDB_2019 0x140baa7a0
void RobotModMenu::BaseBotBuildConfirmed()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const unsigned int* pHandle = BuildABot::BuildABot_QBuildRobot().GetBits();
    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(pHandle, sprobot);
    TESObjectREFR* obj = sprobot;
    BSExtraData* pInstanceData = obj->pExtraList->GetByType(0x35);

    HeapArray<WorkbenchMenuBase::ModChoiceData> Mods;
    bool tmp = false;
    ModsCollector collector = { &Mods };
    ModsVisitor visitor = { &tmp, &collector };
    ModsVisitorRef visitorRef = { &visitor };
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(pInstanceData, &visitorRef);

    ScrapArray<FormValuePair> totalConsumedItems;
    WorkbenchRecipeData* pData = RobotWorkBench_DefaultBotRecipe_pForm;
    if (pData) {
        GenerateBestRecipe(pData->pRecipe, Filter, &totalConsumedItems);
        nsWorkbenchUtils::GiveSpareChangeToPlayer(pData->pRecipe, totalConsumedItems,
                                                  pContainer ? pContainer : pPlayer_2, false);
    }
    for (FormValuePair item : totalConsumedItems)
        RemoveItemFromWorkshopContainers((TESBoundObject*)item.GetForm(), item.GetValue());
    if (pData && pData->pRecipe) {
        for (FormValuePair& component : *pData->pRecipe)
            QueueCraftingComponent(component.pForm);
    }

    Actor* pActor = obj->formType == 0x41 ? (Actor*)obj : 0;
    char name[260] = { 0, 0 };
    unsigned int suffix = BSRandom::UnsignedInt(0, 999);
    FormatTextBuffer(name, 260, "%s-%u", ((TESObjectREFR*)pActor)->GetDisplayFullName(), suffix);
    SetName(name);
    bBaseBotBuilt = true;
    menuObj.SetMember("alternateTextEnabled", Scaleform::GFx::Value(false));
    menuObj.Invoke("UpdateButtons");
    NiPointer<TESObjectREFR> spRobot(obj);
    spRobot.m_pObject = sprobot.m_pObject;
    TESObjectREFR_Events::SendOnPlayerCreateRobot(spRobot);
    UIUtils::PlayMenuSound("DLC01UIWorkshopRobotBuilderBuildTorso");
}
}   // namespace ns_RobotModMenu_BaseBotBuildConfirmed

// @f4 0x140bb1e00
namespace ns_BSTArray_ConstructItems_WorkbenchMenuBase_RobotModMenu {
class BGSConstructibleObject;
class TESBoundObject;
class TESForm;
class BGSPerk;
namespace BGSMod { namespace Attachment { class Mod; } }
struct BGSTypedFormValuePair { union SharedVal; };
template<class A, class B> struct BSTTuple;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned>, BSTArrayHeapAllocator> RequiredPerksA;
        unsigned char cRank;
        unsigned char Index;

        void WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment_2(BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char, unsigned char);

        ModChoiceData(BGSConstructibleObject* recipe, BGSMod::Attachment::Mod* mod,
                      unsigned char rank, unsigned char index)
        {
            WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment_2(recipe, mod, rank, index);
        }
    };
};

template<> template<>
// src: PC_PDB_2019 0x140bb1e00
void BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>::ConstructItems<
    BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, BGSConstructibleObject* aP0,
    BGSMod::Attachment::Mod* aP1, unsigned char aP2, unsigned char aP3)
{
    typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;
    ModChoiceData* next = static_cast<ModChoiceData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ModChoiceData(aP0, aP1, aP2, aP3);
}
}   // namespace ns_BSTArray_ConstructItems_WorkbenchMenuBase_RobotModMenu
