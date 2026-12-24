// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420a5240
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetDisplayInfo {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GFxValueImpl.cpp:1061 (AS3ValueObjectInterface::GetDisplayInfo, i.e. GFx::Value::ObjectInterface::GetDisplayInfo)
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Player.h:465 (Value::DisplayInfo), GFx_DisplayObject.h:133 (GeomDataType),
//      Render/Render_Matrix3x4.h, Render_Matrix4x4.h (identity ctors, copy), Render_TreeNode.h:216 + Render_Context.h:593 (GetEdgeAAMode via EntryRef)
// src: PC_PDB_2019 0x1420a5240
// Note: virtual slots 1..81 are named from PDB (pdb_types.py --show Scaleform::GFx::DisplayObjectBase) and GFx_DisplayObject.h
//       in the same order (slot 0 = destructor, IsVerboseActionErrors is an override with no new slot).

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef double Double;

class Log;                                   // src: Kernel/SF_Log.h:153
template <class C> class Ptr;                // src: Kernel/SF_RefCount.h:364

namespace Render {

template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05;  }

// src: Render/Render_Constants.h:33-39
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};

// src: Render/Render_States.h:36-63 (full enum, transcribed)
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid
};

// src: Render/Render_Types2D.h:186 (Point), :344 (Rect), :817-819 (PointF, RectF)
template <class T> class Point;
template <class T> class Rect;
// src: Render/Render_CxForm.h:25 (Cxform)
class Cxform;
// src: Render/Render_Filters.h:364 (FilterSet)
class FilterSet;
// src: Render/Render_TreeNode.h:490 (TreeContainer)
class TreeContainer;
class TreeNode;
namespace ContextImpl { class Context; }     // src: Render/Render_Context.h:61-62

template<typename T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];          // src: Render/Render_Matrix2x4.h:1157 (SF_SIMD_ALIGN)

    inline Matrix2x4();
    void SetIdentity();
};

template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}

template<typename T>
void Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}

typedef Matrix2x4<float> Matrix2F;

template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    static const unsigned Rows = 3;
    __declspec(align(16)) float M[Rows][4];   // src: Render/Render_Matrix3x4.h:937 (SF_SIMD_ALIGN)
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    Matrix3x4()                              { SetIdentity(); }
    Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }

    inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
    {
        Set(m);
        return *this;
    }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
    inline void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};

template<typename T>
inline void Matrix3x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
}

template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};

template <>
class Matrix4x4Data<float>
{
public:
    static const unsigned Rows = 4;
    __declspec(align(16)) float M[Rows][4];   // src: Render/Render_Matrix4x4.h:84 (SF_SIMD_ALIGN)
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    Matrix4x4()                              { SetIdentity(); }
    Matrix4x4(const Matrix4x4 &mat)          { *this = mat;  }

    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
    inline void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};

template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}

typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

class Cxform
{
public:
    float M[2][4];
};

// Render node access (Render/Render_Context.h Entry / EntryData / EntryPage / SnapshotPage / EntryRef)
namespace ContextImpl {

class EntryData                              // src: Render/Render_Context.h:355-370 (Type at +0x8, Flags at +0xA)
{
public:
    virtual ~EntryData();
    UInt16 Type;
    UInt16 Flags;
    unsigned GetFlags() const { return Flags; }
};

struct EntryPage;
struct SnapshotPage;
class Snapshot;

struct SnapshotPage                          // src: Render/Render_Context.h:616-632
{
    void*           pPrev;                   // ListNode<SnapshotPage> base
    void*           pNext;
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[1];                // PageEntryCount entries in the SDK
};

struct EntryPageBase                         // src: Render/Render_Context.h:587-595
{
    void*           pPrev;                   // ListNode<EntryPageBase> base
    void*           pNext;
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};

class Entry                                  // src: Render/Render_Context.h:204-232 (unions flattened to same-size pointers)
{
protected:
    void* pPrev;
    void* pNext;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];                          // PropagateNode (ListNode pair), Render_Context.h:234-245
public:
    inline const EntryData* GetReadOnlyDataBase() const;
};

struct EntryPage : public EntryPageBase      // src: Render/Render_Context.h:604-606
{
    Entry Entries[1];
};

enum { EntryPageAllocAlign = 0x1000 };      // src: Render/Render_Context.h:598

class EntryRef                               // src: Render/Render_Context.h:554-573, 910-918
{
public:
    EntryPage* pPage;
    unsigned Index;

    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetData() const
    {
        return pPage->pSnapshotPage->pData[Index];
    }
};

inline const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();         // src: Render/Render_Context.h:893-903
}

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry   // src: Render/Render_TreeNode.h:40
{
public:
    enum { NF_EdgeAA_Mask = 0x000C };        // src: Render/Render_Constants.h:70

    const ContextImpl::EntryData* GetReadOnlyData() const
    {
        return (const ContextImpl::EntryData*)Entry::GetReadOnlyDataBase();
    }
    unsigned        GetFlags() const
    {
        return GetReadOnlyData()->GetFlags();
    }
    EdgeAAMode      GetEdgeAAMode() const
    {
        return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask);   // src: Render/Render_TreeNode.h:216-219
    }
};

} // namespace Render

namespace GFx {

typedef Render::Matrix2F Matrix2F;
typedef Render::Matrix3F Matrix3F;
typedef Render::Matrix4F Matrix4F;

class CharacterDef
{
public:
    // src: GFx/GFx_CharacterDef.h:74-87 (full enum, transcribed)
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};

class Value
{
public:
    class ObjectInterface;

    class DisplayInfo
    {
    public:
        enum Flags
        {
            V_x         = 0x01,
            V_y         = 0x02,
            V_rotation  = 0x04,
            V_xscale    = 0x08,
            V_yscale    = 0x10,
            V_alpha     = 0x20,
            V_visible   = 0x40,
            V_z         = 0x80,
            V_xrotation = 0x100,
            V_yrotation = 0x200,
            V_zscale    = 0x400,
            V_FOV       = 0x800,
            V_projMatrix3D = 0x1000,
            V_viewMatrix3D = 0x2000,
            V_edgeaaMode   = 0x4000,
        };

