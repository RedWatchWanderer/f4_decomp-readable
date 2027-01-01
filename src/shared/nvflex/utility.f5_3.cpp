// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#include "f4_common.h"
#include <stdio.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "hknpCollisionTypes.h"
#include "types/bhkPhysicsSystem.h"
#include "types/hkRefCountedProperties.h"
#include "ENUM_FORM_ID.h"
#include "enums/COL_LAYER.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_utility[16 * 4]; }

// @f4 0x14027a760  shared/nvflex/utility.cpp:1523
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_NVFlex_printHknpBodyInfo {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class TESObjectCELL;
class TESObjectREFR;
class ExtraDataList;
class bhkWorld;
class hknpBSWorld;
class hknpBody;
class PlayerCharacter;
struct hknpShapeCollector;

extern PlayerCharacter* pPlayer_2;
extern float fHk2BSScaleSC_utility;
extern float fBS2HkScaleSC_utility;
extern bool bhkNPCollisionObjectBase_bAlwaysReportTransform;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() { m_key = 0xffffffff; m_size = 0; }
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyIteratorState {
    hknpShapeKeyIteratorState() : m_path(), m_node(0), m_index(0) {}
    hknpShapeKeyPath m_path;
    const void* m_node;
    int m_index;
};

template <class T>
class hkRelArray {
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual int getNextShapeKeys(hknpShapeKey* keysOut, int maxKeys, hknpShapeKey previousKey, hknpShapeKeyIteratorState* state) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpShapeInstance {
    bool isEmpty() const { return m_padding[4] != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[30];
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompoundShape : public hknpShape {
public:
    int getCapacity() const { return m_instances.getSize(); }
    bool isAllocated(hknpShapeInstanceId id) const { return !m_instances[id.value()].isEmpty(); }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
};

class hknpCompressedMeshShape : public hknpShape {
public:
    char m_meshData[0x98 - 0x28];
    int m_numTriangles;
};

class hknpTriangleShape : public hknpShape {
public:
    hkVector4f* getVertices() { return m_vertices.begin(); }
    hkVector4f* getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d) {
        hkVector4f* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
        plane.mul(invLength);
        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};

class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape* prototype) : m_triangleShapePrototype(prototype), m_shapeTagPath_m_size(0) {}

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeTagPath_m_size = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape* triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f* vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
            m_shapeTagOut = m_shapeTags[index];
        } else {
            m_shapeTagOut = m_shapeTags[0];
        }
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_shapeTagPath_m_size;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangleShape)), m_inplaceTriangleShape(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangleShape;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray() {
        if (!wasReallocated()) {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpBody {
public:
    enum FlagsEnum {
        IS_STATIC = 1,
        IS_DYNAMIC = 2,
        IS_KEYFRAMED = 4,
        IS_ACTIVE = 8,
        DONT_COLLIDE = 0x100,
        DONT_BUILD_CONTACT_JACOBIANS = 0x200,
        RAISE_TRIGGER_EVENTS = 0x10,
        RAISE_MANIFOLD_STATUS_EVENTS = 0x20,
        RAISE_MANIFOLD_PROCESSED_EVENTS = 0x40,
        RAISE_CONTACT_IMPULSE_EVENTS = 0x80,
        ENABLE_RESTITUTION = 0x100000,
        ENABLE_TRIGGER_MODIFIER = 0x200000,
        ENABLE_IMPULSE_CLIPPING = 0x400000,
        ENABLE_MASS_CHANGER = 0x800000,
        ENABLE_SOFT_CONTACTS = 0x1000000,
        ENABLE_SURFACE_VELOCITY = 0x2000000,
        TEMP_REBUILD_COLLISION_CACHES = 0x400,
        TEMP_DROP_NEW_CVX_CVX_COLLISIONS = 0x800,
        TEMP_BODY_OR_AABB_IS_MODIFIED = 0x1000,
        TEMP_REBUILD_CONTACT_CACHES = 0x2000,
        IS_NON_RUNTIME = 0x4000,
        IS_BREAKABLE = 0x8000,
        USER_FLAG_0 = 0x10000,
        USER_FLAG_1 = 0x20000,
        USER_FLAG_2 = 0x40000,
        USER_FLAG_3 = 0x80000,
        USER_FLAG_4 = 0x4000000,
        USER_FLAG_5 = 0x8000000,
        USER_FLAG_6 = 0x10000000
    };
    typedef hkFlags<FlagsEnum, hkUint32> Flags;
    const hkTransformf& getTransform() const { return m_transform; }
    hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }
    hkBool32 isAddedToWorld() const { return m_broadPhaseId - 0xffffffff; }
    hkBool32 isStatic() const { return m_flags.anyIsSet(IS_STATIC); }
    hkBool32 isDynamic() const { return m_flags.anyIsSet(IS_DYNAMIC); }
    hkBool32 isKeyframed() const { return m_flags.anyIsSet(IS_KEYFRAMED); }
    hkBool32 isActive() const { return m_flags.anyIsSet(IS_ACTIVE); }
    bool isInactive() const { return Flags(m_flags.get(IS_ACTIVE | IS_STATIC)) == Flags(0); }

    hkTransformf m_transform;
    Flags m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint16 m_aabbMin[4];
    hkUint16 m_aabbMax[4];
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
};


class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class bhkWorld {
public:
    char m_base[0x60];
    hknpBSWorld* spWorldNP;
};

class ExtraDismemberedLimbs {
public:
    char m_base[0x30];
    unsigned int DismemberedLimbs_iSize;
};

class TESObjectREFR {
public:
    const char* GetBaseFullName() const;
    char m_form[0x14];
    unsigned int iFormID;
    unsigned char sInGameFormFlags[2];
    unsigned char cFormType;
    char m_ref[0xb8 - 0x1b];
    TESObjectCELL* pParentCell;
    char m_ref2[0x100 - 0xc0];
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR {};

class PlayerCharacter : public Actor {
public:
    char m_player[0x700 - 0x108];
    NiPoint3A LastKnownGoodPosition;
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    bool IsTrigger() const;
    bool IsBodyConstrained() const;
    bool IsCompoundBody() const;
    bool IsBodyFirstAttachedToMotion() const;
    bool IsPendingAddToWorld() const;
    bool GetFlagBit(int bit) const { return (m_uFlags >> bit) & 1; }
    char m_base[0x18];
    unsigned short m_uFlags;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

class CFilter {
public:
    bool GetNoCollision() const { return (filter >> 14) & 1; }
    bool GetMoppScaled() const { return (filter >> 13) & 1; }
    unsigned int GetLayer() const { return layer; }
    union {
        unsigned int filter;
        struct {
            unsigned int layer : 7;
            unsigned int reserved7 : 1;
            unsigned int bipedPart : 5;
            unsigned int moppScaled : 1;
            unsigned int noCollision : 1;
            unsigned int reserved15 : 1;
            unsigned int group : 16;
        };
    };
};

namespace TESHavokUtilities {
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

extern const char* NVFlex_shapeString(int shapeType);
extern const char* NVFlex_printBipedPart(unsigned int bipedPart);
extern ExtraDismemberedLimbs* ExtraDataList_GetDismembermentExtra(ExtraDataList* self);
extern bool bhkNPCollisionObject_IsBodyConstrainedToWorld(const bhkNPCollisionObject* self);
extern bool bhkNPCollisionObject_IsBodyConstrainedChild(const bhkNPCollisionObject* self);
extern bool bhkNPCollisionObject_HasInstance(const bhkNPCollisionObject* self);

namespace NVFlex {
void printHknpBodyInfo(const hknpBody& b, bool prtBody, bool prtFilter, bool prtLayer, bool prtObj);
}

// src: PC_PDB_2019 0x14027a760
void NVFlex::printHknpBodyInfo(const hknpBody& b, bool prtBody, bool prtFilter, bool prtLayer, bool prtObj) {
    NiPoint3 playerPos = pPlayer_2->LastKnownGoodPosition;
    hkVector4f bPos;
    bPos.set(0.0f, 0.0f, 0.0f, 0.0f);
    hkTransformf trans = b.getTransform();
    bPos.setTransformedPos(trans, bPos);
    const hknpShape* shape = b.m_shape;
    hkUint32 id = b.m_id;
    NiPoint3 bodyPos;
    bodyPos.x = bPos.getComponent(0).getReal() * fHk2BSScaleSC_utility;
    bodyPos.y = bPos.getComponent(1).getReal() * fHk2BSScaleSC_utility;
    bodyPos.z = bPos.getComponent(2).getReal() * fHk2BSScaleSC_utility;
    NiPoint3 offset;
    offset.x = bodyPos.x - playerPos.x;
    offset.y = bodyPos.y - playerPos.y;
    offset.z = bodyPos.z - playerPos.z;
    float dist = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z) * fBS2HkScaleSC_utility;
    printf("id %u, player dist %f m, shape %s, ", id, dist, NVFlex_shapeString(shape->getType()));

    if (shape->getType() == 7 || shape->getType() == 8) {
        hkLocalArray<hknpShapeInstanceId> ids(16);
        const hknpCompoundShape* compound = static_cast<const hknpCompoundShape*>(shape);
        int capacity = compound->getCapacity();
        ids.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (compound->isAllocated(hknpShapeInstanceId(i))) {
                ids.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
        printf("#comp %d, ", ids.getSize());
    }

    if (shape->getType() == 5) {
        int nconv = 0;
        int numCapsule = 0;
        int numPolytope = 0;
        int numScaled = 0;
        int nsphe = 0;
        int numOther = 0;
        hknpShapeKey shapeKey = 0xffffffff;
        for (int numKeys = shape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
             numKeys && shapeKey != 0xffffffff;
             numKeys = shape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
            hknpShapeCollectorWithInplaceTriangle collector;
            collector.reset(trans, 10);
            int numLeavesFetched = shape->getLeafShapes(&shapeKey, 1, &collector);
            for (int i = 0; i < numLeavesFetched; ++i) {
                collector.prepareShape(i);
                switch (collector.m_shapeOut->getType()) {
                case 0:
                    ++nconv;
                    break;
                case 3:
                    ++numCapsule;
                    break;
                case 1:
                    ++numPolytope;
                    break;
                case 11:
                    ++numScaled;
                    break;
                case 2:
                    ++nsphe;
                    break;
                case 4:
                    break;
                default:
                    ++numOther;
                    break;
                }
            }
        }
        printf("#tri %d, #conv %d, #caps %d, #poly %d, #scal %d, #sphe %d, #othe %d, ", static_cast<const hknpCompressedMeshShape*>(shape)->m_numTriangles, nconv, numCapsule,
               numPolytope, numScaled, nsphe, numOther);
    }

    PlayerCharacter* player = pPlayer_2;
    if (player && player->pParentCell) {
        bhkWorld* world = player->pParentCell->GetHavokWorld();
        if (world && world->spWorldNP) {
            hknpBodyId id;
            id.m_value = b.m_id;
            TESObjectREFR* prefr = TESHavokUtilities::FindBodyIdRef(*world->spWorldNP, id);
            if (prefr) {
                const char* name = prefr->GetBaseFullName();
                if (name && name[0]) {
                    printf("name %s, ", name);
                }
                printf("formID: %u, ", prefr->iFormID);
                Actor* actor = prefr->cFormType == ACHR_ID ? static_cast<Actor*>(prefr) : 0;
                if (actor) {
                    printf("Actor, ");
                    ExtraDismemberedLimbs* pdismemExtra = ExtraDataList_GetDismembermentExtra(actor->spExtraList);
                    if (pdismemExtra) {
                        printf("dislimbs %u, ", pdismemExtra->DismemberedLimbs_iSize);
                    }
                }
            }
        }
    }

    if (prtBody) {
        printf("is{ ");
        if (b.isValid()) printf("valid ");
        if (b.isAddedToWorld()) printf("added ");
        if (b.isStatic()) printf("static ");
        if (b.isDynamic()) printf("dynamic ");
        if (b.isKeyframed()) printf("keyframed ");
        if (b.isActive()) printf("active ");
        if (b.isInactive()) printf("inactive ");
        if (b.m_flags.anyIsSet(hknpBody::DONT_COLLIDE)) printf("DONT_COLLIDE ");
        if (b.m_flags.anyIsSet(hknpBody::DONT_BUILD_CONTACT_JACOBIANS)) printf("DONT_BUILD_CONTACT_JACOBIANS ");
        if (b.m_flags.anyIsSet(hknpBody::RAISE_TRIGGER_EVENTS)) printf("RAISE_TRIGGER_EVENTS ");
        if (b.m_flags.anyIsSet(hknpBody::RAISE_MANIFOLD_STATUS_EVENTS)) printf("RAISE_MANIFOLD_STATUS_EVENTS ");
        if (b.m_flags.anyIsSet(hknpBody::RAISE_MANIFOLD_PROCESSED_EVENTS)) printf("RAISE_MANIFOLD_PROCESSED_EVENTS ");
        if (b.m_flags.anyIsSet(hknpBody::RAISE_CONTACT_IMPULSE_EVENTS)) printf("RAISE_CONTACT_IMPULSE_EVENTS ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_RESTITUTION)) printf("ENABLE_RESTITUTION ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_TRIGGER_MODIFIER)) printf("ENABLE_TRIGGER_MODIFIER ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_IMPULSE_CLIPPING)) printf("ENABLE_IMPULSE_CLIPPING ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_MASS_CHANGER)) printf("ENABLE_MASS_CHANGER ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_SOFT_CONTACTS)) printf("ENABLE_SOFT_CONTACTS ");
        if (b.m_flags.anyIsSet(hknpBody::ENABLE_SURFACE_VELOCITY)) printf("ENABLE_SURFACE_VELOCITY ");
        if (b.m_flags.anyIsSet(hknpBody::TEMP_REBUILD_COLLISION_CACHES)) printf("TEMP_REBUILD_COLLISION_CACHES ");
        if (b.m_flags.anyIsSet(hknpBody::TEMP_DROP_NEW_CVX_CVX_COLLISIONS)) printf("TEMP_DROP_NEW_CVX_CVX_COLLISIONS ");
        if (b.m_flags.anyIsSet(hknpBody::TEMP_BODY_OR_AABB_IS_MODIFIED)) printf("TEMP_BODY_OR_AABB_IS_MODIFIED ");
        if (b.m_flags.anyIsSet(hknpBody::TEMP_REBUILD_CONTACT_CACHES)) printf("TEMP_REBUILD_CONTACT_CACHES ");
        if (b.m_flags.anyIsSet(hknpBody::IS_NON_RUNTIME)) printf("IS_NON_RUNTIME ");
        if (b.m_flags.anyIsSet(hknpBody::IS_BREAKABLE)) printf("IS_BREAKABLE ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_0)) printf("USER_FLAG_0 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_1)) printf("USER_FLAG_1 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_2)) printf("USER_FLAG_2 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_3)) printf("USER_FLAG_3 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_4)) printf("USER_FLAG_4 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_5)) printf("USER_FLAG_5 ");
        if (b.m_flags.anyIsSet(hknpBody::USER_FLAG_6)) printf("USER_FLAG_6 ");
        printf("}, ");
    }

    CFilter f;
    f.filter = b.m_collisionFilterInfo;
    if (prtFilter) {
        printf("collision filter[ ");
        if (f.GetNoCollision()) printf("NOCOLFLAG ");
        if (f.GetMoppScaled()) printf("MOPPSCALEDFLAG ");
        if (f.layer == 30 && f.bipedPart == 31) printf("CC_BUMPER ");
        printf("], ");
        printf("biped part[ ");
        printf("%s ", NVFlex_printBipedPart(f.bipedPart));
        printf("], ");
        printf("group[ ");
        printf("%u ", f.group);
        printf("], ");
    }

    if (prtLayer) {
        printf("collision layer[ ");
        if (f.GetLayer() == L_UNIDENTIFIED) printf("L_UNIDENTIFIED ");
        if (f.GetLayer() == L_STATIC) printf("L_STATIC ");
        if (f.GetLayer() == L_ANIMSTATIC) printf("L_ANIMSTATIC ");
        if (f.GetLayer() == L_TRANSPARENT) printf("L_TRANSPARENT ");
        if (f.GetLayer() == L_CLUTTER) printf("L_CLUTTER ");
        if (f.GetLayer() == L_WEAPON) printf("L_WEAPON ");
        if (f.GetLayer() == L_PROJECTILE) printf("L_PROJECTILE ");
        if (f.GetLayer() == L_SPELL) printf("L_SPELL ");
        if (f.GetLayer() == L_BIPED) printf("L_BIPED ");
        if (f.GetLayer() == L_TREES) printf("L_TREES ");
        if (f.GetLayer() == L_PROPS) printf("L_PROPS ");
        if (f.GetLayer() == L_WATER) printf("L_WATER ");
        if (f.GetLayer() == L_TRIGGER) printf("L_TRIGGER ");
        if (f.GetLayer() == L_TERRAIN) printf("L_TERRAIN ");
        if (f.GetLayer() == L_TRAP) printf("L_TRAP ");
        if (f.GetLayer() == L_NONCOLLIDABLE) printf("L_NONCOLLIDABLE ");
        if (f.GetLayer() == L_CLOUDTRAP) printf("L_CLOUDTRAP ");
        if (f.GetLayer() == L_GROUND) printf("L_GROUND ");
        if (f.GetLayer() == L_PORTAL) printf("L_PORTAL ");
        if (f.GetLayer() == L_DEBRIS_SMALL) printf("L_DEBRIS_SMALL ");
        if (f.GetLayer() == L_DEBRIS_LARGE) printf("L_DEBRIS_LARGE ");
        if (f.GetLayer() == L_ACOUSTIC_SPACE) printf("L_ACOUSTIC_SPACE ");
        if (f.GetLayer() == L_ACTORZONE) printf("L_UNIDENTIL_ACTORZONEFIED ");
        if (f.GetLayer() == L_PROJECTILEZONE) printf("L_PROJECTILEZONE ");
        if (f.GetLayer() == L_GASTRAP) printf("L_GASTRAP ");
        if (f.GetLayer() == L_SHELLCASING) printf("L_SHELLCASING ");
        if (f.GetLayer() == L_TRANSPARENT_SMALL) printf("L_TRANSPARENT_SMALL ");
        if (f.GetLayer() == L_INVISIBLE_WALL) printf("L_INVISIBLE_WALL ");
        if (f.GetLayer() == L_TRANSPARENT_SMALL_ANIM) printf("L_TRANSPARENT_SMALL_ANIM ");
        if (f.GetLayer() == L_CLUTTER_LARGE) printf("L_CLUTTER_LARGE ");
        if (f.GetLayer() == L_CHARCONTROLLER) printf("L_CHARCONTROLLER ");
        if (f.GetLayer() == L_STAIRHELPER) printf("L_STAIRHELPER ");
        if (f.GetLayer() == L_DEADBIP) printf("L_DEADBIP ");
        if (f.GetLayer() == L_BIPED_NO_CC) printf("L_BIPED_NO_CC ");
        if (f.GetLayer() == L_AVOIDBOX) printf("L_AVOIDBOX ");
        if (f.GetLayer() == L_COLLISIONBOX) printf("L_COLLISIONBOX ");
        if (f.GetLayer() == L_CAMERASPHERE) printf("L_CAMERASPHERE ");
        if (f.GetLayer() == L_DOORDETECTION) printf("L_DOORDETECTION ");
        if (f.GetLayer() == L_CONEPROJECTILE) printf("L_CONEPROJECTILE ");
        if (f.GetLayer() == L_CAMERA) printf("L_CAMERA ");
        if (f.GetLayer() == L_ITEMPICKER) printf("L_ITEMPICKER ");
        if (f.GetLayer() == L_LOS) printf("L_LOS ");
        if (f.GetLayer() == L_PATHINGPICK) printf("L_PATHINGPICK ");
        if (f.GetLayer() == L_UNUSED_0) printf("L_UNUSED_0 ");
        if (f.GetLayer() == L_UNUSED_1) printf("L_UNUSED_1 ");
        if (f.GetLayer() == L_SPELLEXPLOSION) printf("L_SPELLEXPLOSION ");
        if (f.GetLayer() == L_DROPPINGPICK) printf("L_DROPPINGPICK ");
        if (f.GetLayer() == 47) printf("NUMFILTERLAYERS ");
        printf("], ");
    }

    bhkNPCollisionObject* p = bhkNPCollisionObject::Getbhk(b);
    if (prtObj && p) {
        printf("hknpObj{[%u], ", p->uiSystemBodyIdx);
        if (p->IsTrigger()) printf("trigger ");
        if (bhkNPCollisionObject_IsBodyConstrainedToWorld(p)) printf("ConstrainedToWorld ");
        if (p->IsBodyConstrained()) printf("Constrained ");
        if (bhkNPCollisionObject_IsBodyConstrainedChild(p)) printf("ConstrainedChild ");
        if (p->IsCompoundBody()) printf("CompoundBody ");
        if (p->IsBodyFirstAttachedToMotion()) printf("FirstAttachedToMotion ");
        if (p->IsPendingAddToWorld()) printf("PendingAddToWorld ");
        if (bhkNPCollisionObject_HasInstance(p)) printf("HasInstance ");
        if (bhkNPCollisionObjectBase_bAlwaysReportTransform) printf("AlwaysReportTransform ");
        if (p->GetFlagBit(2)) printf("Notify ");
        if (p->GetFlagBit(3)) printf("SetLocal ");
        if (p->GetFlagBit(6)) printf("Reset ");
        if (p->GetFlagBit(7)) printf("SyncOnUpdate ");
        if (p->GetFlagBit(11)) printf("DismemberedLimb ");
        if (p->GetFlagBit(10)) printf("AnimTargeted ");
        printf("}, ");
    }
    printf("\n");
}
}   // namespace ns_NVFlex_printHknpBodyInfo
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
