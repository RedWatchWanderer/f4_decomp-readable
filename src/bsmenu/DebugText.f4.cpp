// Functions of bsmenu/DebugText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "Setting.h"

// @f4 0x14211b100
namespace ns_DebugText_Print_char_int {
class NiColorA {
public:
  float r, g, b, a;
};
struct DrawText {
  virtual void Destroy();
  virtual void AddRef();
  virtual void Release();
  virtual void SetText(const char *, size_t);
};
struct DebugTextData {
  float fX, fY;
  int iJustify;
  void *spNode;
  char pText[16];
  float fDie;
  NiColorA Color;
  DrawText *pDrawText;
  DebugTextData();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS_2;
class MemoryManager;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *, const char *, size_t);
static inline void *allocate(size_t size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                       0, false);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(etMemContextS_2) {
    etMemContextS_2 = next;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class IDebugText {
public:
  virtual ~IDebugText();
};
class DebugText : public IDebugText {
  struct sPrintData {
    DebugTextData *pTextData;
    int eType, iIndex, iLineNumber;
    float fDie;
    int iFont;
  };
  char xFloatingTextList[24];
  struct PrintArray : BSTArrayHeapAllocator, BSTArrayBase {
    sPrintData *operator[](unsigned i) const {
      return static_cast<sPrintData **>(data)[i];
    }
    void push_back(sPrintData *const &record) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      unsigned index = AddUninitialized(functor, capacity, sizeof(record));
      if (index != ~0u)
        new (&static_cast<sPrintData **>(data)[index]) sPrintData *(record);
    }
  } xPrintData;
  BSSpinLock PrintLock;
  int iFontHeight, iHeight[3], iXLocation[3];

public:
  int Print(const char *apText, int aiIndex);
};
// src: PC_PDB_2019 0x14211b100
int DebugText::Print(const char *apText, int aiIndex) {
  bool found = false;
  MemoryContext context(7);
  {
    BSAutoLock<BSSpinLock> guard(PrintLock);

    for (unsigned i = 0; !found && i < xPrintData.size; ++i) {
      if (xPrintData[i]->iIndex == aiIndex) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(xPrintData[i]->pTextData->pText, apText, 0);
        found = true;
        xPrintData[i]->eType = 0;
      }
    }
    if (!found) {
      DebugTextData *data = new (allocate(sizeof(DebugTextData))) DebugTextData;
      BSStringT_char_1_DynamicMemoryManagementPol_Set(data->pText, apText, 0);
      sPrintData *record =
          static_cast<sPrintData *>(allocate(sizeof(sPrintData)));
      record->iIndex = aiIndex;
      record->pTextData = data;
      record->eType = 0;
      xPrintData.push_back(record);
    }
  }
  return aiIndex;
}
}   // namespace ns_DebugText_Print_char_int

// @f4 0x14211b620
namespace ns_DebugText_DeleteAllDebugText {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace Scaleform {
void* GetCurrentThreadId();
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
    int RefCount;
};
template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
    C* pObject;
};
namespace GFx {
class DrawText : public RefCountNTSImpl {
};
class DrawTextManager : public RefCountNTSImpl {
public:
    void SetCaptureThread(void* captureThreadId);
};
}
}

class BSScaleformManager {
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& arspManager);
};
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;   // BSScaleformManager::pinstanceS

class DebugTextData {
public:
    ~DebugTextData();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Scaleform::GFx::DrawText* pText;   // 40
};

class IDebugText {
public:
    virtual ~IDebugText();
};

class DebugText : public IDebugText {
public:
    struct sPrintData {
        DebugTextData* pData;
    };
    struct PrintArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        sPrintData*& operator[](uint32_t i) { return static_cast<sPrintData**>(data)[i]; }
        void clear() {
            if (data) {
                Deallocate();
                size = 0;
            }
        }
    };
    void DeleteAllDebugText();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PrintArray xPrintData;   // 20
    BSSpinLock PrintLock;    // 38
};

// src: PC_PDB_2019 0x14211b620
void DebugText::DeleteAllDebugText() {
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> spTextManager;
    BSTSingletonSDMBase_pinstanceS_52->GetTextManager(spTextManager);
    spTextManager->SetCaptureThread(Scaleform::GetCurrentThreadId());
    for (uint32_t i = 0; i < xPrintData.size; ++i) {
        xPrintData[i]->pData->pText->Release();
        DebugTextData* pData = xPrintData[i]->pData;
        if (pData) {
            pData->~DebugTextData();
            GetMemoryManager().Deallocate(pData, false);
        }
        sPrintData* pPrint = xPrintData[i];
        GetMemoryManager().Deallocate(pPrint, false);
    }
    xPrintData.clear();
}
}   // namespace ns_DebugText_DeleteAllDebugText

// @f4 0x14211b9b0
namespace ns_DebugText_ScaleformDisplayDebugText {
namespace Scaleform
{
class RefCountVImpl
{
public:
    void AddRef();
    void Release();
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }

