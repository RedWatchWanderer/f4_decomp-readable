// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x140be7030
namespace ns_BSTEventSource_VATSCommandTargetEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_VATSCommandTargetEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_VATSCommandTargetEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_VATSCommandTargetEvent_Notify

// @f4 0x140be7330
namespace ns_BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify

// @f4 0x140be7630
namespace ns_BSWeightedRandom_BGSBodyPartDefs_LIMB_ENUM_26_PickResult {
uint32_t BSRandom_UnsignedInt_u_int(uint32_t value) throw();

struct Weights
{
    uint32_t values[26];        // 0x00
    uint32_t counts[1];         // 0x68
    uint32_t pad6c[0xd0 / 4 - 0x1b];
    uint32_t seed;              // 0xd0
    uint32_t count;             // 0xd4
};

uint32_t BSWeightedRandom_BGSBodyPartDefs_LIMB_ENUM_26_PickResult(Weights* self)
{
    uint32_t roll = BSRandom_UnsignedInt_u_int(self->seed);
    uint32_t result = 0;
    for (uint32_t i = 0; i < self->count; ++i)
    {
        uint32_t c = self->counts[i];
        if (roll < c)
        {
            result = self->values[i];
            break;
        }
        roll -= c;
    }
    return result;
}
}   // namespace ns_BSWeightedRandom_BGSBodyPartDefs_LIMB_ENUM_26_PickResult

// @f4 0x140be7680
namespace ns_VATSMenuPrivate_ThumbstickInputHandler_Process {
extern float fDirectionalDeadzone_uValue_str;
extern float appTimer_fRealTimeDelta;
extern uint64_t NiPoint2_ZERO;

struct Vector
{
    uint64_t unknown000;
    float unknown008;
    bool unknown00c;
};

struct Components
{
    float x;
    float y;
};

void VATSMenuPrivate_ThumbstickInputHandler_Process(Vector* object, float x, float y)
{
    Components components;
    components.x = x;
    components.y = y;
    float lengthSquared = x * x + y * y;
    float limit = fDirectionalDeadzone_uValue_str * fDirectionalDeadzone_uValue_str;
    if (lengthSquared >= limit)
    {
        float distance = appTimer_fRealTimeDelta + object->unknown008;
        uint64_t* source = object->unknown00c == 0 ? &NiPoint2_ZERO : (uint64_t*)&components;
        object->unknown008 = distance;
        object->unknown000 = *source;
    }
    else
    {
        object->unknown008 = 0.0f;
        uint64_t initial = NiPoint2_ZERO;
        object->unknown00c = true;
        object->unknown000 = initial;
    }
}
}   // namespace ns_VATSMenuPrivate_ThumbstickInputHandler_Process

// @f4 0x140be7790
namespace ns_VATSMenuPrivate_PartInfo_ProcessOcclusionQueries {
struct bhkCollisionQueryRequest;

struct bhkCollisionQueryResultHandle
{
    uint64_t ullData;
};

struct bhkCollisionQueryResult
{
    const void* pCollisionResultA;
    uint32_t uiResultSize;
    int32_t eQueryType;
};

struct EffectTarget
{
    uint8_t pad[0x98];
    uint32_t m98; // +0x98
    uint32_t m9c; // +0x9c
};

struct PartInfo
{
    const void* pPart;
    void* spPartObj;
    EffectTarget* spVatsEffectTarget;
    uint32_t OcclusionResults[2];
    bhkCollisionQueryResultHandle hPartRaycast;
    float fPercentVisible;
    float fChanceToHit;
    float fChanceToHitMod;
    bool bChanceUIDirty;
    bool bRaycastSuccess;

    bool ProcessOcclusionQueries() const;
};

struct BodyInfo
{
    uint32_t shapeKey;
    uint16_t materialId;
    uint16_t pad;
    uint32_t bodyId;
    uint32_t filterInfo;
    uint64_t userData;
};

struct CollectorHit
{
    __m128 position;
    __m128 normal;
    uint32_t fraction;
    uint32_t pad24;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t tail;
};

extern unsigned char hknpAllHitsCollector_vftable[];
extern float real_3f800000;
extern __m128 g_vectorfConstants_34_m128_f32_0;
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern void* VATSGlassOccludeMaterial_pForm;
extern void* pPlayer_2;

struct Collector
{
    void** vtablePtr;
    int32_t hints;
    uint32_t padC;
    __m128 earlyOut;
    void* data;
    int32_t size;
    int32_t capacity;
    CollectorHit hits[10];