        DisplayInfo() : VarsSet(0)                     {}

        inline void    SetFOV(double fov)              { SetFlags(V_FOV); FOV = fov; }
        // src: Scaleform GFx 4.3.28 Src/GFx/GFx_Player.h:531 (SF_INLINE void SetProjectionMatrix3D)
        __forceinline void    SetProjectionMatrix3D(const Matrix4F *pmat)
        {
            if (pmat)
            {
                SetFlags(V_projMatrix3D);
                ProjectionMatrix3D = *pmat;
            }
            else
                ClearFlags(V_projMatrix3D);
        }
        void    SetViewMatrix3D(const Matrix3F *pmat)
        {
            if (pmat)
            {
                SetFlags(V_viewMatrix3D);
                ViewMatrix3D = *pmat;
            }
            else
                ClearFlags(V_viewMatrix3D);
        }
        inline void  SetEdgeAAMode(Render::EdgeAAMode edgeaaMode)    { SetFlags(V_edgeaaMode); EdgeAAMode = edgeaaMode; }

        inline void    Set(double x, double y, double rotation, double xscale, double yscale, double alpha, bool visible,
            double z, double xrotation, double yrotation, double zscale)
        {
            X = x;
            Y = y;
            Rotation = rotation;
            XScale = xscale;
            YScale = yscale;
            Alpha = alpha;
            Visible = visible;
            Z = z;
            XRotation = xrotation;
            YRotation = yrotation;
            ZScale = zscale;
            SetFlags(V_x | V_y | V_rotation | V_xscale | V_yscale | V_alpha | V_visible |
                V_z | V_zscale | V_xrotation | V_yrotation);
        }

    private:
        double              X;
        double              Y;
        double              Rotation;
        double              XScale;
        double              YScale;
        double              Alpha;
        double              Z;
        double              XRotation;
        double              YRotation;
        double              ZScale;
        double              FOV;
        Matrix3F            ViewMatrix3D;
        Matrix4F            ProjectionMatrix3D;
        Render::EdgeAAMode  EdgeAAMode;
        UInt16              VarsSet;
        bool                Visible;

        inline void    SetFlags(unsigned flags)              { VarsSet |= flags; }
        inline void    ClearFlags(unsigned flags)            { VarsSet &= ~flags; }
    };
};

// Forward declarations for the GFx types named in the DisplayObjectBase slots below (GFx_DisplayObject.h).
class DisplayObjectBase;
class MovieDefImpl;                          // src: GFx/GFx_MovieDef.h:1159
class FontManager;                           // src: GFx/GFx_FontManager.h:85
class InteractiveObject;                     // src: GFx/GFx_InteractiveObject.h:39
class EventId;                               // src: GFx/GFx_Input.h:466

class DisplayObjectBase                      // src: GFx/GFx_DisplayObject.h:118-... (virtual slots 1..81 below)
{
public:
    typedef Render::BlendMode BlendType;     // src: GFx/GFx_DisplayObject.h:131

    struct GeomDataType
    {
        int     X, Y; // stored in twips
        Double  XScale, YScale;
        Double  Rotation;
        Matrix2F  OrigMatrix;
        Double  Z;
        Double  ZScale;                 // this is a percentage, ie. 100
        Double  XRotation, YRotation;   // in degrees

        GeomDataType() { X=Y=0; Rotation = 0; XScale=YScale = 100; Z=XRotation=YRotation=0; ZScale=100; }
    };

    struct TopMostDescr;                     // src: GFx/GFx_DisplayObject.h:454-467
    enum TopMostResult                       // src: GFx/GFx_DisplayObject.h:468-475
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };

    virtual ~DisplayObjectBase();                                                       // slot 0
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context& context) const = 0;  // slot 1, GFx_DisplayObject.h:209
    virtual const Matrix2F& GetMatrix() const;                                          // slot 2, :249
    virtual void            SetMatrix(const Matrix2F& m);                               // slot 3, :250
    virtual const Matrix3F& GetMatrix3D() const;                                        // slot 4, :251
    virtual void            SetMatrix3D(const Matrix3F& m);                             // slot 5, :252
    virtual bool GetProjectionMatrix3D(Matrix4F *m, bool bInherit = false) const;       // slot 6, :253
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);                   // slot 7, :254
    virtual void            ClearProjectionMatrix3D();                                  // slot 8, :255
    virtual bool GetViewMatrix3D(Matrix3F *m, bool bInherit = false) const;             // slot 9, :256
    virtual void            SetViewMatrix3D(const Matrix3F& m);                         // slot 10, :257
    virtual void            ClearViewMatrix3D();                                        // slot 11, :258
    virtual void            UpdateViewAndPerspective();                                 // slot 12, :259
    virtual void            UpdateTransform3D();                                        // slot 13, :260
    virtual bool            Has3D();                                                    // slot 14, :261
    virtual Render::BlendMode GetBlendMode() const;                                     // slot 15, :269
    virtual void            SetBlendMode(Render::BlendMode blend);                      // slot 16, :270
    virtual float           GetRatio() const;                                           // slot 17, :271
    virtual void            SetRatio(float);                                            // slot 18, :272
    virtual void            SetScale9Grid(const Render::Rect<float>& rect);             // slot 19, :282
    virtual void            PropagateScale9GridExists();                                // slot 20, :285
    virtual void            SetX(Double x);                                             // slot 21, :291
    virtual Double          GetX() const;                                               // slot 22, :292
    virtual void            SetY(Double y);                                             // slot 23, :294
    virtual Double          GetY() const;                                               // slot 24, :295
    virtual void            SetZ(Double yz);                                            // slot 25, :297
    virtual Double          GetZ() const;                                               // slot 26, :298
    virtual void            SetXScale(Double xscale);                                   // slot 27, :300
    virtual Double          GetXScale() const;                                          // slot 28, :301
    virtual void            SetYScale(Double yscale);                                   // slot 29, :303
    virtual Double          GetYScale() const;                                          // slot 30, :304
    virtual void            SetZScale(Double zscale);                                   // slot 31, :306
    virtual Double          GetZScale() const;                                          // slot 32, :307
    virtual void            SetRotation(Double rotation);                               // slot 33, :309
    virtual Double          GetRotation() const;                                        // slot 34, :310
    virtual void            SetXRotation(Double xrotation);                             // slot 35, :312
    virtual Double          GetXRotation() const;                                       // slot 36, :313
    virtual void            SetYRotation(Double yrotation);                             // slot 37, :315
    virtual Double          GetYRotation() const;                                       // slot 38, :316
    virtual void            SetFOV(Double fovdeg);                                      // slot 39, :318
    virtual Double          GetFOV() const;                                             // slot 40, :319
    virtual void            SetFocalLength(Double focalLength);                         // slot 41, :321
    virtual Double          GetFocalLength() const;                                     // slot 42, :322
    virtual void            SetProjectionCenter(Render::Point<float> projCenter);       // slot 43, :324
    virtual Render::Point<float> GetProjectionCenter() const;                           // slot 44, :325
    virtual void            SetWidth(Double width);                                     // slot 45, :327
    virtual Double          GetWidth() const;                                           // slot 46, :328
    virtual void            SetHeight(Double height);                                   // slot 47, :330
    virtual Double          GetHeight() const;                                          // slot 48, :331
    virtual Double          GetMouseX() const;                                          // slot 49, :337
    virtual Double          GetMouseY() const;                                          // slot 50, :339
    virtual bool            GetAcceptAnimMoves() const;                                 // slot 51, :344
    virtual bool            GetContinueAnimationFlag() const;                           // slot 52, :345
    virtual void            SetAcceptAnimMoves(bool accept);                            // slot 53, :349
    virtual bool            GetCacheAsBitmap() const;                                   // slot 54, :351
    virtual void            SetCacheAsBitmap(bool enable);                              // slot 55, :352
    virtual void            SetFilters(const Render::FilterSet* filters);               // slot 56, :354
    virtual const Render::FilterSet* GetFilters() const;                                // slot 57, :355
    virtual void            SetVisible(bool visible);                                   // slot 58, :357
    virtual bool            GetVisible() const;                                         // slot 59, :358
    virtual void            ForceShutdown();                                            // slot 60, :360
    virtual Render::Rect<float> GetBounds(const Matrix2F &t) const;                     // slot 61, :436
    virtual Render::Rect<float> GetRectBounds(const Matrix2F &t) const;                 // slot 62, :439
    virtual bool            PointTestLocal(const Render::Point<float> &pt, UInt8 hitTestMask = 0) const;  // slot 63, :451
    virtual TopMostResult   GetTopMostMouseEntity(const Render::Point<float> &pt, TopMostDescr* pdescr);  // slot 64, :478
    virtual CharacterDef*   GetCharacterDef() const = 0;                                // slot 65, :491
    virtual MovieDefImpl*   GetResourceMovieDef() const;                                // slot 66, :496
    virtual FontManager*    GetFontManager() const;                                     // slot 67, :499
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;         // slot 68, :507
    virtual Render::TreeContainer* GetRenderContainer();                                // slot 69, :526
    virtual void            Restart();                                                  // slot 70, :531
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);        // slot 71, :537
    virtual bool            OnEvent(const EventId& id);                                 // slot 72, :541
    virtual void            OnEventLoad();                                              // slot 73, :543
    virtual bool            OnUnloading();                                              // slot 74, :545
    virtual void            OnEventUnload();                                            // slot 75, :547
    virtual Scaleform::Log* GetLog() const;                                             // slot 76, :563
    virtual bool            IsVerboseAction() const;                                    // slot 77, :564
    // IsVerboseActionErrors (:565) overrides an inherited virtual and adds no slot.
    virtual bool            IsUsedAsMask() const;                                       // slot 78, :617
    virtual void            SetStateChangeFlags(UInt8 flags);                           // slot 79, :626
    virtual UInt8           GetStateChangeFlags() const;                                // slot 80, :627
    virtual CharacterDef::CharacterDefType GetType() const;                             // slot 81, :656

    GeomDataType&           GetGeomData(GeomDataType&) const;
    const Render::Cxform&   GetCxform() const;
    Render::TreeNode*       GetRenderNode() const;
};

class DisplayObject : public DisplayObjectBase
{
};

class TextField : public DisplayObject
{
public:
    void GetPosition(Value::DisplayInfo* pinfo);
};

namespace AS3 {

enum BuiltinTraitsType
{
    Traits_DisplayObject_Begin = 17,
    Traits_DisplayObject_End = 29
};

class Traits
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (~IsClass & 1) != 0; }

    char pad0[0x70];
    UInt8 b0 : 1;
    UInt8 b1 : 1;
    UInt8 b2 : 1;
    UInt8 b3 : 1;
    UInt8 b4 : 1;
    UInt8 IsClass : 1;
    char pad1[4];
    BuiltinTraitsType TraitsType;
};

class Object
{
public:
    virtual ~Object();
    char padO[0x20];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }
};

namespace Instances { namespace fl_display {

class DisplayObject : public Object
{
public:
    char pad[0x60 - 0x30];
    GFx::DisplayObject* pDispObj;
};

} }

