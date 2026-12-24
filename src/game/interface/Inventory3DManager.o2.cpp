// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x14128b450
namespace ns_Inventory3DManager_GetModelAvailable {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	char pad44[0x64];
	unsigned __int64 ua8;
	char padb0[0x88];
	unsigned char u138;
};

unsigned char Inventory3DManager_GetModelAvailable(Object* apThis)
{
	if (!apThis->ua8)
	{
	if (apThis->u40)
	{
	if (!apThis->u138)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Inventory3DManager_GetModelAvailable

// @f4 0x14128b480
namespace ns_Inventory3DManager_GetModelTranslate {
extern NiPoint3 NiPoint3_ZERO_2;

struct PathNode {
    uint8_t unk00[0xa0];
    NiPoint3 worldTranslate;
};

struct PathStage {
    uint64_t unk00;
    uint64_t unk08;
    PathNode* node;
    uint8_t unk18[0x88];
};

struct StageArray {
    bool empty() const { return size == 0; }
    const PathStage& back() const { return data[size - 1]; }

    PathStage* data;
    uint64_t capacity;
    uint32_t size;
};

struct PathFollower {
    NiPoint3 Inventory3DManager_GetModelTranslate() const;

    uint8_t unk00[0x30];
    StageArray stages;
    uint8_t unk48[0x60];
    void* override;
    uint8_t unkb0[0x88];
    bool finished;
};

// The last stage's node position, or the zero point when overridden, empty or finished.
NiPoint3 PathFollower::Inventory3DManager_GetModelTranslate() const {
    const NiPoint3* position;
    if (!override && !stages.empty() && !finished) {
        position = &stages.back().node->worldTranslate;
    } else {
        position = &NiPoint3_ZERO_2;
    }
    return *position;
}
}   // namespace ns_Inventory3DManager_GetModelTranslate

// @f4 0x14128b4f0
namespace ns_Inventory3DManager_GetModelRotation {
struct Matrix3
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
};

struct CountHolder
{
    volatile int value; // +0x0
};

struct CountPlain
{
    int value; // +0x0
};

extern Matrix3 NiMatrix3_IDENTITY;

Matrix3* Inventory3DManager_GetModelRotation(void* self, Matrix3* result)
{
    CountPlain* plain = (CountPlain*)((uint8_t*)self + 0x40);
    CountHolder* count = (CountHolder*)((uint8_t*)self + 0x40);
    const Matrix3* matrix;
    if (*(void**)((uint8_t*)self + 0xa8) == 0 && plain->value != 0 && *((uint8_t*)self + 0x138) == 0)
    {
        unsigned int index = (unsigned int)count->value - 1;
        uint8_t* data = *(uint8_t**)((uint8_t*)self + 0x30);
        uint8_t* element = data + (uint64_t)index * 0xa0;
        void* model = *(void**)(element + 0x10);
        matrix = (const Matrix3*)((uint8_t*)model + 0x70);
    }
    else
    {
        matrix = &NiMatrix3_IDENTITY;
    }
    _mm_store_ps((float*)result, _mm_load_ps((const float*)matrix));
    _mm_store_ps((float*)((uint8_t*)result + 0x10), _mm_load_ps((const float*)((uint8_t*)matrix + 0x10)));
    _mm_store_ps((float*)((uint8_t*)result + 0x20), _mm_load_ps((const float*)((uint8_t*)matrix + 0x20)));
    return result;
}
}   // namespace ns_Inventory3DManager_GetModelRotation

// @f4 0x14128b560
namespace ns_Inventory3DManager_GetModelInitialRotation {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct LoadedInventoryModel;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    bool bInputEventHandlingEnabled;
};

class Inventory3DManager : public BSInputEventUser
{
public:
    void GetModelInitialRotation(NiMatrix3& arMatrix);

    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    void* unk28;
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
};

// src: PC_PDB_2019 0x14128b560
void Inventory3DManager::GetModelInitialRotation(NiMatrix3& arMatrix)
{
    arMatrix = InitialRotation;
}
}   // namespace ns_Inventory3DManager_GetModelInitialRotation

// @f4 0x14128b5e0
namespace ns_Inventory3DManager_GetModelScale {
extern const float real_3f800000; // 1.0

struct Data
{
    uint8_t unk00[0x6c];
    float   value; // 0x6c
};

// A 0xa0-byte entry.
struct Entry
{
    uint8_t         unk00[0x10];
    Data* data; // 0x10
    uint8_t         unk18[0x88];
};

struct Object
{
    float Inventory3DManager_GetModelScale() const;

    uint8_t          unk000[0x30];

    // A BSTArray of entries.
    struct Array
    {
        bool             empty() const { return size == 0; }
        Entry& back() const { return data[size - 1]; }

        Entry* data;     // 0x30
        uint32_t         capacity; // 0x38
        uint32_t         pad3C;
        uint32_t         size;     // 0x40
    } entries;
    uint8_t          unk048[0x60];
    void*            unkA8;   // 0xa8
    uint8_t          unk0B0[0x88];
    bool             unk138;  // 0x138
};

// The last entry's value, or 1 when there is none or the object is busy.
float Object::Inventory3DManager_GetModelScale() const
{
    if (unkA8 || entries.empty() || unk138)
    {
        return real_3f800000;
    }
    return entries.back().data->value;
}
}   // namespace ns_Inventory3DManager_GetModelScale

// @f4 0x14128b630
namespace ns_Inventory3DManager_SetModelScreenPosition {
// Inventory3DManager  // src: PDB 1.10.155
struct Inventory3DManager
{
    unsigned char pad0[0x10];
    signed char bUseBoundForScale : 1;
    signed char bStartedZoomThisFrame : 1;
    signed char bUseStoredModelPosition : 1;
    signed char bRotating : 1;
    signed char bModelPositionInScreenCoords : 1;
    signed char bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
};

// Inventory3DManager::SetModelScreenPosition  // src: PDB 1.10.155
void Inventory3DManager_SetModelScreenPosition(Inventory3DManager* self, const NiPoint3* arPosition, bool abScreenCoords)
{
    NiPoint3* pos = &self->ModelPosition;
    pos->x = arPosition->x;
    pos->y = arPosition->y;
    pos->z = arPosition->z;
    self->bModelPositionInScreenCoords = abScreenCoords;
}
}   // namespace ns_Inventory3DManager_SetModelScreenPosition

// @f4 0x14128b660
namespace ns_Inventory3DManager_SetModelScale {
struct Self {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
void Inventory3DManager_SetModelScale(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_Inventory3DManager_SetModelScale

// @f4 0x14128b670
namespace ns_Inventory3DManager_EnableRendering {
namespace Interface3D {
    class Renderer {
    public:
        uint8_t pad0[0x4d];
        unsigned char m4d;
    };
}

struct ScatterTable {
    uint32_t pad0;
    uint32_t size;
    uint32_t capacity;
    uint8_t padc[0x14];
    void* table;
};

class Inventory3DManager {
public:
    uint8_t pad0[0xc0];
    BSFixedString rendererName;
    uint8_t padC8[0x30];
    ScatterTable scatter;
};

extern unsigned char Inventory3DManager_AllRenderingDisabled;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);
void BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager_2(void*, void*, uint32_t, const BSFixedString*, void*);
Interface3D::Renderer* Interface3D_Renderer_GetByName(const BSFixedString*);

void Inventory3DManager_EnableRendering(Inventory3DManager* pThis, const BSFixedString& aUserID) {
    uint8_t result;
    __declspec(align(16)) uint32_t uiHash;
    ScatterTable& users = pThis->scatter;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&uiHash, (uint64_t)aUserID.pData, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_Inventory3DManager_2(&users, users.table, uiHash, &aUserID, &result);
    Interface3D::Renderer* pRenderer = Interface3D_Renderer_GetByName(&pThis->rendererName);
    if (pRenderer != 0) {
        unsigned char enabled;
        if (Inventory3DManager_AllRenderingDisabled != 0 || (users.size - users.capacity) != 0) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        pRenderer->m4d = enabled;
    }
}
}   // namespace ns_Inventory3DManager_EnableRendering

// @f4 0x14128b720
namespace ns_Inventory3DManager_DisableRendering {
class BSFixedString {
public:
    const void* pData;
};

struct BSTSetKeyValuePolicy;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class P> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class KVP, class Hash, class Alloc, unsigned int N> struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableBase {
protected:
    bool SetAtIfNotPresentImpl(const BSFixedString& arKey, const BSFixedString& arValue);

public:
    uint32_t uiPad00;           // 0x00
    uint32_t uiSize;            // 0x04 (capacity)
    uint32_t uiFree;            // 0x08
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >, 8> >
    FixedStringTableBase;

struct FixedStringSet : FixedStringTableBase {
    bool Insert(const BSFixedString& arKey) { return SetAtIfNotPresentImpl(arKey, arKey); }
    bool IsEmpty() const { return uiSize - uiFree == 0; }
};

extern bool Inventory3DManager_AllRenderingDisabled;

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& arName);

    void SetEnabled(bool abEnabled) { bEnabled = abEnabled; }

    uint8_t unk00[0x4d];
    bool bEnabled;              // 0x4d
};
}

class Inventory3DManager {
public:
    void DisableRendering(const BSFixedString& aUserID);

    void UpdateRendererEnabled()
    {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(str3DRendererName);
        if (renderer)
            renderer->SetEnabled(!Inventory3DManager_AllRenderingDisabled && DisableRendererUsers.IsEmpty());
    }

    uint8_t unk00[0xc0];
    BSFixedString str3DRendererName;    // 0xc0
    uint8_t unkC8[0x28];
    uint64_t unkF0;                     // 0xf0
    FixedStringSet DisableRendererUsers; // 0xf8
};

// src: PC_PDB_2019 0x14128b720
void Inventory3DManager::DisableRendering(const BSFixedString& aUserID)
{
    DisableRendererUsers.Insert(aUserID);
    UpdateRendererEnabled();
}
}   // namespace ns_Inventory3DManager_DisableRendering

// @f4 0x14128b790
namespace ns_Inventory3DManager_UpdateRenderingEnable {
struct Target
{
	char pad00[0x4d];
	uint8_t flag;               // 0x4d
};

struct Obj
{
	char pad00[0xc0];
	char sub[0x3c];             // 0xc0
	uint32_t a;                 // 0xfc
	uint32_t b;                 // 0x100
};

extern uint8_t Inventory3DManager_AllRenderingDisabled;

Target* Interface3D_Renderer_GetByName(void* sub);

void Inventory3DManager_UpdateRenderingEnable(Obj* self)
{
	Target* t = Interface3D_Renderer_GetByName(self->sub);
	if (t) {
		bool v = !Inventory3DManager_AllRenderingDisabled && self->a - self->b == 0;
		t->flag = v;
	}
}
}   // namespace ns_Inventory3DManager_UpdateRenderingEnable

// @f4 0x14128b7e0
namespace ns_Inventory3DManager_SetAllRenderingDisabled {
// The global input state.  src: reasoned name
extern "C" char Inventory3DManager_AllRenderingDisabled;

// The global handler object.  src: reasoned name
extern "C" char nsInventory3DManager_Active3DManagers_at_8[];

// Notifies the handler of the new state.  src: reasoned name
extern "C" void BSTScatterTableBase_ForEachImpl_Inventory3DManager(void* aHandler, void** aFlag);

// Stores the input mode and notifies the handler.
// src: reasoned name
void Inventory3DManager_SetAllRenderingDisabled(unsigned char a1)
{
    Inventory3DManager_AllRenderingDisabled = a1;
    unsigned char flag;
    memset(&flag, 0, sizeof(flag));
    void* p = &flag;
    BSTScatterTableBase_ForEachImpl_Inventory3DManager(nsInventory3DManager_Active3DManagers_at_8, &p);
}
}   // namespace ns_Inventory3DManager_SetAllRenderingDisabled

// @f4 0x14128b820
namespace ns_Inventory3DManager_StartMouseRotation {
struct Record
{
    unsigned char unknown[0x139];
    unsigned char value;
};

void Inventory3DManager_StartMouseRotation(Record* self)
{
    self->value = 1;
}
}   // namespace ns_Inventory3DManager_StartMouseRotation

// @f4 0x14128b830
namespace ns_Inventory3DManager_StopMouseRotation {
// src: REASONED sets the field to the observed constant.
void SetByteAt139To0(uint8_t* fields) {
    fields[313] = 0x0;
}
}   // namespace ns_Inventory3DManager_StopMouseRotation

// @f4 0x14128b840
namespace ns_Inventory3DManager_ShouldHandleEvent {
class BSFixedString;
class BSInputDeviceManager;

// src: modding community (InputEvent: slot 2 gives the control name; the device at +0x10)
class Inventory3DInputEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual const BSFixedString* v02();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t device;   // 10
};

// src: RTTI (.?AVInventory3DManager@@); fields from this function
struct Inventory3DManagerView {
    uint8_t unk00[0xb0];
    void* unkB0;     // B0 (the shown item)
    uint8_t unkB8[0x30];
    bool unkE8;      // E8
};

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;              // the input device manager
const BSFixedString* UserEvents_QRightStick();                    // the control the manager takes
bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager* manager);       // whether a gamepad is in use