    C* pObject;
};

void* GetCurrentThreadId();

namespace Render
{
class Viewport
{
public:
    Viewport(int bw, int bh, int left, int top, int w, int h, unsigned int flags = 0)
        : BufferWidth(bw), BufferHeight(bh), Left(left), Top(top), Width(w), Height(h), Flags(flags)
    {
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }

    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned int Flags;
};

class TreeRoot;

namespace ContextImpl
{
class RTHandle
{
public:
    class HandleData : public RefCountVImpl
    {
    };

    ~RTHandle();

    Ptr<HandleData> pData;
};

template <class T>
class DisplayHandle : public RTHandle
{
};
}
}

namespace GFx
{
class DrawTextManager : public RefCountNTSImpl
{
public:
    void SetCaptureThread(void* captureThreadId);
    void SetViewport(const Render::Viewport& viewport);
    void Capture(bool onChangeOnly);
    const Render::ContextImpl::DisplayHandle<Render::TreeRoot>& GetDisplayHandle() const;
};
}
}

class BSScaleformRenderer
{
public:
    bool DisplayMovie(Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot>& ahMovieDisplay, bool abClear);
};

class BSScaleformManager
{
public:
    virtual ~BSScaleformManager();

    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& aspTextManager);

    uint64_t uiUnknown08;             // meaning unknown
    uint64_t uiUnknown10;             // meaning unknown
    BSScaleformRenderer* pRenderer;   // name is a guess
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;   // BSScaleformManager::pinstanceS
extern int BSGraphics_gState_uiBackBufferWidth;                   // screen width (guess)
extern int BSGraphics_gState_uiBackBufferHeight;                   // screen height (guess)

template <class T>
class NiTList
{
public:
    void* m_pkHead;            // list item type not needed here
    void* m_pkTail;
    unsigned int m_uiCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct DebugTextData;

class IDebugText
{
public:
    virtual ~IDebugText();
};

class DebugText : public IDebugText
{
public:
    struct sPrintData;

    static DebugText* Instance(bool abCreate);
    static void ScaleformDisplayDebugText();

    NiTList<DebugTextData*> xFloatingTextList;
    BSTArray<sPrintData*, BSTArrayHeapAllocator> xPrintData;
    BSSpinLock PrintLock;
};

// src: PC_PDB_2019 0x14211b9b0
void DebugText::ScaleformDisplayDebugText()
{
    DebugText* pDebugText = Instance(true);
    if (pDebugText) {
        BSAutoLock<BSSpinLock> lock(pDebugText->PrintLock);
        Scaleform::Ptr<Scaleform::GFx::DrawTextManager> textManager;
        BSTSingletonSDMBase_pinstanceS_52->GetTextManager(textManager);
        Scaleform::Render::Viewport viewport(BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, 0, 0, BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight);
        textManager->SetCaptureThread(Scaleform::GetCurrentThreadId());
        textManager->SetViewport(viewport);
        textManager->Capture(true);
        Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> htextDisplay = textManager->GetDisplayHandle();
        BSTSingletonSDMBase_pinstanceS_52->pRenderer->DisplayMovie(htextDisplay, true);
    }
}
}   // namespace ns_DebugText_ScaleformDisplayDebugText

// @f4 0x14211bee0
namespace ns_ResizeDrawText {
namespace Scaleform
{
// src: Scaleform SDK (MemoryHeap; Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void Free(void* apMem);
};

// src: Scaleform SDK (Memory::pGlobalHeap 0x146577eb0)
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void Free(void* apMem) { pGlobalHeap->Free(apMem); }
};

// src: Scaleform SDK (String: tagged pointer to reference-counted DataDesc)
class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Free(this);
        }

        unsigned __int64 Size;   // 0x00
        volatile long RefCount;  // 0x08
    };

    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }

    unsigned __int64 HeapTypeBits;
};

// src: PC_PDB_2019 (RefCountNTSImpl: vtable, then count; Release 0x14210ecb0)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;   // 0x08
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const;
    void Release() const;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl
{
};

// src: Scaleform SDK (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Render::Size<T>)
template <class T>
class Size
{
public:
    Size() : Width(0), Height(0) {}
    Size(T aWidth, T aHeight) : Width(aWidth), Height(aHeight) {}
    Size(const Size<T>& arSize) : Width(arSize.Width), Height(arSize.Height) {}

    T Width;
    T Height;
};

// src: Scaleform SDK (Render::Point<T>)
template <class T>
class Point
{
public:
    Point() : x(0), y(0) {}
    Point(T aX, T aY) : x(aX), y(aY) {}

    T x;
    T y;
};

// src: Scaleform SDK (Render::Rect<T>)
template <class T>
class __declspec(align(16)) Rect
{
public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    Rect(T aLeft, T aTop, T aRight, T aBottom) : x1(aLeft), y1(aTop), x2(aRight), y2(aBottom) {}
    Rect(T aLeft, T aTop, const Size<T>& arSize) : x1(aLeft), y1(aTop), x2(aLeft + arSize.Width), y2(aTop + arSize.Height) {}
    void SetTopLeft(const Point<T>& arPt) { x1 = arPt.x; y1 = arPt.y; }
    void SetSize(const Size<T>& arSize) { x2 = x1 + arSize.Width; y2 = y1 + arSize.Height; }

    T x1;
    T y1;
    T x2;
    T y2;
};
}

namespace GFx
{
// src: PC_PDB_2019 (class DrawText, 16 bytes; virtual slots from DrawTextImpl's vtable)
class DrawText : public RefCountBaseNTS<DrawText, 325>
{
public:
    enum Alignment
    {
        Align_Left = 0,
        Align_Default = Align_Left,
        Align_Right = 1,
        Align_Center = 2,
        Align_Justify = 3
    };

    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual String GetText() const;                                  // 0x20
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void SetRect(const Render::Rect<float>& arViewRect);      // 0x98
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void SetAlignment(Alignment aAlignment);                 // 0xe8
};

// src: PC_PDB_2019 (DrawTextManager::GetTextExtent 0x1422ec0e0)
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, 325>
{
public:
    struct TextParams;
    Render::Size<float> GetTextExtent(const String& arString, float afWidth, const TextParams* apTextParams);
};
}
}

// src: PC_PDB_2019 (BSScaleformManager::GetTextManager 0x142110df0)
class BSScaleformManager
{
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& arManager);
};

// BSScaleformManager singleton pointer (0x1458de410)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;

// src: PC_PDB_2019 0x14211bee0
void ResizeDrawText(Scaleform::GFx::DrawText& arText, float afX, float afY, int aiJustify)
{
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> sptextManager;
    BSTSingletonSDMBase_pinstanceS_52->GetTextManager(sptextManager);
    Scaleform::Render::Size<float> textExtent = sptextManager->GetTextExtent(arText.GetText(), 0.0f, 0);
    Scaleform::Render::Rect<float> textRect;
    // Q14: Point<float> local gives struct-field operand order matching addss xmm6,[rsp+0x80] and /fp:fast subss +0.5f
    Scaleform::Render::Point<float> textPos(afX, afY);

    switch (aiJustify)
    {
    case 1:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Left);
        break;
    case 2:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Center);
        textPos.x -= textExtent.Width * 0.5f;
        break;
    case 3:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Right);
        textPos.x -= textExtent.Width;
        break;
    default:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Left);
        break;
    }

    textRect.SetTopLeft(textPos);
    textRect.SetSize(textExtent);
    arText.SetRect(textRect);
}
}   // namespace ns_ResizeDrawText

// @f4 0x142b15c60
namespace ns_init_iDebugTextLeftRightOffset {
// src: PC_PDB_2019 0x142b15c60: iDebugTextLeftRightOffset. One definition, two functions: its dynamic initializer 0x142b15c60 and its atexit
// destructor 0x142c01580.
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
}   // namespace ns_init_iDebugTextLeftRightOffset

// @f4 0x142b15cc0
namespace ns_init_iDebugTextTopBottomOffset {
// src: PC_PDB_2019 0x142b15cc0: iDebugTextTopBottomOffset. One definition, two functions: its dynamic initializer 0x142b15cc0 and its atexit
// destructor 0x142c015c0.
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
}   // namespace ns_init_iDebugTextTopBottomOffset

// @f4 0x142b15d60
namespace ns_init_xDebugTextColor {
// src: PC_PDB_2019 0x142b15d60: xDebugTextColor. One definition, two functions: its dynamic initializer 0x142b15d60 and its atexit
// destructor 0x142c01640.
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", 4294699519u);
}   // namespace ns_init_xDebugTextColor

// @f4 0x142c01580
namespace ns_atexit_iDebugTextLeftRightOffset {
// src: PC_PDB_2019 0x142b15c60: iDebugTextLeftRightOffset. One definition, two functions: its dynamic initializer 0x142b15c60 and its atexit
// destructor 0x142c01580.
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
}   // namespace ns_atexit_iDebugTextLeftRightOffset

// @f4 0x142c015c0
namespace ns_atexit_iDebugTextTopBottomOffset {
// src: PC_PDB_2019 0x142b15cc0: iDebugTextTopBottomOffset. One definition, two functions: its dynamic initializer 0x142b15cc0 and its atexit
// destructor 0x142c015c0.
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
}   // namespace ns_atexit_iDebugTextTopBottomOffset

// @f4 0x142c01640
namespace ns_atexit_xDebugTextColor {
// src: PC_PDB_2019 0x142b15d60: xDebugTextColor. One definition, two functions: its dynamic initializer 0x142b15d60 and its atexit
// destructor 0x142c01640.
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", 4294699519u);
}   // namespace ns_atexit_xDebugTextColor
