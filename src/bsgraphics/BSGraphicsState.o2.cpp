// Functions of bsgraphics/BSGraphicsState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "NiPoint2.h"

// @f4 0x141d23130
namespace ns_BSGraphics_State_UpdatePreviousFrameCameraData {
namespace BSGraphics {

struct Matrix4 {
    Matrix4& operator=(const Matrix4& m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; return *this; }
    __m128 r[4];
};

struct ViewData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    Matrix4 ViewProjMat;                     // 110
    Matrix4 ViewProjMatrixUnjittered;        // 150
    Matrix4 PreviousViewProjMatrixUnjittered;   // 190
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
};

struct CameraStateData {
    ViewData CamViewData;          // 000
    NiPoint3 PosAdjust;            // 210
    NiPoint3 CurrentPosAdjust;     // 21c
    NiPoint3 PreviousPosAdjust;    // 228
    const void* pReferenceCamera;  // 238
    bool UseJitter;                // 240
};

class State {
public:
    void UpdatePreviousFrameCameraData(CameraStateData& arCameraStateData);
};

}

// src: PC_PDB_2019 0x141d23130
void BSGraphics::State::UpdatePreviousFrameCameraData(CameraStateData& arCameraStateData) {
    arCameraStateData.CamViewData.PreviousViewProjMatrixUnjittered = arCameraStateData.CamViewData.ViewProjMatrixUnjittered;
    arCameraStateData.CamViewData.ViewProjMatrixUnjittered = arCameraStateData.CamViewData.ViewProjMat;
    arCameraStateData.PreviousPosAdjust = arCameraStateData.CurrentPosAdjust;
    arCameraStateData.CurrentPosAdjust = arCameraStateData.PosAdjust;
}
}   // namespace ns_BSGraphics_State_UpdatePreviousFrameCameraData

// @f4 0x141d231f0
namespace ns_BSGraphics_State_FindCameraStateData {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T* get() const { return current; }
private:
    T* current;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin();
    BSTArrayIterator<T> end();
};

class NiCamera;
namespace BSGraphics {
    struct __declspec(align(16)) CameraStateData {
        unsigned char unk000[0x238];
        const NiCamera* pReferenceCamera;
        bool UseJitter;
    };
    class State {
    private:
        CameraStateData* FindCameraStateData(const NiCamera* apCamera, bool aAddJitter);
        unsigned char unk000[0x140];
        BSTArray<CameraStateData, BSTArrayHeapAllocator> kCameraDataCacheA;
    };
}

// src: PC_PDB_2019 0x141d231f0
BSGraphics::CameraStateData* BSGraphics::State::FindCameraStateData(const NiCamera* apCamera, bool aAddJitter)
{
    const auto first = kCameraDataCacheA.begin();
    const auto end = kCameraDataCacheA.end();
    auto current = first.get();
    const auto last = end.get();
    for (; current != last; ++current) {
        CameraStateData& data = *current;
        if (data.pReferenceCamera == apCamera && data.UseJitter == aAddJitter)
            return &data;
    }
    return 0;
}
}   // namespace ns_BSGraphics_State_FindCameraStateData

// @f4 0x141d23290
namespace ns_lambda_899f2f99_operator_call {
void BSGraphics_State_UpdatePreviousFrameCameraData(void* target);

int32_t lambda_899f2f99_operator_call(void** owner)
{
    BSGraphics_State_UpdatePreviousFrameCameraData(*owner);
    return true;
}
}   // namespace ns_lambda_899f2f99_operator_call

// @f4 0x141d23310
namespace ns_BSGraphics_CreateDefaultTexture {
// Creates a small texture filled with a solid colour, random grey noise or caller-supplied values.

// src: PC_PDB_2019
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41d40
    BSFixedString(const char* text);
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class MemoryManager
{
public:
    // src: PC_PDB_2019
    class AutoScrapBuffer
    {
    public:
        // src: PC_PDB_2019 0x141b0ecc0
        AutoScrapBuffer(size_t size, size_t alignment);
        // src: PC_PDB_2019 0x141b0ed40
        ~AutoScrapBuffer();

        void* data;
    };
};

// src: PC_PDB_2019
namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12d20
    uint32_t UnsignedInt(uint32_t low, uint32_t high);
}