// src: RTTI (slot 1 of Inventory3DManager's vtable, its input handler); the function's name is not known. Takes
// events while an item is shown: its own control, or (without a gamepad) keyboard and mouse events.
bool Inventory3DManager_ShouldHandleEvent(Inventory3DManagerView* manager, Inventory3DInputEvent* event)
{
    if (!manager->unkB0 || manager->unkE8) {
        return false;
    }
    const BSFixedString* control = UserEvents_QRightStick();
    if (*reinterpret_cast<const void* const*>(event->v02()) == *reinterpret_cast<const void* const*>(control) ||
        (!BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_116) && event->device <= 1)) {
        return true;
    }
    return false;
}
}   // namespace ns_Inventory3DManager_ShouldHandleEvent

// @f4 0x14128bc00
namespace ns_Inventory3DManager_HighlightPart_u_int {
class NiAVObject;
class BSFixedString;

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
    extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC;
}

class MemoryManager {
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();
    void Deallocate(void* apMemory, bool abAligned) throw();

    static MemoryManager& GetSingleton() throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

class BSGeometrySegmentFlagData {
public:
    void SetAllSegmentBoneNames(const BSFixedString& aBoneName) throw();
    void SetSegmentBoneName(unsigned int auiSegmentId, const BSFixedString& aBoneName) throw();