inline bool AreDisplayObjectTraits(AS3::Object* obj)
{
    const BuiltinTraitsType tt = obj->GetTraitsType();
    return ((unsigned)(tt-Traits_DisplayObject_Begin) <
            (unsigned)(Traits_DisplayObject_End-Traits_DisplayObject_Begin) &&
            obj->GetTraits().IsInstanceTraits());
}

} // namespace AS3

class Value::ObjectInterface
{
public:
    typedef Value::DisplayInfo DisplayInfo;
    virtual ~ObjectInterface();
    void* pMovieImpl;

    bool GetDisplayInfo(void* pdata, DisplayInfo* pinfo) const;
};

bool Value::ObjectInterface::GetDisplayInfo(void* pdata, Value::DisplayInfo* pinfo) const
{
    AS3::Object*    obj  = (AS3::Object*)pdata;
    if (!AS3::AreDisplayObjectTraits(obj)) return false;
    DisplayObject* pd = static_cast<AS3::Instances::fl_display::DisplayObject*>(obj)->pDispObj;
    if (!pd) return false;

    DisplayObject::GeomDataType geomData;
    pd->GetGeomData(geomData);
    if (pd->GetType() == CharacterDef::TextField)
    {
        // Special case for TextField
        ((TextField*)pd)->GetPosition(pinfo);
    }
    else
    {
        Double x = Render::TwipsToPixels(Double(geomData.X));
        Double y = Render::TwipsToPixels(Double(geomData.Y));
        Double rotation = geomData.Rotation;
        Double xscale = geomData.XScale;
        Double yscale = geomData.YScale;
        Double alpha = pd->GetCxform().M[0][3] * 100.F;
        bool visible = pd->GetVisible();
        Double xrotation = geomData.XRotation;
        Double yrotation = geomData.YRotation;
        Double zscale = geomData.ZScale;
        Double z = Render::TwipsToPixels(geomData.Z);
        pinfo->Set(x, y, rotation, xscale, yscale, alpha, visible, z, xrotation, yrotation, zscale);
    }

    pinfo->SetFOV(pd->GetFOV());
    Matrix4F matProj;
    if (pd->GetProjectionMatrix3D(&matProj))
        pinfo->SetProjectionMatrix3D(&matProj);
    Matrix3F matView;
    if (pd->GetViewMatrix3D(&matView))
        pinfo->SetViewMatrix3D(&matView);

    Render::EdgeAAMode edgeaaMode = pd->GetRenderNode()->GetEdgeAAMode();
    pinfo->SetEdgeAAMode(edgeaaMode);

    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetDisplayInfo

// @f4 0x1420af350
namespace ns_Scaleform_GFx_Value_ObjectInterface_GetWorldMatrix {
namespace Scaleform {
class MemoryHeap;
class ArrayDefaultPolicy { size_t capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* data;
    size_t size;
    Policy policy;
};

namespace Render {
template<class T> class Matrix2x4Data {
public:
    T M[2][4];
};

template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4()
    {
        _mm_store_ps(this->M[0], _mm_setr_ps(1, 0, 0, 0));
        _mm_store_ps(this->M[1], _mm_setr_ps(0, 1, 0, 0));
    }

    Matrix2x4& operator=(const Matrix2x4& m)
    {
        this->M[0][0] = m.M[0][0];
        this->M[0][1] = m.M[0][1];
        this->M[0][2] = m.M[0][2];
        this->M[0][3] = m.M[0][3];
        this->M[1][0] = m.M[1][0];
        this->M[1][1] = m.M[1][1];
        this->M[1][2] = m.M[1][2];
        this->M[1][3] = m.M[1][3];
        return *this;
    }
};
}

namespace GFx {
class DisplayObjectBase {
public:
    void GetWorldMatrix(Render::Matrix2x4<float>* matrix) const;
};

namespace AS3 {
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    virtual ~RefCountBaseGC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
class AbsoluteIndex { intptr_t index; };
class Slots {
    struct Pair;
    struct NameIndexTable;
    size_t inheritedSlotCount;
    const Slots* parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> entries;
    NameIndexTable* nameIndex;
};

enum BuiltinTraitsType { traitsDisplayObject = 17, traitsDisplayObjectEnd = 29 };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex firstOwnSlot;
    AbsoluteIndex nextValueSlot;
    unsigned memSize;
    uintptr_t flags;
    BuiltinTraitsType builtinType;
public:
    bool IsDisplayObject() const
    {
        return unsigned(builtinType - traitsDisplayObject) < traitsDisplayObjectEnd - traitsDisplayObject &&
               (static_cast<unsigned char>(~(static_cast<unsigned char>(flags) >> 5)) & 1);
    }
};
class Object : public GASRefCountBase {
    Traits* traits;
public:
    const Traits& GetTraits() const { return *traits; }
};
namespace Instances { namespace fl_display {
class DisplayObject : public Object {
public:
    GFx::DisplayObjectBase* GetDisplayObject() const
    {
        return *reinterpret_cast<GFx::DisplayObjectBase* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
}}
}

class Value {
public:
    class ObjectInterface {
    public:
        bool GetWorldMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const;
    };
};

// src: PC_PDB_2019 0x1420af350
bool Value::ObjectInterface::GetWorldMatrix(void* pdata, Render::Matrix2x4<float>* pmat) const
{
    AS3::Instances::fl_display::DisplayObject* object = static_cast<AS3::Instances::fl_display::DisplayObject*>(pdata);
    if (!object->GetTraits().IsDisplayObject())
        return false;

    __declspec(align(16)) Render::Matrix2x4<float> m;
    object->GetDisplayObject()->GetWorldMatrix(&m);
    m.M[0][3] *= 0.05f;
    m.M[1][3] *= 0.05f;
    *pmat = m;
    return true;
}
}
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_GetWorldMatrix

// @f4 0x1420ceef0
namespace ns_Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo {
// Note: devices: four function-local unions in NumberUtil::IsNaN/IsPOSITIVE_INFINITY/IsNEGATIVE_INFINITY/IsNaNOrInfinity, copied from the library
//       (Src/GFx/GFx_ASUtils.h:79-125, UInt64 spelled unsigned __int64). The library's macros SF_DEGTORAD
//       (Kernel/SF_Math.h:57) and SF_ISFINITE_F (Render/Render_Matrix2x4.h:28) are written out in place (FLT_MAX as its value).
//       NumberUtil::NaN() calls Scaleform_GFx_NumberUtil_NaN (declared, not defined).
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GFxValueImpl.cpp:1107 (AS3ValueObjectInterface::SetDisplayInfo, i.e. GFx::Value::ObjectInterface::SetDisplayInfo)
// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Player.h:465 (Value::DisplayInfo), GFx_DisplayObject.h:133,249-358 (GeomDataType, DisplayObjectBase virtuals),
//      Render_Matrix2x4.h (Matrix2x4), GFx_ASUtils.h:64 (NumberUtil), GFx_TextField.h:571 (SetNeedUpdateGeomData), SF_Alg.h:57 (IRound)
// src: PC_PDB_2019 0x1420ceef0; types adapted from the GetDisplayInfo match of the same file (0x1420a5240)

extern "C" double fmod(double, double);
extern "C" double floor(double);
extern "C" double atan2(double, double);
extern "C" double sqrt(double);
extern double Scaleform_GFx_NumberUtil_NaN() throw();

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef double Double;


namespace Alg {
template <typename T> inline int IRound(const T a)
    { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}

namespace Render {

template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  PixelsToTwips(float x)  { return x * 20.f; }
template <> inline double PixelsToTwips(double x) { return x * 20.;  }

enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};

template<class T>
class Point
{
public:
    T   x;
    T   y;

    inline Point()                     { }
    inline Point(const Point<T> &pt)   { x = pt.x; y = pt.y; }
};

typedef Point<float>  PointF;
typedef Point<double> PointD;

template<typename T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    void SetIdentity();
    inline void SetMatrix(const Matrix2x4 &m);
    inline const Matrix2x4& operator = (const Matrix2x4 &m)
    {
        SetMatrix(m);
        return *this;
    }

    T &Tx()     { return M[0][3]; }
    T &Ty()     { return M[1][3]; }
    const T &Tx()   const   { return M[0][3]; }
    const T &Ty()   const   { return M[1][3]; }

    bool    IsValid() const;
    Double  GetXScaleDouble() const;
    Double  GetYScaleDouble() const;
    Double  GetRotationDouble() const;
};


template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}

template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}

template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}

template<typename T>
void Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}