// src: PC_PDB_2019
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            DeleteThis();
        }
    }

    long refCount;
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
            {
                other->IncRefCount();
            }
            object = other;
            if (old)
            {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

class NiTexture;

// src: PC_PDB_2019
namespace BSGraphics
{
    class Texture;

    // src: PC_PDB_2019
    enum Usage
    {
        USAGE_DEFAULT = 0
    };

    // src: PC_PDB_2019
    enum Format
    {
        FORMAT_1C = 0x1C
    };

    // src: PC_PDB_2019
    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d0ee30
        Texture* CreateTextureFromBuffer(uint32_t width, uint32_t height, char* buffer, bool unk4, bool unk5, Usage usage,
                                         Format format, bool unk8);
    };

    // src: PC_PDB_2019
    enum CreateDefaultTextureMode
    {
        CREATE_DEFAULT_TEXTURE_MODE_SOLID = 0,
        CREATE_DEFAULT_TEXTURE_MODE_RANDOM = 1,
        CREATE_DEFAULT_TEXTURE_MODE_VALUES = 2
    };

    void CreateDefaultTexture(NiPointer<NiTexture>& texture, const char* name, uint32_t width, uint32_t height,
                              CreateDefaultTextureMode mode, uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha,
                              uint32_t* values);
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019
class NiTexture : public NiRefObject
{
public:
    // src: PC_PDB_2019 0x141ba5220
    static NiTexture* CreateEmpty(const BSFixedString& name, bool unk2, bool unk3);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BSGraphics::Texture* rendererTexture;
};

// src: PC_PDB_2019 0x141d23310
void BSGraphics::CreateDefaultTexture(NiPointer<NiTexture>& texture, const char* name, uint32_t width, uint32_t height,
                                      CreateDefaultTextureMode mode, uint32_t red, uint32_t green, uint32_t blue,
                                      uint32_t alpha, uint32_t* values)
{
    NiTexture* newTexture = NiTexture::CreateEmpty(BSFixedString(name), false, false);
    MemoryManager::AutoScrapBuffer buffer(width * height * 4, 8);
    uint8_t* pixel = static_cast<uint8_t*>(buffer.data);
    for (uint32_t y = 0; y < height; ++y)
    {
        for (uint32_t x = 0; x < width; ++x)
        {
            if (mode == CREATE_DEFAULT_TEXTURE_MODE_RANDOM)
            {
                red = green = blue = alpha = BSRandom::UnsignedInt(0, 256);
            }
            else if (mode == CREATE_DEFAULT_TEXTURE_MODE_VALUES)
            {
                red = green = blue = alpha = values[y * width + x];
            }
            pixel[0] = (uint8_t)red;
            pixel[1] = (uint8_t)green;
            pixel[2] = (uint8_t)blue;
            pixel[3] = (uint8_t)alpha;
            pixel += 4;
        }
    }
    newTexture->rendererTexture = BSGraphics_gRenderer.CreateTextureFromBuffer(width, height, static_cast<char*>(buffer.data),
                                                                        false, false, USAGE_DEFAULT, FORMAT_1C, false);
    texture = newTexture;
}
}   // namespace ns_BSGraphics_CreateDefaultTexture

// @f4 0x141d234a0
namespace ns_BSTArray_ForEach_lambda_7daeea06 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin();
    BSTArrayIterator<T> end();
    template<class F> BSContainer::ForEachResult ForEach(const F& functor);
};

class NiCamera;
namespace BSGraphics {
    struct __declspec(align(16)) CameraStateData {
        unsigned char unk000[0x238];
        const NiCamera* pReferenceCamera;
        bool UseJitter;
    };
}

struct FindCameraState {
    const NiCamera* const& camera;
    const bool& addJitter;
    BSGraphics::CameraStateData*& found;