    uint8_t pad00[0x68];
};

class VatsEffectTarget {
public:
    VatsEffectTarget(NiAVObject* apObject) throw();
    ~VatsEffectTarget() throw();

    static void* operator new(size_t aSize) throw() {
        return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
    }

    static void operator delete(void* apPtr) throw() {
        MemoryManager::GetSingleton().Deallocate(apPtr, false);
    }

    volatile long uiRefCount;                  // 0x00
    uint8_t pad04[0x34];                       // 0x04
    BSGeometrySegmentFlagData segmentFlagData; // 0x38
    bool bSingleSegment;                       // 0xA0
    uint8_t padA1[7];                          // 0xA1
};

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(VatsEffectTarget* apPtr) throw() {
        if (apPtr) {
            _InterlockedIncrement(&apPtr->uiRefCount);
        }
    }

    static void Release(VatsEffectTarget* apPtr) throw() {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apPtr = 0) throw() : pPtr(apPtr) {
        RefCount::Acquire(pPtr);
    }

    ~BSTSmartPointer() throw() {
        RefCount::Release(pPtr);
    }

    T* operator->() const throw() { return pPtr; }

    T* pPtr;
};

class VatsEffectControl {
public:
    static void ClearTargets() throw();
    static void Enable(bool abEnable, bool abUnknown) throw();
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>& arTarget) throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) throw() {
        return static_cast<T*>(this->data)[auiIndex];
    }
};

