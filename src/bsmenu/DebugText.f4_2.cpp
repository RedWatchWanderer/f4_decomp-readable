// Functions of bsmenu/DebugText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <string.h>

// @f4 0x14211c040
namespace ns_CreateDrawText {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* allocationMethods[12];
        void (*Free)(MemoryHeap* heap, void* memory);
    };
    const VTable* methods;

public:
    void Free(void* memory) { methods->Free(this, memory); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
    struct DataDesc {
        size_t size;
        volatile long refCount;
    };
    uintptr_t taggedData;

public:
    String(const String& other);

    ~String() {
        DataDesc* data = reinterpret_cast<DataDesc*>(taggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->refCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(data);
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

template <class T>
class Ptr {
public:
    Ptr() : pointer(nullptr) {}

    ~Ptr() {
        if (pointer) {
            pointer->Release();
        }
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

namespace Render {
template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <>
class Rect<float> {
public:
    Rect() : coordinates(_mm_setzero_ps()) {}

private:
    union {
        __m128 coordinates;
        struct {
            float x1;
            float y1;
            float x2;
            float y2;
        };
    };
};
}

namespace GFx {
class DrawText;

class DrawTextManager : public RefCountNTSImpl {
public:
    enum Align { Align_Left };
    enum VAlign { VAlign_Top };
    enum FontStyleType { Normal };

    struct TextParams {
        unsigned int textColor;
        Align horizontalAlignment;
        VAlign verticalAlignment;
        FontStyleType fontStyle;
        float fontSize;
        String fontName;
        bool underline;
        bool multiline;
        bool wordWrap;
    };

    const TextParams& GetDefaultTextParams() const;
    DrawText* CreateText(const char* text, const Render::Rect<float>& bounds,
                         const TextParams* params, unsigned int depth);
};
}
}

class BSScaleformManager {
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& manager);
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;

void ResizeDrawText(Scaleform::GFx::DrawText& text, float width, float height, int alignment);

// src: PC_PDB_2019 0x14211c040
Scaleform::GFx::DrawText* CreateDrawText(const char* text, float width, float height, int alignment) {
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> manager;
    BSTSingletonSDMBase_pinstanceS_52->GetTextManager(manager);
    const Scaleform::GFx::DrawTextManager::TextParams params = manager->GetDefaultTextParams();
    Scaleform::Render::Rect<float> bounds;
    Scaleform::GFx::DrawText* drawText = manager->CreateText(text, bounds, &params, UINT32_MAX);
    ResizeDrawText(*drawText, width, height, alignment);
    return drawText;
}
}   // namespace ns_CreateDrawText

// @f4 0x14211c350
namespace ns_DebugTextData_ctor {
extern unsigned __int64 DynamicMemoryManagementPol_char_1_Allocate(void *, unsigned __int64, char *&);
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS_2) { etMemContextS_2 = category; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

template <class T, int N> class DynamicMemoryManagementPol {};
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N> {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  __forceinline void SetEmpty() {
    char *old = pString;
    size_t count = 1;
    if (count > sMaxLen) {
      size_t allocated = DynamicMemoryManagementPol_char_1_Allocate(this, count, pString);
      sMaxLen = static_cast<unsigned short>(allocated <= 0xffff ? allocated : 0xffff);
      if (sMaxLen < count)
        count = sMaxLen;
    }
    if (pString) {
      if (count) {
        pString[0] = 0;
        sLen = 0;
      } else {
        pString = 0;
        sLen = sMaxLen = 0;
      }
      if (old != pString && old)
        MemoryManager::Instance().Deallocate(old, false);
    }
  }
  T *pString;
  unsigned short sLen, sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class NiNode : public NiRefObject {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *m_pObject;
};
class NiColorA {
public:
  NiColorA() : r(0), g(0), b(0), a(0) {}
  float r, g, b, a;
};
namespace Scaleform { namespace GFx { class DrawText; } }

class DebugTextData {
public:
  DebugTextData();
  float fX, fY;
  int iJustify;
  NiPointer<NiNode> spNode;
  BSString pText;
  float fDie;
  NiColorA Color;
  Scaleform::GFx::DrawText *pDrawText;
};

// src: PC_PDB_2019 0x14211c350
DebugTextData::DebugTextData() {
  MemoryContext context(7);
  fX = 0.0f;
  fY = 0.0f;
  iJustify = 0;
  spNode = 0;
  pText.SetEmpty();
  fDie = -1.0f;
  pDrawText = 0;
}
}   // namespace ns_DebugTextData_ctor

// @f4 0x14211c590
namespace ns_DebugTextData_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 uiSize, T*& rpBuffer);

    void Deallocate(T*& rpBuffer)
    {
        T* pBuffer = rpBuffer;
        if (pBuffer)
        {
            MemoryManager::GetSingleton().Deallocate(pBuffer, false);
            rpBuffer = 0;
        }
    }
};

template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    __forceinline ~BSStringT()
    {
        Set("", 0);
        this->Deallocate(pString);
    }

    __forceinline bool Set(const T* apString, unsigned int auiLength)
    {
        T* pOld = pString;
        unsigned __int64 uiLength = auiLength ? auiLength : (apString ? strlen(apString) : 0);
        unsigned __int64 uiRequired = uiLength + 1;
        if (uiRequired > sMaxLen)
        {
            unsigned __int64 uiAllocated = this->Allocate(uiRequired, pString);
            unsigned short usMaxLen = 0xffff;
            if (uiAllocated <= usMaxLen)
                usMaxLen = (unsigned short)uiAllocated;
            uiAllocated = usMaxLen;
            sMaxLen = (unsigned short)uiAllocated;
            if (uiAllocated < uiRequired)
                uiRequired = uiAllocated;
        }
        if (pString)
        {
            if (uiRequired)
            {
                memcpy(pString, apString, uiLength);
                pString[uiLength] = 0;
                sLen = (unsigned short)uiLength;
            }
            else
            {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
            if (pOld != pString)
                this->Deallocate(pOld);
        }
        return true;
    }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& rlCount)
    {
        if (rlCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct NiColorA
{
    float r, g, b, a;
};

namespace Scaleform { namespace GFx { class DrawText; } }

struct DebugTextData
{
    float fX;
    float fY;
    int iJustify;
    NiPointer<NiNode> spNode;
    BSStringT<char, -1, DynamicMemoryManagementPol> pText;
    float fDie;
    NiColorA Color;
    Scaleform::GFx::DrawText* pDrawText;

    ~DebugTextData();
};

// src: PC_PDB_2019 0x14211c590
DebugTextData::~DebugTextData()
{
}
}   // namespace ns_DebugTextData_dtor