    BSContainer::ForEachResult operator()(BSGraphics::CameraStateData& data) const
    {
        if (data.pReferenceCamera == camera && data.UseJitter == addJitter) {
            found = &data;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x141d234a0
template<class T, class Allocator>
template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    auto& range = *this;
    const auto first = range.begin();
    const auto last = range.end();
    for (auto item = first; item != last; ++item) {
        if (functor(*item) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::ForEach(const FindCameraState&);
}   // namespace ns_BSTArray_ForEach_lambda_7daeea06

// @f4 0x141d23530
namespace ns_BSTArray_ForEach_lambda_899f2f99 {
class NiCamera;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSGraphics {
typedef DirectX::XMMATRIX CameraMatrix;

struct CameraStateData
{
    unsigned char RenderTransforms[0x110];
    CameraMatrix ViewProjection;
    CameraMatrix PreviousViewProjection;
    CameraMatrix OlderViewProjection;
    unsigned char FrustumState[0x40];
    NiPoint3 Position;
    NiPoint3 PreviousPosition;
    NiPoint3 OlderPosition;
    const NiCamera* pCamera;
    bool bJittered;
};
}

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : pItem(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return pItem != other.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }

private:
    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __declspec(noalias) BSTArrayIterator<T> begin();
    __declspec(noalias) BSTArrayIterator<T> end();

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct AdvanceCameraHistory
{
    void operator()(BSGraphics::CameraStateData& camera) const
    {
        camera.OlderViewProjection = camera.PreviousViewProjection;
        camera.PreviousViewProjection = camera.ViewProjection;
        // Q14: Copy the position components in order to retain the original loop cursor.
        camera.OlderPosition.x = camera.PreviousPosition.x;
        camera.OlderPosition.y = camera.PreviousPosition.y;
        camera.OlderPosition.z = camera.PreviousPosition.z;
        camera.PreviousPosition.x = camera.Position.x;
        camera.PreviousPosition.y = camera.Position.y;
        camera.PreviousPosition.z = camera.Position.z;
    }
};

// src: PC_PDB_2019 0x141d23530
template <>
template <>
BSContainer::ForEachResult BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::ForEach(
    const AdvanceCameraHistory& functor)
{
    for (BSGraphics::CameraStateData& camera : *this)
        functor(camera);

    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_899f2f99

// @f4 0x141d23650
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_ctor {
struct BSTArrayHeapAllocator_ctor_ : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_ctor_();
    ~BSTArrayHeapAllocator_ctor_();
};

struct BSTArrayBase_ctor_ : BSTArrayBase
{
    BSTArrayBase_ctor_();
};

namespace BSGraphics
{
    struct CameraStateData;
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x141d23650
template <>
BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_ctor

// @f4 0x141d236d0
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x141d236d0


// BSTArray<T, BSTArrayHeapAllocator>::~BSTArray(): free the heap block (clearing the element
// count), destroy the shared element-count base, then destroy the allocator base.

void BSTArrayHeapAllocator_Deallocate(void* apAllocator);   // BSTArrayHeapAllocator::Deallocate
void BSTArrayBase_dtor(void* apBase);        // BSTArrayBase destructor
void BSTArrayHeapAllocator_dtor(void* apAllocator);   // BSTArrayHeapAllocator destructor

struct HeapAllocStub
{
	void BSTArrayHeapAllocator_Deallocate();
	void BSTArrayHeapAllocator_dtor();

	void*        m_pData;       // +0x00
	unsigned int m_iCapacity;   // +0x08
	unsigned int m_uiPad;       // +0x0c

	~HeapAllocStub() { BSTArrayHeapAllocator_dtor(); }
};

struct ArrayCountStub
{
	void BSTArrayBase_dtor();

	int m_iSize;      // +0x10
	int m_iCapacity;  // +0x14

	~ArrayCountStub() { BSTArrayBase_dtor(); }
};

class BSTArray_141d236d0
{
public:
	~BSTArray_141d236d0();

	HeapAllocStub  m_alloc;   // +0x00
	ArrayCountStub m_base;    // +0x10
};

BSTArray_141d236d0::~BSTArray_141d236d0()
{
	if (m_alloc.m_pData)
	{
		m_alloc.BSTArrayHeapAllocator_Deallocate();
		m_base.m_iSize = 0;
	}
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_dtor

// @f4 0x141d23770
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Add {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char NiPoint2_ZERO[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable_global[];

inline __int64 ehdtor(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)BSTArrayBase_IAllocatorFunctor_vftable_global);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; LFrame(__int64 table, __int64 allocator) { q[0] = table; q[1] = allocator; } ~LFrame() { ehdtor((__int64)this); } };

int BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Add(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1007;
    unsigned int v1012;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    v1002 = (__int64)((__int64)(a0));
    v1003 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    {
        LFrame lframe(v1003, (__int64)(a0));
        v1004 = (__int64)((__int64)(a0) + (__int64)16);
        v1005 = (unsigned int)((int)592);
        v1006 = (unsigned int)(*(int*)((char*)(v1002) + 8));
        v1007 = (__int64)((__int64)&lframe);
        v1012 = (int)BSTArrayBase_AddUninitialized((__int64)(v1004), (__int64)(v1007), (int)((int)(v1006)), (int)((int)(v1005)));
        v1021 = (unsigned int)(v1012);
    }
    if (v1012 != (unsigned int)(-1)) {
        v1022 = (unsigned int)(v1021);
        v1023 = (__int64)(v1022 * (__int64)592);
        v1024 = (__int64)(v1023 + (__int64)*(__int64*)((char*)(v1002)));
        if (v1024 != (__int64)0) {
            v1025 = (unsigned int)((unsigned int)0);
            *(int*)((char*)(v1024)) = (int)((unsigned int)(v1025));
            *(int*)((char*)(v1024) + 4) = (int)((int)1065353216);
            *(__int64*)((char*)(v1024) + 8) = (__int64)((__int64)1065353216);
            v1026 = (__int64)((__int64)(*(__int64*)NiPoint2_ZERO));
            *(__int64*)((char*)(v1024) + 16) = (__int64)(v1026);
            *(__int64*)((char*)(v1024) + 568) = (__int64)(v1025);
            *(unsigned char*)((char*)(v1024) + 576) = (unsigned char)((unsigned char)1);
        }
    }
    v1027 = (unsigned int)(v1021);
    return (int)((int)(v1027));
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Add

// @f4 0x141d23800
namespace ns_BSTArray_AddUninitialized_BSGraphicsState {
// src: PC_PDB_2019 0x141d23800
namespace BSGraphics { struct CameraStateData { char data[0x250]; }; }

extern void* BSTArrayBase_IAllocatorFunctor_vftable[]; // ??_7IAllocatorFunctor@BSTArrayBase@@6B@

template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : kFunctor(apAllocator) {}
    ~FunctorScope() { *(void***)&kFunctor = BSTArrayBase_IAllocatorFunctor_vftable; }
    BSTArrayAllocatorFunctor<A> kFunctor;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int AddUninitialized()
    {
        FunctorScope<Allocator> kScope(this);
        return BSTArrayBase::AddUninitialized(kScope.kFunctor, capacity, sizeof(T));
    }
};

template unsigned int BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_AddUninitialized_BSGraphicsState

// @f4 0x141d23840
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Clear {
struct BSGraphics_CameraStateData;  // BSGraphics::CameraStateData

// BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>
struct BSGraphics_CameraStateDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_CameraStateDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Clear

// @f4 0x141d238e0
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_SetAllocSize {
// bool BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x141d238e0
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor() { functor.allocator = 0; }
};

struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_SetAllocSize(uint32_t allocSize);
};

bool Array::BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_SetAllocSize(uint32_t allocSize)
{
    Functor f(&allocator);
    return BSTArrayBase_SetAllocSize(&base, f.functor, allocator.capacity, allocSize, 0x250);
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141d239d0
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_begin

// @f4 0x141d239f0
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_end {
uint64_t BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_end(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x250) + value2);
    return arg2;
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_end