struct LoadedInventoryModel {
    uint8_t pad00[0x10];
    NiAVObject* spModel;
    uint8_t pad18[0x88];
};

class BSInputEventUser {
public:
    uint8_t pad00[0x10];
};

class Inventory3DManager : public BSInputEventUser {
public:
    void HighlightPart(unsigned int auiIndex);
    __forceinline NiAVObject* GetLastModel() const throw() {
        uint32_t i = nModels - 1;
        return pModels[i].spModel;
    }

    uint8_t pad10[0x20];                                             // 0x10
    LoadedInventoryModel* pModels;                                   // 0x30
    uint8_t pad38[8];                                                // 0x38
    uint32_t nModels;                                                // 0x40
    uint8_t pad44[0x64];                                             // 0x44
    void* spLoadTask;                                                // 0xA8
    uint8_t padB0[0x84];                                             // 0xB0
    unsigned int uiHightlightedPart;                                 // 0x134
    bool bQueueShowItem;                                             // 0x138
};

// src: PC_PDB_2019 0x14128bc00
void Inventory3DManager::HighlightPart(unsigned int auiIndex) {
    uiHightlightedPart = auiIndex;
    if (!spLoadTask && nModels != 0 && !bQueueShowItem) {
        VatsEffectControl::ClearTargets();
        VatsEffectControl::Enable(false, false);
        BSTSmartPointer<VatsEffectTarget> sptarget(
            new VatsEffectTarget(GetLastModel()));
        VatsEffectTarget* pTarget = sptarget.pPtr;
        if (!pTarget->bSingleSegment) {
            pTarget->segmentFlagData.SetAllSegmentBoneNames(BSGeometrySegmentFlagData_SegmentBoneDisabledC);
        }
        pTarget->segmentFlagData.SetSegmentBoneName(
            (static_cast<uint32_t>(static_cast<uint8_t>(auiIndex)) << 16) | 0xff00,
            BSGeometrySegmentFlagData_SegmentBoneDefaultC);
        pTarget->bSingleSegment = true;
        VatsEffectControl::AddTarget(sptarget);
    }
}
}   // namespace ns_Inventory3DManager_HighlightPart_u_int