template<typename T>
bool    Matrix2x4<T>::IsValid() const
{
    return ((M[0][0]) >= -3.402823466e+38F && (M[0][0]) <= 3.402823466e+38F)
        && ((M[0][1]) >= -3.402823466e+38F && (M[0][1]) <= 3.402823466e+38F)
        && ((M[0][2]) >= -3.402823466e+38F && (M[0][2]) <= 3.402823466e+38F)
        && ((M[0][3]) >= -3.402823466e+38F && (M[0][3]) <= 3.402823466e+38F)
        && ((M[1][0]) >= -3.402823466e+38F && (M[1][0]) <= 3.402823466e+38F)
        && ((M[1][1]) >= -3.402823466e+38F && (M[1][1]) <= 3.402823466e+38F)
        && ((M[1][2]) >= -3.402823466e+38F && (M[1][2]) <= 3.402823466e+38F)
        && ((M[1][3]) >= -3.402823466e+38F && (M[1][3]) <= 3.402823466e+38F);
}

template<typename T>
Double  Matrix2x4<T>::GetXScaleDouble() const
{
    return sqrt(Double(M[0][0]) * Double(M[0][0]) + Double(M[1][0]) * Double(M[1][0]));
}

template<typename T>
Double Matrix2x4<T>::GetYScaleDouble() const
{
    return sqrt(Double(M[1][1]) * Double(M[1][1]) + Double(M[0][1]) * Double(M[0][1]));
}

template<typename T>
Double  Matrix2x4<T>::GetRotationDouble() const
{
    return atan2(Double(M[1][0]), Double(M[0][0]));
}

typedef Matrix2x4<float> Matrix2F;

template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    static const unsigned Rows = 3;
    __declspec(align(16)) float M[Rows][4];
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    Matrix3x4()                              { SetIdentity(); }
    Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }

    inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
    {
        Set(m);
        return *this;
    }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
    inline void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};

template<typename T>
inline void Matrix3x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
}

template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};

template <>
class Matrix4x4Data<float>
{
public:
    static const unsigned Rows = 4;
    __declspec(align(16)) float M[Rows][4];
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    Matrix4x4()                              { SetIdentity(); }
    Matrix4x4(const Matrix4x4 &mat)          { *this = mat;  }

    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
    inline void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};

template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}

typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;


class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};

class TreeNode
{
public:
    void SetEdgeAAMode(EdgeAAMode edgeAA) throw();
};

} // namespace Render

namespace GFx {

typedef Render::Matrix2F Matrix2F;
typedef Render::Matrix3F Matrix3F;
typedef Render::Matrix4F Matrix4F;

class CharacterDef
{
public:
    enum CharacterDefType
    {
        Shape = 0,
        TextField = 4
    };
};

class Value
{
public:
    class ObjectInterface;

    // src: Scaleform GFx 4.3.28, Src/GFx/GFx_Player.h:465
    class DisplayInfo
    {
    public:
        enum Flags
        {
            V_x         = 0x01,
            V_y         = 0x02,
            V_rotation  = 0x04,
            V_xscale    = 0x08,
            V_yscale    = 0x10,
            V_alpha     = 0x20,
            V_visible   = 0x40,
            V_z         = 0x80,
            V_xrotation = 0x100,
            V_yrotation = 0x200,
            V_zscale    = 0x400,
            V_FOV       = 0x800,
            V_projMatrix3D = 0x1000,
            V_viewMatrix3D = 0x2000,
            V_edgeaaMode   = 0x4000,
        };