    Collector()
        : hints(0),
          vtablePtr((void**)hknpAllHitsCollector_vftable),
          capacity((int32_t)0x8000000a),
          data((void*)hits)
    {
    }
};

int bhkCollisionQuery_GetResults(const bhkCollisionQueryResultHandle&, bhkCollisionQueryResult&, bhkCollisionQueryRequest*);
bool bhkCollisionQueryResult_HasHit(const bhkCollisionQueryResult&);
bool bhkCollisionQueryResult_FillCollector(const bhkCollisionQueryResult&, void*);
void* TESObjectCELL_GetbhkWorld(void*);
void* hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);
uint32_t bhkUtilFunctions_GetMaterialForShape(const void*, uint32_t);
void VATSMenuPrivate_PartInfo_IssueRaycast(PartInfo*);

bool PartInfo::ProcessOcclusionQueries() const
{
    PartInfo* part = const_cast<PartInfo*>(this);
    bool result = true;
    uint32_t first = part->spVatsEffectTarget->m98;
    if (first < 0xffffffffU)
        part->OcclusionResults[0] = first;

    uint32_t second = part->spVatsEffectTarget->m9c;
    if (second < 0xffffffffU)
        part->OcclusionResults[1] = second;

    uint32_t count = part->OcclusionResults[0];
    uint32_t visible = part->OcclusionResults[1];
    if (count < 0xffffffffU && visible < 0xffffffffU)
    {
        if (count != 0)
        {
            float ratio = (float)visible / (float)count;
            float percent = real_3f800000;
            if (!(ratio > percent))
                percent = ratio;
            part->fPercentVisible = percent;
        }
        else
        {
            part->fPercentVisible = 0.0f;
        }
    }
    else
    {
        result = false;
    }

    if (part->hPartRaycast.ullData != 0xffffffffffffffffULL)
    {
        bhkCollisionQueryResult queryResult = { 0, 0, 7 };
        int state = bhkCollisionQuery_GetResults(part->hPartRaycast, queryResult, 0);

        if (state == 1)
        {
            part->bRaycastSuccess = state != 0;
            if (bhkCollisionQueryResult_HasHit(queryResult) && VATSGlassOccludeMaterial_pForm != 0)
            {
                Collector tempRayCollector;
                __m128 zero = _mm_setzero_ps();

                int remaining = 9;
                uint16_t materialId = 0xffff;
                CollectorHit* hit = tempRayCollector.hits;
                do
                {
                    --remaining;
                    hit->tail = 0;
                    hit->position = zero;
                    hit->normal = zero;
                    hit->fraction = 0x7f7fffee;
                    hit->queryBodyInfo.shapeKey = 0x7fffffff;
                    hit->queryBodyInfo.bodyId = 0xffffffff;
                    hit->queryBodyInfo.materialId = materialId;
                    hit->queryBodyInfo.filterInfo = 0;
                    hit->queryBodyInfo.userData = 0;
                    hit->hitBodyInfo.shapeKey = 0x7fffffff;
                    hit->hitBodyInfo.bodyId = 0xffffffff;
                    hit->hitBodyInfo.materialId = materialId;
                    hit->hitBodyInfo.filterInfo = 0;
                    hit->hitBodyInfo.userData = 0;
                    ++hit;
                } while (remaining >= 0);

                tempRayCollector.earlyOut = g_vectorfConstants_34_m128_f32_0;
                tempRayCollector.size = 0;
                bhkCollisionQueryResult_FillCollector(queryResult, &tempRayCollector);

                uint8_t* hits = (uint8_t*)tempRayCollector.data;
                void* cell = *(void**)((uint8_t*)pPlayer_2 + 0xb8);
                if (cell != 0)
                {
                    void* world = TESObjectCELL_GetbhkWorld(cell);
                    if (world != 0)
                    {
                        void* physicsSystem = *(void**)((uint8_t*)world + 0x60);
                        if (physicsSystem != 0)
                        {
                            int32_t index = *(int32_t*)(hits + 0x40);
                            void* safety = (uint8_t*)physicsSystem + 0x690;
                            hknpThreadSafetyCheck_acquireReadAccess(safety);
                            uint8_t* bodyData = *(uint8_t**)((uint8_t*)physicsSystem + 0x20) +
                                static_cast<int64_t>(index) * 0x90;
                            hknpThreadSafetyCheck_releaseReadAccess(safety);

                            void* shape = *(void**)(bodyData + 0x48);
                            if (shape != 0)
                            {
                                uint32_t material = *(uint32_t*)((uint8_t*)VATSGlassOccludeMaterial_pForm + 0x68);
                                part->bRaycastSuccess =
                                    bhkUtilFunctions_GetMaterialForShape(shape, *(uint32_t*)(hits + 0x48)) != material;
                            }
                        }
                    }
                }

                tempRayCollector.size = 0;
                tempRayCollector.earlyOut = g_vectorfConstants_34_m128_f32_0;
                tempRayCollector.vtablePtr = (void**)hknpAllHitsCollector_vftable;
                if (tempRayCollector.capacity >= 0)
                {
                    static_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).bufFree(tempRayCollector.data,
                        (tempRayCollector.capacity & 0x3fffffff) * sizeof(CollectorHit));
                }
            }

            part->hPartRaycast.ullData = 0xffffffffffffffffULL;
            return result;
        }

        if (state == 2)
            return false;

        if (state == 3)
            VATSMenuPrivate_PartInfo_IssueRaycast(part);
    }

    return result;
}
}   // namespace ns_VATSMenuPrivate_PartInfo_ProcessOcclusionQueries