// @f4 0x14128bd60
namespace ns_Inventory3DManager_HighlightPart_NiAVObject {
// src: PC_PDB_2019 0x14128bd60

class NiAVObject;
class VatsEffectTarget;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool zero);
    void Deallocate(void* pMemory, bool flag);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pState);

    friend class VatsEffectTarget;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class VatsEffectTarget
{
public:
    __declspec(nothrow) VatsEffectTarget(NiAVObject* pWeaponPart);
    ~VatsEffectTarget();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&m_uiRefCount); }

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    static void operator delete(void* pMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(pMemory, false);
    }

private:
    volatile long m_uiRefCount;
    void* m_pUnk08;
    void* m_pUnk10;
    void* m_pUnk18;
    void* m_pUnk20;
    void* m_pUnk28;
    void* m_pUnk30;
    void* m_pUnk38;
    void* m_pUnk40;
    void* m_pUnk48;
    void* m_pUnk50;
    void* m_pUnk58;
    void* m_pUnk60;
    void* m_pUnk68;
    void* m_pUnk70;
    void* m_pUnk78;
    void* m_pUnk80;
    void* m_pUnk88;
    void* m_pUnk90;
    void* m_pUnk98;
    void* m_pUnkA0;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* Get() const { return m_pObject; }

    void Release()
    {
        T* pObject = m_pObject;
        if (pObject && pObject->DecRefCount() == 0)
            delete pObject;
    }

private:
    T* m_pObject;
};

class VatsEffectControl
{
public:
    static void ClearTargets();
    static void Enable(bool abEnable, bool abReset);
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& spTarget);
};