        DisplayInfo() : VarsSet(0)                     {}

        Double  GetX() const            { return X; }
        Double  GetY() const            { return Y; }
        Double  GetRotation() const     { return Rotation; }
        Double  GetXScale() const       { return XScale; }
        Double  GetYScale() const       { return YScale; }
        Double  GetAlpha() const        { return Alpha; }
        bool    GetVisible() const      { return Visible; }
        Double  GetZ() const            { return Z; }
        Double  GetXRotation() const    { return XRotation; }
        Double  GetYRotation() const    { return YRotation; }
        Double  GetZScale() const       { return ZScale; }
        Double  GetFOV() const          { return FOV; }
        const Matrix4F* GetProjectionMatrix3D() const   { return (IsFlagSet(V_projMatrix3D)) ? &ProjectionMatrix3D : 0; }
        const Matrix3F* GetViewMatrix3D() const         { return (IsFlagSet(V_viewMatrix3D)) ? &ViewMatrix3D : 0; }
        Render::EdgeAAMode GetEdgeAAMode() const          { return EdgeAAMode; }

        bool    IsFlagSet(unsigned flag) const    { return 0 != (VarsSet & flag); }

    private:
        double              X;
        double              Y;
        double              Rotation;
        double              XScale;
        double              YScale;
        double              Alpha;
        double              Z;
        double              XRotation;
        double              YRotation;
        double              ZScale;
        double              FOV;
        Matrix3F            ViewMatrix3D;
        Matrix4F            ProjectionMatrix3D;
        Render::EdgeAAMode  EdgeAAMode;
        UInt16              VarsSet;
        bool                Visible;
    };
};

namespace NumberUtil {

    // src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASUtils.h:79-125
    inline bool IsNaN(Double v)
    {
        union
        {
            unsigned __int64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000ui64) == 0x7FF0000000000000ui64 && (u.I & 0xFFFFFFFFFFFFFui64));
    }
    inline bool IsPOSITIVE_INFINITY(Double v)
    {
        union
        {
            unsigned __int64  I;
            double  D;
        } u;
        u.D = v;
        return (u.I == 0x7FF0000000000000ui64);
    }
    inline bool IsNEGATIVE_INFINITY(Double v)
    {
        union
        {
            unsigned __int64  I;
            double  D;
        } u;
        u.D = v;
        return (u.I == 0xFFF0000000000000ui64);
    }
    inline bool IsNaNOrInfinity(Double v)
    {
        union
        {
            unsigned __int64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000ui64) == 0x7FF0000000000000ui64);
    }

    // NumberUtil::NaN(): the address-library map names this function POSITIVE_INFINITY (shifted names)
    inline Double NaN() { return Scaleform_GFx_NumberUtil_NaN(); }
}

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int     X, Y; // stored in twips
        Double  XScale, YScale;
        Double  Rotation;
        Matrix2F  OrigMatrix;
        Double  Z;
        Double  ZScale;                 // this is a percentage, ie. 100
        Double  XRotation, YRotation;   // in degrees
    };

    typedef Matrix2F Matrix;
    typedef Render::Cxform Cxform;
    typedef int BlendType;

    // src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.h:249-358 (virtual order; slots 2..59 equal the game's)
    virtual ~DisplayObjectBase();
    virtual void            CreateRenderNode() const = 0;
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D();
    virtual BlendType       GetBlendMode() const;
    virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const;
    virtual void            SetRatio(float);
    virtual void            SetScale9Grid(const float* rect);
    virtual void            PropagateScale9GridExists();
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(Render::PointF projCenter);
    virtual Render::PointF  GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const;
    virtual Double          GetMouseY() const;
    virtual bool            GetAcceptAnimMoves() const;
    virtual bool            GetContinueAnimationFlag() const;
    virtual void            SetAcceptAnimMoves(bool accept);
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const void* filters);
    virtual const void*     GetFilters() const;
    virtual void            SetVisible(bool visible);
    virtual bool            GetVisible() const;
    virtual void            ForceShutdown();
    virtual void            GetBounds();
    virtual void            GetRectBounds();
    virtual void            PointTestLocal();
    virtual void            GetTopMostMouseEntity();
    virtual void            GetCharacterDef();
    virtual void            GetResourceMovieDef();
    virtual void            GetFontManager();
    virtual void            GetTopParent();
    virtual void            GetRenderContainer();
    virtual void            Restart();
    virtual void            AdvanceFrame();
    virtual void            OnEvent();
    virtual void            OnEventLoad();
    virtual void            OnUnloading();
    virtual void            OnEventUnload();
    virtual void            GetLog();
    virtual void            IsVerboseAction();
    virtual void            IsVerboseActionErrors();
    virtual void            IsUsedAsMask();
    virtual void            SetStateChangeFlags();
    virtual CharacterDef::CharacterDefType GetType() const;

    void                    EnsureGeomDataCreated();
    GeomDataType*           GetGeomDataPtr() { return pGeomData; }
    Render::TreeNode*       GetRenderNode() const;
    const Render::Cxform&   GetCxform() const;
    void                    SetCxform(const Render::Cxform&);
    bool                    Is3D() const;

    char padB[0x48];
    GeomDataType*           pGeomData;
};

class DisplayObject : public DisplayObjectBase
{
};

class TextField : public DisplayObject
{
public:
    enum { Flags_NeedUpdateGeomData = 0x2000 };
    char padTF[0xfc - 0x58];
    UInt32 Flags;

    void SetDirtyFlag() throw();
    Render::PointF TransformToTextRectSpace(const Value::DisplayInfo& info) const throw();
    // src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.h:571
    void SetNeedUpdateGeomData()
    {
        Flags |= Flags_NeedUpdateGeomData;
        SetDirtyFlag();
    }
};