// @f4 0x140be7a70
namespace ns_ActorValue_QAP_RATE_MULT {
// ActorValue_QAP_RATE_MULT: the pointer at +0x2B0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    void*    value;  // 2B0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QAP_RATE_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QAP_RATE_MULT

// @f4 0x140be7ad0
namespace ns_UserEvents_QApplyCritical {
extern int UserEvents_QApplyCritical_local_static_guard;
extern unsigned char UserEvents_QApplyCritical_ApplyCriticalStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QApplyCritical_ApplyCriticalStr();

void* UserEvents_QApplyCritical()
{
    if ((UserEvents_QApplyCritical_local_static_guard & 1) == 0)
    {
        UserEvents_QApplyCritical_local_static_guard = UserEvents_QApplyCritical_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QApplyCritical_ApplyCriticalStr, "ApplyCritical");
        atexit_atonexit(atexit_UserEvents_QApplyCritical_ApplyCriticalStr);
    }
    return UserEvents_QApplyCritical_ApplyCriticalStr;
}
}   // namespace ns_UserEvents_QApplyCritical

// @f4 0x140be7c20
namespace ns_UserEvents_QChangePart {
extern int UserEvents_QChangePart_local_static_guard;
extern unsigned char UserEvents_QChangePart_ChangePartStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QChangePart_ChangePartStr();

void* UserEvents_QChangePart()
{
    if ((UserEvents_QChangePart_local_static_guard & 1) == 0)
    {
        UserEvents_QChangePart_local_static_guard = UserEvents_QChangePart_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QChangePart_ChangePartStr, "ChangePart");
        atexit_atonexit(atexit_UserEvents_QChangePart_ChangePartStr);
    }
    return UserEvents_QChangePart_ChangePartStr;
}
}   // namespace ns_UserEvents_QChangePart

// @f4 0x140be7c80
namespace ns_UserEvents_QClick {
extern int UserEvents_QClick_local_static_guard;
extern unsigned char UserEvents_QClick_ClickStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QClick_ClickStr();

void* UserEvents_QClick()
{
    if ((UserEvents_QClick_local_static_guard & 1) == 0)
    {
        UserEvents_QClick_local_static_guard = UserEvents_QClick_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QClick_ClickStr, "Click");
        atexit_atonexit(atexit_UserEvents_QClick_ClickStr);
    }
    return UserEvents_QClick_ClickStr;
}
}   // namespace ns_UserEvents_QClick