class Inventory3DManager
{
public:
    void HighlightPart(NiAVObject* pWeaponPart);
};

void Inventory3DManager::HighlightPart(NiAVObject* pWeaponPart)
{
    VatsEffectControl::ClearTargets();
    VatsEffectControl::Enable(false, false);
    BSTSmartPointer<VatsEffectTarget> sptarget = new VatsEffectTarget(pWeaponPart);
    VatsEffectControl::AddTarget(sptarget);
    sptarget.Release();
}
}   // namespace ns_Inventory3DManager_HighlightPart_NiAVObject

// @f4 0x14128be30
namespace ns_Inventory3DManager_StoreModelPosition {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class NiPoint2
{
public:
    float x;
    float y;
};

class NiMatrix3
{
public:
    float entry[3][4];
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float w;
    float x;
    float y;
    float z;
};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint32_t refCount;
    void* name;
    void* controllers;
    void* extraData;
    NiNode* parent;
    NiTransform local;
};

struct LoadedInventoryModel
{
    void* item;
    void* extra;
    NiAVObject* spModel;
    uint8_t unk18[0x88];
};

struct LoadedInventoryModelArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool empty() const { return size <= 0; }
    LoadedInventoryModel& back() { return static_cast<LoadedInventoryModel*>(data)[size - 1]; }
    LoadedInventoryModel& operator[](uint32_t index) { return static_cast<LoadedInventoryModel*>(data)[index]; }
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    bool inputEventHandlingEnabled;
};

class Inventory3DManager : public BSInputEventUser
{
public:
    void StoreModelPosition();

    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    uint32_t unk24;
    uint64_t unk28;
    LoadedInventoryModelArray LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
};

// src: PC_PDB_2019 0x14128be30
void Inventory3DManager::StoreModelPosition()
{
    if (!LoadedModelsA.empty())
    {
        bUseStoredModelPosition = true;
        LoadedInventoryModel& model = LoadedModelsA.back();
        StoredPostion = model.spModel->local.translate;
        StoredRotation.FromRotation(model.spModel->local.rotate);
    }
}
}   // namespace ns_Inventory3DManager_StoreModelPosition

// @f4 0x14128be80
namespace ns_Inventory3DManager_StoreModelXRotation {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& back() { return ((T*)data)[size - 1]; }
    uint32_t GetSize() const { return size; }
};


class NiPoint4
{
public:
    __m128 v;
};

__declspec(align(16)) class NiMatrix3
{
public:
    bool ToEulerAnglesZYX(float& arfZAngle, float& arfYAngle, float& arfXAngle) const;

    NiPoint4 entry[3];
};

class NiAVObject
{
public:
    char pad000[0x70];
    NiMatrix3 localRotate;              // 0x70 (local NiTransform)
};

class LoadedInventoryModel
{
public:
    char pad00[0x10];
    NiAVObject* spModel;      // 0x10
    char pad18[0xa0 - 0x18];
};

class Inventory3DManager
{
public:
    void StoreModelXRotation();

    char pad000[0x30];
    BSTArray<LoadedInventoryModel> LoadedModelsA;   // 0x30
    char pad48[0x60 - 0x48];
    NiMatrix3 InitialRotation;          // 0x60
    char pad90[0x120 - 0x90];
    float fStoredXRotation;             // 0x120
};

// src: PC_PDB_2019 0x14128be80
void Inventory3DManager::StoreModelXRotation()
{
    if (LoadedModelsA.GetSize() > 0)
    {
        NiMatrix3 rot = LoadedModelsA.back().spModel->localRotate;
        float fx, fy, fz;
        rot.ToEulerAnglesZYX(fx, fy, fz);
        float fxInitial, fyInitial, fzInitial;
        InitialRotation.ToEulerAnglesZYX(fxInitial, fyInitial, fzInitial);
        fStoredXRotation = fx - fxInitial;
    }
}
}   // namespace ns_Inventory3DManager_StoreModelXRotation
