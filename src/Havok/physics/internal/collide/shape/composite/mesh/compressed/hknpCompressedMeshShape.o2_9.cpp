// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14159b080
namespace ns_hkcdTreeQueries_BaseWrapper_enterSubTree_hknpCompressedMeshShape_4 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct RayCastQueryBase : BaseUnaryQuery {};
struct ShapeCastQueryBase : BaseUnaryQuery {};

template <int MODE>
struct RayCastQuery : RayCastQueryBase {};

template <int MODE>
struct ShapeCastQuery : ShapeCastQueryBase {};
struct ShapeCastQueryUnscaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

struct hkcdRay {
    __m128 m_origin;
    __m128 m_direction;
    __m128 m_invDirection;
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct BaseWrapper {
        template <class TREE, class SUBTREE, class CONTEXT>
        unsigned int enterSubTree(const TREE& parentTree, const SUBTREE*& subTree, const CONTEXT& context)
        {
            QUERY& query = *this->m_query;
            if (query.m_mask) {
                const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                const int bit = context.m_index;
                if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                    return 0;
            }
            const hknpCompressedMeshShapeTree* tree = query.m_tree;
            const int32_t index = static_cast<int32_t>(subTree - tree->m_sections.m_data);
            if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                query.m_section = tree->m_sections.m_data + index;
                query.m_lastIndex = index;
                query.m_sectionIndex = index;
                const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                query.m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                query.m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
                query.m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                query.m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                query.m_numShared = sec->m_sharedVertices & 0xff;
                query.m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
                query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                {
                  __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                            _mm_load_ss(&sec->m_codecParms[5]));
                  query.m_codecHigh = hi;
                }
                _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                const uint16_t* indices = query.m_sharedIndices;
                query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
            }
            return 1;
        }

        QUERY* m_query;
    };
};

// src: PC_PDB_2019 0x14159b080
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<
    hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    const hknpCompressedMeshShapeTree& parentTree, const hkcdStaticMeshTreeBase::Section*& subTree,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_BaseWrapper_enterSubTree_hknpCompressedMeshShape_4

// @f4 0x14159b200
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_enterSubTree {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct RayCastQueryBase : BaseUnaryQuery {};
struct ShapeCastQueryBase : BaseUnaryQuery {};

template <int MODE>
struct RayCastQuery : RayCastQueryBase {};

template <int MODE>
struct ShapeCastQuery : ShapeCastQueryBase {};
} // namespace hknpCompressedMeshShapeInternals

struct hkcdRay {
    __m128 m_origin;
    __m128 m_direction;
    __m128 m_invDirection;
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct BaseWrapper {
        QUERY* m_query;
    };

    // Forwards tree traversal to a query; entering a section first checks the shape key mask,
    // then points the query at the section's data.
    template <class QUERY>
    struct RayCastWrapperExternal : BaseWrapper<QUERY> {
        template <class TREE, class SUBTREE, class CONTEXT>
        unsigned int enterSubTree(const TREE& parentTree, const SUBTREE*& subTree, const CONTEXT& context)
        {
            QUERY& query = *this->m_query;
            if (query.m_mask) {
                const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                const int bit = context.m_index;
                if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                    return 0;
            }
            const hknpCompressedMeshShapeTree* tree = query.m_tree;
            const int32_t index = static_cast<int32_t>(subTree - tree->m_sections.m_data);
            if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                query.m_section = tree->m_sections.m_data + index;
                query.m_lastIndex = index;
                query.m_sectionIndex = index;
                const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                query.m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                query.m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
                query.m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                query.m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                query.m_numShared = sec->m_sharedVertices & 0xff;
                query.m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
                query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                {
                  __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                            _mm_load_ss(&sec->m_codecParms[5]));
                  query.m_codecHigh = hi;
                }
                _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                const uint16_t* indices = query.m_sharedIndices;
                query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
            }
            return 1;
        }

    };
};

// src: PC_PDB_2019 0x14159b200
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<
    hknpCompressedMeshShapeInternals::RayCastQuery<0> >::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    const hknpCompressedMeshShapeTree& parentTree, const hkcdStaticMeshTreeBase::Section*& subTree,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_enterSubTree

