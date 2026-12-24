// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray_inst.h"

// @f4 0x1407d77f0
namespace ns_BGSWaterCollisionManager_Update {
void BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll();

void BGSWaterCollisionManager_Update(void)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll();
    return;
}
}   // namespace ns_BGSWaterCollisionManager_Update

// @f4 0x1407d7800
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ctor_bhkNPCollisionObject {
void BSTArrayBase_ctor(BSTArrayBase* pArray);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);

extern const char BSTScatterTableKernel_deadbeef_141[];

class TESWaterForm;
class hknpBodyId;
namespace BSCurrent { class ActionArray; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};

class bhkNPCollisionObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject) : m_pObject(pObject)
    {
        IncRef(pObject);
    }

    static void IncRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->IncRefCount();
    }

    T* m_pObject;
};

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <class Entry>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase()
        : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)BSTScatterTableKernel_deadbeef_141), pEntries(0)
    {
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

template <class Key>
class BSTSet
{
public:
    struct Entry
    {
        Key key;
        Entry* pNext;
    };

    unsigned __int64 uiPad00;
    BSTScatterTableBase<Entry> kTable;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;
};

namespace BGSWaterCollisionManager {

class RefInWater;

class BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    BGSWaterUpdateI(bhkNPCollisionObject* apColObj);
    virtual ~BGSWaterUpdateI();

    unsigned int uiFlags;                        // 0c
    BSTArray<RefInWater*> ObjectA;               // 10
    BGSWaterUpdateI* pNext;                      // 28
    TESWaterForm* pWaterType;                    // 30
    BSCurrent::ActionArray* pCurrents;           // 38
    NiPointer<bhkNPCollisionObject> spColObj;    // 40
    BSTSet<hknpBodyId*> RemovePostUpdate;        // 48
};

extern BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

// src: PC_PDB_2019 0x1407d7800
BGSWaterUpdateI::BGSWaterUpdateI(bhkNPCollisionObject* apColObj)
    : uiFlags(0), pNext(0), pWaterType(0), pCurrents(0), spColObj(apColObj)
{
    BGSWaterUpdateI* pHead = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    bool bFound = false;
    for (BGSWaterUpdateI* p = pHead; p && !bFound; )
    {
        if (p == this)
            bFound = true;
        else
            p = p->pNext;
    }
    if (!bFound)
    {
        pNext = pHead;
        BGSWaterCollisionManager_BGSWaterUpdateI_pHead = this;
    }
}

}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_ctor_bhkNPCollisionObject

// @f4 0x1407d78d0
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_dtor {
class TESWaterForm;
namespace BSCurrent {
class ActionArray;
}

class BSIntrusiveRefCounted {  // src: PC_PDB_2019 0x1407d78d0
protected:
    uint32_t refCount;
};

class bhkNPCollisionObject {  // src: PC_PDB_2019 0x1407d78d0
public:
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();  // src: reasoned name from the final reference release

    long refCount;
};

template <class T>
struct NiPointer {  // src: PC_PDB_2019 0x1407d78d0
    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    T* pointer;
};

void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {  // src: PC_PDB_2019 0x1407d78d0
    struct Iterator {  // src: reasoned name for the array iterator
        explicit Iterator(T* item) : entry(item) {}

        T* entry;

        T& operator*() const { return *entry; }
        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        Iterator& operator++()
        {
            ++entry;
            return *this;
        }
    };

    Iterator Begin() const
    {
        return Iterator(base.size == 0 ? nullptr : static_cast<T*>(allocator.data));
    }

    Iterator End() const
    {
        return Iterator(base.size == 0 ? nullptr : static_cast<T*>(allocator.data) + base.size);
    }

    template <class Visitor>
    void ForEach(const Visitor& visitor) const
    {
        Iterator entry = Begin();
        Iterator& cursor = *std::addressof(entry);
        Iterator end = End();
        for (; cursor != end; ++cursor) {
            if (visitor(*cursor) != 1) {
                break;
            }
        }
    }

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};

struct hknpBodyId {  // src: PC_PDB_2019 0x1407d78d0
    uint32_t value;
};

template <class T>
struct BSTScatterTableBase {  // src: PC_PDB_2019 0x1407d78d0
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const T* sentinel;
    void* entries;
    void* allocator;
};

void BSTScatterTableBase_dtor_LoadedAreaBound(BSTScatterTableBase<hknpBodyId>*);

template <class T>
struct BSTSet {  // src: PC_PDB_2019 0x1407d78d0
    const void* emptyEntry;
    BSTScatterTableBase<T> table;
};

class BGSWaterCollisionManager {  // src: PC_PDB_2019 0x1407d78d0
public:
    class RefInWater;

    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();

    protected:
        virtual void ResetAllWaterRefData() const;

        uint32_t uiFlags;
        BSTArray<RefInWater*> ObjectA;
        BGSWaterUpdateI* pNext;
        TESWaterForm* pWaterType;
        BSCurrent::ActionArray* pCurrents;
        NiPointer<bhkNPCollisionObject> spColObj;
        BSTSet<hknpBodyId> RemovePostUpdate;
    };
};

