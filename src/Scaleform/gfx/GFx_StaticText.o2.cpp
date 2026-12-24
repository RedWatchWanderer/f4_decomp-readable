// Functions of Scaleform/gfx/GFx_StaticText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142301000
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_StaticText_2 {
struct ScaleformResource;
struct MemoryHeap;

struct ResourceEntry
{
    ScaleformResource* resource;
    void* context;
};

void Scaleform_RefCountNTSImpl_Release(ScaleformResource* resource);

inline void ReleaseEntries(ResourceEntry* entries, size_t first, size_t count)
{
    uintptr_t address = reinterpret_cast<uintptr_t>(entries + first + count) - sizeof(ResourceEntry);
    while (count)
    {
        const ResourceEntry& entry = *reinterpret_cast<const ResourceEntry*>(address);
        if (entry.resource)
            Scaleform_RefCountNTSImpl_Release(entry.resource);
        address -= sizeof(ResourceEntry);
        --count;
    }
}

struct ResourceArray
{
    ResourceEntry* entries;
    size_t size;
    size_t capacity;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_StaticText_2(MemoryHeap* heap, size_t requested);
};

void Scaleform_ArrayDataBase_Reserve_GFx_StaticText_2(ResourceArray* array, MemoryHeap* heap, size_t capacity);

void ResourceArray::Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_StaticText_2(MemoryHeap* heap, size_t requested)
{
    if (requested < size)
    {
        ReleaseEntries(entries, requested, size - requested);
        if (requested < capacity / 2)
            Scaleform_ArrayDataBase_Reserve_GFx_StaticText_2(this, heap, requested);
    }
    else if (requested > capacity)
    {
        Scaleform_ArrayDataBase_Reserve_GFx_StaticText_2(this, heap, requested + requested / 4);
    }
    size = requested;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_StaticText_2

// @f4 0x1423010c0
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_StaticText_3 {
struct GFxArrayData;
void Scaleform_ArrayDataBase_Reserve_GFx_StaticText_3(GFxArrayData* array, const void* heapAddr, uint64_t capacity);

struct GFxArrayData {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void ResizeNoConstruct(const void* heapAddr, uint64_t newSize);
};

// src: reasoned name (grows or shrinks the reserved block, then sets the element count)
void GFxArrayData::ResizeNoConstruct(const void* heapAddr, uint64_t newSize)
{
    if (newSize < size) {
        if (newSize < (capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_GFx_StaticText_3(this, heapAddr, newSize);
    } else if (newSize > capacity) {
        Scaleform_ArrayDataBase_Reserve_GFx_StaticText_3(this, heapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_StaticText_3

// @f4 0x142301400
namespace ns_Scaleform_GFx_StaticTextSnapshotData_SetSelectColor {
// permuter: matched under flags: /O2 /GS /MD /GR

extern void Scaleform_Render_Text_Highlighter_SetSelectColor(uint64_t, uint64_t);

void Scaleform_GFx_StaticTextSnapshotData_SetSelectColor(int64_t *argument1,uint32_t *argument2)
{
  int64_t value1;
  int64_t value3;
  uint64_t value2;

  value2 = 0;
  *(uint32_t *)(argument1 + 4) = *argument2;
  if ((uint64_t)argument1[1] > 0) {
    value3 = 0;
    do {
      int64_t * __restrict ptr = (int64_t *)(*argument1 + value3);
      value1 = *(int64_t *)(*ptr + 0x170);
      if (value1 != 0) {
        Scaleform_Render_Text_Highlighter_SetSelectColor((uint64_t)(value1), (uint64_t)(argument1 + 4));
      }
      value2 = value2 + 1;
      value3 = 0x10 + value3;
    } while (value2 < (uint64_t)argument1[1]);
  }
  return;
}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_SetSelectColor

// @f4 0x142301470
namespace ns_Scaleform_GFx_StaticTextSnapshotData_SetSelected {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextSnapshotData::SetSelected
// src: PC_PDB_2019 0x142301470

namespace Scaleform {

typedef size_t         UPInt;
typedef unsigned int   UInt32;
typedef unsigned char  UByte;

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(UInt32 c) { Raw = c; }
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

template<class T> class Ptr {
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

template<class T> inline T Min(T a, T b) { return (a < b) ? a : b; }

template<class T> class ArrayLH {
public:
    T*   Data;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }
};

namespace Render { namespace Text {

struct HighlightInfo {
    enum { Flag_Background = 0x8 };
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    UByte Flags;
    HighlightInfo() { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
    void SetBackgroundColor(const Color& backgr) { Flags |= Flag_Background; BackgroundColor = backgr; }
};

struct HighlightDesc {
    UPInt         StartPos;
    UPInt         Length;
    ptrdiff_t     Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
};

class Highlighter {
public:
    char pad[8];
    void Add(HighlightDesc& desc);
    void Remove(const HighlightDesc& desc);
};

}}

namespace GFx {

class StaticTextSnapshotData;

class StaticTextCharacter
{
public:
    class HighlightDesc
    {
    public:
        Render::Text::Highlighter HighlightManager;
        Render::Text::Highlighter& GetManager() { return HighlightManager; }
    };

    char           pad[0x170];
    HighlightDesc* pHighlight;
    HighlightDesc* CreateTextHighlighter();
    HighlightDesc* GetTextHighlighter() { return pHighlight; }
    friend class StaticTextSnapshotData;
protected:
    void           RecreateVisibleTextLayout();
};

class StaticTextSnapshotData
{
public:
    typedef Render::Text::HighlightDesc HighlightDesc;
    void SetSelected(UPInt start, UPInt end, bool bselect) const;

private:
    struct CharRef
    {
        Ptr<StaticTextCharacter> pChar;
        UPInt                    CharCount;
    };

    ArrayLH<CharRef> StaticTextCharRefs;
    char             SnapshotString[8];
    Color            SelectColor;
};

void StaticTextSnapshotData::SetSelected(UPInt start, UPInt end, bool bselect) const
{
    UPInt baseIdx = 0, lenUnprocessed = end - start, charStartIdx, charEndIdx;
    for (UPInt i = 0; i < StaticTextCharRefs.GetSize(); i++)
    {
        charStartIdx = baseIdx;
        charEndIdx = baseIdx + StaticTextCharRefs[i].CharCount;
        if ( (charStartIdx >= start && charStartIdx < end) ||
             (start >= charStartIdx && start < charEndIdx) )
        {
            StaticTextCharacter* pstc = StaticTextCharRefs[i].pChar.pObject;
            StaticTextCharacter::HighlightDesc* phighlight = pstc->GetTextHighlighter();
            if (!phighlight)
                phighlight = pstc->CreateTextHighlighter();
            HighlightDesc desc;
            desc.Info.SetBackgroundColor(SelectColor);
            desc.StartPos = (baseIdx > start) ? 0 : (start - baseIdx);
            desc.Length = Min(lenUnprocessed, StaticTextCharRefs[i].CharCount - desc.StartPos);
            desc.GlyphNum = desc.Length;
            desc.AdjStartPos = desc.StartPos;
            if (bselect)
            {
                phighlight->GetManager().Add(desc);
            }
            else
            {
                phighlight->GetManager().Remove(desc);
            }
            lenUnprocessed -= desc.Length;
            pstc->RecreateVisibleTextLayout();
        }
        baseIdx = charEndIdx;
    }
}

}}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_SetSelected

// @f4 0x142301600
namespace ns_Scaleform_GFx_StaticTextCharacter_SetTextFilters {
extern "C" void Scaleform_GFx_StaticTextCharacter_RecreateVisibleTextLayout(void* dst, void* src);

struct CopiedFields {
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    float    f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint8_t  f4c;
};

void Scaleform_GFx_StaticTextCharacter_SetTextFilters(void* dst, void* src)
{
    CopiedFields* d = (CopiedFields*)((char*)dst + 0x130);
    CopiedFields* s = (CopiedFields*)((char*)src + 0x10);
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f1c = s->f1c;
    d->f20 = s->f20;
    d->f24 = s->f24;
    d->f28 = s->f28;
    uint32_t v2c = s->f2c;
    __m128 v30 = _mm_load_ss(&s->f30);
    d->f2c = v2c;
    _mm_store_ss(&d->f30, v30);
    d->f34 = s->f34;
    d->f38 = s->f38;
    d->f3c = s->f3c;
    d->f40 = s->f40;
    d->f44 = s->f44;
    d->f48 = s->f48;
    d->f4c = s->f4c;
    Scaleform_GFx_StaticTextCharacter_RecreateVisibleTextLayout(dst, src);
}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_SetTextFilters

// @f4 0x1423016a0
namespace ns_Scaleform_GFx_StaticTextCharacter_HighlightDesc_Validate {
// Scaleform_GFx_StaticTextCharacter_HighlightDesc_Validate: sets a byte flag at offset 0x30.
// src: reasoned name from the single immediate store (bool field write).
struct Unk {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    bool  f30;
};

void Scaleform_GFx_StaticTextCharacter_HighlightDesc_Validate(Unk* self) {
    self->f30 = true;
}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_HighlightDesc_Validate
