// Functions of Havok/common/visualize/hkDebugDisplay in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>

// @f4 0x1418e80b0
namespace ns_hkDebugDisplay_displayLineModelSpace_hkQsTransformf_hkVector4f_hkVector4f_u_int_int_int {
class hkQsTransformf;

class hkVector4f
{
public:
    __m128 m_quad;

    void setTransformedPos(const hkQsTransformf& worldFromModel, const hkVector4f& position);
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

class hkDebugDisplay
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
    void displayLineModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418e80b0
void hkDebugDisplay::displayLineModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag)
{
    hkVector4f startWorld;
    hkVector4f endWorld;

    startWorld.setTransformedPos(worldFromModel, start);
    endWorld.setTransformedPos(worldFromModel, end);

    displayLine(startWorld, endWorld, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayLineModelSpace_hkQsTransformf_hkVector4f_hkVector4f_u_int_int_int

// @f4 0x1418e8130
namespace ns_hkDebugDisplay_displayLineModelSpace_hkTransformf_hkVector4f_hkVector4f_u_int_int_int {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplay.h, Common/Base/Math/Vector/hkVector4f.h,
// Common/Base/Math/Quaternion/hkQuaternionf.h, Common/Base/Math/QsTransform/hkQsTransformf.h,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

class hkVector4f
{
public:
    hkQuadFloat32 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkTransformf;

class hkQsTransformf
{
public:
    hkQsTransformf() {}

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDebugDisplay
{
public:
    // src: PC_PDB_2019 0x1418e80b0
    void displayLineModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& start, const hkVector4f& end,
                               unsigned int color, int id, int tag);
    // src: PC_PDB_2019 0x1418e8130
    void displayLineModelSpace(const hkTransformf& worldFromModel, const hkVector4f& start, const hkVector4f& end,
                               unsigned int color, int id, int tag);
};

// hkQsTransformf::setFromTransform (src: PDB 1.10.155)
void hkQsTransformf_setFromTransform_hkTransformf(hkQsTransformf* transform, const hkTransformf* source);

// src: PC_PDB_2019 0x1418e8130 (function name)
// src: PDB 1.10.155 (parameter and local names)
void hkDebugDisplay::displayLineModelSpace(const hkTransformf& worldFromModel, const hkVector4f& start,
                                           const hkVector4f& end, unsigned int color, int id, int tag)
{
    hkQsTransformf t;
    hkQsTransformf_setFromTransform_hkTransformf(&t, &worldFromModel);
    displayLineModelSpace(t, start, end, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayLineModelSpace_hkTransformf_hkVector4f_hkVector4f_u_int_int_int

// @f4 0x1418e81a0
namespace ns_hkDebugDisplay_displayRay {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void hkQsTransformf_setFromTransform_hkTransformf(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayRay(const hkVector4f& start, const hkVector4f& direction, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// A line from start to start + direction on every handler.
// src: PC_PDB_2019 0x1418e81a0
void hkDebugDisplay::displayRay(const hkVector4f& start, const hkVector4f& direction, hkColor::Argb color, int id, int tag)
{
    hkVector4f end;
    end.setAdd(start, direction);
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayLine(start, end, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayRay

// @f4 0x1418e8250
namespace ns_hkDebugDisplay_displayRayModelSpace_hkQsTransformf_hkVector4f_hkVector4f_u_int_int_int {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkVector4f_setRotatedDir_hkQuaternionf_hkVector4f(void*, void*, void*);
void hkVector4f_setTransformedPos_hkQsTransformf_hkVector4f(void*, void*, void*, void*);
void hkDebugDisplay_displayRay(void*, void*, void*, int, int, int);

void hkDebugDisplay_displayRayModelSpace(void* apArg1, Object* apArg2, void* apArg3, void* apArg4, int apArg5, int apArg6, int apArg7)
{
    unsigned char tmp[16];
    unsigned char tmp2[16];
    hkVector4f_setTransformedPos_hkQsTransformf_hkVector4f(tmp, apArg2, apArg3, apArg4);
    hkVector4f_setRotatedDir_hkQuaternionf_hkVector4f(tmp2, &apArg2->m10, apArg4);
    hkDebugDisplay_displayRay(apArg1, tmp, tmp2, apArg5, apArg6, apArg7);
}
}   // namespace ns_hkDebugDisplay_displayRayModelSpace_hkQsTransformf_hkVector4f_hkVector4f_u_int_int_int

// @f4 0x1418e82d0
namespace ns_hkDebugDisplay_displayRayModelSpace_hkTransformf_hkVector4f_hkVector4f_u_int_int_int {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplay.h, Common/Base/Math/Vector/hkVector4f.h,
// Common/Base/Math/Quaternion/hkQuaternionf.h, Common/Base/Math/QsTransform/hkQsTransformf.h,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

class hkVector4f
{
public:
    hkQuadFloat32 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkTransformf;

class hkQsTransformf
{
public:
    hkQsTransformf() {}

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDebugDisplay
{
public:
    // src: PC_PDB_2019 0x1418e8250
    void displayRayModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& start,
                              const hkVector4f& direction, unsigned int color, int id, int tag);
    // src: PC_PDB_2019 0x1418e82d0
    void displayRayModelSpace(const hkTransformf& worldFromModel, const hkVector4f& start,
                              const hkVector4f& direction, unsigned int color, int id, int tag);
};

// hkQsTransformf::setFromTransform (src: PDB 1.10.155)
void hkQsTransformf_setFromTransform_hkTransformf(hkQsTransformf* transform, const hkTransformf* source);

// src: PC_PDB_2019 0x1418e82d0 (function name)
// src: PDB 1.10.155 (parameter and local names)
void hkDebugDisplay::displayRayModelSpace(const hkTransformf& worldFromModel, const hkVector4f& start,
                                          const hkVector4f& direction, unsigned int color, int id, int tag)
{
    hkQsTransformf t;
    hkQsTransformf_setFromTransform_hkTransformf(&t, &worldFromModel);
    displayRayModelSpace(t, start, direction, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayRayModelSpace_hkTransformf_hkVector4f_hkVector4f_u_int_int_int

// @f4 0x1418e8340
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkDebugDisplay_displayArrow {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkDebugDisplay {
public:
    void displayLine(const hkVector4f&, const hkVector4f&, unsigned, int, int);
    void displayArrow(const hkVector4f&, const hkVector4f&, unsigned, int, int);
};
// src: PC_PDB_2019 0x1418e8340
void hkDebugDisplay::displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned color, int id, int tag) {
    if (dir.lengthSquared<3>().getReal() >= 1.192092896e-7f) {
        hkVector4f to, perp, cross, center, p0, p1, p2, p3;
        to.setAdd(from,dir);
        hkVector4fUtil::calculatePerpendicularVector(dir,perp);
        perp.normalize<3>();
        cross.setCross(dir,perp);
        perp.mul(dir.length<3>());
        hkSimdFloat32 fraction=hkSimdFloat32::fromFloat(0.85f);
        hkSimdFloat32 width=hkSimdFloat32::fromFloat(1.0f-0.85f);
        center.setInterpolate(from,to,fraction);
        p0.setAddMul(center,perp,width);
        p1.setAddMul(center,perp,-width);
        p2.setAddMul(center,cross,width);
        p3.setAddMul(center,cross,-width);
        displayLine(from,to,color,id,tag);
        displayLine(to,p0,color,id,tag);
        displayLine(to,p1,color,id,tag);
        displayLine(to,p2,color,id,tag);
        displayLine(to,p3,color,id,tag);
    }
}
}   // namespace ns_hkDebugDisplay_displayArrow
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418e8660
namespace ns_hkDebugDisplay_displayStar {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkVector4f
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkDebugDisplay
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
};

// Three axis-aligned lines of length 2*scale crossing at position.
// src: PC_PDB_2019 0x1418e8660
void hkDebugDisplay::displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag)
{
    for (int k = 0; k < 3; k++)
    {
        hkVector4f star;
        star.setZero();
        star(k) = scale;
        hkVector4f pt1;
        pt1.setAdd(position, star);
        hkVector4f pt2;
        pt2.setSub(position, star);
        displayLine(pt1, pt2, color, id, tag);
    }
}
}   // namespace ns_hkDebugDisplay_displayStar

// @f4 0x1418e8730
namespace ns_hkDebugDisplay_displayStarModelSpace_hkQsTransformf_hkVector4f_float_u_int_int_int {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f {
public:
    void setTransformedPos(const class hkQsTransformf& transform, const hkVector4f& vector);
};

class hkDebugDisplay {
public:
    void displayStarModelSpace(const class hkQsTransformf& worldFromModel, const hkVector4f& position, float scale, unsigned int color, int id, int tag);
    void displayStar(const hkVector4f& positionWorld, float scale, unsigned int color, int id, int tag);
};

void hkDebugDisplay::displayStarModelSpace(const hkQsTransformf& worldFromModel, const hkVector4f& position, float scale, unsigned int color, int id, int tag)
{
    hkVector4f positionWorld;
    positionWorld.setTransformedPos(worldFromModel, position);
    displayStar(positionWorld, scale, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayStarModelSpace_hkQsTransformf_hkVector4f_float_u_int_int_int

// @f4 0x1418e8790
namespace ns_hkDebugDisplay_displayStarModelSpace_hkTransformf_hkVector4f_float_u_int_int_int {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void hkQsTransformf_setFromTransform_hkTransformf(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayStarModelSpace(const hkTransformf& worldFromModel, const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// src: PC_PDB_2019 0x1418e8790
void hkDebugDisplay::displayStarModelSpace(const hkTransformf& worldFromModel, const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag)
{
    hkVector4f positionWorld;
    positionWorld.setTransformedPos(worldFromModel, position);
    displayStar(positionWorld, scale, color, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayStarModelSpace_hkTransformf_hkVector4f_float_u_int_int_int

// @f4 0x1418e8aa0
namespace ns_hkDebugDisplay_displayModelSpacePose {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void hkQsTransformf_setFromTransform_hkTransformf(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDisplayGeometry;

template<typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, int id, int tag, hkColor::Argb color);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e8aa0
void hkDebugDisplay::displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, int id, int tag, hkColor::Argb color)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayModelSpacePose(numTransforms, parentIndices, modelSpacePose, worldFromModel, color, id, tag);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayModelSpacePose

// @f4 0x1418e8b90
namespace ns_hkDebugDisplay_displayLocalSpacePose {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* cs);

class hkCriticalSection
{
public:
	void enter() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
	void leave() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
	uint8_t m_section[0x28];
};

class hkQsTransformf;

class hkDebugDisplayHandler
{
public:
	void displayLocalSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* localSpacePose, const hkQsTransformf& worldFromModel, unsigned int color, int id, int tag);
};

template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hkDebugDisplay
{
public:
	void displayLocalSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* localSpacePose, const hkQsTransformf& worldFromModel, int id, int tag, unsigned int color);

	uint8_t unk00[0x10];
	hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;  // 10
	hkCriticalSection* m_debugDisplayHandlersCriticalSection; // 20
};

// src: PC_PDB_2019 0x1418e8b90
void hkDebugDisplay::displayLocalSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* localSpacePose, const hkQsTransformf& worldFromModel, int id, int tag, unsigned int color)
{
	m_debugDisplayHandlersCriticalSection->enter();
	for (int i = 0; i < m_debugDisplayHandlers.m_size; i++)
		m_debugDisplayHandlers.m_data[i]->displayLocalSpacePose(numTransforms, parentIndices, localSpacePose, worldFromModel, color, id, tag);
	m_debugDisplayHandlersCriticalSection->leave();
}
}   // namespace ns_hkDebugDisplay_displayLocalSpacePose

// @f4 0x1418e8c80
namespace ns_hkDebugDisplay_displayText {
// src: PC_PDB_2019 0x1418e8c80
// Havok's hkDebugDisplay::displayText: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual hkResult displayText(char const* text, unsigned int color, int id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void displayText(char const* text, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::displayText(char const* a0, unsigned int a1, int a2, int a3)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayText(a0, a1, a2, a3);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_displayText

// @f4 0x1418e8d20
namespace ns_hkDebugDisplay_display3dText {
// src: PC_PDB_2019 0x1418e8d20
// Havok's hkDebugDisplay::display3dText: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkVector4f;

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual hkResult display3dText(char const* text, hkVector4f const& pos, unsigned int color, int id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void display3dText(char const* text, hkVector4f const& pos, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::display3dText(char const* a0, hkVector4f const& a1, unsigned int a2, int a3, int a4)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->display3dText(a0, a1, a2, a3, a4);
    m_arrayLock->leave();
}
}   // namespace ns_hkDebugDisplay_display3dText

// @f4 0x1418e8de0
namespace ns_hkDebugDisplay_displayFrame_hkTransformf_float_int_int {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline void set(float a, float b, float c, float d) { m_quad = _mm_setr_ps(a, b, c, d); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void hkQsTransformf_setFromTransform_hkTransformf(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

// hkColor::RED, hkColor::GREEN, hkColor::BLUE
extern const hkColor::Argb hkColor_RED;
extern const hkColor::Argb hkColor_GREEN;
extern const hkColor::Argb hkColor_BLUE;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// The three local axes of the frame as red, green and blue arrows of the given length.
// src: PC_PDB_2019 0x1418e8de0
void hkDebugDisplay::displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag)
{
    hkVector4f v;
    v.setZero();
    hkVector4f pt0; pt0.setTransformedPos(worldFromLocal, v);
    v.set(size, 0, 0, 0);
    hkVector4f pt1; pt1.setTransformedPos(worldFromLocal, v);
    v.set(0, size, 0, 0);
    hkVector4f pt2; pt2.setTransformedPos(worldFromLocal, v);
    v.set(0, 0, size, 0);
    hkVector4f pt3; pt3.setTransformedPos(worldFromLocal, v);

    hkVector4f dir1; dir1.setSub(pt1, pt0);
    hkVector4f dir2; dir2.setSub(pt2, pt0);
    hkVector4f dir3; dir3.setSub(pt3, pt0);

    displayArrow(pt0, dir1, hkColor_RED, id, tag);
    displayArrow(pt0, dir2, hkColor_GREEN, id, tag);
    displayArrow(pt0, dir3, hkColor_BLUE, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayFrame_hkTransformf_float_int_int

// @f4 0x1418e8f40
namespace ns_hkDebugDisplay_displayFrame_hkQsTransformf_float_int_int {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline void set(float a, float b, float c, float d) { m_quad = _mm_setr_ps(a, b, c, d); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void hkQsTransformf_setFromTransform_hkTransformf(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

// hkColor::RED, hkColor::GREEN, hkColor::BLUE
extern const hkColor::Argb hkColor_RED;
extern const hkColor::Argb hkColor_GREEN;
extern const hkColor::Argb hkColor_BLUE;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// The three local axes of the frame as red, green and blue arrows of the given length.
// src: PC_PDB_2019 0x1418e8f40
void hkDebugDisplay::displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag)
{
    hkVector4f v;
    v.setZero();
    hkVector4f pt0; pt0.setTransformedPos(worldFromLocal, v);
    v.set(size, 0, 0, 0);
    hkVector4f pt1; pt1.setTransformedPos(worldFromLocal, v);
    v.set(0, size, 0, 0);
    hkVector4f pt2; pt2.setTransformedPos(worldFromLocal, v);
    v.set(0, 0, size, 0);
    hkVector4f pt3; pt3.setTransformedPos(worldFromLocal, v);

    hkVector4f dir1; dir1.setSub(pt1, pt0);
    hkVector4f dir2; dir2.setSub(pt2, pt0);
    hkVector4f dir3; dir3.setSub(pt3, pt0);

    displayArrow(pt0, dir1, hkColor_RED, id, tag);
    displayArrow(pt0, dir2, hkColor_GREEN, id, tag);
    displayArrow(pt0, dir3, hkColor_BLUE, id, tag);
}
}   // namespace ns_hkDebugDisplay_displayFrame_hkQsTransformf_float_int_int