struct WaterRefVisitor {  // src: reasoned name for the array visitation callback
    int operator()(BGSWaterCollisionManager::RefInWater* ref) const;
};

extern BGSWaterCollisionManager::BGSWaterUpdateI* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
int lambda_7caa45bb_operator_call(const WaterRefVisitor*, BGSWaterCollisionManager::RefInWater*);

inline int WaterRefVisitor::operator()(BGSWaterCollisionManager::RefInWater* ref) const
{
    return lambda_7caa45bb_operator_call(this, ref);
}

// src: PC_PDB_2019 0x1407d78d0
BGSWaterCollisionManager::BGSWaterUpdateI::~BGSWaterUpdateI()
{
    ResetAllWaterRefData();

    BGSWaterUpdateI* previous = nullptr;
    for (BGSWaterUpdateI* update = BGSWaterCollisionManager_BGSWaterUpdateI_pHead; update; update = update->pNext) {
        if (update == this) {
            if (previous) {
                previous->pNext = pNext;
            } else {
                BGSWaterCollisionManager_BGSWaterUpdateI_pHead = pNext;
            }
            pNext = nullptr;
            break;
        }
        previous = update;
    }

    {
        WaterRefVisitor visitor;
        ObjectA.ForEach(visitor);
    }

    BSTScatterTableBase_dtor_LoadedAreaBound(&RemovePostUpdate.table);
    spColObj.Release();
    ObjectA.Clear();
    BSTArrayBase_dtor(&ObjectA.base);
    BSTArrayHeapAllocator_dtor(&ObjectA.allocator);
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_dtor

// @f4 0x1407d79e0
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_RefreshCameraInWater {
// Empty stub: performs no work and returns to the caller.
void __stdcall BGSWaterCollisionManager_BGSWaterUpdateI_RefreshCameraInWater() {}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_RefreshCameraInWater

// @f4 0x1407d79f0
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetCurrent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void BGSWaterCollisionManager_BGSWaterUpdateI_SetCurrent(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetCurrent

// @f4 0x1407d7a00
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled {
// Reasoned: flag 1 at 0x0c; turning it on also notifies (virtual 0x28).
class BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual void OnEnabled(); // 0x28

    void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(bool on);

    uint32_t unk08;
    uint32_t flags; // 0x0c
};

void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled_Object::BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(bool on)
{
    if (on)
    {
        flags |= 1;
        OnEnabled();
    }
    else
        flags &= ~1u;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled

// @f4 0x1407d7a20
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled {
struct Data
{
    uint8_t unk00[0x6c];
    int32_t index; // 0x6c, -1 when unset
};

Data* bhkNPCollisionObject_GetBody(void* source);

struct Object
{
    bool BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled();

    uint8_t unk00[0xc];
    uint8_t flags;  // 0x0c
    uint8_t unk0D[0x33];
    void*   source; // 0x40
};

bool Object::BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled()
{
    return !(flags & 1) && bhkNPCollisionObject_GetBody(source) && bhkNPCollisionObject_GetBody(source)->index + 1 != 0;
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_IsEnabled

// @f4 0x1407d7a70
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList {
extern void* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

class BGSWaterCollisionManager {
public:
    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        uint32_t uiFlags;
        uint8_t pad14[4];
        uint8_t ObjectA[24];
        BGSWaterUpdateI* pNext;
        void* pWaterType;
        void* pCurrents;
        uint8_t spColObj[8];
        uint8_t RemovePostUpdate[48];

        void RemoveFromList();
    };
};

// src: PC_PDB_2019 0x1407d7a70
void BGSWaterCollisionManager::BGSWaterUpdateI::RemoveFromList()
{
    BGSWaterUpdateI* prev = nullptr;
    BGSWaterUpdateI* cur = (BGSWaterUpdateI*)BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (cur)
    {
        if (cur == this)
        {
            BGSWaterUpdateI* next = pNext;
            if (prev)
                prev->pNext = next;
            else
                BGSWaterCollisionManager_BGSWaterUpdateI_pHead = next;
            pNext = nullptr;
            return;
        }
        prev = cur;
        cur = cur->pNext;
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList

// @f4 0x1407d7ac0
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent {
// The data object: a qword at 0x00 and a count/index dword at 0x20.
struct Data {
    uint64_t field00;  // 0x00
    uint64_t field08;  // 0x08
    uint64_t field10;  // 0x10
    uint64_t field18;  // 0x18
    uint32_t index20;  // 0x20
};

// The item: a qword, two dwords at 0x08 and a kind byte at 0x11.
struct Entry {
    uint64_t field00;    // 0x00
    uint32_t values[2];  // 0x08
    uint8_t field10;     // 0x10
    uint8_t mode;        // 0x11
};

void BGSWaterCollisionManager_BGSWaterUpdateI_Add(void* self, uint32_t value, uint64_t ptr);
void BGSWaterCollisionManager_BGSWaterUpdateI_Remove(void* self, uint32_t value, uint64_t ptr);

void BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent(void* self, Data* data, Entry* entry)
{
    if (entry->mode == 0) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Add(self, entry->values[1 - data->index20], data->field00);
    } else if (entry->mode == 1) {
        BGSWaterCollisionManager_BGSWaterUpdateI_Remove(self, entry->values[1 - data->index20], data->field00);
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_onTriggerEvent

// @f4 0x1407d7b10
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetAllEnabled {
extern "C" void* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

struct Node {
    void** vtable;
    uint32_t unk08;
    uint32_t flags;
    uint8_t unk10[0x18];
    Node* next;
};

extern "C" void BGSWaterCollisionManager_BGSWaterUpdateI_SetAllEnabled(uint8_t flag)
{
    Node* node = static_cast<Node*>(BGSWaterCollisionManager_BGSWaterUpdateI_pHead);
    if (node != nullptr) {
        do {
            if (flag == 0) {
                void** vt = node->vtable;
                node->flags |= 1;
                typedef void (*Fn)(Node*);
                reinterpret_cast<Fn>(vt[5])(node);
            } else {
                node->flags &= 0xFFFFFFFE;
            }
            node = node->next;
        } while (node != nullptr);
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_SetAllEnabled

// @f4 0x1407d7b70
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll {
// src: PC_PDB_2019 0x1407d7b70

struct BGSWaterCollisionManager {
    struct BGSWaterUpdateI {
        static void UpdateAll(float afDeltaTime);
    };
};


struct Entry {
    uint64_t unk00;
    void* unk08;
};

struct Node {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20(float value) = 0;
    virtual void unk28() = 0;

    uint64_t data08;
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    Node* next;
};

struct State {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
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
    __m128 unk0d0;
};

extern uint32_t BGSWaterCollisionManager_FrameProcessedBodySet_uiSize;
extern uint32_t BGSWaterCollisionManager_FrameProcessedBodySet_uiFree;
extern uint32_t BGSWaterCollisionManager_FrameProcessedBodySet_uiLastFree;
extern Entry* BGSWaterCollisionManager_FrameProcessedBodySet_pTable;
extern float fSubmergedLODDistance_uValue_str;
extern float fBS2HkScaleSC_BGSWaterCollisionManager;
extern float fDistanceLODSquared;
extern float fSplashTimer;
extern __m128 vBS2HkScaleSC_BGSWaterCollisionManager;
extern __m128 DirectX_g_XMMask3;
extern __m128 PlayerPosition_BGSWaterCollisionManager;
extern State* pPlayer_2;
extern Node* BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId(Entry* entry, Entry* other);

void BGSWaterCollisionManager::BGSWaterUpdateI::UpdateAll(float value)
{
    Entry* entries = BGSWaterCollisionManager_FrameProcessedBodySet_pTable;
    if (entries != 0) {
        uint32_t remaining = BGSWaterCollisionManager_FrameProcessedBodySet_uiSize;
        while (remaining--) {
            if (entries->unk08 != 0) {
                BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId(entries, entries);
                entries->unk08 = 0;
            }
            ++entries;
        }
    } else {
        BGSWaterCollisionManager_FrameProcessedBodySet_uiSize = 0;
    }

    BGSWaterCollisionManager_FrameProcessedBodySet_uiFree = BGSWaterCollisionManager_FrameProcessedBodySet_uiSize;
    BGSWaterCollisionManager_FrameProcessedBodySet_uiLastFree = BGSWaterCollisionManager_FrameProcessedBodySet_uiSize;

    State* pState = pPlayer_2;
    float scale = fSubmergedLODDistance_uValue_str;
    float lod = scale * scale * fBS2HkScaleSC_BGSWaterCollisionManager;
    __m128 vec = _mm_mul_ps(pState->unk0d0, vBS2HkScaleSC_BGSWaterCollisionManager);
    PlayerPosition_BGSWaterCollisionManager = _mm_and_ps(vec, DirectX_g_XMMask3);
    fDistanceLODSquared = lod;
    fSplashTimer = fSplashTimer - value;

    Node* node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node != 0) {
        if (node->unk18())
            node->unk28();
        node = node->next;
    }

    node = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    while (node != 0) {
        if (node->unk18())
            node->unk20(value);
        node = node->next;
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_UpdateAll

// @f4 0x1407d7cb0
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_UpdateCameraInWater {
class DispatchInterface_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BGSWaterCollisionManager_BGSWaterUpdateI_pHead;

void BGSWaterCollisionManager_BGSWaterUpdateI_UpdateCameraInWater()
{
    const uint64_t value61 = BGSWaterCollisionManager_BGSWaterUpdateI_pHead;
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value61;
        for (;;) {
            const uint64_t value181 = *reinterpret_cast<const uint64_t*>(loopValue1);
            const uint64_t callResult241 = reinterpret_cast<DispatchInterface_18*>(loopValue1)->Invoke();
            if (!(static_cast<uint8_t>(callResult241) == 0)) {
                const uint64_t value311 = *reinterpret_cast<const uint64_t*>(loopValue1);
                reinterpret_cast<DispatchInterface_25*>(loopValue1)->Invoke();
            }
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x28);
            loopValue1 = value401;
            if (loopValue1 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_UpdateCameraInWater

// @f4 0x1407d7d30
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_Update {
class TESObjectCELL;
class TESWaterForm;
class hknpBSWorld;

struct hknpBodyId {
    unsigned int uiSerialAndIndex;
};

namespace BSCurrent {
    class ActionArray;
}

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTScatterTableDefaultHashPolicy;

extern void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId(const hknpBodyId &arKey, const hknpBodyId &arValue) throw();

template <class Key, class HashPolicy> class BSTSet {
public:
    struct Entry {
        Key kKey;
        Entry *pNext;
    };

    static bool AtOccupiedOrEnd(const Entry *apEntry, const Entry *apLast) { return apEntry >= apLast || apEntry->pNext; }

    class iterator {
    public:
        iterator(Entry *apEntry, Entry *apLast) : pCurrent(apEntry), pLast(apLast) {}
        Key operator*() const { return pCurrent->kKey; }
        void operator++() {
            do {
                ++pCurrent;
            } while (pCurrent < pLast && !pCurrent->pNext);
        }
        bool operator!=(const iterator &arRight) const { return pCurrent != arRight.pCurrent; }

    private:
        Entry *pCurrent;
        Entry *pLast;
    };

    iterator begin() {
        Entry *pentry = 0;
        Entry *plast = 0;
        if (pTable) {
            plast = pTable + uiSize;
            pentry = pTable;
            while (!AtOccupiedOrEnd(pentry, plast))
                ++pentry;
        }
        return iterator(pentry, plast);
    }

    iterator end() {
        Entry *plast = pTable ? pTable + uiSize : 0;
        return iterator(plast, plast);
    }

    template <class Functor> void ForEach(Functor aFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::kContinue;
        for (iterator it = begin(), last = end(); it != last && eresult == BSContainer::kContinue; ++it)
            eresult = aFunctor(*it);
    }

    void clear() {
        if (pTable) {
            Entry *pentry = pTable;
            unsigned int uicount = uiSize;
            while (uicount--) {
                if (pentry->pNext) {
                    BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId(pentry->kKey, pentry->kKey);
                    pentry->pNext = 0;
                }
                ++pentry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char cPolicy[12];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry *pTerminator;
    void *pAllocator;
    Entry *pTable;
};

class bhkWorld {
public:
    char cData[0x60];
    hknpBSWorld *spWorldNP;
};

class TESObjectCELL {
public:
    bhkWorld *GetbhkWorld() const throw();
};

class TES {
public:
    TESObjectCELL *GetCurrentCell() throw();
};

extern TES *tes_2;

namespace BGSWaterCollisionManager {
    class RefInWater {
    public:
        bool Update(float afDeltaTime, float afWaterHeight, TESWaterForm *apWaterType, const BSCurrent::ActionArray *apCurrents,
                    bool abSwimmable, BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> &arBodyToRemoveSet) const throw();
    };

    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        virtual ~BGSWaterUpdateI();
        virtual float GetWaterHeight() const;
        virtual void RefreshCameraInWater();
        virtual bool IsEnabled() const;

    protected:
        virtual void Update(float afDeltaTime);
        virtual void ResetAllWaterRefData() const;
        virtual bool GetIsSwimmable() const;
        bool Remove(hknpBodyId aBodyId, hknpBSWorld *apPhysicsWorld) throw();

    public:
        unsigned int uiFlags;
        BSTArray<RefInWater *, BSTArrayHeapAllocator> ObjectA;
        BGSWaterUpdateI *pNext;
        TESWaterForm *pWaterType;
        BSCurrent::ActionArray *pCurrents;
        void *spColObj;
        BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> RemovePostUpdate;
    };
}

// src: PC_PDB_2019 0x1407d7d30
void BGSWaterCollisionManager::BGSWaterUpdateI::Update(float afDeltaTime)
{
    float fwaterHeight = GetWaterHeight();
    unsigned int uicount = ObjectA.size;
    for (unsigned int i = 0; i < uicount; ++i) {
        RefInWater *pref = static_cast<RefInWater **>(ObjectA.data)[i];
        TESWaterForm *pwater = pWaterType;
        pref->Update(afDeltaTime, fwaterHeight, pwater, pCurrents, GetIsSwimmable(), RemovePostUpdate);
    }
    TESObjectCELL *pcell = tes_2->GetCurrentCell();
    hknpBSWorld *pworld = pcell ? pcell->GetbhkWorld()->spWorldNP : 0;
    RemovePostUpdate.ForEach([&](hknpBodyId aBodyId) -> BSContainer::ForEachResult {
        Remove(aBodyId, pworld);
        return BSContainer::kContinue;
    });
    RemovePostUpdate.clear();
}
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_Update

// @f4 0x1407d7f80
namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_GetIsSwimmable {
// Returns a fixed byte-sized constant.
unsigned char BGSWaterCollisionManager_BGSWaterUpdateI_GetIsSwimmable() { return 1; }
}   // namespace ns_BGSWaterCollisionManager_BGSWaterUpdateI_GetIsSwimmable

// @f4 0x142a68260
namespace ns_init_DEG_15_BGSWaterCollisionManager {
extern float DEG_1_BGSWaterCollisionManager;
extern float DEG_15_BGSWaterCollisionManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSWaterCollisionManager()
{
    DEG_15_BGSWaterCollisionManager = DEG_1_BGSWaterCollisionManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSWaterCollisionManager

// @f4 0x142a68280
namespace ns_init_DEG_1_BGSWaterCollisionManager {
extern float DEG_TO_RAD_BGSWaterCollisionManager;
extern float DEG_1_BGSWaterCollisionManager;

void init_DEG_1_BGSWaterCollisionManager()
{
    DEG_1_BGSWaterCollisionManager = DEG_TO_RAD_BGSWaterCollisionManager;
}
}   // namespace ns_init_DEG_1_BGSWaterCollisionManager

// @f4 0x142a682a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSWaterCollisionManager {
extern unsigned char EmptyIdentifierSC_BGSWaterCollisionManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSWaterCollisionManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSWaterCollisionManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSWaterCollisionManager

// @f4 0x142a682b0
namespace ns_init_BGSWaterCollisionManager_FrameProcessedBodySet {
extern uint8_t atexit_BGSWaterCollisionManager_FrameProcessedBodySet;
void* atexit_atonexit(void*);

void* init_BGSWaterCollisionManager_FrameProcessedBodySet(void) {
    return atexit_atonexit(&atexit_BGSWaterCollisionManager_FrameProcessedBodySet);
}
}   // namespace ns_init_BGSWaterCollisionManager_FrameProcessedBodySet

// @f4 0x142a682c0
namespace ns_init_BGSWaterCollisionManager_UnderwaterBodySet {
extern uint8_t atexit_BGSWaterCollisionManager_UnderwaterBodySet;
void* atexit_atonexit(void*);

void* init_BGSWaterCollisionManager_UnderwaterBodySet(void) {
    return atexit_atonexit(&atexit_BGSWaterCollisionManager_UnderwaterBodySet);
}
}   // namespace ns_init_BGSWaterCollisionManager_UnderwaterBodySet

// @f4 0x142a682d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSWaterCollisionManager {
extern float fHk2BSScaleSC_BGSWaterCollisionManager;
extern float fBS2HkScaleSC_BGSWaterCollisionManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSWaterCollisionManager()
{
    fBS2HkScaleSC_BGSWaterCollisionManager = 1.0f / fHk2BSScaleSC_BGSWaterCollisionManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSWaterCollisionManager

// @f4 0x142a684b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSWaterCollisionManager {
extern float DEG_15_BGSWaterCollisionManager;
extern float fMaxAngleToConsiderForwardC_BGSWaterCollisionManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSWaterCollisionManager()
{
    fMaxAngleToConsiderForwardC_BGSWaterCollisionManager = DEG_15_BGSWaterCollisionManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSWaterCollisionManager

// @f4 0x142a684d0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSWaterCollisionManager {
extern float DEG_1_BGSWaterCollisionManager;
extern float fSmallAngleS_BGSWaterCollisionManager;

void init_Movement_Constants_fSmallAngleS_BGSWaterCollisionManager()
{
    fSmallAngleS_BGSWaterCollisionManager = DEG_1_BGSWaterCollisionManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSWaterCollisionManager

// @f4 0x142a684f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSWaterCollisionManager {
extern float DEG_1_BGSWaterCollisionManager;
extern float fSmallAngleSpeedS_BGSWaterCollisionManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSWaterCollisionManager()
{
    fSmallAngleSpeedS_BGSWaterCollisionManager = DEG_1_BGSWaterCollisionManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSWaterCollisionManager

// @f4 0x142a68580
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSWaterCollisionManager {
extern float fBS2HkScaleSC_BGSWaterCollisionManager;
extern float vBS2HkScaleSC_BGSWaterCollisionManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSWaterCollisionManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSWaterCollisionManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSWaterCollisionManager()
{
    vBS2HkScaleSC_BGSWaterCollisionManager = fBS2HkScaleSC_BGSWaterCollisionManager;
    vBS2HkScaleSC_m128_f32_1_BGSWaterCollisionManager = fBS2HkScaleSC_BGSWaterCollisionManager;
    vBS2HkScaleSC_m128_f32_2_BGSWaterCollisionManager = fBS2HkScaleSC_BGSWaterCollisionManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSWaterCollisionManager

// @f4 0x142a685b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSWaterCollisionManager {
extern float fHk2BSScaleSC_BGSWaterCollisionManager;
extern float vHk2BSScaleSC_BGSWaterCollisionManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSWaterCollisionManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSWaterCollisionManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSWaterCollisionManager()
{
    vHk2BSScaleSC_BGSWaterCollisionManager = fHk2BSScaleSC_BGSWaterCollisionManager;
    vHk2BSScaleSC_m128_f32_1_BGSWaterCollisionManager = fHk2BSScaleSC_BGSWaterCollisionManager;
    vHk2BSScaleSC_m128_f32_2_BGSWaterCollisionManager = fHk2BSScaleSC_BGSWaterCollisionManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSWaterCollisionManager

// @f4 0x142bbf4e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSWaterCollisionManager {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSWaterCollisionManager

// @f4 0x142bbf590
namespace ns_atexit_BGSWaterCollisionManager_FrameProcessedBodySet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSWaterCollisionManager_FrameProcessedBodySet_at_8;
void BSTScatterTableBase_dtor_LoadedAreaBound(void *object);

void atexit_BGSWaterCollisionManager_FrameProcessedBodySet() { BSTScatterTableBase_dtor_LoadedAreaBound(&BGSWaterCollisionManager_FrameProcessedBodySet_at_8); }
}   // namespace ns_atexit_BGSWaterCollisionManager_FrameProcessedBodySet

// @f4 0x142bbf5a0
namespace ns_atexit_BGSWaterCollisionManager_UnderwaterBodySet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSWaterCollisionManager_UnderwaterBodySet_at_8;
void BSTScatterTableBase_dtor_LoadedAreaBound(void *object);

void atexit_BGSWaterCollisionManager_UnderwaterBodySet() { BSTScatterTableBase_dtor_LoadedAreaBound(&BGSWaterCollisionManager_UnderwaterBodySet_at_8); }
}   // namespace ns_atexit_BGSWaterCollisionManager_UnderwaterBodySet