void ASCharacter_MatrixScaleAndRotate2x2(Render::Matrix2F& m, float sx, float sy, float radians) throw();

namespace AS3 {

enum BuiltinTraitsType
{
    Traits_DisplayObject_Begin = 17,
    Traits_DisplayObject_End = 29
};

class Traits
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (~IsClass & 1) != 0; }

    char pad0[0x70];
    UInt8 b0 : 1;
    UInt8 b1 : 1;
    UInt8 b2 : 1;
    UInt8 b3 : 1;
    UInt8 b4 : 1;
    UInt8 IsClass : 1;
    char pad1[4];
    BuiltinTraitsType TraitsType;
};

class Object
{
public:
    virtual ~Object();
    char padO[0x20];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }
};

namespace Instances { namespace fl_display {

class DisplayObject : public Object
{
public:
    char pad[0x60 - 0x30];
    GFx::DisplayObject* pDispObj;
};

} }

inline bool AreDisplayObjectTraits(AS3::Object* obj)
{
    const BuiltinTraitsType tt = obj->GetTraitsType();
    return ((unsigned)(tt-Traits_DisplayObject_Begin) <
            (unsigned)(Traits_DisplayObject_End-Traits_DisplayObject_Begin) &&
            obj->GetTraits().IsInstanceTraits());
}
} // namespace AS3


class Value::ObjectInterface
{
public:
    typedef Value::DisplayInfo DisplayInfo;
    virtual ~ObjectInterface();
    void* pMovieImpl;

    bool SetDisplayInfo(void* pdata, const DisplayInfo& cinfo);
};