// @f4 0x14159b380
namespace ns_hkcdTreeQueries_VisibilityWrapper_enterSubTree {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct RayCastQueryBase : BaseUnaryQuery {};
struct ShapeCastQueryBase : BaseUnaryQuery {};

template <int MODE>
struct RayCastQuery : RayCastQueryBase {};

template <int MODE>
struct ShapeCastQuery : ShapeCastQueryBase {};
} // namespace hknpCompressedMeshShapeInternals

struct hkcdRay {
    __m128 m_origin;
    __m128 m_direction;
    __m128 m_invDirection;
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct BaseWrapper {
        QUERY* m_query;
    };

    // Forwards tree traversal to a query while tracking a ray it may clip; entering a section
    // first checks the shape key mask, then points the query at the section's data.
    template <class QUERY>
    struct VisibilityWrapper : BaseWrapper<QUERY> {
        template <class TREE, class SUBTREE, class CONTEXT>
        unsigned int enterSubTree(const TREE& parentTree, const SUBTREE*& subTree, const CONTEXT& context)
        {
            QUERY& query = *this->m_query;
            if (query.m_mask) {
                const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                const int bit = context.m_index;
                if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                    return 0;
            }
            const hknpCompressedMeshShapeTree* tree = query.m_tree;
            const int32_t index = static_cast<int32_t>(subTree - tree->m_sections.m_data);
            if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                query.m_section = tree->m_sections.m_data + index;
                query.m_lastIndex = index;
                query.m_sectionIndex = index;
                const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                query.m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                query.m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
                query.m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                query.m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                query.m_numShared = sec->m_sharedVertices & 0xff;
                query.m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
                query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                {
                  __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                            _mm_load_ss(&sec->m_codecParms[5]));
                  query.m_codecHigh = hi;
                }
                _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                const uint16_t* indices = query.m_sharedIndices;
                query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
            }
            return 1;
        }

        hkcdRay m_ray;
        bool m_visible;
    };
};

// src: PC_PDB_2019 0x14159b380
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<
    hknpCompressedMeshShapeInternals::RayCastQuery<1>>::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    const hknpCompressedMeshShapeTree& parentTree, const hkcdStaticMeshTreeBase::Section*& subTree,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_VisibilityWrapper_enterSubTree

// @f4 0x14159b5f0
namespace ns_hkcdTreeQueries_BinaryTrampoline_Forwarder_forward_hknpCompressedMeshShape {
extern void hkcdTreeQueries_binary_hknpCompressedMeshShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkcdTreeQueries_BinaryTrampoline_Forwarder_forward_hknpCompressedMeshShape(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7)
{
  hkcdTreeQueries_binary_hknpCompressedMeshShape((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_Forwarder_forward_hknpCompressedMeshShape

// @f4 0x14159b630
namespace ns_hkcdTreeQueries_BinaryTrampoline_Forwarder_forward_hknpCompressedMeshShape_2 {
extern void hkcdTreeQueries_binary_hknpCompressedMeshShape_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkcdTreeQueries_BinaryTrampoline_Forwarder_forward_hknpCompressedMeshShape_2(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7)
{
  hkcdTreeQueries_binary_hknpCompressedMeshShape_2((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_Forwarder_forward_hknpCompressedMeshShape_2

// @f4 0x14159b870
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x14159b870

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    void* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape;
class hknpBody;
class hknpTriangleShape;

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody* m_body;
};

struct hknpShapeQueryInfo {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape_hknpCompressedMeshShape(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpCompressedMeshShape(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape_hknpCompressedMeshShape(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_hknpCompressedMeshShape

// @f4 0x14159ba30
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getCustomPrimitiveData {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned short vf8(void*, void*);
};

struct Object4
{
    unsigned short m0; // +0x0
};


void hkcdStaticMeshTree_BuildGeometryProvider_getCustomPrimitiveData(Object* apArg1, void* apArg2, Object4* apArg3)
{
    apArg3->m0 = apArg1->m8->m0->vf8(apArg2, apArg3);
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getCustomPrimitiveData

// @f4 0x14159ba50
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getCustomPrimitiveData {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned short vf8(void*, void*);
};

struct Object3
{
    unsigned short m0; // +0x0
};


void hknpCompressedMeshShapeInternals_GeometryProvider_getCustomPrimitiveData(Object* apArg1, void* apArg2, Object3* apArg3)
{
    apArg3->m0 = apArg1->m0->vf8(apArg2, apArg3);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getCustomPrimitiveData

// @f4 0x14159baa0
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getTriangleData {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual unsigned short vf5(void*, void*);
};

struct Object4
{
    unsigned short m0; // +0x0
};


void hkcdStaticMeshTree_BuildGeometryProvider_getTriangleData(Object* apArg1, void* apArg2, Object4* apArg3)
{
    apArg3->m0 = apArg1->m8->m0->vf5(apArg2, apArg3);
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getTriangleData

// @f4 0x14159bac0
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getTriangleData {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual unsigned short vf5(void*, void*);
};

struct Object3
{
    unsigned short m0; // +0x0
};


void hknpCompressedMeshShapeInternals_GeometryProvider_getTriangleData(Object* apArg1, void* apArg2, Object3* apArg3)
{
    apArg3->m0 = apArg1->m0->vf5(apArg2, apArg3);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getTriangleData

// @f4 0x14159bb20
namespace ns_hkAllocateStack_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14159bb20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hknpCompressedMeshShape(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hknpCompressedMeshShape

// @f4 0x14159bb70
namespace ns_hkAllocateStack_hknpCompressedMeshShape_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator
{
public:
    char unk00[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
    static void* hkAllocateStack_hknpCompressedMeshShape_2(int n);
protected:
    void* allocateFromNewSlab(int n);
};
// src: PC_PDB_2019 0x14159bb70
void* hkLifoAllocator::hkAllocateStack_hknpCompressedMeshShape_2(int n)
{
    hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int sz = (n * 96 + 0x7f) & ~0x7f;
    char* cur = a->m_cur;
    char* next = cur + sz;
    if (sz <= a->m_slabSize && next <= a->m_end)
    {
        a->m_cur = next;
        return cur;
    }
    return a->allocateFromNewSlab(sz);
}
}   // namespace ns_hkAllocateStack_hknpCompressedMeshShape_2

// @f4 0x14159bbc0
namespace ns_hkAllocateStack_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkcdStaticTree
{
    class DynamicStorage5;

    template <class Storage>
    class Tree
    {
    public:
        struct Slot;
    };
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot StackSlot;

StackSlot* hkAllocateStack_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot(int count, char const* name);

struct hkLifoAllocator
{
    uint8_t unknown000[0x10];
    int32_t unknown010;
    uint8_t unknown014[4];
    uint64_t unknown018;
    uint64_t unknown020;

protected:
    void* allocateFromNewSlab(int size);

    friend StackSlot* hkAllocateStack_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot(int count, char const* name);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

StackSlot* hkAllocateStack_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot(int count, char const* name)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = (count * 3) * 16;
    size = (size + 0x7f) & 0xffffff80;
    uint64_t oldPointer = allocator->unknown018;
    uint64_t newPointer = oldPointer + size;
    if ((size > allocator->unknown010) || (newPointer > allocator->unknown020))
        return (StackSlot*)allocator->allocateFromNewSlab(size);
    allocator->unknown018 = newPointer;
    return (StackSlot*)oldPointer;
}
}   // namespace ns_hkAllocateStack_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot

// @f4 0x14159bc10
namespace ns_hkDeallocateStack_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14159bc10)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hknpCompressedMeshShape(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hknpCompressedMeshShape

// @f4 0x14159bc80
namespace ns_hkDeallocateStack_hknpCompressedMeshShape_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
struct hknpCompressedMeshShapeTree {};
namespace hkcdTreeQueriesStacks { struct Dynamic {}; }
template <class S, int N, int M>
struct hkcdTreeQueries {
    template <class A, class B> struct SlotPair { uint64_t data[12]; };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> MeshSlotPair;
template <typename T> void hkDeallocateStack(T* p, int n);

// src: PC_PDB_2019 0x14159bc80
template <>
void hkDeallocateStack<MeshSlotPair>(MeshSlotPair* p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(MeshSlotPair)) + 127) & ~127);
}
}   // namespace ns_hkDeallocateStack_hknpCompressedMeshShape_2

// @f4 0x14159bcf0
namespace ns_hkDeallocateStack_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot_int {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator {
public:
    uint8_t pad0[0x10];
    int m_slabSize;
    uint8_t pad1[0x4];
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

    void fastBlockFree(void* p, int numBytes) {
        int rounded = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + rounded == static_cast<char*>(m_cur) &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, rounded);
        }
    }

protected:
    void slowBlockFree(void* p, int numBytes);
};

namespace hkcdStaticTree {

class DynamicStorage5 {};

template <typename Storage>
struct Tree {
    struct Slot {
        uint8_t m_aabb[32];
        int m_index;
        uint8_t pad[12];
    };
};

}

// src: PC_PDB_2019 0x14159bcf0
template <typename T>
void hkDeallocateStack(T* ptr, int n) {
    int numBytes = ((n * static_cast<int>(sizeof(T))) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    alloc->fastBlockFree(ptr, numBytes);
}

template void hkDeallocateStack<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>(
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot* ptr, int n);
}   // namespace ns_hkDeallocateStack_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot_int

// @f4 0x14159bd60
namespace ns_hkcdStaticMeshTree_Quad_index {
// src: PC_PDB_2019 0x14159bd60

struct HalfEdge {
    uint32_t tri : 30;
    uint32_t edge : 2;
};

struct EdgeKey {
    HalfEdge a;
    HalfEdge b;
};

struct TriSource {
    virtual void F0() {}
    virtual void F1() {}
    virtual void F2() {}
    virtual void F3() {}
    virtual void GetTri(int idx, int* outVerts) = 0;
};

struct TriHolder {
    TriSource* src;
};

struct MeshData {
    uint64_t unk00;
    TriHolder* holder; // +0x08
    const int* vertMap; // +0x10
};

int hkcdStaticMeshTree_Quad_index(const EdgeKey* key, const MeshData* mesh, int dir) {
    switch (dir) {
        case 0: {
            int verts[4];
            int k = (int)(key->a.edge + 1) % 3;
            mesh->holder->src->GetTri((int)key->a.tri, verts);
            verts[0] = mesh->vertMap[verts[0]];
            verts[1] = mesh->vertMap[verts[1]];
            verts[2] = mesh->vertMap[verts[2]];
            return verts[k];
        }
        case 1: {
            int verts[4];
            int k = (int)(key->a.edge + 2) % 3;
            mesh->holder->src->GetTri((int)key->a.tri, verts);
            verts[0] = mesh->vertMap[verts[0]];
            verts[1] = mesh->vertMap[verts[1]];
            verts[2] = mesh->vertMap[verts[2]];
            return verts[k];
        }
        case 2: {
            int verts[4];
            int k = (int)(key->b.edge + 1) % 3;
            mesh->holder->src->GetTri((int)key->b.tri, verts);
            verts[0] = mesh->vertMap[verts[0]];
            verts[1] = mesh->vertMap[verts[1]];
            verts[2] = mesh->vertMap[verts[2]];
            return verts[k];
        }
        case 3: {
            int verts[4];
            int k = (int)(key->b.edge + 2) % 3;
            mesh->holder->src->GetTri((int)key->b.tri, verts);
            verts[0] = mesh->vertMap[verts[0]];
            verts[1] = mesh->vertMap[verts[1]];
            verts[2] = mesh->vertMap[verts[2]];
            return verts[k];
        }
        default:
            return -1;
    }
}
}   // namespace ns_hkcdStaticMeshTree_Quad_index

// @f4 0x14159bf80
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_insert_int {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void setChild(int side, Index value) { m_children[side] = value; }
    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    Index getChild(int side) const { return m_children[side]; }
    void include(const hkAabb &box) { m_aabb.includeAabb(box); }
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
    hkResult reserveNodes(int);
    hkUlong allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        hkUlong newNode = m_firstFree;
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index, bool = true) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const {
        return static_cast<hkUlong>(n - m_nodes.begin());
    }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *children[2] = {getNode(sibling->getChild(0)),
                                              getNode(sibling->getChild(1))};
                sibling->include(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            hkUlong parent = getIndex(newParent);
            if (sibling->m_parent) {
                hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
                getNode(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = getIndex(sibling);
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            getNode(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            getNode(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
        const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> hkUlong insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14159bf80
hkUlong Tree<DynamicStoragePtr>::insert<int>(const hkAabb &aabb, int data) {
    hkUlong leaf = allocateNode();
    CodecRawUlong *added = getNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, static_cast<hkUlong>(data));
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_insert_int