// @f4 0x140be7d00
namespace ns_UserEvents_QCursor {
extern int UserEvents_QCursor_local_static_guard;
extern unsigned char UserEvents_QCursor_CursorStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QCursor_CursorStr();

void* UserEvents_QCursor()
{
    if ((UserEvents_QCursor_local_static_guard & 1) == 0)
    {
        UserEvents_QCursor_local_static_guard = UserEvents_QCursor_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QCursor_CursorStr, "Cursor");
        atexit_atonexit(atexit_UserEvents_QCursor_CursorStr);
    }
    return UserEvents_QCursor_CursorStr;
}
}   // namespace ns_UserEvents_QCursor

// @f4 0x140be7db0
namespace ns_UserEvents_QNextPart {
extern int UserEvents_QNextPart_local_static_guard;
extern unsigned char UserEvents_QNextPart_NextPartStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QNextPart_NextPartStr();

void* UserEvents_QNextPart()
{
    if ((UserEvents_QNextPart_local_static_guard & 1) == 0)
    {
        UserEvents_QNextPart_local_static_guard = UserEvents_QNextPart_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QNextPart_NextPartStr, "NextPart");
        atexit_atonexit(atexit_UserEvents_QNextPart_NextPartStr);
    }
    return UserEvents_QNextPart_NextPartStr;
}
}   // namespace ns_UserEvents_QNextPart

// @f4 0x140be7e10
namespace ns_UserEvents_QNextTarget {
extern int UserEvents_QNextTarget_local_static_guard;
extern unsigned char UserEvents_QNextTarget_NextTargetStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QNextTarget_NextTargetStr();

void* UserEvents_QNextTarget()
{
    if ((UserEvents_QNextTarget_local_static_guard & 1) == 0)
    {
        UserEvents_QNextTarget_local_static_guard = UserEvents_QNextTarget_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QNextTarget_NextTargetStr, "NextTarget");
        atexit_atonexit(atexit_UserEvents_QNextTarget_NextTargetStr);
    }
    return UserEvents_QNextTarget_NextTargetStr;
}
}   // namespace ns_UserEvents_QNextTarget

// @f4 0x140be7ec0
namespace ns_UserEvents_QPick {
extern int UserEvents_QPick_local_static_guard;
extern unsigned char UserEvents_QPick_PickStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPick_PickStr();

void* UserEvents_QPick()
{
    if ((UserEvents_QPick_local_static_guard & 1) == 0)
    {
        UserEvents_QPick_local_static_guard = UserEvents_QPick_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPick_PickStr, "Pick");
        atexit_atonexit(atexit_UserEvents_QPick_PickStr);
    }
    return UserEvents_QPick_PickStr;
}
}   // namespace ns_UserEvents_QPick

// @f4 0x140be7f20
namespace ns_UserEvents_QPrevPart {
extern int UserEvents_QPrevPart_local_static_guard;
extern unsigned char UserEvents_QPrevPart_PrevPartStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPrevPart_PrevPartStr();

void* UserEvents_QPrevPart()
{
    if ((UserEvents_QPrevPart_local_static_guard & 1) == 0)
    {
        UserEvents_QPrevPart_local_static_guard = UserEvents_QPrevPart_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPrevPart_PrevPartStr, "PrevPart");
        atexit_atonexit(atexit_UserEvents_QPrevPart_PrevPartStr);
    }
    return UserEvents_QPrevPart_PrevPartStr;
}
}   // namespace ns_UserEvents_QPrevPart

// @f4 0x140be7f80
namespace ns_UserEvents_QPrevTarget {
extern int UserEvents_QPrevTarget_local_static_guard;
extern unsigned char UserEvents_QPrevTarget_PrevTargetStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPrevTarget_PrevTargetStr();

void* UserEvents_QPrevTarget()
{
    if ((UserEvents_QPrevTarget_local_static_guard & 1) == 0)
    {
        UserEvents_QPrevTarget_local_static_guard = UserEvents_QPrevTarget_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPrevTarget_PrevTargetStr, "PrevTarget");
        atexit_atonexit(atexit_UserEvents_QPrevTarget_PrevTargetStr);
    }
    return UserEvents_QPrevTarget_PrevTargetStr;
}
}   // namespace ns_UserEvents_QPrevTarget
