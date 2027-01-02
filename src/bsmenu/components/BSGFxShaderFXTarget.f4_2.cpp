// Functions of bsmenu/components/BSGFxShaderFXTarget in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "shared/NiColorA.h"
#include "shared/NiRect.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSGFxShaderFXTarget.h"
#include "BSTObjectArena.h"

// @f4 0x1420f1f40  bsmenu/components/BSGFxShaderFXTarget.cpp:473

struct GameColorData {
    float values[24];
};

struct ApplyColorUpdateEvent {
    uint8_t value;
};

struct EventSinkList {
    uint8_t state[0x10];
};

namespace BSTGlobalEvent {
template <class Event>
struct EventSource {
    EventSource(void* owner);
    void* operator new(size_t, void* where) { return where; }
    void operator delete(void*, void*) {}
    uint8_t unk00[0x10];
    EventSinkList sinks;        // +0x10
};
}

struct ApplyColorUpdateEvent;

extern __declspec(align(16)) GameColorData BSGFxShaderFXTarget_GameColors;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
void BSTEventSource_ApplyColorUpdateEvent_Notify(EventSinkList* sinks, ApplyColorUpdateEvent* flag);


void BSGFxShaderFXTarget::SetGameColors(const GameColorData& arGameColors)
{
    ApplyColorUpdateEvent flag = ApplyColorUpdateEvent();
    BSGFxShaderFXTarget_GameColors = arGameColors;
    BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* source = BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent;
    if (!source) {
        source = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ApplyColorUpdateEvent) BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_ApplyColorUpdateEvent = source;
    }
    BSTEventSource_ApplyColorUpdateEvent_Notify(&source->sinks, &flag);
}


// @f4 0x1420f2360  bsmenu/components/BSGFxShaderFXTarget.cpp:253
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSGFxShaderFXTarget_GetColorQuads {
#define BSTARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019 (struct UIShaderColors, 0x38 bytes); member names reasoned
struct UIShaderColors
{
    NiColorA kColor;            // 0x00
    NiColorA BackgroundColor;  // 0x10
    NiColorA ColorMultipliers;         // 0x20
    float ColorBrightness;          // 0x30
    unsigned int EnabledStates;       // 0x34 (bit 0: the target draws a background, bit 1: it uses its colour bound rects)
};

// src: PC_PDB_2019 (struct UIShaderFXInfo, 0x50 bytes, 16-byte aligned like its array's allocator)
struct __declspec(align(16)) UIShaderFXInfo
{
    UIShaderFXInfo(NiRect<float> aRect, UIShaderColors aColors) : kRenderQuad(aRect), kShaderColors(aColors) {}

    NiRect<float> kRenderQuad;      // 0x00
    UIShaderColors kShaderColors;   // 0x10
};

// src: PC_PDB_2019 (class names; the functor's vtable is bound in the shared symbol map)
template <int N>
struct BSTAlignedHeapArrayAllocator
{
    struct AllocatorFunctor;

    // the shared kit's name for BSTAlignedHeapArrayAllocator<16>::Allocator
    class BSTAlignedHeapArrayAllocator_Allocator
    {
    public:
        typedef AllocatorFunctor functor_type;

        void* pBuffer;
        unsigned int iAllocSize;
    };

    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator_Allocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize) const;
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) const;
        void Deallocate() const;

        BSTAlignedHeapArrayAllocator_Allocator* pAllocator;
    };
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class A1, class A2>
    uint32_t Add(A1 aArg1, A2 aArg2)
    {
        const uint32_t uiIndex = AddUninitialized(typename Allocator::functor_type(this), this->iAllocSize, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            ::new (static_cast<T*>(this->pBuffer) + uiIndex) T(aArg1, aArg2);
        return uiIndex;
    }
};




class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    bool ShouldProvideQuads() const;

private:
    // src: PC_PDB_2019 (BSGFxShaderFXTarget::ShaderFXBounds, 0x14 bytes); member names reasoned
    struct ShaderFXBounds
    {
        NiRect<float> kBounds;   // 0x00
        float fAlpha;            // 0x10
    };

    void GetColorQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>& arColorFXInfosA) const;
    void GetColorBoundRects(BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>& arBoundsA) const;

    void* pApplyColorUpdateSink;                                  // 0x50 (BSTEventSink<ApplyColorUpdateEvent>)
    UIShaderColors ShaderFX;                                      // 0x58
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x90
    unsigned int eHUDColorType;                                   // 0xA8
    unsigned int eBackgroundColorType;                            // 0xAC
};

// src: PC_PDB_2019 0x1420f2360
void BSGFxShaderFXTarget::GetColorQuads(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>& arColorFXInfosA) const
{
    if (!ShouldProvideQuads())
        return;
    if (static_cast<bool>((ShaderFX.EnabledStates >> 1) & 1))
    {
        BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32> boundsA;
        GetColorBoundRects(boundsA);
        UIShaderColors copyShaderFX = ShaderFX;
        for (BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator kIter = boundsA.Begin(), kEnd = boundsA.End(); kIter != kEnd; ++kIter)
        {
            copyShaderFX.ColorMultipliers.a = kIter->fAlpha;
            arColorFXInfosA.Add(kIter->kBounds, copyShaderFX);
        }
    }
    else
    {
        for (BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>::const_iterator kIter = ShaderFXObjectsA.begin(), kEnd = ShaderFXObjectsA.end(); kIter != kEnd; ++kIter)
            (*kIter)->GetColorQuads(arColorFXInfosA);
    }
}
}   // namespace ns_BSGFxShaderFXTarget_GetColorQuads
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