bool Value::ObjectInterface::SetDisplayInfo(void* pdata, const Value::DisplayInfo& cinfo)
{
    AS3::Object*    obj  = (AS3::Object*)pdata;
    if (!AS3::AreDisplayObjectTraits(obj)) return false;
    DisplayObject* pd = static_cast<AS3::Instances::fl_display::DisplayObject*>(obj)->pDispObj;

    bool Update3DTransforms = false;

    // Check for TextField special case:
    bool istf = (pd->GetType() == CharacterDef::TextField);
    TextField* ptf = static_cast<TextField*>(pd);

    if (cinfo.IsFlagSet(DisplayInfo::V_edgeaaMode))
    {
        pd->GetRenderNode()->SetEdgeAAMode(cinfo.GetEdgeAAMode());
    }

    if (cinfo.IsFlagSet(DisplayInfo::V_alpha))
    {
        if (!NumberUtil::IsNaN(cinfo.GetAlpha()))
        {
            // Set alpha modulate, in percent.
            DisplayObject::Cxform  cx = pd->GetCxform();

            cx.M[0][3] = static_cast<float>(cinfo.GetAlpha() / 100.);
            pd->SetCxform(cx);
            pd->SetAcceptAnimMoves(0);
        }
    }

    if (cinfo.IsFlagSet(DisplayInfo::V_visible))
    {
        pd->SetVisible(cinfo.GetVisible());
    }

    if (cinfo.IsFlagSet(DisplayInfo::V_z))
    {
        Double zval = Render::PixelsToTwips(cinfo.GetZ());
        if (NumberUtil::IsNaN(zval))
            zval = 0;
        if (NumberUtil::IsNEGATIVE_INFINITY(zval) || NumberUtil::IsPOSITIVE_INFINITY(zval))
            zval = 0;

        pd->EnsureGeomDataCreated(); // let timeline anim continue
        DisplayObjectBase::GeomDataType* tfgeomData = pd->GetGeomDataPtr();

        if (zval != tfgeomData->Z)
        {
            tfgeomData->Z = zval;
            Update3DTransforms = true;
        }
    }

    if (cinfo.IsFlagSet(DisplayInfo::V_zscale))
    {
        Double newZScale = cinfo.GetZScale();
        if (NumberUtil::IsNaN(newZScale) ||
            NumberUtil::IsNEGATIVE_INFINITY(newZScale) || NumberUtil::IsPOSITIVE_INFINITY(newZScale))
        {
            newZScale = 100.;
        }

        pd->EnsureGeomDataCreated(); // let timeline anim continue
        DisplayObjectBase::GeomDataType* tfgeomData = pd->GetGeomDataPtr();

        if (tfgeomData->ZScale != newZScale)
        {
            tfgeomData->ZScale = newZScale;
            Update3DTransforms = true;
        }
    }

    if (cinfo.IsFlagSet(DisplayInfo::V_xrotation))
    {
        Double rval = cinfo.GetXRotation();

        pd->EnsureGeomDataCreated(); // let timeline anim continue
        DisplayObjectBase::GeomDataType* tfgeomData = pd->GetGeomDataPtr();

        if (rval != tfgeomData->XRotation)
        {
            Double r = fmod((Double)rval, (Double)360.);
            if (r > 180)
                r -= 360;
            else if (r < -180)
                r += 360;
            tfgeomData->XRotation = r;
            Update3DTransforms = true;
        }
    }

    if (cinfo.IsFlagSet(DisplayInfo::V_yrotation))
    {
        Double rval = cinfo.GetYRotation();

        pd->EnsureGeomDataCreated(); // let timeline anim continue
        DisplayObjectBase::GeomDataType* tfgeomData = pd->GetGeomDataPtr();

        if (rval != tfgeomData->YRotation)
        {
            Double r = fmod((Double)rval, (Double)360.);
            if (r > 180)
                r -= 360;
            else if (r < -180)
                r += 360;
            tfgeomData->YRotation = r;
            Update3DTransforms = true;
        }
    }

    if (Update3DTransforms)
        pd->UpdateTransform3D();

    if (cinfo.IsFlagSet(DisplayInfo::V_FOV))
    {
        Double rval = cinfo.GetFOV();
        if (rval != pd->GetFOV())
        {
            pd->SetFOV(fmod((Double)rval, (Double)180.));
        }
    }
    else
    {
        // don't set view and projection if FOV was set, since that also sets view and projection
        if (cinfo.IsFlagSet(DisplayInfo::V_projMatrix3D))
        {
            pd->SetProjectionMatrix3D(*cinfo.GetProjectionMatrix3D());
        }

        if (cinfo.IsFlagSet(DisplayInfo::V_viewMatrix3D))
        {
            pd->SetViewMatrix3D(*cinfo.GetViewMatrix3D());
        }
    }

    if (cinfo.IsFlagSet(DisplayInfo::V_x|DisplayInfo::V_y|DisplayInfo::V_rotation|
                       DisplayInfo::V_xscale|DisplayInfo::V_yscale))
    {
        // Special case for TextField:
        if (istf)
            ptf->SetNeedUpdateGeomData();

        pd->SetAcceptAnimMoves(0);
        DisplayObjectBase::GeomDataType* tfgeomData = pd->GetGeomDataPtr();

        DisplayObject::Matrix m = pd->GetMatrix();

        Render::PointD pt;
        // Special case for TextField:
        if (istf && cinfo.IsFlagSet(DisplayInfo::V_x|DisplayInfo::V_y))
        {
            Render::PointF tpt = ptf->TransformToTextRectSpace(cinfo);
            pt.x = tpt.x;
            pt.y = tpt.y;
        }
        else
        {
            if (cinfo.IsFlagSet(DisplayInfo::V_x))
                pt.x = cinfo.GetX();
            if (cinfo.IsFlagSet(DisplayInfo::V_y))
                pt.y = cinfo.GetY();
        }

        // Perform scale/rotation before x/y is set.
        // If order should be changed, call this method twice in expected order.

        if (cinfo.IsFlagSet(DisplayInfo::V_rotation|DisplayInfo::V_xscale|DisplayInfo::V_yscale))
        {
            DisplayObject::Matrix om = tfgeomData->OrigMatrix;
            om.Tx() = m.Tx();
            om.Ty() = m.Ty();

            Double origRotation = om.GetRotationDouble();
            Double origXScale = om.GetXScaleDouble();
            Double origYScale = om.GetYScaleDouble();

            Double newXScale = tfgeomData->XScale / 100;
            Double newYScale = tfgeomData->YScale / 100;
            Double newRotation = ((tfgeomData->Rotation) * 3.14159265358979323846 / 180.0);

            // _rotation
            Double rval = cinfo.IsFlagSet(DisplayInfo::V_rotation) ? cinfo.GetRotation() : NumberUtil::NaN();
            if (!NumberUtil::IsNaN(rval))
            {
                newRotation = fmod((Double)rval, (Double)360.);
                if (newRotation > 180)
                    newRotation -= 360;
                else if (newRotation < -180)
                    newRotation += 360;
                tfgeomData->Rotation = newRotation;
                newRotation = ((newRotation) * 3.14159265358979323846 / 180.0); // Convert to rads
            }
            // _xscale
            Double nx = cinfo.IsFlagSet(DisplayInfo::V_xscale) ? (cinfo.GetXScale()/100) : NumberUtil::NaN();
            if ((nx != newXScale) && !NumberUtil::IsNaNOrInfinity(nx))
            {
                tfgeomData->XScale = cinfo.GetXScale();
                if (origXScale == 0 || nx > 1E+16)
                {
                    nx = 0;
                    origXScale = 1;
                }
                newXScale = nx;
            }
            // _yscale
            Double ny = cinfo.IsFlagSet(DisplayInfo::V_yscale) ? (cinfo.GetYScale()/100) : NumberUtil::NaN();
            if ((ny != newYScale) && !NumberUtil::IsNaNOrInfinity(ny))
            {
                tfgeomData->YScale = cinfo.GetYScale();
                if (origYScale == 0 || ny > 1E+16)
                {
                    ny = 0;
                    origYScale = 1;
                }
                newYScale = ny;
            }

            // remove old rotation by rotate back and add new one

            ASCharacter_MatrixScaleAndRotate2x2(om,
                float(newXScale/origXScale),
                float(newYScale/origYScale),
                float(newRotation - origRotation));

            m = om;
        }

        // _x
        Double xval = cinfo.IsFlagSet(DisplayInfo::V_x) ? Double(pt.x) : NumberUtil::NaN();
        if (!NumberUtil::IsNaN(xval))
        {
            if (NumberUtil::IsNEGATIVE_INFINITY(xval) || NumberUtil::IsPOSITIVE_INFINITY(xval))
                xval = 0;
            tfgeomData->X = int(floor(Render::PixelsToTwips(xval)));
            m.Tx() = (float) tfgeomData->X;
        }
        // _y
        Double yval = cinfo.IsFlagSet(DisplayInfo::V_y) ? Double(pt.y) : NumberUtil::NaN();
        if (!NumberUtil::IsNaN(yval))
        {
            if (NumberUtil::IsNEGATIVE_INFINITY(yval) || NumberUtil::IsPOSITIVE_INFINITY(yval))
                yval = 0;
            tfgeomData->Y = int(floor(Render::PixelsToTwips(yval)));
            m.Ty() = (float) tfgeomData->Y;
        }

        if (m.IsValid())
        {
            if (pd->Is3D())     // update the 3D transform so we don't change the object into a 2D object
                pd->UpdateTransform3D();
            else
                pd->SetMatrix(m);
        }

        // Special case for TextField:
        if (istf)
        {
            if (cinfo.IsFlagSet(Value::DisplayInfo::V_x))
                tfgeomData->X = Alg::IRound(Render::PixelsToTwips(pt.x));
            if (cinfo.IsFlagSet(Value::DisplayInfo::V_y))
                tfgeomData->Y = Alg::IRound(Render::PixelsToTwips(pt.y));
        }
    }

    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo
